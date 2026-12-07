/*
 *  libc_memory.c  --  the VM's heap, handle table and file system
 *
 *  Reconstructed from libc_memory.so of firmware 1.10E.
 *
 *  Every bytecode program gets a pool of handles.  There are five pools:
 *
 *      0  the system / shared pool
 *      1..4  one per program slot
 *
 *  and 500 handles in each, so the handle table is 5 * 500 * 0xC bytes.
 *  A handle is a small header followed by the payload:
 *
 *      +0x00  int     index of the handle itself (the VM sees it here)
 *      +0x04  int     length
 *      +0x08  char    element size - arrays scale their resize by this
 *      +0x0C  ...     payload
 *
 *  Handles of kind 1 are open files: the payload starts with the file
 *  descriptor and a "dirty" byte, and freeing such a handle closes the
 *  file and calls sync().
 *
 *  Free space is tracked in kilobytes and comes from statvfs() on
 *  /mnt/ramdisk, refreshed at most every 200 calls unless forced.
 *  ЭТОТ ФАЙЛ НУЖЕН: часть функций этого модуля отсутствует в
 *  официальном исходнике LEGO, и здесь они восстановлены по образу.
 */

#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <unistd.h>
#include  <fcntl.h>
#include  <dirent.h>
#include  <mntent.h>
#include  <sys/stat.h>
#include  <sys/statvfs.h>
#include  <sys/types.h>

#include  "lms2012.h"


/* ------------------------------------------------------------------ */
/*  Sizes                                                              */
/* ------------------------------------------------------------------ */

#define   POOLS               5
#define   HANDLES_PER_POOL    500
#define   HANDLE_ENTRY        0x0C      /* pointer, kind, size         */
#define   POOL_STRIDE         6000      /* 500 * 0x0C                  */

#define   HANDLE_HEADER       0x0C      /* index, length, element size */
#define   MAX_ALLOC           0x3B9ACA00  /* 1 GB                      */

/*  Handle kinds.  */
#define   HANDLE_KIND_DATA    0
#define   HANDLE_KIND_FILE    1

/*  Offsets inside MEMORY_INSTANCE.  */
#define   OFF_TABLE           0x1AC
#define   OFF_POOL_DATA       0x244E0
#define   OFF_PROGRAM_FOLDER  0x08      /* one 0x54 string per program */
#define   OFF_LAST_RUN        0x76DC
#define   OFF_LAST_RUN_SIZE   0x528

/*  MEMORY_INSTANCE starts with the two words the LOG_SYNC opcodes read
 *  and write; they are kept in seconds and are otherwise opaque.
 */
#define   MEMORY_LOG_SYNC     ((int *)(MemoryInstance + 0x00))

/*  The recent-file list the CACHE opcodes use.  It is the same array
 *  cMemoryInit() loads from ../sys/settings/lastrun.rcf: ten entries of
 *  0x78 bytes at +0x76DC.  GET_CACHE_FILE numbers them from 1, so it
 *  reads entry <n> at +0x7664 (one entry before the array).
 */
#define   MEMORY_CACHE(i)     (MemoryInstance + 0x76DC + (i) * 0x78)
#define   MEMORY_CACHE_1(i)   (MemoryInstance + 0x7664 + (i) * 0x78)
#define   CACHE_ENTRIES       10
#define   CACHE_ENTRY_SIZE    0x78

/*  Two globals live in other modules but are touched by the file
 *  opcodes.  VMInstance is the bytecode machine (lms2012), UiInstance
 *  the user interface (libc_ui); both are imported through the GOT.
 */
extern unsigned char  VMInstance[];           /* [sym] lms2012        */
extern unsigned char  UiInstance[];           /* [sym] libc_ui        */

/*  Per-program fields of VM_INSTANCE.  The program records start at
 *  +0x10C and are 0x114 bytes each; the image name is the last field.
 */
#define   VM_IMAGE_NAME(i)    ((char *)(VMInstance + 0x1FE + (i) * 0x114))

/*  Handle number of the last operand PrimParPointer() decoded.        */
#define   VM_HANDLE           (*(short *)(VMInstance + 0x06E4))

/*  UiInstance flags byte.  Bit 5 is set while a log write has failed.  */
#define   UI_FLAGS            (UiInstance[0x7483])
#define   UI_LOG_ERROR        0x20

/*  Module state.  [sym]  */
unsigned char   MemoryInstance[0x7C04];      /* [sym] */

/*  Free space bookkeeping, in kilobytes.  [sym]  */
int             MemoryTotal     = 6000;
int             MemoryFree      = 6000;
int             MemoryLastCheck = 0;         /* +0x2C7CC                 */
int             MemoryTicks     = 0;

/*  A handle table entry.  [sym: MemoryInstance + 0x1AC + pool*6000 +
 *  index*0x0C]
 */
typedef struct
{
  void          *Pointer;        /* +0x00                              */
  unsigned char  Kind;           /* +0x04  0 data, 1 file              */
  unsigned char  Pad05[3];
  unsigned int   Size;           /* +0x08  bytes                       */
} MEMORY_HANDLE;


#define   HANDLE(Pool, Index)                                          \
  ((MEMORY_HANDLE *)(MemoryInstance + OFF_TABLE +                      \
                     (Pool) * POOL_STRIDE + (Index) * HANDLE_ENTRY))

/*  The header in front of every payload.  Its size is the HANDLE_HEADER
 *  macro below (0x0C); the type is called MEMORY_HEADER so the two do not
 *  collide when the macro is expanded.
 */
typedef struct
{
  int            Index;          /* +0x00  element count               */
  int            Length;         /* +0x04  bytes in use                */
  unsigned char  ElementSize;    /* +0x08  arrays resize by this       */
  unsigned char  Type;           /* +0x09  0..3 = 8/16/32 bit or float */
  unsigned char  Pad0A[2];
  unsigned char  Data[0];        /* +0x0C                              */
} MEMORY_HEADER;

/*  The payload of a file handle, 0x80 bytes.
 *
 *      +0x00  int    descriptor
 *      +0x04  u8     open mode, see MEMORY_MODE_*
 *      +0x05  char   path, NUL terminated, up to 0x77
 */
typedef struct
{
  int            File;           /* +0x00  descriptor                  */
  unsigned char  Mode;           /* +0x04  1 write, 2 append, 3 read   */
  char           Path[0x77];     /* +0x05                              */
  unsigned char  Pad7C[4];
} FILE_HANDLE;

/*  Open modes.  */
#define   MEMORY_MODE_WRITE   1
#define   MEMORY_MODE_APPEND  2
#define   MEMORY_MODE_READ    3
#define   MEMORY_MODE_APPEND2 4

/*  Line delimiters, three bytes each, indexed by the bytecode's code:
 *  0 none, 1 TAB, 2 space, 3 CR, 4 colon, 5 comma, 6 LF, 7 CRLF.
 *  Terminator 7 matches the two-byte sequence CR LF, not either byte
 *  alone.
 */
extern const char  Delimiter[8][3];


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

int   cMemoryRealloc(void *Old, void *New, unsigned int Size);
int   cMemoryFree(void *Pointer);
int   cMemoryAlloc(unsigned short Pool, unsigned char Kind,
                   unsigned int Size, void *Pointer, short *Handle);
int   cMemoryReallocate(unsigned short Pool, short Handle, unsigned int Size);
int   cMemoryGetPointer(unsigned short Pool, short Handle, void **Pointer);
int   cMemoryArraryPointer(unsigned short Pool, short Handle, void **Pointer);
int   cMemoryFreeHandle(unsigned short Pool, short Handle);
void  cMemoryFreePool(unsigned short Pool, int Pointer);
void  cMemoryFreeProgram(unsigned short Pool);
void  cMemoryFreeAll(void);
int   cMemoryResize(unsigned short Pool, short Handle, int Count);
void  FindName(char *Path, char *Folder, char *Name, char *Extension);
int   ValidateString(char *Text, int Mode);
void  LogErrorNumber(int Number);
char  LogErrorNumberExists(int Number);
void  cMemoryFile(void);
void  cMemoryArray(void);
void  cMemoryFileName(void);

/*  Path and directory helpers.  */
int   ConstructFilename(unsigned short Program, char *Name, char *Path,
                        char *Extension);
int   FindDot(char *Path);
int   cMemorySort(const struct dirent **A, const struct dirent **B);
unsigned char cMemoryFindType(char *Extension);
int   cMemoryFindSubFolders(char *Folder);
int   cMemoryGetSubFolderName(int Index, int Length, char *Folder,
                              char *Name);
void  cMemoryDeleteSubFolders(char *Path);
int   cMemoryFindSize(char *Path, int *Count);
void  cMemoryFindLogName(unsigned short Program, char *Name);
void  cMemoryDeleteCacheFile(char *Path);

/*  Folder handles and the browser.  */
int   cMemoryOpenFolder(unsigned short Pool, unsigned char Mode, char *Path,
                        short *Handle);
void  cMemoryCloseFolder(unsigned short Pool, short *Handle);
int   cMemoryGetFolderItems(unsigned short Pool, short Handle, short *Count);
void  cMemorySortEntry(void *Base, char Type, char *Name);
void  cMemorySortList(int Base);
int   cMemoryGetItemName(unsigned short Pool, short Handle, short Index,
                         char Length, char *Name, unsigned char *Type,
                         unsigned char *Rank);
int   cMemoryGetItemIcon(unsigned short Pool, short Handle, short Index,
                         short *IconHandle, void **Icon);
int   cMemoryGetItemText(unsigned short Pool, short Handle, short Index,
                         char Length, char *Text);
int   cMemorySetItemText(unsigned short Pool, short Handle, short Index,
                         char *Text);
int   cMemoryGetItem(unsigned short Pool, short Handle, short Index,
                     char Length, char *Path, unsigned char *Type);
int   cMemoryGetIcon(char *Folder, char Index, void **Icon);
int   cMemoryGetImage(char *Name, short Size, void *Buffer);
void  cMemoryGetResourcePath(unsigned short Program, char *Path,
                             char Length);
void  cMemoryFilename(unsigned short Program, char *Name, char *Extension,
                      char Length, char *Path);
int   cMemoryFindFiles(char *Folder);
int   cMemoryGetMediaName(char *Media);
int   cMemoryGetCacheName(char Index, char Length, char *Path, char *Name,
                          unsigned char *Type);
int   cMemoryGetCacheFiles(void);
void  cMemoryFileName(void);

/*  scandir() ordering helper from the C library.  */
int   alphasort(const struct dirent **A, const struct dirent **B);

/*  Provided by lms2012 and libc_ui.  */
short ProgramStatus(unsigned short Program);
void  SetUiUpdate(void);
void *VmMemoryResize(short Handle, int Count);


/* ------------------------------------------------------------------ */
/*  Raw allocation                                                     */
/* ------------------------------------------------------------------ */

/*  realloc() that reports through a pointer, like the original.  */
int cMemoryRealloc(void *Old, void *New, unsigned int Size)
{
  void  *Result;

  Result = realloc(Old, Size);

  *(void **)New = Result;

  return (Result != NULL) ? 0 : 2;
}


int cMemoryFree(void *Pointer)
{
  free(Pointer);

  return 0;
}


/* ------------------------------------------------------------------ */
/*  Handle table                                                       */
/* ------------------------------------------------------------------ */

/*  Allocate one handle.  The first free slot in the pool is used; a
 *  handle that does not fit returns 2 and leaves *Handle at -1.
 */
int cMemoryAlloc(unsigned short Pool, unsigned char Kind,
                 unsigned int Size, void *Pointer, short *Handle)
{
  int    Result = 2;
  short  Index = 0;

  *Handle = -1;

  if ((Pool >= POOLS) || (Size == 0) || (Size > MAX_ALLOC))
  {
    return Result;
  }

  while ((Index < HANDLES_PER_POOL) && (HANDLE(Pool, Index)->Pointer != NULL))
  {
    Index++;
  }

  if (Index >= HANDLES_PER_POOL)
  {
    return Result;
  }

  if (cMemoryRealloc(NULL, &HANDLE(Pool, Index)->Pointer, Size) != 0)
  {
    return Result;
  }

  *(void **)Pointer            = HANDLE(Pool, Index)->Pointer;
  HANDLE(Pool, Index)->Kind    = Kind;
  HANDLE(Pool, Index)->Size    = Size;

  *Handle = Index;
  Result  = 0;

  return Result;
}


/*  Grow or shrink one handle in place.  */
int cMemoryReallocate(unsigned short Pool, short Handle, unsigned int Size)
{
  void  *New = NULL;

  if ((Pool >= POOLS) || (Handle < 0) || (Handle >= HANDLES_PER_POOL))
  {
    return 0;
  }

  if ((Size != 0) && (Size <= MAX_ALLOC) &&
      (cMemoryRealloc(HANDLE(Pool, Handle)->Pointer, &New, Size) == 0))
  {
    HANDLE(Pool, Handle)->Size = Size;
  }

  HANDLE(Pool, Handle)->Pointer = New;

  return (int)New;
}


