/*
 *  c_math.c  --  bytecode arithmetic opcodes
 *
 *  Reconstructed from c_math.o of firmware 1.10E.
 *
 *  Each opcode reads two operands and stores the result in a third.
 *  The integer widths wrap like the ARM arithmetic does; division is the
 *  only one with a defined edge case, see below.
 */

#include  "lms2012.h"



/*  Addition, d8.  */
void cMathAdd8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  *(signed char *)PrimParPointer() = Left + Right;
}

/*  Addition, 16.  */
void cMathAdd16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  *(short *)PrimParPointer() = Left + Right;
}

/*  Addition, 32.  */
void cMathAdd32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = Left + Right;
}

/*  Addition, float.  */
void cMathAddF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  *(float *)PrimParPointer() = Left + Right;
}

/*  Subtraction, b8.  */
void cMathSub8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  *(signed char *)PrimParPointer() = Left - Right;
}

/*  Subtraction, 16.  */
void cMathSub16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  *(short *)PrimParPointer() = Left - Right;
}

/*  Subtraction, 32.  */
void cMathSub32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = Left - Right;
}

/*  Subtraction, float.  */
void cMathSubF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  *(float *)PrimParPointer() = Left - Right;
}

/*  Multiplication, l8.  */
void cMathMul8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  *(signed char *)PrimParPointer() = Left * Right;
}

/*  Multiplication, 16.  */
void cMathMul16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  *(short *)PrimParPointer() = Left * Right;
}

/*  Multiplication, 32.  */
void cMathMul32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = Left * Right;
}

/*  Multiplication, float.  */
void cMathMulF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  *(float *)PrimParPointer() = Left * Right;
}

/*  Bitwise or, r8.  */
void cMathOr8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  *(signed char *)PrimParPointer() = Left | Right;
}

/*  Bitwise or, 16.  */
void cMathOr16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  *(short *)PrimParPointer() = Left | Right;
}

/*  Bitwise or, 32.  */
void cMathOr32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = Left | Right;
}

/*  Bitwise and, d8.  */
void cMathAnd8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  *(signed char *)PrimParPointer() = Left & Right;
}

/*  Bitwise and, 16.  */
void cMathAnd16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  *(short *)PrimParPointer() = Left & Right;
}

/*  Bitwise and, 32.  */
void cMathAnd32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = Left & Right;
}

/*  Bitwise exclusive or, r8.  */
void cMathXor8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  *(signed char *)PrimParPointer() = Left ^ Right;
}

/*  Bitwise exclusive or, 16.  */
void cMathXor16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  *(short *)PrimParPointer() = Left ^ Right;
}

/*  Bitwise exclusive or, 32.  */
void cMathXor32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = Left ^ Right;
}

/*  Shift left, l8.  */
void cMathRl8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  *(signed char *)PrimParPointer() = Left << Right;
}

/*  Shift left, 16.  */
void cMathRl16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  *(short *)PrimParPointer() = Left << Right;
}

/*  Shift left, 32.  */
void cMathRl32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = Left << Right;
}

/*  Division, 8 bit.  A zero divisor saturates instead of trapping:
 *  the sign of the dividend decides between +MAX and -MAX.  This is why
 *  a program that divides by a sensor reading of zero does not crash the
 *  brick.
 */
void cMathDiv8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();
  signed char  Result;

  if (Right == 0)
  {
    if (Left > 0)
    {
      Result = 127;
    }
    else if (Left < 0)
    {
      Result = -127;
    }
    else
    {
      Result = 0;
    }
  }
  else
  {
    Result = (signed char)(Left / Right);
  }

  *(signed char *)PrimParPointer() = Result;
}

/*  Division, 16 bit.  A zero divisor saturates instead of trapping:
 *  the sign of the dividend decides between +MAX and -MAX.  This is why
 *  a program that divides by a sensor reading of zero does not crash the
 *  brick.
 */
void cMathDiv16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();
  short  Result;

  if (Right == 0)
  {
    if (Left > 0)
    {
      Result = 32767;
    }
    else if (Left < 0)
    {
      Result = -32767;
    }
    else
    {
      Result = 0;
    }
  }
  else
  {
    Result = (short)(Left / Right);
  }

  *(short *)PrimParPointer() = Result;
}

/*  Division, 32 bit.  A zero divisor saturates instead of trapping:
 *  the sign of the dividend decides between +MAX and -MAX.  This is why
 *  a program that divides by a sensor reading of zero does not crash the
 *  brick.
 */
void cMathDiv32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();
  int  Result;

  if (Right == 0)
  {
    if (Left > 0)
    {
      Result = 2147483647;
    }
    else if (Left < 0)
    {
      Result = -2147483647;
    }
    else
    {
      Result = 0;
    }
  }
  else
  {
    Result = (int)(Left / Right);
  }

  *(int *)PrimParPointer() = Result;
}

/*  Float division does not special-case zero: IEEE gives infinity or NaN
 *  and the value propagates like any other.
 */
void cMathDivF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  *(float *)PrimParPointer() = Left / Right;
}

/* ------------------------------------------------------------------ */
/*  Not transcribed                                                    */
/*                                                                     */
/*    cMath                     2488   the MATH_* bytecode dispatcher   */
/*                                                                     */
/*  It is the switch that maps a subcode onto the functions above, plus */
/*  the modulo, absolute value, negation, square root, exponent, log    */
/*  and trigonometry cases.  Full list: decompiled/libinfo/c_math.txt   */
 */
