/*
 *  c_compare.c  --  bytecode comparison opcodes
 *
 *  Reconstructed from c_compare.o of firmware 1.10E.
 *
 *  Each opcode compares two operands and stores 0 or 1 into a third.
 *  The Select variants take a condition first and copy one of two values.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  "lms2012.h"



/*  left < right (signed 8 bit).  */
void cCompareLt8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Left < Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left < right (signed 16 bit).  */
void cCompareLt16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Left < Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left < right (signed 32 bit).  */
void cCompareLt32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Left < Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left < right (float).  */
void cCompareLtF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Right > Left)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left > right (signed 8 bit).  */
void cCompareGt8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Right < Left)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left > right (signed 16 bit).  */
void cCompareGt16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Right < Left)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left > right (signed 32 bit).  */
void cCompareGt32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Right < Left)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left > right (float).  */
void cCompareGtF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Left < Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left == right (8 bit).  */
void cCompareEq8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Left == Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left == right (16 bit).  */
void cCompareEq16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Left == Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left == right (32 bit).  */
void cCompareEq32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Left == Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left == right (float).  */
void cCompareEqF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Left == Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left != right (8 bit).  */
void cCompareNEq8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Left != Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left != right (16 bit).  */
void cCompareNEq16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Left != Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left != right (32 bit).  */
void cCompareNEq32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Left != Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left != right (float).  */
void cCompareNEqF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Left != Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left <= right (8 bit).  */
void cCompareLtEq8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Left <= Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left <= right (16 bit).  */
void cCompareLtEq16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Left <= Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left <= right (32 bit).  */
void cCompareLtEq32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Left <= Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left <= right (float).  */
void cCompareLtEqF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Left <= Right)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left >= right (8 bit).  */
void cCompareGtEq8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Right <= Left)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left >= right (16 bit).  */
void cCompareGtEq16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Right <= Left)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left >= right (32 bit).  */
void cCompareGtEq32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Right <= Left)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  left >= right (float).  */
void cCompareGtEqF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Right <= Left)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}

/*  Select: when the condition is zero copy the second value, otherwise
 *  the first.
 */
void cCompareSelect8(void)
{
  char    Cond  = *(char *)PrimParPointer();
  signed char  True  = *(signed char *)PrimParPointer();
  signed char  False = *(signed char *)PrimParPointer();

  if (Cond == 0)
  {
    *(signed char *)PrimParPointer() = False;
  }
  else
  {
    *(signed char *)PrimParPointer() = True;
  }
}

/*  Select: when the condition is zero copy the second value, otherwise
 *  the first.
 */
void cCompareSelect16(void)
{
  char    Cond  = *(char *)PrimParPointer();
  short  True  = *(short *)PrimParPointer();
  short  False = *(short *)PrimParPointer();

  if (Cond == 0)
  {
    *(short *)PrimParPointer() = False;
  }
  else
  {
    *(short *)PrimParPointer() = True;
  }
}

/*  Select: when the condition is zero copy the second value, otherwise
 *  the first.
 */
void cCompareSelect32(void)
{
  char    Cond  = *(char *)PrimParPointer();
  int  True  = *(int *)PrimParPointer();
  int  False = *(int *)PrimParPointer();

  if (Cond == 0)
  {
    *(int *)PrimParPointer() = False;
  }
  else
  {
    *(int *)PrimParPointer() = True;
  }
}

/*  Select: when the condition is zero copy the second value, otherwise
 *  the first.
 */
void cCompareSelectF(void)
{
  char    Cond  = *(char *)PrimParPointer();
  float  True  = *(float *)PrimParPointer();
  float  False = *(float *)PrimParPointer();

  if (Cond == 0)
  {
    *(float *)PrimParPointer() = False;
  }
  else
  {
    *(float *)PrimParPointer() = True;
  }
}
