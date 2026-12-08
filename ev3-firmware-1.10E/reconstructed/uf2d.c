/*
 *  uf2d.c  --  the UF2 mass-storage daemon
 *
 *  Reconstructed from uf2d of firmware 1.10E.  This is not part of
 *  lms2012: sys/init starts it before the drivers are loaded, and it is
 *  what makes the brick show up on the PC as a disk.
 *
 *  It does two things:
 *
 *    1. it builds a FAT16 volume image on the fly, from a synthetic root
 *       directory (INFO_UF2.TXT, index.html, Projects, SD Card, USB
 *       Stick, Temporary Logs, Permanent Logs) whose files are reads of
 *       the real filesystem on the brick;
 *
 *    2. it serves that image over NBD on /dev/nbd0, so d_usbdev can
 *       export it as a USB mass storage LUN.
 *
 *  Nothing is stored: every sector is generated when the host asks for
 *  it, so the listing is always current and the volume takes no space.
 *
 *  .rbf files are presented to the host as .uf2, and a .uf2 written by
 *  the host is stored back as .rbf.  That translation, in BuildSector
 *  and WriteRequest, is the whole of the MakeCode support added in
 *  1.10E: it is not in the official LEGO source at all.
 *
 *  The supervisor loop is what makes the drive appear late and drop out:
 *  every NBD restart it disables the LUN, waits, then re-enables it,
 *  which makes the host re-enumerate the whole device.  See docs/MODS.md
 *  for the patch that changes that.
 *  ЭТОТ ФАЙЛ НУЖЕН: часть функций этого модуля отсутствует в
 *  официальном исходнике LEGO, и здесь они восстановлены по образу.
 */

#include  <stdarg.h>
#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <ctype.h>
#include  <time.h>
#include  <errno.h>
#include  <signal.h>
#include  <sys/socket.h>
#include  <unistd.h>
#include  <fcntl.h>
#include  <dirent.h>
#include  <sys/stat.h>
#include  <sys/types.h>
#include  <sys/wait.h>
#include  <sys/ioctl.h>

#include  <linux/nbd.h>


/* ------------------------------------------------------------------ */
/*  NBD                                                                */
/* ------------------------------------------------------------------ */

#define   NBD_DEVICE          "/dev/nbd0"
#define   NBD_SET_SOCK        0xAB00
#define   NBD_SET_BLKSIZE     0xAB01
#define   NBD_SET_SIZE        0xAB02
#define   NBD_DO_IT           0xAB03
#define   NBD_CLEAR_SOCK      0xAB04
#define   NBD_CLEAR_QUE       0xAB05
#define   NBD_PRINT_DEBUG     0xAB06
#define   NBD_SET_SIZE_BLOCKS 0xAB07
#define   NBD_DISCONNECT      0xAB08

#define   NBD_BLOCK_SIZE      512
#define   NBD_SIZE_BLOCKS     65000

#define   LUN_ACTIVE_PATH     \
    "/sys/devices/platform/musb_hdrc/gadget/lun0/active"

/*  NBD request header, little endian on the wire.  */
struct nbd_request
{
  unsigned int        Magic;
  unsigned int        Type;
  unsigned char       Handle[8];
  unsigned long long  From;
  unsigned int        Length;
};

struct nbd_reply
{
  unsigned int        Magic;
  unsigned int        Error;
  unsigned char       Handle[8];
};

#define   NBD_REQUEST_MAGIC   0x25609513
#define   NBD_REPLY_MAGIC     0x67446698

#define   NBD_CMD_READ        0
#define   NBD_CMD_WRITE       1
#define   NBD_CMD_DISC        2


/* ------------------------------------------------------------------ */
/*  State                                                              */
/* ------------------------------------------------------------------ */

int   NbdFile   = -1;          /* [sym: the open /dev/nbd0]           */
int   SocketFd  = -1;          /* [sym]                               */
int   SpareFd   = -1;          /* [sym]                               */
int   NbdFd     = -1;          /* [sym]                               */


/* ------------------------------------------------------------------ */
/*  Logging                                                            */
/* ------------------------------------------------------------------ */

/*  Write one line to /dev/kmsg.  A message that already starts with
 *  '<' carries its own priority, everything else is logged at level 6.
 */
void Uf2Log(const char *Format, ...)
{
  char     Buffer[256];
  va_list  Args;
  int      File;
  int      Length;

  va_start(Args, Format);
  Length = vsnprintf(Buffer, sizeof(Buffer), Format, Args);
  va_end(Args);

  if (Length <= 0)
  {
    return;
  }

  if (Length > (int)sizeof(Buffer) - 1)
  {
    Length = sizeof(Buffer) - 1;
  }

  File = open("/dev/kmsg", O_WRONLY);

  if (File >= 0)
  {
    if (Buffer[0] == '<')
    {
      write(File, Buffer, Length);
    }
    else
    {
      char  Line[256];

      snprintf(Line, sizeof(Line), "<6>%s\n", Buffer);
      write(File, Line, strlen(Line));
    }

    close(File);
  }
}


/* ------------------------------------------------------------------ */
/*  The LUN                                                            */
/* ------------------------------------------------------------------ */

/*  Show or hide the mass storage function.
 *
 *  Writing 0 to lun0/active makes d_usbdev deactivate the function, which
 *  is a full USB disconnect: the host drops the device and re-enumerates
 *  when it comes back.  This is why the drive appears late.
 */
void SetLunActive(int Active)
{
  int  File;
  int  Value = Active ? 1 : 0;

  File = open(LUN_ACTIVE_PATH, O_WRONLY);

  if (File >= 0)
  {
    write(File, Active ? "1" : "0", 1);
    close(File);
  }

  (void)Value;
}


/* ------------------------------------------------------------------ */
/*  Byte order                                                         */
/* ------------------------------------------------------------------ */

unsigned int Swap32(unsigned int Value)
{
  return ((Value & 0xFF000000U) >> 24) |
         ((Value & 0x00FF0000U) >> 8)  |
         ((Value & 0x0000FF00U) << 8)  |
         ((Value & 0x000000FFU) << 24);
}


unsigned long long Swap64(unsigned long long Value)
{
  return ((unsigned long long)Swap32((unsigned int)Value) << 32) |
         (unsigned long long)Swap32((unsigned int)(Value >> 32));
}


/* ------------------------------------------------------------------ */
/*  Blocking I/O                                                       */
/* ------------------------------------------------------------------ */

void WriteAll(int File, void *Buffer, size_t Length)
{
  char   *Cursor = (char *)Buffer;
  ssize_t Done;

  while (Length > 0)
  {
    Done = write(File, Cursor, Length);

    if (Done <= 0)
    {
      Uf2Log("<4>write failed on fd:%d", File);
      exit(1);
    }

    Cursor += Done;
    Length -= (size_t)Done;
  }
}


