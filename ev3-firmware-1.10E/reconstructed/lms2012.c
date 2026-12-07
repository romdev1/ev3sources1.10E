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
 */

#include  <stdio.h>
#include  <string.h>
#include  <unistd.h>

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
/*  Scheduler flags.                                                   */
#define   OFF_TEST_MODE  0x06C2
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

/*  Per-program fields.  The block is 0x114 bytes per slot.            */
#define   PROG_INSTR(i)  (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x120))
#define   PROG_DURATION(i)(*(int *)(VMInstance + (i) * PROG_STRIDE + 0x124))
#define   PROG_START_MS(i)(*(int *)(VMInstance + (i) * PROG_STRIDE + 0x128))
#define   PROG_START(i)  (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x12C))
#define   PROG_CODE(i)   (*(void **)(VMInstance + (i) * PROG_STRIDE + 0x130))
#define   PROG_OBJDATA(i)(*(void **)(VMInstance + (i) * PROG_STRIDE + 0x138))
#define   PROG_OBJTAB(i) (*(void **)(VMInstance + (i) * PROG_STRIDE + 0x13C))
#define   PROG_OBJDESC(i)(*(void **)(VMInstance + (i) * PROG_STRIDE + 0x140))
#define   PROG_IP(i)     (*(void **)(VMInstance + (i) * PROG_STRIDE + 0x144))
#define   PROG_DATA(i)   (*(void **)(VMInstance + (i) * PROG_STRIDE + 0x148))
#define   PROG_OBJCNT(i) (*(unsigned short *)(VMInstance + (i) * PROG_STRIDE + 0x14C))
#define   PROG_OBJID(i)  (*(unsigned short *)(VMInstance + (i) * PROG_STRIDE + 0x14E))
#define   PROG_STATUS(i) (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x150))
#define   PROG_CHANGE(i) (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x154))
#define   PROG_ERROR(i)  (*(int *)(VMInstance + (i) * PROG_STRIDE + 0x158))
#define   PROG_PAUSED(i) (*(unsigned short *)(VMInstance + (i) * PROG_STRIDE + 0x1FC))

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

/*  Object states.  */
#define   OBJECT_QUEUED     0x10
#define   OBJECT_TRIGGERED  0x20
#define   OBJECT_DONE       0x40
#define   OBJECT_CALLING    0x80

/*  Program status values.  */
#define   PROGRAM_FREE      0x00
#define   PROGRAM_LOADING   0x10
#define   PROGRAM_READY     0x20
#define   PROGRAM_RUNNING   0x40
#define   PROGRAM_STOPPED   0x80

/*  Object code table entry, 0xC bytes: offset into the image, a word
 *  the original does not use, and the trigger count.
 */
typedef struct
{
  int             Offset;                      /* +0x00               */
  unsigned char   Pad04[2];
  unsigned short  Counter;                     /* +0x06               */
  unsigned char   Pad08[4];                    /* +0x08               */
} OBJECT_CODE;

/*  Per-program variable table: 0x45 entries of four bytes.           */
#define   PROG_VARS(i)   ((int *)(VMInstance + (i) * OBJ_STRIDE + 0x17C))


/*  Two flags live next to the instance, not inside it.               */
unsigned char  UiNeedsUpdate;                /* [sym: DAT_00023b8a]  */
unsigned char  DebugFlags;                   /* [sym: DAT_00023b53]  */


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

int   cTimerGetuS(void);
int   cTimerGetmS(void);
int   cMemoryResize(unsigned short Pool, short Handle, int Count);
int   cMemoryArraryPointer(unsigned short Pool, short Handle, void **Pointer);
int   cMemoryGetUsage(int *Total, int *Free, char Force);
int   cMemoryClose(unsigned short Pool);
int   ProgramReset(unsigned short Program, void *Image, int Length,
                   unsigned char Mode);
