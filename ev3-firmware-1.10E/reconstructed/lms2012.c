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
 *                   means the program's local data, set means the
 *                   object's local data.  The pointer returned is
 *                   base + nnnn.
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
 *          clear = program data, set = object data.
 *
 *  Two more bits of the prefix are applied afterwards, whatever the
 *  case:
 *
 *      bit 4 - the operand is a handle.  The returned pointer is the
 *              payload of that handle, resolved through the handle
 *              table (see libc_memory.c), and the handle number is kept
 *              for the caller.
 *
 *      bit 3 - the operand is indirect: the word at the computed address
 *              is itself the value.
 *
 *  ==================================================================
 *
 *  Scope: the instance layout, the parameter decoder, the instruction
 *  pointer and the accessors are transcribed.  The scheduler, the
 *  object/program lifecycle and the big opcode implementations are
 *  declared and called as the original does; their sizes are listed at
 *  the end.
 */

#include  <stdio.h>
#include  <string.h>

#include  "lms2012.h"


/* ------------------------------------------------------------------ */
/*  VM_INSTANCE                                                        */
/* ------------------------------------------------------------------ */

/*  The instance is one flat global.  Only the fields this file touches
 *  are named; the offsets are the ones the code indexes.
 */
unsigned char  VMInstance[0x1A000];          /* [sym] */

#define   VM(off)        (VMInstance + (off))

/*  +0x011A  terminal echo on/off                                      */
#define   OFF_TERMINAL   0x011A
/*  +0x011E  current program id                                       */
#define   OFF_PROG_ID    0x011E
/*  +0x0698  current object id                                        */
#define   OFF_OBJ_ID     0x0698
/*  +0x06E0  scratch operand slot                                     */
#define   OFF_SCRATCH    0x06E0
/*  +0x0688  object code base                                         */
#define   OFF_OBJ_CODE   0x0688
/*  +0x068C  object data base                                         */
#define   OFF_OBJ_DATA   0x068C
/*  +0x0690  program data base                                        */
#define   OFF_PROG_DATA  0x0690
/*  +0x0694  program code base                                        */
#define   OFF_PROG_CODE  0x0694
/*  +0x0698  instruction pointer                                      */
#define   OFF_IP         0x0698
/*  +0x06E4  handle number of the last operand                        */
#define   OFF_HANDLE     0x06E4
/*  +0x06E8  value of the last operand                                */
#define   OFF_VALUE      0x06E8
/*  +0x06EC  dispatch status                                          */
#define   OFF_DISPATCH   0x06EC
/*  +0x06F0  dispatch wait counter                                    */
#define   OFF_WAIT       0x06F0

#define   PROG_STRIDE    0x114
#define   OBJ_STRIDE     0x45 * 4

/*  Per-program fields.  */
#define   PROG_START(i)  (*(int  *)(VMInstance + (i) * PROG_STRIDE + 0x12C))
#define   PROG_DATA(i)   (*(void **)(VMInstance + (i) * PROG_STRIDE + 0x130))
#define   PROG_OBJS(i)   (*(int  *)(VMInstance + (i) * PROG_STRIDE + 0x17C))


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

int   cTimerGetuS(void);
int   cTimerGetmS(void);
int   cMemoryResize(unsigned short Pool, short Handle, int Count);
int   cMemoryArraryPointer(unsigned short Pool, short Handle, void **Pointer);
int   cMemoryGetUsage(int *Total, int *Free, char Force);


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


/*  Offset of the current instruction inside the object's code.  */
int CurrentObjectIp(void)
{
  return *(int *)VM(OFF_IP) - *(int *)VM(OFF_OBJ_CODE);
}


/*  Set the status the scheduler reads after every opcode.  0x100 means
 *  "continue", anything else also clears the wait counter.
 */