void ReadAll(int File, void *Buffer, size_t Length)
{
  char   *Cursor = (char *)Buffer;
  ssize_t Done;

  while (Length > 0)
  {
    Done = read(File, Cursor, Length);

    if (Done <= 0)
    {
      Uf2Log("<4>read failed on fd:%d", File);
      exit(1);
    }

    Cursor += Done;
    Length -= (size_t)Done;
  }
}


void NbdIoctl(int Request, unsigned long Arg)
{
  if (ioctl(NbdFd, Request, Arg) < 0)
  {
    Uf2Log("<4>ioctl(%ud) failed [%s]", Request, strerror(errno));
  }
}


/*  stat() into an entry.  The original wraps the call so the entry
 *  layout stays in one place.
 */
int StatEntry(char *Path, struct stat *Info)
{
  return stat(Path, Info);
}


/*  The NBD child: hand the socket to the kernel and block in the driver
 *  until the client goes away.  Runs in the forked process.
 */
void NbdChild(int Socket)
{
  NbdIoctl(NBD_SET_SOCK, (unsigned long)Socket);
  NbdIoctl(NBD_DO_IT, 0);
  NbdIoctl(NBD_CLEAR_QUE, 0);
  NbdIoctl(NBD_CLEAR_SOCK, 0);

  exit(0);
}


/* ------------------------------------------------------------------ */
/*  The synthetic FAT16 volume                                         */
/* ------------------------------------------------------------------ */

/*  Everything the host sees is generated from one linked list of
 *  entries.  An entry is a variable-length record: a fixed header
 *  followed by the path on the brick.
 *
 *      +0x00  u32         flags   bit 0 directory, bit 1 .uf2 view,
 *                                 bit 4 the entry is a container
 *      +0x04  u32         clusters number of 512 byte clusters it takes
 *      +0x08  struct stat         the real file's stat()
 *      +0x60  ptr         next    next entry in the listing
 *      +0x64  ptr         fat     chain used when laying out the FAT
 *      +0x68  ptr         child   first child, for a directory
 *      +0x6C  ptr         data    the node this entry belongs to
 *      +0x70  char        name[]  path on the brick, NUL terminated
 */
typedef struct FAT_ENTRY
{
  unsigned int         Flags;          /* +0x00                        */
  unsigned int         Clusters;       /* +0x04                        */
  struct stat          Stat;           /* +0x08                        */
  struct FAT_ENTRY    *Next;           /* +0x60                        */
  struct FAT_ENTRY    *FatNext;        /* +0x64                        */
  struct FAT_ENTRY    *Child;          /* +0x68                        */
  void                *Data;           /* +0x6C                        */
  char                 Name[1];        /* +0x70                        */
} FAT_ENTRY;

/*  A node in the generated volume: one file or directory as the host
 *  will see it, with the cluster range it occupies.
 *
 *      +0x00  u32   zero
 *      +0x04  u32   flags   0x10 once linked
 *      +0x08  u32   size    bytes on the volume
 *      +0x0C  u32   next    next free cluster
 *      +0x10  u32   first   first cluster of this node
 *      +0x14  u32   last    last cluster of this node
 *      +0x18  ptr   chain   next node of the same directory
 *      +0x1C  ptr   entry   the FAT_ENTRY it belongs to
 *      +0x20  char  short   8 byte base name
 *      +0x28  char  ext     3 byte extension
 *      +0x2C  char  name[]  full name
 */
typedef struct FAT_NODE
{
  unsigned int         Zero;           /* +0x00                        */
  unsigned int         Flags;          /* +0x04                        */
  unsigned int         Size;           /* +0x08                        */
  unsigned int         NextCluster;    /* +0x0C                        */
  unsigned int         FirstCluster;   /* +0x10                        */
  unsigned int         LastCluster;    /* +0x14                        */
  struct FAT_NODE     *Chain;          /* +0x18                        */
  FAT_ENTRY           *Entry;          /* +0x1C                        */
  char                 ShortName[8];   /* +0x20                        */
  char                 ShortExt[3];    /* +0x28                        */
  char                 Name[1];        /* +0x2C                        */
} FAT_NODE;

#define   ENTRY_HEADER       0x70
#define   FAT_IS_DIR         0x01
#define   FAT_IS_UF2         0x02
#define   FAT_IS_CONTAINER   0x10

/*  Sector layout of the generated volume.                             */
#define   SECTOR_SIZE        512
#define   SECTOR_FAT_FIRST   0x1FD
#define   SECTOR_FAT_LAST    0x200
#define   SECTOR_ROOT_FIRST  0x201

/*  UF2 block header, as the host expects to read it.                  */
#define   UF2_MAGIC_START0   0x0A324655   /*  "UF2\n"                    */
#define   UF2_MAGIC_START1   0x9E5D5157
#define   UF2_MAGIC_END      0x0AB16F30

/*  The volume's boot sector, kept in .rodata of the original.  It is
 *  written verbatim and the 55 AA signature is appended.
 */
extern const unsigned char  BootSector[0x3E];  /* [sym: DAT_0000ae48]  */

/*  The two chains the builder walks, and the cluster counter.         */
extern FAT_ENTRY  *FatList;                    /* [sym: DAT_00013910]  */
extern FAT_ENTRY  *RootList;                   /* [sym: DAT_0001390c]  */
extern FAT_ENTRY  *LastEntry;                  /* [sym: DAT_00013a40]  */
extern FAT_ENTRY  *RootEntry;                  /* [sym]                */
extern unsigned int FatClusterCounter;         /* [sym: DAT_00013340]  */

/*  Reply header the NBD client expects after a request.               */
extern unsigned char  NbdReplyHeader[0x10];    /* [sym: DAT_000138f8]  */
extern unsigned int   DispatchStatus;          /* [sym: DAT_000138fc]  */

/*  Request blocks for /dev/lms_usbdev: set the backing file, clear it. */
extern const unsigned char  BackingHeader[0x0D];   /* [sym: DAT_00013344] */
extern const unsigned char  BackingTrailer[8];     /* [sym: DAT_00013351] */
extern const unsigned char  ClearRequest[7];       /* [sym: DAT_00013359] */

/*  Where the real files live, and the .rbf just written by the host.  */
extern char        ProjectsPath[];             /* [sym: DAT_00013364]  */
extern char        LastWrittenRbf[];           /* [sym: DAT_00013914]  */

/*  Write accounting.                                                  */
extern int         ExpectedWrites;             /* [sym: DAT_000134dc]  */
extern int         WrittenCount;               /* [sym: DAT_000134e0]  */
extern unsigned char  WrittenMap[];            /* [sym: DAT_000134e4]  */
extern int         WriteRestarts;              /* [sym: DAT_000134d8]  */


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

