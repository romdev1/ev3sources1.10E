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
 *       Stick, Temporary Logs, Permanent Logs, dmesg.txt) whose files
 *       are reads of the real filesystem on the brick;
 *
 *    2. it serves that image over NBD on /dev/nbd0, so d_usbdev can
 *       export it as a USB mass storage LUN.
 *
 *  The supervisor loop is what makes the drive appear late and drop out:
 *  every NBD restart it disables the LUN, waits, then re-enables it,
 *  which makes the host re-enumerate the whole device.  See
 *  docs/MODS.md for the patch that changes that.
 *
 *  Scope: the supervisor, the NBD transport, the logging and the FAT
 *  name helpers are transcribed.  The directory/FAT builder is declared
 *  and called as the original does; its size is listed at the end.
 */

#include  <stdarg.h>
#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <errno.h>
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
  unsigned int   Magic;
  unsigned int   Type;
  unsigned char  Handle[8];
  unsigned long long From;
  unsigned int   Length;
};

struct nbd_reply
{
  unsigned int   Magic;
  unsigned int   Error;
  unsigned char  Handle[8];
};

#define   NBD_REQUEST_MAGIC   0x25609513
#define   NBD_REPLY_MAGIC     0x67446698

#define   NBD_CMD_READ        0
#define   NBD_CMD_WRITE       1
#define   NBD_CMD_DISC        2


/* ------------------------------------------------------------------ */
/*  State                                                              */
/* ------------------------------------------------------------------ */

int   NbdFile    = -1;          /* [sym: the open /dev/nbd0]          */
int   SocketFd   = -1;          /* [sym]                              */
int   SpareFd    = -1;          /* [sym]                              */
int   NbdFd      = -1;          /* [sym]                              */


/* ------------------------------------------------------------------ */
/*  Logging                                                            */
/* ------------------------------------------------------------------ */

/*  Write one line to /dev/kmsg.  A message that already starts with
 *  '<' carries its own priority, everything else is logged at level 6.
 */
void Uf2Log(const char *Format, ...)
{
  char     Line[512];
  char     Out[512];
  va_list  Args;
  int      File;
  int      Length;

  va_start(Args, Format);
  vsnprintf(Line, sizeof(Line), Format, Args);
  va_end(Args);

  if (Line[0] == '<')
  {
    snprintf(Out, sizeof(Out), "%s\n", Line);
  }
  else
  {
    snprintf(Out, sizeof(Out), "<6>%s\n", Line);
  }

  Length = (int)strlen(Out);

  File = open("/dev/kmsg", O_WRONLY);

  if (File >= 0)
  {
    write(File, Out, Length);
    close(File);
  }
}


/* ------------------------------------------------------------------ */
/*  Small helpers                                                      */
/* ------------------------------------------------------------------ */

/*  Enable or disable the USB mass storage LUN.  Writing 0 makes
 *  d_usbdev disconnect from the bus, which is exactly the "the drive
 *  just vanished" the user sees.
 */
void SetLunActive(int Active)
{
  int  File;

  File = open(LUN_ACTIVE_PATH, O_WRONLY);

  if (File >= 0)
  {
    write(File, Active ? "1" : "0", 1);
    close(File);
  }
}


/*  Byte-order swap of a 32 bit word: NBD speaks big endian.  */
unsigned int Swap32(unsigned int Value)
{
  return ((Value & 0xFF000000u) >> 24) |
         ((Value & 0x00FF0000u) >> 8)  |
         ((Value & 0x0000FF00u) << 8)  |
         ((Value & 0x000000FFu) << 24);
}


unsigned long long Swap64(unsigned long long Value)
{
  return ((unsigned long long)Swap32((unsigned int)Value) << 32) |
         Swap32((unsigned int)(Value >> 32));
}


/*  write() that insists on finishing.  */
void WriteAll(int File, void *Buffer, size_t Length)
{
  char     *Ptr = (char *)Buffer;
  ssize_t   Done;

  while (Length != 0)
  {
    Done = write(File, Ptr, Length);

    if (Done < 0)
    {
      Uf2Log("<4>write failed on fd:%d", File);
      exit(1);
    }

    Ptr    += Done;
    Length -= (size_t)Done;
  }
}


void ReadAll(int File, void *Buffer, size_t Length)
{
  char     *Ptr = (char *)Buffer;
  ssize_t   Done;

  while (Length != 0)
  {
    Done = read(File, Ptr, Length);

    if (Done < 0)
    {
      Uf2Log("<4>read failed on fd:%d", File);
      exit(1);
    }

    Ptr    += Done;
    Length -= (size_t)Done;
  }
}