void  ProgramEnd(unsigned short Program);
void  LogErrorNumber(int Number);
void  CopyParsToLocals(unsigned short Object);
void  CopyLocalsToPars(unsigned short Object);
void  cComUpdate(void);
void  cInputUpdate(unsigned short Delta);
void  cSoundUpdate(void);
void  cUiUpdate(unsigned short Delta);
void  cUiAlive(void);
void  cSoundClose(void);
void  cComClose(void);
void  cInputClose(void);
void  cOutputClose(void);
void  cUiClose(void);
int   mSchedInit(int ArgC, char **ArgV);
int   mSchedCtrl(char *Restart);
int   mSchedExit(void);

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
  UiNeedsUpdate = 1;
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

    Object->State   = OBJECT_QUEUED;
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
    Object->State = OBJECT_DONE;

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

  Object->State = OBJECT_TRIGGERED;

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

  if (((OBJECT **)VM(OFF_OBJ_DESC))[Id]->State != OBJECT_DONE)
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

  if (Callee->State == OBJECT_DONE)
  {
    PrimParPointer();

    ObjectReset(Id);

    Callee->Counter = *(unsigned short *)VM(OFF_OBJ_ID);

    CopyParsToLocals(Id);

    Caller = ((OBJECT **)VM(OFF_OBJ_DESC))[*(unsigned short *)VM(OFF_OBJ_ID)];
    Caller->Code  = (unsigned char *)VM(OFF_IP);
    Caller->State = OBJECT_CALLING;

    *(unsigned short *)VM(OFF_OBJ_ID) = Id;

    Callee->State = OBJECT_QUEUED;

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
  Current->State = OBJECT_DONE;

  if (Current->ReturnDispatch != 0)
  {
    Current->ReturnDispatch = 0;

    SetDispatchStatus(0x200);
  }

  *(unsigned short *)VM(OFF_OBJ_ID) = CallerId;

  Caller->State = OBJECT_QUEUED;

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
  Object->State = OBJECT_DONE;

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
      (((OBJECT **)VM(OFF_OBJ_DESC))[Id]->State == OBJECT_QUEUED))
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
      (PROG_STATUS(CurrentProgramId()) != PROGRAM_RUNNING))
  {
    Object = ((OBJECT **)VM(OFF_OBJ_DESC))[Id];

    if (Object->State == OBJECT_QUEUED)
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

  if ((CurrentProgramId() == 0) && (PROG_STATUS(0) != PROGRAM_RUNNING))
  {
    if ((Max > 2) && (PROG_STATUS(3) != PROGRAM_RUNNING))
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
    while ((Result == 0) && (Table[*Id]->State != OBJECT_QUEUED));
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Program lifecycle                                                  */
/* ------------------------------------------------------------------ */

/*  Load the running program's fields from its record.  */
void ProgramInit(void)
{
  unsigned short  Id = CurrentProgramId();
  unsigned char  *Record;

  if ((Id < 5) &&
      ((PROG_STATUS(Id) == PROGRAM_LOADING) ||
       (PROG_STATUS(Id) == PROGRAM_READY)))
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

    *(unsigned short *)VM(OFF_TEST_MODE) = PROG_PAUSED(Id);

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

    PROG_PAUSED(Id) = *(unsigned short *)VM(OFF_TEST_MODE);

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
    if (PROG_STATUS(i) != PROGRAM_RUNNING)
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
    while (PROG_STATUS(*Id) == PROGRAM_RUNNING);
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
  if (PROG_STATUS(Program) != PROGRAM_RUNNING)
  {
    PROG_DURATION(Program) = cTimerGetuS() - PROG_START(Program);
    PROG_OBJCNT(Program)   = 0;
    PROG_STATUS(Program)   = PROGRAM_RUNNING;
    PROG_CHANGE(Program)   = PROGRAM_RUNNING;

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

  if (PROG_STATUS(Program) == PROGRAM_RUNNING)
  {
    short  Current = CurrentProgramId();

    if ((Current == 2) || (Current == 3))
    {
      if ((PROG_STATUS(2) == PROGRAM_RUNNING) &&
          (PROG_STATUS(3) == PROGRAM_RUNNING))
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

  if (ProgramStatus((unsigned short)Program) != PROGRAM_RUNNING)
  {
    ProgramEnd(Program);
  }

  if ((ProgramStatus((unsigned short)Program) == PROGRAM_RUNNING) &&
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

  DebugFlags &= ~0x08;

  *(int *)VM(OFF_GLOBAL_DATA) = Data;
  *(int *)VM(OFF_IP)          = Ip;
  *(int *)VM(OFF_LOCAL_DATA)  = Local;

  Result = *(int *)VM(OFF_DISPATCH);

  while ((*(char *)VM(OFF_IP) != '\n') && ((DebugFlags & 0x08) == 0))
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

  DebugFlags &= ~0x08;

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
/*  Still only in decompiled/lib/                                      */
/*                                                                     */
/*    mSchedInit                1972   the scheduler                    */
/*    mSchedCtrl                1376                                    */
/*    mSchedExit                 288                                    */
/*    ProgramReset              3168   load a program image             */
/*    ProgramInfo               1340                                    */
/*    Strings                   2996   the STRINGS_* opcodes            */
/*    Tst / TstOpen / TstClose  1952                                    */
/*    Monitor                   1616                                    */
/*    CopyLocalsToPars           948   call/return parameter copy      */
/*    CopyParsToLocals           900                                    */
/*    BreakSet                   896                                    */
/*    CheckSdcard                780                                    */
/*    Probe                      740                                    */
/*    ProgramEnd                 696   (see the helper above)           */
/*    MemoryRead / MemoryWrite   628 / 608                              */
/*    ObjectCall / ObjectReturn 440 / 428  (above)                      */
/*    GetAmountOfRamForImage     428                                    */
/*    Info                       640                                    */
/*    BreakPoint                 536                                    */
/*    Random                     192                                    */
/*    NoteToFreq / PortCnv*                                             */
/*                                                                     */
/*  Full list: decompiled/libinfo/lms2012.txt                          */
 */