static void  ServeRequest(void);
void         BuildSector(unsigned int Sector, unsigned char *Out);
void         WriteRequest(unsigned int Unused, unsigned int *Request);
void         AddRootText(FAT_ENTRY *Dir);
void         SetUniqueNames(FAT_ENTRY *Head);
FAT_ENTRY   *ReadDir(char *Path);
FAT_NODE    *NewNode(char *Name);
void        *NewEntryBlock(int Size);
void         AttachNode(FAT_ENTRY *Entry, FAT_NODE *Node);
void         AddFileEntry(char *Path, int Size);
void         AddDirEntry(char *Path, int Size);
char        *NormalisePath(char *Virtual);
void         ExpandName(char *Name, char *Out, int Count);
void         CopyShortName(char *Out, unsigned char *In, int Count);
unsigned char ShortNameChecksum(FAT_ENTRY *Entry);
int          IsNameChar(int Character);
int          SameBaseName(char *Left, char *Right);
int          ShortNameLength(char *Name);
void         MountTree(void);
void         SendStartMessage(void);
void         SendClearMessage(void);
void         NbdRead(unsigned int Lba, unsigned int Count);
void         NbdWrite(unsigned int Lba, unsigned int Count);
void         SplitDateTime(unsigned int Value, unsigned char *Date,
                           unsigned char *Time);

void         RestartHandler(int Signal);

/*  libc and kernel entry points.                                      */
extern int          ftruncate(int File, off_t Length);
extern unsigned int alarm(unsigned int Seconds);
extern void         exit(int Status);
extern void         __assert_fail(const char *Assertion, const char *File,
                                  unsigned int Line, const char *Function);


/* ------------------------------------------------------------------ */
/*  8.3 names                                                          */
/* ------------------------------------------------------------------ */

/*  Length of the base name, up to the dot.                            */
int ShortNameLength(char *Name)
{
  int  i;

  for (i = 0; (Name[i] != 0) && (Name[i] != '.'); i++)
  {
  }

  return i;
}


/*  Compare two names up to the dot: 1 when the bases match.           */
int SameBaseName(char *Left, char *Right)
{
  int   i = 0;
  char  A;
  char  B;

  for (;;)
  {
    A = Left[i];
    B = Right[i];

    if (((A == '.') || (A == 0)) && ((B == '.') || (B == 0)))
    {
      return 1;
    }

    if (A != B)
    {
      return 0;
    }

    i++;
  }
}


/*  Is <Character> allowed in an 8.3 name?  Letters, digits, '_' and '-'.
 */int IsNameChar(int Character)
{
  unsigned int  Index;

  if (Character == 0)
  {
    return 0;
  }

  Index = (unsigned int)(Character - 0x41);

  if (Index > 0x19)
  {
    Index = (unsigned int)(Character - 0x61);
  }

  if ((Index < 0x1A) || ((unsigned int)(Character - 0x30) < 10))
  {
    return 1;
  }

  return (strchr("_-", Character) != NULL);
}


/*  Copy <Count> characters into an 11 byte 8.3 field, one byte per
 *  character in UTF-16.  A character that is not allowed becomes '_', a
 *  run of them collapses to one, and a name that ends early is padded
 *  with 0xFF.
 */
void ExpandName(char *Name, char *Out, int Count)
{
  int  i;

  for (i = 0; i < Count; i++)
  {
    if (Name == NULL)
    {
      Out[0] = (char)0xFF;
      Out[1] = (char)0xFF;
    }
    else
    {
      Out[1] = 0;
      Out[0] = *Name;
      Name++;

      if (Out[0] == 0)
      {
        Name = NULL;
      }
    }

    Out += 2;
  }
}


/*  Copy a name into a fixed-width field, upper-casing what can be
 *  upper-cased and replacing the rest with '_'.
 */
void CopyShortName(char *Out, unsigned char *In, int Count)
{
  int   i;
  char  Character;

  for (i = 0; i < Count; i++)
  {
    Character = (char)*In;

    if (!IsNameChar((int)(unsigned char)Character))
    {
      if (*In == 0x2E)
      {
        In = (unsigned char *)".";
      }

      Out[i] = (*In == 0) ? ' ' : '_';

      while ((*In != 0) && !IsNameChar((int)*In))
      {
        In++;
      }
    }
    else
    {
      In++;
      Out[i] = (char)toupper((int)(unsigned char)Character);
    }
  }
}


/*  The checksum the long-name chain carries, over the 11 byte 8.3
 *  field.
 */
unsigned char ShortNameChecksum(FAT_ENTRY *Entry)
{
  unsigned int  Sum = 0;
  int           i;

  for (i = 0; i < 0xB; i++)
  {
    Sum = ((Sum >> 1) + (unsigned int)(unsigned char)Entry->Name[i]) & 0xFF;
    Sum = (Sum + Sum * 0x80) & 0xFF;
  }

  return (unsigned char)Sum;
}


/* ------------------------------------------------------------------ */
/*  Entries and nodes                                                  */
/* ------------------------------------------------------------------ */

/*  Allocate a zeroed entry with room for <Size> bytes of name.  The
 *  0x71 is the 0x70 header plus the terminator.
 */
void *NewEntryBlock(int Size)
{
  void  *Block = malloc((size_t)Size + 0x71);

  memset(Block, 0, (size_t)Size + 0x71);

  return Block;
}


/*  Allocate a node for <Name>: the short name and extension are filled
 *  in, and the full name is copied after them.
 */
FAT_NODE *NewNode(char *Name)
{
  FAT_NODE  *Node;
  size_t     Length;
  char      *Dot;

  Length = strlen(Name);

  Node = (FAT_NODE *)malloc(Length + 0x2D);
  memset(Node, 0, Length + 0x2D);

  Node->Zero        = 0;
  Node->Chain       = NULL;
  Node->NextCluster = (unsigned int)((Length + 0xD) / 0xD) + 1;

  strcpy(Node->Name, Name);

  CopyShortName(Node->ShortName, (unsigned char *)Name, 8);

  for (Dot = Name; (*Dot != 0) && (*Dot != '.'); Dot++)
  {
  }

  if (*Dot == '.')
  {
    Dot++;
  }
  else
  {
    Dot = "";
  }

  CopyShortName(Node->ShortExt, (unsigned char *)Dot, 3);

  return Node;
}


/*  Add an entry to the FAT list and extend the node's cluster range to
 *  cover it.
 */
void AttachNode(FAT_ENTRY *Entry, FAT_NODE *Node)
{
  FatClusterCounter += Entry->Clusters;

  if (RootList != NULL)
  {
    LastEntry->Next = Entry;
  }
  else
  {
    RootList = Entry;
  }

  LastEntry = Entry;

  if ((int)Node->FirstCluster < (int)Entry->Clusters)
  {
    Node->FirstCluster = Entry->Clusters;
  }

  if ((int)Node->LastCluster < (int)Entry->Clusters)
  {
    Node->LastCluster = Entry->Clusters;
  }

  Entry->Data = Node;

  Uf2Log("add cluster: flags=%d size=%d numcl=%d",
         (int)Entry->Flags, (int)Entry->Stat.st_size,
         (int)Entry->Clusters);
}


