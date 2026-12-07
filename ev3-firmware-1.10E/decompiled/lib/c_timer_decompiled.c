/* c_timer.o : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* cTimerGetmS @ 00010000  (112 bytes) */

undefined8 cTimerGetmS(void)

{
  timeval local_14;
  
  gettimeofday(&local_14,(__timezone_ptr_t)0x0);
  return CONCAT44(local_14.tv_usec * 0x10624dd3,
                  local_14.tv_sec * 1000 + (uint)local_14.tv_usec / 1000);
}



/* ---------------------------------------------------------------- */
/* cTimerGetuS @ 00010074  (124 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cTimerGetuS(void)

{
  timeval local_10;
  
  gettimeofday(&local_10,(__timezone_ptr_t)0x0);
  _DAT_000116d0 = local_10.tv_sec * 1000000 + local_10.tv_usec;
  return _DAT_000116d0;
}



/* ---------------------------------------------------------------- */
/* cTimerWait @ 000100f4  (68 bytes) */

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
/* cTimerReady @ 00010138  (112 bytes) */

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
/* cTimerRead @ 000101a8  (96 bytes) */

void cTimerRead(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = (int *)PrimParPointer();
  iVar2 = cTimerGetmS();
  iVar3 = CurrentProgramId();
  *piVar1 = iVar2 - *(int *)(iVar3 * 0x114 + 0x11130);
  return;
}



/* ---------------------------------------------------------------- */
/* cTimerReaduS @ 0001020c  (36 bytes) */

void cTimerReaduS(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)PrimParPointer();
  uVar2 = cTimerGetuS();
  *puVar1 = uVar2;
  return;
}



