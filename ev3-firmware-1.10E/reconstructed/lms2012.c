/*
 *  lms2012.c  --  the bytecode virtual machine
 *
 *  Reconstructed from lms2012 of firmware 1.10E.
 *
 *  This is the program that runs the downloaded .rbf files.  It owns the
 *  VM instance (one big global), decodes the bytecode, and provides the
 *  primitives every opcode handler uses: the parameter reader, the
 *  instruction pointer, the program and object identifiers, the timer
 *  and the error log.
 *
 *  ==================================================================
 *  PARAMETER ENCODING
 *  ==================================================================
 *
 *  Every opcode's operands are read through PrimParPointer().  It
 *  returns a pointer to the operand's storage and advances the
 *  instruction pointer past the operand.  The first byte of the operand
 *  says how the rest is laid out:
 *
 *  bit 7 clear - the value is inline, one byte, no storage:
 *
 *      0b0PPnnnnn   nnnnn is the value (0..31).  If bit 5 is set the
 *                   value is sign extended from 5 bits, so the range is
 *                   -16..15.
 *
 *      0b01PPnnnn   nnnn is an offset.  Bit 5 picks the base: clear
 *                   means the object's locals, set means the program's
 *                   globals.  The pointer returned is base + nnnn.
 *
 *  bit 7 set - the operand is stored somewhere and the following bytes
 *  carry its address:
 *
 *      bit 6 clear, bit 5 clear - a constant:
 *          0b10000nnn  + 1 byte    signed  8 bit
 *          0b10001nnn  + 2 bytes   signed 16 bit
 *          0b10010nnn  + 2 bytes   unsigned 16 bit
 *          0b10011nnn  + 4 bytes   signed 32 bit
 *          low 3 bits 0 or 4       a NUL terminated string follows
 *
 *      bit 6 clear, bit 5 set - a "small constant" used as an index:
 *          the byte after the prefix is the value, and if it is 1..31
 *          the result is the address of that program variable.
 *
 *      bit 6 set - a reference:
 *          low 3 bits give the width of the following offset (1, 2 or
 *          3 -> 1, 2 or 4 bytes), and bit 5 chooses the base:
 *          clear = object locals, set = program globals.
 *
 *  Two more bits of the prefix are applied afterwards, whatever the
 *  case:
 *
 *      bit 4 - the operand is a handle.  The returned pointer is the
 *              payload of that handle, resolved through the handle
 *              table (see libc_memory.c), and the handle number is kept
 *              in VM_HANDLE.
 *
 *      bit 3 - the operand is indirect: the word at the computed address
 *              is itself the value.
 *
 *  ==================================================================
 *
 *  Scope: the whole scheduler, the object and program lifecycle, the
 *  parameter decoder, the error log and the small opcodes are
 *  transcribed.  The large opcode groups live in their own files.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <unistd.h>
#include  <fcntl.h>
#include  <sys/ioctl.h>
#include  <sys/statvfs.h>
#include  <sys/time.h>

#include  "lms2012.h"


/* ------------------------------------------------------------------ */
/*  VM_INSTANCE                                                        */
/* ------------------------------------------------------------------ */

/*  The instance is one flat global, 0x26E8 bytes.  Only the fields this
 *  file touches are named; the offsets are the ones the code indexes.
 */
unsigned char  VMInstance[0x26E8];           /* [sym] */

#define   VM(off)        (VMInstance + (off))

/*  Instructions executed but not yet folded into the program record.  */
#define   OFF_INSTR      0x0684
/*  Program code base - the image start, also "GetImageStart".         */
#define   OFF_PROG_CODE  0x0688
/*  Program globals.  Operands with bit 5 set are offsets into this.   */
#define   OFF_GLOBAL_DATA 0x068C
/*  Object code table, 0xC bytes per object.                           */
#define   OFF_OBJ_TABLE  0x0690
/*  Object descriptor table, one pointer per object.                   */
#define   OFF_OBJ_DESC   0x0694
/*  Instruction pointer.                                               */
#define   OFF_IP         0x0698
/*  Current object's locals.  Operands with bit 5 clear use this.      */
#define   OFF_LOCAL_DATA 0x069C
/*  Number of objects in the program.                                  */
#define   OFF_OBJ_COUNT  0x06A0
/*  Current object id.                                                 */
#define   OFF_OBJ_ID     0x06A2
/*  Save slots used by ExecuteByteCode while an opcode runs.           */
#define   OFF_SAVE_IP    0x06A4
#define   OFF_SAVE_DATA  0x06A8
#define   OFF_SAVE_LOCAL 0x06AC
#define   OFF_SAVE_DISP  0x06B0
#define   OFF_SAVE_BUDGET 0x06B4
/*  Single-step / monitor mode of the current program (0 = off).       */
#define   OFF_MONITOR    0x06C0
/*  Test-mode countdown, milliseconds.                                 */
#define   OFF_TEST_TIME  0x06C2
/*  Scheduler flags.                                                   */
#define   OFF_SCHED      0x06C4
/*  Millisecond timestamps: com/sound, input/UI, and "now".            */
#define   OFF_TIME_COM   0x06CC
#define   OFF_TIME_UI    0x06D0
#define   OFF_TIME_NOW   0x06D4
/*  Dispatch status; 0x100 means "keep going".                         */
#define   OFF_DISPATCH   0x06D8
/*  Instruction budget for the current slice.                          */
#define   OFF_BUDGET     0x06DC
/*  Operand result slot: the value for constants, a pointer otherwise. */
#define   OFF_SCRATCH    0x06E0
/*  Handle of the last operand, 0xFFFF when it was not a handle.       */
#define   OFF_HANDLE     0x06E4
/*  Error ring: eight ints, then the head and tail byte indices.       */
#define   OFF_ERROR_RING 0x06E8
#define   OFF_ERROR_HEAD 0x0708
#define   OFF_ERROR_TAIL 0x0709
/*  Error text buffer, 0xA0 bytes.                                     */
#define   OFF_ERROR_TEXT 0x0079
/*  Terminal echo on/off.                                              */
#define   OFF_TERMINAL   0x011A
/*  Current program id.                                                */
#define   OFF_PROG_ID    0x011E

#define   PROG_STRIDE    0x114
#define   OBJ_STRIDE     0x45 * 4

/*  Per-program fields.  The block is 0x114 bytes per slot; names follow
 *  the original PRG structure in lms2012.h.
 */
#define   PROG_INSTR(i)  (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x120))
#define   PROG_INSTRTIME(i)(*(int *)(VMInstance + (i) * PROG_STRIDE + 0x124))
#define   PROG_START_MS(i)(*(int *)(VMInstance + (i) * PROG_STRIDE + 0x128))
#define   PROG_RUNTIME(i)(*(int *)(VMInstance + (i) * PROG_STRIDE + 0x12C))
#define   PROG_IMAGE(i)  (*(void **)(VMInstance + (i) * PROG_STRIDE + 0x130))
#define   PROG_PDATA(i)  (*(void **)(VMInstance + (i) * PROG_STRIDE + 0x134))
#define   PROG_PGLOBAL(i)(*(void **)(VMInstance + (i) * PROG_STRIDE + 0x138))
#define   PROG_OBJHEAD(i)(*(void **)(VMInstance + (i) * PROG_STRIDE + 0x13C))
#define   PROG_OBJLIST(i)(*(void **)(VMInstance + (i) * PROG_STRIDE + 0x140))
#define   PROG_OBJIP(i)  (*(void **)(VMInstance + (i) * PROG_STRIDE + 0x144))
#define   PROG_OBJLOCAL(i)(*(void **)(VMInstance + (i) * PROG_STRIDE + 0x148))
#define   PROG_OBJCNT(i) (*(unsigned short *)(VMInstance + (i) * PROG_STRIDE + 0x14C))
#define   PROG_OBJID(i)  (*(unsigned short *)(VMInstance + (i) * PROG_STRIDE + 0x14E))
#define   PROG_STATUS(i) (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x150))
#define   PROG_CHANGE(i) (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x154))
#define   PROG_RESULT(i) (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x158))
#define   PROG_LABEL(i)  ((int *)(VMInstance + (i) * PROG_STRIDE + 0x17C))
#define   PROG_DEBUG(i)  (*(unsigned short *)(VMInstance + (i) * PROG_STRIDE + 0x1FC))

/*  Older names kept so the rest of the file reads unchanged.           */
#define   PROG_DURATION(i)  PROG_INSTRTIME(i)
#define   PROG_START(i)     PROG_RUNTIME(i)
#define   PROG_CODE(i)      PROG_IMAGE(i)
#define   PROG_OBJDATA(i)   PROG_PGLOBAL(i)
#define   PROG_OBJTAB(i)    PROG_OBJHEAD(i)
#define   PROG_OBJDESC(i)   PROG_OBJLIST(i)
#define   PROG_IP(i)        PROG_OBJIP(i)
#define   PROG_DATA(i)      PROG_OBJLOCAL(i)
#define   PROG_ERROR(i)     PROG_RESULT(i)
#define   PROG_PAUSED(i)    PROG_DEBUG(i)

/*  Object descriptor, pointed to by the per-program descriptor table.
 *
 *      +0  code pointer
 *      +4  data pointer (the object's locals)
 *      +8  state: 0x10 queued, 0x20 triggered, 0x40 done, 0x80 calling
 *      +9  "dispatch me on return" flag
 *      +10 trigger count, or the id of the caller while it is running
 *
 *  The last field is reused: an object is either triggered by its own
 *  trigger machinery, or called by another object, never both.
 */
typedef struct
{
  unsigned char  *Code;                        /* +0x00               */
  unsigned char  *Data;                        /* +0x04               */
  unsigned char   State;                       /* +0x08               */
  unsigned char   ReturnDispatch;              /* +0x09               */
  unsigned short  Counter;                     /* +0x0A               */
} OBJECT;

/*  Object and program status.  The original uses one enum, OBJSTAT,
 *  for both: a program is a thread of objects and moves through the
 *  same states.  Values verified against bytecodes.h of the source.
 */
#define   RUNNING     0x10   /*  executing                     */
#define   WAITING     0x20   /*  waiting for its last trigger   */
#define   STOPPED     0x40   /*  stopped or not triggered yet   */
#define   HALTED      0x80   /*  halted, a call is in progress  */

/*  Object code table entry, 0xC bytes:
 *
 *      +0x0  int    offset of the object's code in the image
 *      +0x4  short  parent object, 0 for a top-level thread
 *      +0x6  short  trigger count, 0 = start immediately
 *      +0x8  int    size of the object's local data block
 */
typedef struct
{
  int             Offset;                      /* +0x00               */
  unsigned short  Parent;                      /* +0x04               */
  unsigned short  Counter;                     /* +0x06               */
  int             Size;                        /* +0x08               */
} OBJECT_CODE;

/*  Per-program variable table used by the "small constant" operand form:
 *  it is the label table, 0x45 entries of four bytes.
 */
#define   PROG_VARS(i)   PROG_LABEL(i)


/*  UI state that the VM touches.  These are fields of UiInstance, which
 *  lives in libc_ui; the VM only reads the back-button state and sets a
 *  warning bit, but both are on the hot path of the scheduler.
 *
 *  Offsets are the ones libc_ui exports (see c_ui.h of the official
 *  source); the VM accesses them through the same struct.
 */
extern unsigned char  UiInstance[];
#define   UI_BUTTON_STATE      0x7410   /*  ButtonState[BUTTONS]       */
#define   UI_BUTTON_BACK       0x7411   /*  ButtonState[IDX_BACK]      */
#define   UI_WARNING           0x7483   /*  Warning flags byte         */
#define   UI_UPDATE            0x7486   /*  UiUpdate flag              */

#define   BUTTON_LONGPRESS     0x08
#define   WARNING_DSPSTAT      0x10

/*  Back-button index inside ButtonState[].  */
#define   IDX_BACK_BUTTON      1


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

int   cTimerGetuS(void);
int   cTimerGetmS(void);
int   cMemoryResize(unsigned short Pool, short Handle, int Count);
int   cMemoryArraryPointer(unsigned short Pool, short Handle, void **Pointer);
int   cMemoryGetUsage(int *Total, int *Free, char Force);
int   cMemoryClose(unsigned short Pool);
int   cMemoryOpen(unsigned short Pool, unsigned int Size, void **Pointer);
int   cValidateProgram(unsigned short Program, int Image, int Globals,
                       int Verbose);
void  cValidateDisassemble(unsigned short Program, int Image, int Globals);
char  cUiEscape(void);
int   LogErrorGet(void);
void  Info(void);
int   cUiOpen(void);
int   cOutputOpen(void);
int   cInputOpen(void);
int   cComOpen(void);
int   cSoundOpen(void);
int   cOutputInit(void);
int   cInputInit(void);
int   cUiInit(void);
int   cMemoryInit(void);
int   cComInit(void);
int   cSoundInit(void);
void  cValidateInit(void);
void  Error(void);
int   CheckSdcard(unsigned char *Changed, unsigned int *Total,
                  unsigned int *Free, char Force);
