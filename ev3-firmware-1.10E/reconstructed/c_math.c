/*
 *  c_math.c  --  bytecode arithmetic opcodes
 *
 *  Reconstructed from c_math.o of firmware 1.10E.
 *
 *  Each opcode reads two operands and stores the result in a third.
 *  The integer widths wrap like the ARM arithmetic does; division is the
 *  only one with a defined edge case, see below.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <math.h>
#include  <stdio.h>
#include  <string.h>

#include  "lms2012.h"

/*  M_PI is not in strict C89 headers; the original uses the same value. */
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif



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
/*  The MATH bytecode family                                           */
/* ------------------------------------------------------------------ */

/*  Math with more than one result width, or that needs libm.
 *
 *  The trig functions work in DEGREES: the argument is multiplied by
 *  pi/180 before sin/cos/tan and the result of the inverses is
 *  multiplied by 180/pi.  The original does the scaling in double
 *  precision and converts back to float, which is why the reconstructed
 *  version looks roundabout.
 */
void cMath(void)
{
  unsigned char  SubCode = *(unsigned char *)PrimParPointer();
  float          Value;
  float          Other;
  float          Result;
  char           Small;
  char           Divisor8;
  char           Left8;
  short          Left16;
  short          Right16;
  int            Left32;
  int            Right32;
  char           Digits;
  char           Buffer[64];
  char          *Dot;

  switch (SubCode)
  {
    case 1:                                    /*  EXP                   */
      Value = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = expf(Value);
      break;

    case 2:                                    /*  MOD (float)           */
      Value = *(float *)PrimParPointer();
      Other = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = (float)fmod((double)Value, (double)Other);
      break;

    case 3:                                    /*  FLOOR                 */
      Value = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = floorf(Value);
      break;

    case 4:                                    /*  CEIL                  */
      Value = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = ceilf(Value);
      break;

    case 5:                                    /*  ROUND                 */
      Value = *(float *)PrimParPointer();

      if (Value < 0.0f)
      {
        Result = ceilf(Value - 0.5f);
      }
      else
      {
        Result = floorf(Value + 0.5f);
      }

      *(float *)PrimParPointer() = Result;
      break;

    case 6:                                    /*  ABS                   */
      Value = *(float *)PrimParPointer();

      *(unsigned int *)PrimParPointer() =
          *(unsigned int *)&Value & 0x7FFFFFFF;
      break;

    case 7:                                    /*  NEGATE                */
      Value = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = -Value;
      break;

    case 8:                                    /*  SQRT                  */
      Value = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = sqrtf(Value);
      break;

    case 9:                                    /*  LOG (base 10)         */
      Value = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = log10f(Value);
      break;

    case 10:                                   /*  LN                    */
      Value = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = logf(Value);
      break;

    case 11:                                   /*  SIN                   */
      Value = *(float *)PrimParPointer();

      {
        double  Radians = (double)Value * (M_PI / 180.0);
        float   Scaled  = (float)Radians;

        Result = sinf(Scaled);
      }

      *(float *)PrimParPointer() = Result;
      break;

    case 12:                                   /*  COS                   */
      Value = *(float *)PrimParPointer();

      {
        double  Radians = (double)Value * (M_PI / 180.0);
        float   Scaled  = (float)Radians;

        Result = cosf(Scaled);
      }

      *(float *)PrimParPointer() = Result;
      break;

    case 13:                                   /*  TAN                   */
      Value = *(float *)PrimParPointer();

      {
        double  Radians = (double)Value * (M_PI / 180.0);
        float   Scaled  = (float)Radians;

        Result = tanf(Scaled);
      }

      *(float *)PrimParPointer() = Result;
      break;

    case 14:                                   /*  ASIN                  */
      Value = *(float *)PrimParPointer();

      {
        float   Angle   = asinf(Value);
        double  Degrees = (double)Angle * (180.0 / M_PI);

        Result = (float)Degrees;
      }

      *(float *)PrimParPointer() = Result;
      break;

    case 15:                                   /*  ACOS                  */
      Value = *(float *)PrimParPointer();

      {
        float   Angle   = acosf(Value);
        double  Degrees = (double)Angle * (180.0 / M_PI);

        Result = (float)Degrees;
      }

      *(float *)PrimParPointer() = Result;
      break;

    case 16:                                   /*  ATAN                  */
      Value = *(float *)PrimParPointer();

      {
        float   Angle   = atanf(Value);
        double  Degrees = (double)Angle * (180.0 / M_PI);

        Result = (float)Degrees;
      }

      *(float *)PrimParPointer() = Result;
      break;

    case 0x11:                                 /*  MOD8                  */
      Left8   = *(char *)PrimParPointer();
      Divisor8 = *(char *)PrimParPointer();

      if (Divisor8 == 0)
      {
        *(char *)PrimParPointer() = 0;
      }
      else
      {
        *(char *)PrimParPointer() = (char)(Left8 % Divisor8);
      }
      break;

    case 0x12:                                 /*  MOD16                 */
      Left16  = *(short *)PrimParPointer();
      Right16 = *(short *)PrimParPointer();

      if (Right16 == 0)
      {
        *(short *)PrimParPointer() = 0;
      }
      else
      {
        *(short *)PrimParPointer() = (short)(Left16 % Right16);
      }
      break;

    case 0x13:                                 /*  MOD32                 */
      Left32  = *(int *)PrimParPointer();
      Right32 = *(int *)PrimParPointer();

      if (Right32 == 0)
      {
        *(int *)PrimParPointer() = 0;
      }
      else
      {
        *(int *)PrimParPointer() = Left32 % Right32;
      }
      break;

    case 0x14:                                 /*  POW                   */
      Value = *(float *)PrimParPointer();
      Other = *(float *)PrimParPointer();

      *(float *)PrimParPointer() = powf(Value, Other);
      break;

    case 0x15:                                 /*  TRUNC (to N digits)   */
      Value  = *(float *)PrimParPointer();
      Digits = *(char *)PrimParPointer();

      if (Digits > 9)
      {
        Digits = 9;
      }

      if (Digits < 0)
      {
        Digits = 0;
      }

      snprintf(Buffer, 0x40, "%f", (double)Value);

      Dot = strchr(Buffer, '.');

      if (Dot != NULL)
      {
        Dot[Digits + 1] = 0;
      }

      sscanf(Buffer, "%f", &Result);

      *(float *)PrimParPointer() = Result;
      break;

    default:
      break;
  }
}


/* ------------------------------------------------------------------ */
/*  Not transcribed                                                    */
/*                                                                     */
/*  Nothing: the dispatcher and every operation above are transcribed.  */
/*  Full list: decompiled/libinfo/c_math.txt                            */
 */