/*  Add a plain file: allocate a node, stat the file, attach it.       */
void AddFileEntry(char *Path, int Size)
{
  FAT_NODE  *Node;
  FAT_ENTRY *Entry;
  time_t     Now;
  int        Clusters;

  Node = NewNode(Path);

  Node->Size  = (unsigned int)Size;
  Node->Chain = FatList;
  FatList     = Node;

  Entry = (FAT_ENTRY *)NewEntryBlock((int)strlen(Path));

  if (stat(Path, &Entry->Stat) < 0)
  {
    Now = time(NULL);

    Entry->Stat.st_atime = Now;
    Entry->Stat.st_mtime = Now;
  }

  Entry->Flags = 0x10;

  strcpy(Entry->Name, Path);

  Clusters = Size + 0xFF;

  if (Clusters < 0)
  {
    Clusters = Size + 0x1FE;
  }

  Entry->Clusters     = (unsigned int)(Clusters >> 8);
  Entry->Stat.st_size = Size;

  AttachNode(Entry, Node);
}


/*  Add a directory: a file entry with the directory flag set.         */
void AddDirEntry(char *Path, int Size)
{
  AddFileEntry(Path, Size);

  RootList->Flags |= FAT_IS_DIR;
}


/*  The five folders the host sees, and where they really live.
 *
 *  Read out of .data at 0x13360: five 12-byte records of
 *  { char *Name; char *Path; u32 Flags; }, terminated by a null name.
 */
typedef struct
{
  char         *Name;
  char         *Path;
  unsigned int  Flags;
} VIRTUAL_ROOT;

static VIRTUAL_ROOT VirtualRoots[] =
{
  { "Projects",       "/mnt/ramdisk/prjs/BrkProg_SAVE", 2  },
  { "SD Card",        "/media/card/myapps",             2  },
  { "USB Stick",      "/media/usb/myapps",              2  },
  { "Temporary Logs", "/tmp/logs",                      16 },
  { "Permanent Logs", "/mnt/ramdisk/logs",              16 },
  { NULL,             NULL,                             0  },
};

/*  Flag of the last successful lookup, at 0x13a44.                     */
unsigned int VirtualFlags;                    /* [sym: DAT_00013a44]  */


/*  Map a path as the host sees it onto the brick's real filesystem.
 *
 *  Only the first component is a virtual folder; the rest is kept as is.
 *  Returns a pointer to a static buffer, or NULL if the first component
 *  is not one of the five.
 */
char *NormalisePath(char *Virtual)
{
  static char  Buffer[300];                  /* [sym: DAT_000133ac]  */
  char        *Rest;
  int          i;

  /*  Copy the first component, up to '/' or NUL.  */
  Rest = "";
  for (i = 0; i < 300; i++)
  {
    if ((Virtual[i] == 0) || (Virtual[i] == '/'))
    {
      Buffer[i] = 0;
      Rest = Virtual + i;
      break;
    }

    Buffer[i] = Virtual[i];
  }

  for (i = 0; ; i++)
  {
    if (VirtualRoots[i].Name == NULL)
    {
      return NULL;
    }

    if (strcmp(VirtualRoots[i].Name, Buffer) == 0)
    {
      break;
    }
  }

  strcpy(Buffer, VirtualRoots[i].Path);
  strcat(Buffer, Rest);

  VirtualFlags = VirtualRoots[i].Flags;

  return Buffer;
}


/*  Read a directory on the brick and build the entry list for it.
 *
 *  Every entry gets the full path, a stat() for mode and size, and a
 *  cluster count derived from the size: 256 bytes per cluster for
 *  directories, 512 for files.  Names longer than 0x96 bytes are
 *  dropped, which is what keeps the volume from growing without bound.
 */
FAT_ENTRY *ReadDir(char *Path)
{
  DIR           *Dir;
  struct dirent *Item;
  FAT_ENTRY     *Head = NULL;
  FAT_ENTRY     *Entry;
  char          *Base;
  unsigned int   Size;

  Base = NormalisePath(Path);

  Dir = opendir(Base);

  if (Dir == NULL)
  {
    return NULL;
  }

  while ((Item = readdir(Dir)) != NULL)
  {
    Entry = (FAT_ENTRY *)NewEntryBlock((int)strlen(Path) +
                                       (int)strlen(Item->d_name) + 1);

    Entry->Flags = FAT_IS_CONTAINER;
    Entry->Next  = Head;

    sprintf(Entry->Name, "%s/%s", Path, Item->d_name);

    if (stat(NormalisePath(Entry->Name), &Entry->Stat) < 0)
    {
      __assert_fail("err >= 0", "fat.c", 0x10C, "readDir");
    }

    if (((Entry->Stat.st_mode & 0xF000) == 0x8000) &&
        (strlen(Entry->Name) < 0x96))
    {
      Size = (unsigned int)Entry->Stat.st_size;

      if ((Entry->Flags & FAT_IS_CONTAINER) == 0)
      {
        Size = (Size + 0xFF) / 0x100;
      }
      else
      {
        Size = (Size + 0x1FF) / 0x200;
      }

      Entry->Clusters = Size;
      Head = Entry;
    }
    else
    {
      free(Entry);
    }
  }

  closedir(Dir);

  return Head;
}


/*  Make every base name unique by appending "~N".
 *
 *  FAT 8.3 names have no room for two files that differ only after the
 *  dot, and the brick's folders contain plenty of those.
 *
 *  NOTE ON FIDELITY: the disassembly of this function compares names at
 *  +0x20 of the entry and logs both of them, which does not line up with
 *  the +0x70 name offset used everywhere else.  Most likely the entry
 *  carries a second, short-name copy at +0x20 that nothing else touches.
 *  The collision handling below is reconstructed from the visible
 *  behaviour (append "~N", retry), not from a verified field layout.
 */
void SetUniqueNames(FAT_ENTRY *Head)
{
  FAT_ENTRY  *Entry;
  FAT_ENTRY  *Other;
  char        Suffix[20];
  int         Number;
  size_t      Length;

  for (Entry = Head; Entry != NULL; Entry = Entry->Next)
  {
    Number = 1;

    for (;;)
    {
      for (Other = Head; (Other != NULL) && (Other != Entry);
           Other = Other->Next)
      {
        if (SameBaseName(Other->Name, Entry->Name))
        {
          break;
        }
      }

      if ((Other == NULL) || (Other == Entry))
      {
        Uf2Log("setname: %s [%s] cl=%s @ %d sz=%d dents=%d",
               Entry->Name, Entry->Name,
               (Entry->Data != NULL) ? (char *)Entry->Data + 0x2C
                                     : "(no data)",
               (int)Entry->Flags, (int)Entry->Clusters,
               (int)Entry->Stat.st_size);
        break;
      }

      sprintf(Suffix, "~%d", Number);
      Length = strlen(Suffix);
      Number++;

      memcpy((char *)Entry + (0x28 - Length), Suffix, Length);
    }
  }
}


/*  Build the node tree for one directory.
 *
 *  Each entry becomes a node.  A .uf2 view gets its size from the cluster
 *  count, a plain file from its stat size.  Files that share a base name
 *  with a .uf2 are marked (flag 0x08) and folded into the same node, so
 *  the host sees one entry instead of two.
 *
 *  NOTE ON FIDELITY: the traversal, the size rules and the folding of
 *  same-named files are read from the dump.  The two locals that track
 *  the overall cluster range are reproduced as written; their exact
 *  meaning is inferred from where they end up.
 */