int   cMemoryGetMediaName(char *Media);
void  openlog(const char *Ident, int Option, int Facility);
void  syslog(int Priority, const char *Format, ...);
struct timeval;
int   settimeofday(const struct timeval *Tv, const void *Tz);
int   ProgramReset(unsigned short Program, unsigned int Image, int Length, unsigned char Mode);
void  ProgramEnd(unsigned short Program);
void  LogErrorNumber(int Number);
void  CopyParsToLocals(unsigned short Object);
void  CopyLocalsToPars(unsigned short Object);
void  cComUpdate(void);
void  cInputUpdate(unsigned short Delta);
void  cSoundUpdate(void);
void  cUiUpdate(unsigned short Delta);
void  cUiAlive(void);
int   cUiTestpin(unsigned char Action);
void  cSoundClose(void);
void  cComClose(void);
void  cInputClose(void);
void  cOutputClose(void);
void  cUiClose(void);
void  MemoryRead(void);
void  MemoryWrite(void);
void  Probe(void);
void  ProgramInfo(void);
void  BreakSet(void);
void  BreakPoint(void);
void  Monitor(void);
void  TstClose(void);
int   GetAmountOfRamForImage(unsigned int Image);
void  PortCnvOutput(void);
void  PortCnvInput(void);
void  Random(void);
void  NoteToFreq(void);
void  Strings(void);
int   CheckUsbstick(unsigned char *Present, unsigned int *A, unsigned int *B);
int   TstOpen(unsigned short Timeout);
void  Tst(void);
void  I2cStart(void);
unsigned char I2cGetBootStatus(void);
void  I2cStop(void);
int   mSchedInit(int ArgC, char **ArgV);
int   mSchedCtrl(char *Restart);
int   mSchedExit(void);
int   cValidateExit(void);
int   cSoundExit(void);
int   cComExit(void);
int   cMemoryExit(void);
int   cUiExit(void);
int   cInputExit(void);
int   cOutputExit(void);
void  closelog(void);

/*  The opcode dispatch table.  The original spells it "PrimDispatchTabel";
 *  the typo is kept.  mSchedInit() fills every empty slot with Error().
 */
extern void (*PrimDispatchTabel[256])(void);


/* ------------------------------------------------------------------ */
/*  Identifiers and pointers                                           */
/* ------------------------------------------------------------------ */

unsigned short CallingObjectId(void)
{
  return *(unsigned short *)VM(OFF_OBJ_ID);
}


unsigned short CurrentProgramId(void)
{
  return *(unsigned short *)VM(OFF_PROG_ID);
}


int GetObjectIp(void)
{
  return *(int *)VM(OFF_IP);
}


void SetObjectIp(int Ip)
{
  *(int *)VM(OFF_IP) = Ip;
}


void AdjustObjectIp(int Offset)
{
  *(int *)VM(OFF_IP) += Offset;
}


/*  Offset of the current instruction inside the program image.  */
int CurrentObjectIp(void)
{
  return *(int *)VM(OFF_IP) - *(int *)VM(OFF_PROG_CODE);
}


/*  Address of the first instruction of the loaded image.  */
int GetImageStart(void)
{
  return *(int *)VM(OFF_PROG_CODE);
}


/*  Set the status the scheduler reads after every opcode.  0x100 means
 *  "continue"; anything else also ends the current slice.
 */
void SetDispatchStatus(int Status)
{
  *(int *)VM(OFF_DISPATCH) = Status;

  if (Status != 0x100)
  {
    *(int *)VM(OFF_BUDGET) = 0;
  }
}


/*  Set the instruction budget, capped at the largest legal value.  */
void SetInstructions(unsigned int Count)
{
  if (Count < 0xC9)
  {
    *(int *)VM(OFF_BUDGET) = (int)Count;
  }
}


/*  Ask the UI to refresh.  */
void SetUiUpdate(void)
{
  UiInstance[UI_UPDATE] = 1;
}


/* ------------------------------------------------------------------ */
/*  Time                                                               */
/* ------------------------------------------------------------------ */

/*  Microseconds since this program started.  */
int GetTime(void)
{
  unsigned short  Program = CurrentProgramId();

  return cTimerGetuS() - PROG_START(Program);
}


int GetTimeMS(void)
{
  return cTimerGetmS();
}


int GetTimeUS(void)
{
  return cTimerGetuS();
}


/* ------------------------------------------------------------------ */
/*  Output and memory                                                  */
/* ------------------------------------------------------------------ */

void VmPrint(char *Text)
{
  if (VMInstance[OFF_TERMINAL] != 0)
  {
    printf("%s", Text);
  }
}


void SetTerminalEnable(char Enable)
{
  VMInstance[OFF_TERMINAL] = (unsigned char)Enable;
}


char GetTerminalEnable(void)
{
  return (char)VMInstance[OFF_TERMINAL];
}


/*  Resize a handle in the current program's pool.  */
void *VmMemoryResize(short Handle, int Count)
{
  return (void *)cMemoryResize(CurrentProgramId(), Handle, Count);
}


/*  Volume and sleep timer are the first two bytes of the instance; the
 *  program folder name starts right after them at +2.
 */
void SetVolumePercent(unsigned char Percent)
{
  VMInstance[0x0000] = Percent;
}


unsigned char GetVolumePercent(void)
{
  return VMInstance[0x0000];
}


void SetSleepMinutes(unsigned char Minutes)
{
  VMInstance[0x0001] = Minutes;
}


unsigned char GetSleepMinutes(void)
{
  return VMInstance[0x0001];
}


/* ------------------------------------------------------------------ */
/*  Parameter decoder                                                  */
/* ------------------------------------------------------------------ */

/*  Read one operand.  See the encoding table at the top of the file.
 *
 *  The returned pointer is where the operand lives; the value of a
 *  constant operand is also left in the result slot (OFF_SCRATCH), so
 *  callers that only need the number can ignore the pointer.
 */
unsigned short *PrimParPointer(void)
{
  unsigned char  Prefix;
  unsigned char *Ip;
  unsigned char *Next;
  unsigned char *Result;
  unsigned char  Width;
  unsigned int   Value;

  Result = (unsigned short *)VM(OFF_SCRATCH);
  Ip     = (unsigned char *)VM(OFF_IP);
  Prefix = *Ip;
  Next   = Ip + 1;

  *(unsigned short *)VM(OFF_HANDLE) = 0xFFFF;

  if ((Prefix & 0x80) == 0)
  {
    /*  Inline one-byte operand.  */
    if ((Prefix & 0x40) == 0)
    {
      Value = Prefix & 0x3F;

      if ((Prefix & 0x20) != 0)
      {
        /*  Sign extend the low six bits.  The original does it with a
         *  shift through eight bits, which is the same thing.
         */
        int  Signed = (int)(signed char)(Prefix << 2);

        Value = (unsigned int)(Signed >> 2);
      }

      *(unsigned int *)VM(OFF_SCRATCH) = Value;
      *(int *)VM(OFF_IP) = (int)Next;

      return Result;
    }

    /*  Short variable reference: a 4-bit offset from a data base.  */
    Value = Prefix & 0x1F;

    if ((Prefix & 0x20) == 0)
    {
      Result = (unsigned short *)(*(int *)VM(OFF_LOCAL_DATA) + Value);
    }
    else
    {
      Result = (unsigned short *)(*(int *)VM(OFF_GLOBAL_DATA) + Value);
    }

    *(unsigned int *)VM(OFF_SCRATCH) = Value;
    *(int *)VM(OFF_IP) = (int)Next;

    return Result;
  }

  /*  Operand with a payload.  */
  if ((Prefix & 0x40) == 0)
  {
    if ((Prefix & 0x20) == 0)
    {
      /*  Constant.  */
      Width = Prefix & 7;

      switch (Width)
      {
        case 0:
        case 4:
          /*  NUL terminated string; the pointer is its first byte.  */
          Result = (unsigned short *)Next;

          while (*(char *)Next != 0)
          {
            Next++;
          }

          *(int *)VM(OFF_IP) = (int)Next;
          return Result;

        case 1:
          Value = (unsigned int)(signed char)*Next;
          Next = Ip + 2;
          break;

        case 2:
          Value = (unsigned int)(short)(Next[0] | (Next[1] << 8));
          Next = Ip + 3;
          break;

        case 3:
          Value = *(unsigned int *)Next;
          Next = Ip + 5;
          break;

        default:
          Value = 0;
          break;
      }

      *(unsigned int *)VM(OFF_SCRATCH) = Value;
      *(int *)VM(OFF_IP) = (int)Next;
      Result = (unsigned short *)VM(OFF_SCRATCH);
    }
    else
    {
      /*  Small constant used as an index into the program's variables. */
      Value = *Next;
      Next  = Ip + 2;

      *(unsigned int *)VM(OFF_SCRATCH) = Value;

      if ((Value != 0) && (Value < 0x20))
      {
        /*  The slot offset is stored in the program's variable table,
         *  and what PrimParPointer hands back is that offset expressed
         *  *relative to the instruction pointer*.  That is what makes a
         *  compiled program image relocatable: nothing in it holds an
         *  absolute address.
         */
        unsigned short  Program = CurrentProgramId();

        *(unsigned int *)VM(OFF_SCRATCH) =
            PROG_VARS(Program)[Value + 0x5E] +
            ((int)PROG_CODE(Program) - (int)Next);
      }

      *(int *)VM(OFF_IP) = (int)Next;
    }
  }
  else
  {
    /*  Reference with an explicit offset.  */
    Width = Prefix & 7;

    if (Width == 1)
    {
      Value = *Next;
      Next  = Ip + 2;
    }
    else if (Width == 2)
    {
      Value = Next[0] | (Next[1] << 8);
      Next  = Ip + 3;
    }
    else if (Width == 3)
    {
      Value = *(unsigned int *)Next;
      Next  = Ip + 5;
    }
    else
    {
      Value = 0;
    }

    *(unsigned int *)VM(OFF_SCRATCH) = Value;
    *(int *)VM(OFF_IP) = (int)Next;

    if ((Prefix & 0x20) == 0)
    {
      Result = (unsigned short *)(*(int *)VM(OFF_LOCAL_DATA) + Value);
    }
    else
    {
      Result = (unsigned short *)(*(int *)VM(OFF_GLOBAL_DATA) + Value);
    }
  }

  /*  Handle and indirection bits.  */
  if ((Prefix & 0x10) != 0)
  {
    unsigned short  Handle = *(unsigned short *)Result;

    *(unsigned short *)VM(OFF_HANDLE) = Handle;

    cMemoryArraryPointer(CurrentProgramId(), (short)Handle, (void **)&Result);
  }
  else if ((Prefix & 0x08) != 0)
  {
    Result = *(unsigned short **)Result;
    *(unsigned int *)VM(OFF_SCRATCH) = (unsigned int)Result;
  }

  return Result;
}


/*  Advance the instruction pointer past one operand without decoding
 *  it.  Used by opcodes that skip parameters they do not need.
 */
void PrimParAdvance(void)
{
  unsigned char *Ip = (unsigned char *)VM(OFF_IP);
  unsigned char  Prefix = *Ip;
  unsigned char *Next = Ip + 1;

  if ((Prefix & 0x80) != 0)
  {
    if ((Prefix & 0x40) == 0)
    {
      if ((Prefix & 0x20) == 0)
      {
        switch (Prefix & 7)
        {
          case 0:
          case 4:
            while (*Next != 0)
            {
              Next++;
            }
            Next++;
            break;

          case 1:
            Next = Ip + 2;
            break;

          case 2:
            Next = Ip + 3;
            break;

          case 3:
            Next = Ip + 5;
            break;
        }
      }
      else
      {
        Next = Ip + 2;
      }
    }
    else
    {
      switch (Prefix & 7)
      {
        case 1:
          Next = Ip + 2;
          break;

        case 2:
          Next = Ip + 3;
          break;

        case 3:
          Next = Ip + 5;
          break;
      }
    }
  }

  *(int *)VM(OFF_IP) = (int)Next;
}


/* ------------------------------------------------------------------ */
/*  Object lifecycle                                                   */
/* ------------------------------------------------------------------ */

/*  Put an object back at the start of its code and reset its trigger
 *  counter from the object code table.
 */
void ObjectReset(unsigned short Id)
{
  OBJECT       *Object = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];
  OBJECT_CODE  *Entry  = (OBJECT_CODE *)((unsigned char *)VM(OFF_OBJ_TABLE) +
                                         Id * sizeof(OBJECT_CODE));

  Object->Code     = (unsigned char *)VM(OFF_PROG_CODE) + Entry->Offset;
  Object->Counter   = Entry->Counter;
}


/*  Mark an object runnable and arm it with its start address.  */
void ObjectEnQueue(unsigned short Id)
{
  OBJECT       *Object;
  OBJECT_CODE  *Entry;

  if ((Id != 0) && (Id <= *(unsigned short *)VM(OFF_OBJ_COUNT)))
  {
    Object = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];
    Entry  = (OBJECT_CODE *)((unsigned char *)VM(OFF_OBJ_TABLE) +
                             Id * sizeof(OBJECT_CODE));

    Object->State   = RUNNING;
    Object->Code    = (unsigned char *)VM(OFF_PROG_CODE) + Entry->Offset;
    Object->Counter  = Entry->Counter;
  }
}


/*  Suspend an object and make the scheduler switch away.  */
void ObjectDeQueue(unsigned short Id)
{
  OBJECT  *Object;

  if ((Id != 0) && (Id <= *(unsigned short *)VM(OFF_OBJ_COUNT)))
  {
    Object = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];

    Object->Code  = (unsigned char *)VM(OFF_IP);
    Object->State = STOPPED;

    SetDispatchStatus(0x200);
  }
}


/*  Fire an object: decrement its trigger count and, when it reaches
 *  zero, re-arm and queue it.
 */
void ObjectTrig(void)
{
  unsigned short  Id = *(unsigned short *)PrimParPointer();
  OBJECT         *Object = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];

  Object->State = WAITING;

  if (Object->Counter != 0)
  {
    Object->Counter--;

    if (Object->Counter == 0)
    {
      ObjectReset(Id);
      ObjectEnQueue(Id);
    }
  }
}


/*  Wait for an object to become ready.  The original rewinds the
 *  instruction pointer so the opcode is retried next slice.
 */
void ObjectWait(void)
{
  int             Ip = *(int *)VM(OFF_IP);
  unsigned short  Id = *(unsigned short *)PrimParPointer();

  if (((OBJECT **)VM(OFF_OBJ_DESC))[Id]->State != STOPPED)
  {
    *(int *)VM(OFF_IP) = Ip - 1;

    SetDispatchStatus(0x1000);
  }
}


