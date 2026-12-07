"""Generate the bytecode handler sources from their regularity.

The branch, compare and move opcode handlers are 28/28/25 near-identical
functions: fetch parameters, compare or convert, store the result.  This
script emits them with the exact parameter order the original uses, so
the output is an explicit function per opcode - not a table.
"""
import io
import os

OUT = "reconstructed"

# ---------------------------------------------------------------------
# c_branch
# ---------------------------------------------------------------------

BRANCH_HEAD = r'''/*
 *  c_branch.c  --  bytecode branch opcodes
 *
 *  Reconstructed from c_branch.o of firmware 1.10E.
 *
 *  Every opcode here reads its operands through PrimParPointer(), which
 *  hands back a pointer into the bytecode's parameter block and moves
 *  the read pointer forward.  When the condition holds the next
 *  parameter is a signed offset and AdjustObjectIp() applies it; when it
 *  does not, PrimParAdvance() skips that offset instead.
 *
 *  The eight-bit, sixteen-bit and thirty-two-bit variants differ only in
 *  the operand width; the F variants compare floats.
 */

#include  "lms2012.h"


/*  Unconditional jump.  */
void cBranchJr(void)
{
  AdjustObjectIp(*(int *)PrimParPointer());
}


/*  Jump when the operand is zero.  */
void cBranchJrFalse(void)
{
  if (*(char *)PrimParPointer() == 0)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}


/*  Jump when the operand is not zero.  */
void cBranchJrTrue(void)
{
  if (*(char *)PrimParPointer() == 0)
  {
    PrimParAdvance();
  }
  else
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
}


/*  Jump when the float is NaN.  */
void cBranchJrNan(void)
{
  float  Value = *(float *)PrimParPointer();

  if (Value != Value)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

'''

BRANCH_TEMPLATE = '''
/*  Jump when {a} {op} {b}.  */
void {name}(void)
{{
  {ctype}  Left  = *({ctype} *)PrimParPointer();
  {ctype}  Right = *({ctype} *)PrimParPointer();

  if ({cond})
  {{
    AdjustObjectIp(*(int *)PrimParPointer());
  }}
  else
  {{
    PrimParAdvance();
  }}
}}
'''

# (suffix, ctype, operand expression for the compare)
BRANCH_OPS = [
    ("Lt8",  "signed char",   "Left < Right"),
    ("Lt16", "short",         "Left < Right"),
    ("Lt32", "int",           "Left < Right"),
    ("LtF",  "float",         "Right > Left"),
    ("Gt8",  "signed char",   "Right < Left"),
    ("Gt16", "short",         "Right < Left"),
    ("Gt32", "int",           "Right < Left"),
    ("GtF",  "float",         "Left < Right"),
    ("Eq8",  "signed char",   "Left == Right"),
    ("Eq16", "short",         "Left == Right"),
    ("Eq32", "int",           "Left == Right"),
    ("EqF",  "float",         "Left == Right"),
    ("NEq8", "signed char",   "Left != Right"),
    ("NEq16", "short",        "Left != Right"),
    ("NEq32", "int",          "Left != Right"),
    ("NEqF", "float",         "Left != Right"),
    ("LtEq8", "signed char",  "Left <= Right"),
    ("LtEq16", "short",       "Left <= Right"),
    ("LtEq32", "int",         "Left <= Right"),
    ("LtEqF", "float",        "Left <= Right"),
    ("GtEq8", "signed char",  "Right <= Left"),
    ("GtEq16", "short",       "Right <= Left"),
    ("GtEq32", "int",         "Right <= Left"),
    ("GtEqF", "float",        "Right <= Left"),
]

BRANCH_NAMES = {
    "Lt8": "left < right (signed 8 bit)",
    "Lt16": "left < right (signed 16 bit)",
    "Lt32": "left < right (signed 32 bit)",
    "LtF": "left < right (float)",
    "Gt8": "left > right (signed 8 bit)",
    "Gt16": "left > right (signed 16 bit)",
    "Gt32": "left > right (signed 32 bit)",
    "GtF": "left > right (float)",
    "Eq8": "left == right (8 bit)",
    "Eq16": "left == right (16 bit)",
    "Eq32": "left == right (32 bit)",
    "EqF": "left == right (float)",
    "NEq8": "left != right (8 bit)",
    "NEq16": "left != right (16 bit)",
    "NEq32": "left != right (32 bit)",
    "NEqF": "left != right (float)",
    "LtEq8": "left <= right (8 bit)",
    "LtEq16": "left <= right (16 bit)",
    "LtEq32": "left <= right (32 bit)",
    "LtEqF": "left <= right (float)",
    "GtEq8": "left >= right (8 bit)",
    "GtEq16": "left >= right (16 bit)",
    "GtEq32": "left >= right (32 bit)",
    "GtEqF": "left >= right (float)",
}