void SetDispatchStatus(int Status)
{
  *(int *)VM(OFF_DISPATCH) = Status;

  if (Status != 0x100)
  {
    *(int *)VM(OFF_WAIT) = 0;
  }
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


/* ------------------------------------------------------------------ */
/*  Parameter decoder                                                  */
/* ------------------------------------------------------------------ */

/*  Read one operand.  See the encoding table at the top of the file.
 *
 *  The returned pointer is where the operand lives; the value of a
 *  constant operand is also left in VM_VALUE so callers that only need
 *  the number can ignore the pointer.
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

      *(unsigned int *)VM(OFF_VALUE) = Value;
      *(int *)VM(OFF_IP) = (int)Next;

      return Result;
    }

    /*  Inline offset into the local data.  */
    Value = Prefix & 0x1F;

    if ((Prefix & 0x20) == 0)
    {
      Result = (unsigned short *)(*(int *)VM(OFF_PROG_DATA) + Value);
    }
    else
    {
      Result = (unsigned short *)(*(int *)VM(OFF_OBJ_DATA) + Value);
    }

    *(unsigned int *)VM(OFF_VALUE) = Value;
    *(int *)VM(OFF_IP) = (int)Next;

    return Result;
  }

  /*  Operand with a payload.  */
  if ((Prefix & 0x40) == 0)
  {
    if ((Prefix & 0x20) == 0)
    {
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

      *(unsigned int *)VM(OFF_VALUE) = Value;
      *(int *)VM(OFF_IP) = (int)Next;
      Result = (unsigned short *)VM(OFF_SCRATCH);
    }
    else
    {
      /*  Small constant used as an index into the program's variables. */
      Value = *Next;
      Next  = Ip + 2;

      *(unsigned int *)VM(OFF_VALUE) = Value;

      if ((Value != 0) && (Value < 0x20))
      {
        /*  The slot offset is stored in the program's variable table,
         *  and what PrimParPointer hands back is that offset expressed
         *  *relative to the instruction pointer*.  That is what makes a
         *  compiled program image relocatable: nothing in it holds an
         *  absolute address.
         */
        unsigned short  Program = CurrentProgramId();

        *(unsigned int *)VM(OFF_VALUE) =
            *(int *)(VMInstance + (Program * 0x45 + Value + 0x5E) * 4 + 4) +
            (PROG_DATA(Program) - (int)Next);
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

    *(unsigned int *)VM(OFF_VALUE) = Value;
    *(int *)VM(OFF_IP) = (int)Next;

    if ((Prefix & 0x20) == 0)
    {
      Result = (unsigned short *)(*(int *)VM(OFF_PROG_DATA) + Value);
    }
    else
    {
      Result = (unsigned short *)(*(int *)VM(OFF_OBJ_DATA) + Value);
    }
  }

  /*  Indirect: the word at the address is the value.  */
  if ((Prefix & 0x10) == 0)
  {
    if ((Prefix & 0x08) != 0)
    {
      Result = *(unsigned short **)Result;
      *(unsigned int *)VM(OFF_VALUE) = (unsigned int)Result;
    }
  }
  else
  {
    /*  Handle: resolve the payload through the handle table.  */
    unsigned short  Handle = *(unsigned short *)Result;

    *(unsigned short *)VM(OFF_HANDLE) = Handle;

    cMemoryArraryPointer(CurrentProgramId(), (short)Handle, (void **)&Result);
  }

  return Result;
}


/*  Skip one operand without reading it.  */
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
            while (*(char *)Next != 0)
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
/*  Error log                                                          */
/* ------------------------------------------------------------------ */

/*  Record an error number.  The log keeps the first occurrence of each
 *  number and a running count, and the UI polls it.
 */
void LogErrorNumber(int Number)
{
  unsigned char *Slot;

  if ((Number < 0) || (Number > 0xFF))
  {
    return;
  }

  Slot = VM(0x8000) + Number * 8;

  Slot[0] = 1;
  *(unsigned int *)(Slot + 4) += 1;

  *(unsigned int *)VM(0x7FFC) += 1;
}


char LogErrorNumberExists(int Number)
{
  if ((Number < 0) || (Number > 0xFF))
  {
    return 0;
  }

  return (char)(*(unsigned char *)(VM(0x8000) + Number * 8) != 0);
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
  int   Result = 0;

  for (; *Text != 0; Text++)
  {
    Result |= ValidateChar(Text, (unsigned char)Mode);
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Not transcribed                                                    */
/*                                                                     */
/*  Declared and called exactly as the original does, but still only in */
/*  decompiled/lib/.  Sizes from the symbol table:                     */
/*                                                                     */
/*    ProgramReset              3168   load a program image             */
/*    Strings                   2996   the STRINGS_* opcodes            */
/*    mSchedInit                1972   the scheduler                    */
/*    Tst                       1952   the test interface               */
/*    Monitor                   1616                                   */
/*    ProgramInfo               1340                                   */
/*    mSchedCtrl                1376                                   */
/*    CopyLocalsToPars           948   call/return parameter copy      */
/*    CopyParsToLocals           900                                   */
/*    BreakSet                   896                                   */
/*    CheckSdcard                780                                   */
/*    Probe                      740                                   */
/*    ProgramEnd                 696                                   */
/*    ExecuteByteCode            692   the opcode dispatch             */
/*    MemoryRead / MemoryWrite  628 / 608                              */
/*    cMemoryFileName           2000   (in libc_memory)                */
/*    ObjectCall / ObjectReturn 440 / 428                              */
/*    ObjectExec / ObjectInit   364 / 300                              */
/*    ProgramStart / ProgramExit 316 / 316                             */
/*    ProgramInit / ProgramExec 300 / 312                              */
/*    ObjectEnd                  260                                   */
/*    ObjectEnQueue              240                                   */
/*    ObjectTrig                 208                                   */
/*    ObjectReset                172                                   */
/*    ProgramStatusChange        156                                   */
/*    ObjectDeQueue              140                                   */
/*    ProgramStop                132                                   */
/*    Error / Do / Info / Random / NoteToFreq / PortCnv*               */
/*    TstOpen / TstClose / BreakPoint / DefLabel                       */
/*    main                       140                                   */
/*                                                                     */
/*  Full list: decompiled/libinfo/lms2012.txt                          */
 */
