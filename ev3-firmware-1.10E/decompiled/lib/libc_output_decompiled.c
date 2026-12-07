/* libc_output.so : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* _init @ 00010e58  (12 bytes) */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  iVar1 = call_gmon_start();
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* call_gmon_start @ 00010f8c  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x00010fa0) */

void processEntry call_gmon_start(void)

{
  __gmon_start__();
  return;
}



/* ---------------------------------------------------------------- */
/* __do_global_dtors_aux @ 00010fb0  (68 bytes) */

void __do_global_dtors_aux(void)

{
  if (completed_5904 == '\0') {
    __cxa_finalize(__dso_handle);
    completed_5904 = 1;
    return;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* frame_dummy @ 00011004  (56 bytes) */

/* WARNING: Removing unreachable block (ram,0x00011030) */

void frame_dummy(void)

{
  if (__JCR_END__ == 0) {
    return;
  }
  _Jv_RegisterClasses(&__JCR_END__);
  return;
}



/* ---------------------------------------------------------------- */
/* OutputReset @ 00011048  (200 bytes) */

void OutputReset(void)

{
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  byte local_9;
  
  for (local_9 = 0; local_9 < 4; local_9 = local_9 + 1) {
    *(undefined2 *)(OutputInstance + (uint)local_9 * 2 + 4) = 0;
  }
  local_c = 0xa3;
  local_b = 0xf;
  local_a = 0;
  if (-1 < (int)OutputInstance._12_4_) {
    write(OutputInstance._12_4_,&local_c,3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputInit @ 00011118  (384 bytes) */

undefined4 cOutputInit(void)

{
  void *pvVar1;
  undefined4 local_10;
  
  local_10 = 2;
  OutputInstance._68_4_ = 0x1d1e0;
  OutputInstance._12_4_ = open("/dev/lms_pwm",2);
  if (-1 < (int)OutputInstance._12_4_) {
    OutputInstance._16_4_ = open("/dev/lms_motor",0x1002);
    if (-1 < (int)OutputInstance._16_4_) {
      pvVar1 = mmap((void *)0x0,0x30,3,1,OutputInstance._16_4_,0);
      if (pvVar1 == (void *)0xffffffff) {
        LogErrorNumber(0xd);
        close(OutputInstance._16_4_);
        close(OutputInstance._12_4_);
      }
      else {
        OutputInstance._68_4_ = pvVar1;
        local_10 = cOutputOpen();
      }
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cOutputOpen @ 000112ac  (136 bytes) */

undefined4 cOutputOpen(void)

{
  undefined1 local_d;
  undefined4 local_c;
  
  local_c = 2;
  local_d = 3;
  OutputReset();
  if (-1 < (int)OutputInstance._12_4_) {
    write(OutputInstance._12_4_,&local_d,1);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cOutputClose @ 0001133c  (28 bytes) */

undefined4 cOutputClose(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cOutputExit @ 00011358  (192 bytes) */

undefined4 cOutputExit(void)

{
  OutputReset();
  if (-1 < (int)OutputInstance._16_4_) {
    munmap((void *)OutputInstance._68_4_,0x30);
    close(OutputInstance._16_4_);
  }
  if (-1 < (int)OutputInstance._12_4_) {
    close(OutputInstance._12_4_);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cOutputSetTypes @ 00011420  (136 bytes) */

void cOutputSetTypes(void *param_1)

{
  undefined1 local_d;
  undefined1 auStack_c [4];
  
  local_d = 0xa1;
  memcpy(auStack_c,param_1,4);
  if (-1 < (int)OutputInstance._12_4_) {
    write(OutputInstance._12_4_,&local_d,5);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputPackParam @ 000114b0  (548 bytes) */

undefined1 cOutputPackParam(int param_1,byte *param_2)

{
  byte bVar1;
  byte bVar2;
  undefined1 local_9;
  
  bVar1 = (byte)param_1;
  if ((param_1 < 0x20) && (-0x20 < param_1)) {
    *param_2 = bVar1 & 0x3f;
    local_9 = 1;
  }
  else if ((param_1 < 0x7f) && (-0x7f < param_1)) {
    *param_2 = 0x81;
    param_2[1] = bVar1;
    local_9 = 2;
  }
  else {
    bVar2 = (byte)((uint)param_1 >> 8);
    if ((param_1 < 0x7fff) && (-0x7fff < param_1)) {
      *param_2 = 0x82;
      param_2[1] = bVar1;
      param_2[2] = bVar2;
      local_9 = 3;
    }
    else {
      *param_2 = 0x83;
      param_2[1] = bVar1;
      param_2[2] = bVar2;
      param_2[3] = (byte)((uint)param_1 >> 0x10);
      param_2[4] = (byte)((uint)param_1 >> 0x18);
      local_9 = 5;
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* ResetDelayCounter @ 000116dc  (72 bytes) */

void ResetDelayCounter(undefined1 param_1)

{
  BusyOnes = param_1;
  DELAY_COUNTER = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cMotorGetBusyFlags @ 00011730  (244 bytes) */

uint cMotorGetBusyFlags(void)

{
  char acStack_1a [10];
  uint uStack_10;
  uint local_c;
  
  if ((int)OutputInstance._12_4_ < 0) {
    local_c = 0;
  }
  else {
    read(OutputInstance._12_4_,acStack_1a,4);
    sscanf(acStack_1a,"%u %u",&local_c,&uStack_10);
  }
  if (DELAY_COUNTER < 0x19) {
    local_c = (uint)BusyOnes;
    DELAY_COUNTER = DELAY_COUNTER + 1;
  }
  return local_c & 0xff;
}



/* ---------------------------------------------------------------- */
/* cMotorSetBusyFlags @ 00011838  (108 bytes) */

void cMotorSetBusyFlags(undefined1 param_1)

{
  undefined1 local_9;
  
  if (-1 < (int)OutputInstance._16_4_) {
    local_9 = param_1;
    write(OutputInstance._16_4_,&local_9,1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputPrgStop @ 000118ac  (124 bytes) */

void cOutputPrgStop(void)

{
  undefined1 local_d;
  undefined4 local_c;
  
  local_c = 0x100;
  local_d = 2;
  if (-1 < (int)OutputInstance._12_4_) {
    write(OutputInstance._12_4_,&local_d,1);
  }
  SetDispatchStatus(local_c);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputSetType @ 00011930  (624 bytes) */

void cOutputSetType(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  char cVar4;
  char cVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  undefined4 local_10;
  
  local_10 = 0x100;
  iVar6 = GetObjectIp();
  pcVar7 = (char *)PrimParPointer();
  cVar1 = *pcVar7;
  pcVar7 = (char *)PrimParPointer();
  cVar5 = *pcVar7;
  pcVar7 = (char *)PrimParPointer();
  cVar2 = *pcVar7;
  if (cVar1 == '\0') {
    if (((-1 < cVar5) && (cVar5 < '\x04')) && (cVar2 != OutputInstance[cVar5])) {
      OutputInstance[cVar5] = cVar2;
    }
  }
  else {
    iVar8 = cDaisyReady();
    if (iVar8 == 1) {
      SetObjectIp(iVar6 + -1);
      local_10 = 0x1000;
    }
    else {
      DaisyBuf[0] = 0;
      DaisyBuf[1] = 0;
      DaisyBuf[2] = 0xa2;
      cVar4 = cOutputPackParam(0,0x1d184);
      cVar5 = cOutputPackParam((int)cVar5,DaisyBuf + (byte)(cVar4 + 3U));
      bVar3 = cVar5 + cVar4 + 3U;
      cVar5 = cOutputPackParam((int)cVar2,DaisyBuf + bVar3);
      iVar8 = cDaisyDownStreamCmd(DaisyBuf,(int)(char)(cVar5 + bVar3),(int)cVar1);
      if (iVar8 != 0) {
        SetObjectIp(iVar6 + -1);
        local_10 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_10);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputReset @ 00011bac  (540 bytes) */

void cOutputReset(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 local_15;
  undefined1 local_14;
  char local_13;
  undefined1 local_12;
  byte local_11;
  undefined4 local_10;
  int local_c;
  
  local_10 = 0x100;
  local_c = GetObjectIp();
  local_11 = 0;
  pcVar2 = (char *)PrimParPointer();
  local_13 = *pcVar2;
  puVar3 = (undefined1 *)PrimParPointer();
  local_12 = *puVar3;
  if (local_13 == '\0') {
    local_15 = 0xa2;
    local_14 = local_12;
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_15,2);
    }
  }
  else {
    iVar4 = cDaisyReady();
    if (iVar4 == 1) {
      SetObjectIp(local_c + -1);
      local_10 = 0x1000;
    }
    else {
      DaisyBuf[local_11] = 0;
      DaisyBuf[(byte)(local_11 + 1)] = 0;
      DaisyBuf[(byte)(local_11 + 2)] = 0xa2;
      local_11 = local_11 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam(local_12,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      iVar4 = cDaisyDownStreamCmd(DaisyBuf,(int)(char)local_11,(int)local_13);
      if (iVar4 != 0) {
        SetObjectIp(local_c + -1);
        local_10 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_10);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputStop @ 00011dd4  (620 bytes) */

void cOutputStop(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  char local_14;
  undefined1 local_13;
  undefined1 local_12;
  byte local_11;
  undefined4 local_10;
  int local_c;
  
  local_10 = 0x100;
  local_c = GetObjectIp();
  local_11 = 0;
  pcVar2 = (char *)PrimParPointer();
  local_14 = *pcVar2;
  puVar3 = (undefined1 *)PrimParPointer();
  local_13 = *puVar3;
  puVar3 = (undefined1 *)PrimParPointer();
  local_12 = *puVar3;
  if (local_14 == '\0') {
    local_17 = 0xa3;
    local_16 = local_13;
    local_15 = local_12;
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_17,3);
    }
  }
  else {
    iVar4 = cDaisyReady();
    if (iVar4 == 1) {
      SetObjectIp(local_c + -1);
      local_10 = 0x1000;
    }
    else {
      DaisyBuf[local_11] = 0;
      DaisyBuf[(byte)(local_11 + 1)] = 0;
      DaisyBuf[(byte)(local_11 + 2)] = 0xa3;
      local_11 = local_11 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam(local_13,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam(local_12,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      iVar4 = cDaisyDownStreamCmd(DaisyBuf,(int)(char)local_11,(int)local_14);
      if (iVar4 != 0) {
        SetObjectIp(local_c + -1);
        local_10 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_10);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputSpeed @ 0001204c  (620 bytes) */

void cOutputSpeed(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 local_17;
  undefined1 local_16;
  char local_15;
  char local_14;
  undefined1 local_13;
  char local_12;
  byte local_11;
  undefined4 local_10;
  int local_c;
  
  local_10 = 0x100;
  local_c = GetObjectIp();
  local_11 = 0;
  pcVar2 = (char *)PrimParPointer();
  local_14 = *pcVar2;
  puVar3 = (undefined1 *)PrimParPointer();
  local_13 = *puVar3;
  pcVar2 = (char *)PrimParPointer();
  local_12 = *pcVar2;
  if (local_14 == '\0') {
    local_17 = 0xa5;
    local_16 = local_13;
    local_15 = local_12;
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_17,3);
    }
  }
  else {
    iVar4 = cDaisyReady();
    if (iVar4 == 1) {
      SetObjectIp(local_c + -1);
      local_10 = 0x1000;
    }
    else {
      DaisyBuf[local_11] = 0;
      DaisyBuf[(byte)(local_11 + 1)] = 0;
      DaisyBuf[(byte)(local_11 + 2)] = 0xa5;
      local_11 = local_11 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam(local_13,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam((int)local_12,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      iVar4 = cDaisyDownStreamCmd(DaisyBuf,(int)(char)local_11,(int)local_14);
      if (iVar4 != 0) {
        SetObjectIp(local_c + -1);
        local_10 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_10);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputPower @ 000122c4  (624 bytes) */

void cOutputPower(void)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 local_17;
  undefined1 local_16;
  char local_15;
  char local_14;
  undefined1 local_13;
  char local_12;
  char local_11;
  undefined4 local_10;
  int local_c;
  
  local_10 = 0x100;
  local_c = GetObjectIp();
  local_11 = '\0';
  pcVar2 = (char *)PrimParPointer();
  local_14 = *pcVar2;
  puVar3 = (undefined1 *)PrimParPointer();
  local_13 = *puVar3;
  pcVar2 = (char *)PrimParPointer();
  local_12 = *pcVar2;
  if (local_14 == '\0') {
    local_17 = 0xa4;
    local_16 = local_13;
    local_15 = local_12;
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_17,3);
    }
  }
  else {
    iVar4 = cDaisyReady();
    if (iVar4 == 1) {
      SetObjectIp(local_c + -1);
      local_10 = 0x1000;
    }
    else {
      DaisyBuf[local_11] = 0;
      DaisyBuf[(char)(local_11 + '\x01')] = 0;
      DaisyBuf[(char)(local_11 + '\x02')] = 0xa4;
      local_11 = local_11 + '\x03';
      cVar1 = cOutputPackParam(0,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam(local_13,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam((int)local_12,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      iVar4 = cDaisyDownStreamCmd(DaisyBuf,(int)local_11,(int)local_14);
      if (iVar4 != 0) {
        SetObjectIp(local_c + -1);
        local_10 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_10);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputStart @ 00012540  (652 bytes) */

void cOutputStart(void)

{
  char cVar1;
  undefined2 uVar2;
  char *pcVar3;
  byte *pbVar4;
  int iVar5;
  undefined1 local_1e;
  byte local_1d;
  byte local_1c;
  char local_1b;
  byte local_1a;
  char local_19;
  undefined4 local_18;
  int local_14;
  
  local_18 = 0x100;
  local_14 = GetObjectIp();
  local_19 = '\0';
  pcVar3 = (char *)PrimParPointer();
  local_1b = *pcVar3;
  pbVar4 = (byte *)PrimParPointer();
  local_1a = *pbVar4;
  if (local_1b == '\0') {
    local_1e = 0xa6;
    local_1d = local_1a;
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_1e,2);
      for (local_1c = 0; (char)local_1c < '\x04'; local_1c = local_1c + 1) {
        if (((int)(uint)local_1a >> (uint)local_1c & 1U) != 0) {
          iVar5 = (int)(char)local_1c;
          uVar2 = CallingObjectId();
          *(undefined2 *)(OutputInstance + iVar5 * 2 + 4) = uVar2;
        }
      }
    }
  }
  else {
    iVar5 = cDaisyReady();
    if (iVar5 == 1) {
      SetObjectIp(local_14 + -1);
      local_18 = 0x1000;
    }
    else {
      DaisyBuf[local_19] = 0;
      DaisyBuf[(char)(local_19 + '\x01')] = 0;
      DaisyBuf[(char)(local_19 + '\x02')] = 0xa6;
      local_19 = local_19 + '\x03';
      cVar1 = cOutputPackParam(0,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_1a,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      iVar5 = cDaisyDownStreamCmd(DaisyBuf,(int)local_19,(int)local_1b);
      if (iVar5 != 0) {
        SetObjectIp(local_14 + -1);
        local_18 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputPolarity @ 000127d8  (620 bytes) */

void cOutputPolarity(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  undefined1 local_15;
  char local_14;
  char local_13;
  char local_12;
  byte local_11;
  undefined4 local_10;
  int local_c;
  
  local_10 = 0x100;
  local_c = GetObjectIp();
  local_11 = 0;
  pcVar2 = (char *)PrimParPointer();
  local_12 = *pcVar2;
  local_15 = 0xa7;
  pcVar2 = (char *)PrimParPointer();
  local_14 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  local_13 = *pcVar2;
  if (local_12 == '\0') {
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_15,3);
    }
  }
  else {
    iVar3 = cDaisyReady();
    if (iVar3 == 1) {
      SetObjectIp(local_c + -1);
      local_10 = 0x1000;
    }
    else {
      DaisyBuf[local_11] = 0;
      DaisyBuf[(byte)(local_11 + 1)] = 0;
      DaisyBuf[(byte)(local_11 + 2)] = 0xa7;
      local_11 = local_11 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam((int)local_14,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      cVar1 = cOutputPackParam((int)local_13,DaisyBuf + local_11);
      local_11 = cVar1 + local_11;
      iVar3 = cDaisyDownStreamCmd(DaisyBuf,(int)(char)local_11,(int)local_12);
      if (iVar3 != 0) {
        SetObjectIp(local_c + -1);
        local_10 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_10);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputStepPower @ 00012a50  (1048 bytes) */

void cOutputStepPower(void)

{
  char cVar1;
  undefined2 uVar2;
  char *pcVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined1 local_30;
  char local_2f;
  char local_2e;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  char local_20;
  char local_1b;
  byte local_1a;
  byte local_19;
  undefined4 local_18;
  int local_14;
  
  local_18 = 0x100;
  local_14 = GetObjectIp();
  local_19 = 0;
  pcVar3 = (char *)PrimParPointer();
  local_1b = *pcVar3;
  local_30 = 0xac;
  pcVar3 = (char *)PrimParPointer();
  local_2f = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  local_2e = *pcVar3;
  puVar4 = (undefined4 *)PrimParPointer();
  local_2c = *puVar4;
  puVar4 = (undefined4 *)PrimParPointer();
  local_28 = *puVar4;
  puVar4 = (undefined4 *)PrimParPointer();
  local_24 = *puVar4;
  pcVar3 = (char *)PrimParPointer();
  local_20 = *pcVar3;
  if (local_1b == '\0') {
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_30,0x14);
      for (local_1a = 0; (char)local_1a < '\x04'; local_1a = local_1a + 1) {
        if (((int)local_2f >> (uint)local_1a & 1U) != 0) {
          iVar5 = (int)(char)local_1a;
          uVar2 = CallingObjectId();
          *(undefined2 *)(OutputInstance + iVar5 * 2 + 4) = uVar2;
        }
      }
    }
  }
  else {
    iVar5 = cDaisyReady();
    if (iVar5 == 1) {
      SetObjectIp(local_14 + -1);
      local_18 = 0x1000;
    }
    else {
      DaisyBuf[local_19] = 0;
      DaisyBuf[(byte)(local_19 + 1)] = 0;
      DaisyBuf[(byte)(local_19 + 2)] = 0xac;
      local_19 = local_19 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_2f,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_2e,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_2c,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_28,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_24,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_20,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      iVar5 = cDaisyMotorDownStream(DaisyBuf,(int)(char)local_19,(int)local_1b,(int)local_2f);
      if (iVar5 != 0) {
        SetObjectIp(local_14 + -1);
        local_18 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputTimePower @ 00012e74  (1048 bytes) */

void cOutputTimePower(void)

{
  char cVar1;
  undefined2 uVar2;
  char *pcVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined1 local_30;
  char local_2f;
  char local_2e;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  char local_20;
  char local_1b;
  byte local_1a;
  byte local_19;
  undefined4 local_18;
  int local_14;
  
  local_18 = 0x100;
  local_14 = GetObjectIp();
  local_19 = 0;
  pcVar3 = (char *)PrimParPointer();
  local_1b = *pcVar3;
  local_30 = 0xad;
  pcVar3 = (char *)PrimParPointer();
  local_2f = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  local_2e = *pcVar3;
  puVar4 = (undefined4 *)PrimParPointer();
  local_2c = *puVar4;
  puVar4 = (undefined4 *)PrimParPointer();
  local_28 = *puVar4;
  puVar4 = (undefined4 *)PrimParPointer();
  local_24 = *puVar4;
  pcVar3 = (char *)PrimParPointer();
  local_20 = *pcVar3;
  if (local_1b == '\0') {
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_30,0x14);
      for (local_1a = 0; (char)local_1a < '\x04'; local_1a = local_1a + 1) {
        if (((int)local_2f >> (uint)local_1a & 1U) != 0) {
          iVar5 = (int)(char)local_1a;
          uVar2 = CallingObjectId();
          *(undefined2 *)(OutputInstance + iVar5 * 2 + 4) = uVar2;
        }
      }
    }
  }
  else {
    iVar5 = cDaisyReady();
    if (iVar5 == 1) {
      SetObjectIp(local_14 + -1);
      local_18 = 0x1000;
    }
    else {
      DaisyBuf[local_19] = 0;
      DaisyBuf[(byte)(local_19 + 1)] = 0;
      DaisyBuf[(byte)(local_19 + 2)] = 0xad;
      local_19 = local_19 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_2f,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_2e,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_2c,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_28,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_24,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_20,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      iVar5 = cDaisyMotorDownStream(DaisyBuf,(int)(char)local_19,(int)local_1b,(int)local_2f);
      if (iVar5 != 0) {
        SetObjectIp(local_14 + -1);
        local_18 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputStepSpeed @ 00013298  (1048 bytes) */

void cOutputStepSpeed(void)

{
  char cVar1;
  undefined2 uVar2;
  char *pcVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined1 local_30;
  char local_2f;
  char local_2e;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  char local_20;
  char local_1b;
  byte local_1a;
  byte local_19;
  undefined4 local_18;
  int local_14;
  
  local_18 = 0x100;
  local_14 = GetObjectIp();
  local_19 = 0;
  pcVar3 = (char *)PrimParPointer();
  local_1b = *pcVar3;
  local_30 = 0xae;
  pcVar3 = (char *)PrimParPointer();
  local_2f = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  local_2e = *pcVar3;
  puVar4 = (undefined4 *)PrimParPointer();
  local_2c = *puVar4;
  puVar4 = (undefined4 *)PrimParPointer();
  local_28 = *puVar4;
  puVar4 = (undefined4 *)PrimParPointer();
  local_24 = *puVar4;
  pcVar3 = (char *)PrimParPointer();
  local_20 = *pcVar3;
  if (local_1b == '\0') {
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_30,0x14);
      for (local_1a = 0; (char)local_1a < '\x04'; local_1a = local_1a + 1) {
        if (((int)local_2f >> (uint)local_1a & 1U) != 0) {
          iVar5 = (int)(char)local_1a;
          uVar2 = CallingObjectId();
          *(undefined2 *)(OutputInstance + iVar5 * 2 + 4) = uVar2;
        }
      }
    }
  }
  else {
    iVar5 = cDaisyReady();
    if (iVar5 == 1) {
      SetObjectIp(local_14 + -1);
      local_18 = 0x1000;
    }
    else {
      DaisyBuf[local_19] = 0;
      DaisyBuf[(byte)(local_19 + 1)] = 0;
      DaisyBuf[(byte)(local_19 + 2)] = 0xae;
      local_19 = local_19 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_2f,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_2e,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_2c,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_28,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_24,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_20,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      iVar5 = cDaisyMotorDownStream(DaisyBuf,(int)(char)local_19,(int)local_1b,(int)local_2f);
      if (iVar5 != 0) {
        SetObjectIp(local_14 + -1);
        local_18 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputTimeSpeed @ 000136bc  (1048 bytes) */

void cOutputTimeSpeed(void)

{
  char cVar1;
  undefined2 uVar2;
  char *pcVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined1 local_30;
  char local_2f;
  char local_2e;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  char local_20;
  char local_1b;
  byte local_1a;
  byte local_19;
  undefined4 local_18;
  int local_14;
  
  local_18 = 0x100;
  local_14 = GetObjectIp();
  local_19 = 0;
  pcVar3 = (char *)PrimParPointer();
  local_1b = *pcVar3;
  local_30 = 0xaf;
  pcVar3 = (char *)PrimParPointer();
  local_2f = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  local_2e = *pcVar3;
  puVar4 = (undefined4 *)PrimParPointer();
  local_2c = *puVar4;
  puVar4 = (undefined4 *)PrimParPointer();
  local_28 = *puVar4;
  puVar4 = (undefined4 *)PrimParPointer();
  local_24 = *puVar4;
  pcVar3 = (char *)PrimParPointer();
  local_20 = *pcVar3;
  if (local_1b == '\0') {
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_30,0x14);
      for (local_1a = 0; (char)local_1a < '\x04'; local_1a = local_1a + 1) {
        if (((int)local_2f >> (uint)local_1a & 1U) != 0) {
          iVar5 = (int)(char)local_1a;
          uVar2 = CallingObjectId();
          *(undefined2 *)(OutputInstance + iVar5 * 2 + 4) = uVar2;
        }
      }
    }
  }
  else {
    iVar5 = cDaisyReady();
    if (iVar5 == 1) {
      SetObjectIp(local_14 + -1);
      local_18 = 0x1000;
    }
    else {
      DaisyBuf[local_19] = 0;
      DaisyBuf[(byte)(local_19 + 1)] = 0;
      DaisyBuf[(byte)(local_19 + 2)] = 0xaf;
      local_19 = local_19 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_2f,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_2e,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_2c,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_28,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam(local_24,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      cVar1 = cOutputPackParam((int)local_20,DaisyBuf + local_19);
      local_19 = cVar1 + local_19;
      iVar5 = cDaisyMotorDownStream(DaisyBuf,(int)(char)local_19,(int)local_1b,(int)local_2f);
      if (iVar5 != 0) {
        SetObjectIp(local_14 + -1);
        local_18 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputStepSync @ 00013ae0  (1088 bytes) */

void cOutputStepSync(void)

{
  char cVar1;
  undefined2 uVar2;
  char *pcVar3;
  short *psVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined1 local_2c;
  char local_2b;
  char local_2a;
  short local_28;
  undefined4 local_24;
  char local_20;
  char local_1c;
  byte local_1b;
  char local_1a;
  byte local_19;
  undefined4 local_18;
  int local_14;
  
  local_18 = 0x100;
  local_14 = GetObjectIp();
  local_19 = 0;
  pcVar3 = (char *)PrimParPointer();
  local_1c = *pcVar3;
  local_2c = 0xb0;
  pcVar3 = (char *)PrimParPointer();
  local_2b = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  local_2a = *pcVar3;
  psVar4 = (short *)PrimParPointer();
  local_28 = *psVar4;
  puVar5 = (undefined4 *)PrimParPointer();
  local_24 = *puVar5;
  pcVar3 = (char *)PrimParPointer();
  local_20 = *pcVar3;
  local_1a = '\0';
  for (local_1b = 0; (char)local_1b < '\x04'; local_1b = local_1b + 1) {
    if (((int)local_2b >> (uint)local_1b & 1U) != 0) {
      local_1a = local_1a + '\x01';
    }
  }
  if (local_1a == '\x02') {
    if (local_1c == '\0') {
      if (-1 < (int)OutputInstance._12_4_) {
        write(OutputInstance._12_4_,&local_2c,0x10);
        for (local_1b = 0; (char)local_1b < '\x04'; local_1b = local_1b + 1) {
          if (((int)local_2b >> (uint)local_1b & 1U) != 0) {
            iVar6 = (int)(char)local_1b;
            uVar2 = CallingObjectId();
            *(undefined2 *)(OutputInstance + iVar6 * 2 + 4) = uVar2;
          }
        }
      }
    }
    else {
      iVar6 = cDaisyReady();
      if (iVar6 == 1) {
        SetObjectIp(local_14 + -1);
        local_18 = 0x1000;
      }
      else {
        DaisyBuf[local_19] = 0;
        DaisyBuf[(byte)(local_19 + 1)] = 0;
        DaisyBuf[(byte)(local_19 + 2)] = 0xb0;
        local_19 = local_19 + 3;
        cVar1 = cOutputPackParam(0,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam((int)local_2b,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam((int)local_2a,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam((int)local_28,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam(local_24,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam((int)local_20,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        iVar6 = cDaisyMotorDownStream(DaisyBuf,(int)(char)local_19,(int)local_1c,(int)local_2b);
        if (iVar6 != 0) {
          SetObjectIp(local_14 + -1);
          local_18 = 0x1000;
        }
      }
    }
  }
  SetDispatchStatus(local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputTimeSync @ 00013f2c  (1088 bytes) */

void cOutputTimeSync(void)

{
  char cVar1;
  undefined2 uVar2;
  char *pcVar3;
  short *psVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined1 local_2c;
  char local_2b;
  char local_2a;
  short local_28;
  undefined4 local_24;
  char local_20;
  char local_1c;
  byte local_1b;
  char local_1a;
  byte local_19;
  undefined4 local_18;
  int local_14;
  
  local_18 = 0x100;
  local_14 = GetObjectIp();
  local_19 = 0;
  pcVar3 = (char *)PrimParPointer();
  local_1c = *pcVar3;
  local_2c = 0xb1;
  pcVar3 = (char *)PrimParPointer();
  local_2b = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  local_2a = *pcVar3;
  psVar4 = (short *)PrimParPointer();
  local_28 = *psVar4;
  puVar5 = (undefined4 *)PrimParPointer();
  local_24 = *puVar5;
  pcVar3 = (char *)PrimParPointer();
  local_20 = *pcVar3;
  local_1a = '\0';
  for (local_1b = 0; (char)local_1b < '\x04'; local_1b = local_1b + 1) {
    if (((int)local_2b >> (uint)local_1b & 1U) != 0) {
      local_1a = local_1a + '\x01';
    }
  }
  if (local_1a == '\x02') {
    if (local_1c == '\0') {
      if (-1 < (int)OutputInstance._12_4_) {
        write(OutputInstance._12_4_,&local_2c,0x10);
        for (local_1b = 0; (char)local_1b < '\x04'; local_1b = local_1b + 1) {
          if (((int)local_2b >> (uint)local_1b & 1U) != 0) {
            iVar6 = (int)(char)local_1b;
            uVar2 = CallingObjectId();
            *(undefined2 *)(OutputInstance + iVar6 * 2 + 4) = uVar2;
          }
        }
      }
    }
    else {
      iVar6 = cDaisyReady();
      if (iVar6 == 1) {
        SetObjectIp(local_14 + -1);
        local_18 = 0x1000;
      }
      else {
        DaisyBuf[local_19] = 0;
        DaisyBuf[(byte)(local_19 + 1)] = 0;
        DaisyBuf[(byte)(local_19 + 2)] = 0xb1;
        local_19 = local_19 + 3;
        cVar1 = cOutputPackParam(0,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam((int)local_2b,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam((int)local_2a,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam((int)local_28,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam(local_24,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        cVar1 = cOutputPackParam((int)local_20,DaisyBuf + local_19);
        local_19 = cVar1 + local_19;
        iVar6 = cDaisyMotorDownStream(DaisyBuf,(int)(char)local_19,(int)local_1c,(int)local_2b);
        if (iVar6 != 0) {
          SetObjectIp(local_14 + -1);
          local_18 = 0x1000;
        }
      }
    }
  }
  SetDispatchStatus(local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputRead @ 00014378  (248 bytes) */

void cOutputRead(void)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  undefined1 local_d;
  undefined4 local_c;
  
  local_d = 0;
  local_c = 0;
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  cVar2 = *pcVar3;
  if ((cVar1 == '\0') && (cVar2 < '\x04')) {
    local_d = *(undefined1 *)(OutputInstance._68_4_ + cVar2 * 0xc + 4);
    local_c = *(undefined4 *)(OutputInstance._68_4_ + cVar2 * 0xc);
  }
  puVar4 = (undefined1 *)PrimParPointer();
  *puVar4 = local_d;
  puVar5 = (undefined4 *)PrimParPointer();
  *puVar5 = local_c;
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputReady @ 00014478  (612 bytes) */

void cOutputReady(void)

{
  char *pcVar1;
  char acStack_2e [10];
  uint uStack_24;
  uint local_20;
  short local_1a;
  char local_17;
  byte local_16;
  char local_15;
  int local_14;
  int local_10;
  undefined1 local_9;
  
  local_10 = 0x100;
  local_14 = GetObjectIp();
  pcVar1 = (char *)PrimParPointer();
  local_17 = *pcVar1;
  pcVar1 = (char *)PrimParPointer();
  local_15 = *pcVar1;
  local_1a = CallingObjectId();
  if (local_17 == '\0') {
    if (-1 < (int)OutputInstance._12_4_) {
      read(OutputInstance._12_4_,acStack_2e,4);
      sscanf(acStack_2e,"%u %u",&local_20,&uStack_24);
      local_16 = 0;
      while (((char)local_16 < '\x04' && (local_10 == 0x100))) {
        if ((((int)local_15 >> (uint)local_16 & 1U) != 0) &&
           ((((int)local_20 >> (uint)local_16 & 1U) != 0 &&
            (local_1a == *(short *)(OutputInstance + (char)local_16 * 2 + 4))))) {
          local_10 = 0x1000;
        }
        local_16 = local_16 + 1;
      }
    }
  }
  else {
    cDaisyCheckBusyBit(local_17,local_15);
    local_9 = 0;
    local_16 = 0;
    while (((char)local_16 < '\x04' && (local_10 == 0x100))) {
      if ((((int)local_15 >> (uint)local_16 & 1U) != 0) &&
         (((0 >> (uint)local_16 & 1U) != 0 &&
          (local_1a == *(short *)(OutputInstance + (char)local_16 * 2 + 4))))) {
        local_10 = 0x1000;
      }
      local_16 = local_16 + 1;
    }
  }
  if (local_10 == 0x1000) {
    SetObjectIp(local_14 + -1);
  }
  SetDispatchStatus(local_10);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputTest @ 000146e8  (296 bytes) */

void cOutputTest(void)

{
  char *pcVar1;
  byte *pbVar2;
  int iVar3;
  undefined1 *puVar4;
  char acStack_28 [20];
  uint local_14;
  uint uStack_10;
  char local_b;
  byte local_a;
  undefined1 local_9;
  
  local_9 = 0;
  pcVar1 = (char *)PrimParPointer();
  local_b = *pcVar1;
  pbVar2 = (byte *)PrimParPointer();
  local_a = *pbVar2;
  if (local_b == '\0') {
    if (-1 < (int)OutputInstance._12_4_) {
      read(OutputInstance._12_4_,acStack_28,10);
      sscanf(acStack_28,"%u %u",&uStack_10,&local_14);
      if ((local_14 & 0xff & (uint)local_a) != 0) {
        local_9 = 1;
      }
    }
  }
  else {
    iVar3 = cDaisyCheckBusyBit(local_b,local_a);
    if (iVar3 != 0) {
      local_9 = 1;
    }
  }
  puVar4 = (undefined1 *)PrimParPointer();
  *puVar4 = local_9;
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputClrCount @ 0001481c  (660 bytes) */

void cOutputClrCount(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  undefined1 local_18;
  char local_17;
  char local_16;
  byte local_15;
  undefined4 local_14;
  int local_10;
  byte local_9;
  
  local_14 = 0x100;
  local_10 = GetObjectIp();
  local_15 = 0;
  pcVar2 = (char *)PrimParPointer();
  local_16 = *pcVar2;
  local_18 = 0xb2;
  pcVar2 = (char *)PrimParPointer();
  local_17 = *pcVar2;
  if (local_16 == '\0') {
    if (-1 < (int)OutputInstance._12_4_) {
      write(OutputInstance._12_4_,&local_18,2);
    }
    for (local_9 = 0; local_9 < 4; local_9 = local_9 + 1) {
      if (((int)local_17 >> local_9 & 1U) != 0) {
        *(undefined4 *)(OutputInstance._68_4_ + (uint)local_9 * 0xc + 8) = 0;
      }
    }
  }
  else {
    iVar3 = cDaisyReady();
    if (iVar3 == 1) {
      SetObjectIp(local_10 + -1);
      local_14 = 0x1000;
    }
    else {
      DaisyBuf[local_15] = 0;
      DaisyBuf[(byte)(local_15 + 1)] = 0;
      DaisyBuf[(byte)(local_15 + 2)] = 0xb2;
      local_15 = local_15 + 3;
      cVar1 = cOutputPackParam(0,DaisyBuf + local_15);
      local_15 = cVar1 + local_15;
      cVar1 = cOutputPackParam((int)local_17,DaisyBuf + local_15);
      local_15 = cVar1 + local_15;
      iVar3 = cDaisyDownStreamCmd(DaisyBuf,(int)(char)local_15,(int)local_16);
      if (iVar3 != 0) {
        SetObjectIp(local_10 + -1);
        local_14 = 0x1000;
      }
    }
  }
  SetDispatchStatus(local_14);
  return;
}



/* ---------------------------------------------------------------- */
/* cOutputGetCount @ 00014abc  (164 bytes) */

void cOutputGetCount(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  undefined4 local_c;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pcVar2 = (char *)PrimParPointer();
  if ((cVar1 == '\0') && (*pcVar2 < '\x04')) {
    local_c = *(undefined4 *)(OutputInstance._68_4_ + *pcVar2 * 0xc + 8);
  }
  puVar3 = (undefined4 *)PrimParPointer();
  *puVar3 = local_c;
  return;
}



/* ---------------------------------------------------------------- */
/* _fini @ 00014b68  (8 bytes) */

void _fini(void)

{
  return;
}