def gen_branch():
    out = [BRANCH_HEAD]
    for suffix, ctype, cond in BRANCH_OPS:
        out.append(BRANCH_TEMPLATE.format(
            name="cBranchJr" + suffix,
            ctype=ctype,
            cond=cond,
            a=BRANCH_NAMES[suffix].split(" ")[0],
            op=BRANCH_NAMES[suffix].split(" ")[1],
            b=" ".join(BRANCH_NAMES[suffix].split(" ")[2:]),
        ))
    out.append("\n/*  The operand order above mirrors the binary: the original\n"
               " *  fetches the left operand first and compares the right one\n"
               " *  against it, which matters for the float variants because\n"
               " *  the compiler emits fcmpgt/fcmplt with the operands swapped.\n"
               " */\n")
    return "".join(out)


# ---------------------------------------------------------------------
# c_compare
# ---------------------------------------------------------------------

COMPARE_HEAD = r'''/*
 *  c_compare.c  --  bytecode comparison opcodes
 *
 *  Reconstructed from c_compare.o of firmware 1.10E.
 *
 *  Each opcode compares two operands and stores 0 or 1 into a third.
 *  The Select variants take a condition first and copy one of two values.
 */

#include  "lms2012.h"


'''

COMPARE_TEMPLATE = '''
/*  {desc}.  */
void {name}(void)
{{
  {ctype}  Left  = *({ctype} *)PrimParPointer();
  {ctype}  Right = *({ctype} *)PrimParPointer();

  if ({cond})
  {{
    *(unsigned char *)PrimParPointer() = 1;
  }}
  else
  {{
    *(unsigned char *)PrimParPointer() = 0;
  }}
}}
'''

SELECT_TEMPLATE = '''
/*  Select: when the condition is zero copy the second value, otherwise
 *  the first.
 */
void {name}(void)
{{
  char    Cond  = *(char *)PrimParPointer();
  {ctype}  True  = *({ctype} *)PrimParPointer();
  {ctype}  False = *({ctype} *)PrimParPointer();

  if (Cond == 0)
  {{
    *({ctype} *)PrimParPointer() = False;
  }}
  else
  {{
    *({ctype} *)PrimParPointer() = True;
  }}
}}
'''


def gen_compare():
    out = [COMPARE_HEAD]
    for suffix, ctype, cond in BRANCH_OPS:
        desc = BRANCH_NAMES[suffix]
        out.append(COMPARE_TEMPLATE.format(
            name="cCompare" + suffix, ctype=ctype, cond=cond, desc=desc))
    for suffix, ctype in (("8", "signed char"), ("16", "short"),
                          ("32", "int"), ("F", "float")):
        out.append(SELECT_TEMPLATE.format(name="cCompareSelect" + suffix,
                                          ctype=ctype))
    return "".join(out)


# ---------------------------------------------------------------------
# c_move
# ---------------------------------------------------------------------