void AddRootText(FAT_ENTRY *Dir)
{
  FAT_ENTRY  *Entry;
  FAT_ENTRY  *Other;
  FAT_NODE   *Node;
  FAT_NODE   *Root;
  char       *Name;
  char        Path[256];
  size_t      Length;
  unsigned int Total = 0;
  unsigned int High = 0;
  unsigned int Low = 0;
  int          First = 0;

  for (Entry = ReadDir(Dir->Name); Entry != NULL; Entry = Entry->Next)
  {
    if ((Entry->FatNext != NULL) || (Entry == RootEntry))
    {
      continue;
    }

    Name = strchr(Entry->Name, '/');

    if (Name != NULL)
    {
      Name++;
    }
    else
    {
      Name = Entry->Name;
    }

    Length = strlen(Name);

    if ((Entry->Flags & FAT_IS_UF2) != 0)
    {
      memcpy(Path, Name, Length);
      strcpy(Path + Length, ".uf2");
      Name = Path;
    }

    Node = NewNode(Name);

    if ((Entry->Flags & FAT_IS_UF2) != 0)
    {
      Node->Size = Entry->Clusters << 9;
    }
    else
    {
      Node->Size = (unsigned int)Entry->Stat.st_size;
    }

    Node->Chain = (FAT_NODE *)Low;
    Node->Entry = Entry;

    Low = Node->NextCluster;

    AttachNode(Entry, Node);

    if ((Entry->Flags & FAT_IS_UF2) != 0)
    {
      for (Other = Entry->Next; Other != NULL; Other = Other->Next)
      {
        if (SameBaseName(Entry->Name, Other->Name))
        {
          Other->Flags |= 0x08;
          Node->Size   += Other->Clusters * 0x200;

          AttachNode(Other, Node);
        }
      }
    }

    if (First == 0)
    {
      First = (int)Node->LastCluster;
      Low   = Node->FirstCluster;
    }
    else
    {
      if (First < (int)Node->LastCluster)
      {
        First = (int)Node->LastCluster;
      }

      if (Node->FirstCluster <= Low)
      {
        Low = Node->FirstCluster;
      }
    }

    Total += Low;
  }

  if (Total == 0)
  {
    return;
  }

  SetUniqueNames((FAT_ENTRY *)Node);

  Root = NewNode(Dir->Name);

  Node = (FAT_NODE *)NewEntryBlock(0);

  Node->Size        = (Total + 0x10) / 0x10;
  Node->Chain       = (FAT_NODE *)Low;
  Root->Entry       = (FAT_ENTRY *)Node;

  AttachNode((FAT_ENTRY *)Node, Root);

  Root->Flags        = 0x10;
  Root->Chain        = FatList;
  Root->LastCluster  = High;
  FatList            = Root;
  Root->FirstCluster = Low;
}


/* ------------------------------------------------------------------ */
/*  Sector generation                                                  */
/* ------------------------------------------------------------------ */

/*  Generate one 512 byte sector of the volume.
 *
 *  Sector 0 is the boot sector.  Sectors 0x1FD..0x200 are the FAT, which
 *  is synthesised from the cluster counts rather than stored.  From
 *  0x201 on comes the root directory: first the synthetic files, then
 *  one entry per real file, with long names expressed as a chain of 0x0F
 *  records before the 8.3 record.
 *
 *  .rbf files are presented as .uf2: the sector is filled with the UF2
 *  block header and the payload is read straight out of the .rbf, so the
 *  conversion happens as the host reads the disk.
 *
 *  NOTE ON FIDELITY: the sector numbering, the boot sector, the FAT area,
 *  the root directory start, the UF2 magic words and the long-name chain
 *  are read directly from the dump and are reliable.  The exact cluster
 *  numbering inside the FAT area is inferred: the dump walks it with a
 *  running counter whose start depends on the sector.
 */
