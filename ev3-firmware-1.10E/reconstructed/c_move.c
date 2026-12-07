/*
 *  c_move.c  --  bytecode move, convert and array opcodes
 *
 *  Reconstructed from c_move.o of firmware 1.10E.
 *
 *  The VM has four value widths - 8, 16 and 32 bit signed integers and
 *  float - and every value slot holds the widest form.  Each width also
 *  has a "no value" sentinel:
 *
 *      8 bit    0x80        (-128)
 *      16 bit   0x8000      (-32768)
 *      32 bit   0x80000000
 *      float    NaN
 *
 *  A conversion widens by sign extension, except that a sentinel widens
 *  into the next sentinel; narrowing clamps to the target range and maps
 *  the sentinel onto the sentinel.  Int -> float turns a sentinel into
 *  NaN, float -> int turns NaN into the sentinel.
 *
 *  The Read/Write opcodes are indexed array accesses: the first
 *  parameter is the array base, the second a signed byte index and the
 *  third the value slot.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  "lms2012.h"

#define   NO_VALUE_8      ((signed char)0x80)
#define   NO_VALUE_16     ((short)0x8000)
#define   NO_VALUE_32     ((int)0x80000000)

#define   MAX_8           127
#define   MIN_8           (-127)
#define   MAX_16          32767
#define   MIN_16          (-32767)


/*  Clear <count> bytes: the count comes from a parameter, then one
 *  parameter per byte to store.
 */
void cMoveInitBytes(void)
{
  unsigned char *Dst   = (unsigned char *)PrimParPointer();
  int            Count = *(int *)PrimParPointer();
  int            i;

  for (i = Count; i != 0; i--)
  {
    *Dst++ = *(unsigned char *)PrimParPointer();
  }
}


/*  8 -> 8: plain copy.  */
void cMove8to8(void)
{
  unsigned char  Value = *(unsigned char *)PrimParPointer();

  *(unsigned char *)PrimParPointer() = Value;
}


/*  8 -> 16: sign extend, or carry the sentinel across.  */
void cMove8to16(void)
{
  signed char  Value = *(signed char *)PrimParPointer();

  if (Value == NO_VALUE_8)
  {
    *(short *)PrimParPointer() = NO_VALUE_16;
  }
  else
  {
    *(short *)PrimParPointer() = (short)Value;
  }
}


/*  8 -> 32: sign extend, or carry the sentinel across.  */
void cMove8to32(void)
{
  signed char  Value = *(signed char *)PrimParPointer();

  if (Value == NO_VALUE_8)
  {
    *(int *)PrimParPointer() = NO_VALUE_32;
  }
  else
  {
    *(int *)PrimParPointer() = (int)Value;
  }
}


/*  8 -> F: convert, or turn the sentinel into NaN.  */
void cMove8toF(void)
{
  signed char  Value = *(signed char *)PrimParPointer();

  if (Value == NO_VALUE_8)
  {
    *(float *)PrimParPointer() = 0.0f / 0.0f;
  }
  else
  {
    *(float *)PrimParPointer() = (float)Value;
  }
}


/*  16 -> 8: clamp, or carry the sentinel across.  */
void cMove16to8(void)
{
  short  Value = *(short *)PrimParPointer();

  if (Value == NO_VALUE_16)
  {
    *(signed char *)PrimParPointer() = NO_VALUE_8;
  }
  else
  {
    if (Value > MAX_8)
    {
      Value = MAX_8;
    }

    if (Value < MIN_8)
    {
      Value = MIN_8;
    }

    *(signed char *)PrimParPointer() = (signed char)Value;
  }
}


/*  16 -> 16: plain copy.  */
void cMove16to16(void)
{
  short  Value = *(short *)PrimParPointer();

  *(short *)PrimParPointer() = Value;
}


/*  16 -> 32: sign extend, or carry the sentinel across.  */
void cMove16to32(void)
{
  short  Value = *(short *)PrimParPointer();

  if (Value == NO_VALUE_16)
  {
    *(int *)PrimParPointer() = NO_VALUE_32;
  }
  else
  {
    *(int *)PrimParPointer() = (int)Value;
  }
}


/*  16 -> F: convert, or turn the sentinel into NaN.  */
void cMove16toF(void)
{
  short  Value = *(short *)PrimParPointer();

  if (Value == NO_VALUE_16)
  {
    *(float *)PrimParPointer() = 0.0f / 0.0f;
  }
  else
  {
    *(float *)PrimParPointer() = (float)Value;
  }
}


/*  32 -> 8: clamp, or carry the sentinel across.  */
void cMove32to8(void)
{
  int  Value = *(int *)PrimParPointer();

  if (Value == NO_VALUE_32)
  {
    *(signed char *)PrimParPointer() = NO_VALUE_8;
  }
  else
  {
    if (Value > MAX_8)
    {
      Value = MAX_8;
    }

    if (Value < MIN_8)
    {
      Value = MIN_8;
    }

    *(signed char *)PrimParPointer() = (signed char)Value;
  }
}