int cMemoryGetPointer(unsigned short Pool, short Handle, void **Pointer)
{
  *Pointer = NULL;

  if ((Pool >= POOLS) || (Handle < 0) || (Handle >= HANDLES_PER_POOL))
  {
    return 2;
  }

  if (HANDLE(Pool, Handle)->Pointer == NULL)
  {
    return 2;
  }

  *Pointer = HANDLE(Pool, Handle)->Pointer;

  return 0;
}


/*  Same as cMemoryGetPointer but skips the header, for arrays.  */
int cMemoryArraryPointer(unsigned short Pool, short Handle, void **Pointer)
{
  void  *Base;

  if (cMemoryGetPointer(Pool, Handle, &Base) != 0)
  {
    return 2;
  }

  *Pointer = (unsigned char *)Base + HANDLE_HEADER;

  return 0;
}


/*  Release one handle.  A file handle is closed first, and the sync()
 *  that follows is why a program that writes a lot can stall here.
 */
int cMemoryFreeHandle(unsigned short Pool, short Handle)
{
  unsigned int  Status = 0x8000;
  FILE_HANDLE  *File;

  if ((Pool >= POOLS) || (Handle < 0) || (Handle >= HANDLES_PER_POOL))
  {
    return (int)Status;
  }

  if (HANDLE(Pool, Handle)->Pointer == NULL)
  {
    return (int)Status;
  }

  if (HANDLE(Pool, Handle)->Kind == HANDLE_KIND_FILE)
  {
    File = (FILE_HANDLE *)HANDLE(Pool, Handle)->Pointer;

    if (File->Dirty != 0)
    {
      File->Dirty = 0;
      close(File->File);
      sync();
      Status = 0x100;
    }
  }
  else
  {
    Status = 0x100;
  }

  cMemoryFree(HANDLE(Pool, Handle)->Pointer);

  HANDLE(Pool, Handle)->Pointer = NULL;
  HANDLE(Pool, Handle)->Size    = 0;

  return (int)Status;
}


/*  Free the handle whose payload pointer matches.  */
void cMemoryFreePool(unsigned short Pool, int Pointer)
{
  short  Index = 0;

  while ((Index < HANDLES_PER_POOL) &&
         ((int)HANDLE(Pool, Index)->Pointer != Pointer))
  {
    Index++;
  }

  if (Index < HANDLES_PER_POOL)
  {
    cMemoryFreeHandle(Pool, Index);
  }
}


void cMemoryFreeProgram(unsigned short Pool)
{
  short  Index;

  for (Index = 0; Index < HANDLES_PER_POOL; Index++)
  {
    cMemoryFreeHandle(Pool, Index);
  }

  MemoryInstance[Pool * 0x54 + 8] = 0;
}


void cMemoryFreeAll(void)
{
  unsigned short  Pool;

  for (Pool = 0; Pool < POOLS; Pool++)
  {
    cMemoryFreeProgram(Pool);
  }
}


/* ------------------------------------------------------------------ */
/*  Typed allocation                                                   */
/* ------------------------------------------------------------------ */

/*  Resize a handle to <Count> elements and return the payload pointer.
 *  The element size was stored when the handle was created, which is how
 *  arrays and strings resize themselves.
 */
void *cMemoryResize(unsigned short Pool, short Handle, int Count)
{
  MEMORY_HEADER  *Header = NULL;
  void           *Base;
  unsigned int    Size;

  if (cMemoryGetPointer(Pool, Handle, &Base) != 0)
  {
    return NULL;
  }

  Header = (MEMORY_HEADER *)Base;

  Size = (unsigned int)Header->ElementSize * (unsigned int)Count + HANDLE_HEADER;

  Base = (void *)cMemoryReallocate(Pool, Handle, Size);

  if (Base != NULL)
  {
    Header = (MEMORY_HEADER *)Base;
    Header->Index = Count;
  }

  if (Base == NULL)
  {
    return NULL;
  }

  return (unsigned char *)Base + HANDLE_HEADER;
}


/* ------------------------------------------------------------------ */
/*  Free space                                                         */
/* ------------------------------------------------------------------ */

/*  Report total and free space in kilobytes.  The check is throttled:
 *  statvfs() runs at most once per 200 calls unless <Force> is set.
 */
void cMemoryGetUsage(int *Total, int *Free, char Force)
{
  struct statvfs  Info;
  int             Elapsed;

  Elapsed = MemoryTicks - MemoryLastCheck;

  if ((Elapsed > 199) || (MemoryLastCheck == 0) || (Force != 0))
  {
    MemoryLastCheck += Elapsed;

    if (statvfs("/mnt/ramdisk", &Info) == 0)
    {
      MemoryFree = MemoryTotal -
                   (int)((Info.f_blocks - Info.f_bavail) *
                         (Info.f_bsize >> 10));

      if (MemoryFree < 0)
      {
        MemoryFree = 0;
      }
    }
  }

  if (Total != NULL)
  {
    *Total = MemoryTotal;
  }

  if (Free != NULL)
  {
    *Free = MemoryFree;
  }
}


/* ------------------------------------------------------------------ */
/*  Module entry points                                                */
/* ------------------------------------------------------------------ */

int cMemoryInit(void)
{
  char            Path[120];
  int             File;
  int             Got;
  unsigned short  Pool;
  short           Handle;
  char            Entry;

  snprintf(Path, 0x78, "%s/%s%s", "../sys/settings", "lastrun", ".rcf");

  File = open(Path, O_RDONLY);

  if (File > 2)
  {
    Got = (int)read(File, MemoryInstance + OFF_LAST_RUN, OFF_LAST_RUN_SIZE);

    if (Got == OFF_LAST_RUN_SIZE)
    {
      close(File);
    }
    else
    {
      close(File);
      File = -1;
    }
  }

  if (File < 0)
  {
    for (Entry = 0; Entry < 10; Entry++)
    {
      MemoryInstance[Entry * 0x78 + OFF_LAST_RUN] = 0;
    }
  }

  for (Pool = 0; Pool < POOLS; Pool++)
  {
    for (Handle = 0; Handle < HANDLES_PER_POOL; Handle++)
    {
      HANDLE(Pool, Handle)->Pointer = NULL;
    }
  }

  MemoryTotal     = 6000;
  MemoryFree      = 6000;
  MemoryTicks     = 0;
  MemoryLastCheck = 0;

  return 0;
}


int cMemoryExit(void)
{
  char   Path[120];
  int    File;

  snprintf(Path, 0x78, "%s/%s%s", "../sys/settings", "lastrun", ".rcf");

  File = open(Path, O_WRONLY | O_CREAT | O_TRUNC, 0666);

  if (File > 2)
  {
    write(File, MemoryInstance + OFF_LAST_RUN, OFF_LAST_RUN_SIZE);
    close(File);
  }

  return 0;
}


int cMemoryOpen(unsigned short Pool, unsigned int Size, void *Pointer)
{
  short  Handle;

  return cMemoryAlloc(Pool, HANDLE_KIND_DATA, Size, Pointer, &Handle);
}


int cMemoryClose(unsigned short Pool)
{
  cMemoryFreeProgram(Pool);

  return 0;
}


/* ------------------------------------------------------------------ */
/*  Path handling                                                      */
/* ------------------------------------------------------------------ */

/*  Split a path into the folder prefix (with its trailing '/'), the bare
 *  name and the extension (with its leading '.').  The original writes
 *  the folder into the caller's first buffer, so the order is
 *  (Folder, Name, Extension).
 */
void FindName(char *Path, char *Folder, char *Name, char *Extension)
{
  int  i;
  int  n = 0;

  for (i = 0; Path[i] != 0; i++)
    ;

  for (; (i > 0) && (Path[i] != '/'); i--)
    ;

  if (Path[i] == '/')
  {
    if (Folder != NULL)
    {
      for (n = 0; n <= i; n++)
      {
        Folder[n] = Path[n];
      }
    }

    i++;
  }

  if (Folder != NULL)
  {
    Folder[n] = 0;
  }

  n = 0;

  while ((Path[i] != 0) && (Path[i] != '.'))
  {
    if (Name != NULL)
    {
      Name[n] = Path[i];
      n++;
    }

    i++;
  }

  if (Name != NULL)
  {
    Name[n] = 0;
  }

  if (Extension != NULL)
  {
    n = 0;

    while (Path[i] != 0)
    {
      Extension[n] = Path[i];
      n++;
      i++;
    }

    Extension[n] = 0;
  }
}


/*  Validate a file name and split it into folder, name and extension.
 *  Every component has a hard length limit because the callers hand in
 *  fixed buffers: 0x54 for the folder, 0x20 for the name and 5 for the
 *  extension.
 */
int cMemoryCheckFilename(char *Path, char *Folder, char *Name,
                         char *Extension)
{
  char   LocalFolder[120];
  char   LocalName[120];
  char   LocalExtension[120];
  int    Result = 2;

  if (strlen(Path) >= 0x78)
  {
    goto Fail;
  }

  FindName(Path, LocalFolder, LocalName, LocalExtension);

  if (strlen(LocalFolder) >= 0x54)
  {
    goto Fail;
  }

  if (Folder != NULL)
  {
    strcpy(Folder, LocalFolder);
  }

  if (strlen(LocalName) >= 0x20)
  {
    goto Fail;
  }

  if (Name != NULL)
  {
    strcpy(Name, LocalName);
  }

  if (strlen(LocalExtension) >= 5)
  {
    goto Fail;
  }

  if (Extension != NULL)
  {
    strcpy(Extension, LocalExtension);
  }

  Result = ValidateString(Path, 2);

  if (Result == 0)
  {
    return 0;
  }

Fail:
  if (LogErrorNumberExists(0x1F) == 0)
  {
    LogErrorNumber(0x1F);
  }

  return Result;
}


/*  Turn a program-relative name into a full path.
 *
 *  An empty folder means the program's remembered folder (set by
 *  LOAD_IMAGE), an empty extension means <Extension>.  Both are
 *  substituted before the three pieces are concatenated.
 */
int ConstructFilename(unsigned short Program, char *Name, char *Path,
                      char *Extension)
{
  char   Folder[0x54];
  char   File[0x20];
  char   Ext[5];
  int    Result;

  Result = cMemoryCheckFilename(Name, Folder, File, Ext);

  if (Result == 0)
  {
    if (Folder[0] == 0)
    {
      snprintf(Folder, 0x54, "%s",
               MemoryInstance + OFF_PROGRAM_FOLDER + Program * 0x54);
    }

    if (Ext[0] == 0)
    {
      snprintf(Ext, 5, "%s", Extension);
    }

    snprintf(Path, 0x78, "%s%s%s", Folder, File, Ext);
  }

  return Result;
}


/*  Index of the last '.' in <Path>, or -1.  */
int FindDot(char *Path)
{
  int  Result = -1;
  int  i;

  for (i = 0; Path[i] != 0; i++)
  {
    if (Path[i] == '.')
    {
      Result = i;
    }
  }

  return Result;
}


/*  scandir() comparator.  Files are ordered by extension first, then by
 *  the whole name; a name without an extension sorts after one with.
 */
int cMemorySort(const struct dirent **A, const struct dirent **B)
{
  const struct dirent  *EntryA = *A;
  const struct dirent  *EntryB = *B;
  char                 *NameA  = (char *)EntryA->d_name;
  char                 *NameB  = (char *)EntryB->d_name;
  int                   DotA   = FindDot(NameA);
  int                   DotB   = FindDot(NameB);
  int                   Result;

  if ((DotA < 0) || (DotB < 0))
  {
    if ((DotA < 0) && (DotB < 0))
    {
      Result = strcmp(NameA, NameB);
    }
    else if (DotA < 0)
    {
      Result = 1;
    }
    else
    {
      Result = -1;
    }
  }
  else
  {
    Result = strcmp(NameA + DotA, NameB + DotB);

    if (Result == 0)
    {
      Result = strcmp(NameA, NameB);
    }
  }

  return Result;
}


/*  Map an extension to the small type code the UI uses.
 *  0 unknown, 1 none, 2 .rsf, 3 .rbf, 4 .rgf, 5 .rdf, 6 .rpf, 7 .rtf.
 */
unsigned char cMemoryFindType(char *Extension)
{
  unsigned char  Result = 0;

  if (Extension[0] == 0)
  {
    Result = 1;
  }
  else if (strcmp(Extension, ".rsf") == 0)
  {
    Result = 2;
  }
  else if (strcmp(Extension, ".rgf") == 0)
  {
    Result = 4;
  }
  else if (strcmp(Extension, ".rbf") == 0)
  {
    Result = 3;
  }
  else if (strcmp(Extension, ".rdf") == 0)
  {
    Result = 5;
  }
  else if (strcmp(Extension, ".rpf") == 0)
  {
    Result = 6;
  }
  else if (strcmp(Extension, ".rtf") == 0)
  {
    Result = 7;
  }

  return Result;
}


/*  Count the real entries in a folder: dot files and the CVS directory
 *  are skipped.  This is what GET_FOLDERS returns.
 */
int cMemoryFindSubFolders(char *Folder)
{
  struct dirent **List;
  int             Count;
  int             i;
  unsigned char   Result = 0;

  Count = scandir(Folder, &List, NULL, cMemorySort);

  if (Count >= 0)
  {
    for (i = 0; i < Count; i++)
    {
      if ((List[i]->d_name[0] != '.') &&
          !((List[i]->d_name[0] == 'C') &&
            (List[i]->d_name[1] == 'V') &&
            (List[i]->d_name[2] == 'S')))
      {
        Result++;
      }

      free(List[i]);
    }

    free(List);
  }

  return Result;
}


