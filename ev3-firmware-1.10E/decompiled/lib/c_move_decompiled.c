/* c_move.o : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* cMoveInitBytes @ 00010000  (108 bytes) */

void cMoveInitBytes(void)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined1 *local_10;
  int local_c;
  
  local_10 = (undefined1 *)PrimParPointer();
  piVar1 = (int *)PrimParPointer();
  for (local_c = *piVar1; local_c != 0; local_c = local_c + -1) {
    puVar2 = (undefined1 *)PrimParPointer();
    *local_10 = *puVar2;
    local_10 = local_10 + 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove8to8 @ 0001006c  (56 bytes) */

void cMove8to8(void)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  
  puVar2 = (undefined1 *)PrimParPointer();
  uVar1 = *puVar2;
  puVar2 = (undefined1 *)PrimParPointer();
  *puVar2 = uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMove8to16 @ 000100a4  (100 bytes) */

void cMove8to16(void)

{
  char cVar1;
  char *pcVar2;
  short *psVar3;
  undefined2 *puVar4;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  if (cVar1 == -0x80) {
    puVar4 = (undefined2 *)PrimParPointer();
    *puVar4 = 0x8000;
  }
  else {
    psVar3 = (short *)PrimParPointer();
    *psVar3 = (short)cVar1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove8to32 @ 00010108  (92 bytes) */

void cMove8to32(void)

{
  char cVar1;
  char *pcVar2;
  int *piVar3;
  undefined4 *puVar4;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  if (cVar1 == -0x80) {
    puVar4 = (undefined4 *)PrimParPointer();
    *puVar4 = 0x80000000;
  }
  else {
    piVar3 = (int *)PrimParPointer();
    *piVar3 = (int)cVar1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove8toF @ 00010164  (124 bytes) */

void cMove8toF(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  if (cVar1 == -0x80) {
    puVar3 = (undefined4 *)PrimParPointer();
    uVar4 = __aeabi_fdiv(0,0);
    *puVar3 = uVar4;
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    uVar4 = __aeabi_i2f((int)cVar1);
    *puVar3 = uVar4;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove16to8 @ 000101e4  (136 bytes) */

void cMove16to8(void)

{
  short *psVar1;
  undefined1 *puVar2;
  short local_a;
  
  psVar1 = (short *)PrimParPointer();
  local_a = *psVar1;
  if (local_a == -0x8000) {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 0x80;
  }
  else {
    if (0x7f < local_a) {
      local_a = 0x7f;
    }
    if (local_a < -0x7f) {
      local_a = -0x7f;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = (char)local_a;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove16to16 @ 0001026c  (56 bytes) */

void cMove16to16(void)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  
  puVar2 = (undefined2 *)PrimParPointer();
  uVar1 = *puVar2;
  puVar2 = (undefined2 *)PrimParPointer();
  *puVar2 = uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMove16to32 @ 000102a4  (92 bytes) */

void cMove16to32(void)

{
  short sVar1;
  short *psVar2;
  int *piVar3;
  undefined4 *puVar4;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  if (sVar1 == -0x8000) {
    puVar4 = (undefined4 *)PrimParPointer();
    *puVar4 = 0x80000000;
  }
  else {
    piVar3 = (int *)PrimParPointer();
    *piVar3 = (int)sVar1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove16toF @ 00010300  (124 bytes) */

void cMove16toF(void)

{
  short sVar1;
  short *psVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  if (sVar1 == -0x8000) {
    puVar3 = (undefined4 *)PrimParPointer();
    uVar4 = __aeabi_fdiv(0,0);
    *puVar3 = uVar4;
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    uVar4 = __aeabi_i2f((int)sVar1);
    *puVar3 = uVar4;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove32to8 @ 00010380  (136 bytes) */

void cMove32to8(void)

{
  int *piVar1;
  undefined1 *puVar2;
  int local_c;
  
  piVar1 = (int *)PrimParPointer();
  local_c = *piVar1;
  if (local_c == -0x80000000) {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 0x80;
  }
  else {
    if (0x7f < local_c) {
      local_c = 0x7f;
    }
    if (local_c < -0x7f) {
      local_c = -0x7f;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = (char)local_c;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove32to16 @ 00010408  (148 bytes) */

void cMove32to16(void)

{
  int *piVar1;
  undefined2 *puVar2;
  int local_c;
  
  piVar1 = (int *)PrimParPointer();
  local_c = *piVar1;
  if (local_c == -0x80000000) {
    puVar2 = (undefined2 *)PrimParPointer();
    *puVar2 = 0x8000;
  }
  else {
    if (0x7fff < local_c) {
      local_c = 0x7fff;
    }
    if (local_c < -0x7fff) {
      local_c = -0x7fff;
    }
    puVar2 = (undefined2 *)PrimParPointer();
    *puVar2 = (short)local_c;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMove32to32 @ 000104a4  (56 bytes) */

void cMove32to32(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMove32toF @ 000104dc  (120 bytes) */

void cMove32toF(void)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  
  piVar1 = (int *)PrimParPointer();
  iVar4 = *piVar1;
  if (iVar4 == -0x80000000) {
    puVar2 = (undefined4 *)PrimParPointer();
    uVar3 = __aeabi_fdiv(0,0);
    *puVar2 = uVar3;
  }
  else {
    puVar2 = (undefined4 *)PrimParPointer();
    uVar3 = __aeabi_i2f(iVar4);
    *puVar2 = uVar3;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveFto8 @ 00010558  (244 bytes) */

void cMoveFto8(void)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  undefined4 local_14;
  
  puVar2 = (undefined4 *)PrimParPointer();
  local_14 = *puVar2;
  uVar6 = __aeabi_f2d(local_14);
  uVar5 = (undefined4)((ulonglong)uVar6 >> 0x20);
  iVar3 = __aeabi_dcmpun((int)uVar6,uVar5,(int)uVar6,uVar5);
  if (iVar3 == 0) {
    iVar3 = __aeabi_fcmpgt(local_14,0x42fe0000);
    if (iVar3 != 0) {
      local_14 = 0x42fe0000;
    }
    iVar3 = __aeabi_fcmplt(local_14,0xc2fe0000);
    if (iVar3 != 0) {
      local_14 = 0xc2fe0000;
    }
    puVar4 = (undefined1 *)PrimParPointer();
    uVar1 = __aeabi_f2iz(local_14);
    *puVar4 = uVar1;
  }
  else {
    puVar4 = (undefined1 *)PrimParPointer();
    *puVar4 = 0x80;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveFto16 @ 00010654  (248 bytes) */

void cMoveFto16(void)

{
  undefined2 uVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  undefined4 local_14;
  
  puVar2 = (undefined4 *)PrimParPointer();
  local_14 = *puVar2;
  uVar6 = __aeabi_f2d(local_14);
  uVar5 = (undefined4)((ulonglong)uVar6 >> 0x20);
  iVar3 = __aeabi_dcmpun((int)uVar6,uVar5,(int)uVar6,uVar5);
  if (iVar3 == 0) {
    iVar3 = __aeabi_fcmpgt(local_14,0x46fffe00);
    if (iVar3 != 0) {
      local_14 = 0x46fffe00;
    }
    iVar3 = __aeabi_fcmplt(local_14,0xc6fffe00);
    if (iVar3 != 0) {
      local_14 = 0xc6fffe00;
    }
    puVar4 = (undefined2 *)PrimParPointer();
    uVar1 = __aeabi_f2iz(local_14);
    *puVar4 = uVar1;
  }
  else {
    puVar4 = (undefined2 *)PrimParPointer();
    *puVar4 = 0x8000;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveFto32 @ 00010754  (240 bytes) */

void cMoveFto32(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_14;
  
  puVar1 = (undefined4 *)PrimParPointer();
  local_14 = *puVar1;
  uVar4 = __aeabi_f2d(local_14);
  uVar3 = (undefined4)((ulonglong)uVar4 >> 0x20);
  iVar2 = __aeabi_dcmpun((int)uVar4,uVar3,(int)uVar4,uVar3);
  if (iVar2 == 0) {
    iVar2 = __aeabi_fcmpgt(local_14,0x4f000000);
    if (iVar2 != 0) {
      local_14 = 0x4f000000;
    }
    iVar2 = __aeabi_fcmplt(local_14,0xcf000000);
    if (iVar2 != 0) {
      local_14 = 0xcf000000;
    }
    puVar1 = (undefined4 *)PrimParPointer();
    uVar3 = __aeabi_f2iz(local_14);
    *puVar1 = uVar3;
  }
  else {
    puVar1 = (undefined4 *)PrimParPointer();
    *puVar1 = 0x80000000;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveFtoF @ 0001084c  (56 bytes) */

void cMoveFtoF(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveRead8 @ 00010884  (80 bytes) */

void cMoveRead8(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined1 *puVar4;
  
  iVar2 = PrimParPointer();
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  puVar4 = (undefined1 *)PrimParPointer();
  *puVar4 = *(undefined1 *)(iVar2 + cVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveRead16 @ 000108d4  (84 bytes) */

void cMoveRead16(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined2 *puVar4;
  
  iVar2 = PrimParPointer();
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  puVar4 = (undefined2 *)PrimParPointer();
  *puVar4 = *(undefined2 *)(iVar2 + cVar1 * 2);
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveRead32 @ 00010928  (84 bytes) */

void cMoveRead32(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined4 *puVar4;
  
  iVar2 = PrimParPointer();
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  puVar4 = (undefined4 *)PrimParPointer();
  *puVar4 = *(undefined4 *)(iVar2 + cVar1 * 4);
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveReadF @ 0001097c  (84 bytes) */

void cMoveReadF(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined4 *puVar4;
  
  iVar2 = PrimParPointer();
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  puVar4 = (undefined4 *)PrimParPointer();
  *puVar4 = *(undefined4 *)(iVar2 + cVar1 * 4);
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveWrite8 @ 000109d0  (84 bytes) */

void cMoveWrite8(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined1 *puVar3;
  char *pcVar4;
  int iVar5;
  
  puVar3 = (undefined1 *)PrimParPointer();
  uVar1 = *puVar3;
  pcVar4 = (char *)PrimParPointer();
  cVar2 = *pcVar4;
  iVar5 = PrimParPointer();
  *(undefined1 *)(iVar5 + cVar2) = uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveWrite16 @ 00010a24  (88 bytes) */

void cMoveWrite16(void)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  char *pcVar4;
  int iVar5;
  
  puVar3 = (undefined2 *)PrimParPointer();
  uVar2 = *puVar3;
  pcVar4 = (char *)PrimParPointer();
  cVar1 = *pcVar4;
  iVar5 = PrimParPointer();
  *(undefined2 *)(iVar5 + cVar1 * 2) = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveWrite32 @ 00010a7c  (88 bytes) */

void cMoveWrite32(void)

{
  char cVar1;
  undefined4 *puVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  
  puVar2 = (undefined4 *)PrimParPointer();
  uVar5 = *puVar2;
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  iVar4 = PrimParPointer();
  *(undefined4 *)(iVar4 + cVar1 * 4) = uVar5;
  return;
}



/* ---------------------------------------------------------------- */
/* cMoveWriteF @ 00010ad4  (88 bytes) */

void cMoveWriteF(void)

{
  char cVar1;
  undefined4 *puVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  
  puVar2 = (undefined4 *)PrimParPointer();
  uVar5 = *puVar2;
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  iVar4 = PrimParPointer();
  *(undefined4 *)(iVar4 + cVar1 * 4) = uVar5;
  return;
}



