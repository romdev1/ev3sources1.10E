/* c_math.o : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* cMathAdd8 @ 00010000  (88 bytes) */

void cMathAdd8(void)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  cVar2 = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  *pcVar3 = cVar2 + cVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathAdd16 @ 00010058  (96 bytes) */

void cMathAdd16(void)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  
  psVar3 = (short *)PrimParPointer();
  sVar1 = *psVar3;
  psVar3 = (short *)PrimParPointer();
  sVar2 = *psVar3;
  psVar3 = (short *)PrimParPointer();
  *psVar3 = sVar2 + sVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathAdd32 @ 000100b8  (80 bytes) */

void cMathAdd32(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  iVar2 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  *piVar1 = iVar3 + iVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathAddF @ 00010108  (92 bytes) */

void cMathAddF(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = __aeabi_fadd(uVar2,*puVar1);
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathSub8 @ 00010164  (88 bytes) */

void cMathSub8(void)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  cVar2 = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  *pcVar3 = cVar1 - cVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathSub16 @ 000101bc  (96 bytes) */

void cMathSub16(void)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  
  psVar3 = (short *)PrimParPointer();
  sVar1 = *psVar3;
  psVar3 = (short *)PrimParPointer();
  sVar2 = *psVar3;
  psVar3 = (short *)PrimParPointer();
  *psVar3 = sVar1 - sVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathSub32 @ 0001021c  (80 bytes) */

void cMathSub32(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  iVar2 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  *piVar1 = iVar3 - iVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathSubF @ 0001026c  (92 bytes) */

void cMathSubF(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = __aeabi_fsub(uVar2,*puVar1);
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathMul8 @ 000102c8  (84 bytes) */

void cMathMul8(void)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  cVar2 = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  *pcVar3 = cVar2 * cVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathMul16 @ 0001031c  (84 bytes) */

void cMathMul16(void)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  
  psVar3 = (short *)PrimParPointer();
  sVar1 = *psVar3;
  psVar3 = (short *)PrimParPointer();
  sVar2 = *psVar3;
  psVar3 = (short *)PrimParPointer();
  *psVar3 = sVar2 * sVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathMul32 @ 00010370  (80 bytes) */

void cMathMul32(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  iVar2 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  *piVar1 = iVar2 * iVar3;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathMulF @ 000103c0  (92 bytes) */

void cMathMulF(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = __aeabi_fmul(uVar2,*puVar1);
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathDiv8 @ 0001041c  (156 bytes) */

void cMathDiv8(void)

{
  char *pcVar1;
  char local_a;
  
  pcVar1 = (char *)PrimParPointer();
  local_a = *pcVar1;
  pcVar1 = (char *)PrimParPointer();
  if (*pcVar1 == '\0') {
    if ('\0' < local_a) {
      local_a = '\x7f';
    }
    if (local_a < '\0') {
      local_a = -0x7f;
    }
  }
  else {
    local_a = __aeabi_idiv((int)local_a,(int)*pcVar1);
  }
  pcVar1 = (char *)PrimParPointer();
  *pcVar1 = local_a;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathDiv16 @ 000104b8  (156 bytes) */

void cMathDiv16(void)

{
  short *psVar1;
  short local_c;
  
  psVar1 = (short *)PrimParPointer();
  local_c = *psVar1;
  psVar1 = (short *)PrimParPointer();
  if (*psVar1 == 0) {
    if (0 < local_c) {
      local_c = 0x7fff;
    }
    if (local_c < 0) {
      local_c = -0x7fff;
    }
  }
  else {
    local_c = __aeabi_idiv((int)local_c,(int)*psVar1);
  }
  psVar1 = (short *)PrimParPointer();
  *psVar1 = local_c;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathDiv32 @ 00010558  (156 bytes) */

void cMathDiv32(void)

{
  int *piVar1;
  int local_10;
  
  piVar1 = (int *)PrimParPointer();
  local_10 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 == 0) {
    if (0 < local_10) {
      local_10 = 0x7fffffff;
    }
    if (local_10 < 0) {
      local_10 = -0x7fffffff;
    }
  }
  else {
    local_10 = __aeabi_idiv(local_10,*piVar1);
  }
  piVar1 = (int *)PrimParPointer();
  *piVar1 = local_10;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathDivF @ 000105f4  (100 bytes) */

void cMathDivF(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = __aeabi_fdiv(uVar2,*puVar1);
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathOr8 @ 00010658  (84 bytes) */

void cMathOr8(void)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)PrimParPointer();
  bVar1 = *pbVar3;
  pbVar3 = (byte *)PrimParPointer();
  bVar2 = *pbVar3;
  pbVar3 = (byte *)PrimParPointer();
  *pbVar3 = bVar2 | bVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathOr16 @ 000106ac  (84 bytes) */

void cMathOr16(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  
  puVar3 = (ushort *)PrimParPointer();
  uVar1 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  uVar2 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  *puVar3 = uVar2 | uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathOr32 @ 00010700  (80 bytes) */

void cMathOr32(void)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = (uint *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (uint *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (uint *)PrimParPointer();
  *puVar1 = uVar3 | uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathAnd8 @ 00010750  (84 bytes) */

void cMathAnd8(void)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)PrimParPointer();
  bVar1 = *pbVar3;
  pbVar3 = (byte *)PrimParPointer();
  bVar2 = *pbVar3;
  pbVar3 = (byte *)PrimParPointer();
  *pbVar3 = bVar2 & bVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathAnd16 @ 000107a4  (84 bytes) */

void cMathAnd16(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  
  puVar3 = (ushort *)PrimParPointer();
  uVar1 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  uVar2 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  *puVar3 = uVar2 & uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathAnd32 @ 000107f8  (80 bytes) */

void cMathAnd32(void)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = (uint *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (uint *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (uint *)PrimParPointer();
  *puVar1 = uVar3 & uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathXor8 @ 00010848  (84 bytes) */

void cMathXor8(void)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)PrimParPointer();
  bVar1 = *pbVar3;
  pbVar3 = (byte *)PrimParPointer();
  bVar2 = *pbVar3;
  pbVar3 = (byte *)PrimParPointer();
  *pbVar3 = bVar2 ^ bVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathXor16 @ 0001089c  (84 bytes) */

void cMathXor16(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  
  puVar3 = (ushort *)PrimParPointer();
  uVar1 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  uVar2 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  *puVar3 = uVar2 ^ uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathXor32 @ 000108f0  (80 bytes) */

void cMathXor32(void)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = (uint *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (uint *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (uint *)PrimParPointer();
  *puVar1 = uVar3 ^ uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathRl8 @ 00010940  (88 bytes) */

void cMathRl8(void)

{
  char cVar1;
  sbyte sVar2;
  char *pcVar3;
  sbyte *psVar4;
  undefined1 *puVar5;
  
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  psVar4 = (sbyte *)PrimParPointer();
  sVar2 = *psVar4;
  puVar5 = (undefined1 *)PrimParPointer();
  *puVar5 = (char)((int)cVar1 << sVar2);
  return;
}



/* ---------------------------------------------------------------- */
/* cMathRl16 @ 00010998  (88 bytes) */

void cMathRl16(void)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  undefined2 *puVar4;
  
  psVar3 = (short *)PrimParPointer();
  sVar1 = *psVar3;
  psVar3 = (short *)PrimParPointer();
  sVar2 = *psVar3;
  puVar4 = (undefined2 *)PrimParPointer();
  *puVar4 = (short)((int)sVar1 << ((int)sVar2 & 0xffU));
  return;
}



/* ---------------------------------------------------------------- */
/* cMathRl32 @ 000109f0  (80 bytes) */

void cMathRl32(void)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  
  piVar1 = (int *)PrimParPointer();
  iVar4 = *piVar1;
  puVar2 = (uint *)PrimParPointer();
  uVar3 = *puVar2;
  piVar1 = (int *)PrimParPointer();
  *piVar1 = iVar4 << (uVar3 & 0xff);
  return;
}



/* ---------------------------------------------------------------- */
/* cMath @ 00010a40  (2488 bytes) */

void cMath(void)

{
  undefined1 *puVar1;
  undefined4 extraout_r0;
  undefined4 *puVar2;
  undefined4 extraout_r0_00;
  short *psVar3;
  undefined2 *puVar4;
  int *piVar5;
  undefined4 extraout_r0_01;
  undefined4 extraout_r0_02;
  undefined4 extraout_r0_03;
  int iVar6;
  undefined4 extraout_r0_04;
  undefined4 extraout_r0_05;
  uint *puVar7;
  char *pcVar8;
  undefined4 extraout_r0_06;
  undefined4 extraout_r0_07;
  undefined4 extraout_r0_08;
  uint extraout_r0_09;
  uint extraout_r0_10;
  uint extraout_r0_11;
  undefined4 extraout_r0_12;
  undefined4 extraout_r0_13;
  undefined4 extraout_r0_14;
  undefined1 extraout_r1;
  undefined2 extraout_r1_00;
  undefined4 extraout_r1_01;
  undefined4 extraout_r1_02;
  undefined4 extraout_r1_03;
  undefined4 extraout_r1_04;
  undefined4 extraout_r1_05;
  undefined4 extraout_r1_06;
  undefined4 extraout_r1_07;
  undefined4 extraout_r1_08;
  undefined4 extraout_r1_09;
  float __x;
  float __x_00;
  undefined4 uVar9;
  float __x_01;
  float __x_02;
  float __x_03;
  float __x_04;
  float __x_05;
  float __x_06;
  float __y;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  undefined4 extraout_s1_05;
  undefined4 extraout_s1_06;
  undefined4 extraout_s2;
  undefined4 extraout_s3;
  undefined8 uVar10;
  char acStack_78 [64];
  uint local_38;
  undefined4 local_34;
  char local_2e;
  char local_2d;
  short local_2c;
  short local_2a;
  undefined4 local_28;
  int local_24;
  undefined1 local_1d;
  char *local_1c;
  
  puVar1 = (undefined1 *)PrimParPointer();
  local_1d = *puVar1;
  switch(local_1d) {
  case 1:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    expf(__x);
    *puVar2 = extraout_r0;
    break;
  case 2:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    local_34 = *puVar2;
    puVar2 = (undefined4 *)PrimParPointer();
    __aeabi_f2d(local_38);
    uVar9 = __aeabi_f2d(local_34);
    fmod((double)CONCAT44(extraout_s1,uVar9),(double)CONCAT44(extraout_s3,extraout_s2));
    uVar9 = __aeabi_d2f(extraout_r0_01,extraout_r1_02);
    *puVar2 = uVar9;
    break;
  case 3:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __aeabi_f2d(local_38);
    floor((double)CONCAT44(extraout_s1_00,uVar9));
    uVar9 = __aeabi_d2f(extraout_r0_02,extraout_r1_03);
    *puVar2 = uVar9;
    break;
  case 4:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __aeabi_f2d(local_38);
    ceil((double)CONCAT44(extraout_s1_01,uVar9));
    uVar9 = __aeabi_d2f(extraout_r0_03,extraout_r1_04);
    *puVar2 = uVar9;
    break;
  case 5:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    iVar6 = __aeabi_fcmplt(local_38,0);
    if (iVar6 == 0) {
      puVar2 = (undefined4 *)PrimParPointer();
      uVar9 = __aeabi_fadd(local_38,0x3f000000);
      uVar9 = __aeabi_f2d(uVar9);
      floor((double)CONCAT44(extraout_s1_03,uVar9));
      uVar9 = __aeabi_d2f(extraout_r0_05,extraout_r1_06);
      *puVar2 = uVar9;
    }
    else {
      puVar2 = (undefined4 *)PrimParPointer();
      uVar9 = __aeabi_fsub(local_38,0x3f000000);
      uVar9 = __aeabi_f2d(uVar9);
      ceil((double)CONCAT44(extraout_s1_02,uVar9));
      uVar9 = __aeabi_d2f(extraout_r0_04,extraout_r1_05);
      *puVar2 = uVar9;
    }
    break;
  case 6:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38 & 0x7fffffff;
    break;
  case 7:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __aeabi_fsub(0,local_38);
    *puVar2 = uVar9;
    break;
  case 8:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __aeabi_f2d(local_38);
    sqrt((double)CONCAT44(extraout_s1_04,uVar9));
    uVar9 = __aeabi_d2f(extraout_r0_06,extraout_r1_07);
    *puVar2 = uVar9;
    break;
  case 9:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __aeabi_f2d(local_38);
    log10((double)CONCAT44(extraout_s1_05,uVar9));
    uVar9 = __aeabi_d2f(extraout_r0_07,extraout_r1_08);
    *puVar2 = uVar9;
    break;
  case 10:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __aeabi_f2d(local_38);
    log((double)CONCAT44(extraout_s1_06,uVar9));
    uVar9 = __aeabi_d2f(extraout_r0_08,extraout_r1_09);
    *puVar2 = uVar9;
    break;
  case 0xb:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    uVar10 = __aeabi_f2d(local_38);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0xa1fae711,0x3f91df46);
    local_38 = __aeabi_d2f((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    sinf(__x_01);
    local_38 = extraout_r0_09;
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0xc:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    uVar10 = __aeabi_f2d(local_38);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0xa1fae711,0x3f91df46);
    local_38 = __aeabi_d2f((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    cosf(__x_02);
    local_38 = extraout_r0_10;
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0xd:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    uVar10 = __aeabi_f2d(local_38);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0xa1fae711,0x3f91df46);
    local_38 = __aeabi_d2f((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    tanf(__x_03);
    local_38 = extraout_r0_11;
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0xe:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    asinf(__x_04);
    uVar10 = __aeabi_f2d(extraout_r0_12);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x1a47a9e3,0x404ca5dc);
    local_38 = __aeabi_d2f((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0xf:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    acosf(__x_05);
    uVar10 = __aeabi_f2d(extraout_r0_13);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x1a47a9e3,0x404ca5dc);
    local_38 = __aeabi_d2f((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0x10:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    atanf(__x_06);
    uVar10 = __aeabi_f2d(extraout_r0_14);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x1a47a9e3,0x404ca5dc);
    local_38 = __aeabi_d2f((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0x11:
    pcVar8 = (char *)PrimParPointer();
    local_2e = *pcVar8;
    pcVar8 = (char *)PrimParPointer();
    local_2d = *pcVar8;
    if (local_2d == '\0') {
      puVar1 = (undefined1 *)PrimParPointer();
      *puVar1 = 0;
    }
    else {
      puVar1 = (undefined1 *)PrimParPointer();
      __aeabi_idivmod((int)local_2e,(int)local_2d);
      *puVar1 = extraout_r1;
    }
    break;
  case 0x12:
    psVar3 = (short *)PrimParPointer();
    local_2c = *psVar3;
    psVar3 = (short *)PrimParPointer();
    local_2a = *psVar3;
    if (local_2a == 0) {
      puVar4 = (undefined2 *)PrimParPointer();
      *puVar4 = 0;
    }
    else {
      puVar4 = (undefined2 *)PrimParPointer();
      __aeabi_idivmod((int)local_2c,(int)local_2a);
      *puVar4 = extraout_r1_00;
    }
    break;
  case 0x13:
    puVar2 = (undefined4 *)PrimParPointer();
    local_28 = *puVar2;
    piVar5 = (int *)PrimParPointer();
    local_24 = *piVar5;
    if (local_24 == 0) {
      puVar2 = (undefined4 *)PrimParPointer();
      *puVar2 = 0;
    }
    else {
      puVar2 = (undefined4 *)PrimParPointer();
      __aeabi_idivmod(local_28,local_24);
      *puVar2 = extraout_r1_01;
    }
    break;
  case 0x14:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    local_34 = *puVar2;
    puVar2 = (undefined4 *)PrimParPointer();
    powf(__x_00,__y);
    *puVar2 = extraout_r0_00;
    break;
  case 0x15:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    pcVar8 = (char *)PrimParPointer();
    local_2d = *pcVar8;
    if ('\t' < local_2d) {
      local_2d = '\t';
    }
    if (local_2d < '\0') {
      local_2d = '\0';
    }
    uVar10 = __aeabi_f2d(local_38);
    snprintf(acStack_78,0x40,"%f",(int)uVar10,(int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    local_1c = strchr(acStack_78,0x2e);
    if (local_1c != (char *)0x0) {
      local_1c[local_2d + 1] = '\0';
    }
    sscanf(acStack_78,"%f",&local_38);
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
  }
  return;
}