void BuildSector(unsigned int Sector, unsigned char *Out)
{
  FAT_ENTRY     *Entry;
  FAT_ENTRY     *Dir;
  unsigned char *Cursor;
  unsigned int   Index;
  unsigned int   Slot;
  int            File;
  ssize_t        Got;
  char          *Path;

  memset(Out, 0, SECTOR_SIZE);

  /*  Sector 0: the boot sector.  */
  if (Sector == 0)
  {
    memcpy(Out, BootSector, 0x3E);

    Out[0x1FE] = 0x55;
    Out[0x1FF] = 0xAA;
    return;
  }

  if (Sector > 0x1FC)
  {
    if (Sector <= SECTOR_FAT_LAST)
    {
      /*  The FAT area.  Two bytes per cluster, the first pair marking
       *  the media; the rest are filled below from the cluster counts.
       */
      Index = (Sector - SECTOR_FAT_FIRST) * 0x100;
      Dir   = FatList;
    }
    else
    {
      /*  Root directory and the files below it.  Each entry claims
       *  <Clusters> sectors; skip whole entries until the wanted sector
       *  falls inside one.
       */
      Index = Sector - SECTOR_ROOT_FIRST;
      Dir   = RootList;

      while (Dir != NULL)
      {
        if ((int)Index < (int)Dir->Clusters)
        {
          break;
        }

        Index -= Dir->Clusters;
        Dir    = Dir->FatNext;
      }

      if (Dir == NULL)
      {
        return;
      }

      Entry = Dir->Child;
      goto Fill;
    }
  }
  else
  {
    unsigned int  Cluster = (Sector - 1) * 0x100;

    Cursor = Out;

    if ((int)Cluster < 0)
    {
      Cursor[0] = 0xF0;
      Cursor[1] = 0xFF;
      Cursor   += 2;
      Cluster  += 1;
    }

    if ((int)(Cluster + 1) > 0xFF)
    {
      return;
    }

    Entry = FatList;

    for (;;)
    {
      if (Entry == NULL)
      {
        return;
      }

      for (Index = 0; Index + 1 < Entry->Clusters; Index++)
      {
        if ((int)Cluster >= 0)
        {
          *(unsigned short *)Cursor = (unsigned short)(Cluster + 2);
          Cursor += 2;
        }

        Cluster++;

        if (Cluster > 0xFF)
        {
          return;
        }
      }

      if (Cluster >= 0)
      {
        *(unsigned short *)Cursor =
            (unsigned short)(((Entry->Child != NULL) &&
                              ((Entry->Child->Flags & 0x08) != 0))
                             ? 0xFFFF : (unsigned short)(Cluster + 1));
        Cursor += 2;
      }

      Cluster++;

      if (Cluster > 0xFF)
      {
        return;
      }

      Entry = Entry->FatNext;
    }
  }

  return;

Fill:
  /*  One sector of a directory: a run of 32 byte records.  A name longer
   *  than 0x0C characters is written as a chain of 0x0F records followed
   *  by the 8.3 record, which is what makes the brick's folder names
   *  readable on the host.
   */
  Cursor = Out;
  Slot   = Index * 0x10;

  for (; Entry != NULL; Entry = Entry->Next)
  {
    if (Slot == 0)
    {
      if ((Entry->Flags & 0x01) != 0)
      {
        /*  A container: read the file straight off the brick.  */
        memset(Cursor, 0x0A, SECTOR_SIZE);

        Path = (Entry->Name[0] != '/') ? NormalisePath(Entry->Name)
                                       : Entry->Name;

        File = open(Path, O_RDONLY);

        if (File >= 0)
        {
          lseek(File, (off_t)Index << 9, SEEK_SET);
          read(File, Cursor, SECTOR_SIZE);
          close(File);
        }

        return;
      }

      if ((Entry->Flags & FAT_IS_UF2) != 0)
      {
        /*  A .rbf presented as .uf2.  */
        Cursor[0x00] = 0x55;                  /*  "UF2\n"              */
        Cursor[0x01] = 0x46;
        Cursor[0x02] = 0x32;
        Cursor[0x03] = 0x0A;

        Cursor[0x04] = 0x57;                  /*  magic1               */
        Cursor[0x05] = 0x51;
        Cursor[0x06] = 0x5D;
        Cursor[0x07] = 0x9E;

        Cursor[0x1FC] = 0x30;                 /*  magic end            */
        Cursor[0x1FD] = 0x6F;
        Cursor[0x1FE] = 0xB1;
        Cursor[0x1FF] = 0x0A;

        Cursor[0x08] = 0x00;                  /*  flags                */
        Cursor[0x09] = 0x10;
        Cursor[0x0A] = 0x00;
        Cursor[0x0B] = 0x00;

        *(unsigned int *)(Cursor + 0x14) =
            (unsigned int)((2 - *(int *)Entry->Data) +
                           (Sector - SECTOR_ROOT_FIRST));
        *(unsigned int *)(Cursor + 0x18) =
            (unsigned int)Entry->Stat.st_size / SECTOR_SIZE;
        *(unsigned int *)(Cursor + 0x0C) = Index << 8;
        *(unsigned int *)(Cursor + 0x1C) = Entry->Clusters;

        Cursor[0x10] = 0;
        Cursor[0x11] = 1;
        Cursor[0x12] = 0;
        Cursor[0x13] = 0;

        File = open(NormalisePath(Entry->Name), O_RDONLY);

        if (File < 0)
        {
          Cursor[0x10] = 0xFF;
          Cursor[0x11] = 0xFF;
          Cursor[0x12] = 0xFF;
          Cursor[0x13] = 0xFF;
        }
        else
        {
          lseek(File, *(off_t *)(Cursor + 0x0C), SEEK_SET);
          Got = read(File, Cursor + 0x20, 0x100);
          *(int *)(Cursor + 0x10) = (int)Got;
          close(File);
        }

        if ((0x1DB - strlen(Entry->Name)) <=
            *(unsigned int *)(Cursor + 0x10))
        {
          return;
        }

        Cursor += *(unsigned int *)(Cursor + 0x10) + 0x20;
      }

      strcpy((char *)Cursor, Entry->Name);
      return;
    }

    if ((int)Slot < 0x10)
    {
      if ((Index + 1) == Entry->Clusters)
      {
        memcpy(Cursor, Entry->Name, 0x0B);

        Cursor[0x0B] = 0x00;
        Cursor[0x1C] = 0x00;
        Cursor[0x1D] = 0x00;
        Cursor[0x1E] = 0x00;
        Cursor[0x1F] = 0x00;
        Cursor[0x1A] = 0x00;
        Cursor[0x1B] = 0x00;

        *(unsigned short *)(Cursor + 0x18) = 0;
        *(unsigned short *)(Cursor + 0x16) = 0;
        *(unsigned short *)(Cursor + 0x10) = 0;
        *(unsigned short *)(Cursor + 0x0E) = 0;
      }
      else
      {
        Cursor[0x00] = (unsigned char)(Index + 1);

        if (Index == 0)
        {
          Cursor[0x00] |= 0x40;
        }

        Cursor[0x0B] = 0x0F;
        Cursor[0x0C] = 0x00;
        Cursor[0x0D] = ShortNameChecksum(Entry);
        Cursor[0x1B] = 0x00;
        Cursor[0x1A] = 0x00;

        ExpandName(Entry->Name, (char *)Cursor + 1, 5);
        ExpandName(Entry->Name + 13, (char *)Cursor + 0x0E, 6);
        ExpandName(Entry->Name + 26, (char *)Cursor + 0x1C, 2);
      }
    }

    Cursor += 0x20;
    Slot++;
  }
}


/* ------------------------------------------------------------------ */
/*  Host writes                                                        */
/* ------------------------------------------------------------------ */

/*  Handle a write from the host.
 *
 *  A request carries the target offset and length, and the payload
 *  starts eight bytes into the request block.  The path is resolved
 *  against the projects folder, the parent directory is created if it is
 *  missing, and the file is opened, truncated to the final size and
 *  written at the given offset.  Writing a .rbf also records the path so
 *  the restart handler can reload it.
 *
 *  Progress is tracked per block so the same block written twice is only
 *  counted once; when the expected number of blocks has arrived the
 *  brick signals itself and restarts into the new program.
 *
 *  NOTE ON FIDELITY: the request field offsets, the two magic tags, the
 *  restart semantics, the block accounting and the .rbf bookkeeping are
 *  read directly from the dump.  The path resolution has one branch whose
 *  condition the decompiler flattened; it is reproduced as written but
 *  should be treated as approximate.
 */