/*  Call an object.  The caller is saved in the callee's descriptor.  */
void ObjectCall(void)
{
  int             Ip = GetObjectIp();
  unsigned short  Id = *(unsigned short *)PrimParPointer();
  OBJECT         *Callee = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];
  OBJECT         *Caller;

  if (Callee->State == STOPPED)
  {
    PrimParPointer();

    ObjectReset(Id);

    Callee->Counter = *(unsigned short *)VM(OFF_OBJ_ID);

    CopyParsToLocals(Id);

    Caller = ((OBJECT **)VM(OFF_OBJ_DESC))[*(unsigned short *)VM(OFF_OBJ_ID)];
    Caller->Code  = (unsigned char *)VM(OFF_IP);
    Caller->State = HALTED;

    *(unsigned short *)VM(OFF_OBJ_ID) = Id;

    Callee->State = RUNNING;

    *(int *)VM(OFF_IP)    = (int)Callee->Code;
    *(int *)VM(OFF_LOCAL_DATA) = (int)Callee->Data;
  }
  else
  {
    SetObjectIp(Ip - 1);

    SetDispatchStatus(0x1000);

    Callee->ReturnDispatch = 1;
  }
}


/*  Return from a call.  */
void ObjectReturn(void)
{
  unsigned short  Id      = *(unsigned short *)VM(OFF_OBJ_ID);
  OBJECT         *Current = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];
  unsigned short  CallerId = Current->Counter;
  OBJECT         *Caller   = ((OBJECT **)VM(OFF_OBJ_DESC))[CallerId];

  *(int *)VM(OFF_LOCAL_DATA) = (int)Caller->Data;

  CopyLocalsToPars(CallerId);

  Current->Code  = (unsigned char *)VM(OFF_IP);
  Current->State = STOPPED;

  if (Current->ReturnDispatch != 0)
  {
    Current->ReturnDispatch = 0;

    SetDispatchStatus(0x200);
  }

  *(unsigned short *)VM(OFF_OBJ_ID) = CallerId;

  Caller->State = RUNNING;

  *(int *)VM(OFF_IP)    = (int)Caller->Code;
  *(int *)VM(OFF_LOCAL_DATA) = (int)Caller->Data;
}


/*  Copy the arguments of a call from the caller's operand list into the
 *  callee's local data block.
 *
 *  The callee's code table entry starts with a parameter descriptor:
 *
 *      u8      number of parameters
 *      u8[]    one type byte per parameter
 *
 *  The types match the operand widths: 0 byte, 1 halfword, 2/3 word,
 *  4 string (followed by its length byte).  Each value is read with
 *  PrimParPointer() from the *caller's* stream and written into the
 *  callee's locals.  The descriptor is consumed, so the object's code
 *  pointer becomes the instruction after it.
 */
void CopyParsToLocals(unsigned short Id)
{
  int             Ip = *(int *)VM(OFF_IP);
  unsigned char  *Descriptor = (unsigned char *)PROG_CODE(
                                   CurrentProgramId()) +
                               ((OBJECT_CODE *)((unsigned char *)VM(
                                   OFF_OBJ_TABLE) + Id * sizeof(OBJECT_CODE)))
                                   ->Offset;
  unsigned char  *Local = ((OBJECT **)VM(OFF_OBJ_DESC))[Id]->Data;
  unsigned char   Count = *Descriptor;
  unsigned char  *Param = Descriptor + 1;
  unsigned char  *Source;
  unsigned char   Type;
  unsigned int    i;

  while (Count != 0)
  {
    Count--;

    Type = *Param++;

    Source = (unsigned char *)PrimParPointer();

    switch (Type & 7)
    {
      case 0:
        *Local++ = *Source;
        break;

      case 1:
        Local = (unsigned char *)(((unsigned long)(Local + 1) & ~1UL));
        *(unsigned short *)Local = *(unsigned short *)Source;
        Local += 2;
        break;

      case 2:
      case 3:
        Local = (unsigned char *)(((unsigned long)(Local + 3) & ~3UL));
        *(unsigned int *)Local = *(unsigned int *)Source;
        Local += 4;
        break;

      case 4:
        /*  A string: the descriptor carries its length.              */
        for (i = *Param++; i != 0; i--)
        {
          *Local++ = *Source;
        }

        Local[-1] = 0;
        break;
    }
  }

  ((OBJECT **)VM(OFF_OBJ_DESC))[Id]->Code = Param;

  *(int *)VM(OFF_IP) = Ip;
}


/*  Copy the callee's locals back into the caller's operand list on
 *  return.  Mirror image of CopyParsToLocals().
 */
void CopyLocalsToPars(unsigned short Id)
{
  int             Ip = *(int *)VM(OFF_IP);
  unsigned short  Object = *(unsigned short *)VM(OFF_OBJ_ID);
  unsigned char  *Descriptor;
  unsigned char  *Local;
  unsigned char   Count;
  unsigned char  *Param;
  unsigned char  *Target;
  unsigned char   Type;
  unsigned int    i;

  *(int *)VM(OFF_IP) = (int)((OBJECT **)VM(OFF_OBJ_DESC))[Id]->Code;

  Descriptor = (unsigned char *)PROG_CODE(CurrentProgramId()) +
               ((OBJECT_CODE *)((unsigned char *)VM(OFF_OBJ_TABLE) +
                                Object * sizeof(OBJECT_CODE)))->Offset;

  Local    = ((OBJECT **)VM(OFF_OBJ_DESC))[Object]->Data;
  Count    = *Descriptor;
  Param    = Descriptor + 1;

  while (Count != 0)
  {
    Count--;

    Type = *Param++;

    Target = (unsigned char *)PrimParPointer();

    switch (Type & 7)
    {
      case 0:
        *Target = *Local++;
        break;

      case 1:
        Local = (unsigned char *)(((unsigned long)(Local + 1) & ~1UL));
        *(unsigned short *)Target = *(unsigned short *)Local;
        Local += 2;
        break;

      case 2:
      case 3:
        Local = (unsigned char *)(((unsigned long)(Local + 3) & ~3UL));
        *(unsigned int *)Target = *(unsigned int *)Local;
        Local += 4;
        break;

      case 4:
        for (i = *Param++; i != 0; i--)
        {
          *Target++ = *Local++;
        }

        Target[-1] = 0;
        break;
    }
  }

  ((OBJECT **)VM(OFF_OBJ_DESC))[Id]->Code = (unsigned char *)VM(OFF_IP);

  *(int *)VM(OFF_IP) = Ip;
}


/*  End of an object: point it back at the start of its own code.  */
void ObjectEnd(void)
{
  unsigned short  Id     = *(unsigned short *)VM(OFF_OBJ_ID);
  OBJECT_CODE    *Entry  = (OBJECT_CODE *)((unsigned char *)PROG_OBJTAB(
                                            CurrentProgramId()) +
                                           Id * sizeof(OBJECT_CODE));
  OBJECT         *Object = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];

  Object->Code  = (unsigned char *)PROG_CODE(CurrentProgramId()) +
                  Entry->Offset;
  Object->State = STOPPED;

  SetDispatchStatus(0x200);
}


/*  Initialise an object for execution: load its code and data.  */
int ObjectInit(void)
{
  int      Result = 0x200;
  unsigned short Id = *(unsigned short *)VM(OFF_OBJ_ID);
  OBJECT  *Object;

  if ((Id != 0) &&
      (Id <= *(unsigned short *)VM(OFF_OBJ_COUNT)) &&
      (((OBJECT **)VM(OFF_OBJ_DESC))[Id]->State == RUNNING))
  {
    Object = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];

    *(int *)VM(OFF_IP)         = (int)Object->Code;
    *(int *)VM(OFF_LOCAL_DATA) = (int)Object->Data;

    Result = 0x100;
  }

  if ((CurrentProgramId() == 0) || (CurrentProgramId() == 4))
  {
    *(int *)VM(OFF_BUDGET) = 0x14;
  }
  else
  {
    *(int *)VM(OFF_BUDGET) = 200;
  }

  return Result;
}


/*  Save the current object's code pointer when it stops.  */
void ObjectExit(void)
{
  unsigned short  Id     = *(unsigned short *)VM(OFF_OBJ_ID);
  OBJECT         *Object;

  if ((Id != 0) &&
      (Id <= *(unsigned short *)VM(OFF_OBJ_COUNT)) &&
      (PROG_STATUS(CurrentProgramId()) != STOPPED))
  {
    Object = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];

    if (Object->State == RUNNING)
    {
      Object->Code = (unsigned char *)VM(OFF_IP);
    }
  }
}


/*  Pick the next object to run.
 *
 *  Programs 1..4 use a round-robin over objects 1..N; program 0 (the
 *  brick program) alternates between objects 2 and 3 while it is not
 *  done.  Returns 4 when nothing is runnable.
 */