/*  Issue one NBD ioctl and die if the kernel refuses.  */
void NbdIoctl(int Request, unsigned long Arg)
{
  if (ioctl(NbdFd, Request, Arg) < 0)
  {
    Uf2Log("<4>ioctl(%ud) failed [%s]", Request, strerror(errno));
    exit(1);
  }
}


/*  Allocate a zeroed buffer with room for a directory entry header.  */
void *AllocEntry(int NameLength)
{
  void  *Block = malloc((size_t)NameLength + 0x71);

  memset(Block, 0, (size_t)NameLength + 0x71);

  return Block;
}


/* ------------------------------------------------------------------ */
/*  8.3 name handling                                                  */
/* ------------------------------------------------------------------ */

/*  Length of the base name, up to the dot.  */
int BaseNameLength(char *Name)
{
  int  i;

  for (i = 0; (Name[i] != 0) && (Name[i] != '.'); i++)
  {
  }

  return i;
}


/*  Compare two names up to the dot.  */
int CompareBaseName(char *Left, char *Right)
{
  int  i = 0;
  char A;
  char B;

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


/*  Expand a name into the 11 byte padded 8.3 form, one byte per
 *  character in UTF-16, which is what the FAT directory expects.  A
 *  name that runs out early is padded with 0xFF.
 */
void ExpandName(char *Name, char *Out, int Count)
{
  int   i;
  char  Character;

  for (i = 0; i < Count; i++)
  {
    if (Name == NULL)
    {
      Out[0] = (char)0xFF;
      Out[1] = (char)0xFF;
    }
    else
    {
      Character = *Name;
      Out[1] = 0;
      Out[0] = Character;

      Name++;

      if (Character == 0)
      {
        Name = NULL;
      }
    }

    Out += 2;
  }
}


/*  The 11 byte checksum FAT uses to tie a long name to its short one. */
unsigned int NameChecksum(char *Name)
{
  unsigned int  Sum = 0;
  int           i;

  for (i = 0; i < 11; i++)
  {
    Sum = ((unsigned int)(unsigned char)Name[i] + (Sum >> 1)) & 0xFF;
    Sum = (Sum + Sum * 0x80) & 0xFF;
  }

  return Sum;
}


/*  Is this character allowed in a FAT name?  */
int IsNameChar(int Character)
{
  unsigned int  Offset;

  if (Character == 0)
  {
    return 0;
  }

  Offset = (unsigned int)(Character - 0x41);

  if (Offset > 0x19)
  {
    Offset = (unsigned int)(Character - 0x61);
  }

  if ((Offset < 0x1A) || ((unsigned int)(Character - 0x30) < 10))
  {
    return 1;
  }

  return (strchr("_-", Character) != NULL);
}


/* ------------------------------------------------------------------ */
/*  The FAT builder                                                    */
/* ------------------------------------------------------------------ */

/*  Read one 512 byte sector of the synthetic volume.  Sector 0 is the
 *  boot sector, then the two FAT copies, then the root directory and
 *  the cluster data, all generated from the directory listing.
 *
 *  <Lba> is the sector number, <Buffer> receives 512 bytes.
 */
void BuildSector(unsigned long Lba, unsigned char *Buffer);


/* ------------------------------------------------------------------ */
/*  NBD server                                                         */
/* ------------------------------------------------------------------ */

/*  Read one request from the socket, serve it, reply.  Returns 0 when
 *  the client asked to disconnect.
 */
void ServeRequest(void)
{
  struct nbd_request  Request;
  struct nbd_reply    Reply;
  unsigned char       Buffer[NBD_BLOCK_SIZE];
  unsigned long long  From;
  unsigned int        Length;
  unsigned long       Lba;
  unsigned long       Count;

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

  memcpy(Reply.Handle, Request.Handle, 8);
  Reply.Magic = NBD_REPLY_MAGIC;
  Reply.Error = 0;

  switch (Swap32(Request.Type))
  {
    case NBD_CMD_READ:
      Uf2Log("read @%llu len=%u", From, Length);

      WriteAll(SocketFd, &Reply, sizeof(Reply));

      Lba = (unsigned long)(From / NBD_BLOCK_SIZE);

      for (Count = 0; Count < Length / NBD_BLOCK_SIZE; Count++)
      {
        BuildSector(Lba + Count, Buffer);
        WriteAll(SocketFd, Buffer, NBD_BLOCK_SIZE);
      }
      break;

    case NBD_CMD_WRITE:
      Uf2Log("write @%llu len=%u", From, Length);

      for (Count = 0; Count < Length / NBD_BLOCK_SIZE; Count++)
      {
        ReadAll(SocketFd, Buffer, NBD_BLOCK_SIZE);
      }

      WriteAll(SocketFd, &Reply, sizeof(Reply));
      break;

    case NBD_CMD_DISC:
      return;

    default:
      Uf2Log("<4>invalid cmd: %d", Swap32(Request.Type));
      exit(1);
  }
}


/*  Serve until the client disconnects.  */
void RunNbd(void)
{
  int  Pair[2];

  if (socketpair(AF_UNIX, SOCK_STREAM, 0, Pair) < 0)
  {
    Uf2Log("err >= 0");
    exit(1);
  }

  NbdFd = open(NBD_DEVICE, O_RDWR);

  if (NbdFd < 0)
  {
    Uf2Log("nbd >= 0");
    exit(1);
  }

  NbdIoctl(NBD_SET_BLKSIZE, NBD_BLOCK_SIZE);
  NbdIoctl(NBD_SET_SIZE_BLOCKS, NBD_SIZE_BLOCKS);
  NbdIoctl(NBD_SET_SIZE, NBD_SIZE_BLOCKS * NBD_BLOCK_SIZE);
  NbdIoctl(NBD_CLEAR_SOCK, 0);

  if (fork() == 0)
  {
    /*  Child: hand the socket to the kernel and block in the NBD
     *  driver until the client goes away.
     */
    close(Pair[0]);

    NbdIoctl(NBD_SET_SOCK, (unsigned long)Pair[1]);
    NbdIoctl(NBD_DO_IT, 0);
    NbdIoctl(NBD_CLEAR_QUE, 0);
    NbdIoctl(NBD_CLEAR_SOCK, 0);

    exit(0);
  }

  if (open(NBD_DEVICE, O_RDONLY) == -1)
  {
    Uf2Log("fd != -1");
    exit(1);
  }

  close(SpareFd);
  SocketFd = Pair[0];

  for (;;)
  {
    ServeRequest();
  }
}


/* ------------------------------------------------------------------ */
/*  Supervisor                                                         */
/* ------------------------------------------------------------------ */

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

  daemon(0, 1);

  if (Argc > 1)
  {
    /*  The device node can be overridden on the command line.  */
    (void)Argv;
  }

  for (;;)
  {
    Child = fork();

    if (Child != 0)
    {
      break;
    }

    sleep(1);
    SetLunActive(1);

    Wait = 0;
    waitpid(Child, &Status, 0);

    SetLunActive(0);

    if (((Status & 0x7F) == 0) && ((Status & 0xFF00) == 0))
    {
      Wait = 2;
    }
    else
    {
      int  Signal = Status & 0x7F;
      int  Code   = (Status & 0xFF00) >> 8;

      Uf2Log("abnormal child return, %d, exit: %d, signal: %d",
             Child, Code, Signal);

      Wait = 5;
    }

    sleep((unsigned int)Wait);
  }

  RunNbd();

  exit(0);
}