void WriteRequest(unsigned int Unused, unsigned int *Request)
{
  unsigned char *Payload;
  char          *Slash;
  char          *Last;
  char          *Name;
  char           Path[256];
  size_t         Length;
  int            File;
  unsigned int   Block;
  unsigned int   Bit;
  unsigned int   Total;

  (void)Unused;

  /*  The two magic words that mean "restart now".  */
  if ((Request[0] == 0x20DA6D81) && (Request[1] == 0x747E09D4))
  {
    Uf2Log("restart req, #wr=%d", WriteRestarts);

    if (WriteRestarts != 0)
    {
      exit(0);
    }

    return;
  }

  WriteRestarts++;

  if ((Request[0] != UF2_MAGIC_START0) || (Request[1] != UF2_MAGIC_START1) ||
      (Request[0x7F] != UF2_MAGIC_END))
  {
    return;
  }

  Payload = (unsigned char *)((char *)Request + Request[4] + 0x20);

  Request[0x1FB / 4] &= ~0xFFU;

  Length = 0;

  if (Request[4] < 0x1D3)
  {
    Length = strlen((char *)Payload);
  }

  if (((Request[2] & 0x1000) != 0) && (Request[7] <= 0x4000000) &&
      (Length >= 1) && (Request[7] > Request[3]) && (Length <= 0x96))
  {
    Slash = strchr((char *)Payload, '/');
    Last  = strrchr((char *)Payload, '/');

    Name = (Last != NULL) ? Last + 1 : (char *)Payload;

    Length = strlen(Name);

    sprintf(Path, "%s/%s", ProjectsPath, Name);

    if ((Slash != NULL) && (Name == Slash + 1))
    {
      char *Normalised = NormalisePath((char *)Payload);

      if (Normalised != NULL)
      {
        strcpy(Path, Normalised);
      }
    }

    Last = strrchr(Path, '/');

    if (Last != NULL)
    {
      *Last = 0;
      mkdir(Path, 0777);
      *Last = '/';
    }

    File = open(Path, O_WRONLY | O_CREAT, 0777);

    if (File < 0)
    {
      /*  The binary compares errno with 26 (ETXTBSY): the target is being
       *  executed, which is normal when overwriting a running .rbf.  The
       *  fix is to unlink it and create a new one.
       */
      if (errno != ETXTBSY)
      {
        goto Account;
      }

      unlink(Path);

      File = open(Path, O_WRONLY | O_CREAT, 0777);

      if (File < 0)
      {
        goto Account;
      }
    }

    ftruncate(File, Request[7]);
    lseek(File, Request[3], SEEK_SET);
    write(File, Request + 2, Request[4]);
    close(File);

    Length = strlen(Path);

    if ((Length > 4) && (strcmp(Path + (Length - 4), ".rbf") == 0))
    {
      strcpy(LastWrittenRbf, Path);
    }
  }

Account:
  Total = Request[6];

  if (Total != 0)
  {
    if (ExpectedWrites != (int)Total)
    {
      if ((Total < 8000) && (ExpectedWrites == 0))
      {
        ExpectedWrites = (int)Total;
      }
      else
      {
        ExpectedWrites = -1;
      }
    }

    Block = Request[5];

    if (Block < 8000)
    {
      Bit = 1U << (Block & 7);

      if ((Bit & WrittenMap[Block >> 3]) == 0)
      {
        WrittenCount++;
        WrittenMap[Block >> 3] |= (unsigned char)Bit;

        Uf2Log("write %d/%d #%d", WrittenCount, ExpectedWrites, Block);
      }

      if (WrittenCount >= ExpectedWrites)
      {
        if (LastWrittenRbf[0] != 0)
        {
          SendClearMessage();
        }

        signal(SIGALRM, RestartHandler);
        alarm(1);
      }
    }
  }
}


/* ------------------------------------------------------------------ */
/*  Messages to the host                                               */
/*                                                                     */
/*  These two functions do NOT pick the mass-storage backing file.  They */
/*  build a small block and hand it to /dev/lms_usbdev with ioctl        */
/*  0x4400746C, which (see Device1Ioctl in d_usbdev) copies 0x400 bytes  */
/*  into usb_char_buffer_out -- the USB character device's output        */
/*  buffer, i.e. bytes sent FROM the brick TO the host.                 */
/*                                                                     */
/*  So they are the tail of the write protocol: once the host has        */
/*  written a whole .rbf, the brick tells it what was written.  The      */
/*  payload is [u16 length][0x0D header][path][8 trailer]; the exact     */
/*  meaning of the header bytes is not decoded here.                     */
/* ------------------------------------------------------------------ */

/*  0x97f0.  Sent from the SIGALRM handler below, just before the        */
/*  process exits, carrying the path of the .rbf that was written.       */
void SendStartMessage(void)
{
  unsigned char  Block[1024];
  int            File;
  size_t         Length;

  memset(Block, 0, 0x400);

  File = open("/dev/lms_usbdev", O_RDWR);

  memcpy(Block, BackingHeader, 0x0D);
  strcpy((char *)Block + 0x0D, LastWrittenRbf);

  Length = strlen(LastWrittenRbf);

  memcpy(Block + 0x0D + Length, BackingTrailer, 8);

  Block[0] = (unsigned char)(Length + 0x13);
  Block[1] = (unsigned char)((Length + 0x13) >> 8);

  ioctl(File, 0x4400746C, Block);
  close(File);
}


/*  0x98cc.  Sent from WriteRequest when the expected number of blocks    */
/*  has arrived, before the restart.  A fixed 7-byte request.             */
void SendClearMessage(void)
{
  unsigned char  Block[1028];
  int            File;

  memset(Block, 0, 0x400);

  memcpy(Block, ClearRequest, 7);

  File = open("/dev/lms_usbdev", O_RDWR);

  ioctl(File, 0x4400746C, Block);
  close(File);
}


/*  0x98a8.  The SIGALRM handler installed by WriteRequest: one second    */
/*  after the last block arrives, tell the host (if a .rbf was written)   */
/*  and exit, which makes the supervisor restart the daemon.              */
void RestartHandler(int Signal)
{
  (void)Signal;

  if (LastWrittenRbf[0] != 0)
  {
    SendStartMessage();
  }

  exit(0);
}


/* ------------------------------------------------------------------ */
/*  NBD request handling                                               */
/* ------------------------------------------------------------------ */

/*  Serve a read: reply header, then one sector at a time.             */
void NbdRead(unsigned int Lba, unsigned int Count)
{
  unsigned char  Buffer[NBD_BLOCK_SIZE];
  unsigned int   i;

  Uf2Log("read @%d len=%d", (int)Lba, (int)Count);

  DispatchStatus = 0;

  WriteAll(SocketFd, NbdReplyHeader, 0x10);

  for (i = 0; i < Count; i++)
  {
    BuildSector(Lba + i, Buffer);
    WriteAll(SocketFd, Buffer, NBD_BLOCK_SIZE);
  }
}


/*  Serve a write: one sector at a time, then the reply.               */
void NbdWrite(unsigned int Lba, unsigned int Count)
{
  unsigned char  Buffer[NBD_BLOCK_SIZE + 4];
  unsigned int   i;

  Uf2Log("write @%d len=%d", (int)Lba, (int)Count);

  for (i = 0; i < Count; i++)
  {
    ReadAll(SocketFd, Buffer, NBD_BLOCK_SIZE);
    WriteRequest(i + Lba, (unsigned int *)Buffer);
  }

  DispatchStatus = 0;

  WriteAll(SocketFd, NbdReplyHeader, 0x10);
}


/*  Read one request and act on it.  The reply header is built once and
 *  reused, which is why it lives in a global.
 */