int ObjectExec(void)
{
  int             Result = 0;
  unsigned short  Count  = 0;
  unsigned short  Max    = *(unsigned short *)VM(OFF_OBJ_COUNT);
  unsigned short *Id     = (unsigned short *)VM(OFF_OBJ_ID);
  OBJECT        **Table  = (OBJECT **)VM(OFF_OBJ_DESC);

  if ((CurrentProgramId() == 0) && (PROG_STATUS(0) != STOPPED))
  {
    if ((Max > 2) && (PROG_STATUS(3) != STOPPED))
    {
      *Id = (*Id == 2) ? 3 : 2;
    }
  }
  else
  {
    do
    {
      (*Id)++;

      if (*Id > Max)
      {
        *Id = 1;
      }

      Count++;

      if (Count > Max)
      {
        Result = 4;
      }
    }
    while ((Result == 0) && (Table[*Id]->State != RUNNING));
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Program lifecycle                                                  */
/* ------------------------------------------------------------------ */

/*  Size of the memory block an image needs at run time.
 *
 *  The image header (see docs/OPCODES.md) is:
 *
 *      +0x0   int    total size
 *      +0x4   ...    the object code table, 0xC bytes per object
 *      +0xA   short  number of objects
 *
 *  The block holds the global data, the descriptor pointer table and one
 *  local data area per object, each aligned to four bytes.
 */
int GetAmountOfRamForImage(unsigned int Image)
{
  unsigned char   *Base = (unsigned char *)Image;
  unsigned short   Count;
  unsigned short   i;
  int              Total;

  Count = *(unsigned short *)(Base + 0xA);

  Total = ((*(int *)(Base + 0xC) + 3) & ~3) + (Count + 1) * 4;

  for (i = 1; i <= Count; i++)
  {
    Total = ((OBJECT_CODE *)(Base + 4))[i].Size + ((Total + 3) & ~3) + 0xC;
  }

  return Total;
}


/*  Load a program image and make it ready to run.
 *
 *  <Image> is the validated .rbf in memory, <Length> the caller-supplied
 *  local data (0 = use the block), <Mode> 1 = paused, 2 = triggered.
 *
 *  Returns 0 on success.  Anything else leaves the program in the
 *  "running" state with no objects, which is how the caller detects the
 *  failure.
 */
int ProgramReset(unsigned short Program, unsigned int Image, int Length,
                 unsigned char Mode)
{
  int             Result = 2;
  unsigned char  *Base;
  unsigned char  *Block;
  unsigned char  *Descriptor;
  unsigned char  *Local;
  OBJECT        **Table;
  OBJECT_CODE    *Codes;
  unsigned short  Count;
  unsigned short  i;
  char            Slot;

  PROG_STATUS(Program) = STOPPED;
  PROG_CHANGE(Program) = STOPPED;
  PROG_ERROR(Program)  = 2;

  if (Image == NULL)
  {
    return Result;
  }

  if (cMemoryOpen(Program, (unsigned int)GetAmountOfRamForImage(Image),
                  &Base) != 0)
  {
    return Result;
  }

  PROG_PAUSED(Program) = (Mode == 1) ? 1 : 0;

  PROG_CODE(Program) = Image;

  if (cValidateProgram(Program, (int)Image, (int)PROG_VARS(Program),
                       VMInstance[OFF_TERMINAL]) != 0)
  {
    /*  A bad image is rejected before anything else is touched.  */
    if (Program != 2)
    {
      LogErrorNumber(0x13);
    }

    return Result;
  }

  /*  Zero the whole block, then lay it out.  */
  memset(Base, 0, (size_t)GetAmountOfRamForImage(Image));

  for (Slot = 0; Slot < 4; Slot++)
  {
    *(int *)(VMInstance + (Slot + 7) * 8 + Program * PROG_STRIDE + 0x124) = 0;
    *(int *)(VMInstance + (Slot + 7) * 8 + Program * PROG_STRIDE + 0x128) = 0;
  }

  Codes = (OBJECT_CODE *)((unsigned char *)Image + 4);
  Count = *(unsigned short *)((unsigned char *)Image + 0xA);

  PROG_OBJCNT(Program) = Count;

  /*  pData is the whole block; pGlobal is the caller's buffer when one
   *  was supplied, otherwise the start of the block.  These are two
   *  different fields in the original and mixing them up shifts every
   *  object's locals, so they are spelled out here.
   */
  PROG_PDATA(Program)   = Base;
  PROG_PGLOBAL(Program) = (Length == 0) ? Base : (void *)Length;

  /*  The descriptor pointer table sits right after the global data.   */
  Table = (OBJECT **)((Base + *(int *)((unsigned char *)Image + 0xC) + 3) & ~3U);

  PROG_OBJDESC(Program) = Table;
  PROG_OBJTAB(Program)  = (unsigned char *)Image + 4;

  Block = (unsigned char *)(Table + Count + 1);

  for (i = 1; i <= Count; i++)
  {
    Block = (unsigned char *)(((unsigned long)Block + 3) & ~3UL);

    Table[i] = (OBJECT *)Block;

    Table[i]->Code    = (unsigned char *)Image + Codes[i].Offset;
    Table[i]->Counter = Codes[i].Counter;

    if ((Codes[i].Counter == 0) && (i < 2))
    {
      Table[i]->State = (Mode == 2) ? WAITING : RUNNING;
    }
    else
    {
      Table[i]->State = STOPPED;
    }

    Table[i]->ReturnDispatch = 0;

    /*  An object with no parent owns its data; otherwise it shares the
     *  parent's block.  The descriptor itself is 0xC bytes.          */
    if (Codes[i].Parent == 0)
    {
      Table[i]->Data = (unsigned char *)Table[i] + 0xC;
    }
    else
    {
      Table[i]->Data = (unsigned char *)Table[Codes[i].Parent] + 0xC;
    }

    Block = Block + Codes[i].Size + 0xC;
  }

  PROG_OBJID(Program)  = 1;
  PROG_STATUS(Program) = RUNNING;
  PROG_CHANGE(Program) = RUNNING;
  PROG_ERROR(Program)  = 1;

  Result = 0;

  /*  The first program to use the brick opens the big subsystems.    */
  if (Program == 1)
  {
    if (*(unsigned short *)VM(OFF_SCHED) == 0)
    {
      Result = 0;

      Result |= cUiOpen();
      Result |= cOutputOpen();
      Result |= cInputOpen();
      Result |= cComOpen();
      Result |= cSoundOpen();
    }

    (*(unsigned short *)VM(OFF_SCHED))++;
  }

  PROG_INSTR(Program)    = 0;
  PROG_START_MS(Program) = GetTimeMS();
  PROG_START(Program)    = cTimerGetuS();

  return Result;
}

/*  Load the running program's fields from its record.  */
void ProgramInit(void)
{
  unsigned short  Id = CurrentProgramId();
  unsigned char  *Record;

  if ((Id < 5) &&
      ((PROG_STATUS(Id) == RUNNING) ||
       (PROG_STATUS(Id) == WAITING)))
  {
    Record = (unsigned char *)VM(Id * PROG_STRIDE);

    *(int *)VM(OFF_GLOBAL_DATA) = (int)PROG_OBJDATA(Id);
    *(int *)VM(OFF_PROG_CODE)   = (int)PROG_CODE(Id);
    *(int *)VM(OFF_OBJ_TABLE)   = (int)PROG_OBJTAB(Id);
    *(int *)VM(OFF_OBJ_DESC)    = (int)PROG_OBJDESC(Id);
    *(unsigned short *)VM(OFF_OBJ_COUNT) = PROG_OBJCNT(Id);
    *(unsigned short *)VM(OFF_OBJ_ID)    = PROG_OBJID(Id);
    *(int *)VM(OFF_IP)          = (int)PROG_IP(Id);
    *(int *)VM(OFF_LOCAL_DATA)  = (int)PROG_DATA(Id);

    *(int *)VM(OFF_INSTR) = 0;

    *(unsigned short *)VM(OFF_MONITOR) = PROG_PAUSED(Id);

    (void)Record;
  }
}


/*  Store the running program's fields back into its record.  */
void ProgramExit(void)
{
  unsigned short  Id = CurrentProgramId();

  if (Id < 5)
  {
    PROG_OBJDATA(Id) = (void *)*(int *)VM(OFF_GLOBAL_DATA);
    PROG_CODE(Id)    = (void *)*(int *)VM(OFF_PROG_CODE);
    PROG_OBJTAB(Id)  = (void *)*(int *)VM(OFF_OBJ_TABLE);
    PROG_OBJDESC(Id) = (void *)*(int *)VM(OFF_OBJ_DESC);
    PROG_OBJCNT(Id)  = *(unsigned short *)VM(OFF_OBJ_COUNT);
    PROG_OBJID(Id)   = *(unsigned short *)VM(OFF_OBJ_ID);
    PROG_IP(Id)      = (void *)*(int *)VM(OFF_IP);
    PROG_DATA(Id)    = (void *)*(int *)VM(OFF_LOCAL_DATA);

    PROG_INSTR(Id) += *(int *)VM(OFF_INSTR);

    PROG_PAUSED(Id) = *(unsigned short *)VM(OFF_MONITOR);

    *(int *)VM(OFF_INSTR) = 0;
  }
}


/*  Choose the next program to run.  Returns 4 when all slots are busy
 *  or stopped.
 */
int ProgramExec(void)
{
  int             Result = 4;
  unsigned short  i = 0;
  unsigned short *Id = (unsigned short *)VM(OFF_PROG_ID);

  while ((i < 5) && (Result == 4))
  {
    if (PROG_STATUS(i) != STOPPED)
    {
      Result = 0;
    }

    i++;
  }

  if (Result == 0)
  {
    do
    {
      (*Id)++;

      if (*Id > 4)
      {
        *Id = 0;
      }
    }
    while (PROG_STATUS(*Id) == STOPPED);
  }

  return Result;
}


/*  Read a program's status.  */
int ProgramStatus(unsigned short Program)
{
  return PROG_STATUS(Program);
}


/*  Read and clear the "status changed" flag.  */
int ProgramStatusChange(unsigned short Program)
{
  int  Result = PROG_CHANGE(Program);

  PROG_CHANGE(Program) = 0;

  return (int)(char)Result;
}


/*  Stop a program.
 *
 *  The status is only changed while the program is not already running
 *  (the original inverts the sense here: 0x40 means "running" and is the
 *  value written at the end).  Stopping program 1 also closes the big
 *  subsystems once the last user of them is gone, which is what makes
 *  the brick idle quietly.
 */
void ProgramEnd(unsigned short Program)
{
  if (PROG_STATUS(Program) != STOPPED)
  {
    PROG_DURATION(Program) = cTimerGetuS() - PROG_START(Program);
    PROG_OBJCNT(Program)   = 0;
    PROG_STATUS(Program)   = STOPPED;
    PROG_CHANGE(Program)   = STOPPED;

    if ((Program != 0) && (Program != CurrentProgramId()))
    {
      PROG_INSTR(Program) += *(int *)VM(OFF_INSTR);
    }

    if (Program == 1)
    {
      if (*(unsigned short *)VM(OFF_SCHED) != 0)
      {
        (*(unsigned short *)VM(OFF_SCHED))--;
      }

      if (*(unsigned short *)VM(OFF_SCHED) == 0)
      {
        cSoundClose();
        cComClose();
        cInputClose();
        cOutputClose();
        cUiClose();
      }
    }

    cMemoryClose(Program);

    if (Program == CurrentProgramId())
    {
      SetDispatchStatus(0x2000);
    }

    PROG_ERROR(Program) = 0;
  }
}


/* ------------------------------------------------------------------ */
/*  Opcodes: program / object control                                  */
/* ------------------------------------------------------------------ */

void ProgramStart(void)
{
  unsigned short  Program = *(unsigned short *)PrimParPointer();
  void           *Image;
  unsigned char   Mode;

  PrimParPointer();                                  /* unused operand  */
  Image = *(void **)PrimParPointer();
  Mode  = *(unsigned char *)PrimParPointer();

  if (PROG_STATUS(Program) == STOPPED)
  {
    short  Current = CurrentProgramId();

    if ((Current == 2) || (Current == 3))
    {
      if ((PROG_STATUS(2) == STOPPED) &&
          (PROG_STATUS(3) == STOPPED))
      {
        ProgramReset(Program, Image, 0, Mode);
      }
    }
    else
    {
      ProgramReset(Program, Image, 0, Mode);
    }
  }
}


void ProgramStop(void)
{
  short  Program = *(short *)PrimParPointer();

  if (Program == 0)
  {
    Program = 5;

    do
    {
      Program--;
      ProgramEnd(Program);
    }
    while (Program != 0);
  }
  else
  {
    if (Program == -1)
    {
      Program = CurrentProgramId();
    }

    ProgramEnd(Program);
  }
}


void ObjectStart(void)
{
  ObjectEnQueue(*(unsigned short *)PrimParPointer());
}


void ObjectStop(void)
{
  ObjectDeQueue(*(unsigned short *)PrimParPointer());
}


void Error(void)
{
  ProgramEnd(CurrentProgramId());

  PROG_ERROR(CurrentProgramId()) = 2;

  SetDispatchStatus(0x800);
}


void Nop(void)
{
}


void DefLabel(void)
{
  PrimParPointer();
}


void Sleep(void)
{
  SetDispatchStatus(0x400);
}


/*  Program 0 runs the brick program; DO starts/stops it.  */
void Do(void)
{
  short   Program = *(short *)PrimParPointer();
  void   *Image   = *(void **)PrimParPointer();
  int     Length  = *(int *)PrimParPointer();

  if (ProgramStatus((unsigned short)Program) != STOPPED)
  {
    ProgramEnd(Program);
  }

  if ((ProgramStatus((unsigned short)Program) == STOPPED) &&
      (ProgramReset((unsigned short)Program, Image, Length, 0) != 0) &&
      (Program != 2))
  {
    LogErrorNumber(0x14);
  }

  cUiAlive();
}


/* ------------------------------------------------------------------ */
/*  The opcode dispatcher                                              */
/* ------------------------------------------------------------------ */

/*  Run bytecode until a newline (end of object) or until an opcode asks
 *  the scheduler to switch away.
 *
 *  <Ip> is the code pointer, <Data> the object's local data and <Local>
 *  the program data base.  The three are saved and restored around the
 *  call, so an opcode may re-enter the interpreter.
 *
 *  Subsystems get time every couple of milliseconds: com and sound when
 *  more than 1 ms has passed, input and UI when more than 9 ms have.
 */
int ExecuteByteCode(int Ip, int Data, int Local)
{
  int  Result;
  int  Now;

  *(int *)VM(OFF_SAVE_IP)     = *(int *)VM(OFF_IP);
  *(int *)VM(OFF_SAVE_DATA)   = *(int *)VM(OFF_GLOBAL_DATA);
  *(int *)VM(OFF_SAVE_LOCAL)  = *(int *)VM(OFF_LOCAL_DATA);
  *(int *)VM(OFF_SAVE_DISP)   = *(int *)VM(OFF_DISPATCH);
  *(int *)VM(OFF_SAVE_BUDGET) = *(int *)VM(OFF_BUDGET);

  UiInstance[UI_BUTTON_BACK] &= ~BUTTON_LONGPRESS;

  *(int *)VM(OFF_GLOBAL_DATA) = Data;
  *(int *)VM(OFF_IP)          = Ip;
  *(int *)VM(OFF_LOCAL_DATA)  = Local;

  /*  The initial budget is 1: the outer loop only starts because of it,
   *  then sets the real budget itself.  Without this the very first pass
   *  would be skipped.
   */
  *(int *)VM(OFF_BUDGET) = 1;

  while ((*(char *)VM(OFF_IP) != '\n') &&
         ((UiInstance[UI_BUTTON_BACK] & BUTTON_LONGPRESS) == 0))
  {
    *(int *)VM(OFF_DISPATCH) = 0x100;
    *(int *)VM(OFF_BUDGET)   = 200;

    while ((*(int *)VM(OFF_BUDGET) != 0) && (*(char *)VM(OFF_IP) != '\n'))
    {
      unsigned char  OpCode;

      (*(int *)VM(OFF_BUDGET))--;

      OpCode = *(unsigned char *)VM(OFF_IP);
      (*(int *)VM(OFF_IP))++;

      PrimDispatchTabel[OpCode]();
    }

    Now = GetTimeMS();

    if ((unsigned int)(Now - *(int *)VM(OFF_TIME_COM)) > 1)
    {
      *(int *)VM(OFF_TIME_COM) = Now;

      cComUpdate();
      cSoundUpdate();
    }

    if ((unsigned int)(Now - *(int *)VM(OFF_TIME_UI)) > 9)
    {
      unsigned short  Delta = (unsigned short)(Now - *(int *)VM(OFF_TIME_UI));

      *(int *)VM(OFF_TIME_UI) = Now;

      usleep(10);

      cInputUpdate(Delta);
      cUiUpdate(Delta);
    }
  }

  /*  The status is read after the loop, not before: it is the value the
   *  last opcode left behind, which is what the caller acts on.
   */
  Result = *(int *)VM(OFF_DISPATCH);

  UiInstance[UI_BUTTON_BACK] &= ~BUTTON_LONGPRESS;

  *(int *)VM(OFF_BUDGET)     = *(int *)VM(OFF_SAVE_BUDGET);
  *(int *)VM(OFF_DISPATCH)   = *(int *)VM(OFF_SAVE_DISP);
  *(int *)VM(OFF_LOCAL_DATA) = *(int *)VM(OFF_SAVE_LOCAL);
  *(int *)VM(OFF_GLOBAL_DATA)= *(int *)VM(OFF_SAVE_DATA);
  *(int *)VM(OFF_IP)         = *(int *)VM(OFF_SAVE_IP);

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Error log                                                          */
/* ------------------------------------------------------------------ */

/*  Record an error number in an eight-entry ring.  The same number is
 *  only recorded once; when the ring is full a message is printed
 *  instead.  The UI drains it through LogErrorGet().
 */
void LogErrorNumber(int Number)
{
  unsigned char  Head;
  unsigned char  Tail = VMInstance[OFF_ERROR_TAIL];

  if (Number != 0)
  {
    Head = VMInstance[OFF_ERROR_HEAD] + 1;

    if (Head > 7)
    {
      Head = 0;
    }

    if (Head == Tail)
    {
      snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0,
               "\r\n#### %s ####\r\n\n", "TOO MANY ERRORS TO BUFFER");

      VmPrint((char *)VM(OFF_ERROR_TEXT));
    }
    else
    {
      ((int *)VM(OFF_ERROR_RING))[VMInstance[OFF_ERROR_HEAD]] = Number;

      VMInstance[OFF_ERROR_HEAD] = Head;
    }
  }
}


char LogErrorNumberExists(int Number)
{
  unsigned char  Index = VMInstance[OFF_ERROR_TAIL];
  char           Found = 0;

  while ((Index != VMInstance[OFF_ERROR_HEAD]) && (Found == 0))
  {
    if (((int *)VM(OFF_ERROR_RING))[Index] == Number)
    {
      Found = 1;
    }
    else
    {
      Index++;

      if (Index > 7)
      {
        Index = 0;
      }
    }
  }

  return Found;
}


/*  Pop the oldest error, or 0 when the ring is empty.  */
int LogErrorGet(void)
{
  int            Result = 0;
  unsigned char  Index  = VMInstance[OFF_ERROR_TAIL];

  if (Index != VMInstance[OFF_ERROR_HEAD])
  {
    Result = ((int *)VM(OFF_ERROR_RING))[Index];

    Index++;

    if (Index > 7)
    {
      Index = 0;
    }

    VMInstance[OFF_ERROR_TAIL] = Index;
  }

  return Result;
}


void CleanLogErrors(void)
{
  VMInstance[OFF_ERROR_HEAD] = 0;
  VMInstance[OFF_ERROR_TAIL] = 0;
}


/* ------------------------------------------------------------------ */
/*  String validation                                                  */
/* ------------------------------------------------------------------ */

/*  Replace a character that is not allowed in a file name by '_'.
 *
 *  <Mode> is a bit mask of allowed classes, indexed through the
 *  ValidChars table: bit 0 letters, bit 1 digits, bit 2 the characters
 *  a name may contain, bit 3 the characters a path may contain.
 */
int ValidateChar(char *Character, unsigned char Mode)
{
  if ((ValidChars[(unsigned char)*Character] & Mode) == 0)
  {
    *Character = '_';
    return 2;
  }

  return 0;
}


int ValidateString(char *Text, char Mode)
{
  int  Result = 0;

  for (; *Text != 0; Text++)
  {
    Result |= ValidateChar(Text, (unsigned char)Mode);
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Entry point                                                        */
/* ------------------------------------------------------------------ */

/*  Two nested loops: the outer one re-initialises the scheduler, the
 *  inner one runs it until it asks to stop.  <Restart> is set by the
 *  scheduler when the brick should come up again.
 */
int main(int ArgC, char **ArgV)
{
  int   Result;
  char  Restart;

  Result = 2;

  do
  {
    Restart = 0;

    Result = mSchedInit(ArgC, ArgV);

    if (Result == 0)
    {
      do
      {
        Result = mSchedCtrl(&Restart);
      }
      while (Result == 0);

      Result = mSchedExit();
    }
  }
  while (Restart != 0);

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Opcodes: memory, probe and debugger                                */
/* ------------------------------------------------------------------ */

/*  MEMORY_READ: copy a byte range out of a program's data into a
 *  buffer.  <Program> 0..4, <Object> 0 = the program's object data,
 *  1..N = that object's locals.  Bytes past the end read as zero.
 */
void MemoryRead(void)
{
  unsigned short  Program = *(unsigned short *)PrimParPointer();
  unsigned short  Object  = *(unsigned short *)PrimParPointer();
  int             Offset  = *(int *)PrimParPointer();
  unsigned int    Length  = *(unsigned int *)PrimParPointer();
  unsigned char  *Buffer  = (unsigned char *)PrimParPointer();
  unsigned char  *Base;
  unsigned int    Available;
  unsigned int    i;

  if ((Program < 5) &&
      (PROG_STATUS(Program) != STOPPED) &&
      (Object <= PROG_OBJCNT(Program)))
  {
    if (Object == 0)
    {
      Base      = (unsigned char *)PROG_OBJDATA(Program);
      Available = *(unsigned int *)((unsigned char *)PROG_CODE(Program) + 0xC);
    }
    else
    {
      Base      = ((OBJECT **)PROG_OBJDESC(Program))[Object]->Data;
      Available = *(unsigned int *)((unsigned char *)PROG_OBJTAB(Program) +
                                    Object * sizeof(OBJECT_CODE) + 8);
    }

    for (i = 0; i < Length; i++)
    {
      if ((i + Offset) < Available)
      {
        Buffer[i] = Base[i + Offset];
      }
      else
      {
        Buffer[i] = 0;
      }
    }
  }
}


/*  MEMORY_WRITE: the reverse of MemoryRead, clamped to the end of the
 *  data block.
 */
void MemoryWrite(void)
{
  unsigned short  Program = *(unsigned short *)PrimParPointer();
  unsigned short  Object  = *(unsigned short *)PrimParPointer();
  int             Offset  = *(int *)PrimParPointer();
  unsigned int    Length  = *(unsigned int *)PrimParPointer();
  unsigned char  *Buffer  = (unsigned char *)PrimParPointer();
  unsigned char  *Base;
  unsigned int    Available;
  unsigned int    i;

  if ((Program < 5) &&
      (PROG_STATUS(Program) != STOPPED) &&
      (Object <= PROG_OBJCNT(Program)))
  {
    if (Object == 0)
    {
      Base      = (unsigned char *)PROG_OBJDATA(Program);
      Available = *(unsigned int *)((unsigned char *)PROG_CODE(Program) + 0xC);
    }
    else
    {
      Base      = ((OBJECT **)PROG_OBJDESC(Program))[Object]->Data;
      Available = *(unsigned int *)((unsigned char *)PROG_OBJTAB(Program) +
                                    Object * sizeof(OBJECT_CODE) + 8);
    }

    for (i = 0; i < Length; i++)
    {
      if ((i + Offset) < Available)
      {
        Base[i + Offset] = Buffer[i];
      }
    }
  }
}


/*  PROBE: hex dump a program's data to the terminal.  <Length> 0 means
 *  "to the end of the block".
 */
void Probe(void)
{
  unsigned short  Program = *(unsigned short *)PrimParPointer();
  unsigned short  Object  = *(unsigned short *)PrimParPointer();
  int             Offset  = *(int *)PrimParPointer();
  unsigned int    Length  = *(unsigned int *)PrimParPointer();
  unsigned char  *Base;
  unsigned int    Available;
  unsigned int    i;

  if (PROG_STATUS(Program) != STOPPED)
  {
    if (Object == 0)
    {
      Base      = (unsigned char *)PROG_OBJDATA(Program);
      Available = *(unsigned int *)((unsigned char *)PROG_CODE(Program) + 0xC);
    }
    else
    {
      Base      = ((OBJECT **)PROG_OBJDESC(Program))[Object]->Data;
      Available = *(unsigned int *)((unsigned char *)PROG_OBJTAB(Program) +
                                    Object * sizeof(OBJECT_CODE) + 8);
    }

    Base += Offset;

    if (Length == 0)
    {
      Length = Available;
    }

    if (Length != 0)
    {
      snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0,
               "    PROBE  Prg=%d Obj=%d Offs=%ld Lng=%ld\r\n    \x7b\r\n  ",
               Program, Object, (long)Offset, (long)Length);
      VmPrint((char *)VM(OFF_ERROR_TEXT));

      for (i = 0; (i < Length) && (i < Available) && (i <= 0x3FF); i++)
      {
        if ((i & 0xF) == 0)
        {
          snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0, "    %08lX ",
                   (long)Offset + (long)i);
          VmPrint((char *)VM(OFF_ERROR_TEXT));
        }

        snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0, "%02X ", Base[i]);
        VmPrint((char *)VM(OFF_ERROR_TEXT));

        if (((i & 0xF) == 0xF) && (i < (Length - 1)))
        {
          VmPrint("\r\n    ");
        }
      }

      VmPrint("\r\n    \x7d\r\n");
    }
  }
}


/*  PROGRAM_INFO: object control and statistics.
 *
 *      0  kill object             4  start object
 *      0x16 status               0x17 instructions per second
 *      0x18 error                0x19 set instruction budget
 */
void ProgramInfo(void)
{
  unsigned char   SubCode = *(unsigned char *)PrimParPointer();
  unsigned short  Program = *(unsigned short *)PrimParPointer();
  unsigned short  Object;
  float           Rate;

  switch (SubCode)
  {
    case 0:
      Object = *(unsigned short *)PrimParPointer();

      if ((Object != 0) && (Object <= PROG_OBJCNT(Program)) &&
          (PROG_STATUS(Program) != STOPPED))
      {
        ((OBJECT **)PROG_OBJDESC(Program))[Object]->State = STOPPED;
      }
      break;

    case 4:
      Object = *(unsigned short *)PrimParPointer();

      if ((Object != 0) && (Object <= PROG_OBJCNT(Program)) &&
          (PROG_STATUS(Program) != STOPPED))
      {
        if (Object == 1)
        {
          PROG_START_MS(Program) = GetTimeMS();
          PROG_START(Program)    = cTimerGetuS();
        }

        ((OBJECT **)PROG_OBJDESC(Program))[Object]->State = RUNNING;

        ((OBJECT **)PROG_OBJDESC(Program))[Object]->Code =
            (unsigned char *)PROG_CODE(Program) +
            ((OBJECT_CODE *)((unsigned char *)PROG_OBJTAB(Program) +
                             Object * sizeof(OBJECT_CODE)))->Offset;

        ((OBJECT **)PROG_OBJDESC(Program))[Object]->Counter =
            ((OBJECT_CODE *)((unsigned char *)PROG_OBJTAB(Program) +
                             Object * sizeof(OBJECT_CODE)))->Counter;
      }
      break;

    case 0x16:
      *(unsigned char *)PrimParPointer() = (unsigned char)PROG_STATUS(Program);
      break;

    case 0x17:
      /*  instructions * 1e6 / microseconds */
      Rate = (float)(unsigned int)PROG_INSTR(Program) * 1000000.0f;
      Rate = Rate / (float)(unsigned int)PROG_DURATION(Program);
      *(int *)PrimParPointer() = (int)Rate;
      break;

    case 0x18:
      *(unsigned char *)PrimParPointer() = (unsigned char)PROG_ERROR(Program);
      break;

    case 0x19:
      SetInstructions((int)*(short *)PrimParPointer());
      break;

    default:
      SetDispatchStatus(0x8000);
      break;
  }
}


/*  BREAK_SET: install or clear one of four software breakpoints in a
 *  program image.  A breakpoint replaces one opcode byte with 0x80+n and
 *  remembers the original.  Position 0 clears it.
 */
void BreakSet(void)
{
  unsigned short  Program = *(unsigned short *)PrimParPointer();
  char            Slot    = *(char *)PrimParPointer();
  int             Offset  = *(int *)PrimParPointer();
  int            *Position;
  int            *Saved;
  unsigned char  *Image;

  if ((Slot < 4) && (PROG_STATUS(Program) != STOPPED))
  {
    Position = (int *)(VMInstance + (Slot + 7) * 8 + Program * PROG_STRIDE + 0x124);
    Saved    = (int *)(VMInstance + (Slot + 7) * 8 + Program * PROG_STRIDE + 0x128);

    Image = (unsigned char *)PROG_CODE(Program);

    if (Offset == 0)
    {
      if ((*Position != 0) && (*Saved != 0))
      {
        Image[*Position] = (unsigned char)*Saved;
      }

      *Position = 0;
      *Saved    = 0;
    }
    else
    {
      *Position = Offset;
      *Saved    = Image[Offset];
      Image[Offset] = (unsigned char)(Slot - 0x78);
    }
  }
}


/*  BREAKPOINT: hit one of the four breakpoints.  With the saved byte
 *  restored, the opcode at this site is re-dispatched; otherwise the VM
 *  drops into single-step mode and dumps the machine state.
 */
void BreakPoint(void)
{
  unsigned char  *Ip      = (unsigned char *)VM(OFF_IP) - 1;
  unsigned char   Slot    = *Ip;
  unsigned short  Program = CurrentProgramId();
  int            *Position = (int *)(VMInstance + ((Slot & 3) + 7) * 8 +
                                     Program * PROG_STRIDE + 0x124);
  int            *Saved    = (int *)(VMInstance + ((Slot & 3) + 7) * 8 +
                                     Program * PROG_STRIDE + 0x128);

  if (*Position != 0)
  {
    *(int *)VM(OFF_IP) = (int)Ip;

    *Ip = (unsigned char)*Saved;
  }

  if ((Slot & 3) == 3)
  {
    cUiTestpin(1);
    cUiTestpin(0);
  }
  else
  {
    snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0, "\r\nBREAKPOINT #%d (%.0f)",
             Slot & 3,
             (double)(float)(unsigned int)(PROG_INSTR(Program) +
                                           *(int *)VM(OFF_INSTR)));

    VmPrint((char *)VM(OFF_ERROR_TEXT));

    *(unsigned short *)VM(OFF_MONITOR) = 1;
  }

  {
    unsigned char  OpCode = *(unsigned char *)VM(OFF_IP);

    (*(int *)VM(OFF_IP))++;

    PrimDispatchTabel[OpCode]();

    *Ip = Slot;
  }
}


/* ------------------------------------------------------------------ */
/*  Scheduler                                                          */
/* ------------------------------------------------------------------ */

/*  The built-in brick program.  It is a normal .rbf image ("LEGO"
 *  header, one object) that the UI runs in slot 4; mSchedInit patches
 *  its local data size before starting it.
 */
static unsigned char  UiImage[40] =
{
  0x4C, 0x45, 0x47, 0x4F, 0x00, 0x00, 0x00, 0x00,
  0x6E, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x01, 0x00, 0x00, 0x00, 0xC0, 0x08, 0x00, 0x60,
  0x44, 0x40, 0x03, 0x00, 0x00, 0x40, 0x00, 0x0A
};

/*  First start of the machine.
 *
 *  It puts the clock at zero (the brick has no battery-backed RTC, so
 *  time only counts from power-on), fills every empty dispatch slot
 *  with Error(), creates ../sys/settings, seeds the three text settings
 *  that the UI reads, starts every subsystem, then loads the built-in
 *  brick program into slot 4.
 *
 *  The settings files hold "<value><TAB>" and are read back with
 *  cMemoryGetItemText(), which stops at the tab.
 */
int mSchedInit(int ArgC, char **ArgV)
{
  struct timeval  Zero;
  int             Result = 0;
  int             File;
  char            Buffer[5];
  char            Command[120];
  char            Have;
  int             i;
  unsigned short  Program;
  float           Value;

  VMInstance[0x26E4] = 0;
  VMInstance[0x26E5] = 0;

  Zero.tv_sec  = 0;
  Zero.tv_usec = 0;

  settimeofday(&Zero, NULL);

  /*  Every opcode without a handler stops the program with an error.  */
  for (i = 0; i < 256; i++)
  {
    if (PrimDispatchTabel[i] == NULL)
    {
      PrimDispatchTabel[i] = Error;
    }
  }

  if (mkdir("../sys/settings", 0777) == 0)
  {
    chmod("../sys/settings", 0777);
  }

  CheckUsbstick((unsigned char *)&Have, (unsigned int *)&i, (unsigned int *)&i);
  CheckSdcard((unsigned char *)&Have, (unsigned int *)&i, (unsigned int *)&i, 0);

  /*  WiFi: always rewritten, so a stale value cannot survive.        */
  Have = 0;

  snprintf(Command, 0x78, "%s/%s%s", "../sys/settings", "WiFi", ".rtf");

  File = open(Command, O_WRONLY | O_CREAT | O_TRUNC, 0644);

  if (File > 2)
  {
    memcpy(Buffer, "0\t", 3);
    write(File, Buffer, strlen(Buffer));
    close(File);
  }

  /*  Bluetooth: only created when the file is missing.               */
  Have = 0;

  snprintf(Command, 0x78, "%s/%s%s", "../sys/settings", "Bluetooth", ".rtf");

  File = open(Command, O_RDONLY);

  if (File < 3)
  {
    File = open(Command, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (File > 2)
    {
      memcpy(Buffer, "0\t", 3);
      write(File, Buffer, strlen(Buffer));
      close(File);
    }
  }
  else
  {
    close(File);
  }

  /*  Sleep: minutes, or the word "never".                            */
  Have = 0;

  snprintf(Command, 0x78, "%s/%s%s", "../sys/settings", "Sleep", ".rtf");

  File = open(Command, O_RDONLY);

  if (File > 2)
  {
    Buffer[0] = 0;

    read(File, Buffer, 0xFF);

    if (sscanf(Buffer, "%f", &Value) < 1)
    {
      if (strcmp(Buffer, "never") == 0)
      {
        SetSleepMinutes(0);
        Have = 1;
      }
    }
    else if ((Value >= 0.0f) && (Value <= 127.0f))
    {
      SetSleepMinutes((unsigned char)(int)Value);
      Have = 1;
    }

    close(File);
  }

  if (Have == 0)
  {
    File = open(Command, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (File > 2)
    {
      SetSleepMinutes(30);

      sprintf(Buffer, "%dmin\t", 30);
      write(File, Buffer, strlen(Buffer));
      close(File);
    }
  }

  /*  Volume: 0..100.                                                 */
  Have = 0;

  snprintf(Command, 0x78, "%s/%s%s", "../sys/settings", "Volume", ".rtf");

  File = open(Command, O_RDONLY);

  if (File > 2)
  {
    Buffer[0] = 0;

    read(File, Buffer, 0xFF);

    if ((sscanf(Buffer, "%f", &Value) > 0) &&
        (Value >= 0.0f) && (Value <= 100.0f))
    {
      SetVolumePercent((unsigned char)(int)Value);
      Have = 1;
    }

    close(File);
  }

  if (Have == 0)
  {
    SetVolumePercent(100);

    File = open(Command, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (File > 2)
    {
      sprintf(Buffer, "%d%%\t", 100);
      write(File, Buffer, strlen(Buffer));
      close(File);
    }
  }

  *(unsigned short *)VM(OFF_SCHED) = 0;

  Result |= cOutputInit();
  Result |= cInputInit();
  Result |= cUiInit();
  Result |= cMemoryInit();
  Result |= cComInit();
  Result |= cSoundInit();

  cValidateInit();

  for (Program = 0; Program < 5; Program++)
  {
    PROG_STATUS(Program) = STOPPED;
    PROG_CHANGE(Program) = 0;
  }

  SetTerminalEnable(0);

  *(unsigned short *)VM(OFF_TEST_TIME) = 0;

  VmPrint("\r\n\n\n\n\n\nLMS2012 VM STARTED\r\n\x7b\r\n");

  *(unsigned short *)VM(OFF_PROG_ID) = 4;

  *(int *)(UiImage + 4) = 0x28;

  openlog("LMS2012", 8, 8);
  syslog(6, "VM Started");

  if (ArgC < 2)
  {
    snprintf((char *)VM(0x0002), 0x77, "ui");
  }
  else
  {
    snprintf((char *)VM(0x0002), 0x77, "%s", ArgV[1]);
  }

  ProgramReset(4, UiImage, (int)VM(0x0002), 0);

  return Result;
}

/*  One slice of the virtual machine.
 *
 *  The order matters and is the original's:
 *
 *    1. if the last object asked for a switch, reload the program;
 *    2. pick an object and run it until its instruction budget is gone;
 *       an empty dispatch status means "keep going";
 *    3. give com/sound a millisecond and input/UI ten;
 *    4. handle the end-of-slice statuses (0x8000 UI fail, 0x800 error,
 *       0x200 object switch) and advance to the next object/program.
 *
 *  Returns 0 to be called again, 2 to stop, 4 when nothing is runnable.
 */
int mSchedCtrl(char *Restart)
{
  int             Result = 2;
  unsigned short  Delta;

  if (*(int *)VM(OFF_DISPATCH) != 0x200)
  {
    ProgramInit();
  }

  SetDispatchStatus(ObjectInit());

  VMInstance[0x26E5] |= (unsigned char)(0x80 >> (CurrentProgramId() & 0xFF));

  while (*(int *)VM(OFF_BUDGET) != 0)
  {
    if (*(unsigned short *)VM(OFF_MONITOR) == 0)
    {
      unsigned char  OpCode;

      (*(int *)VM(OFF_BUDGET))--;

      OpCode = *(unsigned char *)VM(OFF_IP);
      (*(int *)VM(OFF_IP))++;

      PrimDispatchTabel[OpCode]();

      (*(int *)VM(OFF_INSTR))++;
    }
    else
    {
      Monitor();
    }
  }

  *(int *)VM(OFF_TIME_NOW) = GetTimeMS();

  if ((unsigned int)(*(int *)VM(OFF_TIME_NOW) - *(int *)VM(OFF_TIME_COM)) > 1)
  {
    *(int *)VM(OFF_TIME_COM) = *(int *)VM(OFF_TIME_NOW);

    cComUpdate();
    cSoundUpdate();
  }

  Delta = (unsigned short)(*(int *)VM(OFF_TIME_NOW) - *(int *)VM(OFF_TIME_UI));

  if (Delta > 9)
  {
    *(int *)VM(OFF_TIME_UI) += Delta;

    usleep(10);

    cInputUpdate(Delta);
    cUiUpdate(Delta);

    if (*(unsigned short *)VM(OFF_TEST_TIME) != 0)
    {
      if (Delta < *(unsigned short *)VM(OFF_TEST_TIME))
      {
        (*(unsigned short *)VM(OFF_TEST_TIME)) -= Delta;
      }
      else
      {
        TstClose();
      }
    }
  }

  if (*(int *)VM(OFF_DISPATCH) == 0x8000)
  {
    /*  UI failure.  Program 0 is the brick program and stops the VM;
     *  any other program is killed and the scheduler carries on.     */
    if (CurrentProgramId() == 0)
    {
      snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0,
               "UI FAIL BREAK just before %lu!\r\n",
               (unsigned long)(*(int *)VM(OFF_IP) -
                               *(int *)VM(OFF_PROG_CODE)));

      VmPrint((char *)VM(OFF_ERROR_TEXT));
      LogErrorNumber(0x12);

      *Restart = 1;
    }
    else
    {
      if (CurrentProgramId() != 2)
      {
        UiInstance[UI_WARNING] |= WARNING_DSPSTAT;
      }

      snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0,
               "\x7d\r\nPROGRAM \"%d\" FAIL BREAK just before %lu!\r\n",
               CurrentProgramId(),
               (unsigned long)(*(int *)VM(OFF_IP) -
                               (int)PROG_CODE(CurrentProgramId())));

      VmPrint((char *)VM(OFF_ERROR_TEXT));

      ProgramEnd(CurrentProgramId());

      PROG_ERROR(CurrentProgramId()) = 2;
    }
  }
  else if (*(int *)VM(OFF_DISPATCH) == 0x800)
  {
    /*  VM error: dump the offending opcode and stop the program.     */
    if (CurrentProgramId() != 2)
    {
      LogErrorNumber(0x16);
    }

    {
      unsigned char *Here = (unsigned char *)VM(OFF_IP) - 1;

      snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0, "\r\n%4u [%2d] ",
               (unsigned short)((unsigned int)Here -
                                (unsigned int)*(int *)VM(OFF_PROG_CODE)),
               *(unsigned short *)VM(OFF_OBJ_ID));

      VmPrint((char *)VM(OFF_ERROR_TEXT));

      snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0,
               "VM       ERROR    [0x%02X]\r\n", *Here);

      VmPrint((char *)VM(OFF_ERROR_TEXT));
    }

    PROG_ERROR(CurrentProgramId()) = 2;
  }

  ObjectExit();

  Result = ObjectExec();

  if (Result == 4)
  {
    ProgramExit();

    ProgramEnd(CurrentProgramId());

    *(int *)VM(OFF_DISPATCH) = 0x100;
  }
  else if (*(int *)VM(OFF_DISPATCH) != 0x200)
  {
    ProgramExit();
  }

  if (*(int *)VM(OFF_DISPATCH) != 0x200)
  {
    Result = ProgramExec();
  }

  if (*Restart == 1)
  {
    Result = 2;
  }

  return Result;
}


