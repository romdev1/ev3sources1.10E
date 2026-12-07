/*
 *  libc_input.c  --  the VM's sensor and motor-port input layer
 *
 *  Reconstructed from libc_input.so of firmware 1.10E.
 *
 *  This library owns everything that hangs off the six input ports and
 *  the four output ports: it decodes the analog front end, keeps the
 *  type database that tells it what is plugged in, drives the UART and
 *  I2C sensor protocols, and exposes the bytecode INPUT_* opcodes.
 *
 *  Layout:
 *
 *    INPUT_INSTANCE    one global, 105 448 bytes
 *    TYPE_DATA         one entry per known sensor type, 0x38 bytes
 *    IIC_STRING        one entry per known I2C device, 0x2C bytes
 *    DEVICE            one entry per port, 0x40 bytes
 *
 *  The instance keeps three mmap'ed driver pages - analog, UART and IIC -
 *  so the fast path reads sensor values straight out of shared memory
 *  instead of going through a syscall.
 *
 *  Scope: the type database, the port bookkeeping, the analog decoding
 *  entry points and the bytecode wrappers are transcribed.  The two
 *  large state machines (cInputDevice, 10 KB, and cInputDcmUpdate, 3 KB)
 *  and the per-mode read helpers are declared and called as the
 *  original does; their sizes are listed at the end.
 *
 *  Offsets below are the ones that appear in the decompiled code; where
 *  a field's meaning is not certain it is named after its role and the
 *  offset is given in the comment.
 *  ЭТОТ ФАЙЛ НУЖЕН: часть функций этого модуля отсутствует в
 *  официальном исходнике LEGO, и здесь они восстановлены по образу.
 */

#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <unistd.h>
#include  <fcntl.h>
#include  <sys/mman.h>
#include  <sys/types.h>

#include  "lms2012.h"


/* ------------------------------------------------------------------ */
/*  Sizes                                                              */
/* ------------------------------------------------------------------ */

#define   DEVICES             32        /* 32 device slots, 0x00..0x1F  */
#define   LAYERS              4         /* daisy chain depth            */
#define   PORTS               4
#define   TYPES_MAX           0x400
#define   IIC_MAX             0x400

#define   TYPE_SIZE           0x38
#define   IIC_SIZE            0x2C
#define   DEVICE_SIZE         0x40

#define   ANALOG_MAP_SIZE     0x1434
#define   UART_MAP_SIZE       0xA6F8
#define   IIC_MAP_SIZE        0xA6F8

/*  Special type bytes.  */
#define   TYPE_NONE           0x7E      /* nothing plugged in           */
#define   TYPE_UNKNOWN        0x7D      /* something, but unrecognised  */
#define   TYPE_ERROR          0x7F      /* port could not be read       */

/*  DEVICE.TypeIndex values seen in the type database.  */
#define   DEV_TYPE_NONE       0x7E
#define   DEV_TYPE_UNKNOWN    0x7D

/*  Device states, at DEVICE + 0x10.  */
#define   DEV_READY           1
#define   DEV_NOT_READY       0

/*  Dispatch codes.  */
#define   DISPATCH_OK         0x8000
#define   DISPATCH_BUSY       0x100
#define   DISPATCH_WAIT       0x1000


/* ------------------------------------------------------------------ */
/*  TYPE_DATA                                                          */
/*                                                                     */
/*  One entry per sensor type.  The .rcf files in sys/settings are     */
/*  parsed into these, and the defaults come from the TypeDefault      */
/*  table in .data.                                                    */
/* ------------------------------------------------------------------ */

typedef struct
{
  char            Name[12];      /* +0x00  display name, spaces not _  */
  unsigned char   Type;          /* +0x0C  sensor type byte            */
  unsigned char   NameIndex;     /* +0x0D  which of the same type      */
  unsigned char   Mode;          /* +0x0E  mode byte                   */
  unsigned char   Device;        /* +0x0F                              */
  unsigned char   Data[0x1C];    /* +0x10  scaling and range floats    */
  unsigned short  RawMin;        /* +0x2C                              */
  unsigned short  RawMax;        /* +0x2E                              */
  unsigned char   Units[4];      /* +0x30  unit string                 */
  unsigned char   Pad34[4];
} TYPE_DATA;


/* ------------------------------------------------------------------ */
/*  IIC_STRING                                                         */
/*                                                                     */
/*  The I2C devices the firmware knows how to talk to.  The .rcf lines */
/*  that carry an extra device string land here.                       */
/* ------------------------------------------------------------------ */

typedef struct
{
  unsigned char   Pad00[4];
  unsigned char   Type;          /* +0x04                              */
  unsigned char   Mode;          /* +0x05                              */
  char            ReadString[9]; /* +0x06  write this to read          */
  char            WriteString[9];/* +0x0F  write this to write         */
  unsigned char   ReadLength;    /* +0x18                              */
  unsigned int    ReadDelay;     /* +0x1C                              */
  unsigned char   WriteLength;   /* +0x20                              */
  unsigned int    WriteDelay;    /* +0x24                              */
  unsigned char   PollDelay;     /* +0x28                              */
  unsigned char   Pad29[3];
} IIC_STRING;


/* ------------------------------------------------------------------ */
/*  DEVICE                                                             */
/*                                                                     */
/*  One of the 32 ports.  The first 16 are the local input and output  */
/*  ports, the second 16 are the same ports of the bricks below us in  */
/*  a daisy chain.                                                     */
/* ------------------------------------------------------------------ */

typedef struct
{
  unsigned int    Flags;         /* +0x00                              */
  unsigned short  TypeIndex;     /* +0x04  index into the type database */
  unsigned short  Pad06;
  unsigned short  TypeData;      /* +0x08  index used to build TypeData */
  unsigned char   TypeByte;      /* +0x0A  TYPE_NONE / TYPE_UNKNOWN     */
  unsigned char   Pad0B;
  unsigned short  Mode;          /* +0x0C                              */
  unsigned short  Pad0E;
  unsigned int    Ready;         /* +0x10  DEV_READY when a value is ok */
  unsigned char   Pad14[0x28];
  unsigned int    Pad3C;         /* +0x3C                              */
} DEVICE;


/* ------------------------------------------------------------------ */
/*  INPUT_INSTANCE                                                     */
/*                                                                     */
/*  One global, 105 448 bytes.  Only the fields this file touches are  */
/*  named; everything else is explicit padding with the offset.        */
/* ------------------------------------------------------------------ */

