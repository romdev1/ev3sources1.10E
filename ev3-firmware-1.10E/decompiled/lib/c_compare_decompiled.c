/* c_compare.o : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* cCompareLt8 @ 00010000  (112 bytes) */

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
/* cCompareLt16 @ 00010070  (112 bytes) */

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
/* cCompareLt32 @ 000100e0  (104 bytes) */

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
/* cCompareLtF @ 00010148  (116 bytes) */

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
/* cCompareGt8 @ 000101bc  (112 bytes) */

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
/* cCompareGt16 @ 0001022c  (112 bytes) */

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
/* cCompareGt32 @ 0001029c  (104 bytes) */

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
/* cCompareGtF @ 00010304  (116 bytes) */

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
/* cCompareEq8 @ 00010378  (112 bytes) */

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
/* cCompareEq16 @ 000103e8  (112 bytes) */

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
/* cCompareEq32 @ 00010458  (104 bytes) */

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
/* cCompareEqF @ 000104c0  (116 bytes) */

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
/* cCompareNEq8 @ 00010534  (112 bytes) */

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
/* cCompareNEq16 @ 000105a4  (112 bytes) */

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
/* cCompareNEq32 @ 00010614  (104 bytes) */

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
/* cCompareNEqF @ 0001067c  (116 bytes) */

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
/* cCompareLtEq8 @ 000106f0  (112 bytes) */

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
/* cCompareLtEq16 @ 00010760  (112 bytes) */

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
/* cCompareLtEq32 @ 000107d0  (104 bytes) */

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
/* cCompareLtEqF @ 00010838  (116 bytes) */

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
/* cCompareGtEq8 @ 000108ac  (112 bytes) */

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
/* cCompareGtEq16 @ 0001091c  (112 bytes) */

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
/* cCompareGtEq32 @ 0001098c  (104 bytes) */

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
/* cCompareGtEqF @ 000109f4  (116 bytes) */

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
/* cCompareSelect8 @ 00010a68  (124 bytes) */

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
/* cCompareSelect16 @ 00010ae4  (124 bytes) */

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
/* cCompareSelect32 @ 00010b60  (124 bytes) */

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
/* cCompareSelectF @ 00010bdc  (124 bytes) */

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