/*  Shut the machine down and tell every subsystem to close.
 *
 *  If the SD card was mounted read-write by the VM, the link directory
 *  is removed first so the card does not come back with a stale entry.
 *  The return value is the OR of every subsystem's exit code.
 */
int mSchedExit(void)
{
  int   Result = 0;
  char  Command[250];

  VmPrint("\x7d\r\nVM STOPPED\r\n\n");

  if (VMInstance[0x0724] == 1)
  {
    sync();

    VMInstance[0x0724] = 0;

    snprintf(Command, 0xFA, "rm -r %s &> /dev/null", "../prjs/SD_Card");
    system(Command);
  }

  Result |= cValidateExit();
  Result |= cSoundExit();
  Result |= cComExit();
  Result |= cMemoryExit();
  Result |= cUiExit();
  Result |= cInputExit();
  Result |= cOutputExit();

  closelog();

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Opcodes: ports, random, notes, test mode                           */
/* ------------------------------------------------------------------ */

/*  PORT_CNV_OUTPUT: split an EV3 port number into the fields the output
 *  layer wants.
 *
 *  A port number is decimal "LDI": L = layer, D = device group, I =
 *  index within the group, each starting at 1.  So 12 is the second
 *  output and 101 is the first input on the second layer.
 *
 *  Outputs: layer index (0-based), a two bit mask with one bit per
 *  digit, and a flag that says which digit comes first in the mask.
 */
void PortCnvOutput(void)
{
  int    Port    = *(int *)PrimParPointer();
  int    Layer   = Port / 100;
  int    Group   = Port / 10;
  unsigned char IndexBit = (unsigned char)(1 << ((Port % 10) - 1));
  unsigned char GroupBit = (unsigned char)(1 << ((Group % 10) - 1));
  char   Index;

  Index = (char)((Layer % 10) - 1);

  if (Index < 0)
  {
    Index = 0;
  }

  *(char *)PrimParPointer()           = Index;
  *(unsigned char *)PrimParPointer()  = (unsigned char)(GroupBit | IndexBit);
  *(unsigned char *)PrimParPointer()  = (IndexBit < GroupBit) ? 1 : 0;
}


/*  PORT_CNV_INPUT: the reverse, for the input layer.  */
void PortCnvInput(void)
{
  int   Port  = *(int *)PrimParPointer();
  char  Layer = (char)((Port / 100) % 10 - 1);

  if (Layer < 0)
  {
    Layer = 0;
  }

  *(char *)PrimParPointer() = Layer;
  *(char *)PrimParPointer() = (char)(Port % 10 - 1);
}


/*  RANDOM: a value in [Min, Max), scaled from rand().
 *
 *  The 15 bit modulus keeps the result in range on the 16 bit accumulator
 *  the original uses; the rounding term makes the distribution match.
 */
void Random(void)
{
  short  Min = *(short *)PrimParPointer();
  short  Max = *(short *)PrimParPointer();
  short  Value;

  Value = (short)rand();

  if (Value < 0)
  {
    Value = -Value;
  }

  *(short *)PrimParPointer() =
      (short)(((int)Value * ((int)Max - (int)Min) + 0x3FFF) / 0x7FFF) + Min;
}


/*  NOTE_TO_FREQ: note name to frequency in Hz.
 *
 *  The table holds three octaves of natural notes (C4..B6) followed by
 *  the sharps, so "C5" and "C#5" both resolve.  An unknown name gives
 *  440 Hz, the default the original starts with.
 */
void NoteToFreq(void)
{
  static const struct
  {
    char   Name[4];
    short  Frequency;
  } NoteFreq[36] =
  {
    { "C4",  262 }, { "D4",  294 }, { "E4",  330 }, { "F4",  349 },
    { "G4",  392 }, { "A4",  440 }, { "B4",  494 }, { "C5",  523 },
    { "D5",  587 }, { "E5",  659 }, { "F5",  698 }, { "G5",  784 },
    { "A5",  880 }, { "B5",  988 }, { "C6", 1047 }, { "D6", 1175 },
    { "E6", 1319 }, { "F6", 1397 }, { "G6", 1568 }, { "A6", 1760 },
    { "B6", 1976 }, { "C#4", 277 }, { "D#4", 311 }, { "F#4", 370 },
    { "G#4", 415 }, { "A#4", 466 }, { "C#5", 554 }, { "D#5", 622 },
    { "F#5", 740 }, { "G#5", 831 }, { "A#5", 932 }, { "C#6", 1109 },
    { "D#6", 1245 }, { "F#6", 1480 }, { "G#6", 1661 }, { "A#6", 1865 }
  };

  char  *Name = (char *)PrimParPointer();
  short  Frequency = 440;
  int    i;

  for (i = 0; i < 36; i++)
  {
    if (strcmp(NoteFreq[i].Name, Name) == 0)
    {
      Frequency = NoteFreq[i].Frequency;
    }
  }

  *(short *)PrimParPointer() = Frequency;
}


/*  On the final hardware there is no USB stick to probe: the port is
 *  always reported absent.  Kept because the scheduler calls it.
 */
int CheckUsbstick(unsigned char *Present, unsigned int *A, unsigned int *B)
{
  *Present = 0;
  *A       = 0;
  *B       = 0;

  return 0;
}


/*  TST_OPEN: put the test interface into pin and UART mode for
 *  <Timeout> milliseconds.  Zero means "already open, just retime".
 */
int TstOpen(unsigned short Timeout)
{
  int  Result = 2;
  int  File;

  if ((Timeout != 0) && (Timeout < 0x7531))
  {
    if (*(unsigned short *)VM(OFF_TEST_TIME) == 0)
    {
      File = open("/dev/lms_tst_pin", O_RDWR);

      if (File > 2)
      {
        ioctl(File, 0xC00B7401, 0);
        close(File);

        File = open("/dev/lms_tst_uart", O_RDWR);

        if (File > 2)
        {
          ioctl(File, 0xC0487405, 0);
          close(File);

          Result = 0;

          *(unsigned short *)VM(OFF_TEST_TIME) = Timeout;
        }
      }
    }
    else
    {
      Result = 0;

      *(unsigned short *)VM(OFF_TEST_TIME) = Timeout;
    }
  }

  return Result;
}


/*  TST_CLOSE: release the test interface.  */
void TstClose(void)
{
  int  File;

  if (*(unsigned short *)VM(OFF_TEST_TIME) != 0)
  {
    File = open("/dev/lms_tst_uart", O_RDWR);

    if (File > 2)
    {
      ioctl(File, 0xC0487406, 0);
      close(File);

      File = open("/dev/lms_tst_pin", O_RDWR);

      if (File > 2)
      {
        ioctl(File, 0xC00B7402, 0);
        close(File);

        *(unsigned short *)VM(OFF_TEST_TIME) = 0;
      }
    }
  }
}


/*  INFO: the system information opcodes.
 *
 *      1  set error         2  get error       3  error text
 *      4  get volume        5  set volume      6  get sleep minutes
 *      7  set sleep minutes
 *
 *  ERRORTEXT (3) asks for the human readable form of an error number.
 *  The original looks it up in a 34-entry table of 0x20-byte records;
 *  that table could not be located in the image (Ghidra resolved its
 *  address to code, so the reference is a GOT constant it did not
 *  fold).  Until it is found, numbers outside the table fall back to
 *  "Number %02d", which is what the original does for numbers past the
 *  end of the table anyway.
 */
void Info(void)
{
  unsigned char  SubCode = *(unsigned char *)PrimParPointer();

  switch (SubCode)
  {
    case 1:
      LogErrorNumber((int)*(unsigned char *)PrimParPointer());
      break;

    case 2:
      *(unsigned char *)PrimParPointer() = (unsigned char)LogErrorGet();
      break;

    case 3:
      {
        unsigned char  Number = *(unsigned char *)PrimParPointer();
        char           Length = *(char *)PrimParPointer();
        char          *Buffer = (char *)PrimParPointer();
        char           Needed = 10;

        if (VM_HANDLE >= 0)
        {
          if (Needed < Length || Length == -1)
          {
            Length = Needed;
          }

          Buffer = (char *)VmMemoryResize(VM_HANDLE, (int)Length);
        }

        if ((Buffer != NULL) && ((*Buffer = 0), Number != 0))
        {
          snprintf(Buffer, (int)Length, "Number %02d", Number);
        }
      }
      break;

    case 4:
      *(unsigned char *)PrimParPointer() = GetVolumePercent();
      break;

    case 5:
      SetVolumePercent((unsigned char)*(char *)PrimParPointer());
      break;

    case 6:
      *(unsigned char *)PrimParPointer() = GetSleepMinutes();
      break;

    case 7:
      SetSleepMinutes((unsigned char)*(char *)PrimParPointer());
      break;

    default:
      break;
  }
}


/*  MONITOR: the single-step debugger.
 *
 *  State 1 dumps the machine, state 2 waits for the UI: space runs one
 *  opcode, '<' runs one and leaves, anything else stops stepping.
 *  The dump shows the instruction pointer, sixteen bytes of code, the
 *  global data, then one line per object with its state letter:
 *
 *      r queued   w triggered   s done   h calling   > current
 */
void Monitor(void)
{
  static int   SavedBudget;
  unsigned int i;
  unsigned int Length;
  unsigned short Id;
  unsigned char  State;
  char           Letter;
  int            Offset;

  if (*(unsigned short *)VM(OFF_MONITOR) == 1)
  {
    SavedBudget = *(int *)VM(OFF_BUDGET);

    snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0,
             "\r\n         %d %2d IP=%08lX -> ",
             CurrentProgramId(), *(unsigned short *)VM(OFF_OBJ_ID),
             (unsigned long)*(int *)VM(OFF_IP));

    VmPrint((char *)VM(OFF_ERROR_TEXT));

    Length = 0x10;

    for (i = 0; i < Length; i++)
    {
      snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0, "%02X ",
               *(unsigned char *)(*(int *)VM(OFF_IP) + i));

      VmPrint((char *)VM(OFF_ERROR_TEXT));

      if (((i & 3) == 3) && ((i & 0xF) != 0xF))
      {
        VmPrint(" ");
      }

      if (((i & 0xF) == 0xF) && (i < (Length - 1)))
      {
        VmPrint("\r\n");
      }
    }

    VmPrint("\r\n");

    snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0, "              GV=%08lX -> ",
             (unsigned long)*(int *)VM(OFF_GLOBAL_DATA));

    VmPrint((char *)VM(OFF_ERROR_TEXT));

    Length = *(unsigned int *)(*(int *)VM(OFF_PROG_CODE) + 0xC);

    for (i = 0; i < Length; i++)
    {
      snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0, "%02X ",
               *(unsigned char *)(*(int *)VM(OFF_GLOBAL_DATA) + i));

      VmPrint((char *)VM(OFF_ERROR_TEXT));

      if (((i & 3) == 3) && ((i & 0xF) != 0xF))
      {
        VmPrint(" ");
      }

      if (((i & 0xF) == 0xF) && (i < (Length - 1)))
      {
        VmPrint("\r\n                             ");
      }
    }

    VmPrint("\r\n");

    for (Id = 1; Id <= *(unsigned short *)VM(OFF_OBJ_COUNT); Id++)
    {
      State = ((OBJECT **)VM(OFF_OBJ_DESC))[Id]->State;

      switch (State)
      {
        case WAITING:  Letter = 'w'; break;
        case RUNNING:     Letter = 'r'; break;
        case STOPPED:       Letter = 's'; break;
        case HALTED:    Letter = 'h'; break;
        default:                Letter = '?'; break;
      }

      if (Id == *(unsigned short *)VM(OFF_OBJ_ID))
      {
        Letter = '>';
      }

      {
        OBJECT_CODE *Entry = (OBJECT_CODE *)((unsigned char *)VM(OFF_OBJ_TABLE) +
                                             Id * sizeof(OBJECT_CODE));
        unsigned char *Local = ((OBJECT **)VM(OFF_OBJ_DESC))[Id]->Data;

        if (Entry->Parent == 0)
        {
          Length = (unsigned int)Entry->Size;
        }
        else
        {
          Length = (unsigned int)((OBJECT_CODE *)((unsigned char *)
                                                   VM(OFF_OBJ_TABLE) +
                                                   Entry->Parent *
                                                   sizeof(OBJECT_CODE)))->Size;
        }

        snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0,
                 "         %c %2d LV=%08lX -> ", Letter, Id,
                 (unsigned long)Local);

        VmPrint((char *)VM(OFF_ERROR_TEXT));

        for (i = 0; i < Length; i++)
        {
          snprintf((char *)VM(OFF_ERROR_TEXT), 0xA0, "%02X ", Local[i]);
          VmPrint((char *)VM(OFF_ERROR_TEXT));

          if (((i & 3) == 3) && ((i & 0xF) != 0xF))
          {
            VmPrint(" ");
          }

          if (((i & 0xF) == 0xF) && (i < (Length - 1)))
          {
            VmPrint("\r\n                             ");
          }
        }

        VmPrint("\r\n");
      }
    }

    VmPrint("\r\n");

    Offset = *(int *)VM(OFF_IP) - *(int *)VM(OFF_PROG_CODE);

    cValidateDisassemble(CurrentProgramId(), *(int *)VM(OFF_PROG_CODE),
                         (int)PROG_VARS(CurrentProgramId()));

    (*(unsigned short *)VM(OFF_MONITOR))++;

    cUiEscape();
  }

  if (*(unsigned short *)VM(OFF_MONITOR) == 2)
  {
    char  Key = cUiEscape();

    if (Key == ' ')
    {
      *(int *)VM(OFF_BUDGET) = SavedBudget - 1;

      {
        unsigned char  OpCode = *(unsigned char *)VM(OFF_IP);

        (*(int *)VM(OFF_IP))++;

        PrimDispatchTabel[OpCode]();
      }

      (*(unsigned short *)VM(OFF_MONITOR))--;
    }
    else if (Key == '<')
    {
      *(int *)VM(OFF_BUDGET) = SavedBudget - 1;

      {
        unsigned char  OpCode = *(unsigned char *)VM(OFF_IP);

        (*(int *)VM(OFF_IP))++;

        PrimDispatchTabel[OpCode]();
      }

      *(unsigned short *)VM(OFF_MONITOR) = 0;
    }
    else
    {
      *(int *)VM(OFF_BUDGET) = 0;
    }
  }

  (void)Offset;
}