typedef struct
{
  /*  +0x0000  analog sensor values, read by the bytecode              */
  unsigned char   AnalogValues[0x5204];

  /*  +0x5204  mapped /dev/lms_analog page                            */
  unsigned char  *AnalogMap;
  unsigned char   Pad5208[0x47952 - 0x5208];

  /*  +0x47952  mapped /dev/lms_uart page                              */
  unsigned char  *UartMap;
  unsigned char   Pad47956[0x90704 - 0x47956];

  /*  +0x90704  mapped /dev/lms_iic page                               */
  unsigned char  *IicMap;
  int             UartFile;      /* +0x90708                           */
  unsigned char   Pad9070C[4];
  int             AnalogFile;    /* +0x90712                           */
  int             DcmFile;       /* +0x90716                           */
  unsigned char   Pad9071A[2];
  int             IicFile;       /* +0x90720                           */
  unsigned char   Pad90724[0x90856 - 0x90724];

  int             SetupResult;   /* +0x90856                           */
  unsigned char   Pad9085A[8];
  unsigned short  SetupLength;   /* +0x90862                           */
  unsigned char   Pad90864[0x162EC - 0x90864];

  unsigned char   SetupDevice;   /* +0x162EC                           */
  unsigned char   SetupType;     /* +0x162ED                           */
  unsigned char   Pad162EE[2];
  unsigned char   SetupDataLength;   /* +0x162F0                       */
  unsigned char   Pad162F1[0x16311 - 0x162F1];
  signed char     SetupDataSigned;   /* +0x16311                       */
  unsigned char   Pad16312[0x16338 - 0x16312];

  unsigned char   LayerType[LAYERS];  /* +0x16338                       */
  unsigned char   Changed[5];         /* +0x1633C  per program         */
  unsigned char   Pad16341[0];
} INPUT_INSTANCE_HEAD;

/*  The real thing is one flat buffer; the offsets above are absolute,
 *  so the rest is addressed through the helper macros below.
 */
unsigned char   InputInstance[105448];     /* [sym] */

#define   INST(off)   (InputInstance + (off))

/*  Absolute offsets used by the code below.  */
#define   OFF_ANALOG_MAP      0x5204
#define   OFF_UART_MAP        0x47952
#define   OFF_IIC_MAP         0x90704
#define   OFF_UART_FILE       0x90708
#define   OFF_ANALOG_FILE     0x90712
#define   OFF_DCM_FILE        0x90716
#define   OFF_IIC_FILE        0x90720
#define   OFF_SETUP_RESULT    0x90856
#define   OFF_SETUP_LENGTH    0x90862
#define   OFF_SETUP_DEVICE    0x162EC
#define   OFF_SETUP_TYPE      0x162ED
#define   OFF_SETUP_DATALEN   0x162F0
#define   OFF_SETUP_SIGNED    0x16311
#define   OFF_LAYER_TYPE      0x16338
#define   OFF_CHANGED         0x1633C
#define   OFF_NAMES           0x16341
#define   OFF_NAMEINDEX       0x16361
#define   OFF_DEVICES         0x16380
#define   OFF_INITIALISED     0x16B88
#define   OFF_TYPE_COUNT      0x16B89
#define   OFF_UNKNOWN_TYPE    0x93060
#define   OFF_NONE_TYPE       0x93062
#define   OFF_TYPE_TOTAL      0x93194
#define   OFF_TYPE_PTR        0x93196
#define   OFF_IIC_TOTAL       0x93200
#define   OFF_IIC_PTR         0x93204
#define   OFF_UPLOAD_TIMER    0x93252
#define   OFF_UPLOAD_STATE    0x93254

#define   DEV(i)      ((DEVICE *)(InputInstance + OFF_DEVICES + (i) * DEVICE_SIZE))

/*  The four local ports also keep a previous value and two bump
 *  counters.  They sit at DEVICE + 0x38 and + 0x3C, plus one word at
 *  + 0x40 which the original writes straight past the end of the entry
 *  (into the next entry's Flags word, which is unused).  Only ports
 *  0..3 use these, so nothing else is disturbed.
 */
#define   PREV_VALUE(i)   (*(float        *)(InputInstance + 0x163B8 + (i) * DEVICE_SIZE))
#define   BUMP_DOWN(i)    (*(int          *)(InputInstance + 0x163BC + (i) * DEVICE_SIZE))
#define   BUMP_UP(i)      (*(int          *)(InputInstance + 0x163C0 + (i) * DEVICE_SIZE))
#define   TYPES()     ((TYPE_DATA *)(*(unsigned int *)INST(OFF_TYPE_PTR)))
#define   IICS()      ((IIC_STRING *)(*(unsigned int *)INST(OFF_IIC_PTR)))
#define   TYPE_TOTAL  (*(unsigned short *)INST(OFF_TYPE_TOTAL))
#define   IIC_TOTAL   (*(unsigned short *)INST(OFF_IIC_TOTAL))

/*  The built-in type table, four entries of 0x38 bytes.  [sym]  */
extern unsigned char  TypeDefault[];


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void  cInputTypeDataInit(void);
void  cInputCalDataInit(void);
void  cInputCalDataExit(void);
int   cInputInsertTypeData(char *Line, char Replace);
int   cInputInsertTypeDataFile(char *Path);
int   cInputInsertNewIicString(char Type, char Mode,
                               char *Read, char *Write,
                               unsigned char ReadLen, unsigned int ReadDelay,
                               unsigned char WriteLen, unsigned int WriteDelay,
                               unsigned char PollDelay);
int   cInputChangeTypeData(char Type, char Mode, char NewType, char NewMode);
int   cInputGetNewTypeDataPointer(char *Name, char Type, char Mode,
                                  char NameIndex, int *Pointer);
int   cInputFindDevice(char Type, char Mode, unsigned short *Index);
void  cInputResetDevice(char Slot, unsigned short TypeData);
int   cInputSetupDevice(char Slot, unsigned char Type, short Baud,
                        char Length, unsigned int Data, char DataLength,
                        unsigned int Reply, unsigned int *Result);
int   cInputSetDeviceType(char Slot, char Type, char Mode, unsigned int Ip);
void  cInputSetType(char Slot, char Type, char Mode, unsigned int Ip);
int   cInputExpandDevice(char Slot, unsigned char *Layer,
                         char *Port, unsigned char *Chained);
int   cInputCompressDevice(char *Slot, char Layer, unsigned char Port);
int   cInputGetIicString(char Type, char Mode, unsigned int Buffer);
void  cOutputSetTypes(char *Types);
int   cInputFindDumbInputDevice(int Slot, int Type, int Mode,
                                short *TypeData);
int   cInputFindDumbOutputDevice(int Slot, int Type, int Mode,
                                 short *TypeData);
int   cInputGetData(int Layer, int Port, int A, int B, int Length,
                    unsigned int C, unsigned int D, unsigned int E);
unsigned char cInputReadDevicePct(int Slot, int A, int B, int C);
unsigned int  cInputReadDeviceSi(int Slot, int A, int B, int C);
void  cInputDevice(void);
void  cInputDcmUpdate(void);
void  cInputUpdate(void);
int   cDaisyReady(void);
void  LogErrorNumber(int Number);
int   cMemoryRealloc(void *Old, void *New, unsigned int Size);
int   cMemoryFree(void *Pointer);
int   cComSetDeviceInfo(int Index, unsigned int Info);
int   cComGetDeviceInfo(int Index, unsigned int Info);
int   cComSetDeviceType(int Index, int Type, int Mode, int Value);
int   cComGetDeviceData(int Index, int Type, int Mode,
                        unsigned int A, unsigned int B, unsigned int C);
void  ExecuteByteCode(void *Code, int A, int B);
int   VmMemoryResize(int Handle, int Size);


/* ------------------------------------------------------------------ */
/*  Module entry points                                                */
/* ------------------------------------------------------------------ */