/*  Name of the <Index>th real entry in <Folder>, without its extension.
 *  The return value is the entry's type code, 0 when it was not found.
 */
int cMemoryGetSubFolderName(int Index, int Length, char *Folder, char *Name)
{
  struct dirent **List;
  int             Count;
  int             i;
  int             Dot;
  unsigned char   Type   = 0;
  unsigned char   Number = 0;

  *Name = 0;

  Count = scandir(Folder, &List, NULL, cMemorySort);

  if (Count >= 0)
  {
    for (i = 0; i < Count; i++)
    {
      if ((List[i]->d_name[0] != '.') &&
          !((List[i]->d_name[0] == 'C') &&
            (List[i]->d_name[1] == 'V') &&
            (List[i]->d_name[2] == 'S')))
      {
        Number++;

        if (Number == Index)
        {
          for (Dot = 0; (List[i]->d_name[Dot] != 0) &&
                        (List[i]->d_name[Dot] != '.'); Dot++)
            ;

          if (List[i]->d_name[Dot] == '.')
          {
            Type = cMemoryFindType(List[i]->d_name + Dot);
            List[i]->d_name[Dot] = 0;
            snprintf(Name, Length, "%s", List[i]->d_name);
          }
          else
          {
            snprintf(Name, Length, "%s", List[i]->d_name);
            Type = 1;
          }
        }
      }

      free(List[i]);
    }

    free(List);
  }

  return Type;
}


/*  Remove a file or a folder and its contents.  Demo.rpf is protected,
 *  and every removed path is also dropped from the recent-file cache.
 */
void cMemoryDeleteSubFolders(char *Path)
{
  char           File[256];
  struct dirent *Entry;
  DIR           *Dir;
  char           Delete = 1;

  if (strcmp(Path, "../prjs/BrkProg_SAVE/Demo.rpf") == 0)
  {
    Delete = 0;
  }

  if (Delete != 0)
  {
    Dir = opendir(Path);

    if (Dir == NULL)
    {
      cMemoryDeleteCacheFile(Path);
      remove(Path);
    }
    else
    {
      while ((Entry = readdir(Dir)) != NULL)
      {
        sprintf(File, "%s/%s", Path, Entry->d_name);
        remove(File);
        cMemoryDeleteCacheFile(File);
      }

      closedir(Dir);
      remove(Path);
    }
  }
}


/*  Total size of a file or folder in kilobytes, rounded up.  Note that
 *  the entries are stat()ed by their bare name, as in the original.
 */
int cMemoryFindSize(char *Path, int *Count)
{
  struct stat     Info;
  struct dirent **List;
  int             Entries;
  int             i;
  int             Size = 0;

  *Count = 0;

  if (stat(Path, &Info) == 0)
  {
    Size += Info.st_size;

    Entries = scandir(Path, &List, NULL, cMemorySort);

    if (Entries >= 0)
    {
      *Count = Entries;

      for (i = 0; i < Entries; i++)
      {
        stat(List[i]->d_name, &Info);
        Size += Info.st_size;
        free(List[i]);
      }

      free(List);
    }
  }

  if ((Size + 0x3FF) < 0)
  {
    Size += 0x7FE;
  }
  else
  {
    Size += 0x3FF;
  }

  return Size >> 10;
}


/*  Path of the log file currently open for appending, if any.  A log is
 *  a file handle opened in mode 4 (append without truncation).
 */
void cMemoryFindLogName(unsigned short Program, char *Name)
{
  short           i;
  unsigned char  *Entry;

  *Name = 0;

  if (Program < POOLS)
  {
    for (i = 0; i < HANDLES_PER_POOL; i++)
    {
      Entry = (unsigned char *)HANDLE(Program, i)->Pointer;

      if ((Entry != NULL) &&
          (HANDLE(Program, i)->Kind == HANDLE_KIND_FILE) &&
          (Entry[4] == MEMORY_MODE_APPEND2))
      {
        snprintf(Name, 0x77, "%s", (char *)(Entry + 5));
        i = HANDLES_PER_POOL;
      }
    }
  }
}


/*  Drop a path from the recent-file list.  The list is compacted so the
 *  empty slot ends up at the tail.
 */
void cMemoryDeleteCacheFile(char *Path)
{
  char  i     = 0;
  char  Found = 0;

  while ((i < CACHE_ENTRIES) && (Found == 0))
  {
    if (strcmp(MEMORY_CACHE(i), Path) == 0)
    {
      Found = 1;
    }
    else
    {
      i++;
    }
  }

  for (; i < (CACHE_ENTRIES - 1); i++)
  {
    strcpy(MEMORY_CACHE(i), MEMORY_CACHE(i + 1));
  }

  MEMORY_CACHE(i)[0] = 0;
}



/* ------------------------------------------------------------------ */
/*  Files                                                              */
/* ------------------------------------------------------------------ */

/*  Find the open handle whose path matches.  <Dirty> is set when the
 *  handle is in a writing mode, which is what makes a second write to
 *  the same file fail.
 */
int cMemoryGetFileHandle(unsigned short Pool, char *Path, short *Handle,
                         unsigned char *Writable)
{
  short  Index = 0;

  *Handle   = -1;
  *Writable = 0;

  while ((Index < HANDLES_PER_POOL) && (*Handle == -1))
  {
    if (HANDLE(Pool, Index)->Kind == HANDLE_KIND_FILE)
    {
      FILE_HANDLE  *File;

      if ((cMemoryGetPointer(Pool, Index, (void **)&File) == 0) &&
          (File->Mode != 0) &&
          (strcmp(Path, File->Path) == 0))
      {
        *Handle = Index;

        if ((File->Mode == MEMORY_MODE_WRITE) ||
            (File->Mode == MEMORY_MODE_APPEND) ||
            (File->Mode == MEMORY_MODE_APPEND2))
        {
          *Writable = 1;
        }
      }
    }

    Index++;
  }

  return 0x100;
}


/*  0 when the file is currently open for writing, 2 otherwise.  */
int cMemoryCheckOpenWrite(char *Path)
{
  char           Full[120];
  short          Handle;
  unsigned char  Writable;

  if (ConstructFilename(1, Path, Full, "") != 0)
  {
    return 2;
  }

  cMemoryGetFileHandle(1, Full, &Handle, &Writable);

  return (Writable != 0) ? 0 : 2;
}


/*  Open a file and register a handle for it.
 *
 *  <Mode> is 1 for truncate-and-write, 2 or 4 for append and 3 for read.
 *  On success *Handle is the new handle number and *Size the file size.
 */