/* ------------------------------------------------------------------ */
/*  The STRINGS bytecode family                                        */
/* ------------------------------------------------------------------ */

/*  Every string operation that produces a string writes it into a
 *  handle: when the destination operand was a handle, its number is in
 *  VM_HANDLE and the buffer is resized to fit before being written.
 *
 *  The numeric conversions follow the C library's printf rules, which
 *  is what makes the brick's text output match the PC's.
 */
void Strings(void)
{
  unsigned char  SubCode = *(unsigned char *)PrimParPointer();
  char          *Left;
  char          *Right;
  char          *Destination;
  char          *Found;
  char           Buffer[1024];
  float          Value;
  short          Number;
  short          Length;
  int            Integer;
  char           Width;
  char           Precision;
  char           i;
  int            Size;

  switch (SubCode)
  {
    /*  GET_SIZE: length of a string, as a 16 bit number.  */
    case GET_SIZE:
      Left = (char *)PrimParPointer();

      *(short *)PrimParPointer() = (short)strlen(Left);
      break;

    /*  ADD: concatenation.  */
    case ADD:
      Left        = (char *)PrimParPointer();
      Right       = (char *)PrimParPointer();
      Destination = (char *)PrimParPointer();

      if (VM_HANDLE >= 0)
      {
        Size = (int)(strlen(Left) + strlen(Right) + 1);

        if (Size > 0)
        {
          Destination = (char *)VmMemoryResize(VM_HANDLE, Size);
        }
      }

      if (Destination != NULL)
      {
        sprintf(Destination, "%s%s", Left, Right);
      }
      break;

    /*  COMPARE: 1 when equal, 0 otherwise.  */
    case COMPARE:
      Left  = (char *)PrimParPointer();
      Right = (char *)PrimParPointer();

      *(unsigned char *)PrimParPointer() = (strcmp(Left, Right) == 0) ? 1 : 0;
      break;

    /*  DUPLICATE: copy a string.  */
    case DUPLICATE:
      Left        = (char *)PrimParPointer();
      Destination = (char *)PrimParPointer();

      if (VM_HANDLE >= 0)
      {
        Size = (int)(strlen(Left) + 1);

        if (Size > 0)
        {
          Destination = (char *)VmMemoryResize(VM_HANDLE, Size);
        }
      }

      if (Destination != NULL)
      {
        strcpy(Destination, Left);
      }
      break;

    /*  VALUE_TO_STRING: format a float.
     *
     *  A negative width means "no padding"; a non-zero precision asks
     *  for trailing zeros to be removed, so 1.500 becomes 1.5 and
     *  2.000 becomes 2.  A NaN is drawn as a row of dashes, which is
     *  what the brick shows when a sensor returns nothing.
     */
    case VALUE_TO_STRING:
      Value       = *(float *)PrimParPointer();
      Width       = *(char *)PrimParPointer();
      Precision   = *(char *)PrimParPointer();
      Destination = (char *)PrimParPointer();

      if (VM_HANDLE >= 0)
      {
        Size = (Width < 0 ? -Width : Width) + 2;

        if (Size > 0)
        {
          Destination = (char *)VmMemoryResize(VM_HANDLE, Size);
        }
      }

      if (Destination == NULL)
      {
        break;
      }

      if (!(Value != Value))                    /*  NaN test  */
      {
        if (Width < 0)
        {
          Width = (char)-Width;

          snprintf(Destination, (int)Width + 1, "%.*f", (int)Precision,
                   (double)Value);
        }
        else
        {
          snprintf(Destination, (int)Width + 1, "%*.*f", (int)Width,
                   (int)Precision, (double)Value);
        }

        if (Precision != 0)
        {
          i = (char)strlen(Destination);

          while ((i != 0) && (Destination[i] == '0'))
          {
            Destination[i] = 0;
            i--;
          }

          if (Destination[i] == '.')
          {
            Destination[i] = 0;
          }
        }
      }
      else
      {
        if (Width < 0)
        {
          for (i = 0; (i < 4) && (i < -Width); i++)
          {
            Destination[i] = '-';
          }

          for (; i < -Width; i++)
          {
            Destination[i] = ' ';
          }
        }
        else
        {
          for (i = 0; i < (Width - 4); i++)
          {
            Destination[i] = ' ';
          }

          for (; i < Width; i++)
          {
            Destination[i] = '-';
          }
        }

        Destination[i] = 0;
      }
      break;

    /*  STRING_TO_VALUE: parse a float, accepting a comma as the decimal
     *  separator because the UI writes numbers that way in some
     *  locales.
     */
    case STRING_TO_VALUE:
      Left = (char *)PrimParPointer();

      for (Length = 0; Left[Length] != 0; Length++)
      {
        if (Left[Length] == ',')
        {
          Left[Length] = '.';
        }
      }

      sscanf(Left, "%f", &Value);

      *(float *)PrimParPointer() = Value;
      break;

    /*  STRIP: remove every space.  */
    case STRIP:
      Left        = (char *)PrimParPointer();
      Destination = (char *)PrimParPointer();

      if (VM_HANDLE >= 0)
      {
        Size = (int)(strlen(Left) + 1);

        if (Size > 0)
        {
          Destination = (char *)VmMemoryResize(VM_HANDLE, Size);
        }
      }

      if (Destination != NULL)
      {
        for (; *Left != 0; Left++)
        {
          if (*Left != ' ')
          {
            *Destination++ = *Left;
          }
        }

        *Destination = *Left;
      }
      break;

    /*  NUMBER_TO_STRING: format an integer with leading zeros.  */
    case NUMBER_TO_STRING:
      Number      = *(short *)PrimParPointer();
      Width       = *(char *)PrimParPointer();
      Destination = (char *)PrimParPointer();

      if ((VM_HANDLE >= 0) && ((Size = (int)Width + 2) > 0))
      {
        Destination = (char *)VmMemoryResize(VM_HANDLE, Size);
      }

      if (Destination != NULL)
      {
        snprintf(Destination, (int)Width + 1, "%0*d", (int)Width, (int)Number);
      }
      break;

    /*  SUB: everything after the first occurrence of <Right>.  */
    case SUB:
      Left        = (char *)PrimParPointer();
      Right       = (char *)PrimParPointer();
      Destination = (char *)PrimParPointer();

      Length = (short)strlen(Right);

      if (VM_HANDLE >= 0)
      {
        Size = (int)(strlen(Left) + 1);

        if (Size > 0)
        {
          Destination = (char *)VmMemoryResize(VM_HANDLE, Size);
        }
      }

      if (Destination != NULL)
      {
        Found = strstr(Left, Right);

        snprintf(Buffer, 0x400, "%s", Found);
        strcpy(Destination, Buffer + Length);
      }
      break;

    /*  VALUE_FORMATTED: printf with one float argument.  */
    case VALUE_FORMATTED:
      Value       = *(float *)PrimParPointer();
      Left        = (char *)PrimParPointer();    /* the format string */
      Width       = *(char *)PrimParPointer();
      Destination = (char *)PrimParPointer();

      snprintf(Buffer, 0x400, Left, (double)Value);

      if (VM_HANDLE >= 0)
      {
        Size = (int)(strlen(Buffer) + 1);

        if (Size > 0)
        {
          Destination = (char *)VmMemoryResize(VM_HANDLE, Size);
        }

        Width = (char)Size;
      }

      if (Destination != NULL)
      {
        snprintf(Destination, (int)Width, "%s", Buffer);
      }
      break;

    /*  NUMBER_FORMATTED: printf with one integer argument.  */
    case NUMBER_FORMATTED:
      Integer     = *(int *)PrimParPointer();
      Left        = (char *)PrimParPointer();    /* the format string */
      Width       = *(char *)PrimParPointer();
      Destination = (char *)PrimParPointer();

      snprintf(Buffer, 0x400, Left, Integer);

      if (VM_HANDLE >= 0)
      {
        Size = (int)(strlen(Buffer) + 1);

        if (Size > 0)
        {
          Destination = (char *)VmMemoryResize(VM_HANDLE, Size);
        }

        Width = (char)Size;
      }

      if (Destination != NULL)
      {
        snprintf(Destination, (int)Width, "%s", Buffer);
      }
      break;

    default:
      break;
  }
}