int cInputInit(void)
{
  int            Result = 0;
  unsigned short Slot;
  unsigned short Port;
  unsigned short Program;
  void          *Map;

  *(unsigned short *)INST(OFF_UPLOAD_STATE) = 0x7FFF;
  *(unsigned short *)INST(OFF_TYPE_TOTAL)   = 3;

  /*  Reserve the type table and the I2C table from the VM heap.  */
  cMemoryRealloc(NULL, INST(OFF_TYPE_PTR), 0xA8);      /* 3 * 0x38 */
  *(unsigned short *)INST(OFF_IIC_TOTAL) = 1;
  cMemoryRealloc(NULL, INST(OFF_IIC_PTR), 0x2C);

  *(unsigned int *)INST(OFF_ANALOG_MAP) = 0x20408;     /* default ptrs  */
  *(unsigned int *)INST(OFF_UART_MAP)   = 0x21840;
  *(unsigned int *)INST(OFF_IIC_MAP)    = 0x2BF3C;

  *(int *)INST(OFF_ANALOG_FILE) = open("/dev/lms_analog", O_RDWR);
  *(int *)INST(OFF_UART_FILE)   = open("/dev/lms_uart",   O_RDWR);
  *(int *)INST(OFF_DCM_FILE)    = open("/dev/lms_dcm",    O_RDWR);
  *(int *)INST(OFF_IIC_FILE)    = open("/dev/lms_iic",    O_RDWR);

  InputInstance[OFF_INITIALISED] = 1;

  if (*(int *)INST(OFF_ANALOG_FILE) < 3)
  {
    LogErrorNumber(3);
    Result = 2;
    InputInstance[OFF_INITIALISED] = 0;
  }
  else
  {
    Map = mmap(NULL, ANALOG_MAP_SIZE, PROT_READ | PROT_WRITE,
               MAP_SHARED, *(int *)INST(OFF_ANALOG_FILE), 0);

    if (Map == MAP_FAILED)
    {
      LogErrorNumber(4);
      Result = 2;
      InputInstance[OFF_INITIALISED] = 0;
    }
    else
    {
      *(void **)INST(OFF_ANALOG_MAP) = Map;
    }
  }

  if (*(int *)INST(OFF_UART_FILE) < 3)
  {
    LogErrorNumber(5);
    Result = 2;
  }
  else
  {
    Map = mmap(NULL, UART_MAP_SIZE, PROT_READ | PROT_WRITE,
               MAP_SHARED, *(int *)INST(OFF_UART_FILE), 0);

    if (Map == MAP_FAILED)
    {
      LogErrorNumber(6);
      Result = 2;
      InputInstance[OFF_INITIALISED] = 0;
    }
    else
    {
      *(void **)INST(OFF_UART_MAP) = Map;
    }
  }

  if (*(int *)INST(OFF_IIC_FILE) < 3)
  {
    LogErrorNumber(7);
    Result = 2;
  }
  else
  {
    Map = mmap(NULL, IIC_MAP_SIZE, PROT_READ | PROT_WRITE,
               MAP_SHARED, *(int *)INST(OFF_IIC_FILE), 0);

    if (Map == MAP_FAILED)
    {
      LogErrorNumber(8);
      Result = 2;
      InputInstance[OFF_INITIALISED] = 0;
    }
    else
    {
      *(void **)INST(OFF_IIC_MAP) = Map;
    }
  }

  cInputTypeDataInit();
  cInputCalDataInit();

  /*  Every port starts as "nothing plugged in" with an unknown type.  */
  for (Slot = 0; Slot < DEVICES; Slot++)
  {
    for (Port = 0; Port < 8; Port++)
    {
      *(float *)(InputInstance + (Slot * 16 + Port + 0x58E4) * 4 + 8) =
          (float)0 / (float)0;                 /* NaN: no reading yet  */
    }

    DEV(Slot)->Mode      = 0;
    DEV(Slot)->Flags     = 0;
    DEV(Slot)->TypeByte  = TYPE_NONE;
    DEV(Slot)->Ready     = DEV_READY;
    DEV(Slot)->TypeData  = *(unsigned short *)INST(OFF_UNKNOWN_TYPE);

    InputInstance[OFF_NAMES + Slot]     = TYPE_NONE;
    InputInstance[OFF_NAMEINDEX + Slot] = 0;

    /*  The original clears one word past the end of the entry too,
     *  which lands on the next entry's first field - already zero.
     */
    DEV(Slot)->Pad3C = 0;
    *(unsigned int *)INST(OFF_DEVICES + (Slot + 1) * DEVICE_SIZE) = 0;
  }

  for (Slot = 0; Slot < LAYERS; Slot++)
  {
    InputInstance[OFF_LAYER_TYPE + Slot] = 8;
  }

  for (Program = 0; Program < 5; Program++)
  {
    InputInstance[OFF_CHANGED + Program] = 0;
  }

  return Result;
}


int cInputExit(void)
{
  cInputCalDataExit();

  if (*(int *)INST(OFF_ANALOG_FILE) > 2)
  {
    munmap(*(void **)INST(OFF_ANALOG_MAP), ANALOG_MAP_SIZE);
    close(*(int *)INST(OFF_ANALOG_FILE));
  }

  if (*(int *)INST(OFF_UART_FILE) > 2)
  {
    munmap(*(void **)INST(OFF_UART_MAP), UART_MAP_SIZE);
    close(*(int *)INST(OFF_UART_FILE));
  }

  if (*(int *)INST(OFF_IIC_FILE) > 2)
  {
    munmap(*(void **)INST(OFF_IIC_MAP), IIC_MAP_SIZE + 4);
    close(*(int *)INST(OFF_IIC_FILE));
  }

  if (*(int *)INST(OFF_DCM_FILE) > 2)
  {
    munmap(*(void **)INST(OFF_UART_MAP), UART_MAP_SIZE);
    close(*(int *)INST(OFF_DCM_FILE));
  }

  if (*(unsigned int *)INST(OFF_IIC_PTR) != 0)
  {
    cMemoryFree(*(void **)INST(OFF_IIC_PTR));
  }

  if (*(unsigned int *)INST(OFF_TYPE_PTR) != 0)
  {
    cMemoryFree(*(void **)INST(OFF_TYPE_PTR));
  }

  return 0;
}


int cInputOpen(void)
{
  return 0;
}


int cInputClose(void)
{
  return 0;
}


/* ------------------------------------------------------------------ */
/*  Type database                                                      */
/* ------------------------------------------------------------------ */

/*  Load the built-in table and then every typedata*.rcf file.  The
 *  built-in entries are PORT ERROR, NONE, UNKNOWN; the files add the
 *  real sensors.
 */
