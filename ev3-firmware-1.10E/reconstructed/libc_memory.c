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
 */

#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <unistd.h>
#include  <fcntl.h>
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
#define   OFF_LAST_RUN        0x76DC
#define   OFF_LAST_RUN_SIZE   0x528

/*  Module state.  [sym]  */
unsigned char   MemoryInstance[0x8000];      /* [sym] */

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

/*  The header in front of every payload.  */
typedef struct
{
  int            Index;          /* +0x00  element count               */
  int            Length;         /* +0x04  bytes in use                */
  unsigned char  ElementSize;    /* +0x08  arrays resize by this       */
  unsigned char  Type;           /* +0x09  0..3 = 8/16/32 bit or float */
  unsigned char  Pad0A[2];
  unsigned char  Data[0];        /* +0x0C                              */
} HANDLE_HEADER;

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
 *  0 none, 1 CR, 2 LF, 3 CRLF, 4 TAB, 5 space, 6 comma, 7 CRLF
 *  (the last one also stops on an empty line).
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
int   FindName(char *Path, char *Name, char *Extension, char *Folder);
int   ValidateString(char *Text, int Mode);
void  LogErrorNumber(int Number);
char  LogErrorNumberExists(int Number);
void  cMemoryFile(void);
void  cMemoryArray(void);
void  cMemoryFileName(void);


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
  HANDLE_HEADER  *Header = NULL;
  void           *Base;
  unsigned int    Size;

  if (cMemoryGetPointer(Pool, Handle, &Base) != 0)
  {
    return NULL;
  }

  Header = (HANDLE_HEADER *)Base;

  Size = (unsigned int)Header->ElementSize * (unsigned int)Count + HANDLE_HEADER;

  Base = (void *)cMemoryReallocate(Pool, Handle, Size);

  if (Base != NULL)
  {
    Header = (HANDLE_HEADER *)Base;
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

/*  Validate a file name and split it into name, extension and folder.
 *  Every component has a hard length limit because the callers hand in
 *  fixed 120-byte buffers.
 */
int cMemoryCheckFilename(char *Path, char *Name, char *Extension,
                         char *Folder)
{
  char   LocalName[120];
  char   LocalExt[120];
  char   LocalFolder[120];
  int    Result = 2;

  if (strlen(Path) >= 0x78)
  {
    goto Fail;
  }

  FindName(Path, LocalName, LocalExt, LocalFolder);

  if (strlen(LocalName) >= 0x54)
  {
    goto Fail;
  }

  if (Name != NULL)
  {
    strcpy(Name, LocalName);
  }

  if (strlen(LocalExt) >= 0x20)
  {
    goto Fail;
  }

  if (Extension != NULL)
  {
    strcpy(Extension, LocalExt);
  }

  if (strlen(LocalFolder) >= 5)
  {
    goto Fail;
  }

  if (Folder != NULL)
  {
    strcpy(Folder, LocalFolder);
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

  if (ConstructFilename(1, Path, Full, &Delimiter[0][0]) != 0)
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
                    unsigned short *Handle, long long *Size)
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
 *  Terminator 7 also stops on an empty line, which is how the UI reads
 *  blocks of text out of a file.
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
  short          Program = CurrentProgramId();

  if (cMemoryGetPointer(Pool, Handle, &Base) != 0)
  {
    return Result;
  }

  File = (FILE_HANDLE *)Base;

  if ((File->File < 4) || (File->Mode != MEMORY_MODE_READ))
  {
    return Result;
  }

  if ((Program >= 0) && (Length > 0))
  {
    Buffer = (char *)VmMemoryResize(Program, Length);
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
        /*  CRLF, and an empty line ends the read too.  */
        if ((Byte == '\n') && (Previous == '\r'))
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
  HANDLE_HEADER  *Header;
  void           *Base;
  unsigned char  *Data;
  unsigned int    OldBytes;
  unsigned int    NewBytes;
  unsigned int    Fill;

  if ((cMemoryGetPointer(Program, Handle, &Base) != 0) || (Index < 0))
  {
    return;
  }

  Header = (HANDLE_HEADER *)Base;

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
    Header = (HANDLE_HEADER *)Base;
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
  HANDLE_HEADER  *Header;
  void           *Base;
  unsigned char  *Data;

  if ((cMemoryGetPointer(Program, Handle, &Base) == 0) && (Index >= 0))
  {
    Header = (HANDLE_HEADER *)Base;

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
  HANDLE_HEADER  *Header;
  void           *Base;
  unsigned char  *Data;
  int             Index;

  if (cMemoryGetPointer(Program, Handle, &Base) != 0)
  {
    return;
  }

  Header = (HANDLE_HEADER *)Base;
  Index  = Header->Index;

  Status = 0x100;

  if (cMemoryResize(Program, Handle, Index + 1) == NULL)
  {
    Status = 0x8000;
  }

  if ((Status == 0x100) &&
      (cMemoryGetPointer(Program, Handle, &Base) == 0))
  {
    Header = (HANDLE_HEADER *)Base;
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
  HANDLE_HEADER  *Header;
  void           *Base;
  int            *Result = (int *)PrimParPointer();

  *Result = 0;

  if (cMemoryGetPointer(Program, Handle, &Base) == 0)
  {
    Header = (HANDLE_HEADER *)Base;

    *Result = Header->Index;
  }
}

/* ------------------------------------------------------------------ */
/*  Not transcribed                                                    */
/*                                                                     */
/*  The file and folder side of the library is declared and called     */
/*  exactly as the original does, but its body is still only in        */
/*  decompiled/lib/.  Sizes from the symbol table:                     */
/*                                                                     */
/*    cMemoryFile               8556   the bytecode FILE_* dispatcher  */
/*    cMemoryArray              4204   the bytecode ARRAY_* dispatcher */
/*    cMemoryFileName           2000                                   */
/*    cMemorySortEntry          1264                                   */
/*    cMemoryGetSubFolderName    792                                   */
/*    cMemoryGetCacheName        640                                   */
/*    cMemoryGetItemText         632                                   */
/*    cMemoryArrayWrite          672                                   */
/*    cMemoryReadFile            660                                   */
/*    cMemoryArrayAppend         532                                   */
/*    cMemoryGetFolderItems      528                                   */
/*    cMemoryGetItemName         528                                   */
/*    cMemoryOpenFile            484                                   */
/*    cMemoryWriteFile           484                                   */
/*    cMemoryGetItemIcon         484                                   */
/*    cMemoryFindLogName         480                                   */
/*    cMemoryGetFileHandle       464                                   */
/*    cMemoryOpenFolder          440                                   */
/*    cMemoryArrayRead           440                                   */
/*    cMemorySetItemText         424                                   */
/*    cMemoryGetUsage            416  (transcribed above)              */
/*    cMemoryGetIcon             400                                   */
/*    cMemoryGetItem             392                                   */
/*    cMemoryFindType            380                                   */
/*    cMemoryFindSize            372                                   */
/*    cMemoryDeleteCacheFile     360                                   */
/*    cMemoryFindSubFolders      336                                   */
/*    cMemoryFindFiles           328                                   */
/*    cMemoryGetMediaName        316                                   */
/*    cMemoryConstructFilename   316                                   */
/*    cMemorySort                284                                   */
/*    cMemoryDeleteSubFolders    272                                   */
/*    cMemoryFilename            268                                   */
/*    cMemoryFindLogName         480                                   */
/*    cMemoryGetCacheFiles       172                                   */
/*    cMemoryCloseFolder         156                                   */
/*    cMemoryCheckOpenWrite      136                                   */
/*    cMemoryCloseFile           100                                   */
/*    cMemorySortList             80                                   */
/*    cMemoryUsage                 84                                  */
/*    FindName                   584                                   */
/*    ConstructFilename          316                                   */
/*    FindDot                    124                                   */
/*    cMemoryGetResourcePath     120                                   */
/*    cMemoryGetImage            184                                   */
/*                                                                     */
/*  The remaining symbols are the compiler's soft-float runtime.       */
/*  Full list: decompiled/libinfo/libc_memory.txt                      */
 */
