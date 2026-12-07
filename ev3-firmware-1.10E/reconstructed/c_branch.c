/*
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
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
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


/*  Jump when left < right (signed 8 bit).  */
void cBranchJrLt8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Left < Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left < right (signed 16 bit).  */
void cBranchJrLt16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Left < Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left < right (signed 32 bit).  */
void cBranchJrLt32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Left < Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left < right (float).  */
void cBranchJrLtF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Right > Left)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left > right (signed 8 bit).  */
void cBranchJrGt8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Right < Left)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left > right (signed 16 bit).  */
void cBranchJrGt16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Right < Left)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left > right (signed 32 bit).  */
void cBranchJrGt32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Right < Left)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left > right (float).  */
void cBranchJrGtF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Left < Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left == right (8 bit).  */
void cBranchJrEq8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Left == Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left == right (16 bit).  */
void cBranchJrEq16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Left == Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left == right (32 bit).  */
void cBranchJrEq32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Left == Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left == right (float).  */
void cBranchJrEqF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Left == Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left != right (8 bit).  */
void cBranchJrNEq8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Left != Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left != right (16 bit).  */
void cBranchJrNEq16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Left != Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left != right (32 bit).  */
void cBranchJrNEq32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Left != Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left != right (float).  */
void cBranchJrNEqF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Left != Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left <= right (8 bit).  */
void cBranchJrLtEq8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Left <= Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left <= right (16 bit).  */
void cBranchJrLtEq16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Left <= Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left <= right (32 bit).  */
void cBranchJrLtEq32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Left <= Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left <= right (float).  */
void cBranchJrLtEqF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Left <= Right)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left >= right (8 bit).  */
void cBranchJrGtEq8(void)
{
  signed char  Left  = *(signed char *)PrimParPointer();
  signed char  Right = *(signed char *)PrimParPointer();

  if (Right <= Left)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left >= right (16 bit).  */
void cBranchJrGtEq16(void)
{
  short  Left  = *(short *)PrimParPointer();
  short  Right = *(short *)PrimParPointer();

  if (Right <= Left)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left >= right (32 bit).  */
void cBranchJrGtEq32(void)
{
  int  Left  = *(int *)PrimParPointer();
  int  Right = *(int *)PrimParPointer();

  if (Right <= Left)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  Jump when left >= right (float).  */
void cBranchJrGtEqF(void)
{
  float  Left  = *(float *)PrimParPointer();
  float  Right = *(float *)PrimParPointer();

  if (Right <= Left)
  {
    AdjustObjectIp(*(int *)PrimParPointer());
  }
  else
  {
    PrimParAdvance();
  }
}

/*  The operand order above mirrors the binary: the original
 *  fetches the left operand first and compares the right one
 *  against it, which matters for the float variants because
 *  the compiler emits fcmpgt/fcmplt with the operands swapped.
 */