void cInputTypeDataInit(void)
{
  char            Path[255];
  unsigned short  i;
  unsigned short  Count;
  int             Result;
  unsigned char   Loaded = 0;
  unsigned char  *Src;
  TYPE_DATA      *Dst;

  for (i = 0; i < 0x80; i++)
  {
    InputInstance[OFF_TYPE_COUNT + i] = 0;
  }

  i = 0;

  while ((i < (unsigned short)(TYPE_TOTAL + 1)) && (TypeDefault[i * TYPE_SIZE] != 0))
  {
    Src = TypeDefault + i * TYPE_SIZE;
    Dst = &TYPES()[i];

    memcpy(Dst, Src, TYPE_SIZE);

    snprintf(Dst->Name, 12, "%s", (char *)Src);

    if (Dst->Type == TYPE_UNKNOWN)
    {
      *(unsigned short *)INST(OFF_UNKNOWN_TYPE) = i;
    }

    if (Dst->Type == TYPE_NONE)
    {
      *(unsigned short *)INST(OFF_NONE_TYPE) = i;
    }

    InputInstance[OFF_TYPE_COUNT + (int)Dst->Type]++;

    i++;
  }

  /*  The main file, then typedata32.rcf .. typedata98.rcf.  */
  snprintf(Path, 0x78, "%s/%s%s", "../sys/settings", "typedata", ".rcf");

  if (cInputInsertTypeDataFile(Path) == 0)
  {
    Loaded = 1;
  }

  for (Count = 0x32; Count < 99; Count++)
  {
    snprintf(Path, 0x78, "%s/%s%02d%s", "../sys/settings", "typedata",
             (unsigned int)Count, ".rcf");

    Result = cInputInsertTypeDataFile(Path);

    if (Result == 0)
    {
      Loaded = 1;
    }
  }

  if (Loaded == 0)
  {
    LogErrorNumber(2);
  }
}


/*  Read a whole .rcf file.  Lines starting with '/' or '*' are comments.
 *
 *  The status starts at 2 -- "could not open" -- and drops to 0 only once
 *  the file has been read, which is the shape the compiled code has: one
 *  exit and one status variable rather than an early return.
 */
int cInputInsertTypeDataFile(char *Path)
{
  char   Line[255];
  FILE  *File;
  char  *Got;
  int    Result = 2;

  File = fopen(Path, "r");

  if (File != NULL)
  {
    do
    {
      Got = fgets(Line, 0xFF, File);

      if ((Got != NULL) && (Line[0] != '/') && (Line[0] != '*'))
      {
        cInputInsertTypeData(Line, 0);
      }
    }
    while (Got != NULL);

    fclose(File);

    Result = 0;
  }

  return Result;
}


/*  Parse one .rcf line into the type database.
 *
 *  A line is
 *
 *    type mode name in1 in2 ... out1 out2 ... rawmin rawmax
 *    scale... unit
 *
 *  and a line whose mode byte is 'x' carries an extra I2C descriptor
 *  after the unit, which is handed to cInputInsertNewIicString().
 */
int cInputInsertTypeData(char *Line, char Replace)
{
  unsigned int    Type;
  unsigned int    Mode;
  char            Name[256];
  unsigned int    In1, In2, In3, In4, In5, In6;
  unsigned int    NameIndex;
  unsigned int    RawMin;
  unsigned int    RawMax;
  char            Unit[256];
  float           Scale[6];
  unsigned int    ModeHex;
  TYPE_DATA      *Entry;
  int             Parsed;
  int             i;
  char            IicRead[256];
  char            IicWrite[256];
  unsigned int    IicReadLen, IicReadDelay, IicWriteLen, IicWriteDelay;
  int             IicPoll;

  Parsed = sscanf(Line,
                  "%u %u %s %u %u %u %u %u %u %x %f %f %f %f %f %f %u %u %s",
                  &Type, &Mode, Name, &In1, &In2, &In3, &In4, &In5, &In6,
                  &ModeHex, &Scale[0], &Scale[1], &Scale[2], &Scale[3],
                  &Scale[4], &Scale[5], &RawMin, &RawMax, Unit);

  if (Parsed != 0x13)
  {
    return 2;
  }

  Parsed = cInputGetNewTypeDataPointer(Name, (char)Type, (char)Mode,
                                       (char)RawMin, (int *)&Entry);

  if ((Parsed != 0) && !((Replace != 0) && (Parsed == 1)))
  {
    return Parsed;
  }

  /*  Fill the entry.  The name uses spaces, the file uses '_'.  */
  Entry->Type      = (unsigned char)Type;
  Entry->Mode      = (unsigned char)Mode;
  Entry->NameIndex = (unsigned char)RawMin;
  Entry->Device    = (unsigned char)(ModeHex & 0xFF);
  Entry->RawMin    = (unsigned short)RawMin;
  Entry->RawMax    = (unsigned short)RawMax;

  memcpy(Entry->Data, &Scale[0], 0x18);

  for (i = 0; (Name[i] != 0) && (i < 11); i++)
  {
    Entry->Name[i] = (Name[i] == '_') ? ' ' : Name[i];
  }

  Entry->Name[i] = 0;

  if (Unit[0] == '_')
  {
    Entry->Units[0] = 0;
  }
  else
  {
    for (i = 0; (Unit[i] != 0) && (i < 4); i++)
    {
      Entry->Units[i] = (Unit[i] == '_') ? ' ' : Unit[i];
    }

    Entry->Units[i] = 0;
  }

  /*  An 'x' in the mode field means an I2C descriptor follows.  */
  if ((Mode & 0xFF) == 'x')
  {
    Parsed = sscanf(Line,
                    "%u %u %s %u %u %u %u %u %u %x %f %f %f %f %f %f "
                    "%u %u %s %s %s %u %X %u %X %d",
                    &Type, &Mode, Name, &In1, &In2, &In3, &In4, &In5, &In6,
                    &ModeHex, &Scale[0], &Scale[1], &Scale[2], &Scale[3],
                    &Scale[4], &Scale[5], &RawMin, &RawMax, Unit,
                    IicWrite, IicRead,
                    &IicReadLen, &IicReadDelay,
                    &IicWriteLen, &IicWriteDelay, &IicPoll);

    if (Parsed == 0x1A)
    {
      cInputInsertNewIicString((char)Type, (char)Mode,
                               IicWrite, IicRead,
                               (unsigned char)IicReadLen, IicReadDelay,
                               (unsigned char)IicWriteLen, IicWriteDelay,
                               (unsigned char)IicPoll);
    }
  }

  return Parsed;
}


/*  Add or replace one I2C device descriptor.  */
int cInputInsertNewIicString(char Type, char Mode,
                             char *Read, char *Write,
                             unsigned char ReadLen, unsigned int ReadDelay,
                             unsigned char WriteLen, unsigned int WriteDelay,
                             unsigned char PollDelay)
{
  unsigned short  Index = 0;
  int             Result = 2;
  IIC_STRING     *Entry;

  if ((Type < 0) || (Mode < 0) || (Mode > 7))
  {
    printf("Iic  error %d: m=%d IIC\r\n", (int)Type, (int)Mode);
    return Result;
  }

  while ((Index < IIC_TOTAL) && (Result != 1))
  {
    if ((Type == IICS()[Index].Type) && (Mode == IICS()[Index].Mode))
    {
      Result = 1;
    }

    Index++;
  }

  if ((Result != 1) && (IIC_TOTAL < IIC_MAX))
  {
    if (cMemoryRealloc(*(void **)INST(OFF_IIC_PTR), &Entry,
                       (IIC_TOTAL + 1) * IIC_SIZE) == 0)
    {
      *(IIC_STRING **)INST(OFF_IIC_PTR) = Entry;

      Entry = &IICS()[Index];

      Entry->Type      = (unsigned char)Type;
      Entry->Mode      = (unsigned char)Mode;
      snprintf(Entry->ReadString,  9, "%s", Read);
      snprintf(Entry->WriteString, 9, "%s", Write);

      Entry->ReadLength  = ReadLen;
      Entry->ReadDelay   = ReadDelay;
      Entry->WriteLength = WriteLen;
      Entry->WriteDelay  = WriteDelay;
      Entry->PollDelay   = PollDelay;

      IIC_TOTAL++;

      Result = 0;
    }
  }

  if (Result == 2)
  {
    LogErrorNumber(1);
  }

  return Result;
}