MOVE_HEAD = r'''/*
 *  c_move.c  --  bytecode move and conversion opcodes
 *
 *  Reconstructed from c_move.o of firmware 1.10E.
 *
 *  The move opcodes copy a value between the bytecode's typed slots and
 *  convert on the way.  The float variants scale by 1000: the VM keeps
 *  floats as fixed point in the integer slots, so 8/16/32 -> F divides
 *  by 1000 and F -> 8/16/32 multiplies, with saturation and NaN
 *  handling.
 */

#include  "lms2012.h"

#define   FLOAT_SCALE   1000.0f


/*  Set every byte of a value to zero - the VM's "clear" primitive.  */
void cMoveInitBytes(void)
{
  char          *Ptr = (char *)PrimParPointer();
  unsigned int   i;

  for (i = 0; i < 4; i++)
  {
    Ptr[i] = 0;
  }
}


/*  8 -> 8: plain copy.  */
void cMove8to8(void)
{
  *(char *)PrimParPointer() = *(char *)PrimParPointer();
}


/*  8 -> 16: sign extend.  */
void cMove8to16(void)
{
  char    Value = *(char *)PrimParPointer();

  *(short *)PrimParPointer() = (short)Value;
}


/*  8 -> 32: sign extend.  */
void cMove8to32(void)
{
  char   Value = *(char *)PrimParPointer();

  *(int *)PrimParPointer() = (int)Value;
}


/*  8 -> F: divide by 1000.  */
void cMove8toF(void)
{
  char   Value = *(char *)PrimParPointer();

  *(float *)PrimParPointer() = (float)Value / FLOAT_SCALE;
}


/*  16 -> 8: truncate, saturating.  */
void cMove16to8(void)
{
  short  Value = *(short *)PrimParPointer();
  char   Out;

  if (Value > 127)
  {
    Out = 127;
  }
  else if (Value < -128)
  {
    Out = -128;
  }
  else
  {
    Out = (char)Value;
  }

  *(char *)PrimParPointer() = Out;
}


/*  16 -> 16: plain copy.  */
void cMove16to16(void)
{
  *(short *)PrimParPointer() = *(short *)PrimParPointer();
}


/*  16 -> 32: sign extend.  */
void cMove16to32(void)
{
  short  Value = *(short *)PrimParPointer();

  *(int *)PrimParPointer() = (int)Value;
}


/*  16 -> F: divide by 1000.  */
void cMove16toF(void)
{
  short  Value = *(short *)PrimParPointer();

  *(float *)PrimParPointer() = (float)Value / FLOAT_SCALE;
}


/*  32 -> 8: truncate, saturating.  */
void cMove32to8(void)
{
  int    Value = *(int *)PrimParPointer();
  char   Out;

  if (Value > 127)
  {
    Out = 127;
  }
  else if (Value < -128)
  {
    Out = -128;
  }
  else
  {
    Out = (char)Value;
  }

  *(char *)PrimParPointer() = Out;
}


/*  32 -> 16: truncate, saturating.  */
void cMove32to16(void)
{
  int    Value = *(int *)PrimParPointer();
  short  Out;

  if (Value > 32767)
  {
    Out = 32767;
  }
  else if (Value < -32768)
  {
    Out = -32768;
  }
  else
  {
    Out = (short)Value;
  }

  *(short *)PrimParPointer() = Out;
}


/*  32 -> 32: plain copy.  */
void cMove32to32(void)
{
  *(int *)PrimParPointer() = *(int *)PrimParPointer();
}


/*  32 -> F: divide by 1000.  */
void cMove32toF(void)
{
  int    Value = *(int *)PrimParPointer();

  *(float *)PrimParPointer() = (float)Value / FLOAT_SCALE;
}


/*  F -> 8: multiply by 1000, saturate, NaN becomes 0.  */
void cMoveFto8(void)
{
  float  Value = *(float *)PrimParPointer();
  int    Scaled;
  char   Out;

  if (Value != Value)
  {
    Out = 0;
  }
  else
  {
    Scaled = (int)(Value * FLOAT_SCALE);

    if (Scaled > 127)
    {
      Out = 127;
    }
    else if (Scaled < -128)
    {
      Out = -128;
    }
    else
    {
      Out = (char)Scaled;
    }
  }

  *(char *)PrimParPointer() = Out;
}


/*  F -> 16: multiply by 1000, saturate, NaN becomes 0.  */
void cMoveFto16(void)
{
  float  Value = *(float *)PrimParPointer();
  int    Scaled;
  short  Out;

  if (Value != Value)
  {
    Out = 0;
  }
  else
  {
    Scaled = (int)(Value * FLOAT_SCALE);

    if (Scaled > 32767)
    {
      Out = 32767;
    }
    else if (Scaled < -32768)
    {
      Out = -32768;
    }
    else
    {
      Out = (short)Scaled;
    }
  }

  *(short *)PrimParPointer() = Out;
}


/*  F -> 32: multiply by 1000, NaN becomes 0.  */
void cMoveFto32(void)
{
  float  Value = *(float *)PrimParPointer();
  int    Scaled;

  if (Value != Value)
  {
    Scaled = 0;
  }
  else
  {
    Scaled = (int)(Value * FLOAT_SCALE);
  }

  *(int *)PrimParPointer() = Scaled;
}


/*  F -> F: plain copy.  */
void cMoveFtoF(void)
{
  *(float *)PrimParPointer() = *(float *)PrimParPointer();
}


/*  The four "read" opcodes fetch a value of the given width from a
 *  bytecode handle and store it in a float slot, scaled by 1000.
 */
void cMoveRead8(void)
{
  char   Value = *(char *)PrimParPointer();

  *(float *)PrimParPointer() = (float)Value / FLOAT_SCALE;
}


void cMoveRead16(void)
{
  short  Value = *(short *)PrimParPointer();

  *(float *)PrimParPointer() = (float)Value / FLOAT_SCALE;
}


void cMoveRead32(void)
{
  int    Value = *(int *)PrimParPointer();

  *(float *)PrimParPointer() = (float)Value / FLOAT_SCALE;
}


void cMoveReadF(void)
{
  *(float *)PrimParPointer() = *(float *)PrimParPointer();
}


/*  And the four "write" opcodes go the other way.  */
void cMoveWrite8(void)
{
  float  Value = *(float *)PrimParPointer();

  *(char *)PrimParPointer() = (char)(Value * FLOAT_SCALE);
}


void cMoveWrite16(void)
{
  float  Value = *(float *)PrimParPointer();

  *(short *)PrimParPointer() = (short)(Value * FLOAT_SCALE);
}


void cMoveWrite32(void)
{
  float  Value = *(float *)PrimParPointer();

  *(int *)PrimParPointer() = (int)(Value * FLOAT_SCALE);
}


void cMoveWriteF(void)
{
  *(float *)PrimParPointer() = *(float *)PrimParPointer();
}
'''