/*  32 -> 16: clamp, or carry the sentinel across.  */
void cMove32to16(void)
{
  int  Value = *(int *)PrimParPointer();

  if (Value == NO_VALUE_32)
  {
    *(short *)PrimParPointer() = NO_VALUE_16;
  }
  else
  {
    if (Value > MAX_16)
    {
      Value = MAX_16;
    }

    if (Value < MIN_16)
    {
      Value = MIN_16;
    }

    *(short *)PrimParPointer() = (short)Value;
  }
}


/*  32 -> 32: plain copy.  */
void cMove32to32(void)
{
  int  Value = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = Value;
}


/*  32 -> F: convert, or turn the sentinel into NaN.  */
void cMove32toF(void)
{
  int  Value = *(int *)PrimParPointer();

  if (Value == NO_VALUE_32)
  {
    *(float *)PrimParPointer() = 0.0f / 0.0f;
  }
  else
  {
    *(float *)PrimParPointer() = (float)Value;
  }
}


/*  F -> 8: NaN becomes the sentinel, everything else is clamped.  */
void cMoveFto8(void)
{
  float  Value = *(float *)PrimParPointer();

  if (Value != Value)
  {
    *(signed char *)PrimParPointer() = NO_VALUE_8;
  }
  else
  {
    if (Value > (float)MAX_8)
    {
      Value = (float)MAX_8;
    }

    if (Value < (float)MIN_8)
    {
      Value = (float)MIN_8;
    }

    *(signed char *)PrimParPointer() = (signed char)(int)Value;
  }
}


/*  F -> 16: NaN becomes the sentinel, everything else is clamped.  */
void cMoveFto16(void)
{
  float  Value = *(float *)PrimParPointer();

  if (Value != Value)
  {
    *(short *)PrimParPointer() = NO_VALUE_16;
  }
  else
  {
    if (Value > (float)MAX_16)
    {
      Value = (float)MAX_16;
    }

    if (Value < (float)MIN_16)
    {
      Value = (float)MIN_16;
    }

    *(short *)PrimParPointer() = (short)(int)Value;
  }
}


/*  F -> 32: NaN becomes the sentinel.  */
void cMoveFto32(void)
{
  float  Value = *(float *)PrimParPointer();

  if (Value != Value)
  {
    *(int *)PrimParPointer() = NO_VALUE_32;
  }
  else
  {
    if (Value > 2147483648.0f)
    {
      Value = 2147483648.0f;
    }

    if (Value < -2147483648.0f)
    {
      Value = -2147483648.0f;
    }

    *(int *)PrimParPointer() = (int)Value;
  }
}


/*  F -> F: plain copy.  */
void cMoveFtoF(void)
{
  float  Value = *(float *)PrimParPointer();

  *(float *)PrimParPointer() = Value;
}


/*  Array read, one element of the given width.  The index is a signed
 *  byte, so the base plus index*width is the address.
 */
void cMoveRead8(void)
{
  unsigned char *Base  = (unsigned char *)PrimParPointer();
  signed char    Index = *(signed char *)PrimParPointer();

  *(unsigned char *)PrimParPointer() = Base[Index];
}


void cMoveRead16(void)
{
  unsigned char *Base  = (unsigned char *)PrimParPointer();
  signed char    Index = *(signed char *)PrimParPointer();

  *(unsigned short *)PrimParPointer() =
      *(unsigned short *)(Base + Index * 2);
}


void cMoveRead32(void)
{
  unsigned char *Base  = (unsigned char *)PrimParPointer();
  signed char    Index = *(signed char *)PrimParPointer();

  *(unsigned int *)PrimParPointer() =
      *(unsigned int *)(Base + Index * 4);
}


void cMoveReadF(void)
{
  unsigned char *Base  = (unsigned char *)PrimParPointer();
  signed char    Index = *(signed char *)PrimParPointer();

  *(float *)PrimParPointer() =
      *(float *)(Base + Index * 4);
}


/*  Array write, mirror image of the reads.  */
void cMoveWrite8(void)
{
  unsigned char  Value = *(unsigned char *)PrimParPointer();
  signed char    Index = *(signed char *)PrimParPointer();
  unsigned char *Base  = (unsigned char *)PrimParPointer();

  Base[Index] = Value;
}


void cMoveWrite16(void)
{
  unsigned short  Value = *(unsigned short *)PrimParPointer();
  signed char     Index = *(signed char *)PrimParPointer();
  unsigned char  *Base  = (unsigned char *)PrimParPointer();

  *(unsigned short *)(Base + Index * 2) = Value;
}


void cMoveWrite32(void)
{
  unsigned int    Value = *(unsigned int *)PrimParPointer();
  signed char     Index = *(signed char *)PrimParPointer();
  unsigned char  *Base  = (unsigned char *)PrimParPointer();

  *(unsigned int *)(Base + Index * 4) = Value;
}


void cMoveWriteF(void)
{
  float           Value = *(float *)PrimParPointer();
  signed char     Index = *(signed char *)PrimParPointer();
  unsigned char  *Base  = (unsigned char *)PrimParPointer();

  *(float *)(Base + Index * 4) = Value;
}