/*  Rename a type: (type, mode) becomes (newtype, newmode).  */
int cInputChangeTypeData(char Type, char Mode, char NewType, char NewMode)
{
  unsigned short  Index = 0;
  int             Result = 2;

  if ((Type < 0) || (Mode < 0) || (Mode > 7) ||
      (NewType < 0) || (NewMode < 0) || (NewMode > 7))
  {
    return Result;
  }

  while ((Index < TYPE_TOTAL) && (Result != 0))
  {
    if ((Type == TYPES()[Index].Type) && (Mode == TYPES()[Index].Mode))
    {
      TYPES()[Index].Type = (unsigned char)NewType;
      TYPES()[Index].Mode = (unsigned char)NewMode;
      Result = 0;
    }

    Index++;
  }

  return Result;
}


/*  Find (type, mode, nameindex) or append a new entry.  Returns 0 when
 *  the entry is usable, 1 when it already existed, 2 on failure.
 */
int cInputGetNewTypeDataPointer(char *Name, char Type, char Mode,
                                char NameIndex, int *Pointer)
{
  unsigned short  Index = 0;
  int             Result = 2;

  *Pointer = 0;

  if ((Type < 0) || (Mode < 0) || (Mode > 7))
  {
    printf("Type error %d: m=%d c=%d n=%s\r\n", (int)Type, (int)Mode,
           (int)NameIndex, Name);
    return Result;
  }

  while ((Index < TYPE_TOTAL) && (Result != 1))
  {
    if ((Type == TYPES()[Index].Type) &&
        (Mode == TYPES()[Index].Mode) &&
        (NameIndex == TYPES()[Index].NameIndex))
    {
      *Pointer = (int)&TYPES()[Index];
      Result   = 1;
    }

    Index++;
  }

  if ((Result != 1) && (TYPE_TOTAL < TYPES_MAX) &&
      (cMemoryRealloc(*(void **)INST(OFF_TYPE_PTR), Pointer,
                      (TYPE_TOTAL + 1) * TYPE_SIZE) == 0))
  {
    *(int *)INST(OFF_TYPE_PTR) = *Pointer;

    *Pointer = (int)&TYPES()[TYPE_TOTAL];

    InputInstance[OFF_TYPE_COUNT + (int)Type]++;
    TYPE_TOTAL++;

    Result = 0;
  }

  if (Result == 2)
  {
    LogErrorNumber(1);
  }

  return Result;
}