/* ------------------------------------------------------------------ */
/*  Not transcribed                                                    */
/*                                                                     */
/*  Declared and called exactly as the original does, but still only in */
/*  decompiled/lib/.  Sizes from the symbol table:                     */
/*                                                                     */
/*    BuildSector (FUN_0000a7dc)  1172  the FAT16 volume generator     */
/*    FUN_00009cb8                 852  write a cluster                */
/*    FUN_00009004                 728  runNBD proper                  */
/*    FUN_0000a194                 520  the root directory walk        */
/*    FUN_0000a888                 508  the INFO_UF2.TXT text          */
/*    FUN_0000a448                 128  directory entry helper         */
/*    FUN_0000a3a8                 120  mount the synthetic tree       */
/*    FUN_0000a048                 312  add a root entry               */
/*    FUN_00009b4c                 160  add a file entry               */
/*    FUN_00009aac                 156  add a directory entry          */
/*    FUN_000099f8                 172  new cluster                    */
/*    FUN_00009960                 148  allocate a chain               */
/*    FUN_000098cc                  96  free a chain                   */
/*    FUN_000097f0                 168  path join                      */
/*    FUN_00009710                 212  open a backing file            */
/*    FUN_00009628                 136  read a backing file            */
/*    FUN_00009bfc                 172  normalise a path               */
/*    FUN_00009468                  68  name compare (transcribed)     */
/*    FUN_00008ea0 / 8f7c          120 / 124  NBD read / write bodies  */
/*                                                                     */
/*  The FAT builder is the part that walks Projects/, SD Card/, USB     */
/*  Stick/, Temporary Logs/ and Permanent Logs/ and turns each file     */
/*  into a directory entry with an md5-style short name, which is why   */
/*  the listing is slow: every entry is a real stat() and read().       */
/*                                                                     */
/*  Full list: decompiled/libinfo/uf2d.txt                             */
 */