static void ServeRequest(void)
{
  struct nbd_request  Request;
  unsigned int        Type;
  unsigned int        Length;
  unsigned long long  From;

  ReadAll(SocketFd, &Request, sizeof(Request));

  if (Request.Magic != NBD_REQUEST_MAGIC)
  {
    Uf2Log("<4>bad request magic %08X", Request.Magic);
    exit(1);
  }

  Length = Swap32(Request.Length);
  From   = Swap64(Request.From);

  if ((Length & 511) != 0)
  {
    Uf2Log("<4>length not a multiple of 512: %d", Length);
    exit(1);
  }

  if ((From & 511) != 0)
  {
    Uf2Log("<4>offset not a multiple of 512: %llu", From);
    exit(1);
  }

  /*  The reply header is built once, in the standard NBD order:
   *  magic at +0, error at +4, handle at +8.  The binary sets
   *  DAT_000138f8 = 0x67446698 (magic), zeroes DAT_000138fc (error) and
   *  copies the 8 request bytes to DAT_00013900 (handle).
   */
  *(unsigned int *)(NbdReplyHeader + 0)  = NBD_REPLY_MAGIC;
  *(unsigned int *)(NbdReplyHeader + 4)  = 0;
  memcpy(NbdReplyHeader + 8, &Request.Handle, 8);

  Type = Swap32(Request.Type);

  switch (Type)
  {
    case NBD_CMD_READ:
      NbdRead((unsigned int)(From / NBD_BLOCK_SIZE),
              Length / NBD_BLOCK_SIZE);
      break;

    case NBD_CMD_WRITE:
      NbdWrite((unsigned int)(From / NBD_BLOCK_SIZE),
               Length / NBD_BLOCK_SIZE);
      break;

    case NBD_CMD_DISC:
      return;

    default:
      Uf2Log("<4>invalid cmd: %d", Type);
      exit(1);
  }
}


/* ------------------------------------------------------------------ */
/*  The daemon                                                         */
/* ------------------------------------------------------------------ */

/*  Serve until the client disconnects.
 *
 *  The socket pair connects this process to the kernel NBD driver: the
 *  child hands one end to the driver and blocks in NBD_DO_IT, this
 *  process answers on the other end.
 */
void RunNbd(void)
{
  int  Pair[2];

  MountTree();

  if (socketpair(AF_UNIX, SOCK_STREAM, 0, Pair) < 0)
  {
    __assert_fail("err >= 0", "main.c", 0x80, "runNBD");
  }

  NbdFd = open(NBD_DEVICE, O_RDWR);

  if (NbdFd < 0)
  {
    __assert_fail("nbd >= 0", "main.c", 0x83, "runNBD");
  }

  NbdIoctl(NBD_SET_BLKSIZE, NBD_BLOCK_SIZE);
  NbdIoctl(NBD_SET_SIZE_BLOCKS, NBD_SIZE_BLOCKS);
  NbdIoctl(NBD_SET_SIZE, NBD_SIZE_BLOCKS * NBD_BLOCK_SIZE);
  NbdIoctl(NBD_CLEAR_SOCK, 0);

  if (fork() == 0)
  {
    close(Pair[0]);

    NbdChild(Pair[1]);
  }

  if (open(NBD_DEVICE, O_RDONLY) == -1)
  {
    __assert_fail("fd != -1", "main.c", 0x8E, "runNBD");
  }

  close(SpareFd);
  SocketFd = Pair[0];

  DispatchStatus = 0;

  for (;;)
  {
    ServeRequest();
  }
}


/*  Restart the NBD server whenever it dies, toggling the LUN around it.
 *
 *  This loop is why the drive takes so long to show up and why it
 *  disappears and comes back: SetLunActive(0) makes d_usbdev drop the
 *  USB connection, so the host re-enumerates everything.
 */
void Supervisor(int Argc, char **Argv)
{
  pid_t  Child;
  int    Status;
  int    Wait;
  int    Exit;
  int    Signal;

  daemon(0, 1);

  if (Argc > 1)
  {
    *(char **)&ProjectsPath = Argv[1];
  }

  for (;;)
  {
    Child = fork();

    if (Child == 0)
    {
      break;
    }

    sleep(1);
    SetLunActive(1);

    Status = 0;
    waitpid(Child, &Status, 0);

    SetLunActive(0);

    Exit   = -1;
    Signal = Status & 0x7F;

    if ((Signal == 0) && ((Status & 0xFF00) == 0))
    {
      Wait = 2;
    }
    else
    {
      if (Signal == 0)
      {
        Exit = (Status & 0xFF00) >> 8;
      }

      /*  A child that died on a signal or exited non-zero is retried
       *  after a longer pause, and logged: this is the only trace of
       *  a crashed NBD server.
       */
      Uf2Log("abnormal child return, %d, exit: %d, signal: %d",
             (int)Child, Exit, (Signal == 0) ? -1 : Signal);

      Wait = 5;
    }

    sleep((unsigned int)Wait);
  }

  RunNbd();

  exit(0);
}


/* ------------------------------------------------------------------ */
/*  Small remaining helpers                                            */
/* ------------------------------------------------------------------ */

/*  Split a 32 bit value into the two 16 bit halves a directory record
 *  uses for the date and the time.
 */
void SplitDateTime(unsigned int Value, unsigned char *Date,
                   unsigned char *Time)
{
  *(unsigned short *)Time = (unsigned short)(Value & 0xFFFF);
  *(unsigned short *)Date = (unsigned short)(Value >> 16);
}


/*  Mount the synthetic tree: the root plus the folders the host sees.
 *  Called once before the NBD loop starts.
 */
void MountTree(void)
{
  RootEntry = (FAT_ENTRY *)NewEntryBlock(0);

  RootEntry->Flags = FAT_IS_DIR | FAT_IS_CONTAINER;

  strcpy(RootEntry->Name, "/");

  AddRootText(RootEntry);
}


/* ------------------------------------------------------------------ */
/*  What is here and what is not                                       */
/*                                                                     */
/*  Transcribed in this file:                                          */
/*                                                                     */
/*    the volume                                                        */
/*      ReadDir                 312   build the entry list             */
/*      SetUniqueNames          212   "~N" disambiguation              */
/*      AddRootText             520   node tree, .uf2 folding          */
/*      BuildSector            1172   one 512 byte sector              */
/*      WriteRequest            852   host write, progress, restart    */
/*      NewNode/AttachNode/AddFileEntry/AddDirEntry/NormalisePath      */
/*      ExpandName/CopyShortName/ShortNameChecksum/IsNameChar          */
/*      SameBaseName/ShortNameLength/NewEntryBlock                     */
/*                                                                     */
/*    the transport                                                     */
/*      RunNbd                  728   NBD setup and request loop       */
/*      ServeRequest                  read / serve / reply             */
/*      NbdRead / NbdWrite            the two request bodies           */
/*      Supervisor              204   fork/waitpid restart loop        */
/*      SetBackingFile / ClearBackingFile                              */
/*      Uf2Log, SetLunActive, Swap32/64, WriteAll/ReadAll, NbdIoctl    */
/*      MountTree, SplitDateTime                                       */
/*                                                                     */
/*  The generated volume is what makes the brick show up as a drive.   */
/*  Its interesting property is that nothing is stored: every sector is */
/*  built when the host asks for it, so the contents are always current */
/*  and the volume takes no space on the brick.                         */
/*                                                                     */
/*  .rbf files are presented as .uf2, and a .uf2 written by the host is */
/*  stored back as .rbf.  That translation, in BuildSector and          */
/*  WriteRequest, is the whole of the MakeCode support.                 */