/*  Look up a type by (type, mode).  Returns 0 and the index when found. */
int cInputFindDevice(char Type, char Mode, unsigned short *Index)
{
  unsigned short  i = 0;
  int             Result = 2;

  while ((i < TYPE_TOTAL) && (Result != 0))
  {
    if ((Type == TYPES()[i].Type) && (Mode == TYPES()[i].Mode))
    {
      *Index = i;
      Result = 0;
    }

    i++;
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Port bookkeeping                                                   */
/* ------------------------------------------------------------------ */

/*  Bind a port to a type database entry and mark it as changed so the
 *  program that owns it sees a fresh device.
 */
void cInputResetDevice(char Slot, unsigned short TypeData)
{
  unsigned short  Program;

  InputInstance[OFF_NAMES + Slot]     = TYPES()[TypeData].Type;
  InputInstance[OFF_NAMEINDEX + Slot] = TYPES()[TypeData].NameIndex;

  DEV(Slot)->TypeIndex = TYPES()[TypeData].RawMin;
  DEV(Slot)->Ready     = DEV_READY;
  DEV(Slot)->TypeData  = TypeData;

  if (InputInstance[OFF_NAMES + Slot] != TYPE_UNKNOWN)
  {
    for (Program = 0; Program < 5; Program++)
    {
      InputInstance[OFF_CHANGED + Program]++;
    }
  }
}


/*  Map a flat port number to (layer, port) plus a "chained" flag.  The
 *  first 16 slots are local, 16..31 are one brick down.
 */
int cInputExpandDevice(char Slot, unsigned char *Layer, char *Port,
                       unsigned char *Chained)
{
  int   Result = 2;
  char  Local;

  if ((Slot < 0) || (Slot >= DEVICES))
  {
    return Result;
  }

  if (Slot < 0x10)
  {
    *Chained = 0;
    *Port    = Slot % PORTS;
    Local    = Slot;
  }
  else
  {
    *Chained = 1;
    Local    = Slot - 0x10;
    *Port    = (Local % PORTS) + 0x10;
  }

  if (Local < 0)
  {
    Local += 3;
  }

  *Layer = Local >> 2;
  Result = 0;

  return Result;
}


int cInputCompressDevice(char *Slot, char Layer, unsigned char Port)
{
  int   Result = 2;

  if (Port < 0x10)
  {
    *Slot = (char)((Layer << 2) + Port);
  }
  else
  {
    *Slot = (char)((Layer << 2) + Port);
  }

  if ((*Slot >= 0) && (*Slot < DEVICES))
  {
    Result = 0;
  }

  return Result;
}


/*  Program one port.  For an I2C device the descriptor is handed to the
 *  driver through /dev/lms_iic and the reply is copied back out.
 */
int cInputSetupDevice(char Slot, unsigned char Type, short Baud,
                      char Length, unsigned int Data, char DataLength,
                      unsigned int Reply, unsigned int *Result)
{
  char   Copy;
  char   Signed;
  short  Rate;
  int    Value;

  Value = *Result;

  if (Slot >= PORTS)
  {
    Value = 2;
    *Result = Value;
    return Value;
  }

  if (DEV(Slot)->TypeByte != 'x')
  {
    Value = 2;
    *Result = Value;
    return Value;
  }

  if (*(int *)INST(OFF_IIC_FILE) < 3)
  {
    Value = 2;
    *Result = Value;
    return Value;
  }

  Copy = Length;

  if (Length > 0x20)
  {
    Copy = 0x20;
  }

  if (DataLength > 0x20)
  {
    DataLength = 0x20;
  }

  if (DataLength < -0x20)
  {
    DataLength = -0x20;
  }

  Rate = Baud;

  if (Baud != 0)
  {
    if (Baud < 10)
    {
      Rate = 10;
    }

    if (Rate > 1000)
    {
      Rate = 1000;
    }
  }

  *(unsigned short *)INST(OFF_SETUP_LENGTH) = (unsigned short)Rate;
  InputInstance[OFF_SETUP_DATALEN] = (unsigned char)Copy;
  InputInstance[OFF_SETUP_SIGNED]  = DataLength;
  InputInstance[OFF_SETUP_DEVICE]  = Slot;
  InputInstance[OFF_SETUP_TYPE]    = Type;

  memcpy(INST(0x366D9), (void *)Data, (int)Copy);

  ioctl(*(int *)INST(OFF_IIC_FILE), 0xC04C6905, INST(0x366D0));

  if (Value == 0)
  {
    Signed = InputInstance[OFF_SETUP_SIGNED];

    if (Signed < 0)
    {
      Signed = (char)-Signed;
    }

    memcpy((void *)Reply, INST(0x366FA), (int)Signed);
  }

  *Result = (unsigned int)Value;

  return Value;
}


/*  Change the type of a port.
 *
 *  The port number is expanded to (layer, port, chained).  A local port
 *  is handled here: the type is looked up, the port rebound and the
 *  three drivers told about it.  A port that belongs to a brick further
 *  down the chain is only rebound if the local type is still unknown;
 *  otherwise the change is forwarded with cInputComSetDeviceType().
 */
int cInputSetDeviceType(char Slot, char Type, char Mode, unsigned int Ip)
{
  unsigned char  Layer;
  char           Port;
  unsigned char  Chained;
  char           Wanted;
  short          TypeData;
  char           Types[5];
  unsigned short i;
  int            Result;

  (void)Ip;

  Result = cInputExpandDevice(Slot, &Layer, &Port, &Chained);

  if (Result != 0)
  {
    return Result;
  }

  Wanted = Type;

  /*  A port that already reads "nothing attached" stays that way.  */
  if (DEV(Slot)->TypeByte == TYPE_NONE)
  {
    Wanted = TYPE_NONE;
  }

  TypeData = *(short *)INST(OFF_NONE_TYPE);

  if (Layer == 0)
  {
    if (Chained == 0)
    {
      /*  Local input port.  */
      if (DEV(Slot)->TypeByte == 'y')
      {
        cInputFindDumbInputDevice((int)Slot, (int)Wanted, (int)Mode,
                                  &TypeData);
      }

      if (*(short *)INST(OFF_NONE_TYPE) == TypeData)
      {
        cInputFindDevice((int)Wanted, (int)Mode, (unsigned short *)&TypeData);
      }

      if (DEV(Slot)->TypeData != TypeData)
      {
        cInputResetDevice((int)Slot, (unsigned short)TypeData);

        /*  Tell the UART and IIC drivers to drop their cached type.  */
        *(unsigned char *)(*(unsigned int *)INST(OFF_UART_MAP) +
                           (int)Slot + 0xA670) &= 0xF7;
        *(unsigned char *)(*(unsigned int *)INST(OFF_IIC_MAP) +
                           (int)Slot + 0xA670) &= 0xF7;
        *(unsigned char *)(*(unsigned int *)INST(OFF_ANALOG_MAP) +
                           (int)Slot + 0x1420) = 0;

        if (DEV(Slot)->TypeByte == 'x')
        {
          /*  I2C device: hand its descriptor to /dev/lms_iic.  */
          cInputGetIicString((char)InputInstance[OFF_NAMES + Slot],
                             (char)InputInstance[OFF_NAMEINDEX + Slot],
                             0x37000);

          *(unsigned short *)INST(0x93210) = DEV(Slot)->TypeIndex;
          InputInstance[0x16C18] = (unsigned char)Slot;

          if (((InputInstance[0x16C30] != 0) ||
               (InputInstance[0x16C38] != 0)) &&
              (*(int *)INST(OFF_IIC_FILE) > 2))
          {
            ioctl(*(int *)INST(OFF_IIC_FILE), 0xC02C6906, INST(0x37000));
          }
        }

        /*  The DCM driver gets the four port types, one byte each.  */
        for (i = 0; i < PORTS; i++)
        {
          Types[i] = 0x2D;
        }

        Types[i] = 0;

        Types[Slot] =
            (char)TYPES()[DEV(Slot)->TypeData].Units[0];

        if (*(int *)INST(OFF_DCM_FILE) > 2)
        {
          write(*(int *)INST(OFF_DCM_FILE), Types, 4);
        }

        for (i = 0; i < PORTS; i++)
        {
          InputInstance[0x16264 + i] = DEV(i)->TypeByte;
          InputInstance[0x16268 + i] = (unsigned char)TYPES()[DEV(i)->TypeData].Type;
          InputInstance[0x1626C + i] = (unsigned char)TYPES()[DEV(i)->TypeData].Mode;
        }

        if (*(int *)INST(OFF_UART_FILE) > 2)
        {
          ioctl(*(int *)INST(OFF_UART_FILE), 0xC00C7500, INST(0x3664C));
        }

        if (*(int *)INST(OFF_IIC_FILE) > 2)
        {
          ioctl(*(int *)INST(OFF_IIC_FILE), 0xC00C6902, INST(0x3664C));
        }
      }
    }
    else
    {
      /*  Local output port.  */
      if (DEV(Slot)->TypeByte == '{')
      {
        cInputFindDumbOutputDevice((int)Slot, (int)Wanted, (int)Mode,
                                   &TypeData);
      }

      if (*(short *)INST(OFF_NONE_TYPE) == TypeData)
      {
        cInputFindDevice((int)Wanted, (int)Mode, (unsigned short *)&TypeData);
      }

      if (DEV(Slot)->TypeData != TypeData)
      {
        cInputResetDevice((int)Slot, (unsigned short)TypeData);

        for (i = 0; i < PORTS; i++)
        {
          Types[i] = (char)InputInstance[OFF_NAMES + PORTS + i];
        }

        Types[i] = 0;

        cOutputSetTypes(Types);
      }
    }
  }
  else
  {
    /*  A port of a brick below us.  */
    cInputFindDevice((int)Wanted, (int)Mode, (unsigned short *)&TypeData);

    if (DEV(Slot)->TypeData != TypeData)
    {
      if ((DEV(Slot)->TypeByte == TYPE_NONE) ||
          (DEV(Slot)->TypeByte == TYPE_ERROR) ||
          (InputInstance[OFF_NAMES + Slot] == TYPE_UNKNOWN))
      {
        cInputResetDevice((int)Slot, (unsigned short)TypeData);
      }
      else
      {
        if (cDaisyReady() == 1)
        {
          DEV(Slot)->Ready = DEV_READY;
        }
        else
        {
          cInputResetDevice((int)Slot, (unsigned short)TypeData);
          DEV(Slot)->TypeIndex = 10;

          cInputComSetDeviceType((int)Layer, (int)Port,
                                 (char)InputInstance[OFF_NAMES + Slot],
                                 (char)InputInstance[OFF_NAMEINDEX + Slot]);
        }
      }
    }
  }

  return 0;
}


/*  The bytecode "set type" wrapper: only acts while the port has not
 *  produced a value yet.
 */
void cInputSetType(char Slot, char Type, char Mode, unsigned int Ip)
{
  char  NewType;
  char  NewMode;

  if (DEV(Slot)->Ready != 0)
  {
    return;
  }

  NewType = Type;

  if (Type == 0)
  {
    NewType = InputInstance[OFF_NAMES + Slot];
  }

  NewMode = Mode;

  if (Mode == -1)
  {
    NewMode = InputInstance[OFF_NAMEINDEX + Slot];
  }

  if ((NewType != InputInstance[OFF_NAMES + Slot]) ||
      (NewMode != InputInstance[OFF_NAMEINDEX + Slot]))
  {
    cInputSetDeviceType((int)Slot, NewType, NewMode, Ip);
  }
}


/*  A type arrived from a brick below us: apply it locally.  */
int cInputSetChainedDeviceType(unsigned char Layer, unsigned char Port,
                               char Type, char Mode)
{
  char  Slot;
  int   Result;

  Result = cInputCompressDevice(&Slot, (char)Layer, Port);

  if ((Result == 0) &&
      (InputInstance[OFF_NAMES + Slot] > 0) &&
      (InputInstance[OFF_NAMES + Slot] < 0x66) &&
      (Type != TYPE_UNKNOWN))
  {
    cInputSetDeviceType((int)Slot, Type, Mode, 0x72D);
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Analog front end                                                   */
/* ------------------------------------------------------------------ */

/*  Word and half-word copies.  The original checks the alignment and
 *  falls back to memcpy for the odd cases - this is LEGO's own routine,
 *  not the C library one.
 */
void Memcpy(void *Dst, void *Src, unsigned int Length)
{
  unsigned int  Left = Length;
  unsigned int *W;
  unsigned int *S;
  unsigned short *H1;
  unsigned short *H2;

  if (((Length & 3) == 0) && (((unsigned int)Dst & 3) == 0) &&
      (((unsigned int)Src & 3) == 0))
  {
    W = (unsigned int *)Dst;
    S = (unsigned int *)Src;

    for (; Left != 0; Left -= 4)
    {
      *W++ = *S++;
    }
  }
  else if (((Length & 1) == 0) && (((unsigned int)Dst & 1) == 0) &&
           (((unsigned int)Src & 1) == 0))
  {
    H1 = (unsigned short *)Dst;
    H2 = (unsigned short *)Src;

    for (; Left != 0; Left -= 2)
    {
      *H1++ = *H2++;
    }
  }
  else
  {
    memcpy(Dst, Src, Length);
  }
}


/*  Reset the change counters of one daisy-chain layer by running the
 *  bytecode snippets that clear them.
 */
void ClrLayer(void)
{
  ExecuteByteCode(CLR_LAYER_CLR_CHANGES,    0, 0);
  ExecuteByteCode(CLR_LAYER_CLR_BUMBED,     0, 0);
  ExecuteByteCode(CLR_LAYER_OUTPUT_RESET,   0, 0);
  ExecuteByteCode(CLR_LAYER_OUTPUT_CLR_COUNT, 0, 0);
  ExecuteByteCode(CLR_LAYER_INPUT_WRITE,    0, 0);
}


void StopLayer(void)
{
  ExecuteByteCode(STOP_LAYER, 0, 0);
}


/*  Load the per-port calibration table.  The file must be exactly
 *  0x2FA0 bytes; anything else is ignored and the table zeroed.
 */
void cInputCalDataInit(void)
{
  char   Path[120];
  char   Type;
  char   Port;
  int    File;
  int    Got;

  snprintf(Path, 0x78, "%s/%s%s", "../sys/settings", "caldata", ".rcf");

  File = open(Path, O_RDONLY);

  if (File > 2)
  {
    Got = (int)read(File, InputInstance + 0x16C48, 0x2FA0);

    if (Got == 0x2FA0)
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
    for (Type = 0; Type != 0x7F; Type++)
    {
      for (Port = 0; Port < 8; Port++)
      {
        InputInstance[Port * 12 + Type * 0x60 + 0x16C48] = 0;
      }
    }
  }
}


/*  Save the calibration table back out.  */
void cInputCalDataExit(void)
{
  char   Path[120];
  int    File;

  snprintf(Path, 0x78, "%s/%s%s", "../sys/settings", "caldata", ".rcf");

  File = open(Path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

  if (File > 2)
  {
    write(File, InputInstance + 0x16C48, 0x2FA0);
    close(File);
  }
}


/*  Scale one raw reading to 0..1023, optionally inverted.  */
void cInputCalcFullScale(unsigned short *Value, unsigned short Offset,
                         unsigned char FullScale, char Invert)
{
  if (*Value < Offset)
  {
    *Value = 0;
  }
  else
  {
    *Value -= Offset;
  }

  *Value = (unsigned short)(((unsigned int)*Value * 100) / FullScale);

  if (*Value > 0x3FF)
  {
    *Value = 0x3FF;
  }

  if (Invert == 1)
  {
    *Value = (unsigned short)(0x3FF - *Value);
  }
}


/*  Detect the "bumped" sensors: a port that jumps by 1000 counts or more
 *  in one update gets a bump counter, which the bytecode uses for the
 *  touch-sensor style "bumped" opcodes.
 */
void cInputUpdate(unsigned short Interval)
{
  char   Port;
  float  Value;
  float  Delta;
  int    Compare;

  (void)Interval;

  cInputDcmUpdate(Interval);

  for (Port = 0; Port < PORTS; Port++)
  {
    unsigned char  Type = InputInstance[OFF_NAMES + Port];

    if ((Type == 1) || (Type == 0x10))
    {
      if (Type == 1)
      {
        Value = (float)*(short *)(*(unsigned int *)INST(OFF_ANALOG_MAP) +
                                  Port * 2);
      }
      else
      {
        Value = (float)*(short *)(*(unsigned int *)INST(OFF_ANALOG_MAP) +
                                  (Port + 4) * 2);
      }

      Delta = Value - PREV_VALUE(Port);

      Compare = (Delta >= 1000.0f);
      if (Compare != 0)
      {
        BUMP_UP(Port)++;
      }

      Compare = (Delta <= -1000.0f);
      if (Compare != 0)
      {
        BUMP_DOWN(Port)++;
      }

      PREV_VALUE(Port) = Value;
    }
    else
    {
      BUMP_DOWN(Port) = 0;
      BUMP_UP(Port)   = 0;
      PREV_VALUE(Port) = 0.0f;
    }
  }
}


/*  INPUT_SAMPLE: read a block of ports into an array of floats.  The
 *  bytecode passes parallel arrays of (port, type, mode, index).
 */
void cInputSample(void)
{
  unsigned int   Data    = *(unsigned int *)PrimParPointer();
  short          Count   = *(short *)PrimParPointer();
  int            Out     = PrimParPointer();
  int            Ports   = PrimParPointer();
  int            Types   = PrimParPointer();
  int            Modes   = PrimParPointer();
  int            Indexes = PrimParPointer();
  int            Buffer  = PrimParPointer();
  short          i;
  char           Port;
  int            Handle = CurrentProgramId();

  if ((Handle >= 0) && (Count > 0))
  {
    Buffer = VmMemoryResize(Handle, (int)Count);
  }

  if (Buffer == 0)
  {
    return;
  }

  for (i = 0; i < Count; i++)
  {
    Port = *(char *)(Ports + i);

    if (Port > 3)
    {
      Port = (char)(Port + 12);
    }

    *(float *)(Buffer + i * 4) = 0.0f / 0.0f;      /* NaN until read   */

    if ((Port >= 0) && (Port < DEVICES))
    {
      cInputSetType((int)Port, *(char *)(Types + i), *(char *)(Modes + i),
                    0x14A7);

      *(float *)(Buffer + i * 4) =
          (float)cInputReadDeviceSi((int)Port, *(char *)(Indexes + i),
                                    (int)(short)Data, Out + i * 2);
    }
  }
}


/* ------------------------------------------------------------------ */
/*  Bytecode wrappers                                                  */
/* ------------------------------------------------------------------ */

/*  Pack (type, mode) into the flat device number the opcodes use.  */
char cInputGetDevice(void)
{
  char          *TypePtr = (char *)PrimParPointer();
  unsigned char *ModePtr = (unsigned char *)PrimParPointer();
  char           Type    = *TypePtr;

  return (int)((((int)Type & 0x3F) * 4 + (unsigned int)*ModePtr) << 24) >> 24;
}


/*  INPUT_READ: read a percentage value.  */
void cInputRead(void)
{
  char  Slot;
  char  Type;
  char  Mode;
  char *Ptr;

  Slot = (char)cInputGetDevice();

  Ptr  = (char *)PrimParPointer();
  Type = *Ptr;

  Ptr  = (char *)PrimParPointer();
  Mode = *Ptr;

  if (Slot < DEVICES)
  {
    cInputSetType((int)Slot, Type, Mode, 0x1326);
  }

  Ptr  = (char *)PrimParPointer();
  *Ptr = (char)cInputReadDevicePct((int)Slot, 0, 0, 0);
}


/*  INPUT_READSI: read an SI value.  */
void cInputReadSi(void)
{
  char  Slot;
  char  Type;
  char  Mode;
  char *Ptr;

  Slot = (char)cInputGetDevice();

  Ptr  = (char *)PrimParPointer();
  Type = *Ptr;

  Ptr  = (char *)PrimParPointer();
  Mode = *Ptr;

  if (Slot < DEVICES)
  {
    cInputSetType((int)Slot, Type, Mode, 0x134B);
  }

  *(unsigned int *)PrimParPointer() =
      cInputReadDeviceSi((int)Slot, 0, 0, 0);
}


/*  INPUT_TEST: is the port ready?  */
void cInputTest(void)
{
  unsigned char  Ready = 1;
  char           Slot  = (char)cInputGetDevice();

  if (Slot < DEVICES)
  {
    if (DEV(Slot)->Ready != DEV_READY)
    {
      Ready = 0;
    }
  }

  *(unsigned char *)PrimParPointer() = Ready;
}


/*  INPUT_READY: block until the port is ready.  */
void cInputReady(void)
{
  int   Ip   = GetObjectIp();
  char  Slot = (char)cInputGetDevice();

  if (Slot < DEVICES)
  {
    if (DEV(Slot)->Ready == DEV_READY)
    {
      SetObjectIp(Ip - 1);
      SetDispatchStatus(DISPATCH_WAIT);
    }
  }
}


/*  INPUT_DEVICE_LIST: hand the program its changed-port mask and the
 *  names of the ports it cares about.
 */
void cInputDeviceList(void)
{
  unsigned short  Program = CurrentProgramId();
  char           *MaxPtr  = (char *)PrimParPointer();
  char            Max     = *MaxPtr;
  int             Buffer  = PrimParPointer();
  unsigned char  *Count   = (unsigned char *)PrimParPointer();
  char            i;

  *Count = InputInstance[OFF_CHANGED + Program];
  InputInstance[OFF_CHANGED + Program] = 0;

  for (i = 0; (i < Max) && (i < DEVICES); i++)
  {
    *(unsigned char *)(Buffer + i) = InputInstance[OFF_NAMES + i];
  }

  if (i < Max)
  {
    *(unsigned char *)(Buffer + i) = 0;
  }
}


/*  INPUT_GET_DATA: read one port through the shared data path.  */
int cInputGetDeviceData(char Layer, char Port, char Length, unsigned char *A,
                        unsigned char *B, unsigned char *C)
{
  return cInputGetData((int)Layer, (int)Port, 0, 0, (int)Length, A, B, C);
}


/* ------------------------------------------------------------------ */
/*  Daisy chain pass-through                                           */
/* ------------------------------------------------------------------ */

int cInputComSetDeviceInfo(char Index, unsigned char *Info)
{
  if (cDaisyReady() == 1)
  {
    return 1;
  }

  return cComSetDeviceInfo((int)Index, Info);
}


int cInputComGetDeviceInfo(char Index, unsigned char *Info)
{
  return cComGetDeviceInfo((int)Index, Info);
}


int cInputComSetDeviceType(char Index, char Type, char Mode, char Value)
{
  return cComSetDeviceType((int)Index, (int)Type, (int)Mode, (int)Value);
}


int cInputComGetDeviceType(char Index, char Type, char Mode, unsigned char *A,
                           unsigned char *B, unsigned char *C)
{
  return cComGetDeviceData((int)Index, (int)Type, (int)Mode, A, B, C);
}


int cInputComGetDeviceData(char Index, char Type, char Mode, unsigned char *A,
                           unsigned char *B, unsigned char *C)
{
  return cComGetDeviceData((int)Index, (int)Type, (int)Mode, A, B, C);
}


/*  Tell the bricks below us that the type database is being uploaded.  */
int cInputStartTypeDataUpload(void)
{
  *(unsigned short *)INST(OFF_UPLOAD_STATE) = 0;
  *(unsigned short *)INST(OFF_UPLOAD_TIMER) = 10000;

  return 0;
}


/* ------------------------------------------------------------------ */
/*  Not transcribed                                                    */
/*                                                                     */
/*  The following are declared and called exactly as the original      */
/*  does, but their bodies are still only in decompiled/lib/:          */
/*                                                                     */
/*    cInputDevice              10292   the analog/uart/iic state       */
/*                                      machine that fills every port */
/*    cInputGetData              4304   the shared read path           */
/*    cInputDcmUpdate            2960   the NXT/EV3 DCM protocol       */
/*    cInputWriteDeviceRaw       2192                                  */
/*    cInputReadDeviceSi         1520                                  */
/*    cInputReadDeviceRaw        1280                                  */
/*    cInputReadDevicePct        1268                                  */
/*    cInputCalculateColor       1244                                  */
/*    cInputCheckUartInfo        1240                                  */
/*    cInputCheckIicInfo         1152                                  */
/*    cInputGetIicString          944                                  */
/*    cInputUpdate                 836                                  */
/*    cInputGetColor               776                                  */
/*    cInputReadExt                696                                  */
/*    cInputWrite                  692                                  */
/*    cInputSample                 592                                  */
/*    cInputCalibrateColor         560                                  */
/*    cInputFindDumbInputDevice    636                                  */
/*    cInputFindDumbOutputDevice   484                                  */
/*    cInputCalDataInit            392                                  */
/*    cInputCalDataExit            200                                  */
/*    cInputCalcFullScale          264                                  */
/*    cInputDeviceList             304  (transcribed above)            */
/*    cInputReadRaw / ReadPct / ReadSi helpers                          */
/*    Memcpy, ClrLayer, StopLayer                                       */
/*                                                                     */
/*  The remaining ~30 symbols in the module are the compiler's soft-    */
/*  float runtime (__aeabi_dadd, __mulsf3, __divsf3, ...) which GCC      */
/*  links in; they are not LEGO code.                                   */
/*                                                                     */
/*  Full list with sizes: decompiled/libinfo/libc_input.txt            */