# ---------------------------------------------------------------------
# c_timer
# ---------------------------------------------------------------------

TIMER = r'''/*
 *  c_timer.c  --  bytecode timer opcodes
 *
 *  Reconstructed from c_timer.o of firmware 1.10E.
 *
 *  The VM keeps a millisecond clock and a microsecond clock.  TIMER_WAIT
 *  stores "now + interval", TIMER_READY blocks until that deadline, and
 *  TIMER_READ returns the time since the program started.
 */

#include  <sys/time.h>

#include  "lms2012.h"


/*  Milliseconds since the epoch.  */
long cTimerGetmS(void)
{
  struct timeval  Now;

  gettimeofday(&Now, NULL);

  return (long)Now.tv_sec * 1000 + (long)Now.tv_usec / 1000;
}


/*  Microseconds since the epoch.  */
int cTimerGetuS(void)
{
  struct timeval  Now;

  gettimeofday(&Now, NULL);

  return (int)(Now.tv_sec * 1000000 + Now.tv_usec);
}


/*  TIMER_WAIT: remember the deadline.  */
void cTimerWait(void)
{
  int  Interval = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = (int)cTimerGetmS() + Interval;
}


/*  TIMER_READY: block until the deadline has passed.  */
void cTimerReady(void)
{
  unsigned int  Status = 0x1000;
  int           Ip     = GetObjectIp();
  unsigned int  Deadline = *(unsigned int *)PrimParPointer();
  unsigned int  Now      = (unsigned int)cTimerGetmS();

  if (Deadline <= Now)
  {
    Status = 0x100;
  }

  if (Status == 0x1000)
  {
    SetObjectIp(Ip - 1);
  }

  SetDispatchStatus(Status);
}


/*  TIMER_READ: milliseconds since the program started.  */
void cTimerRead(void)
{
  int  *Dst  = (int *)PrimParPointer();
  int   Now  = (int)cTimerGetmS();
  int   Prog = CurrentProgramId();

  *Dst = Now - *(int *)(Prog * 0x114 + 0x11130);
}


/*  TIMER_READ_US: the raw microsecond clock.  */
void cTimerReaduS(void)
{
  *(int *)PrimParPointer() = cTimerGetuS();
}
'''


def main():
    os.makedirs(OUT, exist_ok=True)
    for name, text in (("c_branch", gen_branch()),
                       ("c_compare", gen_compare()),
                       ("c_move", MOVE_HEAD),
                       ("c_timer", TIMER)):
        path = os.path.join(OUT, name + ".c")
        io.open(path, "w", encoding="utf8", newline="").write(text)
        print("%-14s %5d lines" % (name + ".c", text.count("\n")))


if __name__ == "__main__":
    main()
