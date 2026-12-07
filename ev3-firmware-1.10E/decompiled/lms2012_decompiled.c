/* lms2012 : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00008000 */

/* ---------------------------------------------------------------- */
/* _init @ 0000a1f0  (12 bytes) */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  iVar1 = call_gmon_start();
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* _start @ 0000a8b8  (44 bytes) */

void processEntry _start(undefined4 param_1,undefined4 param_2,undefined1 param_3)

{
  __libc_start_main(main,param_2,&param_3,__libc_csu_init,__libc_csu_fini,param_1);
                    /* WARNING: Subroutine does not return */
  abort();
}



/* ---------------------------------------------------------------- */
/* call_gmon_start @ 0000a8f0  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x0000a904) */

void call_gmon_start(void)

{
  __gmon_start__();
  return;
}



/* ---------------------------------------------------------------- */
/* __do_global_dtors_aux @ 0000a914  (24 bytes) */

void __do_global_dtors_aux(void)

{
  if (completed_5904 == '\0') {
    completed_5904 = '\x01';
  }
  return;
}



/* ---------------------------------------------------------------- */
/* frame_dummy @ 0000a930  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x0000a950) */

void frame_dummy(void)

{
  if (__JCR_END__ == 0) {
    return;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJr @ 0000a960  (32 bytes) */

void cBranchJr(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)PrimParPointer();
  AdjustObjectIp(*puVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* cBranchJrFalse @ 0000a980  (60 bytes) */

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
/* cBranchJrTrue @ 0000a9bc  (60 bytes) */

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
/* cBranchJrNan @ 0000a9f8  (112 bytes) */

void cBranchJrNan(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar4 = __extendsfdf2(*puVar1);
  uVar3 = (undefined4)((ulonglong)uVar4 >> 0x20);
  iVar2 = __unorddf2((int)uVar4,uVar3,(int)uVar4,uVar3);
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
/* cBranchJrLt8 @ 0000aa68  (96 bytes) */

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
/* cBranchJrLt16 @ 0000aac8  (96 bytes) */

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
/* cBranchJrLt32 @ 0000ab28  (88 bytes) */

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
/* cBranchJrLtF @ 0000ab80  (100 bytes) */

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
/* cBranchJrGt8 @ 0000abe4  (96 bytes) */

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
/* cBranchJrGt16 @ 0000ac44  (96 bytes) */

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
/* cBranchJrGt32 @ 0000aca4  (88 bytes) */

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
/* cBranchJrGtF @ 0000acfc  (100 bytes) */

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
/* cBranchJrEq8 @ 0000ad60  (96 bytes) */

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
/* cBranchJrEq16 @ 0000adc0  (96 bytes) */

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
/* cBranchJrEq32 @ 0000ae20  (88 bytes) */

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
/* cBranchJrEqF @ 0000ae78  (100 bytes) */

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
/* cBranchJrNEq8 @ 0000aedc  (96 bytes) */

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
/* cBranchJrNEq16 @ 0000af3c  (96 bytes) */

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
/* cBranchJrNEq32 @ 0000af9c  (88 bytes) */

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
/* cBranchJrNEqF @ 0000aff4  (100 bytes) */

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
/* cBranchJrLtEq8 @ 0000b058  (96 bytes) */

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
/* cBranchJrLtEq16 @ 0000b0b8  (96 bytes) */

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
/* cBranchJrLtEq32 @ 0000b118  (88 bytes) */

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
/* cBranchJrLtEqF @ 0000b170  (100 bytes) */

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
/* cBranchJrGtEq8 @ 0000b1d4  (96 bytes) */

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
/* cBranchJrGtEq16 @ 0000b234  (96 bytes) */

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
/* cBranchJrGtEq32 @ 0000b294  (88 bytes) */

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
/* cBranchJrGtEqF @ 0000b2ec  (100 bytes) */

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



/* ---------------------------------------------------------------- */
/* cCompareLt8 @ 0000b350  (112 bytes) */

void cCompareLt8(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (cVar1 < *pcVar2) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareLt16 @ 0000b3c0  (112 bytes) */

void cCompareLt16(void)

{
  short sVar1;
  short *psVar2;
  undefined1 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (sVar1 < *psVar2) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareLt32 @ 0000b430  (104 bytes) */

void cCompareLt32(void)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (iVar3 < *piVar1) {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 1;
  }
  else {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareLtF @ 0000b498  (116 bytes) */

void cCompareLtF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar4 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmpgt(*puVar1,uVar4);
  if (iVar2 == 0) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareGt8 @ 0000b50c  (112 bytes) */

void cCompareGt8(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (*pcVar2 < cVar1) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareGt16 @ 0000b57c  (112 bytes) */

void cCompareGt16(void)

{
  short sVar1;
  short *psVar2;
  undefined1 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (*psVar2 < sVar1) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareGt32 @ 0000b5ec  (104 bytes) */

void cCompareGt32(void)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 < iVar3) {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 1;
  }
  else {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareGtF @ 0000b654  (116 bytes) */

void cCompareGtF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar4 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmplt(*puVar1,uVar4);
  if (iVar2 == 0) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareEq8 @ 0000b6c8  (112 bytes) */

void cCompareEq8(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (cVar1 == *pcVar2) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareEq16 @ 0000b738  (112 bytes) */

void cCompareEq16(void)

{
  short sVar1;
  short *psVar2;
  undefined1 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (sVar1 == *psVar2) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareEq32 @ 0000b7a8  (104 bytes) */

void cCompareEq32(void)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 == iVar3) {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 1;
  }
  else {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareEqF @ 0000b810  (116 bytes) */

void cCompareEqF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar4 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmpeq(*puVar1,uVar4);
  if (iVar2 == 0) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareNEq8 @ 0000b884  (112 bytes) */

void cCompareNEq8(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (cVar1 == *pcVar2) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareNEq16 @ 0000b8f4  (112 bytes) */

void cCompareNEq16(void)

{
  short sVar1;
  short *psVar2;
  undefined1 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (sVar1 == *psVar2) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareNEq32 @ 0000b964  (104 bytes) */

void cCompareNEq32(void)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 == iVar3) {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 0;
  }
  else {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareNEqF @ 0000b9cc  (116 bytes) */

void cCompareNEqF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar4 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmpeq(*puVar1,uVar4);
  if (iVar2 == 0) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareLtEq8 @ 0000ba40  (112 bytes) */

void cCompareLtEq8(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (*pcVar2 < cVar1) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareLtEq16 @ 0000bab0  (112 bytes) */

void cCompareLtEq16(void)

{
  short sVar1;
  short *psVar2;
  undefined1 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (*psVar2 < sVar1) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareLtEq32 @ 0000bb20  (104 bytes) */

void cCompareLtEq32(void)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (*piVar1 < iVar3) {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 0;
  }
  else {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareLtEqF @ 0000bb88  (116 bytes) */

void cCompareLtEqF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar4 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmpge(*puVar1,uVar4);
  if (iVar2 == 0) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareGtEq8 @ 0000bbfc  (112 bytes) */

void cCompareGtEq8(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if (cVar1 < *pcVar2) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareGtEq16 @ 0000bc6c  (112 bytes) */

void cCompareGtEq16(void)

{
  short sVar1;
  short *psVar2;
  undefined1 *puVar3;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  psVar2 = (short *)PrimParPointer();
  if (sVar1 < *psVar2) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareGtEq32 @ 0000bcdc  (104 bytes) */

void cCompareGtEq32(void)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  if (iVar3 < *piVar1) {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 0;
  }
  else {
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareGtEqF @ 0000bd44  (116 bytes) */

void cCompareGtEqF(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar4 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  iVar2 = __aeabi_fcmple(*puVar1,uVar4);
  if (iVar2 == 0) {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 0;
  }
  else {
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareSelect8 @ 0000bdb8  (124 bytes) */

void cCompareSelect8(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  char *pcVar4;
  undefined1 *puVar5;
  
  pcVar4 = (char *)PrimParPointer();
  cVar1 = *pcVar4;
  puVar5 = (undefined1 *)PrimParPointer();
  uVar2 = *puVar5;
  puVar5 = (undefined1 *)PrimParPointer();
  uVar3 = *puVar5;
  if (cVar1 == '\0') {
    puVar5 = (undefined1 *)PrimParPointer();
    *puVar5 = uVar3;
  }
  else {
    puVar5 = (undefined1 *)PrimParPointer();
    *puVar5 = uVar2;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareSelect16 @ 0000be34  (124 bytes) */

void cCompareSelect16(void)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  char *pcVar4;
  undefined2 *puVar5;
  
  pcVar4 = (char *)PrimParPointer();
  cVar1 = *pcVar4;
  puVar5 = (undefined2 *)PrimParPointer();
  uVar2 = *puVar5;
  puVar5 = (undefined2 *)PrimParPointer();
  uVar3 = *puVar5;
  if (cVar1 == '\0') {
    puVar5 = (undefined2 *)PrimParPointer();
    *puVar5 = uVar3;
  }
  else {
    puVar5 = (undefined2 *)PrimParPointer();
    *puVar5 = uVar2;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareSelect32 @ 0000beb0  (124 bytes) */

void cCompareSelect32(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  puVar3 = (undefined4 *)PrimParPointer();
  uVar4 = *puVar3;
  puVar3 = (undefined4 *)PrimParPointer();
  uVar5 = *puVar3;
  if (cVar1 == '\0') {
    puVar3 = (undefined4 *)PrimParPointer();
    *puVar3 = uVar5;
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    *puVar3 = uVar4;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cCompareSelectF @ 0000bf2c  (124 bytes) */

void cCompareSelectF(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  puVar3 = (undefined4 *)PrimParPointer();
  uVar4 = *puVar3;
  puVar3 = (undefined4 *)PrimParPointer();
  uVar5 = *puVar3;
  if (cVar1 == '\0') {
    puVar3 = (undefined4 *)PrimParPointer();
    *puVar3 = uVar5;
  }
  else {
    puVar3 = (undefined4 *)PrimParPointer();
    *puVar3 = uVar4;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMathAdd8 @ 0000bfa8  (88 bytes) */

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
/* cMathAdd16 @ 0000c000  (96 bytes) */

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
/* cMathAdd32 @ 0000c060  (80 bytes) */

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
/* cMathAddF @ 0000c0b0  (92 bytes) */

void cMathAddF(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = __addsf3(uVar2,*puVar1);
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathSub8 @ 0000c10c  (88 bytes) */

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
/* cMathSub16 @ 0000c164  (96 bytes) */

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
/* cMathSub32 @ 0000c1c4  (80 bytes) */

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
/* cMathSubF @ 0000c214  (92 bytes) */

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
/* cMathMul8 @ 0000c270  (84 bytes) */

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
/* cMathMul16 @ 0000c2c4  (84 bytes) */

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
/* cMathMul32 @ 0000c318  (80 bytes) */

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
/* cMathMulF @ 0000c368  (92 bytes) */

void cMathMulF(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = __mulsf3(uVar2,*puVar1);
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathDiv8 @ 0000c3c4  (156 bytes) */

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
/* cMathDiv16 @ 0000c460  (156 bytes) */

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
/* cMathDiv32 @ 0000c500  (156 bytes) */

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
/* cMathDivF @ 0000c59c  (100 bytes) */

void cMathDivF(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = *puVar1;
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = __divsf3(uVar2,*puVar1);
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cMathOr8 @ 0000c600  (84 bytes) */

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
/* cMathOr16 @ 0000c654  (84 bytes) */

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
/* cMathOr32 @ 0000c6a8  (80 bytes) */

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
/* cMathAnd8 @ 0000c6f8  (84 bytes) */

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
/* cMathAnd16 @ 0000c74c  (84 bytes) */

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
/* cMathAnd32 @ 0000c7a0  (80 bytes) */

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
/* cMathXor8 @ 0000c7f0  (84 bytes) */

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
/* cMathXor16 @ 0000c844  (84 bytes) */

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
/* cMathXor32 @ 0000c898  (80 bytes) */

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
/* cMathRl8 @ 0000c8e8  (88 bytes) */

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
/* cMathRl16 @ 0000c940  (88 bytes) */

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
/* cMathRl32 @ 0000c998  (80 bytes) */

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
/* cMath @ 0000c9e8  (2488 bytes) */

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
    __extendsfdf2(local_38);
    uVar9 = __extendsfdf2(local_34);
    fmod((double)CONCAT44(extraout_s1,uVar9),(double)CONCAT44(extraout_s3,extraout_s2));
    uVar9 = __truncdfsf2(extraout_r0_01,extraout_r1_02);
    *puVar2 = uVar9;
    break;
  case 3:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __extendsfdf2(local_38);
    floor((double)CONCAT44(extraout_s1_00,uVar9));
    uVar9 = __truncdfsf2(extraout_r0_02,extraout_r1_03);
    *puVar2 = uVar9;
    break;
  case 4:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __extendsfdf2(local_38);
    ceil((double)CONCAT44(extraout_s1_01,uVar9));
    uVar9 = __truncdfsf2(extraout_r0_03,extraout_r1_04);
    *puVar2 = uVar9;
    break;
  case 5:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    iVar6 = __aeabi_fcmplt(local_38,0);
    if (iVar6 == 0) {
      puVar2 = (undefined4 *)PrimParPointer();
      uVar9 = __addsf3(local_38,0x3f000000);
      uVar9 = __extendsfdf2(uVar9);
      floor((double)CONCAT44(extraout_s1_03,uVar9));
      uVar9 = __truncdfsf2(extraout_r0_05,extraout_r1_06);
      *puVar2 = uVar9;
    }
    else {
      puVar2 = (undefined4 *)PrimParPointer();
      uVar9 = __aeabi_fsub(local_38,0x3f000000);
      uVar9 = __extendsfdf2(uVar9);
      ceil((double)CONCAT44(extraout_s1_02,uVar9));
      uVar9 = __truncdfsf2(extraout_r0_04,extraout_r1_05);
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
    uVar9 = __extendsfdf2(local_38);
    sqrt((double)CONCAT44(extraout_s1_04,uVar9));
    uVar9 = __truncdfsf2(extraout_r0_06,extraout_r1_07);
    *puVar2 = uVar9;
    break;
  case 9:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __extendsfdf2(local_38);
    log10((double)CONCAT44(extraout_s1_05,uVar9));
    uVar9 = __truncdfsf2(extraout_r0_07,extraout_r1_08);
    *puVar2 = uVar9;
    break;
  case 10:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    puVar2 = (undefined4 *)PrimParPointer();
    uVar9 = __extendsfdf2(local_38);
    log((double)CONCAT44(extraout_s1_06,uVar9));
    uVar9 = __truncdfsf2(extraout_r0_08,extraout_r1_09);
    *puVar2 = uVar9;
    break;
  case 0xb:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    uVar10 = __extendsfdf2(local_38);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0xa1fae711,0x3f91df46);
    local_38 = __truncdfsf2((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    sinf(__x_01);
    local_38 = extraout_r0_09;
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0xc:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    uVar10 = __extendsfdf2(local_38);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0xa1fae711,0x3f91df46);
    local_38 = __truncdfsf2((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    cosf(__x_02);
    local_38 = extraout_r0_10;
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0xd:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    uVar10 = __extendsfdf2(local_38);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0xa1fae711,0x3f91df46);
    local_38 = __truncdfsf2((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    tanf(__x_03);
    local_38 = extraout_r0_11;
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0xe:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    asinf(__x_04);
    uVar10 = __extendsfdf2(extraout_r0_12);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x1a47a9e3,0x404ca5dc);
    local_38 = __truncdfsf2((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0xf:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    acosf(__x_05);
    uVar10 = __extendsfdf2(extraout_r0_13);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x1a47a9e3,0x404ca5dc);
    local_38 = __truncdfsf2((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
    puVar7 = (uint *)PrimParPointer();
    *puVar7 = local_38;
    break;
  case 0x10:
    puVar7 = (uint *)PrimParPointer();
    local_38 = *puVar7;
    atanf(__x_06);
    uVar10 = __extendsfdf2(extraout_r0_14);
    uVar10 = __aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x1a47a9e3,0x404ca5dc);
    local_38 = __truncdfsf2((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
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
    uVar10 = __extendsfdf2(local_38);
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



/* ---------------------------------------------------------------- */
/* cMoveInitBytes @ 0000d418  (108 bytes) */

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
/* cMove8to8 @ 0000d484  (56 bytes) */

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
/* cMove8to16 @ 0000d4bc  (100 bytes) */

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
/* cMove8to32 @ 0000d520  (92 bytes) */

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
/* cMove8toF @ 0000d57c  (124 bytes) */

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
    uVar4 = __divsf3(0,0);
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
/* cMove16to8 @ 0000d5fc  (136 bytes) */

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
/* cMove16to16 @ 0000d684  (56 bytes) */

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
/* cMove16to32 @ 0000d6bc  (92 bytes) */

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
/* cMove16toF @ 0000d718  (124 bytes) */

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
    uVar4 = __divsf3(0,0);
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
/* cMove32to8 @ 0000d798  (136 bytes) */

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
/* cMove32to16 @ 0000d820  (148 bytes) */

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
/* cMove32to32 @ 0000d8bc  (56 bytes) */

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
/* cMove32toF @ 0000d8f4  (120 bytes) */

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
    uVar3 = __divsf3(0,0);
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
/* cMoveFto8 @ 0000d970  (244 bytes) */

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
  uVar6 = __extendsfdf2(local_14);
  uVar5 = (undefined4)((ulonglong)uVar6 >> 0x20);
  iVar3 = __unorddf2((int)uVar6,uVar5,(int)uVar6,uVar5);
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
/* cMoveFto16 @ 0000da6c  (248 bytes) */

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
  uVar6 = __extendsfdf2(local_14);
  uVar5 = (undefined4)((ulonglong)uVar6 >> 0x20);
  iVar3 = __unorddf2((int)uVar6,uVar5,(int)uVar6,uVar5);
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
/* cMoveFto32 @ 0000db6c  (240 bytes) */

void cMoveFto32(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_14;
  
  puVar1 = (undefined4 *)PrimParPointer();
  local_14 = *puVar1;
  uVar4 = __extendsfdf2(local_14);
  uVar3 = (undefined4)((ulonglong)uVar4 >> 0x20);
  iVar2 = __unorddf2((int)uVar4,uVar3,(int)uVar4,uVar3);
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
/* cMoveFtoF @ 0000dc64  (56 bytes) */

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
/* cMoveRead8 @ 0000dc9c  (80 bytes) */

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
/* cMoveRead16 @ 0000dcec  (84 bytes) */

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
/* cMoveRead32 @ 0000dd40  (84 bytes) */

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
/* cMoveReadF @ 0000dd94  (84 bytes) */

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
/* cMoveWrite8 @ 0000dde8  (84 bytes) */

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
/* cMoveWrite16 @ 0000de3c  (88 bytes) */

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
/* cMoveWrite32 @ 0000de94  (88 bytes) */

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
/* cMoveWriteF @ 0000deec  (88 bytes) */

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



/* ---------------------------------------------------------------- */
/* cTimerGetmS @ 0000df44  (112 bytes) */

undefined8 cTimerGetmS(void)

{
  timeval local_14;
  
  gettimeofday(&local_14,(__timezone_ptr_t)0x0);
  return CONCAT44(local_14.tv_usec * 0x10624dd3,
                  local_14.tv_sec * 1000 + (uint)local_14.tv_usec / 1000);
}



/* ---------------------------------------------------------------- */
/* cTimerGetuS @ 0000dfb8  (124 bytes) */

int cTimerGetuS(void)

{
  timeval local_10;
  
  gettimeofday(&local_10,(__timezone_ptr_t)0x0);
  VMInstance._1736_4_ = local_10.tv_sec * 1000000 + local_10.tv_usec;
  return VMInstance._1736_4_;
}



/* ---------------------------------------------------------------- */
/* cTimerWait @ 0000e038  (68 bytes) */

void cTimerWait(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  piVar1 = (int *)PrimParPointer();
  iVar2 = cTimerGetmS();
  *piVar1 = iVar2 + iVar3;
  return;
}



/* ---------------------------------------------------------------- */
/* cTimerReady @ 0000e07c  (112 bytes) */

void cTimerReady(void)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  int local_14;
  
  local_14 = 0x1000;
  iVar1 = GetObjectIp();
  puVar2 = (uint *)PrimParPointer();
  uVar4 = *puVar2;
  uVar3 = cTimerGetmS();
  if (uVar4 <= uVar3) {
    local_14 = 0x100;
  }
  if (local_14 == 0x1000) {
    SetObjectIp(iVar1 + -1);
  }
  SetDispatchStatus(local_14);
  return;
}



/* ---------------------------------------------------------------- */
/* cTimerRead @ 0000e0ec  (96 bytes) */

void cTimerRead(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar2 = cTimerGetmS();
  iVar3 = CurrentProgramId();
  *piVar1 = iVar2 - *(int *)(VMInstance + iVar3 * 0x114 + 0x128);
  return;
}



/* ---------------------------------------------------------------- */
/* cTimerReaduS @ 0000e150  (36 bytes) */

void cTimerReaduS(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = cTimerGetuS();
  *puVar1 = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* CallingObjectId @ 0000e174  (36 bytes) */

undefined2 CallingObjectId(void)

{
  return VMInstance._1698_2_;
}



/* ---------------------------------------------------------------- */
/* CurrentProgramId @ 0000e1a0  (36 bytes) */

undefined2 CurrentProgramId(void)

{
  return VMInstance._286_2_;
}



/* ---------------------------------------------------------------- */
/* ProgramStatus @ 0000e1cc  (84 bytes) */

undefined4 ProgramStatus(ushort param_1)

{
  return *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x150);
}



/* ---------------------------------------------------------------- */
/* ProgramStatusChange @ 0000e224  (156 bytes) */

int ProgramStatusChange(ushort param_1)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x154);
  *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x154) = 0;
  return (int)(char)uVar1;
}



/* ---------------------------------------------------------------- */
/* GetImageStart @ 0000e2c4  (32 bytes) */

undefined4 GetImageStart(void)

{
  return VMInstance._1672_4_;
}



/* ---------------------------------------------------------------- */
/* SetDispatchStatus @ 0000e2e8  (68 bytes) */

void SetDispatchStatus(int param_1)

{
  VMInstance._1752_4_ = param_1;
  if (param_1 != 0x100) {
    VMInstance._1756_4_ = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* SetInstructions @ 0000e330  (52 bytes) */

void SetInstructions(uint param_1)

{
  if (param_1 < 0xc9) {
    VMInstance._1756_4_ = param_1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* AdjustObjectIp @ 0000e368  (52 bytes) */

void AdjustObjectIp(int param_1)

{
  VMInstance._1688_4_ = VMInstance._1688_4_ + param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetObjectIp @ 0000e3a0  (32 bytes) */

undefined4 GetObjectIp(void)

{
  return VMInstance._1688_4_;
}



/* ---------------------------------------------------------------- */
/* SetObjectIp @ 0000e3c4  (40 bytes) */

void SetObjectIp(undefined4 param_1)

{
  VMInstance._1688_4_ = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetTime @ 0000e3f0  (88 bytes) */

int GetTime(void)

{
  int iVar1;
  
  iVar1 = cTimerGetuS();
  return iVar1 - *(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 300);
}



/* ---------------------------------------------------------------- */
/* GetTimeMS @ 0000e450  (24 bytes) */

undefined4 GetTimeMS(void)

{
  undefined4 uVar1;
  
  uVar1 = cTimerGetmS();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* GetTimeUS @ 0000e468  (24 bytes) */

undefined4 GetTimeUS(void)

{
  undefined4 uVar1;
  
  uVar1 = cTimerGetuS();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* CurrentObjectIp @ 0000e480  (48 bytes) */

int CurrentObjectIp(void)

{
  return VMInstance._1688_4_ - VMInstance._1672_4_;
}



/* ---------------------------------------------------------------- */
/* VmPrint @ 0000e4b4  (52 bytes) */

void VmPrint(undefined4 param_1)

{
  if (VMInstance[0x11a] != '\0') {
    printf("%s",param_1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* SetTerminalEnable @ 0000e4f0  (44 bytes) */

void SetTerminalEnable(undefined1 param_1)

{
  VMInstance[0x11a] = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetTerminalEnable @ 0000e520  (40 bytes) */

int GetTerminalEnable(void)

{
  return (int)VMInstance[0x11a];
}



/* ---------------------------------------------------------------- */
/* GetResourcePath @ 0000e54c  (60 bytes) */

void GetResourcePath(undefined4 param_1,char param_2)

{
  cMemoryGetResourcePath(VMInstance._286_2_,param_1,(int)param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* VmMemoryResize @ 0000e590  (72 bytes) */

undefined4 VmMemoryResize(short param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = cMemoryResize(VMInstance._286_2_,(int)param_1,param_2);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* SetVolumePercent @ 0000e5e0  (44 bytes) */

void SetVolumePercent(undefined1 param_1)

{
  VMInstance[0] = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetVolumePercent @ 0000e610  (40 bytes) */

int GetVolumePercent(void)

{
  return (int)VMInstance[0];
}



/* ---------------------------------------------------------------- */
/* SetSleepMinutes @ 0000e63c  (44 bytes) */

void SetSleepMinutes(undefined1 param_1)

{
  VMInstance[1] = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetSleepMinutes @ 0000e66c  (40 bytes) */

int GetSleepMinutes(void)

{
  return (int)VMInstance[1];
}



/* ---------------------------------------------------------------- */
/* SetUiUpdate @ 0000e698  (36 bytes) */

void SetUiUpdate(void)

{
  UiInstance[0x7486] = 1;
  return;
}



/* ---------------------------------------------------------------- */
/* LogErrorNumber @ 0000e6c4  (172 bytes) */

void LogErrorNumber(int param_1)

{
  byte local_9;
  
  if (param_1 != 0) {
    local_9 = VMInstance[0x708] + 1;
    if (7 < local_9) {
      local_9 = 0;
    }
    if (local_9 == VMInstance[0x709]) {
      snprintf(VMInstance + 0x79,0xa0,"\r\n#### %s ####\r\n\n",
               s_TOO_MANY_ERRORS_TO_BUFFER_0002641f + 1);
      VmPrint(0x4a20d);
    }
    else {
      *(int *)(VMInstance + (VMInstance[0x708] + 0x1ba) * 4) = param_1;
      VMInstance[0x708] = local_9;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* LogErrorNumberExists @ 0000e780  (176 bytes) */

char LogErrorNumberExists(int param_1)

{
  char local_a;
  byte local_9;
  
  local_a = '\0';
  local_9 = VMInstance[0x709];
  while ((local_9 != VMInstance[0x708] && (local_a == '\0'))) {
    if (*(int *)(VMInstance + (local_9 + 0x1ba) * 4) == param_1) {
      local_a = '\x01';
    }
    else {
      local_9 = local_9 + 1;
      if (7 < local_9) {
        local_9 = 0;
      }
    }
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* LogErrorGet @ 0000e834  (144 bytes) */

undefined4 LogErrorGet(void)

{
  undefined4 local_c;
  
  local_c = 0;
  if (VMInstance[0x708] != VMInstance[0x709]) {
    local_c = *(undefined4 *)(VMInstance + (VMInstance[0x709] + 0x1ba) * 4);
    VMInstance[0x709] = VMInstance[0x709] + 1;
    if (7 < VMInstance[0x709]) {
      VMInstance[0x709] = 0;
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* CleanLogErrors @ 0000e8c8  (44 bytes) */

void CleanLogErrors(void)

{
  VMInstance[0x708] = 0;
  VMInstance[0x709] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* ExecuteByteCode @ 0000e8f8  (692 bytes) */

undefined4 ExecuteByteCode(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  undefined4 uVar2;
  uint uVar3;
  
  VMInstance._1700_4_ = VMInstance._1688_4_;
  VMInstance._1704_4_ = VMInstance._1676_4_;
  VMInstance._1708_4_ = VMInstance._1692_4_;
  VMInstance._1712_4_ = VMInstance._1752_4_;
  VMInstance._1716_4_ = VMInstance._1756_4_;
  UiInstance[0x744f] = UiInstance[0x744f] & 0xf7;
  VMInstance._1676_4_ = param_2;
  VMInstance._1688_4_ = param_1;
  VMInstance._1692_4_ = param_3;
  while ((uVar2 = VMInstance._1752_4_, *(char *)VMInstance._1688_4_ != '\n' &&
         ((UiInstance[0x744f] & 8) == 0))) {
    VMInstance._1752_4_ = 0x100;
    VMInstance._1756_4_ = 200;
    while ((VMInstance._1756_4_ != 0 && (*(char *)VMInstance._1688_4_ != '\n'))) {
      VMInstance._1756_4_ = VMInstance._1756_4_ + -1;
      bVar1 = *(byte *)VMInstance._1688_4_;
      VMInstance._1688_4_ = VMInstance._1688_4_ + 1;
      (*(code *)(&PrimDispatchTabel)[bVar1])();
    }
    VMInstance._1748_4_ = GetTimeMS();
    if (1 < (uint)(VMInstance._1748_4_ - VMInstance._1740_4_)) {
      VMInstance._1740_4_ = VMInstance._1740_4_ + (VMInstance._1748_4_ - VMInstance._1740_4_);
      cComUpdate();
      cSoundUpdate();
    }
    uVar3 = VMInstance._1748_4_ - VMInstance._1744_4_;
    if (9 < uVar3) {
      VMInstance._1744_4_ = VMInstance._1744_4_ + uVar3;
      usleep(10);
      cInputUpdate(uVar3 & 0xffff);
      cUiUpdate(uVar3 & 0xffff);
    }
  }
  UiInstance[0x744f] = UiInstance[0x744f] & 0xf7;
  VMInstance._1756_4_ = VMInstance._1716_4_;
  VMInstance._1752_4_ = VMInstance._1712_4_;
  VMInstance._1692_4_ = VMInstance._1708_4_;
  VMInstance._1676_4_ = VMInstance._1704_4_;
  VMInstance._1688_4_ = VMInstance._1700_4_;
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* PrimParPointer @ 0000ebbc  (1596 bytes) */

ushort * PrimParPointer(void)

{
  char cVar1;
  ushort *puVar2;
  ushort *puVar3;
  byte bVar4;
  ushort *local_10;
  byte local_9;
  
  local_10 = (ushort *)(VMInstance + 0x6e0);
  local_9 = *(byte *)VMInstance._1688_4_;
  puVar2 = (ushort *)(VMInstance._1688_4_ + 1);
  VMInstance._1764_2_ = 0xffff;
  if ((char)local_9 < '\0') {
    if ((local_9 & 0x40) == 0) {
      if ((local_9 & 0x20) == 0) {
        puVar3 = puVar2;
        switch(local_9 & 7) {
        case 0:
        case 4:
          VMInstance._1688_4_ = puVar2;
          do {
            cVar1 = *(char *)VMInstance._1688_4_;
            puVar3 = (ushort *)(VMInstance._1688_4_ + 1);
            local_10 = puVar2;
            VMInstance._1688_4_ = VMInstance._1688_4_ + 1;
          } while (cVar1 != '\0');
          break;
        case 1:
          VMInstance._1760_4_ = ZEXT14(*(byte *)puVar2);
          puVar3 = (ushort *)(VMInstance._1688_4_ + 2);
          if ((*(byte *)puVar2 & 0x80) != 0) {
            VMInstance._1760_4_ = ~((uint)~(VMInstance._1760_4_ << 0x18) >> 0x18);
          }
          break;
        case 2:
          VMInstance._1760_4_ = ZEXT24(*puVar2);
          puVar3 = (ushort *)(VMInstance._1688_4_ + 3);
          if ((*puVar2 & 0x8000) != 0) {
            VMInstance._1760_4_ = ~((uint)~(VMInstance._1760_4_ << 0x10) >> 0x10);
          }
          break;
        case 3:
          VMInstance._1760_4_ = *(undefined4 *)puVar2;
          puVar3 = (ushort *)(VMInstance._1688_4_ + 5);
        }
      }
      else {
        VMInstance._1760_4_ = ZEXT14(*(byte *)puVar2);
        puVar3 = (ushort *)(VMInstance._1688_4_ + 2);
        if ((VMInstance._1760_4_ != 0) && ((uint)VMInstance._1760_4_ < 0x20)) {
          VMInstance._1760_4_ =
               *(int *)(VMInstance +
                       ((uint)(ushort)VMInstance._286_2_ * 0x45 + VMInstance._1760_4_ + 0x5e) * 4 +
                       4) +
               (*(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x130) -
               (int)puVar3);
          local_10 = (ushort *)(VMInstance + 0x6e0);
        }
      }
    }
    else {
      bVar4 = local_9 & 7;
      if (bVar4 == 2) {
        VMInstance._1760_4_ = ZEXT24(*puVar2);
        puVar2 = (ushort *)(VMInstance._1688_4_ + 3);
      }
      else if (bVar4 == 3) {
        VMInstance._1760_4_ = *(undefined4 *)puVar2;
        puVar2 = (ushort *)(VMInstance._1688_4_ + 5);
      }
      else if (bVar4 == 1) {
        VMInstance._1760_4_ = ZEXT14(*(byte *)puVar2);
        puVar2 = (ushort *)(VMInstance._1688_4_ + 2);
      }
      VMInstance._1688_4_ = puVar2;
      puVar3 = (ushort *)VMInstance._1688_4_;
      if ((local_9 & 0x20) == 0) {
        local_10 = (ushort *)(VMInstance._1692_4_ + VMInstance._1760_4_);
      }
      else {
        local_10 = (ushort *)(VMInstance._1676_4_ + VMInstance._1760_4_);
      }
    }
    VMInstance._1688_4_ = puVar3;
    if ((local_9 & 0x10) == 0) {
      if ((local_9 & 8) != 0) {
        local_10 = *(ushort **)local_10;
        VMInstance._1760_4_ = local_10;
      }
    }
    else {
      VMInstance._1764_2_ = *local_10;
      cMemoryArraryPointer(VMInstance._286_2_,(int)(short)VMInstance._1764_2_,&local_10);
    }
  }
  else if ((local_9 & 0x40) == 0) {
    VMInstance._1760_4_ = local_9 & 0x3f;
    VMInstance._1688_4_ = puVar2;
    if ((local_9 & 0x20) != 0) {
      VMInstance._1760_4_ = ~(~((uint)local_9 << 0x1a) >> 0x1a);
    }
  }
  else {
    VMInstance._1760_4_ = local_9 & 0x1f;
    if ((local_9 & 0x20) == 0) {
      local_10 = (ushort *)(VMInstance._1692_4_ + VMInstance._1760_4_);
      VMInstance._1688_4_ = puVar2;
    }
    else {
      local_10 = (ushort *)(VMInstance._1676_4_ + VMInstance._1760_4_);
      VMInstance._1688_4_ = puVar2;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* PrimParAdvance @ 0000f21c  (548 bytes) */

void PrimParAdvance(void)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  
  bVar3 = *(byte *)VMInstance._1688_4_;
  iVar2 = VMInstance._1688_4_ + 1;
  if ((char)bVar3 < '\0') {
    if ((bVar3 & 0x40) == 0) {
      if ((bVar3 & 0x20) == 0) {
        iVar1 = iVar2;
        switch(bVar3 & 7) {
        case 0:
        case 4:
          do {
            VMInstance._1688_4_ = iVar1;
            iVar1 = VMInstance._1688_4_ + 1;
            iVar2 = VMInstance._1688_4_ + 1;
          } while (*(char *)VMInstance._1688_4_ != '\0');
          break;
        case 1:
          iVar2 = VMInstance._1688_4_ + 2;
          break;
        case 2:
          iVar2 = VMInstance._1688_4_ + 3;
          break;
        case 3:
          iVar2 = VMInstance._1688_4_ + 5;
        }
      }
      else {
        iVar2 = VMInstance._1688_4_ + 2;
      }
    }
    else {
      bVar3 = bVar3 & 7;
      if (bVar3 == 2) {
        iVar2 = VMInstance._1688_4_ + 3;
      }
      else if (bVar3 == 3) {
        iVar2 = VMInstance._1688_4_ + 5;
      }
      else if (bVar3 == 1) {
        iVar2 = VMInstance._1688_4_ + 2;
      }
    }
  }
  VMInstance._1688_4_ = iVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* CopyParsToLocals @ 0000f458  (900 bytes) */

void CopyParsToLocals(ushort param_1)

{
  byte bVar1;
  undefined4 uVar2;
  char *pcVar3;
  byte *pbVar4;
  bool bVar5;
  byte *local_20;
  char *local_1c;
  char local_16;
  char *local_14;
  uint local_10;
  char local_9;
  
  uVar2 = VMInstance._1688_4_;
  pcVar3 = (char *)(*(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x130) +
                   *(int *)(VMInstance._1680_4_ + (uint)param_1 * 0xc));
  local_1c = *(char **)(*(int *)(VMInstance._1684_4_ + (uint)param_1 * 4) + 4);
  local_16 = *pcVar3;
  pbVar4 = (byte *)(pcVar3 + 1);
  while (local_20 = pbVar4, bVar5 = local_16 != '\0', local_16 = local_16 + -1, bVar5) {
    bVar1 = *local_20;
    pbVar4 = local_20 + 1;
    local_14 = (char *)PrimParPointer();
    if ((char)bVar1 < '\0') {
      switch(bVar1 & 7) {
      case 0:
        *local_1c = *local_14;
        local_1c = local_1c + 1;
        break;
      case 1:
        *(undefined2 *)((uint)(local_1c + 1) & 0xfffffffe) = *(undefined2 *)local_14;
        local_1c = (char *)((undefined2 *)((uint)(local_1c + 1) & 0xfffffffe) + 1);
        break;
      case 2:
        *(undefined4 *)((uint)(local_1c + 3) & 0xfffffffc) = *(undefined4 *)local_14;
        local_1c = (char *)((undefined4 *)((uint)(local_1c + 3) & 0xfffffffc) + 1);
        break;
      case 3:
        *(undefined4 *)((uint)(local_1c + 3) & 0xfffffffc) = *(undefined4 *)local_14;
        local_1c = (char *)((undefined4 *)((uint)(local_1c + 3) & 0xfffffffc) + 1);
        break;
      case 4:
        local_9 = '\x01';
        for (local_10 = (uint)*pbVar4; local_10 != 0; local_10 = local_10 - 1) {
          if (local_9 != '\0') {
            local_9 = *local_14;
          }
          *local_1c = local_9;
          local_14 = local_14 + 1;
          local_1c = local_1c + 1;
        }
        local_1c[-1] = '\0';
        pbVar4 = local_20 + 2;
      }
    }
    else if ((bVar1 & 0x40) != 0) {
      switch(bVar1 & 7) {
      case 0:
        local_1c = local_1c + 1;
        break;
      case 1:
        local_1c = (char *)(((uint)(local_1c + 1) & 0xfffffffe) + 2);
        break;
      case 2:
        local_1c = (char *)(((uint)(local_1c + 3) & 0xfffffffc) + 4);
        break;
      case 3:
        local_1c = (char *)(((uint)(local_1c + 3) & 0xfffffffc) + 4);
        break;
      case 4:
        local_1c = local_1c + *pbVar4;
        pbVar4 = local_20 + 2;
      }
    }
  }
  **(undefined4 **)(VMInstance._1684_4_ + (uint)param_1 * 4) = local_20;
  VMInstance._1688_4_ = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* CopyLocalsToPars @ 0000f80c  (948 bytes) */

void CopyLocalsToPars(ushort param_1)

{
  byte bVar1;
  undefined4 uVar2;
  char *pcVar3;
  byte *pbVar4;
  bool bVar5;
  byte *local_20;
  char *local_1c;
  char local_16;
  char *local_14;
  uint local_10;
  char local_9;
  
  uVar2 = VMInstance._1688_4_;
  VMInstance._1688_4_ = **(undefined4 **)(VMInstance._1684_4_ + (uint)param_1 * 4);
  pcVar3 = (char *)(*(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x130) +
                   *(int *)(VMInstance._1680_4_ + (uint)(ushort)VMInstance._1698_2_ * 0xc));
  local_1c = *(char **)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 4);
  local_16 = *pcVar3;
  pbVar4 = (byte *)(pcVar3 + 1);
  while (local_20 = pbVar4, bVar5 = local_16 != '\0', local_16 = local_16 + -1, bVar5) {
    bVar1 = *local_20;
    pbVar4 = local_20 + 1;
    local_14 = (char *)PrimParPointer();
    if ((bVar1 & 0x40) == 0) {
      if ((char)bVar1 < '\0') {
        switch(bVar1 & 7) {
        case 0:
          local_1c = local_1c + 1;
          break;
        case 1:
          local_1c = (char *)(((uint)(local_1c + 1) & 0xfffffffe) + 2);
          break;
        case 2:
          local_1c = (char *)(((uint)(local_1c + 3) & 0xfffffffc) + 4);
          break;
        case 3:
          local_1c = (char *)(((uint)(local_1c + 3) & 0xfffffffc) + 4);
          break;
        case 4:
          local_1c = local_1c + *pbVar4;
          pbVar4 = local_20 + 2;
        }
      }
    }
    else {
      switch(bVar1 & 7) {
      case 0:
        *local_14 = *local_1c;
        local_1c = local_1c + 1;
        break;
      case 1:
        *(undefined2 *)local_14 = *(undefined2 *)((uint)(local_1c + 1) & 0xfffffffe);
        local_1c = (char *)((undefined2 *)((uint)(local_1c + 1) & 0xfffffffe) + 1);
        break;
      case 2:
        *(undefined4 *)local_14 = *(undefined4 *)((uint)(local_1c + 3) & 0xfffffffc);
        local_1c = (char *)((undefined4 *)((uint)(local_1c + 3) & 0xfffffffc) + 1);
        break;
      case 3:
        *(undefined4 *)local_14 = *(undefined4 *)((uint)(local_1c + 3) & 0xfffffffc);
        local_1c = (char *)((undefined4 *)((uint)(local_1c + 3) & 0xfffffffc) + 1);
        break;
      case 4:
        local_9 = '\x01';
        for (local_10 = (uint)*pbVar4; local_10 != 0; local_10 = local_10 - 1) {
          if (local_9 != '\0') {
            local_9 = *local_1c;
          }
          *local_14 = local_9;
          local_14 = local_14 + 1;
          local_1c = local_1c + 1;
        }
        local_14[-1] = '\0';
        pbVar4 = local_20 + 2;
      }
    }
  }
  **(undefined4 **)(VMInstance._1684_4_ + (uint)param_1 * 4) = VMInstance._1688_4_;
  VMInstance._1688_4_ = uVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectReset @ 0000fbf4  (172 bytes) */

void ObjectReset(ushort param_1)

{
  **(int **)(VMInstance._1684_4_ + (uint)param_1 * 4) =
       VMInstance._1672_4_ + *(int *)(VMInstance._1680_4_ + (uint)param_1 * 0xc);
  *(undefined2 *)(*(int *)(VMInstance._1684_4_ + (uint)param_1 * 4) + 10) =
       *(undefined2 *)(VMInstance._1680_4_ + (uint)param_1 * 0xc + 6);
  return;
}



/* ---------------------------------------------------------------- */
/* GetAmountOfRamForImage @ 0000fca4  (428 bytes) */

int GetAmountOfRamForImage(int param_1)

{
  int local_14;
  ushort local_e;
  
  for (local_e = 1; local_e <= *(ushort *)(param_1 + 10); local_e = local_e + 1) {
  }
  local_14 = (*(int *)(param_1 + 0xc) + 3U & 0xfffffffc) + (*(ushort *)(param_1 + 10) + 1) * 4;
  for (local_e = 1; local_e <= *(ushort *)(param_1 + 10); local_e = local_e + 1) {
    local_14 = *(int *)(param_1 + (uint)local_e * 0xc + 0xc) + (local_14 + 3U & 0xfffffffc) + 0xc;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* ProgramReset @ 0000fe50  (3168 bytes) */

uint ProgramReset(ushort param_1,int param_2,int param_3,char param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  ushort local_14;
  char local_12;
  char local_11;
  
  local_20 = 2;
  *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x150) = 0x40;
  *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x154) = 0x40;
  *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x158) = 2;
  if (param_2 != 0) {
    local_18 = GetAmountOfRamForImage(param_2);
    iVar1 = cMemoryOpen(param_1,local_18,&local_24);
    if (iVar1 == 0) {
      if (param_4 == '\x01') {
        *(undefined2 *)(VMInstance + (uint)param_1 * 0x114 + 0x1fc) = 1;
      }
      else {
        *(undefined2 *)(VMInstance + (uint)param_1 * 0x114 + 0x1fc) = 0;
      }
      *(int *)(VMInstance + (uint)param_1 * 0x114 + 0x130) = param_2;
      local_11 = VMInstance[0x11a];
      iVar1 = cValidateProgram(param_1,param_2,(uint)param_1 * 0x114 + 0x4a310,
                               (int)VMInstance[0x11a]);
      if (iVar1 == 0) {
        for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
          *(undefined1 *)(local_24 + local_1c) = 0;
        }
        for (local_12 = '\0'; local_12 < '\x04'; local_12 = local_12 + '\x01') {
          *(undefined4 *)(VMInstance + (local_12 + 7) * 8 + (uint)param_1 * 0x114 + 0x124) = 0;
          *(undefined4 *)(VMInstance + (local_12 + 7) * 8 + (uint)param_1 * 0x114 + 0x128) = 0;
        }
        *(undefined2 *)(VMInstance + (uint)param_1 * 0x114 + 0x14c) = *(undefined2 *)(param_2 + 10);
        *(int *)(VMInstance + (uint)param_1 * 0x114 + 0x134) = local_24;
        if (param_3 == 0) {
          *(int *)(VMInstance + (uint)param_1 * 0x114 + 0x138) = local_24;
        }
        else {
          *(int *)(VMInstance + (uint)param_1 * 0x114 + 0x138) = param_3;
        }
        uVar3 = local_24 + *(int *)(param_2 + 0xc) + 3U & 0xfffffffc;
        *(uint *)(VMInstance + (uint)param_1 * 0x114 + 0x140) = uVar3;
        local_24 = uVar3 + (*(ushort *)(VMInstance + (uint)param_1 * 0x114 + 0x14c) + 1) * 4;
        *(int *)(VMInstance + (uint)param_1 * 0x114 + 0x13c) = param_2 + 4;
        for (local_14 = 1; local_14 <= *(ushort *)(VMInstance + (uint)param_1 * 0x114 + 0x14c);
            local_14 = local_14 + 1) {
          uVar3 = local_24 + 3U & 0xfffffffc;
          *(uint *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) + (uint)local_14 * 4) =
               uVar3;
          **(int **)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) + (uint)local_14 * 4) =
               param_2 + *(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x13c) +
                                 (uint)local_14 * 0xc);
          *(undefined2 *)
           (*(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) + (uint)local_14 * 4) + 10
           ) = *(undefined2 *)
                (*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x13c) + (uint)local_14 * 0xc + 6);
          if ((*(short *)(*(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) +
                                  (uint)local_14 * 4) + 10) == 0) && (local_14 < 2)) {
            if (param_4 == '\x02') {
              *(undefined1 *)
               (*(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) + (uint)local_14 * 4)
               + 8) = 0x20;
            }
            else {
              *(undefined1 *)
               (*(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) + (uint)local_14 * 4)
               + 8) = 0x10;
            }
          }
          else {
            *(undefined1 *)
             (*(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) + (uint)local_14 * 4) +
             8) = 0x40;
          }
          *(undefined1 *)
           (*(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) + (uint)local_14 * 4) + 9)
               = 0;
          if (*(short *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x13c) + (uint)local_14 * 0xc
                        + 4) == 0) {
            *(int *)(*(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) +
                             (uint)local_14 * 4) + 4) =
                 *(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) + (uint)local_14 * 4)
                 + 0xc;
          }
          else {
            *(int *)(*(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) +
                             (uint)local_14 * 4) + 4) =
                 *(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x140) +
                         (uint)*(ushort *)
                                (*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x13c) +
                                 (uint)local_14 * 0xc + 4) * 4) + 0xc;
          }
          local_24 = uVar3 + *(int *)(*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x13c) +
                                      (uint)local_14 * 0xc + 8) + 0xc;
        }
        *(undefined2 *)(VMInstance + (uint)param_1 * 0x114 + 0x14e) = 1;
        *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x150) = 0x10;
        *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x154) = 0x10;
        *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x158) = 1;
        local_20 = 0;
        if (param_1 == 1) {
          if (VMInstance._1732_2_ == 0) {
            local_20 = 0;
            uVar3 = cUiOpen();
            local_20 = local_20 | uVar3;
            uVar3 = cOutputOpen();
            local_20 = local_20 | uVar3;
            uVar3 = cInputOpen();
            local_20 = local_20 | uVar3;
            uVar3 = cComOpen();
            local_20 = local_20 | uVar3;
            uVar3 = cSoundOpen();
            local_20 = local_20 | uVar3;
          }
          VMInstance._1732_2_ = VMInstance._1732_2_ + 1;
        }
        *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x120) = 0;
        uVar2 = GetTimeMS();
        *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x128) = uVar2;
        uVar2 = cTimerGetuS();
        *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 300) = uVar2;
      }
      else if (param_1 != 2) {
        LogErrorNumber(0x13);
      }
    }
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* ProgramEnd @ 00010ab8  (696 bytes) */

void ProgramEnd(ushort param_1)

{
  int iVar1;
  
  if (*(int *)(VMInstance + (uint)param_1 * 0x114 + 0x150) != 0x40) {
    iVar1 = cTimerGetuS();
    *(int *)(VMInstance + (uint)param_1 * 0x114 + 0x124) =
         iVar1 - *(int *)(VMInstance + (uint)param_1 * 0x114 + 300);
    *(undefined2 *)(VMInstance + (uint)param_1 * 0x114 + 0x14c) = 0;
    *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x150) = 0x40;
    *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x154) = 0x40;
    if ((param_1 != 0) && (param_1 != VMInstance._286_2_)) {
      *(int *)(VMInstance + (uint)param_1 * 0x114 + 0x120) =
           *(int *)(VMInstance + (uint)param_1 * 0x114 + 0x120) + VMInstance._1668_4_;
    }
    if (param_1 == 1) {
      if (VMInstance._1732_2_ != 0) {
        VMInstance._1732_2_ = VMInstance._1732_2_ + -1;
      }
      if (VMInstance._1732_2_ == 0) {
        cSoundClose();
        cComClose();
        cInputClose();
        cOutputClose();
        cUiClose();
      }
    }
    cMemoryClose(param_1);
    if (param_1 == VMInstance._286_2_) {
      SetDispatchStatus(0x2000);
    }
    *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x158) = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ProgramInit @ 00010d7c  (300 bytes) */

void ProgramInit(void)

{
  int iVar1;
  
  if (((ushort)VMInstance._286_2_ < 5) &&
     ((iVar1 = (uint)(ushort)VMInstance._286_2_ * 0x114,
      *(int *)(VMInstance + iVar1 + 0x150) == 0x10 || (*(int *)(VMInstance + iVar1 + 0x150) == 0x20)
      ))) {
    VMInstance._1676_4_ = *(undefined4 *)(VMInstance + iVar1 + 0x138);
    VMInstance._1672_4_ = *(undefined4 *)(VMInstance + iVar1 + 0x130);
    VMInstance._1680_4_ = *(undefined4 *)(VMInstance + iVar1 + 0x13c);
    VMInstance._1684_4_ = *(undefined4 *)(VMInstance + iVar1 + 0x140);
    VMInstance._1696_2_ = *(undefined2 *)(VMInstance + iVar1 + 0x14c);
    VMInstance._1698_2_ = *(undefined2 *)(VMInstance + iVar1 + 0x14e);
    VMInstance._1688_4_ = *(undefined4 *)(VMInstance + iVar1 + 0x144);
    VMInstance._1692_4_ = *(undefined4 *)(VMInstance + iVar1 + 0x148);
    VMInstance._1668_4_ = 0;
    VMInstance._1728_2_ = *(undefined2 *)(VMInstance + iVar1 + 0x1fc);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ProgramExit @ 00010eb8  (316 bytes) */

void ProgramExit(void)

{
  int iVar1;
  
  if ((ushort)VMInstance._286_2_ < 5) {
    iVar1 = (uint)(ushort)VMInstance._286_2_ * 0x114;
    *(undefined4 *)(VMInstance + iVar1 + 0x138) = VMInstance._1676_4_;
    *(undefined4 *)(VMInstance + iVar1 + 0x130) = VMInstance._1672_4_;
    *(undefined4 *)(VMInstance + iVar1 + 0x13c) = VMInstance._1680_4_;
    *(undefined4 *)(VMInstance + iVar1 + 0x140) = VMInstance._1684_4_;
    *(undefined2 *)(VMInstance + iVar1 + 0x14c) = VMInstance._1696_2_;
    *(undefined2 *)(VMInstance + iVar1 + 0x14e) = VMInstance._1698_2_;
    *(undefined4 *)(VMInstance + iVar1 + 0x144) = VMInstance._1688_4_;
    *(undefined4 *)(VMInstance + iVar1 + 0x148) = VMInstance._1692_4_;
    *(int *)(VMInstance + iVar1 + 0x120) =
         *(int *)(VMInstance + iVar1 + 0x120) + VMInstance._1668_4_;
    *(undefined2 *)(VMInstance + iVar1 + 0x1fc) = VMInstance._1728_2_;
    VMInstance._1668_4_ = 0;
    *(undefined2 *)(VMInstance + iVar1 + 0x1fc) = VMInstance._1728_2_;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ProgramExec @ 00011004  (312 bytes) */

int ProgramExec(void)

{
  int local_10;
  ushort local_a;
  
  local_10 = 4;
  local_a = 0;
  while ((local_a < 5 && (local_10 == 4))) {
    if (*(int *)(VMInstance + (uint)local_a * 0x114 + 0x150) != 0x40) {
      local_10 = 0;
    }
    local_a = local_a + 1;
  }
  if (local_10 == 0) {
    do {
      VMInstance._286_2_ = VMInstance._286_2_ + 1;
      if (4 < (ushort)VMInstance._286_2_) {
        VMInstance._286_2_ = 0;
      }
    } while (*(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x150) == 0x40);
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* ObjectInit @ 00011144  (300 bytes) */

undefined4 ObjectInit(void)

{
  undefined4 local_c;
  
  local_c = 0x200;
  if (((VMInstance._1698_2_ != 0) && ((ushort)VMInstance._1698_2_ <= (ushort)VMInstance._1696_2_))
     && (*(char *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 8) ==
         '\x10')) {
    VMInstance._1688_4_ =
         **(undefined4 **)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4);
    VMInstance._1692_4_ =
         *(undefined4 *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 4);
    local_c = 0x100;
  }
  if ((VMInstance._286_2_ == 0) || (VMInstance._286_2_ == 4)) {
    VMInstance._1756_4_ = 0x14;
  }
  else {
    VMInstance._1756_4_ = 200;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* ObjectExit @ 0001127c  (228 bytes) */

void ObjectExit(void)

{
  if ((((VMInstance._1698_2_ != 0) && ((ushort)VMInstance._1698_2_ <= (ushort)VMInstance._1696_2_))
      && (*(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x150) != 0x40)) &&
     (*(char *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 8) == '\x10'
     )) {
    **(undefined4 **)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) =
         VMInstance._1688_4_;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectExec @ 0001136c  (364 bytes) */

int ObjectExec(void)

{
  int local_10;
  ushort local_a;
  
  local_10 = 0;
  local_a = 0;
  if ((VMInstance._286_2_ == 0) && (VMInstance._612_4_ != 0x40)) {
    if ((2 < (ushort)VMInstance._1696_2_) && (VMInstance._336_4_ != 0x40)) {
      if (VMInstance._1698_2_ == 2) {
        VMInstance._1698_2_ = 3;
      }
      else {
        VMInstance._1698_2_ = 2;
      }
    }
  }
  else {
    do {
      VMInstance._1698_2_ = VMInstance._1698_2_ + 1;
      if ((ushort)VMInstance._1696_2_ < (ushort)VMInstance._1698_2_) {
        VMInstance._1698_2_ = 1;
      }
      local_a = local_a + 1;
      if ((ushort)VMInstance._1696_2_ < local_a) {
        local_10 = 4;
      }
    } while ((local_10 == 0) &&
            (*(char *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 8) !=
             '\x10'));
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* ObjectEnQueue @ 000114e4  (240 bytes) */

void ObjectEnQueue(ushort param_1)

{
  if ((param_1 != 0) && (param_1 <= (ushort)VMInstance._1696_2_)) {
    *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)param_1 * 4) + 8) = 0x10;
    **(int **)(VMInstance._1684_4_ + (uint)param_1 * 4) =
         VMInstance._1672_4_ + *(int *)(VMInstance._1680_4_ + (uint)param_1 * 0xc);
    *(undefined2 *)(*(int *)(VMInstance._1684_4_ + (uint)param_1 * 4) + 10) =
         *(undefined2 *)(VMInstance._1680_4_ + (uint)param_1 * 0xc + 6);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectDeQueue @ 000115d8  (140 bytes) */

void ObjectDeQueue(ushort param_1)

{
  if ((param_1 != 0) && (param_1 <= (ushort)VMInstance._1696_2_)) {
    **(undefined4 **)(VMInstance._1684_4_ + (uint)param_1 * 4) = VMInstance._1688_4_;
    *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)param_1 * 4) + 8) = 0x40;
    SetDispatchStatus(0x200);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* CheckSdcard @ 00011668  (780 bytes) */

int CheckSdcard(undefined1 *param_1,undefined4 *param_2,undefined4 *param_3,char param_4)

{
  int iVar1;
  undefined4 uVar2;
  statvfs local_174;
  char acStack_12b [250];
  undefined1 auStack_31 [32];
  undefined1 local_11;
  undefined4 local_10;
  uint local_c;
  
  local_11 = 0;
  *param_1 = 0;
  *param_2 = 0;
  *param_3 = 0;
  local_c = VMInstance._1748_4_ - VMInstance._1824_4_;
  if (((499 < local_c) || (VMInstance._1824_4_ == 0)) || (param_4 != '\0')) {
    VMInstance._1824_4_ = VMInstance._1824_4_ + local_c;
    iVar1 = cMemoryGetMediaName(&DAT_0001b568,auStack_31);
    if (iVar1 == 0) {
      if (VMInstance[0x724] == '\0') {
        VMInstance[0x724] = '\x01';
        snprintf(acStack_12b,0xfa,"ln -s /media/card %s &> /dev/null","../prjs/SD_Card");
        system(acStack_12b);
        sync();
        *param_1 = 1;
      }
      snprintf(acStack_12b,0xfa,"/media/card");
      statvfs(acStack_12b,&local_174);
      local_10 = __floatunsisf(local_174.f_blocks);
      uVar2 = __addsf3(local_10,0x447fc000);
      local_10 = __divsf3(uVar2,0x44800000);
      uVar2 = __floatunsisf(local_174.f_bsize);
      local_10 = __mulsf3(local_10,uVar2);
      VMInstance._1816_4_ = __aeabi_f2iz(local_10);
      local_10 = __floatunsisf(local_174.f_bavail);
      uVar2 = __addsf3(local_10,0x447fc000);
      local_10 = __divsf3(uVar2,0x44800000);
      uVar2 = __floatunsisf(local_174.f_bsize);
      local_10 = __mulsf3(local_10,uVar2);
      VMInstance._1820_4_ = __aeabi_f2iz(local_10);
    }
    else {
      if (VMInstance[0x724] == '\x01') {
        VMInstance[0x724] = '\0';
        snprintf(acStack_12b,0xfa,"rm -r %s &> /dev/null","../prjs/SD_Card");
        system(acStack_12b);
        *param_1 = 1;
      }
      VMInstance._1816_4_ = 0;
      VMInstance._1820_4_ = 0;
    }
  }
  *param_2 = VMInstance._1816_4_;
  *param_3 = VMInstance._1820_4_;
  return (int)VMInstance[0x724];
}



/* ---------------------------------------------------------------- */
/* CheckUsbstick @ 00011998  (100 bytes) */

undefined4 CheckUsbstick(undefined1 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_1 = 0;
  *param_2 = 0;
  *param_3 = 0;
  return 0;
}



/* ---------------------------------------------------------------- */
/* mSchedInit @ 000119fc  (1972 bytes) */

uint mSchedInit(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  size_t sVar3;
  uint uVar4;
  timeval local_1ac;
  char local_1a3 [5];
  undefined1 local_19e;
  char acStack_a4 [120];
  undefined4 local_2c;
  undefined1 auStack_28 [4];
  undefined1 auStack_24 [7];
  char local_1d;
  uint local_1c;
  ushort local_16;
  undefined1 *local_14;
  short local_e;
  int local_c;
  
  local_1c = 0;
  VMInstance[0x26e4] = 0;
  VMInstance[0x26e5] = 0;
  local_1ac.tv_sec = 0;
  local_1ac.tv_usec = 0;
  settimeofday(&local_1ac,(timezone *)0x0);
  for (local_e = 0; local_e < 0x100; local_e = local_e + 1) {
    if ((&PrimDispatchTabel)[local_e] == (undefined *)0x0) {
      (&PrimDispatchTabel)[local_e] = Error;
    }
  }
  iVar2 = mkdir("../sys/settings",0x1ff);
  if (iVar2 == 0) {
    chmod("../sys/settings",0x1ff);
  }
  CheckUsbstick(&local_1d,auStack_24,auStack_28,0);
  CheckSdcard(&local_1d,auStack_24,auStack_28,0);
  local_1d = '\0';
  snprintf(acStack_a4,0x78,"%s/%s%s","../sys/settings","WiFi",".rtf");
  local_c = open(acStack_a4,0x241,0x1a4);
  if (2 < local_c) {
    memcpy(local_1a3,&DAT_0001b5ec,3);
    sVar3 = strlen(local_1a3);
    write(local_c,local_1a3,sVar3);
    close(local_c);
  }
  local_1d = '\0';
  snprintf(acStack_a4,0x78,"%s/%s%s","../sys/settings","Bluetooth",".rtf");
  local_c = open(acStack_a4,0);
  if (local_c < 3) {
    local_c = open(acStack_a4,0x241,0x1a4);
    if (2 < local_c) {
      memcpy(local_1a3,&DAT_0001b5ec,3);
      sVar3 = strlen(local_1a3);
      write(local_c,local_1a3,sVar3);
      close(local_c);
    }
  }
  else {
    close(local_c);
  }
  local_1d = '\0';
  snprintf(acStack_a4,0x78,"%s/%s%s","../sys/settings","Sleep",".rtf");
  local_c = open(acStack_a4,0);
  if (2 < local_c) {
    local_1a3[0] = '\0';
    read(local_c,local_1a3,0xff);
    iVar2 = sscanf(local_1a3,"%f",&local_2c);
    if (iVar2 < 1) {
      local_19e = 0;
      iVar2 = strcmp(local_1a3,"never");
      if (iVar2 == 0) {
        SetSleepMinutes(0);
        local_1d = '\x01';
      }
    }
    else {
      iVar2 = __aeabi_fcmpge(local_2c,0);
      if ((iVar2 != 0) && (iVar2 = __aeabi_fcmple(local_2c,0x42fe0000), iVar2 != 0)) {
        cVar1 = __aeabi_f2iz(local_2c);
        SetSleepMinutes((int)cVar1);
        local_1d = '\x01';
      }
    }
    close(local_c);
  }
  if (local_1d == '\0') {
    local_c = open(acStack_a4,0x241,0x1a4);
    if (2 < local_c) {
      SetSleepMinutes(0x1e);
      sprintf(local_1a3,"%dmin\t",0x1e);
      sVar3 = strlen(local_1a3);
      write(local_c,local_1a3,sVar3);
      close(local_c);
    }
  }
  local_1d = '\0';
  snprintf(acStack_a4,0x78,"%s/%s%s","../sys/settings","Volume",".rtf");
  local_c = open(acStack_a4,0);
  if (2 < local_c) {
    local_1a3[0] = '\0';
    read(local_c,local_1a3,0xff);
    iVar2 = sscanf(local_1a3,"%f",&local_2c);
    if (((0 < iVar2) && (iVar2 = __aeabi_fcmpge(local_2c,0), iVar2 != 0)) &&
       (iVar2 = __aeabi_fcmple(local_2c,0x42c80000), iVar2 != 0)) {
      cVar1 = __aeabi_f2iz(local_2c);
      SetVolumePercent((int)cVar1);
      local_1d = '\x01';
    }
    close(local_c);
  }
  if (local_1d == '\0') {
    SetVolumePercent(100);
    local_c = open(acStack_a4,0x241,0x1a4);
    if (2 < local_c) {
      sprintf(local_1a3,"%d%%\t",100);
      sVar3 = strlen(local_1a3);
      write(local_c,local_1a3,sVar3);
      close(local_c);
    }
  }
  VMInstance._1732_2_ = 0;
  uVar4 = cOutputInit();
  local_1c = uVar4 | local_1c;
  uVar4 = cInputInit();
  local_1c = uVar4 | local_1c;
  uVar4 = cUiInit();
  local_1c = uVar4 | local_1c;
  uVar4 = cMemoryInit();
  local_1c = uVar4 | local_1c;
  uVar4 = cComInit();
  local_1c = uVar4 | local_1c;
  uVar4 = cSoundInit();
  local_1c = uVar4 | local_1c;
  cValidateInit();
  for (local_16 = 0; local_16 < 5; local_16 = local_16 + 1) {
    *(undefined4 *)(VMInstance + (uint)local_16 * 0x114 + 0x150) = 0x40;
    *(undefined4 *)(VMInstance + (uint)local_16 * 0x114 + 0x154) = 0;
  }
  SetTerminalEnable(0);
  VMInstance._1730_2_ = 0;
  VmPrint("\r\n\n\n\n\n\nLMS2012 VM STARTED\r\n{\r\n");
  VMInstance._286_2_ = 4;
  local_14 = &UiImage;
  DAT_000263fc = 0x28;
  openlog("LMS2012",8,8);
  syslog(6,"VM Started");
  if (param_1 < 2) {
    snprintf(VMInstance + 2,0x77,"ui");
  }
  else {
    snprintf(VMInstance + 2,0x77,"%s",*(undefined4 *)(param_2 + 4));
  }
  ProgramReset(VMInstance._286_2_,&UiImage,0x4a196,0);
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* mSchedCtrl @ 00012230  (1376 bytes) */

int mSchedCtrl(char *param_1)

{
  byte bVar1;
  undefined4 uVar2;
  uint uVar3;
  byte *pbVar4;
  int local_14;
  
  local_14 = 2;
  if (VMInstance._1752_4_ != 0x200) {
    ProgramInit();
  }
  uVar2 = ObjectInit();
  SetDispatchStatus(uVar2);
  VMInstance[0x26e5] = VMInstance[0x26e5] | (byte)(0x80 >> ((ushort)VMInstance._286_2_ & 0xff));
  while (VMInstance._1756_4_ != 0) {
    if (VMInstance._1728_2_ == 0) {
      VMInstance._1756_4_ = VMInstance._1756_4_ + -1;
      bVar1 = *(byte *)VMInstance._1688_4_;
      VMInstance._1688_4_ = VMInstance._1688_4_ + 1;
      (*(code *)(&PrimDispatchTabel)[bVar1])();
      VMInstance._1668_4_ = VMInstance._1668_4_ + 1;
    }
    else {
      Monitor();
    }
  }
  VMInstance._1748_4_ = GetTimeMS();
  if (1 < (uint)(VMInstance._1748_4_ - VMInstance._1740_4_)) {
    VMInstance._1740_4_ = VMInstance._1740_4_ + (VMInstance._1748_4_ - VMInstance._1740_4_);
    cComUpdate();
    cSoundUpdate();
  }
  uVar3 = VMInstance._1748_4_ - VMInstance._1744_4_;
  if (9 < uVar3) {
    VMInstance._1744_4_ = VMInstance._1744_4_ + uVar3;
    usleep(10);
    cInputUpdate(uVar3 & 0xffff);
    cUiUpdate(uVar3 & 0xffff);
    if (VMInstance._1730_2_ != 0) {
      if ((uVar3 & 0xffff) < (uint)(ushort)VMInstance._1730_2_) {
        VMInstance._1730_2_ = VMInstance._1730_2_ - (short)uVar3;
      }
      else {
        TstClose();
      }
    }
  }
  if (VMInstance._1752_4_ == 0x8000) {
    if (VMInstance._286_2_ == 0) {
      snprintf(VMInstance + 0x79,0xa0,"UI FAIL BREAK just before %lu!\r\n",
               VMInstance._1688_4_ - VMInstance._304_4_);
      VmPrint(0x4a20d);
      LogErrorNumber(0x12);
      *param_1 = '\x01';
    }
    else {
      if (VMInstance._286_2_ != 2) {
        UiInstance[0x7483] = UiInstance[0x7483] | 0x10;
      }
      snprintf(VMInstance + 0x79,0xa0,"}\r\nPROGRAM \"%d\" FAIL BREAK just before %lu!\r\n",
               (uint)(ushort)VMInstance._286_2_,
               VMInstance._1688_4_ -
               *(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x130));
      VmPrint(0x4a20d);
      ProgramEnd(VMInstance._286_2_);
      *(undefined4 *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x158) = 2;
    }
  }
  else {
    if (VMInstance._1752_4_ == 0x800) {
      if (VMInstance._286_2_ != 2) {
        LogErrorNumber(0x16);
      }
      pbVar4 = (byte *)(VMInstance._1688_4_ + -1);
      snprintf(VMInstance + 0x79,0xa0,"\r\n%4u [%2d] ",
               ((uint)pbVar4 & 0xffff) - (VMInstance._1672_4_ & 0xffff) & 0xffff,
               (uint)(ushort)VMInstance._1698_2_);
      VmPrint(0x4a20d);
      snprintf(VMInstance + 0x79,0xa0,"VM       ERROR    [0x%02X]\r\n",(uint)*pbVar4);
      VmPrint(0x4a20d);
      *(undefined4 *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x158) = 2;
    }
    ObjectExit();
    local_14 = ObjectExec();
    if (local_14 == 4) {
      ProgramExit();
      ProgramEnd(VMInstance._286_2_);
      VMInstance._1752_4_ = 0x100;
    }
    else if (VMInstance._1752_4_ != 0x200) {
      ProgramExit();
    }
  }
  if (VMInstance._1752_4_ != 0x200) {
    local_14 = ProgramExec();
  }
  if (*param_1 == '\x01') {
    local_14 = 2;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* mSchedExit @ 000127c4  (272 bytes) */

uint mSchedExit(void)

{
  uint uVar1;
  char acStack_106 [250];
  uint local_c;
  
  local_c = 0;
  VmPrint("}\r\nVM STOPPED\r\n\n");
  if (VMInstance[0x724] == '\x01') {
    sync();
    VMInstance[0x724] = '\0';
    snprintf(acStack_106,0xfa,"rm -r %s &> /dev/null","../prjs/SD_Card");
    system(acStack_106);
  }
  uVar1 = cValidateExit();
  local_c = uVar1 | local_c;
  uVar1 = cSoundExit();
  local_c = uVar1 | local_c;
  uVar1 = cComExit();
  local_c = uVar1 | local_c;
  uVar1 = cMemoryExit();
  local_c = uVar1 | local_c;
  uVar1 = cUiExit();
  local_c = uVar1 | local_c;
  uVar1 = cInputExit();
  local_c = uVar1 | local_c;
  uVar1 = cOutputExit();
  local_c = uVar1 | local_c;
  closelog();
  return local_c;
}



/* ---------------------------------------------------------------- */
/* main @ 000128e4  (140 bytes) */

int main(undefined4 param_1,undefined4 param_2)

{
  char local_d;
  int local_c;
  
  local_c = 2;
  do {
    local_d = '\0';
    local_c = mSchedInit(param_1,param_2);
    if (local_c == 0) {
      do {
        local_c = mSchedCtrl(&local_d);
      } while (local_c == 0);
      local_c = mSchedExit();
    }
  } while (local_d != '\0');
  return local_c;
}



/* ---------------------------------------------------------------- */
/* Error @ 00012970  (104 bytes) */

void Error(void)

{
  ProgramEnd(VMInstance._286_2_);
  *(undefined4 *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x158) = 2;
  SetDispatchStatus(0x800);
  return;
}



/* ---------------------------------------------------------------- */
/* Nop @ 000129e0  (20 bytes) */

void Nop(void)

{
  return;
}



/* ---------------------------------------------------------------- */
/* ProgramStop @ 000129f4  (132 bytes) */

void ProgramStop(void)

{
  short *psVar1;
  short local_a;
  
  psVar1 = (short *)PrimParPointer();
  local_a = *psVar1;
  if (local_a == 0) {
    local_a = 5;
    do {
      local_a = local_a + -1;
      ProgramEnd(local_a);
    } while (local_a != 0);
  }
  else {
    if (local_a == -1) {
      local_a = CurrentProgramId();
    }
    ProgramEnd(local_a);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ProgramStart @ 00012a78  (316 bytes) */

void ProgramStart(void)

{
  undefined1 uVar1;
  ushort uVar2;
  short sVar3;
  ushort *puVar4;
  undefined4 *puVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  
  puVar4 = (ushort *)PrimParPointer();
  uVar2 = *puVar4;
  PrimParPointer();
  puVar5 = (undefined4 *)PrimParPointer();
  uVar7 = *puVar5;
  puVar6 = (undefined1 *)PrimParPointer();
  uVar1 = *puVar6;
  if (*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x150) == 0x40) {
    sVar3 = CurrentProgramId();
    if ((sVar3 == 2) || (sVar3 == 3)) {
      if ((VMInstance._612_4_ == 0x40) && (VMInstance._1440_4_ == 0x40)) {
        ProgramReset(uVar2,uVar7,0,uVar1);
      }
    }
    else {
      ProgramReset(uVar2,uVar7,0,uVar1);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectStop @ 00012bb8  (32 bytes) */

void ObjectStop(void)

{
  undefined2 *puVar1;
  
  puVar1 = (undefined2 *)PrimParPointer();
  ObjectDeQueue(*puVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectStart @ 00012bd8  (32 bytes) */

void ObjectStart(void)

{
  undefined2 *puVar1;
  
  puVar1 = (undefined2 *)PrimParPointer();
  ObjectEnQueue(*puVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectTrig @ 00012bf8  (208 bytes) */

void ObjectTrig(void)

{
  ushort uVar1;
  ushort *puVar2;
  int iVar3;
  
  puVar2 = (ushort *)PrimParPointer();
  uVar1 = *puVar2;
  *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 8) = 0x20;
  if (*(short *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 10) != 0) {
    iVar3 = *(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4);
    *(short *)(iVar3 + 10) = *(short *)(iVar3 + 10) + -1;
    if (*(short *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 10) == 0) {
      ObjectReset(uVar1);
      ObjectEnQueue(uVar1);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectWait @ 00012ccc  (108 bytes) */

void ObjectWait(void)

{
  undefined4 uVar1;
  ushort *puVar2;
  
  uVar1 = VMInstance._1688_4_;
  puVar2 = (ushort *)PrimParPointer();
  if (*(char *)(*(int *)(VMInstance._1684_4_ + (uint)*puVar2 * 4) + 8) != '@') {
    VMInstance._1688_4_ = uVar1 + -1;
    SetDispatchStatus(0x1000);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectReturn @ 00012d3c  (428 bytes) */

void ObjectReturn(void)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 10);
  VMInstance._1692_4_ = *(undefined4 *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 4);
  CopyLocalsToPars(uVar1);
  **(undefined4 **)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) =
       VMInstance._1688_4_;
  *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 8) = 0x40;
  if (*(char *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 9) != '\0')
  {
    *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 9) = 0;
    SetDispatchStatus(0x200);
  }
  VMInstance._1698_2_ = uVar1;
  *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 8) = 0x10;
  VMInstance._1688_4_ =
       **(undefined4 **)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4);
  VMInstance._1692_4_ =
       *(undefined4 *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 4);
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectCall @ 00012ef0  (440 bytes) */

void ObjectCall(void)

{
  ushort uVar1;
  int iVar2;
  ushort *puVar3;
  
  iVar2 = GetObjectIp();
  puVar3 = (ushort *)PrimParPointer();
  uVar1 = *puVar3;
  if (*(char *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 8) == '@') {
    PrimParPointer();
    ObjectReset(uVar1);
    *(undefined2 *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 10) = VMInstance._1698_2_;
    CopyParsToLocals(uVar1);
    **(undefined4 **)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) =
         VMInstance._1688_4_;
    *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 8) =
         0x80;
    VMInstance._1698_2_ = uVar1;
    *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 8) = 0x10;
    VMInstance._1688_4_ =
         **(undefined4 **)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4);
    VMInstance._1692_4_ =
         *(undefined4 *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 4);
  }
  else {
    SetObjectIp(iVar2 + -1);
    SetDispatchStatus(0x1000);
    *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)uVar1 * 4) + 9) = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectEnd @ 000130b0  (260 bytes) */

void ObjectEnd(void)

{
  **(int **)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) =
       *(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x130) +
       *(int *)(*(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x13c) +
               (uint)(ushort)VMInstance._1698_2_ * 0xc);
  *(undefined1 *)(*(int *)(VMInstance._1684_4_ + (uint)(ushort)VMInstance._1698_2_ * 4) + 8) = 0x40;
  SetDispatchStatus(0x200);
  return;
}



/* ---------------------------------------------------------------- */
/* Sleep @ 000131c0  (20 bytes) */

void Sleep(void)

{
  SetDispatchStatus(0x400);
  return;
}



/* ---------------------------------------------------------------- */
/* ProgramInfo @ 000131d4  (1340 bytes) */

void ProgramInfo(void)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 *puVar4;
  ushort *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  short *psVar9;
  
  puVar4 = (undefined1 *)PrimParPointer();
  uVar1 = *puVar4;
  puVar5 = (ushort *)PrimParPointer();
  uVar2 = *puVar5;
  switch(uVar1) {
  case 0:
    puVar5 = (ushort *)PrimParPointer();
    uVar3 = *puVar5;
    if (((uVar3 != 0) && (uVar3 <= *(ushort *)(VMInstance + (uint)uVar2 * 0x114 + 0x14c))) &&
       (*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x150) != 0x40)) {
      *(undefined1 *)
       (*(int *)(*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x140) + (uint)uVar3 * 4) + 8) = 0x40;
    }
    break;
  default:
    SetDispatchStatus(0x8000);
    break;
  case 4:
    puVar5 = (ushort *)PrimParPointer();
    uVar3 = *puVar5;
    if (((uVar3 != 0) && (uVar3 <= *(ushort *)(VMInstance + (uint)uVar2 * 0x114 + 0x14c))) &&
       (*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x150) != 0x40)) {
      if (uVar3 == 1) {
        uVar7 = GetTimeMS();
        *(undefined4 *)(VMInstance + (uint)uVar2 * 0x114 + 0x128) = uVar7;
        uVar7 = cTimerGetuS();
        *(undefined4 *)(VMInstance + (uint)uVar2 * 0x114 + 300) = uVar7;
      }
      *(undefined1 *)
       (*(int *)(*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x140) + (uint)uVar3 * 4) + 8) = 0x10;
      **(int **)(*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x140) + (uint)uVar3 * 4) =
           *(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x130) +
           *(int *)(*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x13c) + (uint)uVar3 * 0xc);
      *(undefined2 *)
       (*(int *)(*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x140) + (uint)uVar3 * 4) + 10) =
           *(undefined2 *)
            (*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x13c) + (uint)uVar3 * 0xc + 6);
    }
    break;
  case 0x16:
    puVar4 = (undefined1 *)PrimParPointer();
    *puVar4 = (char)*(undefined4 *)(VMInstance + (uint)uVar2 * 0x114 + 0x150);
    break;
  case 0x17:
    puVar6 = (undefined4 *)PrimParPointer();
    uVar7 = __floatunsisf(*(undefined4 *)(VMInstance + (uint)uVar2 * 0x114 + 0x120));
    uVar7 = __mulsf3(uVar7,0x49742400);
    uVar8 = __floatunsisf(*(undefined4 *)(VMInstance + (uint)uVar2 * 0x114 + 0x124));
    uVar7 = __divsf3(uVar7,uVar8);
    uVar7 = __aeabi_f2iz(uVar7);
    *puVar6 = uVar7;
    break;
  case 0x18:
    puVar4 = (undefined1 *)PrimParPointer();
    *puVar4 = (char)*(undefined4 *)(VMInstance + (uint)uVar2 * 0x114 + 0x158);
    break;
  case 0x19:
    psVar9 = (short *)PrimParPointer();
    SetInstructions((int)*psVar9);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* DefLabel @ 00013780  (16 bytes) */

void DefLabel(void)

{
  PrimParPointer();
  return;
}



/* ---------------------------------------------------------------- */
/* Probe @ 00013790  (740 bytes) */

void Probe(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  int *piVar4;
  uint *puVar5;
  int param5;
  byte *local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  puVar3 = (ushort *)PrimParPointer();
  uVar1 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  uVar2 = *puVar3;
  piVar4 = (int *)PrimParPointer();
  param5 = *piVar4;
  puVar5 = (uint *)PrimParPointer();
  local_14 = *puVar5;
  if (*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x150) != 0x40) {
    if (uVar2 == 0) {
      local_18 = *(byte **)(VMInstance + (uint)uVar1 * 0x114 + 0x138);
      local_c = *(uint *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x130) + 0xc);
    }
    else {
      local_18 = *(byte **)(*(int *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x140) +
                                    (uint)uVar2 * 4) + 4);
      local_c = *(uint *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x13c) + (uint)uVar2 * 0xc + 8
                         );
    }
    local_18 = (byte *)((int)local_18 + param5);
    if (local_14 == 0) {
      local_14 = local_c;
    }
    if (local_14 != 0) {
      snprintf(VMInstance + 0x79,0xa0,"    PROBE  Prg=%d Obj=%d Offs=%ld Lng=%ld\r\n    {\r\n  ",
               (uint)uVar1,(uint)uVar2,param5,local_14);
      VmPrint(0x4a20d);
      local_10 = 0;
      while( true ) {
        if (local_14 <= local_10) break;
        if (local_c <= local_10) break;
        if (0x3ff < local_10) break;
        if ((local_10 & 0xf) == 0) {
          snprintf(VMInstance + 0x79,0xa0,"    %08lX ",param5 + local_10);
          VmPrint(0x4a20d);
        }
        snprintf(VMInstance + 0x79,0xa0,"%02X ",(uint)*local_18);
        VmPrint(0x4a20d);
        if ((local_10 & 0xf) == 0xf) {
          if (local_10 < local_14 - 1) {
            VmPrint("\r\n    ");
          }
        }
        local_18 = local_18 + 1;
        local_10 = local_10 + 1;
      }
      VmPrint("\r\n    }\r\n");
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* Do @ 00013a94  (196 bytes) */

void Do(void)

{
  short sVar1;
  short *psVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  psVar2 = (short *)PrimParPointer();
  sVar1 = *psVar2;
  puVar3 = (undefined4 *)PrimParPointer();
  uVar5 = *puVar3;
  puVar3 = (undefined4 *)PrimParPointer();
  uVar6 = *puVar3;
  iVar4 = ProgramStatus(sVar1);
  if (iVar4 != 0x40) {
    ProgramEnd(sVar1);
  }
  iVar4 = ProgramStatus(sVar1);
  if (((iVar4 == 0x40) && (iVar4 = ProgramReset(sVar1,uVar5,uVar6,0), iVar4 != 0)) && (sVar1 != 2))
  {
    LogErrorNumber(0x14);
  }
  cUiAlive();
  return;
}



/* ---------------------------------------------------------------- */
/* BreakPoint @ 00013b58  (516 bytes) */

void BreakPoint(void)

{
  byte bVar1;
  byte bVar2;
  double param4;
  undefined4 uVar3;
  byte *pbVar4;
  
  pbVar4 = (byte *)(VMInstance._1688_4_ + -1);
  bVar1 = *pbVar4;
  if (*(int *)(VMInstance + ((bVar1 & 3) + 7) * 8 + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x128
              ) != 0) {
    VMInstance._1688_4_ = pbVar4;
    *pbVar4 = (byte)*(undefined4 *)
                     (VMInstance +
                     ((bVar1 & 3) + 7) * 8 + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x128);
  }
  if ((bVar1 & 3) == 3) {
    cUiTestpin(1);
    cUiTestpin(0);
  }
  else {
    uVar3 = __floatunsisf(*(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x120) +
                          VMInstance._1668_4_);
    param4 = (double)__extendsfdf2(uVar3);
    snprintf(VMInstance + 0x79,0xa0,"\r\nBREAKPOINT #%d (%.0f)",bVar1 & 3,param4);
    VmPrint(0x4a20d);
    VMInstance._1728_2_ = 1;
  }
  bVar2 = *(byte *)VMInstance._1688_4_;
  VMInstance._1688_4_ = VMInstance._1688_4_ + 1;
  (*(code *)(&PrimDispatchTabel)[bVar2])();
  *pbVar4 = bVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* BreakSet @ 00013d70  (896 bytes) */

void BreakSet(void)

{
  char cVar1;
  ushort uVar2;
  ushort *puVar3;
  char *pcVar4;
  int *piVar5;
  int iVar6;
  
  puVar3 = (ushort *)PrimParPointer();
  uVar2 = *puVar3;
  pcVar4 = (char *)PrimParPointer();
  cVar1 = *pcVar4;
  piVar5 = (int *)PrimParPointer();
  iVar6 = *piVar5;
  if ((cVar1 < '\x04') && (*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x150) != 0x40)) {
    if (iVar6 == 0) {
      if ((*(int *)(VMInstance + (cVar1 + 7) * 8 + (uint)uVar2 * 0x114 + 0x124) != 0) &&
         (*(int *)(VMInstance + (cVar1 + 7) * 8 + (uint)uVar2 * 0x114 + 0x128) != 0)) {
        *(char *)(*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x130) +
                 *(int *)(VMInstance + (cVar1 + 7) * 8 + (uint)uVar2 * 0x114 + 0x124)) =
             (char)*(undefined4 *)(VMInstance + (cVar1 + 7) * 8 + (uint)uVar2 * 0x114 + 0x128);
      }
      *(undefined4 *)(VMInstance + (cVar1 + 7) * 8 + (uint)uVar2 * 0x114 + 0x124) = 0;
      *(undefined4 *)(VMInstance + (cVar1 + 7) * 8 + (uint)uVar2 * 0x114 + 0x128) = 0;
    }
    else {
      *(int *)(VMInstance + (cVar1 + 7) * 8 + (uint)uVar2 * 0x114 + 0x124) = iVar6;
      *(uint *)(VMInstance + (cVar1 + 7) * 8 + (uint)uVar2 * 0x114 + 0x128) =
           (uint)*(byte *)(*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x130) + iVar6);
      *(char *)(*(int *)(VMInstance + (uint)uVar2 * 0x114 + 0x130) + iVar6) = cVar1 + -0x78;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* Random @ 000140f4  (188 bytes) */

void Random(void)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  short local_a;
  
  psVar3 = (short *)PrimParPointer();
  sVar1 = *psVar3;
  psVar3 = (short *)PrimParPointer();
  sVar2 = *psVar3;
  iVar4 = rand();
  local_a = (short)iVar4;
  if (local_a < 0) {
    local_a = -local_a;
  }
  iVar5 = (int)local_a * ((int)sVar2 - (int)sVar1) + 0x3fff;
  psVar3 = (short *)PrimParPointer(iVar4,iVar5 * -0x7ffefffd);
  *psVar3 = (short)(iVar5 / 0x7fff) + sVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* Info @ 000141b4  (592 bytes) */

void Info(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  size_t sVar4;
  char *pcVar5;
  char local_1a;
  char local_19;
  char *local_18;
  
  puVar3 = (undefined1 *)PrimParPointer();
  switch(*puVar3) {
  case 1:
    pcVar5 = (char *)PrimParPointer();
    LogErrorNumber((int)*pcVar5);
    break;
  case 2:
    puVar3 = (undefined1 *)PrimParPointer();
    uVar2 = LogErrorGet();
    *puVar3 = uVar2;
    break;
  case 3:
    pcVar5 = (char *)PrimParPointer();
    cVar1 = *pcVar5;
    pcVar5 = (char *)PrimParPointer();
    local_19 = *pcVar5;
    local_18 = (char *)PrimParPointer();
    if (-1 < (short)VMInstance._1764_2_) {
      if (cVar1 < '\"') {
        sVar4 = strlen(s_TOO_MANY_ERRORS_TO_BUFFER_0002641f + cVar1 * 0x20 + 1);
        local_1a = (char)sVar4 + '\x01';
      }
      else {
        local_1a = '\n';
      }
      if ((local_1a < local_19) || (local_19 == -1)) {
        local_19 = local_1a;
      }
      local_18 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,(int)local_19);
    }
    if ((local_18 != (char *)0x0) && (*local_18 = '\0', cVar1 != '\0')) {
      if (cVar1 < '\"') {
        snprintf(local_18,(int)local_19,"%s",s_TOO_MANY_ERRORS_TO_BUFFER_0002641f + cVar1 * 0x20 + 1
                );
      }
      else {
        snprintf(local_18,(int)local_19,"Number %02d",(int)cVar1);
      }
    }
    break;
  case 4:
    puVar3 = (undefined1 *)PrimParPointer();
    uVar2 = GetVolumePercent();
    *puVar3 = uVar2;
    break;
  case 5:
    pcVar5 = (char *)PrimParPointer();
    SetVolumePercent((int)*pcVar5);
    break;
  case 6:
    puVar3 = (undefined1 *)PrimParPointer();
    uVar2 = GetSleepMinutes();
    *puVar3 = uVar2;
    break;
  case 7:
    pcVar5 = (char *)PrimParPointer();
    SetSleepMinutes((int)*pcVar5);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* Strings @ 00014434  (2996 bytes) */

void Strings(void)

{
  double param5;
  undefined1 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  size_t sVar4;
  short *psVar5;
  undefined4 *puVar6;
  int *piVar7;
  char *pcVar8;
  undefined4 uVar9;
  int iVar10;
  int param3;
  undefined8 uVar11;
  char acStack_444 [1024];
  undefined4 local_44;
  undefined1 local_3d;
  char *local_3c;
  char *local_38;
  char *local_34;
  short local_2e;
  size_t local_2c;
  size_t local_28;
  char local_23;
  char local_22;
  char local_21;
  
  puVar1 = (undefined1 *)PrimParPointer();
  local_3d = *puVar1;
  switch(local_3d) {
  case 1:
    local_3c = (char *)PrimParPointer();
    puVar2 = (undefined2 *)PrimParPointer();
    sVar4 = strlen(local_3c);
    *puVar2 = (short)sVar4;
    break;
  case 2:
    local_3c = (char *)PrimParPointer();
    local_38 = (char *)PrimParPointer();
    local_34 = (char *)PrimParPointer();
    if (-1 < (short)VMInstance._1764_2_) {
      local_2c = strlen(local_3c);
      sVar4 = strlen(local_38);
      local_2c = local_2c + sVar4 + 1;
      if (0 < (int)local_2c) {
        local_34 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,local_2c);
      }
    }
    if (local_34 != (char *)0x0) {
      sprintf(local_34,"%s%s",local_3c,local_38);
    }
    break;
  case 3:
    local_3c = (char *)PrimParPointer();
    local_38 = (char *)PrimParPointer();
    iVar3 = strcmp(local_3c,local_38);
    if (iVar3 == 0) {
      puVar1 = (undefined1 *)PrimParPointer();
      *puVar1 = 1;
    }
    else {
      puVar1 = (undefined1 *)PrimParPointer();
      *puVar1 = 0;
    }
    break;
  case 5:
    local_3c = (char *)PrimParPointer();
    local_34 = (char *)PrimParPointer();
    if (-1 < (short)VMInstance._1764_2_) {
      local_2c = strlen(local_3c);
      local_2c = local_2c + 1;
      if (0 < (int)local_2c) {
        local_34 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,local_2c);
      }
    }
    if (local_34 != (char *)0x0) {
      strcpy(local_34,local_3c);
    }
    break;
  case 6:
    puVar6 = (undefined4 *)PrimParPointer();
    local_44 = *puVar6;
    pcVar8 = (char *)PrimParPointer();
    local_22 = *pcVar8;
    pcVar8 = (char *)PrimParPointer();
    local_21 = *pcVar8;
    local_34 = (char *)PrimParPointer();
    if (-1 < (short)VMInstance._1764_2_) {
      if (local_22 < '\0') {
        local_2c = -(int)local_22;
      }
      else {
        local_2c = (size_t)local_22;
      }
      local_2c = local_2c + 2;
      if (0 < (int)local_2c) {
        local_34 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,local_2c);
      }
    }
    if (local_34 != (char *)0x0) {
      uVar11 = __extendsfdf2(local_44);
      uVar9 = (undefined4)((ulonglong)uVar11 >> 0x20);
      iVar3 = __unorddf2((int)uVar11,uVar9,(int)uVar11,uVar9);
      pcVar8 = local_34;
      if (iVar3 == 0) {
        if (local_22 < '\0') {
          local_22 = -local_22;
          iVar3 = (int)local_22;
          iVar10 = (int)local_21;
          uVar11 = __extendsfdf2(local_44);
          snprintf(pcVar8,iVar3 + 1,"%.*f",iVar10,(int)uVar11,(int)((ulonglong)uVar11 >> 0x20));
        }
        else {
          iVar3 = (int)local_22;
          param3 = (int)local_22;
          iVar10 = (int)local_21;
          param5 = (double)__extendsfdf2(local_44);
          snprintf(pcVar8,iVar3 + 1,"%*.*f",param3,iVar10,param5);
        }
        if (local_21 != '\0') {
          sVar4 = strlen(local_34);
          for (local_22 = (char)sVar4;
              (local_22 != '\0' && ((local_34[local_22] == '0' || (local_34[local_22] == '\0'))));
              local_22 = local_22 + -1) {
            local_34[local_22] = '\0';
          }
          if (local_34[local_22] == '.') {
            local_34[local_22] = '\0';
          }
        }
      }
      else {
        if (local_22 < '\0') {
          for (local_23 = '\0'; (local_23 < '\x04' && (local_23 < -local_22));
              local_23 = local_23 + '\x01') {
            local_34[local_23] = '-';
          }
          for (; local_23 < -local_22; local_23 = local_23 + '\x01') {
            local_34[local_23] = ' ';
          }
        }
        else {
          for (local_23 = '\0'; (int)local_23 < local_22 + -4; local_23 = local_23 + '\x01') {
            local_34[local_23] = ' ';
          }
          for (; local_23 < local_22; local_23 = local_23 + '\x01') {
            local_34[local_23] = '-';
          }
        }
        local_34[local_23] = '\0';
      }
    }
    break;
  case 7:
    local_3c = (char *)PrimParPointer();
    for (local_2e = 0; local_3c[local_2e] != '\0'; local_2e = local_2e + 1) {
      if (local_3c[local_2e] == ',') {
        local_3c[local_2e] = '.';
      }
    }
    sscanf(local_3c,"%f",&local_44);
    puVar6 = (undefined4 *)PrimParPointer();
    *puVar6 = local_44;
    break;
  case 8:
    local_3c = (char *)PrimParPointer();
    local_34 = (char *)PrimParPointer();
    if (-1 < (short)VMInstance._1764_2_) {
      local_2c = strlen(local_3c);
      local_2c = local_2c + 1;
      if (0 < (int)local_2c) {
        local_34 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,local_2c);
      }
    }
    if (local_34 != (char *)0x0) {
      for (; *local_3c != '\0'; local_3c = local_3c + 1) {
        if (*local_3c != ' ') {
          *local_34 = *local_3c;
          local_34 = local_34 + 1;
        }
      }
      *local_34 = *local_3c;
    }
    break;
  case 9:
    psVar5 = (short *)PrimParPointer();
    local_2e = *psVar5;
    pcVar8 = (char *)PrimParPointer();
    local_22 = *pcVar8;
    local_34 = (char *)PrimParPointer();
    if ((-1 < (short)VMInstance._1764_2_) && (local_2c = local_22 + 2, 0 < (int)local_2c)) {
      local_34 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,local_2c);
    }
    if (local_34 != (char *)0x0) {
      snprintf(local_34,(int)local_22 + 1,"%0*d",(int)local_22,(int)local_2e);
    }
    break;
  case 10:
    local_3c = (char *)PrimParPointer();
    local_38 = (char *)PrimParPointer();
    local_34 = (char *)PrimParPointer();
    local_28 = strlen(local_38);
    if (-1 < (short)VMInstance._1764_2_) {
      local_2c = strlen(local_3c);
      local_2c = local_2c + 1;
      if (0 < (int)local_2c) {
        local_34 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,local_2c);
      }
    }
    if (local_34 != (char *)0x0) {
      pcVar8 = strstr(local_3c,local_38);
      snprintf(acStack_444,0x400,"%s",pcVar8);
      strcpy(local_34,acStack_444 + (short)local_28);
    }
    break;
  case 0xb:
    puVar6 = (undefined4 *)PrimParPointer();
    local_44 = *puVar6;
    local_3c = (char *)PrimParPointer();
    pcVar8 = (char *)PrimParPointer();
    local_22 = *pcVar8;
    local_34 = (char *)PrimParPointer();
    pcVar8 = local_3c;
    uVar11 = __extendsfdf2(local_44);
    snprintf(acStack_444,0x400,pcVar8,acStack_444,(int)uVar11,(int)((ulonglong)uVar11 >> 0x20));
    if (-1 < (short)VMInstance._1764_2_) {
      local_2c = strlen(acStack_444);
      local_2c = local_2c + 1;
      if (0 < (int)local_2c) {
        local_34 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,local_2c);
      }
      local_22 = (char)local_2c;
    }
    if (local_34 != (char *)0x0) {
      snprintf(local_34,(int)local_22,"%s",acStack_444,(int)uVar11,(int)((ulonglong)uVar11 >> 0x20))
      ;
    }
    break;
  case 0xc:
    piVar7 = (int *)PrimParPointer();
    local_2c = *piVar7;
    local_3c = (char *)PrimParPointer();
    pcVar8 = (char *)PrimParPointer();
    local_22 = *pcVar8;
    local_34 = (char *)PrimParPointer();
    snprintf(acStack_444,0x400,local_3c,local_2c);
    if (-1 < (short)VMInstance._1764_2_) {
      local_2c = strlen(acStack_444);
      local_2c = local_2c + 1;
      if (0 < (int)local_2c) {
        local_34 = (char *)VmMemoryResize((int)(short)VMInstance._1764_2_,local_2c);
      }
      local_22 = (char)local_2c;
    }
    if (local_34 != (char *)0x0) {
      snprintf(local_34,(int)local_22,"%s",acStack_444);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* MemoryWrite @ 00015038  (608 bytes) */

void MemoryWrite(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  int *piVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int local_14;
  uint local_10;
  uint local_c;
  
  puVar3 = (ushort *)PrimParPointer();
  uVar1 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  uVar2 = *puVar3;
  piVar4 = (int *)PrimParPointer();
  iVar7 = *piVar4;
  puVar5 = (uint *)PrimParPointer();
  uVar8 = *puVar5;
  iVar6 = PrimParPointer();
  if (((uVar1 < 5) && (*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x150) != 0x40)) &&
     (uVar2 <= *(ushort *)(VMInstance + (uint)uVar1 * 0x114 + 0x14c))) {
    if (uVar2 == 0) {
      local_14 = *(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x138);
      local_c = *(uint *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x130) + 0xc);
    }
    else {
      local_14 = *(int *)(*(int *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x140) +
                                  (uint)uVar2 * 4) + 4);
      local_c = *(uint *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x13c) + (uint)uVar2 * 0xc + 8
                         );
    }
    for (local_10 = 0; local_10 < uVar8; local_10 = local_10 + 1) {
      if (local_10 + iVar7 < local_c) {
        *(undefined1 *)(local_14 + local_10 + iVar7) = *(undefined1 *)(iVar6 + local_10);
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* MemoryRead @ 0001529c  (628 bytes) */

void MemoryRead(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  int *piVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int local_14;
  uint local_10;
  uint local_c;
  
  puVar3 = (ushort *)PrimParPointer();
  uVar1 = *puVar3;
  puVar3 = (ushort *)PrimParPointer();
  uVar2 = *puVar3;
  piVar4 = (int *)PrimParPointer();
  iVar7 = *piVar4;
  puVar5 = (uint *)PrimParPointer();
  uVar8 = *puVar5;
  iVar6 = PrimParPointer();
  if (((uVar1 < 5) && (*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x150) != 0x40)) &&
     (uVar2 <= *(ushort *)(VMInstance + (uint)uVar1 * 0x114 + 0x14c))) {
    if (uVar2 == 0) {
      local_14 = *(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x138);
      local_c = *(uint *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x130) + 0xc);
    }
    else {
      local_14 = *(int *)(*(int *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x140) +
                                  (uint)uVar2 * 4) + 4);
      local_c = *(uint *)(*(int *)(VMInstance + (uint)uVar1 * 0x114 + 0x13c) + (uint)uVar2 * 0xc + 8
                         );
    }
    for (local_10 = 0; local_10 < uVar8; local_10 = local_10 + 1) {
      if (local_10 + iVar7 < local_c) {
        *(undefined1 *)(iVar6 + local_10) = *(undefined1 *)(local_14 + local_10 + iVar7);
      }
      else {
        *(undefined1 *)(iVar6 + local_10) = 0;
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* PortCnvOutput @ 00015514  (440 bytes) */

void PortCnvOutput(void)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int *piVar4;
  char *pcVar5;
  byte *pbVar6;
  undefined4 uVar7;
  char local_a;
  
  piVar4 = (int *)PrimParPointer();
  bVar1 = (byte)(1 << (*piVar4 % 10 - 1U & 0xff));
  iVar3 = *piVar4 / 10;
  bVar2 = (byte)(1 << (iVar3 % 10 - 1U & 0xff));
  iVar3 = iVar3 / 10;
  local_a = (char)iVar3 + (char)(iVar3 / 10) * -10 + -1;
  if (local_a < '\0') {
    local_a = '\0';
  }
  pcVar5 = (char *)PrimParPointer();
  *pcVar5 = local_a;
  pbVar6 = (byte *)PrimParPointer();
  *pbVar6 = bVar2 | bVar1;
  uVar7 = PrimParPointer();
  *(bool *)uVar7 = (char)bVar1 < (char)bVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* PortCnvInput @ 000156d0  (276 bytes) */

void PortCnvInput(void)

{
  int *piVar1;
  char *pcVar2;
  int iVar3;
  char local_9;
  
  piVar1 = (int *)PrimParPointer();
  iVar3 = *piVar1;
  local_9 = (char)(iVar3 / 100) + (char)((iVar3 / 100) / 10) * -10 + -1;
  if (local_9 < '\0') {
    local_9 = '\0';
  }
  pcVar2 = (char *)PrimParPointer();
  *pcVar2 = local_9;
  pcVar2 = (char *)PrimParPointer();
  *pcVar2 = (char)iVar3 + (char)(iVar3 / 10) * -10 + -1;
  return;
}



/* ---------------------------------------------------------------- */
/* NoteToFreq @ 000157ec  (196 bytes) */

void NoteToFreq(void)

{
  char *__s2;
  int iVar1;
  undefined2 *puVar2;
  undefined2 local_c;
  char local_9;
  
  local_c = 0x1b8;
  __s2 = (char *)PrimParPointer();
  for (local_9 = '\0'; local_9 < '$'; local_9 = local_9 + '\x01') {
    iVar1 = strcmp(NoteFreq + local_9 * 6,__s2);
    if (iVar1 == 0) {
      local_c = *(undefined2 *)(NoteFreq + local_9 * 6 + 4);
    }
  }
  puVar2 = (undefined2 *)PrimParPointer();
  *puVar2 = local_c;
  return;
}



/* ---------------------------------------------------------------- */
/* System @ 000158b4  (84 bytes) */

void System(void)

{
  char *__command;
  int iVar1;
  int *piVar2;
  
  __command = (char *)PrimParPointer();
  iVar1 = system(__command);
  sync();
  piVar2 = (int *)PrimParPointer();
  *piVar2 = iVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* Monitor @ 00015908  (1616 bytes) */

void Monitor(void)

{
  byte bVar1;
  int local_20;
  uint local_1c;
  uint local_18;
  ushort local_14;
  ushort local_12;
  ulong local_10;
  uchar local_a;
  char local_9;
  
  if (VMInstance._1728_2_ == 1) {
    SavedPriority_11120 = VMInstance._1756_4_;
    snprintf(VMInstance + 0x79,0xa0,"\r\n         %d %2d IP=%08lX -> ",
             (uint)(ushort)VMInstance._286_2_,(uint)(ushort)VMInstance._1698_2_,VMInstance._1688_4_)
    ;
    VmPrint(0x4a20d);
    local_18 = 0x10;
    for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
      snprintf(VMInstance + 0x79,0xa0,"%02X ",(uint)*(byte *)(VMInstance._1688_4_ + local_1c));
      VmPrint(0x4a20d);
      if (((local_1c & 3) == 3) && ((local_1c & 0xf) != 0xf)) {
        VmPrint(&DAT_0001b7bc);
      }
      if (((local_1c & 0xf) == 0xf) && (local_1c < local_18 - 1)) {
        VmPrint(&DAT_0001b7c0);
      }
    }
    VmPrint(&DAT_0001b7c0);
    snprintf(VMInstance + 0x79,0xa0,"              GV=%08lX -> ",VMInstance._1676_4_);
    VmPrint(0x4a20d);
    local_18 = *(uint *)(VMInstance._1672_4_ + 0xc);
    for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
      snprintf(VMInstance + 0x79,0xa0,"%02X ",(uint)*(byte *)(VMInstance._1676_4_ + local_1c));
      VmPrint(0x4a20d);
      if (((local_1c & 3) == 3) && ((local_1c & 0xf) != 0xf)) {
        VmPrint(&DAT_0001b7bc);
      }
      if (((local_1c & 0xf) == 0xf) && (local_1c < local_18 - 1)) {
        VmPrint("\r\n                             ");
      }
    }
    VmPrint(&DAT_0001b7c0);
    for (local_14 = 1; local_14 <= (ushort)VMInstance._1696_2_; local_14 = local_14 + 1) {
      bVar1 = *(byte *)(*(int *)(VMInstance._1684_4_ + (uint)local_14 * 4) + 8);
      if (bVar1 == 0x20) {
        local_a = 'w';
      }
      else if (bVar1 < 0x21) {
        if (bVar1 == 0x10) {
          local_a = 'r';
        }
        else {
LAB_00015bbc:
          local_a = '?';
        }
      }
      else if (bVar1 == 0x40) {
        local_a = 's';
      }
      else {
        if (bVar1 != 0x80) goto LAB_00015bbc;
        local_a = 'h';
      }
      if (local_14 == VMInstance._1698_2_) {
        local_a = '>';
      }
      local_12 = *(ushort *)(VMInstance._1680_4_ + (uint)local_14 * 0xc + 4);
      local_10 = *(ulong *)(*(int *)(VMInstance._1684_4_ + (uint)local_14 * 4) + 4);
      if (local_12 == 0) {
        local_18 = *(uint *)(VMInstance._1680_4_ + (uint)local_14 * 0xc + 8);
      }
      else {
        local_18 = *(uint *)(VMInstance._1680_4_ + (uint)local_12 * 0xc + 8);
      }
      snprintf(VMInstance + 0x79,0xa0,"         %c %2d LV=%08lX -> ",local_a,(uint)local_14,local_10
              );
      VmPrint(0x4a20d);
      for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
        snprintf(VMInstance + 0x79,0xa0,"%02X ",(uint)*(byte *)(local_10 + local_1c));
        VmPrint(0x4a20d);
        if (((local_1c & 3) == 3) && ((local_1c & 0xf) != 0xf)) {
          VmPrint(&DAT_0001b7bc);
        }
        if (((local_1c & 0xf) == 0xf) && (local_1c < local_18 - 1)) {
          VmPrint("\r\n                             ");
        }
      }
      VmPrint(&DAT_0001b7c0);
    }
    VmPrint(&DAT_0001b7c0);
    local_20 = VMInstance._1688_4_ - VMInstance._1672_4_;
    cValidateDisassemble
              (VMInstance._1672_4_,&local_20,(uint)(ushort)VMInstance._286_2_ * 0x114 + 0x4a310);
    VMInstance._1728_2_ = VMInstance._1728_2_ + 1;
    cUiEscape();
  }
  if (VMInstance._1728_2_ == 2) {
    local_9 = cUiEscape();
    if (local_9 == ' ') {
      VMInstance._1756_4_ = SavedPriority_11120 + -1;
      bVar1 = *(byte *)VMInstance._1688_4_;
      VMInstance._1688_4_ = VMInstance._1688_4_ + 1;
      (*(code *)(&PrimDispatchTabel)[bVar1])();
      VMInstance._1728_2_ = VMInstance._1728_2_ + -1;
    }
    else if (local_9 == '<') {
      VMInstance._1756_4_ = SavedPriority_11120 + -1;
      bVar1 = *(byte *)VMInstance._1688_4_;
      VMInstance._1688_4_ = VMInstance._1688_4_ + 1;
      (*(code *)(&PrimDispatchTabel)[bVar1])();
      VMInstance._1728_2_ = 0;
    }
    else {
      VMInstance._1756_4_ = 0;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* TstOpen @ 00015f8c  (256 bytes) */

undefined4 TstOpen(ushort param_1)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = 2;
  if ((param_1 != 0) && (param_1 < 0x7531)) {
    if (VMInstance._1730_2_ == 0) {
      iVar1 = open("/dev/lms_tst_pin",0x1002);
      if (2 < iVar1) {
        ioctl(iVar1,0xc00b7401,0);
        close(iVar1);
        iVar1 = open("/dev/lms_tst_uart",0x1002);
        if (2 < iVar1) {
          ioctl(iVar1,0xc0487405,0);
          close(iVar1);
          local_10 = 0;
          VMInstance._1730_2_ = param_1;
        }
      }
    }
    else {
      local_10 = 0;
      VMInstance._1730_2_ = param_1;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* TstClose @ 000160ac  (168 bytes) */

void TstClose(void)

{
  int iVar1;
  
  if (VMInstance._1730_2_ != 0) {
    iVar1 = open("/dev/lms_tst_uart",0x1002);
    if (2 < iVar1) {
      ioctl(iVar1,0xc0487406,0);
      close(iVar1);
      iVar1 = open("/dev/lms_tst_pin",0x1002);
      if (2 < iVar1) {
        ioctl(iVar1,0xc00b7402,0);
        close(iVar1);
        VMInstance._1730_2_ = 0;
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* Tst @ 00016170  (1952 bytes) */

void Tst(void)

{
  char *pcVar1;
  undefined2 *puVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  undefined1 auStack_ea [70];
  undefined1 auStack_a4 [50];
  byte local_72;
  byte local_71;
  undefined4 local_70;
  char local_6c;
  char local_6b;
  undefined1 auStack_6a [68];
  undefined1 local_26;
  char local_25;
  undefined1 auStack_24 [9];
  char local_1b [2];
  char local_19;
  int local_18;
  char local_14;
  undefined1 local_13;
  undefined2 local_12;
  int local_10;
  int local_c;
  
  pcVar1 = (char *)PrimParPointer();
  local_19 = *pcVar1;
  if (local_19 == '\n') {
    TstOpen(10000);
  }
  else if (VMInstance._1730_2_ == 0) {
    ProgramEnd(VMInstance._286_2_);
    *(undefined4 *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x158) = 2;
    SetDispatchStatus(0x800);
  }
  else {
    TstOpen(10000);
    switch(local_19) {
    case '\f':
      puVar4 = (undefined1 *)PrimParPointer();
      local_26 = *puVar4;
      pcVar1 = (char *)PrimParPointer();
      local_25 = *pcVar1;
      local_18 = PrimParPointer();
      local_10 = open("/dev/lms_tst_pin",0x1002);
      if (-1 < local_10) {
        ioctl(local_10,0xc00b7403,&local_26);
        close(local_10);
        for (local_14 = '\0'; local_14 < local_25; local_14 = local_14 + '\x01') {
          *(undefined1 *)(local_18 + local_14) = auStack_24[local_14];
        }
      }
      break;
    case '\r':
      puVar4 = (undefined1 *)PrimParPointer();
      local_26 = *puVar4;
      pcVar1 = (char *)PrimParPointer();
      local_25 = *pcVar1;
      local_18 = PrimParPointer();
      for (local_14 = '\0'; local_14 < local_25; local_14 = local_14 + '\x01') {
        auStack_24[local_14] = *(undefined1 *)(local_18 + local_14);
      }
      local_10 = open("/dev/lms_tst_pin",0x1002);
      if (2 < local_10) {
        ioctl(local_10,0xc00b7404,&local_26);
        close(local_10);
      }
      break;
    case '\x0e':
      pcVar1 = (char *)PrimParPointer();
      local_14 = *pcVar1;
      local_12 = 0x8000;
      if ((-1 < local_14) && (local_14 < '\x04')) {
        local_12 = *(undefined2 *)(InputInstance._5204_4_ + local_14 * 2);
      }
      if (('\x03' < local_14) && (local_14 < '\b')) {
        local_12 = *(undefined2 *)(InputInstance._5204_4_ + local_14 * 2);
      }
      if (('\a' < local_14) && (local_14 < '\f')) {
        local_12 = *(undefined2 *)(InputInstance._5204_4_ + local_14 * 2);
      }
      if (local_14 == '\f') {
        local_12 = *(undefined2 *)(InputInstance._5204_4_ + 0x18);
      }
      if (local_14 == '\r') {
        local_12 = *(undefined2 *)(InputInstance._5204_4_ + 0x1a);
      }
      if (local_14 == '\x0e') {
        local_12 = *(undefined2 *)(InputInstance._5204_4_ + 0x1c);
      }
      if (local_14 == '\x0f') {
        local_12 = *(undefined2 *)(InputInstance._5204_4_ + 0x1e);
      }
      puVar2 = (undefined2 *)PrimParPointer();
      *puVar2 = local_12;
      break;
    case '\x0f':
      pcVar1 = (char *)PrimParPointer();
      local_6c = *pcVar1;
      pcVar1 = (char *)PrimParPointer();
      local_6b = *pcVar1;
      local_18 = PrimParPointer();
      if (local_6c < '\x04') {
        for (local_14 = '\0'; (local_14 < local_6b && (local_14 < '@'));
            local_14 = local_14 + '\x01') {
          auStack_6a[local_14] = *(undefined1 *)(local_18 + local_14);
        }
        local_10 = open("/dev/lms_tst_uart",0x1002);
        if (2 < local_10) {
          ioctl(local_10,0xc048740a,&local_70);
          close(local_10);
        }
      }
      break;
    case '\x10':
      pcVar1 = (char *)PrimParPointer();
      local_6c = *pcVar1;
      pcVar1 = (char *)PrimParPointer();
      local_6b = *pcVar1;
      local_18 = PrimParPointer();
      for (local_14 = '\0'; (local_14 < local_6b && (local_14 < '@')); local_14 = local_14 + '\x01')
      {
        auStack_6a[local_14] = 0;
      }
      if (local_6c < '\x04') {
        local_10 = open("/dev/lms_tst_uart",0x1002);
        if (2 < local_10) {
          ioctl(local_10,0xc0487409,&local_70);
          close(local_10);
        }
      }
      for (local_14 = '\0'; (local_14 < local_6b && (local_14 < '@')); local_14 = local_14 + '\x01')
      {
        *(undefined1 *)(local_18 + local_14) = auStack_6a[local_14];
      }
      break;
    case '\x11':
      puVar3 = (undefined4 *)PrimParPointer();
      local_70 = *puVar3;
      local_10 = open("/dev/lms_tst_uart",0x1002);
      if (-1 < local_10) {
        ioctl(local_10,0xc0487407,&local_70);
        close(local_10);
      }
      break;
    case '\x12':
      local_10 = open("/dev/lms_tst_uart",0x1002);
      if (2 < local_10) {
        ioctl(local_10,0xc0487408,&local_70);
        close(local_10);
      }
      break;
    case '\x13':
      local_13 = 0;
      if ((2 < (int)UiInstance._29672_4_) &&
         (read(UiInstance._29672_4_,local_1b,2), local_1b[0] == '1')) {
        local_13 = 1;
      }
      puVar4 = (undefined1 *)PrimParPointer();
      *puVar4 = local_13;
      break;
    case '\x14':
      I2cStart();
      break;
    case '\x15':
      local_13 = I2cGetBootStatus();
      puVar4 = (undefined1 *)PrimParPointer();
      *puVar4 = local_13;
      break;
    case '\x16':
      I2cStop();
      break;
    case '\x17':
      local_c = open("/dev/lms_update",2);
      local_13 = 2;
      read(local_c,&local_72,2);
      close(local_c);
      if ((local_72 == (byte)~local_71) && (local_72 == 0)) {
        local_13 = 0;
      }
      puVar4 = (undefined1 *)PrimParPointer();
      *puVar4 = local_13;
      break;
    default:
      TstClose();
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ValidateChar @ 00016988  (120 bytes) */

undefined4 ValidateChar(char *param_1,byte param_2)

{
  undefined4 local_c;
  
  local_c = 0;
  if ((ValidChars[*param_1] & param_2) == 0) {
    *param_1 = '_';
    local_c = 2;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* ValidateString @ 00016a04  (112 bytes) */

uint ValidateString(char *param_1,char param_2)

{
  uint uVar1;
  char *local_14;
  uint local_c;
  
  local_c = 0;
  for (local_14 = param_1; *local_14 != '\0'; local_14 = local_14 + 1) {
    uVar1 = ValidateChar(local_14,(int)param_2);
    local_c = local_c | uVar1;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* ShowOpcode @ 00016a74  (1348 bytes) */

void ShowOpcode(byte param_1,char *param_2,size_t param_3)

{
  int iVar1;
  int param4;
  undefined *puVar2;
  char acStack_117 [255];
  uint local_18;
  char local_14;
  byte local_13;
  byte local_12;
  char local_11;
  int local_10;
  int local_c;
  
  local_11 = '\0';
  *param_2 = '\0';
  if (*(int *)(OpCodes + (uint)param_1 * 8 + 4) != 0) {
    local_c = 0;
    local_10 = snprintf(param_2,param_3,"  %s,",*(char **)(OpCodes + (uint)param_1 * 8 + 4));
    local_c = local_c + local_10;
    param4 = 0x17 - local_10;
    puVar2 = &DAT_0001ceac;
    iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%*.*s",0x17 - local_10,param4,"");
    local_c = local_c + iVar1;
    local_18 = *(uint *)(OpCodes + (uint)param_1 * 8);
    do {
      local_12 = (byte)local_18 & 0xf;
      if (local_12 == 1) {
        local_18 = local_18 >> 4;
        local_13 = (byte)local_18 & 0xf;
        for (local_14 = '\0'; local_14 < '!'; local_14 = local_14 + '\x01') {
          local_18 = 0;
          if (*(int *)(SubCodes + ((uint)local_13 * 0x21 + (int)local_14) * 8 + 4) != 0) {
            if (local_11 == '\0') {
              snprintf(acStack_117,0xff,"%s",param_2,param4,puVar2);
            }
            else {
              iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"\r\n",param_3 - local_c,param4,
                               puVar2);
              local_c = local_c + iVar1;
              iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s",acStack_117);
              local_c = local_c + iVar1;
            }
            local_11 = '\x01';
            iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",
                             *(undefined4 *)
                              (SubCodes + ((uint)local_13 * 0x21 + (int)local_14) * 8 + 4));
            local_c = local_c + iVar1;
            local_18 = *(uint *)(SubCodes + ((uint)local_13 * 0x21 + (int)local_14) * 8);
          }
          for (; 7 < (local_18 & 0xf); local_18 = local_18 >> 4) {
            if ((local_18 >> 4 & 0xf) != 1) {
              iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",
                               (&ParTypeNames)[(local_18 & 0xf) - 8],param4,puVar2);
              local_c = local_c + iVar1;
            }
          }
        }
      }
      if (local_12 == 2) {
        if ((local_18 >> 4 & 0xf) != 1) {
          iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",ParTypeNames,param4,puVar2);
          local_c = local_c + iVar1;
        }
        local_18 = local_18 >> 4;
      }
      if (local_12 == 3) {
        if ((local_18 >> 4 & 0xf) != 1) {
          iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",ParTypeNames,param4,puVar2);
          local_c = local_c + iVar1;
        }
        local_18 = local_18 >> 4;
      }
      if (local_12 == 4) {
        local_18 = local_18 >> 4;
      }
      if (7 < local_12) {
        if ((local_18 >> 4 & 0xf) != 1) {
          iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",
                           (&ParTypeNames)[(local_18 & 0xf) - 8]);
          local_c = local_c + iVar1;
        }
        local_18 = local_18 >> 4;
      }
    } while (local_12 != 0);
    snprintf(param_2 + local_c,param_3 - local_c,"\r\n");
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cValidateInit @ 00016fdc  (48 bytes) */

undefined4 cValidateInit(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cValidateExit @ 0001700c  (48 bytes) */

undefined4 cValidateExit(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cValidateSetErrorIndex @ 0001703c  (80 bytes) */

void cValidateSetErrorIndex(int param_1)

{
  if (param_1 == 0) {
    ValidateInstance._4_4_ = 0;
  }
  if (ValidateInstance._4_4_ == 0) {
    ValidateInstance._4_4_ = param_1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cValidateGetErrorIndex @ 00017090  (32 bytes) */

undefined4 cValidateGetErrorIndex(void)

{
  return ValidateInstance._4_4_;
}



/* ---------------------------------------------------------------- */
/* cValidateDisassemble @ 000170b4  (5536 bytes) */

undefined4 cValidateDisassemble(int param_1,int *param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  byte bVar5;
  int iVar6;
  uint local_38;
  undefined4 local_34;
  uint local_30;
  uint local_2c;
  byte local_28;
  char local_27;
  byte local_26;
  byte local_25;
  uint *local_24;
  char local_1d;
  uint local_1c;
  int local_18;
  int local_14;
  
  local_34 = 2;
  local_25 = 0;
  iVar6 = *param_2;
  iVar4 = cValidateGetErrorIndex();
  if (iVar6 == iVar4) {
    printf("ERROR ");
  }
  local_30 = (uint)*(byte *)(param_1 + *param_2);
  if (*(int *)(OpCodes + local_30 * 8 + 4) != 0) {
    local_1d = '\0';
    local_18 = printf("  /* %4d */  %s,",*param_2,*(char **)(OpCodes + local_30 * 8 + 4));
    *param_2 = *param_2 + 1;
    local_14 = local_18;
    if ((local_30 == 10) || (local_30 == 0)) {
      local_34 = 4;
    }
    else {
      local_34 = 0;
      local_2c = *(uint *)(OpCodes + local_30 * 8);
      do {
        local_28 = (byte)local_2c & 0xf;
        if (local_28 == 1) {
          local_27 = (char)*local_24;
          local_26 = (byte)(local_2c >> 4) & 0xf;
          local_2c = 0;
          if ((local_27 < '!') &&
             (*(int *)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4) != 0)) {
            if ((char)local_25 < '\0') {
              if ((local_25 & 7) == 1) {
                iVar4 = printf("LC1(%s),",
                               *(char **)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4
                                         ));
                local_14 = local_14 + iVar4;
              }
              if ((local_25 & 7) == 2) {
                iVar4 = printf("LC2(%s),",
                               *(char **)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4
                                         ));
                local_14 = local_14 + iVar4;
              }
              if ((local_25 & 7) == 3) {
                iVar4 = printf("LC4(%s),",
                               *(char **)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4
                                         ));
                local_14 = local_14 + iVar4;
              }
            }
            else {
              iVar4 = printf("LC0(%s),",
                             *(char **)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4))
              ;
              local_14 = local_14 + iVar4;
            }
            local_2c = *(uint *)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8);
          }
        }
        if (local_28 == 4) {
          local_2c = local_2c >> 4 & 0xf;
          for (local_1c = *local_24; local_1c != 0; local_1c = local_1c - 1) {
            if (0x4f < local_14 + 10) {
              printf("\r\n%*.*s",local_18,local_18,"");
              local_14 = local_18;
            }
            local_38 = 0;
            local_24 = &local_38;
            local_25 = *(byte *)(param_1 + *param_2);
            *param_2 = *param_2 + 1;
            if ((char)local_25 < '\0') {
              if ((local_25 & 0x10) == 0) {
                if ((local_25 & 8) != 0) {
                  iVar4 = printf("ADR(");
                  local_14 = local_14 + iVar4;
                }
              }
              else {
                iVar4 = printf("HND(");
                local_14 = local_14 + iVar4;
              }
              if ((local_25 & 0x40) == 0) {
                if ((local_25 & 0x10) == 0) {
                  if ((local_25 & 8) != 0) {
                    iVar4 = printf("ADR(");
                    local_14 = local_14 + iVar4;
                  }
                }
                else {
                  iVar4 = printf("HND(");
                  local_14 = local_14 + iVar4;
                }
                if ((local_25 & 0x20) == 0) {
                  switch(local_25 & 7) {
                  case 0:
                  case 4:
                    iVar4 = printf("LCS,");
                    local_14 = local_14 + iVar4;
                    while (*(char *)(param_1 + *param_2) != '\0') {
                      if (0x4f < local_14 + 5) {
                        printf("\r\n%*.*s",local_18,local_18,"");
                        local_14 = local_18;
                      }
                      if (*(char *)(param_1 + *param_2) == '\n') {
                        iVar4 = printf("\'\\n\',");
                        local_14 = local_14 + iVar4;
                      }
                      else if (*(char *)(param_1 + *param_2) == '\r') {
                        iVar4 = printf("\'\\r\',");
                        local_14 = local_14 + iVar4;
                      }
                      else {
                        iVar4 = printf("\'%c\',",*(uchar *)(param_1 + *param_2));
                        local_14 = local_14 + iVar4;
                      }
                      *param_2 = *param_2 + 1;
                    }
                    *param_2 = *param_2 + 1;
                    if (0x4f < local_14 + 2) {
                      printf("\r\n%*.*s",local_18,local_18,"");
                      local_14 = local_18;
                    }
                    iVar4 = printf("0");
                    local_14 = local_14 + iVar4;
                    break;
                  case 1:
                    bVar5 = *(byte *)(param_1 + *param_2);
                    local_38 = (uint)bVar5;
                    *param_2 = *param_2 + 1;
                    if ((bVar5 & 0x80) != 0) {
                      local_38 = ~(~(local_38 << 0x18) >> 0x18);
                    }
                    if ((local_2c & 0xf) != 1) {
                      iVar4 = printf("LC1(%d)",local_38);
                      local_14 = local_14 + iVar4;
                    }
                    break;
                  case 2:
                    uVar1 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    bVar5 = *(byte *)(param_1 + *param_2);
                    local_38 = (uint)CONCAT11(bVar5,uVar1);
                    *param_2 = *param_2 + 1;
                    if ((bVar5 & 0x80) != 0) {
                      local_38 = ~(~(local_38 << 0x10) >> 0x10);
                    }
                    if ((local_2c & 0xf) != 1) {
                      iVar4 = printf("LC2(%d)",local_38);
                      local_14 = local_14 + iVar4;
                    }
                    break;
                  case 3:
                    uVar1 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    uVar2 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    uVar3 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    local_38 = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                        CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                    *param_2 = *param_2 + 1;
                    if ((local_2c & 0xf) != 1) {
                      iVar4 = printf("LC4(%ld)",local_38);
                      local_14 = local_14 + iVar4;
                    }
                  }
                }
                else {
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_38 = (uint)bVar5;
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_38 = ~(~(local_38 << 0x18) >> 0x18);
                  }
                  iVar4 = printf("LAB1(%d)",local_38 & 0xff);
                  local_14 = local_14 + iVar4;
                }
              }
              else {
                if ((local_25 & 0x20) == 0) {
                  iVar4 = printf("LV");
                  local_14 = local_14 + iVar4;
                }
                else {
                  iVar4 = printf("GV");
                  local_14 = local_14 + iVar4;
                }
                bVar5 = local_25 & 7;
                if (bVar5 == 2) {
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_38 = (uint)CONCAT11(*(undefined1 *)(param_1 + *param_2),uVar1);
                  *param_2 = *param_2 + 1;
                  iVar4 = printf("2(%d)",local_38);
                  local_14 = local_14 + iVar4;
                }
                else if (bVar5 == 3) {
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar2 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar3 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_38 = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                      CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                  *param_2 = *param_2 + 1;
                  iVar4 = printf("4(%d)",local_38);
                  local_14 = local_14 + iVar4;
                }
                else if (bVar5 == 1) {
                  local_38 = (uint)*(byte *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  iVar4 = printf("1(%d)",local_38);
                  local_14 = local_14 + iVar4;
                }
              }
              if ((local_25 & 0x10) == 0) {
                if ((local_25 & 8) == 0) {
                  iVar4 = printf(",");
                  local_14 = local_14 + iVar4;
                }
                else {
                  iVar4 = printf("),");
                  local_14 = local_14 + iVar4;
                }
              }
              else {
                iVar4 = printf("),");
                local_14 = local_14 + iVar4;
              }
            }
            else {
              if ((local_25 & 0x40) == 0) {
                local_38 = local_25 & 0x3f;
                if ((local_25 & 0x20) != 0) {
                  local_38 = ~(~((uint)local_25 << 0x1a) >> 0x1a);
                }
                iVar4 = printf("LC0(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
              else if ((local_25 & 0x20) == 0) {
                iVar4 = printf("LV0(%u)",local_25 & 0x1f);
                local_14 = local_14 + iVar4;
              }
              else {
                iVar4 = printf("GV0(%u)",local_25 & 0x1f);
                local_14 = local_14 + iVar4;
              }
              iVar4 = printf(",");
              local_14 = local_14 + iVar4;
            }
            if ((local_28 == 2) && ((local_25 & 0x40) == 0)) {
              local_1d = (char)*local_24;
            }
          }
          local_2c = 0;
        }
        if (((7 < local_28) || (local_28 == 2)) || (local_28 == 3)) {
          if (0x4f < local_14 + 10) {
            printf("\r\n%*.*s",local_18,local_18,"");
            local_14 = local_18;
          }
          local_38 = 0;
          local_24 = &local_38;
          local_25 = *(byte *)(param_1 + *param_2);
          *param_2 = *param_2 + 1;
          local_2c = local_2c >> 4;
          if ((char)local_25 < '\0') {
            if ((local_25 & 0x10) == 0) {
              if ((local_25 & 8) != 0) {
                iVar4 = printf("ADR(");
                local_14 = local_14 + iVar4;
              }
            }
            else {
              iVar4 = printf("HND(");
              local_14 = local_14 + iVar4;
            }
            if ((local_25 & 0x40) == 0) {
              if ((local_25 & 0x10) == 0) {
                if ((local_25 & 8) != 0) {
                  iVar4 = printf("ADR(");
                  local_14 = local_14 + iVar4;
                }
              }
              else {
                iVar4 = printf("HND(");
                local_14 = local_14 + iVar4;
              }
              if ((local_25 & 0x20) == 0) {
                switch(local_25 & 7) {
                case 0:
                case 4:
                  iVar4 = printf("LCS,");
                  local_14 = local_14 + iVar4;
                  while (*(char *)(param_1 + *param_2) != '\0') {
                    if (0x4f < local_14 + 5) {
                      printf("\r\n%*.*s",local_18,local_18,"");
                      local_14 = local_18;
                    }
                    if (*(char *)(param_1 + *param_2) == '\n') {
                      iVar4 = printf("\'\\n\',");
                      local_14 = local_14 + iVar4;
                    }
                    else if (*(char *)(param_1 + *param_2) == '\r') {
                      iVar4 = printf("\'\\r\',");
                      local_14 = local_14 + iVar4;
                    }
                    else {
                      iVar4 = printf("\'%c\',",*(uchar *)(param_1 + *param_2));
                      local_14 = local_14 + iVar4;
                    }
                    *param_2 = *param_2 + 1;
                  }
                  *param_2 = *param_2 + 1;
                  if (0x4f < local_14 + 2) {
                    printf("\r\n%*.*s",local_18,local_18,"");
                    local_14 = local_18;
                  }
                  iVar4 = printf("0");
                  local_14 = local_14 + iVar4;
                  break;
                case 1:
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_38 = (uint)bVar5;
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_38 = ~(~(local_38 << 0x18) >> 0x18);
                  }
                  if ((local_2c & 0xf) != 1) {
                    iVar4 = printf("LC1(%d)",local_38);
                    local_14 = local_14 + iVar4;
                  }
                  break;
                case 2:
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_38 = (uint)CONCAT11(bVar5,uVar1);
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_38 = ~(~(local_38 << 0x10) >> 0x10);
                  }
                  if ((local_2c & 0xf) != 1) {
                    iVar4 = printf("LC2(%d)",local_38);
                    local_14 = local_14 + iVar4;
                  }
                  break;
                case 3:
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar2 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar3 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_38 = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                      CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                  *param_2 = *param_2 + 1;
                  if ((local_2c & 0xf) != 1) {
                    iVar4 = printf("LC4(%ld)",local_38);
                    local_14 = local_14 + iVar4;
                  }
                }
              }
              else {
                bVar5 = *(byte *)(param_1 + *param_2);
                local_38 = (uint)bVar5;
                *param_2 = *param_2 + 1;
                if ((bVar5 & 0x80) != 0) {
                  local_38 = ~(~(local_38 << 0x18) >> 0x18);
                }
                iVar4 = printf("LAB1(%d)",local_38 & 0xff);
                local_14 = local_14 + iVar4;
              }
            }
            else {
              if ((local_25 & 0x20) == 0) {
                iVar4 = printf("LV");
                local_14 = local_14 + iVar4;
              }
              else {
                iVar4 = printf("GV");
                local_14 = local_14 + iVar4;
              }
              bVar5 = local_25 & 7;
              if (bVar5 == 2) {
                uVar1 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                local_38 = (uint)CONCAT11(*(undefined1 *)(param_1 + *param_2),uVar1);
                *param_2 = *param_2 + 1;
                iVar4 = printf("2(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
              else if (bVar5 == 3) {
                uVar1 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                uVar2 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                uVar3 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                local_38 = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                    CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                *param_2 = *param_2 + 1;
                iVar4 = printf("4(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
              else if (bVar5 == 1) {
                local_38 = (uint)*(byte *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                iVar4 = printf("1(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
            }
            if ((local_25 & 0x10) == 0) {
              if ((local_25 & 8) == 0) {
                iVar4 = printf(",");
                local_14 = local_14 + iVar4;
              }
              else {
                iVar4 = printf("),");
                local_14 = local_14 + iVar4;
              }
            }
            else {
              iVar4 = printf("),");
              local_14 = local_14 + iVar4;
            }
          }
          else {
            if ((local_25 & 0x40) == 0) {
              local_38 = local_25 & 0x3f;
              if ((local_25 & 0x20) != 0) {
                local_38 = ~(~((uint)local_25 << 0x1a) >> 0x1a);
              }
              if ((local_2c & 0xf) != 1) {
                iVar4 = printf("LC0(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
            }
            else if ((local_25 & 0x20) == 0) {
              iVar4 = printf("LV0(%u)",local_25 & 0x1f);
              local_14 = local_14 + iVar4;
            }
            else {
              iVar4 = printf("GV0(%u)",local_25 & 0x1f);
              local_14 = local_14 + iVar4;
            }
            if ((local_2c & 0xf) != 1) {
              iVar4 = printf(",");
              local_14 = local_14 + iVar4;
            }
          }
          if ((local_28 == 2) && ((local_25 & 0x40) == 0)) {
            local_1d = (char)*local_24;
          }
          if (local_1d != '\0') {
            local_1d = local_1d + -1;
            local_2c = 10;
          }
        }
      } while ((local_28 != 0) || (local_1d != '\0'));
    }
    puts("\r");
  }
  return local_34;
}



/* ---------------------------------------------------------------- */
/* cValidateDisassembleProgram @ 000186fc  (2004 bytes) */

undefined4 cValidateDisassembleProgram(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  double param2;
  ulong local_4c;
  undefined4 local_48;
  ulong local_44;
  ushort local_3e;
  ulong local_3c;
  ulong local_38;
  uint local_34;
  int local_30;
  ushort local_2c;
  char local_29;
  uint local_28;
  byte local_21;
  uint local_20;
  int local_1c;
  int local_18;
  ushort local_12;
  
  local_48 = 0;
  local_18 = param_2 + 4;
  local_12 = *(ushort *)(param_2 + 10);
  local_44 = *(ulong *)(param_2 + 4);
  local_1c = param_2;
  printf("\r\n//****************************************************************************");
  printf("\r\n// Disassembler Listing");
  printf("\r\n//****************************************************************************");
  puts("\r\n\nUBYTE     prg[] =\r\n{\r");
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  iVar1 = cValidateGetErrorIndex();
  if ((iVar1 != 0) && (uVar2 = cValidateGetErrorIndex(), uVar2 < 0x10)) {
    printf("ERROR ");
  }
  uVar3 = __floatunsisf(*(undefined2 *)(local_1c + 8));
  uVar3 = __divsf3(uVar3,0x42c80000);
  param2 = (double)__extendsfdf2(uVar3);
  printf("  /* %4u */  PROGRAMHeader(%.2f,%d,%d),\r\n",local_34,param2,
         (uint)*(ushort *)(local_1c + 10),*(int *)(local_1c + 0xc));
  local_34 = local_34 + 0x10;
  for (local_3e = 1; local_3e <= local_12; local_3e = local_3e + 1) {
    uVar2 = cValidateGetErrorIndex();
    if ((local_34 <= uVar2) && (uVar2 = cValidateGetErrorIndex(), uVar2 < local_34 + 0xc)) {
      printf("ERROR ");
    }
    if (*(short *)(local_18 + (uint)local_3e * 0xc + 4) == 0) {
      if (*(short *)(local_18 + (uint)local_3e * 0xc + 6) == 1) {
        if (*(int *)(local_18 + (uint)local_3e * 0xc) == local_30) {
          ValidateInstance._0_4_ =
               printf("  /* %4u */  SUBCALLHeader(%u,%u),",local_34,
                      *(uint *)(local_18 + (uint)local_3e * 0xc),
                      *(uint *)(local_18 + (uint)local_3e * 0xc + 8));
        }
        else {
          ValidateInstance._0_4_ =
               printf("  /* %4u */  SUBCALLHeader(%u,%u),",local_34,
                      *(uint *)(local_18 + (uint)local_3e * 0xc),
                      *(uint *)(local_18 + (uint)local_3e * 0xc + 8));
        }
      }
      else {
        ValidateInstance._0_4_ =
             printf("  /* %4u */  VMTHREADHeader(%u,%u),",local_34,
                    *(uint *)(local_18 + (uint)local_3e * 0xc),
                    *(uint *)(local_18 + (uint)local_3e * 0xc + 8));
      }
    }
    else {
      ValidateInstance._0_4_ =
           printf("  /* %4u */  BLOCKHeader(%u,%u,%u),",local_34,
                  *(uint *)(local_18 + (uint)local_3e * 0xc),
                  (uint)*(ushort *)(local_18 + (uint)local_3e * 0xc + 4),
                  (uint)*(ushort *)(local_18 + (uint)local_3e * 0xc + 6));
    }
    ValidateInstance._0_4_ = 0x29 - (int)ValidateInstance;
    if (*(int *)(local_18 + (uint)local_3e * 0xc) == local_30) {
      printf("%*.*s// Object %-3u (Alias for object %u)\r\n",(int)ValidateInstance,
             (int)ValidateInstance," ",(uint)local_3e,(uint)local_2c);
    }
    else {
      printf("%*.*s// Object %-3u\r\n",(int)ValidateInstance,(int)ValidateInstance," ",
             (uint)local_3e);
    }
    ValidateInstance._0_4_ = 0;
    local_30 = *(int *)(local_18 + (uint)local_3e * 0xc);
    local_2c = local_3e;
    local_34 = local_34 + 0xc;
  }
  for (local_3e = 1; local_3e <= local_12; local_3e = local_3e + 1) {
    local_3c = *(ulong *)(local_18 + (uint)local_3e * 0xc);
    if (local_3e == local_12) {
      local_38 = local_44;
    }
    else {
      local_38 = *(ulong *)(local_18 + (local_3e + 1) * 0xc);
    }
    if (*(short *)(local_18 + (uint)local_3e * 0xc + 4) == 0) {
      if (*(short *)(local_18 + (uint)local_3e * 0xc + 6) == 1) {
        printf("\r\n  /* Object %2d (SUBCALL) [%lu..%lu] */\r\n\n",(uint)local_3e,local_3c,local_38)
        ;
        iVar1 = (int)ValidateInstance;
        iVar4 = printf("  /* %4d */  ",local_3c);
        ValidateInstance._0_4_ = iVar1 + iVar4;
        local_28 = (uint)*(byte *)(param_2 + local_3c);
        local_3c = local_3c + 1;
        printf("%u,",local_28);
        for (; local_28 != 0; local_28 = local_28 - 1) {
          local_21 = *(byte *)(param_2 + local_3c);
          local_3c = local_3c + 1;
          if ((char)local_21 < '\0') {
            printf("IN_");
          }
          if ((local_21 & 0x40) != 0) {
            printf("OUT_");
          }
          switch(local_21 & 7) {
          case 0:
            printf("8,");
            break;
          case 1:
            printf("16,");
            break;
          case 2:
            printf("32,");
            break;
          case 3:
            printf("F,");
            break;
          case 4:
            local_20 = (uint)*(byte *)(param_2 + local_3c);
            local_3c = local_3c + 1;
            printf("(%d),",local_20);
          }
        }
        puts("\r\n");
      }
      else {
        printf("\r\n  /* Object %2d (VMTHREAD) [%lu..%lu] */\r\n\n",(uint)local_3e,local_3c,local_38
              );
      }
    }
    else {
      printf("\r\n  /* Object %2d (BLOCK) [%lu..%lu] */\r\n\n",(uint)local_3e,local_3c,local_38);
    }
    ValidateInstance._0_4_ = 0;
    local_4c = local_3c;
    local_29 = '\0';
    while (((local_38 == 0 || (local_4c < local_38)) && (local_29 == '\0'))) {
      local_29 = cValidateDisassemble(param_2,&local_4c,param_3);
    }
    local_34 = local_4c;
  }
  puts("};\r");
  puts("\r\n//****************************************************************************\r\n");
  return local_48;
}



/* ---------------------------------------------------------------- */
/* cValidateCheckAlignment @ 00018f54  (208 bytes) */

undefined4 cValidateCheckAlignment(uint param_1,char param_2)

{
  if (param_2 == '\t') {
    if ((param_1 & 1) == 0) {
      return 0;
    }
    return 2;
  }
  if ('\b' < param_2) {
    if (param_2 == '\n') {
      if ((param_1 & 3) == 0) {
        return 0;
      }
      return 2;
    }
    if (param_2 == '\v') {
      if ((param_1 & 3) == 0) {
        return 0;
      }
      return 2;
    }
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cValidateBytecode @ 00019024  (3588 bytes) */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

int cValidateBytecode(int param_1,int *param_2,int param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  byte bVar5;
  uint local_2c;
  int local_28;
  int local_24;
  uint local_20;
  uint local_1c;
  char local_18;
  byte local_17;
  byte local_16;
  byte local_15;
  uint *local_14;
  char local_e;
  char local_d;
  uint local_c;
  
  local_28 = 2;
  local_24 = 0;
  local_20 = (uint)*(byte *)(param_1 + *param_2);
  if (*(int *)(OpCodes + local_20 * 8 + 4) != 0) {
    local_e = '\0';
    local_d = '\0';
    *param_2 = *param_2 + 1;
    if ((local_20 == 0) || (local_20 == 10)) {
      if (local_20 == 10) {
        local_28 = 4;
      }
    }
    else {
      local_28 = 2;
      if (local_20 == 0x42) {
        local_c = 0;
      }
      local_1c = *(uint *)(OpCodes + local_20 * 8);
      do {
        local_16 = (byte)local_1c & 0xf;
        if ((local_1c & 0xf) == 0) {
          local_28 = 0;
        }
        if (local_16 == 1) {
          local_18 = (char)*local_14;
          local_17 = (byte)(local_1c >> 4) & 0xf;
          local_1c = 0;
          if ((local_18 < '!') &&
             (*(int *)(SubCodes + ((uint)local_17 * 0x21 + (int)local_18) * 8 + 4) != 0)) {
            local_1c = *(uint *)(SubCodes + ((uint)local_17 * 0x21 + (int)local_18) * 8);
            local_28 = 0;
          }
        }
        if (local_16 == 4) {
          local_1c = local_1c >> 4 & 0xf;
          for (local_c = *local_14; local_c != 0; local_c = local_c - 1) {
            local_2c = 0;
            local_14 = &local_2c;
            local_15 = *(byte *)(param_1 + *param_2);
            *param_2 = *param_2 + 1;
            local_24 = 0;
            if ((char)local_15 < '\0') {
              if ((local_15 & 0x40) == 0) {
                if ((local_15 & 0x20) == 0) {
                  switch(local_15 & 7) {
                  case 0:
                  case 4:
                    while (*(char *)(param_1 + *param_2) != '\0') {
                      *param_2 = *param_2 + 1;
                    }
                    *param_2 = *param_2 + 1;
                    break;
                  case 1:
                    bVar5 = *(byte *)(param_1 + *param_2);
                    local_2c = (uint)bVar5;
                    *param_2 = *param_2 + 1;
                    if ((bVar5 & 0x80) != 0) {
                      local_2c = ~(~(local_2c << 0x18) >> 0x18);
                    }
                    break;
                  case 2:
                    uVar1 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    bVar5 = *(byte *)(param_1 + *param_2);
                    local_2c = (uint)CONCAT11(bVar5,uVar1);
                    *param_2 = *param_2 + 1;
                    if ((bVar5 & 0x80) != 0) {
                      local_2c = ~(~(local_2c << 0x10) >> 0x10);
                    }
                    break;
                  case 3:
                    uVar1 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    uVar2 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    uVar3 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    local_2c = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                        CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                    *param_2 = *param_2 + 1;
                  }
                }
                else {
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_2c = (uint)bVar5;
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_2c = ~(~(local_2c << 0x18) >> 0x18);
                  }
                }
              }
              else {
                bVar5 = local_15 & 7;
                if (bVar5 == 2) {
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_2c = (uint)CONCAT11(*(undefined1 *)(param_1 + *param_2),uVar1);
                  *param_2 = *param_2 + 1;
                }
                else if (bVar5 == 3) {
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar2 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar3 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_2c = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                      CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                  *param_2 = *param_2 + 1;
                }
                else if (bVar5 == 1) {
                  local_2c = (uint)*(byte *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                }
              }
            }
            else if ((local_15 & 0x40) == 0) {
              local_2c = local_15 & 0x3f;
              if ((local_15 & 0x20) != 0) {
                local_2c = ~(~((uint)local_15 << 0x1a) >> 0x1a);
              }
            }
            else {
              local_2c = local_15 & 0x3f;
            }
            if ((((7 < local_1c) && (local_1c < 0xb)) &&
                (*(int *)(ParMin + (local_16 - 8) * 4) <= (int)local_2c)) &&
               ((int)local_2c <= *(int *)(ParMax + (local_16 - 8) * 4))) {
              local_28 = 0;
            }
            if (((local_1c == 0xb) && (iVar4 = __aeabi_fcmpge(local_2c,0xcf000000), iVar4 != 0)) &&
               (iVar4 = __aeabi_fcmple(*local_14,0x4f000000), iVar4 != 0)) {
              local_28 = 0;
            }
            if (local_1c == 0xf) {
              local_28 = 0;
            }
          }
          local_1c = 0;
        }
        if (((7 < local_16) || (local_16 == 2)) || (local_16 == 3)) {
          local_2c = 0;
          local_14 = &local_2c;
          local_15 = *(byte *)(param_1 + *param_2);
          *param_2 = *param_2 + 1;
          local_24 = 0;
          if ((char)local_15 < '\0') {
            if ((local_15 & 0x40) == 0) {
              if ((local_15 & 0x20) == 0) {
                switch(local_15 & 7) {
                case 0:
                case 4:
                  while (*(char *)(param_1 + *param_2) != '\0') {
                    *param_2 = *param_2 + 1;
                  }
                  *param_2 = *param_2 + 1;
                  break;
                case 1:
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_2c = (uint)bVar5;
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_2c = ~(~(local_2c << 0x18) >> 0x18);
                  }
                  break;
                case 2:
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_2c = (uint)CONCAT11(bVar5,uVar1);
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_2c = ~(~(local_2c << 0x10) >> 0x10);
                  }
                  break;
                case 3:
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar2 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar3 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_2c = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                      CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                  *param_2 = *param_2 + 1;
                }
              }
              else {
                bVar5 = *(byte *)(param_1 + *param_2);
                local_2c = (uint)bVar5;
                *param_2 = *param_2 + 1;
                if ((bVar5 & 0x80) != 0) {
                  local_2c = ~(~(local_2c << 0x18) >> 0x18);
                }
              }
            }
            else {
              bVar5 = local_15 & 7;
              if (bVar5 == 2) {
                uVar1 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                local_2c = (uint)CONCAT11(*(undefined1 *)(param_1 + *param_2),uVar1);
                *param_2 = *param_2 + 1;
              }
              else if (bVar5 == 3) {
                uVar1 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                uVar2 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                uVar3 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                local_2c = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                    CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                *param_2 = *param_2 + 1;
              }
              else if (bVar5 == 1) {
                local_2c = (uint)*(byte *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
              }
            }
          }
          else if ((local_15 & 0x40) == 0) {
            local_2c = local_15 & 0x3f;
            if ((local_15 & 0x20) != 0) {
              local_2c = ~(~((uint)local_15 << 0x1a) >> 0x1a);
            }
          }
          else {
            local_2c = local_15 & 0x3f;
          }
          if ((local_15 & 0x40) == 0) {
            if ((((7 < local_16) && (local_16 < 0xb)) &&
                (*(int *)(ParMin + (local_16 - 8) * 4) <= (int)local_2c)) &&
               ((int)local_2c <= *(int *)(ParMax + (local_16 - 8) * 4))) {
              local_28 = 0;
            }
            if (local_16 == 0xb) {
              local_28 = 0;
            }
          }
          else {
            local_28 = 0;
          }
          if (local_16 == 0xf) {
            local_28 = 0;
          }
          if (((local_16 == 2) && (local_d = '\x01', (local_15 & 0x40) == 0)) &&
             ((-1 < (int)local_2c && ((int)local_2c < 0x80)))) {
            local_e = (char)local_2c;
            local_28 = 0;
          }
          if (((local_16 == 3) && ((local_15 & 0x40) == 0)) &&
             ((-1 < (int)local_2c && ((int)local_2c < 0x20)))) {
            if (param_3 != 0) {
              *(int *)(param_3 + local_2c * 4) = *param_2;
            }
            local_28 = 0;
          }
          if (local_d == '\0') {
            if ((char)local_15 < '\0') {
              if ((local_15 & 0x40) != 0) {
                if ((local_15 & 0x10) == 0) {
                  local_24 = cValidateCheckAlignment(local_2c,(int)(char)local_16);
                }
                else {
                  local_24 = cValidateCheckAlignment(local_2c,9);
                }
              }
            }
            else if ((local_15 & 0x40) != 0) {
              local_24 = cValidateCheckAlignment(local_2c,(int)(char)local_16);
            }
          }
          local_1c = local_1c >> 4;
          if (local_e != '\0') {
            local_e = local_e + -1;
            local_1c = 10;
          }
        }
        if (local_24 != 0) {
          local_28 = 2;
        }
      } while ((local_16 != 0) && (local_28 == 0));
    }
  }
  return local_28;
}



/* ---------------------------------------------------------------- */
/* cValidateProgram @ 00019e68  (932 bytes) */

undefined4 cValidateProgram(undefined2 param_1,int param_2,undefined4 param_3,char param_4)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  uint local_30;
  int local_2c;
  int local_28;
  uint local_24;
  ushort local_1e;
  int local_1c;
  int local_18;
  ushort local_12;
  uint local_10;
  char local_a;
  byte local_9;
  
  local_10 = 0;
  cValidateSetErrorIndex(0);
  local_24 = *(uint *)(param_2 + 4);
  local_1e = *(ushort *)(param_2 + 10);
  local_30 = (uint)local_1e * 0xc + 0x10;
  local_28 = param_2;
  if ((local_24 < local_30) || (local_1e == 0)) {
    cValidateSetErrorIndex(4);
  }
  else {
    local_18 = param_2 + 4;
    local_1c = 0;
    for (local_12 = 1; local_12 <= local_1e; local_12 = local_12 + 1) {
      local_1c = *(int *)(local_18 + (uint)local_12 * 0xc) + local_1c;
    }
    local_2c = 0;
    local_12 = 1;
    while ((local_12 <= local_1e && (local_2c == 0))) {
      if (*(int *)(local_18 + (uint)local_12 * 0xc) == 0) {
        *(uint *)(local_18 + (uint)local_12 * 0xc) = local_30;
      }
      if ((*(short *)(local_18 + (uint)local_12 * 0xc + 4) == 0) &&
         (*(short *)(local_18 + (uint)local_12 * 0xc + 6) == 1)) {
        if (*(uint *)(local_18 + (uint)local_12 * 0xc) < local_30) {
          local_2c = 4;
        }
        else {
          pcVar3 = (char *)(param_2 + local_30);
          local_30 = local_30 + 1;
          for (local_a = *pcVar3; local_a != '\0'; local_a = local_a + -1) {
            local_9 = *(byte *)(param_2 + local_30);
            uVar1 = local_30 + 1;
            if ((local_9 & 7) == 4) {
              uVar1 = local_30 + 2;
            }
            local_30 = uVar1;
          }
        }
      }
      while ((local_2c == 0 && (local_30 < local_24))) {
        local_10 = local_30;
        local_2c = cValidateBytecode(param_2,&local_30,param_3);
      }
      if (local_2c == 2) {
        cValidateSetErrorIndex(local_10);
      }
      else {
        local_2c = 0;
      }
      local_12 = local_12 + 1;
    }
    if (local_30 != local_24) {
      cValidateSetErrorIndex(local_10);
    }
  }
  if ((*(ushort *)(local_28 + 8) < 0x6e) && (*(short *)(local_28 + 8) != 0)) {
    cValidateSetErrorIndex(8);
  }
  if (param_4 != '\0') {
    cValidateDisassembleProgram(param_1,param_2,param_3);
  }
  iVar2 = cValidateGetErrorIndex();
  if (iVar2 == 0) {
    local_2c = 0;
  }
  else {
    iVar2 = cValidateGetErrorIndex();
    if (iVar2 == 8) {
      local_2c = 0;
    }
    else {
      local_2c = 2;
    }
  }
  return local_2c;
}



/* ---------------------------------------------------------------- */
/* __aeabi_idiv @ 0001a20c  (24 bytes) */

uint __aeabi_idiv(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  bool bVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  bool bVar24;
  bool bVar25;
  bool bVar26;
  bool bVar27;
  bool bVar28;
  bool bVar29;
  bool bVar30;
  bool bVar31;
  bool bVar32;
  bool bVar33;
  bool bVar34;
  bool bVar35;
  
  if (param_2 == 0) {
    bVar5 = (int)param_1 < 0;
    if (0 < (int)param_1) {
      param_1 = 0x7fffffff;
    }
    if (bVar5) {
      param_1 = 0x80000000;
    }
    uVar1 = __aeabi_ldiv0(param_1);
    return uVar1;
  }
  uVar4 = param_1 ^ param_2;
  uVar1 = param_2;
  if ((int)param_2 < 0) {
    uVar1 = -param_2;
  }
  if (uVar1 - 1 == 0) {
    if ((int)param_2 < 0) {
      param_1 = -param_1;
    }
    return param_1;
  }
  uVar3 = param_1;
  if ((int)param_1 < 0) {
    uVar3 = -param_1;
  }
  if (uVar3 <= uVar1) {
    if (uVar3 < uVar1) {
      param_1 = 0;
    }
    if (uVar3 == uVar1) {
      param_1 = (int)uVar4 >> 0x1f | 1;
    }
    return param_1;
  }
  if ((uVar1 & uVar1 - 1) == 0) {
    uVar3 = uVar3 >> (0x1fU - LZCOUNT(uVar1) & 0xff);
    if ((int)uVar4 < 0) {
      uVar3 = -uVar3;
    }
    return uVar3;
  }
  iVar2 = 0x1f - (LZCOUNT(uVar1) - LZCOUNT(uVar3));
  if (iVar2 != 0) {
                    /* WARNING: Could not recover jumptable at 0x0001a254. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(iVar2 * 0xc + 0x1a25c))();
    return uVar1;
  }
  bVar5 = uVar1 << 0x1f <= uVar3;
  if (bVar5) {
    uVar3 = uVar3 + uVar1 * -0x80000000;
  }
  bVar6 = uVar1 << 0x1e <= uVar3;
  if (bVar6) {
    uVar3 = uVar3 + uVar1 * -0x40000000;
  }
  bVar7 = uVar1 << 0x1d <= uVar3;
  if (bVar7) {
    uVar3 = uVar3 + uVar1 * -0x20000000;
  }
  bVar8 = uVar1 << 0x1c <= uVar3;
  if (bVar8) {
    uVar3 = uVar3 + uVar1 * -0x10000000;
  }
  bVar9 = uVar1 << 0x1b <= uVar3;
  if (bVar9) {
    uVar3 = uVar3 + uVar1 * -0x8000000;
  }
  bVar10 = uVar1 << 0x1a <= uVar3;
  if (bVar10) {
    uVar3 = uVar3 + uVar1 * -0x4000000;
  }
  bVar11 = uVar1 << 0x19 <= uVar3;
  if (bVar11) {
    uVar3 = uVar3 + uVar1 * -0x2000000;
  }
  bVar12 = uVar1 << 0x18 <= uVar3;
  if (bVar12) {
    uVar3 = uVar3 + uVar1 * -0x1000000;
  }
  bVar13 = uVar1 << 0x17 <= uVar3;
  if (bVar13) {
    uVar3 = uVar3 + uVar1 * -0x800000;
  }
  bVar14 = uVar1 << 0x16 <= uVar3;
  if (bVar14) {
    uVar3 = uVar3 + uVar1 * -0x400000;
  }
  bVar15 = uVar1 << 0x15 <= uVar3;
  if (bVar15) {
    uVar3 = uVar3 + uVar1 * -0x200000;
  }
  bVar16 = uVar1 << 0x14 <= uVar3;
  if (bVar16) {
    uVar3 = uVar3 + uVar1 * -0x100000;
  }
  bVar17 = uVar1 << 0x13 <= uVar3;
  if (bVar17) {
    uVar3 = uVar3 + uVar1 * -0x80000;
  }
  bVar18 = uVar1 << 0x12 <= uVar3;
  if (bVar18) {
    uVar3 = uVar3 + uVar1 * -0x40000;
  }
  bVar19 = uVar1 << 0x11 <= uVar3;
  if (bVar19) {
    uVar3 = uVar3 + uVar1 * -0x20000;
  }
  bVar20 = uVar1 << 0x10 <= uVar3;
  if (bVar20) {
    uVar3 = uVar3 + uVar1 * -0x10000;
  }
  bVar21 = uVar1 << 0xf <= uVar3;
  if (bVar21) {
    uVar3 = uVar3 + uVar1 * -0x8000;
  }
  bVar22 = uVar1 << 0xe <= uVar3;
  if (bVar22) {
    uVar3 = uVar3 + uVar1 * -0x4000;
  }
  bVar23 = uVar1 << 0xd <= uVar3;
  if (bVar23) {
    uVar3 = uVar3 + uVar1 * -0x2000;
  }
  bVar24 = uVar1 << 0xc <= uVar3;
  if (bVar24) {
    uVar3 = uVar3 + uVar1 * -0x1000;
  }
  bVar25 = uVar1 << 0xb <= uVar3;
  if (bVar25) {
    uVar3 = uVar3 + uVar1 * -0x800;
  }
  bVar26 = uVar1 << 10 <= uVar3;
  if (bVar26) {
    uVar3 = uVar3 + uVar1 * -0x400;
  }
  bVar27 = uVar1 << 9 <= uVar3;
  if (bVar27) {
    uVar3 = uVar3 + uVar1 * -0x200;
  }
  bVar28 = uVar1 << 8 <= uVar3;
  if (bVar28) {
    uVar3 = uVar3 + uVar1 * -0x100;
  }
  bVar29 = uVar1 << 7 <= uVar3;
  if (bVar29) {
    uVar3 = uVar3 + uVar1 * -0x80;
  }
  bVar30 = uVar1 << 6 <= uVar3;
  if (bVar30) {
    uVar3 = uVar3 + uVar1 * -0x40;
  }
  bVar31 = uVar1 << 5 <= uVar3;
  if (bVar31) {
    uVar3 = uVar3 + uVar1 * -0x20;
  }
  bVar32 = uVar1 << 4 <= uVar3;
  if (bVar32) {
    uVar3 = uVar3 + uVar1 * -0x10;
  }
  bVar33 = uVar1 << 3 <= uVar3;
  if (bVar33) {
    uVar3 = uVar3 + uVar1 * -8;
  }
  bVar34 = uVar1 << 2 <= uVar3;
  if (bVar34) {
    uVar3 = uVar3 + uVar1 * -4;
  }
  bVar35 = uVar1 << 1 <= uVar3;
  if (bVar35) {
    uVar3 = uVar3 + uVar1 * -2;
  }
  uVar1 = (((((((((((((((((((((((((((((((uint)bVar5 * 2 + (uint)bVar6) * 2 + (uint)bVar7) * 2 +
                                     (uint)bVar8) * 2 + (uint)bVar9) * 2 + (uint)bVar10) * 2 +
                                  (uint)bVar11) * 2 + (uint)bVar12) * 2 + (uint)bVar13) * 2 +
                               (uint)bVar14) * 2 + (uint)bVar15) * 2 + (uint)bVar16) * 2 +
                            (uint)bVar17) * 2 + (uint)bVar18) * 2 + (uint)bVar19) * 2 + (uint)bVar20
                         ) * 2 + (uint)bVar21) * 2 + (uint)bVar22) * 2 + (uint)bVar23) * 2 +
                     (uint)bVar24) * 2 + (uint)bVar25) * 2 + (uint)bVar26) * 2 + (uint)bVar27) * 2 +
                 (uint)bVar28) * 2 + (uint)bVar29) * 2 + (uint)bVar30) * 2 + (uint)bVar31) * 2 +
             (uint)bVar32) * 2 + (uint)bVar33) * 2 + (uint)bVar34) * 2 + (uint)bVar35) * 2 +
          (uint)(uVar1 <= uVar3);
  if ((int)uVar4 < 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* .divsi3_nodiv0 @ 0001a214  (520 bytes) */

uint _divsi3_nodiv0(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool in_NG;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  bool bVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  bool bVar24;
  bool bVar25;
  bool bVar26;
  bool bVar27;
  bool bVar28;
  bool bVar29;
  bool bVar30;
  bool bVar31;
  bool bVar32;
  bool bVar33;
  bool bVar34;
  bool bVar35;
  
  uVar4 = param_1 ^ param_2;
  uVar1 = param_2;
  if (in_NG) {
    uVar1 = -param_2;
  }
  if (uVar1 - 1 == 0) {
    if ((int)param_2 < 0) {
      param_1 = -param_1;
    }
    return param_1;
  }
  uVar3 = param_1;
  if ((int)param_1 < 0) {
    uVar3 = -param_1;
  }
  if (uVar3 <= uVar1) {
    if (uVar3 < uVar1) {
      param_1 = 0;
    }
    if (uVar3 == uVar1) {
      param_1 = (int)uVar4 >> 0x1f | 1;
    }
    return param_1;
  }
  if ((uVar1 & uVar1 - 1) == 0) {
    uVar3 = uVar3 >> (0x1fU - LZCOUNT(uVar1) & 0xff);
    if ((int)uVar4 < 0) {
      uVar3 = -uVar3;
    }
    return uVar3;
  }
  iVar2 = 0x1f - (LZCOUNT(uVar1) - LZCOUNT(uVar3));
  if (iVar2 != 0) {
                    /* WARNING: Could not recover jumptable at 0x0001a254. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(iVar2 * 0xc + 0x1a25c))();
    return uVar1;
  }
  bVar5 = uVar1 << 0x1f <= uVar3;
  if (bVar5) {
    uVar3 = uVar3 + uVar1 * -0x80000000;
  }
  bVar6 = uVar1 << 0x1e <= uVar3;
  if (bVar6) {
    uVar3 = uVar3 + uVar1 * -0x40000000;
  }
  bVar7 = uVar1 << 0x1d <= uVar3;
  if (bVar7) {
    uVar3 = uVar3 + uVar1 * -0x20000000;
  }
  bVar8 = uVar1 << 0x1c <= uVar3;
  if (bVar8) {
    uVar3 = uVar3 + uVar1 * -0x10000000;
  }
  bVar9 = uVar1 << 0x1b <= uVar3;
  if (bVar9) {
    uVar3 = uVar3 + uVar1 * -0x8000000;
  }
  bVar10 = uVar1 << 0x1a <= uVar3;
  if (bVar10) {
    uVar3 = uVar3 + uVar1 * -0x4000000;
  }
  bVar11 = uVar1 << 0x19 <= uVar3;
  if (bVar11) {
    uVar3 = uVar3 + uVar1 * -0x2000000;
  }
  bVar12 = uVar1 << 0x18 <= uVar3;
  if (bVar12) {
    uVar3 = uVar3 + uVar1 * -0x1000000;
  }
  bVar13 = uVar1 << 0x17 <= uVar3;
  if (bVar13) {
    uVar3 = uVar3 + uVar1 * -0x800000;
  }
  bVar14 = uVar1 << 0x16 <= uVar3;
  if (bVar14) {
    uVar3 = uVar3 + uVar1 * -0x400000;
  }
  bVar15 = uVar1 << 0x15 <= uVar3;
  if (bVar15) {
    uVar3 = uVar3 + uVar1 * -0x200000;
  }
  bVar16 = uVar1 << 0x14 <= uVar3;
  if (bVar16) {
    uVar3 = uVar3 + uVar1 * -0x100000;
  }
  bVar17 = uVar1 << 0x13 <= uVar3;
  if (bVar17) {
    uVar3 = uVar3 + uVar1 * -0x80000;
  }
  bVar18 = uVar1 << 0x12 <= uVar3;
  if (bVar18) {
    uVar3 = uVar3 + uVar1 * -0x40000;
  }
  bVar19 = uVar1 << 0x11 <= uVar3;
  if (bVar19) {
    uVar3 = uVar3 + uVar1 * -0x20000;
  }
  bVar20 = uVar1 << 0x10 <= uVar3;
  if (bVar20) {
    uVar3 = uVar3 + uVar1 * -0x10000;
  }
  bVar21 = uVar1 << 0xf <= uVar3;
  if (bVar21) {
    uVar3 = uVar3 + uVar1 * -0x8000;
  }
  bVar22 = uVar1 << 0xe <= uVar3;
  if (bVar22) {
    uVar3 = uVar3 + uVar1 * -0x4000;
  }
  bVar23 = uVar1 << 0xd <= uVar3;
  if (bVar23) {
    uVar3 = uVar3 + uVar1 * -0x2000;
  }
  bVar24 = uVar1 << 0xc <= uVar3;
  if (bVar24) {
    uVar3 = uVar3 + uVar1 * -0x1000;
  }
  bVar25 = uVar1 << 0xb <= uVar3;
  if (bVar25) {
    uVar3 = uVar3 + uVar1 * -0x800;
  }
  bVar26 = uVar1 << 10 <= uVar3;
  if (bVar26) {
    uVar3 = uVar3 + uVar1 * -0x400;
  }
  bVar27 = uVar1 << 9 <= uVar3;
  if (bVar27) {
    uVar3 = uVar3 + uVar1 * -0x200;
  }
  bVar28 = uVar1 << 8 <= uVar3;
  if (bVar28) {
    uVar3 = uVar3 + uVar1 * -0x100;
  }
  bVar29 = uVar1 << 7 <= uVar3;
  if (bVar29) {
    uVar3 = uVar3 + uVar1 * -0x80;
  }
  bVar30 = uVar1 << 6 <= uVar3;
  if (bVar30) {
    uVar3 = uVar3 + uVar1 * -0x40;
  }
  bVar31 = uVar1 << 5 <= uVar3;
  if (bVar31) {
    uVar3 = uVar3 + uVar1 * -0x20;
  }
  bVar32 = uVar1 << 4 <= uVar3;
  if (bVar32) {
    uVar3 = uVar3 + uVar1 * -0x10;
  }
  bVar33 = uVar1 << 3 <= uVar3;
  if (bVar33) {
    uVar3 = uVar3 + uVar1 * -8;
  }
  bVar34 = uVar1 << 2 <= uVar3;
  if (bVar34) {
    uVar3 = uVar3 + uVar1 * -4;
  }
  bVar35 = uVar1 << 1 <= uVar3;
  if (bVar35) {
    uVar3 = uVar3 + uVar1 * -2;
  }
  uVar1 = (((((((((((((((((((((((((((((((uint)bVar5 * 2 + (uint)bVar6) * 2 + (uint)bVar7) * 2 +
                                     (uint)bVar8) * 2 + (uint)bVar9) * 2 + (uint)bVar10) * 2 +
                                  (uint)bVar11) * 2 + (uint)bVar12) * 2 + (uint)bVar13) * 2 +
                               (uint)bVar14) * 2 + (uint)bVar15) * 2 + (uint)bVar16) * 2 +
                            (uint)bVar17) * 2 + (uint)bVar18) * 2 + (uint)bVar19) * 2 + (uint)bVar20
                         ) * 2 + (uint)bVar21) * 2 + (uint)bVar22) * 2 + (uint)bVar23) * 2 +
                     (uint)bVar24) * 2 + (uint)bVar25) * 2 + (uint)bVar26) * 2 + (uint)bVar27) * 2 +
                 (uint)bVar28) * 2 + (uint)bVar29) * 2 + (uint)bVar30) * 2 + (uint)bVar31) * 2 +
             (uint)bVar32) * 2 + (uint)bVar33) * 2 + (uint)bVar34) * 2 + (uint)bVar35) * 2 +
          (uint)(uVar1 <= uVar3);
  if ((int)uVar4 < 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* __aeabi_idivmod @ 0001a42c  (32 bytes) */

void __aeabi_idivmod(int param_1,int param_2)

{
  bool bVar1;
  
  if (param_2 != 0) {
    _divsi3_nodiv0();
    return;
  }
  bVar1 = param_1 < 0;
  if (0 < param_1) {
    param_1 = 0x7fffffff;
  }
  if (bVar1) {
    param_1 = -0x80000000;
  }
  __aeabi_ldiv0(param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_drsub @ 0001a44c  (8 bytes) */

void __aeabi_drsub(undefined4 param_1,uint param_2)

{
  __aeabi_dadd(param_1,param_2 ^ 0x80000000);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_dsub @ 0001a454  (4 bytes) */

ulonglong __aeabi_dsub(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  bool bVar14;
  bool bVar15;
  
  uVar6 = param_4 ^ 0x80000000;
  uVar10 = param_2 << 1;
  iVar8 = (int)uVar10 >> 0x15;
  iVar1 = (int)(param_4 << 1) >> 0x15;
  if ((((((param_2 ^ param_4) & 0x7fffffff) == 0 && param_1 == param_3 ||
        uVar10 == 0 && param_1 == 0) || param_4 << 1 == 0 && param_3 == 0) || iVar8 == -1) ||
      iVar1 == -1) {
    if (iVar8 == -1 || iVar1 == -1) {
      uVar10 = param_3;
      uVar5 = uVar6;
      if (iVar8 == -1) {
        uVar10 = param_1;
        uVar5 = param_2;
      }
      if (iVar8 != -1 || iVar1 != -1) {
        param_3 = uVar10;
        uVar6 = uVar5;
      }
      bVar14 = (uVar5 & 0xfffff) == 0;
      bVar15 = uVar10 == 0 && bVar14;
      if (uVar10 == 0 && bVar14) {
        bVar15 = param_3 == 0 && (uVar6 & 0xfffff) == 0;
      }
      if (!bVar15 || uVar5 != uVar6) {
        uVar5 = uVar5 | 0x80000;
      }
      return CONCAT44(uVar5,uVar10);
    }
    if (((param_2 ^ param_4) & 0x7fffffff) != 0 || param_1 != param_3) {
      if (uVar10 == 0 && param_1 == 0) {
        param_1 = param_3;
        param_2 = uVar6;
      }
      return CONCAT44(param_2,param_1);
    }
    if (param_2 != uVar6) {
      return 0;
    }
    if ((param_2 & 0x7fffffff) >> 0x14 == 0) {
      bVar2 = (byte)(param_1 >> 0x1f);
      uVar10 = param_2 * 2 + (uint)bVar2;
      if (CARRY4(param_2,param_2) || CARRY4(param_2 * 2,(uint)bVar2)) {
        uVar10 = uVar10 | 0x80000000;
      }
      return CONCAT44(uVar10,param_1 << 1);
    }
    if (uVar10 < 0xffc00000) {
      return CONCAT44(param_2 + 0x100000,param_1);
    }
    param_2 = param_2 & 0x80000000;
LAB_0001a6c8:
    return (ulonglong)(param_2 | 0x7ff00000) << 0x20;
  }
  uVar10 = (param_2 & 0x7fffffff) >> 0x14;
  uVar5 = (param_4 & 0x7fffffff) >> 0x14;
  uVar12 = uVar5 - uVar10;
  bVar14 = uVar12 != 0;
  if (uVar5 < uVar10) {
    uVar12 = -uVar12;
  }
  uVar11 = param_1;
  uVar7 = param_2;
  if (bVar14 && uVar10 <= uVar5) {
    uVar10 = uVar10 + uVar12;
    uVar11 = param_3;
    uVar7 = uVar6;
    param_3 = param_1;
    uVar6 = param_2;
  }
  if (0x36 < uVar12) {
    return CONCAT44(uVar7,uVar11);
  }
  uVar5 = uVar7 & 0xfffff | 0x100000;
  if ((uVar7 & 0x80000000) != 0) {
    bVar14 = uVar11 != 0;
    uVar11 = -uVar11;
    uVar5 = -(uVar5 + bVar14);
  }
  uVar7 = uVar6 & 0xfffff | 0x100000;
  if ((uVar6 & 0x80000000) != 0) {
    bVar14 = param_3 != 0;
    param_3 = -param_3;
    uVar7 = -(uVar7 + bVar14);
  }
  if (uVar10 == uVar12) {
    uVar7 = uVar7 ^ 0x100000;
    if (uVar10 == 0) {
      uVar5 = uVar5 ^ 0x100000;
      uVar10 = 1;
    }
    else {
      uVar12 = uVar12 - 1;
    }
  }
  uVar6 = -uVar12 + 0x20;
  if ((int)uVar12 < 0x21) {
    uVar13 = param_3 << (uVar6 & 0xff);
    param_3 = param_3 >> (uVar12 & 0xff);
    uVar4 = uVar11 + param_3;
    uVar9 = uVar7 << (uVar6 & 0xff);
    uVar6 = uVar4 + uVar9;
    uVar5 = uVar5 + CARRY4(uVar11,param_3) + ((int)uVar7 >> (uVar12 & 0xff)) +
            (uint)CARRY4(uVar4,uVar9);
  }
  else {
    uVar13 = uVar7 << (-uVar12 + 0x40 & 0xff);
    if (param_3 != 0) {
      uVar13 = uVar13 | 2;
    }
    uVar12 = (int)uVar7 >> (uVar12 - 0x20 & 0xff);
    uVar6 = uVar11 + uVar12;
    uVar5 = uVar5 + ((int)uVar7 >> 0x1f) + (uint)CARRY4(uVar11,uVar12);
  }
  param_2 = uVar5 & 0x80000000;
  uVar12 = uVar5;
  if ((int)uVar5 < 0) {
    bVar14 = uVar13 == 0;
    uVar13 = -uVar13;
    uVar12 = -uVar6;
    uVar6 = -(uVar6 + !bVar14);
    uVar12 = -(uVar5 + (bVar14 <= uVar12));
  }
  if (0xfffff < uVar12) {
    uVar11 = uVar10 - 1;
    if (0x1fffff < uVar12) {
      bVar2 = (byte)uVar12;
      uVar12 = uVar12 >> 1;
      bVar3 = (byte)uVar6;
      uVar6 = (uint)(bVar2 & 1) << 0x1f | uVar6 >> 1;
      uVar13 = (uint)(bVar3 & 1) << 0x1f | uVar13 >> 1;
      uVar11 = uVar10;
      if (0xffbfffff < uVar10 << 0x15) goto LAB_0001a6c8;
    }
LAB_0001a570:
    bVar14 = 0x7fffffff < uVar13;
    if (uVar13 == 0x80000000) {
      bVar14 = (bool)((byte)uVar6 & 1);
    }
    return CONCAT44(uVar12 + uVar11 * 0x100000 + (uint)CARRY4(uVar6,(uint)bVar14) | param_2,
                    uVar6 + bVar14);
  }
  bVar2 = (byte)(uVar13 >> 0x1f);
  uVar13 = uVar13 << 1;
  uVar11 = uVar6 * 2;
  bVar14 = CARRY4(uVar6,uVar6);
  uVar6 = uVar6 * 2 + (uint)bVar2;
  uVar12 = uVar12 * 2 + (uint)(bVar14 || CARRY4(uVar11,(uint)bVar2));
  uVar11 = uVar10 - 2;
  if ((uVar12 & 0x100000) != 0) goto LAB_0001a570;
  uVar10 = uVar6;
  uVar7 = uVar12;
  if (uVar12 == 0) {
    uVar10 = 0;
    uVar7 = uVar6;
  }
  iVar8 = LZCOUNT(uVar7);
  if (uVar12 == 0) {
    iVar8 = iVar8 + 0x20;
  }
  uVar9 = iVar8 - 0xb;
  bVar15 = SBORROW4(uVar9,0x20);
  uVar6 = iVar8 - 0x2b;
  bVar14 = uVar6 == 0;
  uVar12 = uVar6;
  if ((int)uVar9 < 0x20) {
    bVar15 = SCARRY4(uVar6,0xc);
    uVar12 = iVar8 - 0x1f;
    bVar14 = uVar12 == 0;
    if (!bVar14 && -0xd < (int)uVar6) {
      uVar10 = uVar7 << (uVar9 & 0xff);
      uVar7 = uVar7 >> (0xc - uVar12 & 0xff);
      goto LAB_0001a5f0;
    }
    uVar6 = uVar9;
  }
  if (bVar14 || (int)uVar12 < 0 != bVar15) {
    uVar13 = 0x20 - uVar6;
  }
  uVar7 = uVar7 << (uVar6 & 0xff);
  if (bVar14 || (int)uVar12 < 0 != bVar15) {
    uVar7 = uVar7 | uVar10 >> (uVar13 & 0xff);
    uVar10 = uVar10 << (uVar6 & 0xff);
  }
LAB_0001a5f0:
  if ((int)uVar9 <= (int)uVar11) {
    return CONCAT44(uVar7 + (uVar11 - uVar9) * 0x100000 | param_2,uVar10);
  }
  uVar6 = ~(uVar11 - uVar9);
  if (0x1e < (int)uVar6) {
    return CONCAT44(uVar5,uVar7 >> (uVar6 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar6 - 0x13 == 0 || (int)(uVar6 - 0x1f) < -0xc) {
    uVar6 = uVar6 + 1;
    return CONCAT44(param_2 | uVar7 >> (uVar6 & 0xff),
                    uVar10 >> (uVar6 & 0xff) | uVar7 << (0x20 - uVar6 & 0xff));
  }
  uVar6 = 0xc - (uVar6 - 0x13);
  return CONCAT44(uVar5,uVar10 >> (0x20 - uVar6 & 0xff) | uVar7 << (uVar6 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __aeabi_dadd @ 0001a458  (684 bytes) */

ulonglong __aeabi_dadd(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  bool bVar14;
  bool bVar15;
  
  uVar9 = param_2 << 1;
  iVar7 = (int)uVar9 >> 0x15;
  iVar1 = (int)(param_4 << 1) >> 0x15;
  if ((((((param_2 ^ param_4) & 0x7fffffff) == 0 && param_1 == param_3 || uVar9 == 0 && param_1 == 0
        ) || param_4 << 1 == 0 && param_3 == 0) || iVar7 == -1) || iVar1 == -1) {
    if (iVar7 == -1 || iVar1 == -1) {
      uVar9 = param_3;
      uVar5 = param_4;
      if (iVar7 == -1) {
        uVar9 = param_1;
        uVar5 = param_2;
      }
      if (iVar7 != -1 || iVar1 != -1) {
        param_3 = uVar9;
        param_4 = uVar5;
      }
      bVar14 = (uVar5 & 0xfffff) == 0;
      bVar15 = uVar9 == 0 && bVar14;
      if (uVar9 == 0 && bVar14) {
        bVar15 = param_3 == 0 && (param_4 & 0xfffff) == 0;
      }
      if (!bVar15 || uVar5 != param_4) {
        uVar5 = uVar5 | 0x80000;
      }
      return CONCAT44(uVar5,uVar9);
    }
    if (((param_2 ^ param_4) & 0x7fffffff) != 0 || param_1 != param_3) {
      if (uVar9 == 0 && param_1 == 0) {
        param_1 = param_3;
        param_2 = param_4;
      }
      return CONCAT44(param_2,param_1);
    }
    if (param_2 != param_4) {
      return 0;
    }
    if ((param_2 & 0x7fffffff) >> 0x14 == 0) {
      bVar2 = (byte)(param_1 >> 0x1f);
      uVar9 = param_2 * 2 + (uint)bVar2;
      if (CARRY4(param_2,param_2) || CARRY4(param_2 * 2,(uint)bVar2)) {
        uVar9 = uVar9 | 0x80000000;
      }
      return CONCAT44(uVar9,param_1 << 1);
    }
    if (uVar9 < 0xffc00000) {
      return CONCAT44(param_2 + 0x100000,param_1);
    }
    param_2 = param_2 & 0x80000000;
LAB_0001a6c8:
    return (ulonglong)(param_2 | 0x7ff00000) << 0x20;
  }
  uVar9 = (param_2 & 0x7fffffff) >> 0x14;
  uVar5 = (param_4 & 0x7fffffff) >> 0x14;
  uVar11 = uVar5 - uVar9;
  bVar14 = uVar11 != 0;
  if (uVar5 < uVar9) {
    uVar11 = -uVar11;
  }
  uVar10 = param_1;
  uVar6 = param_2;
  if (bVar14 && uVar9 <= uVar5) {
    uVar9 = uVar9 + uVar11;
    uVar10 = param_3;
    uVar6 = param_4;
    param_3 = param_1;
    param_4 = param_2;
  }
  if (0x36 < uVar11) {
    return CONCAT44(uVar6,uVar10);
  }
  uVar5 = uVar6 & 0xfffff | 0x100000;
  if ((uVar6 & 0x80000000) != 0) {
    bVar14 = uVar10 != 0;
    uVar10 = -uVar10;
    uVar5 = -(uVar5 + bVar14);
  }
  uVar6 = param_4 & 0xfffff | 0x100000;
  if ((param_4 & 0x80000000) != 0) {
    bVar14 = param_3 != 0;
    param_3 = -param_3;
    uVar6 = -(uVar6 + bVar14);
  }
  if (uVar9 == uVar11) {
    uVar6 = uVar6 ^ 0x100000;
    if (uVar9 == 0) {
      uVar5 = uVar5 ^ 0x100000;
      uVar9 = 1;
    }
    else {
      uVar11 = uVar11 - 1;
    }
  }
  uVar13 = -uVar11 + 0x20;
  if ((int)uVar11 < 0x21) {
    uVar12 = param_3 << (uVar13 & 0xff);
    param_3 = param_3 >> (uVar11 & 0xff);
    uVar4 = uVar10 + param_3;
    uVar8 = uVar6 << (uVar13 & 0xff);
    uVar13 = uVar4 + uVar8;
    uVar5 = uVar5 + CARRY4(uVar10,param_3) + ((int)uVar6 >> (uVar11 & 0xff)) +
            (uint)CARRY4(uVar4,uVar8);
  }
  else {
    uVar12 = uVar6 << (-uVar11 + 0x40 & 0xff);
    if (param_3 != 0) {
      uVar12 = uVar12 | 2;
    }
    uVar11 = (int)uVar6 >> (uVar11 - 0x20 & 0xff);
    uVar13 = uVar10 + uVar11;
    uVar5 = uVar5 + ((int)uVar6 >> 0x1f) + (uint)CARRY4(uVar10,uVar11);
  }
  param_2 = uVar5 & 0x80000000;
  uVar11 = uVar5;
  if ((int)uVar5 < 0) {
    bVar14 = uVar12 == 0;
    uVar12 = -uVar12;
    uVar11 = -uVar13;
    uVar13 = -(uVar13 + !bVar14);
    uVar11 = -(uVar5 + (bVar14 <= uVar11));
  }
  if (0xfffff < uVar11) {
    uVar10 = uVar9 - 1;
    if (0x1fffff < uVar11) {
      bVar2 = (byte)uVar11;
      uVar11 = uVar11 >> 1;
      bVar3 = (byte)uVar13;
      uVar13 = (uint)(bVar2 & 1) << 0x1f | uVar13 >> 1;
      uVar12 = (uint)(bVar3 & 1) << 0x1f | uVar12 >> 1;
      uVar10 = uVar9;
      if (0xffbfffff < uVar9 << 0x15) goto LAB_0001a6c8;
    }
LAB_0001a570:
    bVar14 = 0x7fffffff < uVar12;
    if (uVar12 == 0x80000000) {
      bVar14 = (bool)((byte)uVar13 & 1);
    }
    return CONCAT44(uVar11 + uVar10 * 0x100000 + (uint)CARRY4(uVar13,(uint)bVar14) | param_2,
                    uVar13 + bVar14);
  }
  bVar2 = (byte)(uVar12 >> 0x1f);
  uVar12 = uVar12 << 1;
  uVar10 = uVar13 * 2;
  bVar14 = CARRY4(uVar13,uVar13);
  uVar13 = uVar13 * 2 + (uint)bVar2;
  uVar11 = uVar11 * 2 + (uint)(bVar14 || CARRY4(uVar10,(uint)bVar2));
  uVar10 = uVar9 - 2;
  if ((uVar11 & 0x100000) != 0) goto LAB_0001a570;
  uVar9 = uVar13;
  uVar6 = uVar11;
  if (uVar11 == 0) {
    uVar9 = 0;
    uVar6 = uVar13;
  }
  iVar7 = LZCOUNT(uVar6);
  if (uVar11 == 0) {
    iVar7 = iVar7 + 0x20;
  }
  uVar8 = iVar7 - 0xb;
  bVar15 = SBORROW4(uVar8,0x20);
  uVar11 = iVar7 - 0x2b;
  bVar14 = uVar11 == 0;
  uVar13 = uVar11;
  if ((int)uVar8 < 0x20) {
    bVar15 = SCARRY4(uVar11,0xc);
    uVar13 = iVar7 - 0x1f;
    bVar14 = uVar13 == 0;
    if (!bVar14 && -0xd < (int)uVar11) {
      uVar9 = uVar6 << (uVar8 & 0xff);
      uVar6 = uVar6 >> (0xc - uVar13 & 0xff);
      goto LAB_0001a5f0;
    }
    uVar11 = uVar8;
  }
  if (bVar14 || (int)uVar13 < 0 != bVar15) {
    uVar12 = 0x20 - uVar11;
  }
  uVar6 = uVar6 << (uVar11 & 0xff);
  if (bVar14 || (int)uVar13 < 0 != bVar15) {
    uVar6 = uVar6 | uVar9 >> (uVar12 & 0xff);
    uVar9 = uVar9 << (uVar11 & 0xff);
  }
LAB_0001a5f0:
  if ((int)uVar8 <= (int)uVar10) {
    return CONCAT44(uVar6 + (uVar10 - uVar8) * 0x100000 | param_2,uVar9);
  }
  uVar11 = ~(uVar10 - uVar8);
  if (0x1e < (int)uVar11) {
    return CONCAT44(uVar5,uVar6 >> (uVar11 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar11 - 0x13 == 0 || (int)(uVar11 - 0x1f) < -0xc) {
    uVar11 = uVar11 + 1;
    return CONCAT44(param_2 | uVar6 >> (uVar11 & 0xff),
                    uVar9 >> (uVar11 & 0xff) | uVar6 << (0x20 - uVar11 & 0xff));
  }
  uVar11 = 0xc - (uVar11 - 0x13);
  return CONCAT44(uVar5,uVar9 >> (0x20 - uVar11 & 0xff) | uVar6 << (uVar11 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __floatunsidf @ 0001a704  (36 bytes) */

ulonglong __floatunsidf(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint in_r12;
  bool bVar6;
  bool bVar7;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar1 = 0;
  iVar4 = LZCOUNT(param_1);
  uVar5 = iVar4 + 0x15;
  bVar7 = SBORROW4(uVar5,0x20);
  uVar2 = iVar4 - 0xb;
  bVar6 = uVar2 == 0;
  uVar3 = uVar2;
  if (uVar5 < 0x20) {
    bVar7 = SCARRY4(uVar2,0xc);
    uVar3 = iVar4 + 1;
    bVar6 = uVar3 == 0;
    if (!bVar6 && -0xd < (int)uVar2) {
      uVar1 = param_1 << uVar5;
      param_1 = param_1 >> (0xc - uVar3 & 0xff);
      goto LAB_0001a5f0;
    }
    uVar2 = uVar5;
  }
  if (bVar6 || (int)uVar3 < 0 != bVar7) {
    in_r12 = 0x20 - uVar2;
  }
  param_1 = param_1 << (uVar2 & 0xff);
  if (bVar6 || (int)uVar3 < 0 != bVar7) {
    param_1 = param_1 | 0U >> (in_r12 & 0xff);
    uVar1 = 0 << (uVar2 & 0xff);
  }
LAB_0001a5f0:
  if (uVar5 < 0x433) {
    return CONCAT44(param_1 + (0x432 - uVar5) * 0x100000,uVar1);
  }
  uVar2 = ~(0x432 - uVar5);
  if (0x1e < (int)uVar2) {
    return (ulonglong)(param_1 >> (uVar2 - 0x1f & 0xff));
  }
  if (uVar2 - 0x13 == 0 || (int)(uVar2 - 0x1f) < -0xc) {
    uVar2 = uVar2 + 1;
    return CONCAT44(param_1 >> (uVar2 & 0xff),
                    uVar1 >> (uVar2 & 0xff) | param_1 << (0x20 - uVar2 & 0xff));
  }
  uVar2 = 0xc - (uVar2 - 0x13);
  return (ulonglong)(uVar1 >> (0x20 - uVar2 & 0xff) | param_1 << (uVar2 & 0xff));
}



/* ---------------------------------------------------------------- */
/* __aeabi_i2d @ 0001a728  (40 bytes) */

ulonglong __aeabi_i2d(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint in_r12;
  bool bVar8;
  bool bVar9;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar7 = param_1 & 0x80000000;
  uVar2 = param_1;
  if ((int)uVar7 < 0) {
    uVar2 = -param_1;
  }
  uVar1 = 0;
  iVar5 = LZCOUNT(uVar2);
  uVar6 = iVar5 + 0x15;
  bVar9 = SBORROW4(uVar6,0x20);
  uVar3 = iVar5 - 0xb;
  bVar8 = uVar3 == 0;
  uVar4 = uVar3;
  if (uVar6 < 0x20) {
    bVar9 = SCARRY4(uVar3,0xc);
    uVar4 = iVar5 + 1;
    bVar8 = uVar4 == 0;
    if (!bVar8 && -0xd < (int)uVar3) {
      uVar1 = uVar2 << uVar6;
      uVar2 = uVar2 >> (0xc - uVar4 & 0xff);
      goto LAB_0001a5f0;
    }
    uVar3 = uVar6;
  }
  if (bVar8 || (int)uVar4 < 0 != bVar9) {
    in_r12 = 0x20 - uVar3;
  }
  uVar2 = uVar2 << (uVar3 & 0xff);
  if (bVar8 || (int)uVar4 < 0 != bVar9) {
    uVar2 = uVar2 | 0U >> (in_r12 & 0xff);
    uVar1 = 0 << (uVar3 & 0xff);
  }
LAB_0001a5f0:
  if (uVar6 < 0x433) {
    return CONCAT44(uVar2 + (0x432 - uVar6) * 0x100000 | uVar7,uVar1);
  }
  uVar3 = ~(0x432 - uVar6);
  if (0x1e < (int)uVar3) {
    return CONCAT44(param_1,uVar2 >> (uVar3 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar3 - 0x13 == 0 || (int)(uVar3 - 0x1f) < -0xc) {
    uVar3 = uVar3 + 1;
    return CONCAT44(uVar7 | uVar2 >> (uVar3 & 0xff),
                    uVar1 >> (uVar3 & 0xff) | uVar2 << (0x20 - uVar3 & 0xff));
  }
  uVar7 = 0xc - (uVar3 - 0x13);
  return CONCAT44(param_1,uVar1 >> (0x20 - uVar7 & 0xff) | uVar2 << (uVar7 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __extendsfdf2 @ 0001a750  (64 bytes) */

ulonglong __extendsfdf2(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint in_r12;
  bool bVar9;
  bool bVar10;
  
  uVar2 = param_1 << 1;
  bVar9 = uVar2 == 0;
  uVar8 = param_1 & 0x80000000;
  uVar4 = (uint)((int)uVar2 >> 3) >> 1;
  uVar1 = uVar8 | uVar4;
  param_1 = param_1 << 0x1d;
  if (!bVar9) {
    param_4 = uVar2 & 0xff000000;
    bVar9 = param_4 == 0;
  }
  if (!bVar9) {
    bVar9 = param_4 == 0xff000000;
  }
  if (!bVar9) {
    return CONCAT44(uVar1,param_1) ^ 0x3800000000000000;
  }
  if (uVar2 == 0 || param_4 == 0xff000000) {
    return CONCAT44(uVar1,param_1);
  }
  uVar2 = param_1;
  uVar3 = uVar4;
  if (uVar4 == 0) {
    uVar2 = 0;
    uVar3 = param_1;
  }
  iVar6 = LZCOUNT(uVar3);
  if (uVar4 == 0) {
    iVar6 = iVar6 + 0x20;
  }
  uVar7 = iVar6 - 0xb;
  bVar10 = SBORROW4(uVar7,0x20);
  uVar4 = iVar6 - 0x2b;
  bVar9 = uVar4 == 0;
  uVar5 = uVar4;
  if ((int)uVar7 < 0x20) {
    bVar10 = SCARRY4(uVar4,0xc);
    uVar5 = iVar6 - 0x1f;
    bVar9 = uVar5 == 0;
    if (!bVar9 && -0xd < (int)uVar4) {
      uVar2 = uVar3 << (uVar7 & 0xff);
      uVar3 = uVar3 >> (0xc - uVar5 & 0xff);
      goto LAB_0001a5f0;
    }
    uVar4 = uVar7;
  }
  if (bVar9 || (int)uVar5 < 0 != bVar10) {
    in_r12 = 0x20 - uVar4;
  }
  uVar3 = uVar3 << (uVar4 & 0xff);
  if (bVar9 || (int)uVar5 < 0 != bVar10) {
    uVar3 = uVar3 | uVar2 >> (in_r12 & 0xff);
    uVar2 = uVar2 << (uVar4 & 0xff);
  }
LAB_0001a5f0:
  if ((int)uVar7 < 0x381) {
    return CONCAT44(uVar3 + (0x380 - uVar7) * 0x100000 | uVar8,uVar2);
  }
  uVar4 = ~(0x380 - uVar7);
  if (0x1e < (int)uVar4) {
    return CONCAT44(uVar1,uVar3 >> (uVar4 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar4 - 0x13 == 0 || (int)(uVar4 - 0x1f) < -0xc) {
    uVar4 = uVar4 + 1;
    return CONCAT44(uVar8 | uVar3 >> (uVar4 & 0xff),
                    uVar2 >> (uVar4 & 0xff) | uVar3 << (0x20 - uVar4 & 0xff));
  }
  uVar8 = 0xc - (uVar4 - 0x13);
  return CONCAT44(uVar1,uVar2 >> (0x20 - uVar8 & 0xff) | uVar3 << (uVar8 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __aeabi_ul2d @ 0001a790  (20 bytes) */

ulonglong __aeabi_ul2d(uint param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  bool bVar11;
  bool bVar12;
  
  if (param_1 == 0 && param_2 == 0) {
    return CONCAT44(param_2,param_1);
  }
  iVar10 = 0x432;
  uVar9 = 0;
  if (param_2 >> 0x16 != 0) {
    iVar10 = 3;
    if (param_2 >> 0x19 != 0) {
      iVar10 = 6;
    }
    if (param_2 >> 0x1c != 0) {
      iVar10 = iVar10 + 3;
    }
    iVar10 = iVar10 - ((int)param_2 >> 0x1f);
    uVar9 = param_1 << (0x20U - iVar10 & 0xff);
    param_1 = param_1 >> iVar10 | param_2 << (0x20U - iVar10 & 0xff);
    param_2 = param_2 >> iVar10;
    iVar10 = iVar10 + 0x432;
  }
  if (0xfffff < param_2) {
    if (0x1fffff < param_2) {
      bVar1 = (byte)param_2;
      param_2 = param_2 >> 1;
      bVar2 = (byte)param_1;
      param_1 = (uint)(bVar1 & 1) << 0x1f | param_1 >> 1;
      uVar9 = (uint)(bVar2 & 1) << 0x1f | uVar9 >> 1;
      iVar10 = iVar10 + 1;
      if (0xffbfffff < (uint)(iVar10 * 0x200000)) {
        return 0x7ff0000000000000;
      }
    }
LAB_0001a570:
    bVar11 = 0x7fffffff < uVar9;
    if (uVar9 == 0x80000000) {
      bVar11 = (bool)((byte)param_1 & 1);
    }
    return CONCAT44(param_2 + iVar10 * 0x100000 + (uint)CARRY4(param_1,(uint)bVar11),
                    param_1 + bVar11);
  }
  bVar1 = (byte)(uVar9 >> 0x1f);
  uVar9 = uVar9 << 1;
  uVar3 = param_1 * 2;
  bVar11 = CARRY4(param_1,param_1);
  param_1 = param_1 * 2 + (uint)bVar1;
  param_2 = param_2 * 2 + (uint)(bVar11 || CARRY4(uVar3,(uint)bVar1));
  iVar10 = iVar10 + -1;
  if ((param_2 & 0x100000) != 0) goto LAB_0001a570;
  uVar3 = param_1;
  uVar4 = param_2;
  if (param_2 == 0) {
    uVar3 = 0;
    uVar4 = param_1;
  }
  iVar7 = LZCOUNT(uVar4);
  if (param_2 == 0) {
    iVar7 = iVar7 + 0x20;
  }
  uVar8 = iVar7 - 0xb;
  bVar12 = SBORROW4(uVar8,0x20);
  uVar5 = iVar7 - 0x2b;
  bVar11 = uVar5 == 0;
  uVar6 = uVar5;
  if ((int)uVar8 < 0x20) {
    bVar12 = SCARRY4(uVar5,0xc);
    uVar6 = iVar7 - 0x1f;
    bVar11 = uVar6 == 0;
    if (!bVar11 && -0xd < (int)uVar5) {
      uVar3 = uVar4 << (uVar8 & 0xff);
      uVar4 = uVar4 >> (0xc - uVar6 & 0xff);
      goto LAB_0001a5f0;
    }
    uVar5 = uVar8;
  }
  if (bVar11 || (int)uVar6 < 0 != bVar12) {
    uVar9 = 0x20 - uVar5;
  }
  uVar4 = uVar4 << (uVar5 & 0xff);
  if (bVar11 || (int)uVar6 < 0 != bVar12) {
    uVar4 = uVar4 | uVar3 >> (uVar9 & 0xff);
    uVar3 = uVar3 << (uVar5 & 0xff);
  }
LAB_0001a5f0:
  if ((int)uVar8 <= iVar10) {
    return CONCAT44(uVar4 + (iVar10 - uVar8) * 0x100000,uVar3);
  }
  uVar9 = ~(iVar10 - uVar8);
  if (0x1e < (int)uVar9) {
    return (ulonglong)(uVar4 >> (uVar9 - 0x1f & 0xff));
  }
  if (uVar9 - 0x13 == 0 || (int)(uVar9 - 0x1f) < -0xc) {
    uVar9 = uVar9 + 1;
    return CONCAT44(uVar4 >> (uVar9 & 0xff),uVar3 >> (uVar9 & 0xff) | uVar4 << (0x20 - uVar9 & 0xff)
                   );
  }
  uVar9 = 0xc - (uVar9 - 0x13);
  return (ulonglong)(uVar3 >> (0x20 - uVar9 & 0xff) | uVar4 << (uVar9 & 0xff));
}



/* ---------------------------------------------------------------- */
/* __aeabi_l2d @ 0001a7a4  (96 bytes) */

ulonglong __aeabi_l2d(uint param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  bool bVar12;
  bool bVar13;
  
  if (param_1 == 0 && param_2 == 0) {
    return CONCAT44(param_2,param_1);
  }
  uVar10 = param_2 & 0x80000000;
  uVar4 = param_2;
  if ((int)uVar10 < 0) {
    bVar12 = param_1 != 0;
    param_1 = -param_1;
    uVar4 = -(param_2 + bVar12);
  }
  iVar9 = 0x432;
  uVar11 = 0;
  if (uVar4 >> 0x16 != 0) {
    iVar9 = 3;
    if (uVar4 >> 0x19 != 0) {
      iVar9 = 6;
    }
    if (uVar4 >> 0x1c != 0) {
      iVar9 = iVar9 + 3;
    }
    iVar9 = iVar9 - ((int)uVar4 >> 0x1f);
    uVar11 = param_1 << (0x20U - iVar9 & 0xff);
    param_1 = param_1 >> iVar9 | uVar4 << (0x20U - iVar9 & 0xff);
    uVar4 = uVar4 >> iVar9;
    iVar9 = iVar9 + 0x432;
  }
  if (0xfffff < uVar4) {
    if (0x1fffff < uVar4) {
      bVar1 = (byte)uVar4;
      uVar4 = uVar4 >> 1;
      bVar2 = (byte)param_1;
      param_1 = (uint)(bVar1 & 1) << 0x1f | param_1 >> 1;
      uVar11 = (uint)(bVar2 & 1) << 0x1f | uVar11 >> 1;
      iVar9 = iVar9 + 1;
      if (0xffbfffff < (uint)(iVar9 * 0x200000)) {
        return (ulonglong)(uVar10 | 0x7ff00000) << 0x20;
      }
    }
LAB_0001a570:
    bVar12 = 0x7fffffff < uVar11;
    if (uVar11 == 0x80000000) {
      bVar12 = (bool)((byte)param_1 & 1);
    }
    return CONCAT44(uVar4 + iVar9 * 0x100000 + (uint)CARRY4(param_1,(uint)bVar12) | uVar10,
                    param_1 + bVar12);
  }
  bVar1 = (byte)(uVar11 >> 0x1f);
  uVar11 = uVar11 << 1;
  uVar3 = param_1 * 2;
  bVar12 = CARRY4(param_1,param_1);
  param_1 = param_1 * 2 + (uint)bVar1;
  uVar4 = uVar4 * 2 + (uint)(bVar12 || CARRY4(uVar3,(uint)bVar1));
  iVar9 = iVar9 + -1;
  if ((uVar4 & 0x100000) != 0) goto LAB_0001a570;
  uVar3 = param_1;
  uVar5 = uVar4;
  if (uVar4 == 0) {
    uVar3 = 0;
    uVar5 = param_1;
  }
  iVar7 = LZCOUNT(uVar5);
  if (uVar4 == 0) {
    iVar7 = iVar7 + 0x20;
  }
  uVar8 = iVar7 - 0xb;
  bVar13 = SBORROW4(uVar8,0x20);
  uVar4 = iVar7 - 0x2b;
  bVar12 = uVar4 == 0;
  uVar6 = uVar4;
  if ((int)uVar8 < 0x20) {
    bVar13 = SCARRY4(uVar4,0xc);
    uVar6 = iVar7 - 0x1f;
    bVar12 = uVar6 == 0;
    if (!bVar12 && -0xd < (int)uVar4) {
      uVar3 = uVar5 << (uVar8 & 0xff);
      uVar5 = uVar5 >> (0xc - uVar6 & 0xff);
      goto LAB_0001a5f0;
    }
    uVar4 = uVar8;
  }
  if (bVar12 || (int)uVar6 < 0 != bVar13) {
    uVar11 = 0x20 - uVar4;
  }
  uVar5 = uVar5 << (uVar4 & 0xff);
  if (bVar12 || (int)uVar6 < 0 != bVar13) {
    uVar5 = uVar5 | uVar3 >> (uVar11 & 0xff);
    uVar3 = uVar3 << (uVar4 & 0xff);
  }
LAB_0001a5f0:
  if ((int)uVar8 <= iVar9) {
    return CONCAT44(uVar5 + (iVar9 - uVar8) * 0x100000 | uVar10,uVar3);
  }
  uVar4 = ~(iVar9 - uVar8);
  if (0x1e < (int)uVar4) {
    return CONCAT44(param_2,uVar5 >> (uVar4 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar4 - 0x13 == 0 || (int)(uVar4 - 0x1f) < -0xc) {
    uVar4 = uVar4 + 1;
    return CONCAT44(uVar10 | uVar5 >> (uVar4 & 0xff),
                    uVar3 >> (uVar4 & 0xff) | uVar5 << (0x20 - uVar4 & 0xff));
  }
  uVar4 = 0xc - (uVar4 - 0x13);
  return CONCAT44(param_2,uVar3 >> (0x20 - uVar4 & 0xff) | uVar5 << (uVar4 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __aeabi_dmul @ 0001a804  (404 bytes) */

ulonglong __aeabi_dmul(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  ulonglong uVar2;
  byte bVar3;
  uint uVar4;
  uint extraout_r2;
  uint extraout_r3;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint unaff_r5;
  uint uVar8;
  uint uVar9;
  uint extraout_r12;
  uint uVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  ulonglong uVar14;
  
  uVar14 = CONCAT44(param_2,param_1);
  uVar9 = 0x7ff;
  uVar5 = param_2 >> 0x14 & 0x7ff;
  bVar11 = uVar5 == 0;
  if (!bVar11) {
    unaff_r5 = param_4 >> 0x14 & 0x7ff;
    bVar11 = unaff_r5 == 0;
  }
  if (!bVar11) {
    bVar11 = uVar5 == 0x7ff;
  }
  if (!bVar11) {
    bVar11 = unaff_r5 == 0x7ff;
  }
  if (bVar11) {
    uVar14 = FUN_0001a9e4();
    param_3 = extraout_r2;
    param_4 = extraout_r3;
    uVar9 = extraout_r12;
  }
  uVar4 = (uint)(uVar14 >> 0x20);
  uVar8 = (uint)uVar14;
  iVar6 = uVar5 + unaff_r5;
  uVar5 = uVar4 ^ param_4;
  uVar4 = uVar4 & ~(uVar9 << 0x15);
  param_4 = param_4 & ~(uVar9 << 0x15);
  bVar11 = (uVar4 & 0xfffff) == 0;
  bVar12 = uVar8 == 0 && bVar11;
  if (uVar8 != 0 || !bVar11) {
    bVar12 = param_3 == 0 && (param_4 & 0xfffff) == 0;
  }
  uVar4 = uVar4 | 0x100000;
  param_4 = param_4 | 0x100000;
  if (bVar12) {
    uVar8 = uVar8 | param_3;
    param_4 = (uVar5 & 0x80000000 | uVar4) ^ param_4;
    uVar5 = uVar9 >> 1;
    bVar12 = SBORROW4(iVar6,uVar5);
    uVar7 = iVar6 - uVar5;
    bVar11 = uVar7 == 0;
    uVar4 = uVar7;
    if (!bVar11 && (int)uVar5 <= iVar6) {
      bVar12 = SBORROW4(uVar9,uVar7);
      uVar4 = uVar9 - uVar7;
      bVar11 = uVar9 == uVar7;
    }
    if (!bVar11 && (int)uVar4 < 0 == bVar12) {
      return CONCAT44(param_4 | uVar7 * 0x100000,uVar8);
    }
    param_4 = param_4 | 0x100000;
    uVar9 = 0;
    bVar12 = SBORROW4(uVar7,1);
    uVar7 = uVar7 - 1;
    bVar11 = uVar7 == 0;
    uVar5 = uVar7;
  }
  else {
    uVar2 = (ulonglong)param_3 * (uVar14 & 0xffffffff);
    uVar14 = (ulonglong)param_4 * (uVar14 & 0xffffffff) +
             (ulonglong)param_3 * (ulonglong)uVar4 + (uVar2 >> 0x20);
    uVar10 = (uint)uVar14;
    lVar1 = (ulonglong)param_4 * (ulonglong)uVar4 + (uVar14 >> 0x20);
    uVar9 = (uint)lVar1;
    uVar8 = (uint)((ulonglong)lVar1 >> 0x20);
    if ((int)uVar2 != 0) {
      uVar10 = uVar10 | 1;
    }
    uVar7 = (iVar6 + -0xff) - ((uVar8 < 0x200) + 0x300);
    if (uVar8 < 0x200) {
      bVar3 = (byte)(uVar10 >> 0x1f);
      uVar10 = uVar10 << 1;
      lVar1 = CONCAT44(uVar8 * 2 + (uint)(CARRY4(uVar9,uVar9) || CARRY4(uVar9 * 2,(uint)bVar3)),
                       uVar9 * 2 + (uint)bVar3);
    }
    param_4 = uVar5 & 0x80000000 | (int)((ulonglong)lVar1 >> 0x20) << 0xb | (uint)lVar1 >> 0x15;
    uVar8 = (uint)lVar1 << 0xb | uVar10 >> 0x15;
    uVar9 = uVar10 * 0x800;
    bVar13 = 0xfc < uVar7;
    bVar12 = SBORROW4(uVar7,0xfd);
    uVar4 = uVar7 - 0xfd;
    bVar11 = uVar4 == 0;
    uVar5 = uVar4;
    if (bVar13 && !bVar11) {
      bVar13 = 0x6ff < uVar4;
      bVar12 = SBORROW4(uVar4,0x700);
      uVar5 = uVar7 - 0x7fd;
      bVar11 = uVar4 == 0x700;
    }
    if (!bVar13 || bVar11) {
      bVar11 = 0x7fffffff < uVar9;
      if (uVar9 == 0x80000000) {
        bVar11 = (bool)((byte)(uVar10 >> 0x15) & 1);
      }
      return CONCAT44(param_4 + uVar7 * 0x100000 + (uint)CARRY4(uVar8,(uint)bVar11),uVar8 + bVar11);
    }
  }
  if (!bVar11 && (int)uVar5 < 0 == bVar12) {
    return (ulonglong)(param_4 & 0x80000000 | 0x7ff00000) << 0x20;
  }
  if ((int)uVar7 < -0x35) {
    return (ulonglong)(param_4 & 0x80000000) << 0x20;
  }
  uVar5 = -uVar7;
  uVar4 = uVar5 - 0x20;
  if (0x1f < (int)uVar5) {
    uVar7 = uVar8 >> (uVar4 & 0xff) | param_4 << (0x20 - uVar4 & 0xff);
    uVar5 = (param_4 >> (uVar4 & 0xff) & ~((param_4 & 0x80000000) >> (uVar4 & 0xff))) -
            ((int)uVar7 >> 0x1f);
    if ((uVar9 == 0 && uVar8 << (0x20 - uVar4 & 0xff) == 0) && (uVar7 & 0x7fffffff) == 0) {
      uVar5 = uVar5 & ~(uVar7 >> 0x1f);
    }
    return CONCAT44(param_4,uVar5) & 0x80000000ffffffff;
  }
  if (uVar5 - 0x14 == 0 || (int)uVar4 < -0xc) {
    uVar4 = uVar8 << (uVar7 + 0x20 & 0xff);
    uVar8 = uVar8 >> (uVar5 & 0xff) | param_4 << (uVar7 + 0x20 & 0xff);
    uVar7 = uVar8 + -((int)uVar4 >> 0x1f);
    if (uVar9 == 0 && (uVar4 & 0x7fffffff) == 0) {
      uVar7 = uVar7 & ~(uVar4 >> 0x1f);
    }
    return CONCAT44((param_4 & 0x80000000) + ((param_4 & 0x7fffffff) >> (uVar5 & 0xff)) +
                    (uint)CARRY4(uVar8,-((int)uVar4 >> 0x1f)),uVar7);
  }
  uVar4 = 0xc - (uVar5 - 0x14);
  uVar5 = uVar8 << (uVar4 & 0xff);
  uVar8 = uVar8 >> (0x20 - uVar4 & 0xff) | param_4 << (uVar4 & 0xff);
  uVar4 = uVar8 + -((int)uVar5 >> 0x1f);
  if (uVar9 == 0 && (uVar5 & 0x7fffffff) == 0) {
    uVar4 = uVar4 & ~(uVar5 >> 0x1f);
  }
  return CONCAT44((param_4 & 0x80000000) + (uint)CARRY4(uVar8,-((int)uVar5 >> 0x1f)),uVar4);
}



/* ---------------------------------------------------------------- */
/* FUN_0001a9e4 @ 0001a9e4  (216 bytes) */

ulonglong FUN_0001a9e4(int param_1,uint param_2,int param_3,uint param_4)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint unaff_r4;
  uint uVar4;
  uint uVar5;
  uint in_r12;
  bool bVar6;
  
  uVar4 = in_r12 & param_4 >> 0x14;
  if (unaff_r4 == in_r12 || uVar4 == in_r12) {
    bVar1 = (param_2 & 0x7fffffff) == 0;
    bVar6 = param_1 == 0 && bVar1;
    uVar5 = param_4;
    iVar2 = param_3;
    if (param_1 != 0 || !bVar1) {
      bVar6 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
      uVar5 = param_2;
      iVar2 = param_1;
    }
    uVar3 = uVar5;
    if (((bVar6) || ((unaff_r4 == in_r12 && (iVar2 != 0 || (uVar5 & 0xfffff) != 0)))) ||
       ((uVar4 == in_r12 &&
        (iVar2 = param_3, uVar3 = param_4, param_3 != 0 || (param_4 & 0xfffff) != 0)))) {
      return CONCAT44(uVar3,iVar2) | 0x7ff8000000000000;
    }
    return (ulonglong)((uVar5 ^ param_4) & 0x80000000 | 0x7ff00000) << 0x20;
  }
  bVar1 = (param_2 & 0x7fffffff) == 0;
  bVar6 = param_1 == 0 && bVar1;
  if (param_1 != 0 || !bVar1) {
    bVar6 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
  }
  if (bVar6) {
    return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
  }
  if (unaff_r4 == 0) {
    uVar5 = param_2 & 0x80000000;
    do {
      iVar2 = param_1 >> 0x1f;
      param_1 = param_1 << 1;
      param_2 = param_2 * 2 - iVar2;
    } while ((param_2 & 0x100000) == 0);
    param_2 = param_2 | uVar5;
    if (uVar4 != 0) {
      return CONCAT44(param_2,param_1);
    }
  }
  do {
    iVar2 = param_3 >> 0x1f;
    param_3 = param_3 << 1;
    param_4 = param_4 * 2 - iVar2;
  } while ((param_4 & 0x100000) == 0);
  return CONCAT44(param_2,param_1);
}



/* ---------------------------------------------------------------- */
/* __aeabi_ddiv @ 0001aa70  (396 bytes) */

ulonglong __aeabi_ddiv(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint extraout_r2;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint unaff_r5;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint extraout_r12;
  uint uVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  undefined8 uVar16;
  
  uVar16 = CONCAT44(param_2,param_1);
  uVar11 = 0x7ff;
  uVar6 = param_2 >> 0x14 & 0x7ff;
  bVar13 = uVar6 == 0;
  if (!bVar13) {
    unaff_r5 = param_4 >> 0x14 & 0x7ff;
    bVar13 = unaff_r5 == 0;
  }
  if (!bVar13) {
    bVar13 = uVar6 == 0x7ff;
  }
  if (!bVar13) {
    bVar13 = unaff_r5 == 0x7ff;
  }
  if (bVar13) {
    uVar16 = FUN_0001ac04();
    param_3 = extraout_r2;
    param_4 = extraout_r3;
    uVar11 = extraout_r12;
  }
  uVar8 = (uint)((ulonglong)uVar16 >> 0x20);
  uVar2 = (uint)uVar16;
  iVar7 = uVar6 - unaff_r5;
  if (param_3 == 0 && (param_4 & 0xfffff) == 0) {
    uVar6 = (uVar8 ^ param_4) & 0x80000000 | uVar8 & 0xfffff;
    bVar14 = SCARRY4(iVar7,uVar11 >> 1);
    uVar8 = iVar7 + (uVar11 >> 1);
    bVar13 = (int)uVar8 < 0;
    bVar15 = uVar8 == 0;
    if (!bVar15 && bVar13 == bVar14) {
      bVar14 = SBORROW4(uVar11,uVar8);
      bVar13 = (int)(uVar11 - uVar8) < 0;
      bVar15 = uVar11 == uVar8;
    }
    if (!bVar15 && bVar13 == bVar14) {
      return CONCAT44(uVar6 | uVar8 * 0x100000,uVar2);
    }
    uVar6 = uVar6 | 0x100000;
    uVar4 = 0;
    bVar15 = SBORROW4(uVar8,1);
    uVar8 = uVar8 - 1;
    bVar13 = uVar8 == 0;
    uVar11 = uVar8;
  }
  else {
    uVar4 = (param_4 & 0xfffff) << 8 | 0x10000000 | param_3 >> 0x18;
    uVar11 = param_3 << 8;
    uVar9 = (uVar8 & 0xfffff) << 8 | 0x10000000 | uVar2 >> 0x18;
    uVar2 = uVar2 * 0x100;
    uVar6 = (uVar8 ^ param_4) & 0x80000000;
    bVar13 = uVar4 <= uVar9;
    if (uVar9 == uVar4) {
      bVar13 = uVar11 <= uVar2;
    }
    iVar7 = iVar7 + (uint)bVar13;
    uVar8 = iVar7 + 0x3fd;
    if (!bVar13) {
      uVar4 = uVar4 >> 1;
      uVar11 = (uint)((byte)(param_3 >> 0x18) & 1) << 0x1f | (param_3 & 0xffffff) << 7;
    }
    uVar10 = uVar2 - uVar11;
    uVar9 = uVar9 - (uVar4 + (uVar2 < uVar11));
    uVar5 = uVar4 >> 1;
    uVar3 = (uint)((byte)uVar4 & 1) << 0x1f | uVar11 >> 1;
    uVar2 = 0x100000;
    uVar11 = 0x80000;
    while( true ) {
      bVar13 = uVar3 <= uVar10;
      if (uVar5 < uVar9 || uVar9 - uVar5 < (uint)bVar13) {
        uVar10 = uVar10 - uVar3;
        uVar2 = uVar2 | uVar11;
        uVar9 = uVar9 - (uVar5 + !bVar13);
      }
      uVar4 = uVar5 >> 1;
      uVar3 = (uint)((byte)uVar5 & 1) << 0x1f | uVar3 >> 1;
      bVar13 = uVar3 <= uVar10;
      if (uVar4 < uVar9 || uVar9 - uVar4 < (uint)bVar13) {
        uVar10 = uVar10 - uVar3;
        uVar2 = uVar2 | uVar11 >> 1;
        uVar9 = uVar9 - (uVar4 + !bVar13);
      }
      uVar12 = uVar5 >> 2;
      uVar1 = (uint)((byte)uVar4 & 1) << 0x1f | uVar3 >> 1;
      bVar13 = uVar1 <= uVar10;
      if (uVar12 < uVar9 || uVar9 - uVar12 < (uint)bVar13) {
        uVar10 = uVar10 - uVar1;
        uVar2 = uVar2 | uVar11 >> 2;
        uVar9 = uVar9 - (uVar12 + !bVar13);
      }
      uVar5 = uVar5 >> 3;
      uVar3 = (uint)((byte)uVar12 & 1) << 0x1f | uVar1 >> 1;
      bVar13 = uVar3 <= uVar10;
      if (uVar5 < uVar9 || uVar9 - uVar5 < (uint)bVar13) {
        uVar10 = uVar10 - uVar3;
        uVar2 = uVar2 | uVar11 >> 3;
        uVar9 = uVar9 - (uVar5 + !bVar13);
      }
      uVar4 = uVar9 | uVar10;
      if (uVar4 == 0) break;
      uVar9 = uVar9 << 4 | uVar10 >> 0x1c;
      uVar10 = uVar10 << 4;
      uVar5 = uVar5 << 3 | uVar3 >> 0x1d;
      uVar3 = (uVar1 >> 1) << 3;
      uVar11 = uVar11 >> 4;
      if (uVar11 == 0) {
        if ((uVar6 & 0x100000) != 0) goto LAB_0001abb0;
        uVar6 = uVar6 | uVar2;
        uVar2 = 0;
        uVar11 = 0x80000000;
      }
    }
    if ((uVar6 & 0x100000) == 0) {
      uVar6 = uVar6 | uVar2;
      uVar2 = 0;
    }
LAB_0001abb0:
    bVar14 = 0xfc < uVar8;
    bVar15 = SBORROW4(uVar8,0xfd);
    uVar12 = iVar7 + 0x300;
    bVar13 = uVar12 == 0;
    uVar11 = uVar12;
    if (bVar14 && !bVar13) {
      bVar14 = 0x6ff < uVar12;
      bVar15 = SBORROW4(uVar12,0x700);
      uVar11 = iVar7 - 0x400;
      bVar13 = uVar12 == 0x700;
    }
    if (!bVar14 || bVar13) {
      bVar13 = uVar5 <= uVar9;
      if (uVar9 == uVar5) {
        bVar13 = uVar3 <= uVar10;
      }
      if (uVar9 == uVar5 && uVar10 == uVar3) {
        bVar13 = (bool)((byte)uVar2 & 1);
      }
      return CONCAT44(uVar6 + uVar8 * 0x100000 + (uint)CARRY4(uVar2,(uint)bVar13),uVar2 + bVar13);
    }
  }
  if (!bVar13 && (int)uVar11 < 0 == bVar15) {
    return (ulonglong)(uVar6 & 0x80000000 | 0x7ff00000) << 0x20;
  }
  if ((int)uVar8 < -0x35) {
    return (ulonglong)(uVar6 & 0x80000000) << 0x20;
  }
  uVar11 = -uVar8;
  uVar9 = uVar11 - 0x20;
  if (0x1f < (int)uVar11) {
    uVar8 = uVar2 >> (uVar9 & 0xff) | uVar6 << (0x20 - uVar9 & 0xff);
    uVar11 = (uVar6 >> (uVar9 & 0xff) & ~((uVar6 & 0x80000000) >> (uVar9 & 0xff))) -
             ((int)uVar8 >> 0x1f);
    if ((uVar4 == 0 && uVar2 << (0x20 - uVar9 & 0xff) == 0) && (uVar8 & 0x7fffffff) == 0) {
      uVar11 = uVar11 & ~(uVar8 >> 0x1f);
    }
    return CONCAT44(uVar6,uVar11) & 0x80000000ffffffff;
  }
  if (uVar11 - 0x14 == 0 || (int)uVar9 < -0xc) {
    uVar9 = uVar2 << (uVar8 + 0x20 & 0xff);
    uVar2 = uVar2 >> (uVar11 & 0xff) | uVar6 << (uVar8 + 0x20 & 0xff);
    uVar8 = uVar2 + -((int)uVar9 >> 0x1f);
    if (uVar4 == 0 && (uVar9 & 0x7fffffff) == 0) {
      uVar8 = uVar8 & ~(uVar9 >> 0x1f);
    }
    return CONCAT44((uVar6 & 0x80000000) + ((uVar6 & 0x7fffffff) >> (uVar11 & 0xff)) +
                    (uint)CARRY4(uVar2,-((int)uVar9 >> 0x1f)),uVar8);
  }
  uVar8 = 0xc - (uVar11 - 0x14);
  uVar11 = uVar2 << (uVar8 & 0xff);
  uVar2 = uVar2 >> (0x20 - uVar8 & 0xff) | uVar6 << (uVar8 & 0xff);
  uVar8 = uVar2 + -((int)uVar11 >> 0x1f);
  if (uVar4 == 0 && (uVar11 & 0x7fffffff) == 0) {
    uVar8 = uVar8 & ~(uVar11 >> 0x1f);
  }
  return CONCAT44((uVar6 & 0x80000000) + (uint)CARRY4(uVar2,-((int)uVar11 >> 0x1f)),uVar8);
}



/* ---------------------------------------------------------------- */
/* FUN_0001ac04 @ 0001ac04  (112 bytes) */

ulonglong FUN_0001ac04(int param_1,uint param_2,int param_3,uint param_4)

{
  bool bVar1;
  int iVar2;
  uint unaff_r4;
  uint uVar3;
  uint uVar4;
  uint in_r12;
  bool bVar5;
  
  uVar3 = in_r12 & param_4 >> 0x14;
  if (unaff_r4 != in_r12 || uVar3 != in_r12) {
    if (unaff_r4 == in_r12) {
      if (param_1 == 0 && (param_2 & 0xfffff) == 0) {
        if (uVar3 != in_r12) {
LAB_0001aa4c:
          return (ulonglong)((param_2 ^ param_4) & 0x80000000 | 0x7ff00000) << 0x20;
        }
        param_1 = param_3;
        param_2 = param_4;
      }
    }
    else if (uVar3 == in_r12) {
      if (param_3 == 0 && (param_4 & 0xfffff) == 0) {
LAB_0001aa00:
        return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
      }
      param_1 = param_3;
      param_2 = param_4;
    }
    else {
      bVar1 = (param_2 & 0x7fffffff) == 0;
      bVar5 = param_1 == 0 && bVar1;
      if (param_1 != 0 || !bVar1) {
        bVar5 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
      }
      if (!bVar5) {
        if (unaff_r4 == 0) {
          uVar4 = param_2 & 0x80000000;
          do {
            iVar2 = param_1 >> 0x1f;
            param_1 = param_1 << 1;
            param_2 = param_2 * 2 - iVar2;
          } while ((param_2 & 0x100000) == 0);
          param_2 = param_2 | uVar4;
          if (uVar3 != 0) {
            return CONCAT44(param_2,param_1);
          }
        }
        do {
          iVar2 = param_3 >> 0x1f;
          param_3 = param_3 << 1;
          param_4 = param_4 * 2 - iVar2;
        } while ((param_4 & 0x100000) == 0);
        return CONCAT44(param_2,param_1);
      }
      if (param_1 != 0 || (param_2 & 0x7fffffff) != 0) goto LAB_0001aa4c;
      if (param_3 != 0 || (param_4 & 0x7fffffff) != 0) goto LAB_0001aa00;
    }
  }
  return CONCAT44(param_2,param_1) | 0x7ff8000000000000;
}



/* ---------------------------------------------------------------- */
/* __unorddf2 @ 0001ac74  (56 bytes) */

undefined4 __unorddf2(int param_1,uint param_2,int param_3,uint param_4)

{
  if ((((int)(param_2 << 1) >> 0x15 == -1) && (param_1 != 0 || (param_2 & 0xfffff) != 0)) ||
     (((int)(param_4 << 1) >> 0x15 == -1 && (param_3 != 0 || (param_4 & 0xfffff) != 0)))) {
    return 1;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* __truncdfsf2 @ 0001acac  (160 bytes) */

uint __truncdfsf2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint in_r12;
  bool bVar4;
  bool bVar5;
  
  uVar2 = param_2 * 2;
  bVar5 = uVar2 < 0x70000000;
  uVar3 = uVar2 + 0x90000000;
  uVar1 = uVar3;
  if (!bVar5) {
    in_r12 = uVar2 + 0x8fe00000;
    uVar1 = in_r12;
  }
  bVar4 = uVar1 == 0;
  if (!bVar5 && uVar3 >= 0x200000) {
    bVar4 = in_r12 == 0x1fc00000;
  }
  if (((bVar5 || uVar3 < 0x200000) || 0x1fc00000 < in_r12) || bVar4) {
    if ((param_2 & 0x40000000) != 0) {
      if (((int)uVar2 >> 0x15 == -1) && (param_1 != 0 || (param_2 & 0xfffff) != 0)) {
        return 0x7fc00000;
      }
      return param_2 & 0x80000000 | 0x7f800000;
    }
    if ((int)uVar3 < -0x2e00000) {
      return param_2 & 0x80000000;
    }
    uVar3 = 0x18 - (uVar2 + 0x92e00000 >> 0x15);
    uVar2 = param_1 >> (uVar3 & 0xff);
    if (param_1 << (0x20 - uVar3 & 0xff) != 0) {
      uVar2 = uVar2 | 1;
    }
    uVar1 = param_2 & 0x1fffff | 0x100000;
    param_1 = uVar2 | uVar1 << (0x20 - uVar3 & 0xff);
    uVar3 = (uVar1 >> (uVar3 & 0xff)) << 1;
  }
  uVar2 = (param_2 & 0x80000000 | param_1 >> 0x1d) + uVar3 * 4 + (uint)(0x7fffffff < param_1 * 8);
  if (param_1 * 8 == 0x80000000) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* __aeabi_frsub @ 0001ad4c  (8 bytes) */

void __aeabi_frsub(uint param_1)

{
  __addsf3(param_1 ^ 0x80000000);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fsub @ 0001ad54  (4 bytes) */

uint __aeabi_fsub(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  
  uVar5 = param_2 ^ 0x80000000;
  uVar4 = param_1 << 1;
  bVar9 = uVar4 == 0;
  if (!bVar9) {
    param_4 = param_2 << 1;
    bVar9 = param_4 == 0;
  }
  if (!bVar9) {
    bVar9 = uVar4 == param_4;
  }
  iVar1 = (int)uVar4 >> 0x18;
  if (!bVar9) {
    bVar9 = iVar1 == -1;
  }
  if (!bVar9) {
    bVar9 = (int)param_4 >> 0x18 == -1;
  }
  if (bVar9) {
    iVar2 = (int)(param_2 << 1) >> 0x18;
    if (iVar1 == -1 || iVar2 == -1) {
      uVar4 = uVar5;
      if (iVar1 == -1) {
        uVar4 = param_1;
      }
      if (iVar1 != -1 || iVar2 != -1) {
        uVar5 = uVar4;
      }
      if (((uVar4 & 0x7fffff) != 0 || (uVar5 & 0x7fffff) != 0) || uVar4 != uVar5) {
        uVar4 = uVar4 | 0x400000;
      }
      return uVar4;
    }
    if (((param_1 ^ param_2) & 0x7fffffff) != 0) {
      if (uVar4 == 0) {
        param_1 = uVar5;
      }
      return param_1;
    }
    if (param_1 != uVar5) {
      return 0;
    }
    if ((uVar4 & 0xff000000) == 0) {
      uVar4 = param_1 << 1;
      if (SUB41(param_1 >> 0x1f,0)) {
        uVar4 = uVar4 | 0x80000000;
      }
      return uVar4;
    }
    if (uVar4 < 0xfe000000) {
      return param_1 + 0x800000;
    }
    param_1 = param_1 & 0x80000000;
LAB_0001aeb8:
    return param_1 | 0x7f800000;
  }
  uVar4 = (param_1 & 0x7fffffff) >> 0x17;
  param_4 = param_4 >> 0x18;
  uVar8 = param_4 - uVar4;
  uVar6 = uVar5;
  uVar7 = uVar4;
  if (uVar8 != 0 && uVar4 <= param_4) {
    uVar7 = uVar4 + uVar8;
    uVar6 = param_1;
    param_1 = uVar5;
  }
  if (param_4 < uVar4) {
    uVar8 = -uVar8;
  }
  if (0x19 < uVar8) {
    return param_1;
  }
  uVar4 = param_1 & 0xffffff | 0x800000;
  if ((param_1 & 0x80000000) != 0) {
    uVar4 = -uVar4;
  }
  uVar5 = uVar6 & 0xffffff | 0x800000;
  if ((uVar6 & 0x80000000) != 0) {
    uVar5 = -uVar5;
  }
  if (uVar7 == uVar8) {
    uVar5 = uVar5 ^ 0x800000;
    if (uVar7 == 0) {
      uVar4 = uVar4 ^ 0x800000;
      uVar7 = 1;
    }
    else {
      uVar8 = uVar8 - 1;
    }
  }
  uVar4 = uVar4 + ((int)uVar5 >> (uVar8 & 0xff));
  uVar5 = uVar5 << (0x20 - uVar8 & 0xff);
  param_1 = uVar4 & 0x80000000;
  if ((int)uVar4 < 0) {
    bVar9 = uVar5 != 0;
    uVar5 = -uVar5;
    uVar4 = -(uVar4 + bVar9);
  }
  if (uVar4 < 0x800000) {
    iVar1 = (int)uVar5 >> 0x1f;
    uVar5 = uVar5 << 1;
    uVar4 = uVar4 * 2 - iVar1;
    uVar8 = uVar7 - 2;
    if ((uVar4 & 0x800000) == 0) {
      uVar5 = LZCOUNT(uVar4) - 8;
      uVar4 = uVar4 << (uVar5 & 0xff);
      if ((int)uVar8 < (int)uVar5) {
        uVar4 = uVar4 >> (-(uVar8 - uVar5) & 0xff);
      }
      else {
        uVar4 = uVar4 + (uVar8 - uVar5) * 0x800000;
      }
      return uVar4 | param_1;
    }
  }
  else {
    uVar8 = uVar7 - 1;
    if (0xffffff < uVar4) {
      bVar3 = (byte)uVar4;
      uVar4 = uVar4 >> 1;
      uVar5 = (uint)(bVar3 & 1) << 0x1f | uVar5 >> 1;
      uVar8 = uVar7;
      if (0xfd < uVar7) goto LAB_0001aeb8;
    }
  }
  uVar4 = uVar4 + uVar8 * 0x800000 + (uint)(0x7fffffff < uVar5);
  if (uVar5 == 0x80000000) {
    uVar4 = uVar4 & 0xfffffffe;
  }
  return uVar4 | param_1;
}



/* ---------------------------------------------------------------- */
/* __addsf3 @ 0001ad58  (400 bytes) */

uint __addsf3(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  
  uVar4 = param_1 << 1;
  bVar9 = uVar4 == 0;
  if (!bVar9) {
    param_4 = param_2 << 1;
    bVar9 = param_4 == 0;
  }
  if (!bVar9) {
    bVar9 = uVar4 == param_4;
  }
  iVar1 = (int)uVar4 >> 0x18;
  if (!bVar9) {
    bVar9 = iVar1 == -1;
  }
  if (!bVar9) {
    bVar9 = (int)param_4 >> 0x18 == -1;
  }
  if (bVar9) {
    iVar2 = (int)(param_2 << 1) >> 0x18;
    if (iVar1 == -1 || iVar2 == -1) {
      uVar4 = param_2;
      if (iVar1 == -1) {
        uVar4 = param_1;
      }
      if (iVar1 != -1 || iVar2 != -1) {
        param_2 = uVar4;
      }
      if (((uVar4 & 0x7fffff) != 0 || (param_2 & 0x7fffff) != 0) || uVar4 != param_2) {
        uVar4 = uVar4 | 0x400000;
      }
      return uVar4;
    }
    if (((param_1 ^ param_2) & 0x7fffffff) != 0) {
      if (uVar4 == 0) {
        param_1 = param_2;
      }
      return param_1;
    }
    if (param_1 != param_2) {
      return 0;
    }
    if ((uVar4 & 0xff000000) == 0) {
      uVar4 = param_1 << 1;
      if (SUB41(param_1 >> 0x1f,0)) {
        uVar4 = uVar4 | 0x80000000;
      }
      return uVar4;
    }
    if (uVar4 < 0xfe000000) {
      return param_1 + 0x800000;
    }
    param_1 = param_1 & 0x80000000;
LAB_0001aeb8:
    return param_1 | 0x7f800000;
  }
  uVar4 = (param_1 & 0x7fffffff) >> 0x17;
  param_4 = param_4 >> 0x18;
  uVar8 = param_4 - uVar4;
  uVar5 = param_2;
  uVar7 = uVar4;
  if (uVar8 != 0 && uVar4 <= param_4) {
    uVar7 = uVar4 + uVar8;
    uVar5 = param_1;
    param_1 = param_2;
  }
  if (param_4 < uVar4) {
    uVar8 = -uVar8;
  }
  if (0x19 < uVar8) {
    return param_1;
  }
  uVar4 = param_1 & 0xffffff | 0x800000;
  if ((param_1 & 0x80000000) != 0) {
    uVar4 = -uVar4;
  }
  uVar6 = uVar5 & 0xffffff | 0x800000;
  if ((uVar5 & 0x80000000) != 0) {
    uVar6 = -uVar6;
  }
  if (uVar7 == uVar8) {
    uVar6 = uVar6 ^ 0x800000;
    if (uVar7 == 0) {
      uVar4 = uVar4 ^ 0x800000;
      uVar7 = 1;
    }
    else {
      uVar8 = uVar8 - 1;
    }
  }
  uVar4 = uVar4 + ((int)uVar6 >> (uVar8 & 0xff));
  uVar6 = uVar6 << (0x20 - uVar8 & 0xff);
  param_1 = uVar4 & 0x80000000;
  if ((int)uVar4 < 0) {
    bVar9 = uVar6 != 0;
    uVar6 = -uVar6;
    uVar4 = -(uVar4 + bVar9);
  }
  if (uVar4 < 0x800000) {
    iVar1 = (int)uVar6 >> 0x1f;
    uVar6 = uVar6 << 1;
    uVar4 = uVar4 * 2 - iVar1;
    uVar8 = uVar7 - 2;
    if ((uVar4 & 0x800000) == 0) {
      uVar7 = LZCOUNT(uVar4) - 8;
      uVar4 = uVar4 << (uVar7 & 0xff);
      if ((int)uVar8 < (int)uVar7) {
        uVar4 = uVar4 >> (-(uVar8 - uVar7) & 0xff);
      }
      else {
        uVar4 = uVar4 + (uVar8 - uVar7) * 0x800000;
      }
      return uVar4 | param_1;
    }
  }
  else {
    uVar8 = uVar7 - 1;
    if (0xffffff < uVar4) {
      bVar3 = (byte)uVar4;
      uVar4 = uVar4 >> 1;
      uVar6 = (uint)(bVar3 & 1) << 0x1f | uVar6 >> 1;
      uVar8 = uVar7;
      if (0xfd < uVar7) goto LAB_0001aeb8;
    }
  }
  uVar4 = uVar4 + uVar8 * 0x800000 + (uint)(0x7fffffff < uVar6);
  if (uVar6 == 0x80000000) {
    uVar4 = uVar4 & 0xfffffffe;
  }
  return uVar4 | param_1;
}



/* ---------------------------------------------------------------- */
/* __floatunsisf @ 0001aee8  (8 bytes) */

uint __floatunsisf(uint param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar1 = LZCOUNT(param_1);
  uVar2 = uVar1 - 8;
  iVar3 = uVar2 * -0x800000 + 0x4a800000;
  if (uVar1 < 8) {
    uVar2 = param_1 << uVar1 + 0x18;
    uVar1 = (iVar3 + (param_1 >> (0x20 - (uVar1 + 0x18) & 0xff))) - ((int)uVar2 >> 0x1f);
    if ((uVar2 & 0x7fffffff) == 0) {
      uVar1 = uVar1 & ~(uVar2 >> 0x1f);
    }
    return uVar1;
  }
  uVar1 = 0 << (uVar2 & 0xff);
  uVar2 = iVar3 + (param_1 << (uVar2 & 0xff)) + (0U >> (0x20 - uVar2 & 0xff)) +
          (uint)(0x7fffffff < uVar1);
  if (uVar1 == 0x80000000) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* __aeabi_i2f @ 0001aef0  (32 bytes) */

uint __aeabi_i2f(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = param_1 & 0x80000000;
  if ((int)uVar3 < 0) {
    param_1 = -param_1;
  }
  if (param_1 == 0) {
    return 0;
  }
  uVar1 = LZCOUNT(param_1);
  uVar2 = uVar1 - 8;
  iVar4 = ((uVar3 | 0x4b000000) - 0x800000) + uVar2 * -0x800000;
  if (uVar1 < 8) {
    uVar3 = param_1 << uVar1 + 0x18;
    uVar1 = (iVar4 + (param_1 >> (0x20 - (uVar1 + 0x18) & 0xff))) - ((int)uVar3 >> 0x1f);
    if ((uVar3 & 0x7fffffff) == 0) {
      uVar1 = uVar1 & ~(uVar3 >> 0x1f);
    }
    return uVar1;
  }
  uVar3 = 0 << (uVar2 & 0xff);
  uVar1 = iVar4 + (param_1 << (uVar2 & 0xff)) + (0U >> (0x20 - uVar2 & 0xff)) +
          (uint)(0x7fffffff < uVar3);
  if (uVar3 == 0x80000000) {
    uVar1 = uVar1 & 0xfffffffe;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* __floatundisf @ 0001af10  (16 bytes) */

uint __floatundisf(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  if (param_1 == 0 && param_2 == 0) {
    return param_1;
  }
  uVar1 = param_1;
  uVar2 = param_2;
  if (param_2 == 0) {
    uVar1 = 0;
    uVar2 = param_1;
  }
  iVar5 = 0x5b000000;
  if (param_2 == 0) {
    iVar5 = 0x4b000000;
  }
  uVar3 = LZCOUNT(uVar2);
  uVar4 = uVar3 - 8;
  iVar5 = iVar5 + -0x800000 + uVar4 * -0x800000;
  if (uVar3 < 8) {
    uVar4 = uVar2 << uVar3 + 0x18;
    uVar2 = (iVar5 + (uVar2 >> (0x20 - (uVar3 + 0x18) & 0xff))) - ((int)uVar4 >> 0x1f);
    if (uVar1 == 0 && (uVar4 & 0x7fffffff) == 0) {
      uVar2 = uVar2 & ~(uVar4 >> 0x1f);
    }
    return uVar2;
  }
  uVar3 = uVar1 << (uVar4 & 0xff);
  uVar2 = iVar5 + (uVar2 << (uVar4 & 0xff)) + (uVar1 >> (0x20 - uVar4 & 0xff)) +
          (uint)(0x7fffffff < uVar3);
  if (uVar3 == 0x80000000) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* __floatdisf @ 0001af20  (124 bytes) */

uint __floatdisf(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  bool bVar7;
  
  if (param_1 == 0 && param_2 == 0) {
    return param_1;
  }
  uVar5 = param_2 & 0x80000000;
  if ((int)uVar5 < 0) {
    bVar7 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(param_2 + bVar7);
  }
  uVar1 = param_1;
  uVar2 = param_2;
  if (param_2 == 0) {
    uVar1 = 0;
    uVar2 = param_1;
  }
  uVar5 = uVar5 | 0x5b000000;
  if (param_2 == 0) {
    uVar5 = uVar5 + 0xf0000000;
  }
  uVar3 = LZCOUNT(uVar2);
  uVar4 = uVar3 - 8;
  iVar6 = (uVar5 - 0x800000) + uVar4 * -0x800000;
  if (uVar3 < 8) {
    uVar5 = uVar2 << uVar3 + 0x18;
    uVar2 = (iVar6 + (uVar2 >> (0x20 - (uVar3 + 0x18) & 0xff))) - ((int)uVar5 >> 0x1f);
    if (uVar1 == 0 && (uVar5 & 0x7fffffff) == 0) {
      uVar2 = uVar2 & ~(uVar5 >> 0x1f);
    }
    return uVar2;
  }
  uVar5 = uVar1 << (uVar4 & 0xff);
  uVar2 = iVar6 + (uVar2 << (uVar4 & 0xff)) + (uVar1 >> (0x20 - uVar4 & 0xff)) +
          (uint)(0x7fffffff < uVar5);
  if (uVar5 == 0x80000000) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* __mulsf3 @ 0001af9c  (408 bytes) */

uint __mulsf3(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  bool bVar10;
  bool bVar11;
  
  uVar4 = param_1 >> 0x17 & 0xff;
  bVar10 = uVar4 == 0;
  if (!bVar10) {
    param_4 = param_2 >> 0x17 & 0xff;
    bVar10 = param_4 == 0;
  }
  if (!bVar10) {
    bVar10 = uVar4 == 0xff;
  }
  if (!bVar10) {
    bVar10 = param_4 == 0xff;
  }
  if (bVar10) {
    param_4 = param_2 >> 0x17 & 0xff;
    if (uVar4 == 0xff || param_4 == 0xff) {
      uVar3 = param_2;
      if (param_1 != 0 && param_1 != 0x80000000) {
        uVar3 = param_1;
      }
      uVar6 = uVar3;
      if (((((param_1 == 0 || param_1 == 0x80000000) || param_2 == 0) || param_2 == 0x80000000) ||
          ((uVar4 == 0xff && ((uVar3 & 0x7fffff) != 0)))) ||
         ((param_4 == 0xff && (uVar6 = param_2, (param_2 & 0x7fffff) != 0)))) {
        return uVar6 | 0x7fc00000;
      }
      uVar3 = uVar3 ^ param_2;
      goto LAB_0001b118;
    }
    if ((param_1 & 0x7fffffff) == 0 || (param_2 & 0x7fffffff) == 0) {
      return (param_1 ^ param_2) & 0x80000000;
    }
    bVar10 = uVar4 == 0;
    uVar3 = param_1 & 0x80000000;
    while( true ) {
      if (bVar10) {
        param_1 = param_1 << 1;
        bVar10 = (param_1 & 0x800000) == 0;
      }
      if (!bVar10) break;
      uVar4 = uVar4 - 1;
    }
    param_1 = param_1 | uVar3;
    bVar10 = param_4 == 0;
    uVar3 = param_2 & 0x80000000;
    while( true ) {
      if (bVar10) {
        param_2 = param_2 << 1;
        bVar10 = (param_2 & 0x800000) == 0;
      }
      if (!bVar10) break;
      param_4 = param_4 - 1;
    }
    param_2 = param_2 | uVar3;
  }
  iVar5 = uVar4 + param_4;
  uVar4 = param_1 ^ param_2;
  bVar10 = param_1 << 9 == 0;
  if (!bVar10) {
    param_2 = param_2 << 9;
    bVar10 = param_2 == 0;
  }
  if (bVar10) {
    if (param_1 << 9 == 0) {
      param_2 = param_2 << 9;
    }
    uVar3 = uVar4 & 0x80000000 | param_1 & 0x7fffff | param_2 >> 9;
    bVar11 = SBORROW4(iVar5,0x7f);
    iVar7 = iVar5 + -0x7f;
    bVar10 = iVar7 == 0;
    iVar8 = iVar7;
    if (!bVar10 && 0x7e < iVar5) {
      bVar11 = SBORROW4(0xff,iVar7);
      iVar8 = -iVar7 + 0xff;
      bVar10 = -iVar7 == -0xff;
    }
    if (!bVar10 && iVar8 < 0 == bVar11) {
      return uVar3 | iVar7 * 0x800000;
    }
    uVar3 = uVar3 | 0x800000;
    uVar9 = 0;
    bVar11 = SBORROW4(iVar7,1);
    uVar6 = iVar5 - 0x80;
    bVar10 = uVar6 == 0;
    uVar4 = uVar6;
  }
  else {
    lVar2 = (ulonglong)(param_2 >> 5 | 0x8000000) *
            (ulonglong)((param_1 & 0x7fffff) << 4 | 0x8000000);
    bVar10 = (uint)((ulonglong)lVar2 >> 0x20) < 0x800000;
    if (bVar10) {
      lVar2 = lVar2 * 2;
    }
    uVar9 = (uint)lVar2;
    uVar3 = uVar4 & 0x80000000 | (uint)((ulonglong)lVar2 >> 0x20);
    uVar6 = iVar5 - (bVar10 + 0x7f);
    bVar11 = SBORROW4(uVar6,0xfd);
    bVar10 = uVar6 == 0xfd;
    uVar4 = uVar6 - 0xfd;
    if (uVar6 < 0xfe) {
      uVar4 = uVar3 + uVar6 * 0x800000 + (uint)(0x7fffffff < uVar9);
      if (uVar9 == 0x80000000) {
        uVar4 = uVar4 & 0xfffffffe;
      }
      return uVar4;
    }
  }
  if (bVar10 || (int)uVar4 < 0 != bVar11) {
    if ((int)uVar6 < -0x18) {
      return uVar3 & 0x80000000;
    }
    uVar1 = (uVar3 << 1) >> (-uVar6 & 0xff);
    uVar4 = uVar3 << (uVar6 + 0x20 & 0xff);
    uVar3 = (uVar3 & 0x80000000 | uVar1 >> 1) + (uint)((byte)uVar1 & 1);
    if (uVar9 == 0 && (uVar4 & 0x7fffffff) == 0) {
      uVar3 = uVar3 & ~(uVar4 >> 0x1f);
    }
    return uVar3;
  }
LAB_0001b118:
  return uVar3 & 0x80000000 | 0x7f800000;
}



/* ---------------------------------------------------------------- */
/* __divsf3 @ 0001b134  (352 bytes) */

uint __divsf3(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  bool bVar9;
  
  uVar2 = param_1 >> 0x17 & 0xff;
  bVar8 = uVar2 == 0;
  if (!bVar8) {
    param_4 = param_2 >> 0x17 & 0xff;
    bVar8 = param_4 == 0;
  }
  if (!bVar8) {
    bVar8 = uVar2 == 0xff;
  }
  if (!bVar8) {
    bVar8 = param_4 == 0xff;
  }
  if (bVar8) {
    param_4 = param_2 >> 0x17 & 0xff;
    if (uVar2 == 0xff) {
      if ((param_1 & 0x7fffff) != 0) {
LAB_0001b128:
        return param_1 | 0x7fc00000;
      }
      if (param_4 == 0xff) {
        param_1 = param_2;
        goto LAB_0001b128;
      }
    }
    else {
      if (param_4 == 0xff) {
        if ((param_2 & 0x7fffff) == 0) {
LAB_0001b0cc:
          return (param_1 ^ param_2) & 0x80000000;
        }
        param_1 = param_2;
        goto LAB_0001b128;
      }
      if ((param_1 & 0x7fffffff) != 0 && (param_2 & 0x7fffffff) != 0) {
        bVar8 = uVar2 == 0;
        uVar7 = param_1 & 0x80000000;
        while( true ) {
          if (bVar8) {
            param_1 = param_1 << 1;
            bVar8 = (param_1 & 0x800000) == 0;
          }
          if (!bVar8) break;
          uVar2 = uVar2 - 1;
        }
        param_1 = param_1 | uVar7;
        bVar8 = param_4 == 0;
        uVar7 = param_2 & 0x80000000;
        while( true ) {
          if (bVar8) {
            param_2 = param_2 << 1;
            bVar8 = (param_2 & 0x800000) == 0;
          }
          if (!bVar8) break;
          param_4 = param_4 - 1;
        }
        param_2 = param_2 | uVar7;
        goto LAB_0001b14c;
      }
      if ((param_1 & 0x7fffffff) == 0) {
        if ((param_2 & 0x7fffffff) != 0) goto LAB_0001b0cc;
        goto LAB_0001b128;
      }
    }
    param_1 = param_1 ^ param_2;
  }
  else {
LAB_0001b14c:
    iVar3 = uVar2 - param_4;
    if ((param_2 & 0x7fffff) == 0) {
      param_1 = (param_1 ^ param_2) & 0x80000000 | param_1 & 0x7fffff;
      bVar9 = SCARRY4(iVar3,0x7f);
      iVar5 = iVar3 + 0x7f;
      bVar8 = iVar5 == 0;
      iVar6 = iVar5;
      if (!bVar8 && -0x80 < iVar3) {
        bVar9 = SBORROW4(0xff,iVar5);
        iVar6 = -iVar5 + 0xff;
        bVar8 = -iVar5 == -0xff;
      }
      if (!bVar8 && iVar6 < 0 == bVar9) {
        return param_1 | iVar5 * 0x800000;
      }
      param_1 = param_1 | 0x800000;
      uVar2 = 0;
      bVar9 = SBORROW4(iVar5,1);
      uVar4 = iVar3 + 0x7e;
      bVar8 = uVar4 == 0;
      uVar7 = uVar4;
    }
    else {
      uVar1 = (param_2 & 0x7fffff) << 5 | 0x10000000;
      uVar2 = (param_1 & 0x7fffff) << 5 | 0x10000000;
      param_1 = (param_1 ^ param_2) & 0x80000000;
      bVar8 = uVar1 <= uVar2;
      if (!bVar8) {
        uVar2 = uVar2 << 1;
      }
      uVar4 = iVar3 + 0x7d + (uint)bVar8;
      uVar7 = 0x800000;
      do {
        if (uVar1 <= uVar2) {
          uVar2 = uVar2 - uVar1;
          param_1 = param_1 | uVar7;
        }
        if (uVar1 >> 1 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 1);
          param_1 = param_1 | uVar7 >> 1;
        }
        if (uVar1 >> 2 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 2);
          param_1 = param_1 | uVar7 >> 2;
        }
        if (uVar1 >> 3 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 3);
          param_1 = param_1 | uVar7 >> 3;
        }
        uVar2 = uVar2 * 0x10;
        bVar8 = uVar2 == 0;
        if (!bVar8) {
          uVar7 = uVar7 >> 4;
          bVar8 = uVar7 == 0;
        }
      } while (!bVar8);
      bVar9 = SBORROW4(uVar4,0xfd);
      bVar8 = uVar4 == 0xfd;
      uVar7 = uVar4 - 0xfd;
      if (uVar4 < 0xfe) {
        uVar7 = param_1 + uVar4 * 0x800000 + (uint)(uVar1 <= uVar2);
        if (uVar2 == uVar1) {
          uVar7 = uVar7 & 0xfffffffe;
        }
        return uVar7;
      }
    }
    if (bVar8 || (int)uVar7 < 0 != bVar9) {
      if ((int)uVar4 < -0x18) {
        return param_1 & 0x80000000;
      }
      uVar1 = (param_1 << 1) >> (-uVar4 & 0xff);
      uVar7 = param_1 << (uVar4 + 0x20 & 0xff);
      uVar4 = (param_1 & 0x80000000 | uVar1 >> 1) + (uint)((byte)uVar1 & 1);
      if (uVar2 == 0 && (uVar7 & 0x7fffffff) == 0) {
        uVar4 = uVar4 & ~(uVar7 >> 0x1f);
      }
      return uVar4;
    }
  }
  return param_1 & 0x80000000 | 0x7f800000;
}



/* ---------------------------------------------------------------- */
/* __gtsf2 @ 0001b294  (8 bytes) */

uint __gtsf2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  
  uVar1 = param_1 * 2;
  uVar2 = param_2 * 2;
  if (((int)uVar1 >> 0x18 == -1 || (int)uVar2 >> 0x18 == -1) &&
     ((((int)uVar1 >> 0x18 == -1 && ((param_1 & 0x7fffff) != 0)) ||
      (((int)uVar2 >> 0x18 == -1 && ((param_2 & 0x7fffff) != 0)))))) {
    return 0xffffffff;
  }
  bVar4 = (param_2 & 0x7fffffff) == 0;
  bVar5 = uVar1 == 0 && bVar4;
  uVar3 = 0;
  if (uVar1 != 0 || !bVar4) {
    uVar3 = param_1 ^ param_2;
    bVar5 = uVar3 == 0;
  }
  bVar4 = -1 < (int)uVar3;
  if (bVar4) {
    param_1 = uVar1 + param_2 * -2;
    bVar5 = param_1 == 0;
  }
  if ((bVar4 && uVar1 >= uVar2) && !bVar5) {
    param_1 = (int)param_2 >> 0x1f;
  }
  if (!bVar4 || uVar1 < uVar2) {
    param_1 = ~((int)param_2 >> 0x1f);
  }
  if (!bVar5) {
    param_1 = param_1 | 1;
  }
  return param_1;
}



/* ---------------------------------------------------------------- */
/* __ltsf2 @ 0001b29c  (8 bytes) */

uint __ltsf2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  
  uVar1 = param_1 * 2;
  uVar2 = param_2 * 2;
  if (((int)uVar1 >> 0x18 == -1 || (int)uVar2 >> 0x18 == -1) &&
     ((((int)uVar1 >> 0x18 == -1 && ((param_1 & 0x7fffff) != 0)) ||
      (((int)uVar2 >> 0x18 == -1 && ((param_2 & 0x7fffff) != 0)))))) {
    return 1;
  }
  bVar4 = (param_2 & 0x7fffffff) == 0;
  bVar5 = uVar1 == 0 && bVar4;
  uVar3 = 0;
  if (uVar1 != 0 || !bVar4) {
    uVar3 = param_1 ^ param_2;
    bVar5 = uVar3 == 0;
  }
  bVar4 = -1 < (int)uVar3;
  if (bVar4) {
    param_1 = uVar1 + param_2 * -2;
    bVar5 = param_1 == 0;
  }
  if ((bVar4 && uVar1 >= uVar2) && !bVar5) {
    param_1 = (int)param_2 >> 0x1f;
  }
  if (!bVar4 || uVar1 < uVar2) {
    param_1 = ~((int)param_2 >> 0x1f);
  }
  if (!bVar5) {
    param_1 = param_1 | 1;
  }
  return param_1;
}



/* ---------------------------------------------------------------- */
/* __nesf2 @ 0001b2a4  (100 bytes) */

uint __nesf2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  
  uVar1 = param_1 * 2;
  uVar2 = param_2 * 2;
  if (((int)uVar1 >> 0x18 == -1 || (int)uVar2 >> 0x18 == -1) &&
     ((((int)uVar1 >> 0x18 == -1 && ((param_1 & 0x7fffff) != 0)) ||
      (((int)uVar2 >> 0x18 == -1 && ((param_2 & 0x7fffff) != 0)))))) {
    return 1;
  }
  bVar4 = (param_2 & 0x7fffffff) == 0;
  bVar5 = uVar1 == 0 && bVar4;
  uVar3 = 0;
  if (uVar1 != 0 || !bVar4) {
    uVar3 = param_1 ^ param_2;
    bVar5 = uVar3 == 0;
  }
  bVar4 = -1 < (int)uVar3;
  if (bVar4) {
    param_1 = uVar1 + param_2 * -2;
    bVar5 = param_1 == 0;
  }
  if ((bVar4 && uVar1 >= uVar2) && !bVar5) {
    param_1 = (int)param_2 >> 0x1f;
  }
  if (!bVar4 || uVar1 < uVar2) {
    param_1 = ~((int)param_2 >> 0x1f);
  }
  if (!bVar5) {
    param_1 = param_1 | 1;
  }
  return param_1;
}



/* ---------------------------------------------------------------- */
/* __aeabi_cfrcmple @ 0001b308  (16 bytes) */

void __aeabi_cfrcmple(undefined4 param_1,undefined4 param_2)

{
  __aeabi_cfcmpeq(param_2,param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_cfcmpeq @ 0001b318  (20 bytes) */

undefined8 __aeabi_cfcmpeq(undefined4 param_1,undefined4 param_2)

{
  __nesf2();
  return CONCAT44(param_2,param_1);
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpeq @ 0001b32c  (20 bytes) */

undefined1 __aeabi_fcmpeq(void)

{
  undefined1 in_ZR;
  
  __aeabi_cfcmpeq();
  return in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmplt @ 0001b340  (20 bytes) */

bool __aeabi_fcmplt(void)

{
  undefined1 in_CY;
  
  __aeabi_cfcmpeq();
  return !(bool)in_CY;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmple @ 0001b354  (20 bytes) */

bool __aeabi_fcmple(void)

{
  undefined1 in_ZR;
  undefined1 in_CY;
  
  __aeabi_cfcmpeq();
  return !(bool)in_CY || (bool)in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpge @ 0001b368  (20 bytes) */

bool __aeabi_fcmpge(void)

{
  undefined1 in_ZR;
  undefined1 in_CY;
  
  __aeabi_cfrcmple();
  return !(bool)in_CY || (bool)in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpgt @ 0001b37c  (20 bytes) */

bool __aeabi_fcmpgt(void)

{
  undefined1 in_CY;
  
  __aeabi_cfrcmple();
  return !(bool)in_CY;
}



/* ---------------------------------------------------------------- */
/* __aeabi_f2iz @ 0001b390  (92 bytes) */

uint __aeabi_f2iz(uint param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_1 << 1 < 0x7f000000) {
    return 0;
  }
  uVar2 = (param_1 & 0x7fffffff) >> 0x17;
  iVar1 = -uVar2;
  uVar3 = iVar1 + 0x9e;
  if (uVar2 < 0x9f && uVar3 != 0) {
    uVar2 = (param_1 << 8 | 0x80000000) >> (uVar3 & 0xff);
    if ((param_1 & 0x80000000) != 0) {
      uVar2 = -uVar2;
    }
    return uVar2;
  }
  if ((iVar1 == -0xff) && ((param_1 & 0x7fffff) != 0)) {
    return 0;
  }
  param_1 = param_1 & 0x80000000;
  if (param_1 == 0) {
    param_1 = 0x7fffffff;
  }
  return param_1;
}



/* ---------------------------------------------------------------- */
/* __aeabi_ldiv0 @ 0001b3ec  (16 bytes) */

void __aeabi_ldiv0(void)

{
  raise(8);
  return;
}



/* ---------------------------------------------------------------- */
/* __libc_csu_fini @ 0001b3fc  (4 bytes) */

void __libc_csu_fini(void)

{
  return;
}



/* ---------------------------------------------------------------- */
/* __libc_csu_init @ 0001b400  (96 bytes) */

/* WARNING: Removing unreachable block (ram,0x0001b430) */

void __libc_csu_init(EVP_PKEY_CTX *param_1,undefined4 param_2,undefined4 param_3)

{
  _init(param_1);
  (*(code *)__frame_dummy_init_array_entry)(param_1,param_2,param_3);
  return;
}



/* ---------------------------------------------------------------- */
/* _fini @ 0001b46c  (8 bytes) */

void _fini(void)

{
  return;
}