int cMemoryOpenFile(unsigned short Pool, unsigned char Mode, char *Path,
                    unsigned short *Handle, long *Size)
{
  int             File = -1;
  int             Result = 0x8000;
  unsigned short  Number = 0;
  void           *Base;
  FILE_HANDLE    *Entry;
  struct stat     Info;

  *Handle = 0;
  *Size   = 0;

  switch (Mode)
  {
    case MEMORY_MODE_WRITE:
      File = open(Path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
      chmod(Path, 0666);
      break;

    case MEMORY_MODE_APPEND:
      File = open(Path, O_WRONLY | O_CREAT | O_APPEND, 0666);
      chmod(Path, 0666);
      break;

    case MEMORY_MODE_READ:
      File   = open(Path, O_RDONLY);
      Result = 0x100;
      break;

    case MEMORY_MODE_APPEND2:
      File = open(Path, O_WRONLY | O_CREAT | O_APPEND, 0666);
      chmod(Path, 0666);
      break;
  }

  if (File > 2)
  {
    if (cMemoryAlloc(Pool, HANDLE_KIND_FILE, 0x80, &Base, (short *)&Number) == 0)
    {
      Entry = (FILE_HANDLE *)Base;

      Entry->File = File;
      Entry->Mode = Mode;

      snprintf(Entry->Path, 0x77, "%s", Path);

      stat(Path, &Info);
      *Size = Info.st_size;

      *Handle = Number;
      Result  = 0x100;
    }
    else
    {
      close(File);
    }
  }

  if (Result == 0x8000)
  {
    LogErrorNumber(0x1A);
  }

  return Result;
}


/*  Write <Length> bytes to an open handle and, if <Delimiter> is not 0,
 *  append the matching line terminator.
 */
int cMemoryWriteFile(unsigned short Pool, short Handle, unsigned int Length,
                     char Terminator, void *Data)
{
  int            Result = 0x8000;
  void          *Base;
  FILE_HANDLE   *File;
  int            Free;
  unsigned int   Blocks;
  size_t         Written;
  size_t         Want;

  if (cMemoryGetPointer(Pool, Handle, &Base) != 0)
  {
    return Result;
  }

  File = (FILE_HANDLE *)Base;

  if ((File->Mode != MEMORY_MODE_WRITE) &&
      (File->Mode != MEMORY_MODE_APPEND) &&
      (File->Mode != MEMORY_MODE_APPEND2))
  {
    return Result;
  }

  cMemoryGetUsage(NULL, &Free, 1);

  Blocks = (Length + 0x3FF) / 0x400;

  if (Blocks > (unsigned int)Free)
  {
    LogErrorNumber(0x1C);
    return Result;
  }

  Written = write(File->File, Data, Length);

  if ((Written != Length) || (Terminator >= 8))
  {
    LogErrorNumber(0x1C);
    return Result;
  }

  if (Terminator == 0)
  {
    return 0x100;
  }

  Want    = strlen(Delimiter[(int)Terminator]);
  Written = write(File->File, Delimiter[(int)Terminator], Want);

  if (Written == Want)
  {
    Result = 0x100;
  }
  else
  {
    LogErrorNumber(0x1C);
  }

  return Result;
}


/*  Read a line into <Buffer>, stopping at the given terminator.
 *
 *  Terminator 7 matches the two-byte CR LF sequence.  When the operand
 *  was a handle, PrimParPointer() has already left its number in
 *  VM_HANDLE and the buffer is resized through it.
 */
int cMemoryReadFile(unsigned short Pool, short Handle, int Length,
                    char Terminator, char *Buffer)
{
  int            Result = 0x8000;
  void          *Base;
  FILE_HANDLE   *File;
  char           Byte;
  char           Previous = 0;
  char           More = 1;
  int            Left;
  ssize_t        Got;

  if (cMemoryGetPointer(Pool, Handle, &Base) != 0)
  {
    return Result;
  }

  File = (FILE_HANDLE *)Base;

  if ((File->File < 4) || (File->Mode != MEMORY_MODE_READ))
  {
    return Result;
  }

  if ((VM_HANDLE >= 0) && (Length > 0))
  {
    Buffer = (char *)VmMemoryResize(VM_HANDLE, Length);
  }

  Left = Length;

  while ((More == 1) && (Left > 0))
  {
    Got = read(File->File, &Byte, 1);

    More = (char)Got;

    if ((Terminator < 8) && (Terminator != 0))
    {
      if (Terminator == 7)
      {
        /*  CR LF, not either byte on its own.  */
        if ((Byte == Delimiter[7][1]) && (Previous == Delimiter[7][0]))
        {
          More = 0;
        }

        Previous = Byte;
      }
      else if (Byte == Delimiter[(int)Terminator][0])
      {
        More = 0;
      }
    }

    if (More != 0)
    {
      *Buffer++ = Byte;
      Left--;
    }
  }

  if (Left != 0)
  {
    *Buffer = 0;
  }

  return 0x100;
}


int cMemoryCloseFile(unsigned short Pool, short Handle)
{
  int  Result = cMemoryFreeHandle(Pool, Handle);

  if (Result == 0x8000)
  {
    LogErrorNumber(0x1D);
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  The FILE bytecode family                                           */
/* ------------------------------------------------------------------ */

/*  Dispatcher for every file, folder, log and cache opcode.
 *
 *  The first operand is the subcode, the rest follow the signatures in
 *  the opcode table.  Success is 0x100 and failure 0x8000; a subcode
 *  with no handler leaves Status at 0x1000, which rewinds the
 *  instruction pointer by one byte so another module can try it.
 *
 *  Errors that are not reported through Status are queued in the error
 *  log once, by number.  0x21 is "out of memory".
 */
void cMemoryFile(void)
{
  unsigned int    Status = 0x1000;
  char            Error  = 0;
  unsigned short  Program = CurrentProgramId();
  int             Ip      = GetObjectIp();
  unsigned char   SubCode = *(unsigned char *)PrimParPointer();
  void           *Pointer = NULL;
  void           *ResultPointer = NULL;
  long            Size    = 0;
  short           Handle  = 0;
  short           FileHandle;
  short           Target;
  unsigned char   Writable;
  int             Free;
  int             Capacity;
  int             Length;
  int             Count;
  int             Value;
  int             Width;
  int             Precision;
  int             P1, P2, P3, P4, P5;
  int             i;
  char            Terminator;
  char           *Text;
  void           *Values;
  char            Path[120];
  char            DestPath[120];
  char            Folder[0x54];
  char            Name[0x20];
  char            Extension[5];
  char            SubName[0x34];
  char            LogName[0x77];
  char            Buffer[1000];
  unsigned char   End[8];
  struct stat     Info;
  MEMORY_HEADER  *Header;

  switch (SubCode)
  {
    /*  Open a file for appending and return its handle.  */
    case OPEN_APPEND:
      Text = (char *)PrimParPointer();

      if (ConstructFilename(Program, Text, Path, "") == 0)
      {
        Status = cMemoryOpenFile(Program, MEMORY_MODE_APPEND, Path,
                                 (unsigned short *)&Handle, &Size);
      }

      *(short *)PrimParPointer() = Handle;
      break;

    /*  Open a file for reading; return the handle and its size.  */
    case OPEN_READ:
      Text = (char *)PrimParPointer();

      if (ConstructFilename(Program, Text, Path, "") == 0)
      {
        Status = cMemoryOpenFile(Program, MEMORY_MODE_READ, Path,
                                 (unsigned short *)&Handle, &Size);
      }

      *(short *)PrimParPointer() = Handle;
      *(long *)PrimParPointer()  = Size;
      break;

    /*  Open a file for writing, truncating it first.  */
    case OPEN_WRITE:
      Text = (char *)PrimParPointer();

      if (ConstructFilename(Program, Text, Path, "") == 0)
      {
        Status = cMemoryOpenFile(Program, MEMORY_MODE_WRITE, Path,
                                 (unsigned short *)&Handle, &Size);
      }

      *(short *)PrimParPointer() = Handle;
      break;

    /*  Read one line and parse it as a floating point number.  */
    case READ_VALUE:
      Handle     = *(short *)PrimParPointer();
      Terminator = *(char *)PrimParPointer();

      Buffer[0] = 0;
      Value     = 0;

      Status = cMemoryReadFile(Program, Handle, 0x40, Terminator, Buffer);

      sscanf(Buffer, "%f", (float *)&Value);

      *(int *)PrimParPointer() = Value;
      break;

    /*  Format a floating point number and write it.  */
    case WRITE_VALUE:
      Handle     = *(short *)PrimParPointer();
      Terminator = *(char *)PrimParPointer();
      Value      = *(int *)PrimParPointer();
      Width      = *(signed char *)PrimParPointer();
      Precision  = *(signed char *)PrimParPointer();

      snprintf(Buffer, 1000, "%*.*f", Width, Precision, (double)*(float *)&Value);

      Status = cMemoryWriteFile(Program, Handle, strlen(Buffer), Terminator,
                                Buffer);
      break;

    /*  Read up to <Length> bytes, stopping on the terminator.  The
     *  length operand is 16 bit wide but the original keeps only its
     *  low byte.
     */
    case READ_TEXT:
      Handle     = *(short *)PrimParPointer();
      Terminator = *(char *)PrimParPointer();
      Length     = (signed char)*(unsigned short *)PrimParPointer();
      Text       = (char *)PrimParPointer();

      Status = cMemoryReadFile(Program, Handle, Length, Terminator, Text);
      break;

    /*  Write a NUL terminated string.  */
    case WRITE_TEXT:
      Handle     = *(short *)PrimParPointer();
      Terminator = *(char *)PrimParPointer();
      Text       = (char *)PrimParPointer();

      Status = cMemoryWriteFile(Program, Handle, strlen(Text), Terminator,
                                Text);
      break;

    case CLOSE:
      Handle = *(short *)PrimParPointer();

      Status = cMemoryCloseFile(Program, Handle);
      break;

    /*  Load a program image into a data handle.
     *
     *  The folder and the bare image name are remembered in the program
     *  record; the default folder is "ui/" and the default extension
     *  ".rbf".  The image is only loaded when the target program is
     *  running (status 0x40).
     */
    case LOAD_IMAGE:
      Target = *(short *)PrimParPointer();
      Text   = (char *)PrimParPointer();

      Status = 0x8000;
      Size   = 0;
      ResultPointer = NULL;

      if (ProgramStatus(Target) == 0x40)
      {
        if (cMemoryCheckFilename(Text, Folder, Name, Extension) == 0)
        {
          if (Folder[0] == 0)
          {
            snprintf(Folder, 0x54, "%s/", "ui");
          }

          if (Extension[0] == 0)
          {
            snprintf(Extension, 5, "%s", ".rbf");
          }

          snprintf(MemoryInstance + OFF_PROGRAM_FOLDER + Target * 0x54,
                   0x54, "%s", Folder);
          snprintf(VM_IMAGE_NAME(Target), 0x20, "%s", Name);

          snprintf(Path, 0x78, "%s%s%s", Folder, Name, Extension);

          FileHandle = open(Path, O_RDONLY);

          if (FileHandle > 2)
          {
            stat(Path, &Info);
            Size = Info.st_size;

            if ((cMemoryAlloc(Target, HANDLE_KIND_DATA, Size, &Pointer,
                              &Handle) == 0) &&
                (read(FileHandle, Pointer, Size) == Size))
            {
              ResultPointer = Pointer;
              Status        = 0x100;
            }

            close(FileHandle);
          }

          *(long *)PrimParPointer() = Size;
          *(void **)PrimParPointer() = ResultPointer;
        }
        else
        {
          PrimParPointer();
          PrimParPointer();
        }
      }
      else
      {
        PrimParPointer();
        PrimParPointer();
      }

      /*  The original reports success even when the image was not
       *  loaded; the two output operands carry the failure instead.
       */
      Status = 0x100;
      break;

    /*  Find an already open file by path.  */
    case GET_HANDLE:
      Text = (char *)PrimParPointer();

      Handle   = 0;
      Writable = 0;

      if (ConstructFilename(Program, Text, Path, "") == 0)
      {
        Status = cMemoryGetFileHandle(Program, Path, &Handle, &Writable);
      }

      *(short *)PrimParPointer()           = Handle;
      *(unsigned char *)PrimParPointer()   = Writable;
      break;

    /*  Create a folder.  Returns 1 when it exists afterwards.  */
    case MAKE_FOLDER:
      Text = (char *)PrimParPointer();

      snprintf(Folder, 0x54, "%s", Text);

      Length = strlen(Folder);

      if ((Length != 0) && (Folder[Length - 1] == '/'))
      {
        Folder[Length - 1] = 0;
      }

      Writable = 0;

      if (stat(Folder, &Info) == 0)
      {
        Writable = 1;
      }
      else
      {
        mkdir(Folder, 0777);
        chmod(Folder, 0777);
        sync();

        if (stat(Folder, &Info) == 0)
        {
          Writable = 1;
        }
      }

      *(unsigned char *)PrimParPointer() = Writable;
      Status = 0x100;
      break;

    /*  Allocate a data handle of <Size> bytes.  */
    case GET_POOL:
      Size = *(unsigned int *)PrimParPointer();

      Status = 0x8000;
      Handle = -1;
      ResultPointer = NULL;

      if (cMemoryAlloc(Program, HANDLE_KIND_DATA, Size, &Pointer, &Handle) == 0)
      {
        ResultPointer = Pointer;
        Status        = 0x100;
      }

      *(short *)PrimParPointer() = Handle;
      *(void **)PrimParPointer() = ResultPointer;
      break;

    /*  The two LOG_SYNC words live at the start of MEMORY_INSTANCE.  */
    case SET_LOG_SYNC_TIME:
      MEMORY_LOG_SYNC[0] = *(int *)PrimParPointer();
      MEMORY_LOG_SYNC[1] = *(int *)PrimParPointer();
      Status = 0x100;
      break;

    case GET_LOG_SYNC_TIME:
      *(int *)PrimParPointer() = MEMORY_LOG_SYNC[0];
      *(int *)PrimParPointer() = MEMORY_LOG_SYNC[1];
      Status = 0x100;
      break;

    /*  Count the real entries of a folder.  */
    case GET_FOLDERS:
      Text = (char *)PrimParPointer();

      *(unsigned char *)PrimParPointer() = cMemoryFindSubFolders(Text);
      Status = 0x100;
      break;

    /*  Name of the <Index>th entry of a folder.  */
    case GET_SUBFOLDER_NAME:
      Text   = (char *)PrimParPointer();
      Count  = *(unsigned char *)PrimParPointer();
      Length = *(unsigned char *)PrimParPointer();
      Values = PrimParPointer();

      cMemoryGetSubFolderName(Count, Length, Text, (char *)Values);
      Status = 0x100;
      break;

    /*  Append one log record: a float followed by <Count> 32 bit
     *  values.  A data handle grows by whole kilobytes, a file handle
     *  is written through directly.
     */
    case WRITE_LOG:
      Handle = *(short *)PrimParPointer();
      Value  = *(int *)PrimParPointer();
      Count  = *(unsigned char *)PrimParPointer();
      Values = PrimParPointer();

      Status = 0x8000;

      if (Count != 0)
      {
        float  Time = (float)Value;
        int    Total = 0;

        memcpy(Buffer, &Time, 4);
        Total = 4;

        for (i = 0; i < Count; i++)
        {
          memcpy(Buffer + Total, (char *)Values + i * 4, 4);
          Total += 4;
        }

        if (HANDLE(Program, Handle)->Kind == HANDLE_KIND_DATA)
        {
          if (cMemoryGetPointer(Program, Handle, &Pointer) == 0)
          {
            Header   = (MEMORY_HEADER *)Pointer;
            Length   = Header->Length + Total;
            Capacity = Header->Index;

            if (Capacity < Length)
            {
              Capacity += 1000;

              cMemoryGetUsage(NULL, &Free, 0);

              if ((((Capacity + 0x3FF) >> 10) + 500) < Free)
              {
                if (cMemoryResize(Program, Handle, Capacity) == NULL)
                {
                  Error = '!';
                }
              }
              else
              {
                Error = '!';
              }
            }

            if (Error == 0)
            {
              if (cMemoryGetPointer(Program, Handle, &Pointer) == 0)
              {
                Header = (MEMORY_HEADER *)Pointer;

                memcpy(Header->Data + Header->Length, Buffer, Total);
                Header->Length += Total;
              }
              else
              {
                Error = '!';
              }
            }
          }
        }
        else
        {
          Status = cMemoryWriteFile(Program, Handle, Total, 0, Buffer);
        }
      }

      if (Error == '!')
      {
        UI_FLAGS |= UI_LOG_ERROR;
      }
      else
      {
        UI_FLAGS &= ~UI_LOG_ERROR;
      }

      Status = 0x100;
      break;

    /*  Finish a log.
     *
     *  A data handle gets an eight byte 0xFF terminator appended and is
     *  then written to the file that is open for it; a file handle gets
     *  the terminator written directly.  The original keeps the
     *  pre-resize data pointer and length here, which is reproduced as
     *  it stands.
     */
    case CLOSE_LOG:
      Handle = *(short *)PrimParPointer();
      Text   = (char *)PrimParPointer();

      if (ConstructFilename(Program, Text, Path, ".rdf") == 0)
      {
        Status = cMemoryGetFileHandle(Program, Path, &FileHandle, &Writable);

        if (HANDLE(Program, Handle)->Kind == HANDLE_KIND_DATA)
        {
          if (Path[0] == 0)
          {
            Status = 0x100;
          }
          else if (cMemoryGetPointer(Program, Handle, &Pointer) == 0)
          {
            if (Status == 0x100)
            {
              unsigned char *Data;

              Header   = (MEMORY_HEADER *)Pointer;
              Data     = Header->Data;
              Length   = Header->Length + 8;
              Capacity = Header->Index;

              memset(End, 0xFF, 8);

              cMemoryGetUsage(NULL, &Free, 0);

              if (Capacity < Length)
              {
                Capacity += 1000;

                if ((((Capacity + 0x3FF) >> 10) + 500) < Free)
                {
                  if (cMemoryResize(Program, Handle, Capacity) == NULL)
                  {
                    Error = '!';
                  }
                }
                else
                {
                  Error = '!';
                }
              }

              if (Error == 0)
              {
                memcpy(Data + Header->Length, End, 8);
              }

              if ((Free * 0x400) < Length)
              {
                Length = Free << 10;
              }

              Status = cMemoryWriteFile(Program, FileHandle, Length, 0, Data);
            }

            if (Status == 0x100)
            {
              Status = cMemoryCloseFile(Program, FileHandle);
              sync();
            }
          }

          cMemoryFreeHandle(Program, Handle);
          UI_FLAGS &= ~UI_LOG_ERROR;
        }
        else
        {
          memset(End, 0xFF, 8);

          Status = cMemoryWriteFile(Program, Handle, 8, 0, End);
          Status = cMemoryCloseFile(Program, Handle);
          sync();
        }
      }

      Status = 0x100;
      break;

    /*  Find the index of a named entry in a folder.  */
    case GET_ITEM:
      Text  = (char *)PrimParPointer();
      Values = PrimParPointer();

      Status = 0x100;
      Count  = cMemoryFindSubFolders(Text);
      Writable = 0;
      i = 0;

      while ((Count > 0) && (Writable == 0))
      {
        i++;
        cMemoryGetSubFolderName(i, 0x34, Text, SubName);

        if (strcmp((char *)Values, SubName) == 0)
        {
          Writable = (unsigned char)i;
        }

        Count--;
      }

      *(unsigned char *)PrimParPointer() = Writable;
      break;

    /*  Number of entries in the recent-file list.  */
    case GET_CACHE_FILES:
      Writable = 0;

      for (i = 0; i < CACHE_ENTRIES; i++)
      {
        if (MEMORY_CACHE(i)[0] != 0)
        {
          Writable++;
        }
      }

      *(unsigned char *)PrimParPointer() = Writable;
      Status = 0x100;
      break;

    /*  Insert a path at the front of the recent-file list.  */
    case PUT_CACHE_FILE:
      Text = (char *)PrimParPointer();

      Status = 0x100;

      if (cMemoryCheckFilename(Text, Folder, Name, Extension) == 0)
      {
        Writable = 0;
        i = 0;

        while ((i < CACHE_ENTRIES) && (Writable == 0))
        {
          if (strcmp(MEMORY_CACHE(i), Text) == 0)
          {
            Writable = 1;
          }
          else
          {
            i++;
          }
        }

        for (; i < (CACHE_ENTRIES - 1); i++)
        {
          strcpy(MEMORY_CACHE(i), MEMORY_CACHE(i + 1));
        }

        MEMORY_CACHE(i)[0] = 0;

        for (i = (CACHE_ENTRIES - 1); i > 0; i--)
        {
          strcpy(MEMORY_CACHE(i), MEMORY_CACHE_1(i));
        }

        strcpy(MEMORY_CACHE(i), Text);
      }
      break;

    /*  Name of the <Index>th recent file; indices are 1-based.  */
    case GET_CACHE_FILE:
      Count  = *(unsigned char *)PrimParPointer();
      Length = *(unsigned char *)PrimParPointer();
      Values = PrimParPointer();

      Status = 0x8000;

      if ((Count > 0) && (Count < (CACHE_ENTRIES + 1)))
      {
        snprintf((char *)Values, Length, "%s", MEMORY_CACHE_1(Count));
        Status = 0x100;
      }
      break;

    case DEL_CACHE_FILE:
      Text = (char *)PrimParPointer();

      cMemoryDeleteCacheFile(Text);
      Status = 0x100;
      break;

    /*  Delete one named entry of a folder.  */
    case DEL_SUBFOLDER:
      Text  = (char *)PrimParPointer();
      Count = *(unsigned char *)PrimParPointer();

      cMemoryGetSubFolderName(Count, 0x34, Text, SubName);
      snprintf(Path, 0x77, "%s%s", Text, SubName);
      cMemoryDeleteSubFolders(Path);
      Status = 0x100;
      break;

    /*  Path of the log file currently open for appending.  */
    case GET_LOG_NAME:
      Length = *(unsigned char *)PrimParPointer();
      Values = PrimParPointer();

      cMemoryFindLogName(Program, LogName);

      if (VM_HANDLE >= 0)
      {
        Count = strlen(LogName) + 1;

        if (Count > 0)
        {
          Values = VmMemoryResize(VM_HANDLE, Count);
        }

        Length = (unsigned char)Count;
      }

      if (Values != NULL)
      {
        snprintf((char *)Values, Length, "%s", LogName);
      }

      Status = 0x100;
      break;

    /*  Start a log.
     *
     *  The header line is either buffered in a fresh data handle (the
     *  fourth value is below 10, or the path is empty) or written to a
     *  file opened for appending.  The handle is returned to the caller.
     */
    case OPEN_LOG:
      Text = (char *)PrimParPointer();
      P1   = *(int *)PrimParPointer();
      P2   = *(int *)PrimParPointer();
      P3   = *(int *)PrimParPointer();
      P4   = *(int *)PrimParPointer();
      P5   = *(int *)PrimParPointer();
      Values = PrimParPointer();

      Handle = 0;

      if (ConstructFilename(Program, Text, Path, ".rdf") == 0)
      {
        Length = snprintf(Buffer, 1000,
                          "Sync data\t%d\t%d\t%d\t%d\t%d\r\n%s",
                          P1, P2, P3, P4, P5, (char *)Values);

        Status = 0x100;

        if ((P4 < 10) || (Path[0] == 0))
        {
          if (Path[0] != 0)
          {
            Status = cMemoryOpenFile(Program, MEMORY_MODE_APPEND2, Path,
                                     (unsigned short *)&Handle, &Size);
          }

          if (Status == 0x100)
          {
            if (cMemoryAlloc(Program, HANDLE_KIND_DATA, 0x3F4, &Pointer,
                             &Handle) == 0)
            {
              Header = (MEMORY_HEADER *)Pointer;

              Header->Type        = 0;
              Header->ElementSize = 1;
              Header->Index       = 1000;
              Header->Length      = 0;

              memcpy(Header->Data, Buffer, Length);
              Header->Length = Length;
            }
            else
            {
              Status = 0x8000;
            }
          }
        }
        else
        {
          Status = cMemoryOpenFile(Program, MEMORY_MODE_APPEND2, Path,
                                   (unsigned short *)&Handle, &Size);

          if (Status == 0x100)
          {
            Status = cMemoryWriteFile(Program, Handle, Length, 0, Buffer);
          }
        }
      }

      *(short *)PrimParPointer() = Handle;
      break;

    /*  Raw byte reads and writes on an open handle.  */
    case READ_BYTES:
      Handle = *(short *)PrimParPointer();
      Length = *(short *)PrimParPointer();
      Values = PrimParPointer();

      Status = cMemoryReadFile(Program, Handle, Length, 0, (char *)Values);
      break;

    case WRITE_BYTES:
      Handle = *(short *)PrimParPointer();
      Length = *(short *)PrimParPointer();
      Values = PrimParPointer();

      Status = cMemoryWriteFile(Program, Handle, Length, 0, Values);
      break;

    /*  Delete a file or folder.  */
    case REMOVE:
      Text = (char *)PrimParPointer();

      if (ConstructFilename(Program, Text, Path, "") == 0)
      {
        cMemoryDeleteSubFolders(Path);
        SetUiUpdate();
      }

      Status = 0x100;
      break;

    /*  Copy a file or folder with cp -r, after checking free space.  */
    case MOVE:
      Values  = PrimParPointer();
      Pointer = PrimParPointer();

      Status = 0x100;

      if ((ConstructFilename(Program, (char *)Values, Path, "") == 0) &&
          (ConstructFilename(Program, (char *)Pointer, DestPath, "") == 0))
      {
        snprintf(Buffer, 1000, "cp -r \"%s\" \"%s\"", Path, DestPath);

        if (stat(DestPath, &Info) == 0)
        {
          cMemoryDeleteSubFolders(DestPath);
          sync();
        }

        Length = cMemoryFindSize(Path, &Count);

        cMemoryGetUsage(NULL, &Free, 1);

        if (((Length + 0x3FF) >> 10) < Free)
        {
          system(Buffer);
        }
        else
        {
          Status = 0x8000;
        }

        sync();
        SetUiUpdate();
      }
      break;

    /*  GET_IMAGE is handled by cMemoryFileName; 26 is unused.  */
    case GET_IMAGE:
    case 0x1A:
    default:
      Status = 0x8000;
      break;
  }

  if ((Error != 0) && (LogErrorNumberExists(Error) == 0))
  {
    LogErrorNumber(Error);
  }

  if (Status == 0x1000)
  {
    SetObjectIp(Ip - 1);
  }

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  The ARRAY bytecode family                                          */
/* ------------------------------------------------------------------ */

/*  Dispatcher for the ARRAY opcode (0xC1).  Handles creation, resize,
 *  fill, copy, bulk init, size and raw content access.  EXIST, SPLIT and
 *  MERGE are not handled here and leave Status at 0x1000.
 *
 *  An array handle is a normal data handle whose header carries the
 *  element width in ElementSize and the element count in Index.
 */
void cMemoryArray(void)
{
  unsigned int    Status = 0x1000;
  unsigned short  Program = CurrentProgramId();
  int             Ip      = GetObjectIp();
  unsigned char   SubCode = *(unsigned char *)PrimParPointer();
  short           Handle;
  short           SourcePool;
  short           DestinationPool;
  short           DestinationHandle;
  int             Start;
  int             Count;
  int             Index;
  int             Value;
  int             ElementSize;
  int             NewCount;
  int             TotalBytes;
  int             i;
  void           *Base;
  void           *Source;
  void           *Destination;
  void           *Buffer;
  MEMORY_HEADER  *Header;

  switch (SubCode)
  {
    /*  DELETE  */
    case DELETE:
      Handle = *(short *)PrimParPointer();

      cMemoryFreeHandle(Program, Handle);
      Status = 0x100;
      break;

    /*  CREATE8  */
    case CREATE8:
      Count = *(int *)PrimParPointer();

      if (Count < 0)
      {
        Count = 0;
      }

      ElementSize = 1;

      if (cMemoryAlloc(Program, HANDLE_KIND_DATA, Count + HANDLE_HEADER,
                       &Base, &Handle) == 0)
      {
        Header = (MEMORY_HEADER *)Base;

        Header->Type        = 0;
        Header->ElementSize = ElementSize;
        Header->Index       = Count;

        Status = 0x100;
      }
      else
      {
        Status = 0x8000;
      }

      *(short *)PrimParPointer() = Handle;
      break;

    /*  CREATE16  */
    case CREATE16:
      Count = *(int *)PrimParPointer();

      ElementSize = 2;

      if (cMemoryAlloc(Program, HANDLE_KIND_DATA,
                       Count * ElementSize + HANDLE_HEADER,
                       &Base, &Handle) == 0)
      {
        Header = (MEMORY_HEADER *)Base;

        Header->Type        = 1;
        Header->ElementSize = ElementSize;
        Header->Index       = Count;

        Status = 0x100;
      }
      else
      {
        Status = 0x8000;
      }

      *(short *)PrimParPointer() = Handle;
      break;

    /*  CREATE32  */
    case CREATE32:
      Count = *(int *)PrimParPointer();

      ElementSize = 4;

      if (cMemoryAlloc(Program, HANDLE_KIND_DATA,
                       Count * ElementSize + HANDLE_HEADER,
                       &Base, &Handle) == 0)
      {
        Header = (MEMORY_HEADER *)Base;

        Header->Type        = 2;
        Header->ElementSize = ElementSize;
        Header->Index       = Count;

        Status = 0x100;
      }
      else
      {
        Status = 0x8000;
      }

      *(short *)PrimParPointer() = Handle;
      break;

    /*  CREATEF  */
    case CREATEF:
      Count = *(int *)PrimParPointer();

      ElementSize = 4;

      if (cMemoryAlloc(Program, HANDLE_KIND_DATA,
                       Count * ElementSize + HANDLE_HEADER,
                       &Base, &Handle) == 0)
      {
        Header = (MEMORY_HEADER *)Base;

        Header->Type        = 3;
        Header->ElementSize = ElementSize;
        Header->Index       = Count;

        Status = 0x100;
      }
      else
      {
        Status = 0x8000;
      }

      *(short *)PrimParPointer() = Handle;
      break;

    /*  RESIZE  */
    case RESIZE:
      Handle = *(short *)PrimParPointer();
      Count  = *(int *)PrimParPointer();

      if (cMemoryResize(Program, Handle, Count) == NULL)
      {
        Status = 0x8000;
      }
      else
      {
        Status = 0x100;
      }
      break;

    /*  FILL  */
    case FILL:
      Handle = *(short *)PrimParPointer();

      if (cMemoryGetPointer(Program, Handle, &Base) == 0)
      {
        Header = (MEMORY_HEADER *)Base;
        Index  = Header->Index;

        switch (Header->Type)
        {
          case 0:
            Value = *(unsigned char *)PrimParPointer();

            for (i = 0; i < Index; i++)
            {
              ((unsigned char *)Header->Data)[i] = (unsigned char)Value;
            }

            Status = 0x100;
            break;

          case 1:
            Value = *(unsigned short *)PrimParPointer();

            for (i = 0; i < Index; i++)
            {
              ((unsigned short *)Header->Data)[i] = (unsigned short)Value;
            }

            Status = 0x100;
            break;

          case 2:
          case 3:
            Value = *(int *)PrimParPointer();

            for (i = 0; i < Index; i++)
            {
              ((int *)Header->Data)[i] = Value;
            }

            Status = 0x100;
            break;
        }
      }
      break;

    /*  COPY  */
    case COPY:
      Handle            = *(short *)PrimParPointer();
      DestinationHandle = *(short *)PrimParPointer();

      Status = 0x8000;

      if ((cMemoryGetPointer(Program, Handle, &Source) == 0) &&
          (cMemoryGetPointer(Program, DestinationHandle, &Base) == 0) &&
          (((MEMORY_HEADER *)Source)->Type == ((MEMORY_HEADER *)Base)->Type))
      {
        Count  = ((MEMORY_HEADER *)Source)->Index;
        Status = 0x100;

        if (cMemoryResize(Program, DestinationHandle, Count) == NULL)
        {
          Status = 0x8000;
        }

        if ((Status == 0x100) &&
            (cMemoryGetPointer(Program, DestinationHandle, &Base) == 0))
        {
          TotalBytes = ((MEMORY_HEADER *)Source)->ElementSize * Count;

          memcpy(((MEMORY_HEADER *)Base)->Data,
                 ((MEMORY_HEADER *)Source)->Data, TotalBytes);
        }
        else
        {
          Status = 0x8000;
        }
      }
      break;

    /*  INIT8  */
    case INIT8:
      Handle = *(short *)PrimParPointer();
      Start  = *(int *)PrimParPointer();
      Count  = *(int *)PrimParPointer();

      Status = 0x8000;

      if ((cMemoryGetPointer(Program, Handle, &Base) == 0) &&
          (Start >= 0) &&
          ((Start + Count) <= ((MEMORY_HEADER *)Base)->Index))
      {
        Header = (MEMORY_HEADER *)Base;

        for (; Count != 0; Count--)
        {
          ((unsigned char *)Header->Data)[Start] =
              *(unsigned char *)PrimParPointer();
          Start++;
        }

        Status = 0x100;
      }
      break;

    /*  INIT16  */
    case INIT16:
      Handle = *(short *)PrimParPointer();
      Start  = *(int *)PrimParPointer();
      Count  = *(int *)PrimParPointer();

      Status = 0x8000;

      if ((cMemoryGetPointer(Program, Handle, &Base) == 0) &&
          (Start >= 0) &&
          ((Start + Count) <= ((MEMORY_HEADER *)Base)->Index))
      {
        Header = (MEMORY_HEADER *)Base;

        for (; Count != 0; Count--)
        {
          ((unsigned short *)Header->Data)[Start] =
              *(unsigned short *)PrimParPointer();
          Start++;
        }

        Status = 0x100;
      }
      break;

    /*  INIT32 and INITF  */
    case INIT32:
    case INITF:
      Handle = *(short *)PrimParPointer();
      Start  = *(int *)PrimParPointer();
      Count  = *(int *)PrimParPointer();

      Status = 0x8000;

      if ((cMemoryGetPointer(Program, Handle, &Base) == 0) &&
          (Start >= 0) &&
          ((Start + Count) <= ((MEMORY_HEADER *)Base)->Index))
      {
        Header = (MEMORY_HEADER *)Base;

        for (; Count != 0; Count--)
        {
          ((int *)Header->Data)[Start] = *(int *)PrimParPointer();
          Start++;
        }

        Status = 0x100;
      }
      break;

    /*  SIZE  */
    case SIZE:
      Handle = *(short *)PrimParPointer();
      Count  = 0;

      if (cMemoryGetPointer(Program, Handle, &Base) == 0)
      {
        Count = ((MEMORY_HEADER *)Base)->Index;
      }

      *(int *)PrimParPointer() = Count;
      Status = 0x100;
      break;

    /*  READ_CONTENT - copy raw bytes out of an array into a buffer.  */
    case READ_CONTENT:
      SourcePool = *(short *)PrimParPointer();
      Handle     = *(short *)PrimParPointer();
      Start      = *(int *)PrimParPointer();
      Count      = *(int *)PrimParPointer();
      Buffer     = PrimParPointer();

      Status = 0x8000;

      if (SourcePool == -1)
      {
        SourcePool = Program;
      }

      if (cMemoryGetPointer(SourcePool, Handle, &Base) == 0)
      {
        Header = (MEMORY_HEADER *)Base;

        if (VM_HANDLE >= 0)
        {
          Buffer = VmMemoryResize(VM_HANDLE, Count);
        }

        TotalBytes = Header->Index * Header->ElementSize;

        if ((Start >= 0) && (Buffer != NULL))
        {
          i = 0;

          while ((i < Count) && (Start < TotalBytes))
          {
            ((unsigned char *)Buffer)[i] = Header->Data[Start];
            i++;
            Start++;
          }

          while (i < Count)
          {
            ((unsigned char *)Buffer)[i] = 0;
            i++;
          }

          Status = 0x100;
        }
      }
      break;

    /*  WRITE_CONTENT - grow the array and copy raw bytes into it.  */
    case WRITE_CONTENT:
      DestinationPool = *(short *)PrimParPointer();
      Handle          = *(short *)PrimParPointer();
      Start           = *(int *)PrimParPointer();
      Count           = *(int *)PrimParPointer();
      Buffer          = PrimParPointer();

      Status = 0x8000;

      if (DestinationPool == -1)
      {
        DestinationPool = Program;
      }

      if (cMemoryGetPointer(DestinationPool, Handle, &Base) == 0)
      {
        Header      = (MEMORY_HEADER *)Base;
        ElementSize = Header->ElementSize;

        if (ElementSize != 0)
        {
          NewCount   = (Start + Count + ElementSize - 1) / ElementSize;
          TotalBytes = NewCount * ElementSize;

          Destination = cMemoryResize(DestinationPool, Handle, NewCount);

          if ((Destination != NULL) && (Start >= 0) && (Buffer != NULL))
          {
            i = 0;

            while ((i < Count) && (Start < TotalBytes))
            {
              ((unsigned char *)Destination)[Start] =
                  ((unsigned char *)Buffer)[i];
              i++;
              Start++;
            }

            Status = 0x100;
          }
        }
      }
      break;

    /*  READ_SIZE - number of bytes an array occupies.  */
    case READ_SIZE:
      SourcePool = *(short *)PrimParPointer();
      Handle     = *(short *)PrimParPointer();
      Count      = 0;

      Status = 0x8000;

      if (SourcePool == -1)
      {
        SourcePool = Program;
      }

      if (cMemoryGetPointer(SourcePool, Handle, &Base) == 0)
      {
        Header = (MEMORY_HEADER *)Base;
        Count  = Header->Index * Header->ElementSize;
      }

      *(int *)PrimParPointer() = Count;
      Status = 0x100;
      break;

    default:
      break;
  }

  if (Status == 0x1000)
  {
    SetObjectIp(Ip - 1);
  }

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  Arrays                                                             */
/* ------------------------------------------------------------------ */

/*  Write one element into an array handle, growing it if the index is
 *  past the end.
 *
 *  The handle header carries the element width, so the same opcode
 *  works for all four widths; the gaps left by a jump in the index are
 *  zeroed.
 */
void cMemoryArrayWrite(void)
{
  unsigned int    Status = 0x8000;
  unsigned short  Program = CurrentProgramId();
  short           Handle = *(short *)PrimParPointer();
  int             Index  = *(int *)PrimParPointer();
  int             Value  = *(int *)PrimParPointer();
  MEMORY_HEADER  *Header;
  void           *Base;
  unsigned char  *Data;
  unsigned int    OldBytes;
  unsigned int    NewBytes;
  unsigned int    Fill;

  if ((cMemoryGetPointer(Program, Handle, &Base) != 0) || (Index < 0))
  {
    return;
  }

  Header = (MEMORY_HEADER *)Base;

  Status = 0x100;
  Fill   = 0;

  if ((unsigned int)Header->Index < (unsigned int)(Index + 1))
  {
    OldBytes = (unsigned int)Header->ElementSize * (unsigned int)Header->Index;
    NewBytes = (unsigned int)Header->ElementSize * (unsigned int)Index;

    Fill = NewBytes - OldBytes;

    if (cMemoryResize(Program, Handle, Index + 1) == NULL)
    {
      Status = 0x8000;
    }
  }

  if ((Status == 0x100) &&
      (cMemoryGetPointer(Program, Handle, &Base) == 0))
  {
    Header = (MEMORY_HEADER *)Base;
    Data   = Header->Data;

    if (Fill != 0)
    {
      memset(Data + OldBytes, 0, Fill);
    }

    switch (Header->Type)
    {
      case 0:
        Data[Index] = (unsigned char)Value;
        break;

      case 1:
        *(unsigned short *)(Data + Index * 2) = (unsigned short)Value;
        break;

      case 2:
      case 3:
        *(int *)(Data + Index * 4) = Value;
        break;
    }
  }

  if (Status != 0x100)
  {
    SetDispatchStatus(Status);
  }
}


/*  Read one element out of an array handle.  */
void cMemoryArrayRead(void)
{
  unsigned int    Status = 0x8000;
  unsigned short  Program = CurrentProgramId();
  short           Handle = *(short *)PrimParPointer();
  int             Index  = *(int *)PrimParPointer();
  MEMORY_HEADER  *Header;
  void           *Base;
  unsigned char  *Data;

  if ((cMemoryGetPointer(Program, Handle, &Base) == 0) && (Index >= 0))
  {
    Header = (MEMORY_HEADER *)Base;

    if ((unsigned int)Index < (unsigned int)Header->Index)
    {
      Data = Header->Data;

      switch (Header->Type)
      {
        case 0:
          *(unsigned char *)PrimParPointer() = Data[Index];
          break;

        case 1:
          *(unsigned short *)PrimParPointer() =
              *(unsigned short *)(Data + Index * 2);
          break;

        case 2:
        case 3:
          *(int *)PrimParPointer() = *(int *)(Data + Index * 4);
          break;
      }

      Status = 0x100;
    }
  }

  if (Status != 0x100)
  {
    PrimParAdvance();
    SetDispatchStatus(Status);
  }
}


/*  Append one element at the end of an array handle.  */
void cMemoryArrayAppend(void)
{
  unsigned int    Status = 0x8000;
  unsigned short  Program = CurrentProgramId();
  short           Handle = *(short *)PrimParPointer();
  int             Value  = *(int *)PrimParPointer();
  MEMORY_HEADER  *Header;
  void           *Base;
  unsigned char  *Data;
  int             Index;

  if (cMemoryGetPointer(Program, Handle, &Base) != 0)
  {
    return;
  }

  Header = (MEMORY_HEADER *)Base;
  Index  = Header->Index;

  Status = 0x100;

  if (cMemoryResize(Program, Handle, Index + 1) == NULL)
  {
    Status = 0x8000;
  }

  if ((Status == 0x100) &&
      (cMemoryGetPointer(Program, Handle, &Base) == 0))
  {
    Header = (MEMORY_HEADER *)Base;
    Data   = Header->Data;

    switch (Header->Type)
    {
      case 0:
        Data[Index] = (unsigned char)Value;
        break;

      case 1:
        *(unsigned short *)(Data + Index * 2) = (unsigned short)Value;
        break;

      case 2:
      case 3:
        *(int *)(Data + Index * 4) = Value;
        break;
    }
  }

  if (Status != 0x100)
  {
    SetDispatchStatus(Status);
  }
}


/*  ARRAY_SIZE: the element count of a handle.  */
void cMemoryUsage(void)
{
  unsigned short  Program = CurrentProgramId();
  short           Handle  = *(short *)PrimParPointer();
  MEMORY_HEADER  *Header;
  void           *Base;
  int            *Result = (int *)PrimParPointer();

  *Result = 0;

  if (cMemoryGetPointer(Program, Handle, &Base) == 0)
  {
    Header = (MEMORY_HEADER *)Base;

    *Result = Header->Index;
  }
}

/* ------------------------------------------------------------------ */
/*  Folders, items and icons                                           */
/* ------------------------------------------------------------------ */

/*  A folder handle is one directory stream plus the items collected so
 *  far.  The browser opens the folder, then calls GET_FOLDER_ITEMS
 *  repeatedly; each call reads one entry and sorts it into the list.
 *
 *      +0x0000  DIR *           the stream, NULL once exhausted
 *      +0x0004  short           number of items collected
 *      +0x0006  u8              mode, 1 = folders only, else files
 *      +0x0007  u8              kind: 1 prjs, 2 apps, 3 tools, 0 other
 *      +0x0008  char[0x77]      the path
 *      +0x007F  char[127][0x34] item names, with extension
 *      +0x1A4B  u8[127]         item type, see cMemoryFindType
 *
 *  The item arrays are addressed 1-based in the original, which is why
 *  the names sit at +0x4B + n*0x34 and the types at +0x1A4A + n.
 */
#define   FOLDER_ITEMS        127
#define   FOLDER_NAME_SIZE    0x34
#define   FOLDER_SIZE         0x1ACC

typedef struct
{
  DIR           *Dir;                            /* +0x0000             */
  short          Count;                          /* +0x0004             */
  unsigned char  Mode;                           /* +0x0006             */
  unsigned char  Kind;                           /* +0x0007             */
  char           Path[0x77];                     /* +0x0008             */
  char           Name[FOLDER_ITEMS][FOLDER_NAME_SIZE]; /* +0x007F       */
  unsigned char  Type[FOLDER_ITEMS];             /* +0x1A4B             */
} FOLDER_HANDLE;

#define   FOLDER_ITEM(F, N)   ((F)->Name[(N) - 1])
#define   FOLDER_TYPE(F, N)   ((F)->Type[(N) - 1])

/*  Folder modes.  */
#define   FOLDER_MODE_FOLDERS 1

/*  Folder kinds.  */
#define   FOLDER_KIND_NONE    0
#define   FOLDER_KIND_PRJS    1
#define   FOLDER_KIND_APPS    2
#define   FOLDER_KIND_TOOLS   3

/*  Written by the UI to mark a name that did not fit the caller's
 *  buffer.  0x7F is not a valid character in a file name.
 */
#define   NAME_TRUNCATED      0x7F

/*  Favourite folders per kind, and the extension ranking the browser
 *  uses to order files.  These are exported data in .data.
 */
unsigned char        NoOfFavourites[4] = { 0, 6, 5, 8 };
unsigned char        FavouriteExts[33] =
{
  0, 0, 2, 1, 3, 0, 0, 4,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0
};
const char          *pFavourites[4][8] =
{
  { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
  { "", "BrkProg_SAVE", "BrkDL_SAVE", "SD_Card", "USB_Stick", "TEST",
    NULL, NULL },
  { "Port View", "Motor Control", "IR Control", "Brick Program",
    "Brick Datalog", NULL, NULL, NULL },
  { "Volume", "Sleep", "Bluetooth", "WiFi", "Brick Name", "Brick Info",
    "Test", "Debug" }
};


/*  Open a folder and allocate a handle for it.  Returns 0 on success,
 *  2 when the directory cannot be opened.
 */
int cMemoryOpenFolder(unsigned short Pool, unsigned char Mode, char *Path,
                      short *Handle)
{
  int             Result;
  void           *Base;
  FOLDER_HANDLE  *Folder;

  Result = cMemoryAlloc(Pool, HANDLE_KIND_DATA, FOLDER_SIZE, &Base, Handle);

  if (Result == 0)
  {
    Folder = (FOLDER_HANDLE *)Base;

    Folder->Dir   = NULL;
    Folder->Count = 0;
    Folder->Mode  = Mode;

    snprintf(Folder->Path, 0x77, "%s", Path);

    Folder->Dir = opendir(Folder->Path);

    if (Folder->Dir == NULL)
    {
      Result = 2;
    }
    else if (strcmp(Path, "../prjs") == 0)
    {
      Folder->Kind = FOLDER_KIND_PRJS;
    }
    else if (strcmp(Path, "../apps") == 0)
    {
      Folder->Kind = FOLDER_KIND_APPS;
    }
    else if (strcmp(Path, "../tools") == 0)
    {
      Folder->Kind = FOLDER_KIND_TOOLS;
    }
    else
    {
      Folder->Kind = FOLDER_KIND_NONE;
    }
  }

  return Result;
}


/*  Close a folder handle and release it.  *Handle is cleared.  */
void cMemoryCloseFolder(unsigned short Pool, short *Handle)
{
  void           *Base;
  FOLDER_HANDLE  *Folder;

  if (cMemoryGetPointer(Pool, *Handle, &Base) == 0)
  {
    Folder = (FOLDER_HANDLE *)Base;

    if (Folder->Dir != NULL)
    {
      closedir(Folder->Dir);
    }

    cMemoryFreePool(Pool, (int)Base);
  }

  *Handle = 0;
}


/*  Collect the next entry of a folder.
 *
 *  Returns 1 while there is more to read and 0 at the end (or when the
 *  handle is already closed); 2 is a bad handle.  *Count is the number
 *  of items collected so far, so the caller loops until it stops
 *  growing.
 *
 *  In folder mode only directories and symlinks are kept, in file mode
 *  only regular files whose extension the browser knows.
 */
int cMemoryGetFolderItems(unsigned short Pool, short Handle, short *Count)
{
  int             Result;
  void           *Base;
  FOLDER_HANDLE  *Folder;
  struct dirent  *Entry;
  char            Extension[5];

  Result = cMemoryGetPointer(Pool, Handle, &Base);

  *Count = 0;

  if (Result == 0)
  {
    Folder = (FOLDER_HANDLE *)Base;

    if (Folder->Dir != NULL)
    {
      Entry = readdir(Folder->Dir);

      if (Entry == NULL)
      {
        cMemorySortList((int)Base);

        closedir(Folder->Dir);
        Folder->Dir = NULL;
      }
      else
      {
        if ((Folder->Count < FOLDER_ITEMS) &&
            (Entry->d_name[0] != '.') &&
            (strcmp(Entry->d_name, "CVS") != 0))
        {
          if (Folder->Mode == FOLDER_MODE_FOLDERS)
          {
            if ((Entry->d_type == DT_DIR) || (Entry->d_type == DT_LNK))
            {
              cMemorySortEntry(Base, Entry->d_type, Entry->d_name);
            }
          }
          else if (Entry->d_type == DT_REG)
          {
            FindName(Entry->d_name, NULL, NULL, Extension);

            if (cMemoryFindType(Extension) != 0)
            {
              cMemorySortEntry(Base, Entry->d_type, Entry->d_name);
            }
          }
        }

        Result = 1;
      }
    }

    *Count = Folder->Count;
  }

  return Result;
}


/*  Add one name to a folder handle and keep the list in favourite order.
 *
 *  A directory is ranked by its position in pFavourites, a file by the
 *  rank of its extension in FavouriteExts.  Rank '!' (0x21) means "not
 *  a favourite" and suppresses the re-sort, so such entries simply stay
 *  where they were appended.
 */
void cMemorySortEntry(void *Base, char Type, char *Name)
{
  FOLDER_HANDLE  *Folder = (FOLDER_HANDLE *)Base;
  char            Kind;
  char            Rank;
  char            Best;
  char            i;
  char            j;
  char            SwapType;
  char            Temp[FOLDER_NAME_SIZE];
  int             Dot;

  Kind = (char)Folder->Kind;
  Rank = (char)NoOfFavourites[(int)Kind];
  Best = Rank;

  if ((Type == DT_DIR) || (Type == DT_LNK))
  {
    if (Kind == FOLDER_KIND_PRJS)
    {
      Best = 0;

      for (i = 1; i < (char)NoOfFavourites[(int)Kind]; i++)
      {
        if (strcmp(Name, pFavourites[(int)Kind][(int)i]) == 0)
        {
          Best = i;
        }
      }
    }
    else
    {
      for (i = 0; i < (char)NoOfFavourites[(int)Kind]; i++)
      {
        if (strcmp(Name, pFavourites[(int)Kind][(int)i]) == 0)
        {
          Best = i;
        }
      }
    }
  }
  else
  {
    for (Dot = 0; (Name[Dot] != 0) && (Name[Dot] != '.'); Dot++)
      ;

    Best = (char)FavouriteExts[cMemoryFindType(Name + Dot)];

    if (Best == 0)
    {
      Best = '!';
    }

    Rank = '!';
  }

  snprintf(FOLDER_ITEM(Folder, Folder->Count + 1), FOLDER_NAME_SIZE,
           "%s", Name);

  FOLDER_TYPE(Folder, Folder->Count + 1) = (unsigned char)Best;

  Folder->Count++;

  if (Best < Rank)
  {
    for (i = 0; i < (Folder->Count - 1); i++)
    {
      for (j = 0; j < (Folder->Count - 1); j++)
      {
        if ((signed char)FOLDER_TYPE(Folder, j + 2) <
            (signed char)FOLDER_TYPE(Folder, j + 1))
        {
          SwapType = (char)FOLDER_TYPE(Folder, j + 1);

          strcpy(Temp, FOLDER_ITEM(Folder, j + 1));
          FOLDER_TYPE(Folder, j + 1) = FOLDER_TYPE(Folder, j + 2);
          strcpy(FOLDER_ITEM(Folder, j + 1), FOLDER_ITEM(Folder, j + 2));

          FOLDER_TYPE(Folder, j + 2) = (unsigned char)SwapType;
          strcpy(FOLDER_ITEM(Folder, j + 2), Temp);
        }
      }
    }
  }
}


/*  Reserved for a final ordering pass; the original loop does nothing
 *  beyond walking the list, so the ordering is done as items arrive.
 */
void cMemorySortList(int Base)
{
  short  i;
  short  Count = *(short *)(Base + 4);

  for (i = 0; i < Count; i++)
    ;
}


/*  Name and type of item <Index> of a folder.
 *
 *  The name is copied without its extension and truncated to <Length>
 *  characters with a 0x7F marker when it does not fit.  *Type is set to
 *  0x7F when the item cannot be resolved.
 */
int cMemoryGetItemName(unsigned short Pool, short Handle, short Index,
                       char Length, char *Name, unsigned char *Type,
                       unsigned char *Rank)
{
  int             Result;
  void           *Base;
  FOLDER_HANDLE  *Folder;
  char            LocalName[FOLDER_NAME_SIZE];
  char            Extension[5];
  char            LocalRank;

  Result = cMemoryGetPointer(Pool, Handle, &Base);

  *Type = 0;
  *Rank = NAME_TRUNCATED;
  *Name = 0;

  if (Result == 0)
  {
    Folder = (FOLDER_HANDLE *)Base;

    if ((Index < 1) || (Folder->Count < Index))
    {
      Result = 2;
    }
    else if (Length < 2)
    {
      Result = 2;
    }
    else
    {
      if (cMemoryCheckFilename(FOLDER_ITEM(Folder, Index), NULL, LocalName,
                               Extension) == 0)
      {
        *Type = cMemoryFindType(Extension);

        if ((size_t)Length <= strlen(LocalName))
        {
          LocalName[Length - 2] = NAME_TRUNCATED;
          LocalName[Length - 1] = 0;
        }

        snprintf(Name, Length, "%s", LocalName);

        LocalRank = (char)FOLDER_TYPE(Folder, Index);

        *Rank = (unsigned char)LocalRank;
      }
      else
      {
        Result = 2;
      }
    }
  }

  return Result;
}


/*  Load the icon of item <Index>: "<folder>/<item>/icon.rgf".  The
 *  buffer is a fresh data handle in the same pool.
 */
int cMemoryGetItemIcon(unsigned short Pool, short Handle, short Index,
                       short *IconHandle, void **Icon)
{
  int             Result;
  void           *Base;
  void           *Buffer;
  FOLDER_HANDLE  *Folder;
  char            Path[120];
  struct stat     Info;
  int             File;
  size_t          Size;

  Result = cMemoryGetPointer(Pool, Handle, &Base);

  if ((Result == 0) && (Index > 0))
  {
    Folder = (FOLDER_HANDLE *)Base;

    Result = 2;

    if (Index <= Folder->Count)
    {
      snprintf(Path, 0x77, "%s/%s/%s%s", Folder->Path,
               FOLDER_ITEM(Folder, Index), "icon", ".rgf");

      File = open(Path, O_RDONLY);

      if (File > 2)
      {
        stat(Path, &Info);
        Size = Info.st_size;

        if ((cMemoryAlloc(Pool, HANDLE_KIND_DATA, Size, &Buffer,
                          IconHandle) == 0) &&
            (read(File, Buffer, Size) == Size))
        {
          *Icon  = Buffer;
          Result = 0;
        }

        close(File);
      }
    }
  }

  return Result;
}


/*  Read the first line of "<sys/settings>/<item>.rtf" into <Text>.
 *
 *  Reading stops at a TAB, CR or LF, and at most <Length> - 1
 *  characters are stored.  The buffer is cleared first, so a missing
 *  file leaves an empty string.
 */
int cMemoryGetItemText(unsigned short Pool, short Handle, short Index,
                       char Length, char *Text)
{
  int             Result;
  void           *Base;
  FOLDER_HANDLE  *Folder;
  char            Path[120];
  char            Byte;
  char            Left;
  char            More;
  int             File;

  for (Left = 0; Left < Length; Left++)
  {
    Text[Left] = 0;
  }

  Result = cMemoryGetPointer(Pool, Handle, &Base);

  if (Result == 0)
  {
    Folder = (FOLDER_HANDLE *)Base;

    if ((Index < 1) || (Folder->Count < Index) || (Length == 0))
    {
      Result = 2;
    }
    else
    {
      snprintf(Path, 0x77, "%s/%s%s", "../sys/settings",
               FOLDER_ITEM(Folder, Index), ".rtf");

      File = open(Path, O_RDONLY);

      if (File > 2)
      {
        Result = 0;
        More   = 1;
        Left   = Length;

        while ((More == 1) && (Left > 1))
        {
          More = (char)read(File, &Byte, 1);

          if ((Byte == '\t') || (Byte == '\r') || (Byte == '\n'))
          {
            More = 0;
          }

          if (More != 0)
          {
            *Text++ = Byte;
            *Text   = 0;
            Left--;
          }
        }

        close(File);
      }
    }
  }

  return Result;
}


/*  Write "<folder>/<item>/text.rtf" with <Text>.  */
int cMemorySetItemText(unsigned short Pool, short Handle, short Index,
                       char *Text)
{
  int             Result;
  void           *Base;
  FOLDER_HANDLE  *Folder;
  char            Path[120];
  char            Length;
  FILE           *File;

  Length = (char)strlen(Text);

  Result = cMemoryGetPointer(Pool, Handle, &Base);

  if (Result == 0)
  {
    Folder = (FOLDER_HANDLE *)Base;

    if ((Index < 1) || (Folder->Count < Index) || (Length == 0))
    {
      Result = 2;
    }
    else
    {
      snprintf(Path, 0x77, "%s/%s/%s%s", Folder->Path,
               FOLDER_ITEM(Folder, Index), "text", ".rtf");

      File = fopen(Path, "wb");

      if (File != NULL)
      {
        fwrite(Text, 1, (int)Length, File);
        Result = 0;
        fclose(File);
      }
    }
  }

  return Result;
}


/*  Full path of item <Index> without its extension, plus its type.  */
int cMemoryGetItem(unsigned short Pool, short Handle, short Index,
                   char Length, char *Path, unsigned char *Type)
{
  int             Result;
  void           *Base;
  FOLDER_HANDLE  *Folder;
  char            FolderName[0x54];
  char            LocalName[0x20];
  char            Extension[5];

  Result = cMemoryGetPointer(Pool, Handle, &Base);

  *Type = 0;
  *Path = 0;

  if (Result == 0)
  {
    Folder = (FOLDER_HANDLE *)Base;

    if ((Index < 1) || (Folder->Count < Index))
    {
      Result = 2;
    }
    else
    {
      if (cMemoryCheckFilename(FOLDER_ITEM(Folder, Index), FolderName,
                               LocalName, Extension) == 0)
      {
        *Type = cMemoryFindType(Extension);

        snprintf(Path, Length, "%s%s/%s", Folder->Path, FolderName,
                 LocalName);
      }
      else
      {
        Result = 2;
      }
    }
  }

  return Result;
}


/*  Load the icon of the <Index>th entry of a folder straight from disk,
 *  as "<folder><name>/icon.rgf", into a fresh handle of the current
 *  program.
 */
int cMemoryGetIcon(char *Folder, char Index, void **Icon)
{
  int             Result = 2;
  unsigned short  Program = CurrentProgramId();
  char            Path[120];
  char            Name[FOLDER_NAME_SIZE];
  short           Handle;
  void           *Buffer;
  FILE           *File;
  long            Size;
  size_t          Got;

  cMemoryGetSubFolderName((int)Index, FOLDER_NAME_SIZE, Folder, Name);

  if (Name[0] != 0)
  {
    snprintf(Path, 0x77, "%s%s/%s%s", Folder, Name, "icon", ".rgf");

    File = fopen(Path, "rb");

    if (File != NULL)
    {
      fseek(File, 0, SEEK_END);
      Size = ftell(File);
      rewind(File);

      if (cMemoryAlloc(Program, HANDLE_KIND_DATA, (unsigned int)Size,
                       &Buffer, &Handle) == 0)
      {
        Got = fread(Buffer, 1, (size_t)Size, File);

        if (Got == (size_t)Size)
        {
          *Icon  = Buffer;
          Result = 0;
        }
      }

      fclose(File);
    }
  }

  return Result;
}


/*  Read "<program folder><name>.rgf" into <Buffer>, at most <Size>
 *  bytes.  Returns 0 on success.
 */
int cMemoryGetImage(char *Name, short Size, void *Buffer)
{
  int    Result = 2;
  char   Path[120];
  int    File;

  if (ConstructFilename(CurrentProgramId(), Name, Path, ".rgf") == 0)
  {
    File = open(Path, O_RDONLY);

    if (File > 2)
    {
      read(File, Buffer, (int)Size);
      close(File);
      Result = 0;
    }
  }

  return Result;
}


/*  The remembered folder of a program, the same string ConstructFilename
 *  falls back to.  This is what the UI shows as a resource path.
 */
void cMemoryGetResourcePath(unsigned short Program, char *Path, char Length)
{
  snprintf(Path, (int)Length, "%s",
           MemoryInstance + OFF_PROGRAM_FOLDER + Program * 0x54);
}


/*  Build a path from a program-relative name.
 *
 *  A name that starts with '.', '/', '~' or '"' is taken as it is (it is
 *  already absolute or explicitly relative), everything else is prefixed
 *  with the program's folder.  0x22 is a double quote, written this way
 *  because the project's brace checker mis-parses a quoted '"'.
 */
void cMemoryFilename(unsigned short Program, char *Name, char *Extension,
                     char Length, char *Path)
{
  if ((Name[0] == '.') || (Name[0] == '/') ||
      (Name[0] == '~') || (Name[0] == 0x22))
  {
    snprintf(Path, (int)Length, "%s%s", Name, Extension);
  }
  else
  {
    snprintf(Path, (int)Length, "%s%s%s",
             MemoryInstance + OFF_PROGRAM_FOLDER + Program * 0x54,
             Name, Extension);
  }
}


/*  Like cMemoryFindSubFolders but ordered with the C library's
 *  alphasort() instead of the browser's own comparator.
 */
int cMemoryFindFiles(char *Folder)
{
  struct dirent **List;
  int             Count;
  int             i;
  unsigned char   Result = 0;

  Count = scandir(Folder, &List, NULL, alphasort);

  if (Count >= 0)
  {
    for (i = 0; i < Count; i++)
    {
      if ((List[i]->d_name[0] != '.') &&
          !((List[i]->d_name[0] == 'C') &&
            (List[i]->d_name[1] == 'V') &&
            (List[i]->d_name[2] == 'S')))
      {
        Result++;
      }

      free(List[i]);
    }

    free(List);
  }

  return Result;
}


/*  Is a removable medium mounted?  <Media>[0] is 'm' for the SD card and
 *  's' for the USB stick.  Returns 0 when the matching mount point is
 *  present, 2 otherwise.
 */
int cMemoryGetMediaName(char *Media)
{
  int             Result = 2;
  FILE           *Mounts;
  struct mntent  *Entry;

  Mounts = setmntent("/proc/mounts", "r");

  while ((Entry = getmntent(Mounts)) != NULL)
  {
    if ((Media[0] == 'm') && (strcmp(Entry->mnt_dir, "/media/card") == 0))
    {
      Result = 0;
    }

    if ((Media[0] == 's') && (strcmp(Entry->mnt_dir, "/media/usb") == 0))
    {
      Result = 0;
    }
  }

  endmntent(Mounts);

  return Result;
}


/*  Split recent-file entry <Index> (1..10) into a full path, the bare
 *  name and the type.  Both strings are truncated to <Length> with the
 *  0x7F marker.
 */
int cMemoryGetCacheName(char Index, char Length, char *Path, char *Name,
                        unsigned char *Type)
{
  int             Result = 2;
  char            Local[120];
  char            Folder[0x54];
  char            LocalName[0x20];
  char            Extension[5];

  *Path = 0;
  *Name = 0;
  *Type = 0;

  if ((Index > 0) && (Index < (CACHE_ENTRIES + 1)))
  {
    snprintf(Local, 0x78, "%s", MEMORY_CACHE_1(Index));

    if (cMemoryCheckFilename(Local, Folder, LocalName, Extension) == 0)
    {
      snprintf(Path, (int)Length, "%s", Local);

      if (Length > 1)
      {
        if ((size_t)Length <= strlen(LocalName))
        {
          LocalName[Length - 2] = NAME_TRUNCATED;
          LocalName[Length - 1] = 0;
        }

        snprintf(Name, (int)Length, "%s", LocalName);

        *Type  = cMemoryFindType(Extension);
        Result = 0;
      }
    }
  }

  return Result;
}


/*  Number of non-empty entries in the recent-file list.  */
int cMemoryGetCacheFiles(void)
{
  unsigned char  Count = 0;
  int            i;

  for (i = 0; i < CACHE_ENTRIES; i++)
  {
    if (MEMORY_CACHE(i)[0] != 0)
    {
      Count++;
    }
  }

  return (int)Count;
}


/* ------------------------------------------------------------------ */
/*  The FILENAME bytecode family                                       */
/* ------------------------------------------------------------------ */

/*  Dispatcher for the FILENAME opcode (0xC6).  It is the string-side
 *  companion of cMemoryFile: it answers existence and size questions,
 *  splits names, packs and unpacks .raf archives and hands out the
 *  program folder.
 *
 *  All output strings are handles: the operand decoder leaves the
 *  handle number in VM_HANDLE, so each result is resized through it
 *  before being written.
 */
void cMemoryFileName(void)
{
  unsigned short  Program = CurrentProgramId();
  unsigned char   SubCode = *(unsigned char *)PrimParPointer();
  char           *Name;
  char           *Extension;
  char           *Folder;
  char           *Buffer;
  char            Length;
  char            WriteLength;
  char            Found;
  int             Size;
  int             Count;
  short           FolderHandle;
  short           BufferHandle;
  short           ExtensionHandle;
  char            Path[120];
  char            LocalFolder[0x54];
  char            LocalName[0x20];
  char            LocalExtension[5];
  char            Command[270];
  struct stat     Info;

  switch (SubCode)
  {
    /*  Does the file exist?  */
    case 0x10:
      Name = (char *)PrimParPointer();

      cMemoryFilename(Program, Name, "", 0x77, Path);

      Found = 0;

      if (stat(Path, &Info) == 0)
      {
        Found = 1;
      }

      *(unsigned char *)PrimParPointer() = Found;
      break;

    /*  Size of a file or folder: entry count and kilobytes.  */
    case 0x11:
      Name = (char *)PrimParPointer();

      cMemoryFilename(Program, Name, "", 0x77, Path);

      Size = cMemoryFindSize(Path, &Count);

      *(int *)PrimParPointer() = Count;
      *(int *)PrimParPointer() = Size;
      break;

    /*  Split a path into folder, name and extension, into three handles. */
    case 0x12:
      Name      = (char *)PrimParPointer();
      Length    = *(char *)PrimParPointer();
      Folder    = (char *)PrimParPointer();
      FolderHandle = VM_HANDLE;
      Buffer    = (char *)PrimParPointer();
      BufferHandle = VM_HANDLE;
      Extension = (char *)PrimParPointer();
      ExtensionHandle = VM_HANDLE;

      FindName(Name, LocalFolder, LocalName, LocalExtension);

      WriteLength = Length;

      if (FolderHandle >= 0)
      {
        Size = (int)strlen(LocalFolder) + 1;

        if (Size > 0)
        {
          Folder = (char *)VmMemoryResize(FolderHandle, Size);
        }

        WriteLength = (char)Size;
      }

      snprintf(Folder, (int)WriteLength, "%s", LocalFolder);

      WriteLength = Length;

      if (BufferHandle >= 0)
      {
        Size = (int)strlen(LocalName) + 1;

        if (Size > 0)
        {
          Buffer = (char *)VmMemoryResize(BufferHandle, Size);
        }

        WriteLength = (char)Size;
      }

      snprintf(Buffer, (int)WriteLength, "%s", LocalName);

      WriteLength = Length;

      if (ExtensionHandle >= 0)
      {
        Size = (int)strlen(LocalExtension) + 1;

        if (Size > 0)
        {
          Extension = (char *)VmMemoryResize(ExtensionHandle, Size);
        }

        WriteLength = (char)Size;
      }

      snprintf(Extension, (int)WriteLength, "%s", LocalExtension);
      break;

    /*  Join three strings into a path, into the fourth handle.  */
    case 0x13:
      Folder    = (char *)PrimParPointer();
      Buffer    = (char *)PrimParPointer();
      Extension = (char *)PrimParPointer();
      Length    = *(char *)PrimParPointer();
      Name      = (char *)PrimParPointer();
      BufferHandle = VM_HANDLE;

      snprintf(Path, 0x77, "%s/%s%s", Folder, Buffer, Extension);

      WriteLength = Length;

      if (BufferHandle >= 0)
      {
        Size = (int)strlen(Path) + 1;

        if (Size > 0)
        {
          Name = (char *)VmMemoryResize(BufferHandle, Size);
        }

        WriteLength = (char)Size;
      }

      snprintf(Name, (int)WriteLength, "%s", Path);
      break;

    /*  Is the name valid?  */
    case 0x14:
      Name = (char *)PrimParPointer();

      Found = 0;

      if (cMemoryCheckFilename(Name, NULL, NULL, NULL) == 0)
      {
        Found = 1;
      }

      *(unsigned char *)PrimParPointer() = Found;
      break;

    /*  Pack a folder into <folder><name>.raf with tar.  */
    case 0x15:
      Name = (char *)PrimParPointer();

      FindName(Name, LocalFolder, LocalName, LocalExtension);

      snprintf(Command, 270, "tar -cz -f %s%s%s -C %s %s%s &> /dev/null",
               LocalFolder, LocalName, ".raf", LocalFolder, LocalName,
               LocalExtension);

      system(Command);
      sync();
      break;

    /*  Unpack a .raf archive.  */
    case 0x16:
      Name = (char *)PrimParPointer();

      FindName(Name, LocalFolder, LocalName, LocalExtension);

      snprintf(Command, 270, "tar -xz -f %s%s%s -C %s &> /dev/null",
               LocalFolder, LocalName, ".raf", LocalFolder);

      system(Command);
      sync();
      break;

    /*  The program's folder, trailing slash removed.  */
    case 0x17:
      Length = *(char *)PrimParPointer();
      Name   = (char *)PrimParPointer();
      BufferHandle = VM_HANDLE;

      cMemoryGetResourcePath(Program, Path, 0x77);

      Size = (int)strlen(Path);

      if ((Size > 0) && (Path[Size - 1] == '/'))
      {
        Path[Size - 1] = 0;
        Size--;
      }

      WriteLength = Length;

      if (BufferHandle >= 0)
      {
        Size++;

        if (Size > 0)
        {
          Name = (char *)VmMemoryResize(BufferHandle, Size);
        }

        WriteLength = (char)Size;
      }

      if (Name != NULL)
      {
        snprintf(Name, (int)WriteLength, "%s", Path);
      }
      break;

    default:
      break;
  }
}