/*  Check for the SD card and keep its free space up to date.
 *
 *  Runs at most every 500 ms unless <Force> is set.  When the card
 *  appears, ../prjs/SD_Card is symlinked to it so the browser can show
 *  it as a folder; when it disappears the link is removed.  *Changed is
 *  set when the link was created or removed.
 *
 *  Sizes are in bytes, computed the same way the file browser expects.
 */
char CheckSdcard(unsigned char *Changed, unsigned int *Total,
                unsigned int *Free, char Force)
{
  struct statvfs  Info;
  char            Command[250];
  unsigned int    Elapsed;
  int             Mounted;

  *Changed = 0;
  *Total   = 0;
  *Free    = 0;

  Elapsed = *(unsigned int *)VM(OFF_TIME_NOW) -
            *(unsigned int *)VM(0x0720);

  if ((Elapsed > 499) || (*(unsigned int *)VM(0x0720) == 0) || (Force != 0))
  {
    *(unsigned int *)VM(0x0720) += Elapsed;

    Mounted = cMemoryGetMediaName("m");

    if (Mounted == 0)
    {
      if (VMInstance[0x0724] == 0)
      {
        VMInstance[0x0724] = 1;

        snprintf(Command, 0xFA, "ln -s /media/card %s &> /dev/null",
                 "../prjs/SD_Card");
        system(Command);
        sync();

        *Changed = 1;
      }

      snprintf(Command, 0xFA, "/media/card");
      statvfs(Command, &Info);

      *(int *)VM(0x0718) = (int)(((float)Info.f_blocks + 1023.0f) / 1024.0f *
                                 (float)Info.f_bsize);
      *(int *)VM(0x071C) = (int)(((float)Info.f_bavail + 1023.0f) / 1024.0f *
                                 (float)Info.f_bsize);
    }
    else
    {
      if (VMInstance[0x0724] == 1)
      {
        VMInstance[0x0724] = 0;

        snprintf(Command, 0xFA, "rm -r %s &> /dev/null", "../prjs/SD_Card");
        system(Command);

        *Changed = 1;
      }

      *(int *)VM(0x0718) = 0;
      *(int *)VM(0x071C) = 0;
    }
  }

  *Total = *(unsigned int *)VM(0x0718);
  *Free  = *(unsigned int *)VM(0x071C);

  return (int)VMInstance[0x0724];
}


