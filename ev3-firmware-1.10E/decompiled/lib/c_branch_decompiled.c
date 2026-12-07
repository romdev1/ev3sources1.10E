/* c_branch.o : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* cBranchJr @ 00010000  (32 bytes) */

void cBranchJr(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)PrimParPointer();
  AdjustObjectIp(*puVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrFalse @ 00010020  (60 bytes) */

void cBranchJrFalse(void)

{
  char *pcVar1;
  undefined4 *puVar2;
  
  pcVar1 = (char *)PrimParPointer();
  if (*pcVar1 == '\0') {
    puVar2 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar2);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrTrue @ 0001005c  (60 bytes) */

void cBranchJrTrue(void)

{
  char *pcVar1;
  undefined4 *puVar2;
  
  pcVar1 = (char *)PrimParPointer();
  if (*pcVar1 == '\0') {
    PrimParAdvance();
  }
  else {
    puVar2 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrNan @ 00010098  (112 bytes) */

void cBranchJrNan(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar4 = __aeabi_f2d(*puVar1);
  uVar3 = (undefined4)((ulonglong)uVar4 >> 0x20);
  iVar2 = __aeabi_dcmpun((int)uVar4,uVar3,(int)uVar4,uVar3);
  if (iVar2 == 0) {
    PrimParAdvance();
  }
  else {
    puVar1 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrLt8 @ 00010108  (96 bytes) */

void cBranchJrLt8(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (cVar1 < *pcVar2) {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrLt16 @ 00010168  (96 bytes) */

void cBranchJrLt16(void)

{
  short sVar1;
  short *psVar2;
  undefined4 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (sVar1 < *psVar2) {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrLt32 @ 000101c8  (88 bytes) */

void cBranchJrLt32(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (iVar3 < *piVar1) {
    puVar2 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar2);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrLtF @ 00010220  (100 bytes) */

void cBranchJrLtF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmpgt(*puVar1,uVar3);
  if (iVar2 == 0) {
    PrimParAdvance();
  }
  else {
    puVar1 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrGt8 @ 00010284  (96 bytes) */

void cBranchJrGt8(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (*pcVar2 < cVar1) {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrGt16 @ 000102e4  (96 bytes) */

void cBranchJrGt16(void)

{
  short sVar1;
  short *psVar2;
  undefined4 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (*psVar2 < sVar1) {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrGt32 @ 00010344  (88 bytes) */

void cBranchJrGt32(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 < iVar3) {
    puVar2 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar2);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrGtF @ 0001039c  (100 bytes) */

void cBranchJrGtF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmplt(*puVar1,uVar3);
  if (iVar2 == 0) {
    PrimParAdvance();
  }
  else {
    puVar1 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrEq8 @ 00010400  (96 bytes) */

void cBranchJrEq8(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (cVar1 == *pcVar2) {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrEq16 @ 00010460  (96 bytes) */

void cBranchJrEq16(void)

{
  short sVar1;
  short *psVar2;
  undefined4 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (sVar1 == *psVar2) {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrEq32 @ 000104c0  (88 bytes) */

void cBranchJrEq32(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 == iVar3) {
    puVar2 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar2);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrEqF @ 00010518  (100 bytes) */

void cBranchJrEqF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmpeq(*puVar1,uVar3);
  if (iVar2 == 0) {
    PrimParAdvance();
  }
  else {
    puVar1 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrNEq8 @ 0001057c  (96 bytes) */

void cBranchJrNEq8(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (cVar1 == *pcVar2) {
    PrimParAdvance();
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrNEq16 @ 000105dc  (96 bytes) */

void cBranchJrNEq16(void)

{
  short sVar1;
  short *psVar2;
  undefined4 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (sVar1 == *psVar2) {
    PrimParAdvance();
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrNEq32 @ 0001063c  (88 bytes) */

void cBranchJrNEq32(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 == iVar3) {
    PrimParAdvance();
  }
  else {
    puVar2 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrNEqF @ 00010694  (100 bytes) */

void cBranchJrNEqF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmpeq(*puVar1,uVar3);
  if (iVar2 == 0) {
    puVar1 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar1);
  }
  else {
    PrimParAdvance();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrLtEq8 @ 000106f8  (96 bytes) */

void cBranchJrLtEq8(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (*pcVar2 < cVar1) {
    PrimParAdvance();
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrLtEq16 @ 00010758  (96 bytes) */

void cBranchJrLtEq16(void)

{
  short sVar1;
  short *psVar2;
  undefined4 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (*psVar2 < sVar1) {
    PrimParAdvance();
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrLtEq32 @ 000107b8  (88 bytes) */

void cBranchJrLtEq32(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 < iVar3) {
    PrimParAdvance();
  }
  else {
    puVar2 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrLtEqF @ 00010810  (100 bytes) */

void cBranchJrLtEqF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmpge(*puVar1,uVar3);
  if (iVar2 == 0) {
    PrimParAdvance();
  }
  else {
    puVar1 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrGtEq8 @ 00010874  (96 bytes) */

void cBranchJrGtEq8(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (cVar1 < *pcVar2) {
    PrimParAdvance();
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrGtEq16 @ 000108d4  (96 bytes) */

void cBranchJrGtEq16(void)

{
  short sVar1;
  short *psVar2;
  undefined4 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (sVar1 < *psVar2) {
    PrimParAdvance();
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrGtEq32 @ 00010934  (88 bytes) */

void cBranchJrGtEq32(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (iVar3 < *piVar1) {
    PrimParAdvance();
  }
  else {
    puVar2 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrGtEqF @ 0001098c  (100 bytes) */

void cBranchJrGtEqF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar3 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmple(*puVar1,uVar3);
  if (iVar2 == 0) {
    PrimParAdvance();
  }
  else {
    puVar1 = (undefined4 *)PrimParPointer();
    AdjustObjectIp(*puVar1);
  }
  return;
}