/*  The hardware test interface, reached through /dev/lms_tst_pin and
 *  /dev/lms_tst_uart.  It is what the "Test" menu on the brick and the
 *  PC test tool drive; normal programs never touch it.
 *
 *  Two module globals it uses are not in the decompiled dump because
 *  Ghidra folded their addresses into GOT constants: the ADC value
 *  table filled by the pin driver, and the descriptor of the
 *  accumulator switch.  They are declared here with the sizes the code
 *  indexes.
 */
short  AdcValue[16];                        /* [sym, addr unresolved] */
int    AccuSwitchFd = -1;                   /* [sym, addr unresolved] */

/*  One ioctl argument block for the pin driver.  The decompiler shows
 *  the pin byte followed by the data bytes, so the struct is packed.
 */
typedef struct
{
  unsigned char  Pin;
  unsigned char  Data[64];
} TST_PIN_BLOCK;

/*  One ioctl argument block for the UART driver: a 32 bit parameter
 *  followed by the data bytes.
 */
typedef struct
{
  int            Value;
  unsigned char  Data[64];
} TST_UART_BLOCK;

/*  TST: the hardware test opcodes.
 *
 *      0x0C read pins      0x0D write pins   0x0E read ADC
 *      0x0F write UART     0x10 read UART    0x11 enable UART
 *      0x12 disable UART   0x13 accu switch  0x14 boot mode 2
 *      0x15 poll mode 2    0x16 close mode 2 0x17 RAM check
 *
 *  Every call first re-arms the interface for ten seconds; if it cannot
 *  be opened the program is stopped with an error instead of silently
 *  doing nothing.
 */
void Tst(void)
{
  unsigned char    SubCode = *(unsigned char *)PrimParPointer();
  TST_PIN_BLOCK    Pins;
  TST_UART_BLOCK   Uart;
  unsigned char   *Buffer;
  char             Pin;
  char             Count;
  char             Device;
  char             i;
  char             Result;
  short            Value;
  int              File;
  int              Status;
  unsigned char    Bytes[2];

  if (SubCode == 10)
  {
    TstOpen(10000);
  }
  else if (*(unsigned short *)VM(OFF_TEST_TIME) == 0)
  {
    ProgramEnd(CurrentProgramId());

    PROG_ERROR(CurrentProgramId()) = 2;

    SetDispatchStatus(0x800);
  }
  else
  {
    TstOpen(10000);

    switch (SubCode)
    {
      /*  Read pins: pin number, byte count, destination.  */
      case 0x0C:
        Pin    = *(char *)PrimParPointer();
        Count  = *(char *)PrimParPointer();
        Buffer = (unsigned char *)PrimParPointer();

        Pins.Pin = (unsigned char)Pin;

        File = open("/dev/lms_tst_pin", O_RDWR);

        if (File >= 0)
        {
          ioctl(File, 0xC00B7403, &Pins);
          close(File);

          for (i = 0; i < Count; i++)
          {
            Buffer[i] = Pins.Data[i];
          }
        }
        break;

      /*  Write pins: pin number, byte count, source.  */
      case 0x0D:
        Pin    = *(char *)PrimParPointer();
        Count  = *(char *)PrimParPointer();
        Buffer = (unsigned char *)PrimParPointer();

        for (i = 0; i < Count; i++)
        {
          Pins.Data[i] = Buffer[i];
        }

        Pins.Pin = (unsigned char)Pin;

        File = open("/dev/lms_tst_pin", O_RDWR);

        if (File > 2)
        {
          ioctl(File, 0xC00B7404, &Pins);
          close(File);
        }
        break;

      /*  Read one ADC channel.  Channels 0..3, 4..7, 8..11 and 12..15
       *  are the four input banks; the table is filled by the pin
       *  driver.
       */
      case 0x0E:
        Pin = *(char *)PrimParPointer();

        Value = 0x8000;

        if ((Pin >= 0) && (Pin < 16))
        {
          Value = AdcValue[(int)Pin];
        }

        *(short *)PrimParPointer() = Value;
        break;

      /*  Write to the test UART: device, byte count, source.  */
      case 0x0F:
        Device = *(char *)PrimParPointer();
        Count  = *(char *)PrimParPointer();
        Buffer = (unsigned char *)PrimParPointer();

        if (Device < 4)
        {
          for (i = 0; (i < Count) && (i < 64); i++)
          {
            Uart.Data[i] = Buffer[i];
          }

          File = open("/dev/lms_tst_uart", O_RDWR);

          if (File > 2)
          {
            ioctl(File, 0xC048740A, &Uart);
            close(File);
          }
        }
        break;

      /*  Read from the test UART: device, byte count, destination.  */
      case 0x10:
        Device = *(char *)PrimParPointer();
        Count  = *(char *)PrimParPointer();
        Buffer = (unsigned char *)PrimParPointer();

        for (i = 0; (i < Count) && (i < 64); i++)
        {
          Uart.Data[i] = 0;
        }

        if (Device < 4)
        {
          File = open("/dev/lms_tst_uart", O_RDWR);

          if (File > 2)
          {
            ioctl(File, 0xC0487409, &Uart);
            close(File);
          }
        }

        for (i = 0; (i < Count) && (i < 64); i++)
        {
          Buffer[i] = Uart.Data[i];
        }
        break;

      /*  Enable the test UART at the given rate.  */
      case 0x11:
        Uart.Value = *(int *)PrimParPointer();

        File = open("/dev/lms_tst_uart", O_RDWR);

        if (File >= 0)
        {
          ioctl(File, 0xC0487407, &Uart);
          close(File);
        }
        break;

      /*  Disable the test UART.  */
      case 0x12:
        File = open("/dev/lms_tst_uart", O_RDWR);

        if (File > 2)
        {
          ioctl(File, 0xC0487408, &Uart);
          close(File);
        }
        break;

      /*  Accumulator switch: "1" means the battery is charging.  */
      case 0x13:
        Result = 0;

        if ((AccuSwitchFd > 2) &&
            (read(AccuSwitchFd, Bytes, 2), Bytes[0] == '1'))
        {
          Result = 1;
        }

        *(unsigned char *)PrimParPointer() = (unsigned char)Result;
        break;

      /*  Second boot stage over I2C.  */
      case 0x14:
        I2cStart();
        break;

      case 0x15:
        *(unsigned char *)PrimParPointer() = I2cGetBootStatus();
        break;

      case 0x16:
        I2cStop();
        break;

      /*  RAM check: the update driver returns two bytes that must be
       *  complementary and start at zero.
       */
      case 0x17:
        File = open("/dev/lms_update", O_RDWR);

        Result = 2;

        read(File, Bytes, 2);
        close(File);

        if (((unsigned char)~Bytes[1] == Bytes[0]) && (Bytes[0] == 0))
        {
          Result = 0;
        }

        *(unsigned char *)PrimParPointer() = (unsigned char)Result;
        break;

      default:
        TstClose();
        break;
    }
  }
}


/* ------------------------------------------------------------------ */
/*  Still only in decompiled/lib/                                      */
/*                                                                     */
/*    mSchedInit                1972   set-up, config files, init      */
/*    mSchedExit                 272   shutdown                        */
/*    ProgramReset              3168   load a program image             */
/*    Strings                   2996   the STRINGS_* opcodes            */
/*    Tst / TstOpen / TstClose  1952                                    */
/*    Monitor                   1616   single-step dump                 */
/*    GetAmountOfRamForImage     428                                    */
/*    Info                       592                                    */
/*    Random                     192                                    */
/*    NoteToFreq / PortCnv*                                             */
/*                                                                     */
/*  Full list: decompiled/libinfo/lms2012.txt                          */



