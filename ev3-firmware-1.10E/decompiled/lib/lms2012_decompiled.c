/* lms2012.o : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* CallingObjectId @ 00010000  (36 bytes) */

undefined2 CallingObjectId(void)

{
  return VMInstance._1698_2_;
}



/* ---------------------------------------------------------------- */
/* CurrentProgramId @ 0001002c  (36 bytes) */

undefined2 CurrentProgramId(void)

{
  return VMInstance._286_2_;
}



/* ---------------------------------------------------------------- */
/* ProgramStatus @ 00010058  (84 bytes) */

undefined4 ProgramStatus(ushort param_1)

{
  return *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x150);
}



/* ---------------------------------------------------------------- */
/* ProgramStatusChange @ 000100b0  (156 bytes) */

int ProgramStatusChange(ushort param_1)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x154);
  *(undefined4 *)(VMInstance + (uint)param_1 * 0x114 + 0x154) = 0;
  return (int)(char)uVar1;
}



/* ---------------------------------------------------------------- */
/* GetImageStart @ 00010150  (32 bytes) */

undefined4 GetImageStart(void)

{
  return VMInstance._1672_4_;
}



/* ---------------------------------------------------------------- */
/* SetDispatchStatus @ 00010174  (68 bytes) */

void SetDispatchStatus(int param_1)

{
  VMInstance._1752_4_ = param_1;
  if (param_1 != 0x100) {
    VMInstance._1756_4_ = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* SetInstructions @ 000101bc  (52 bytes) */

void SetInstructions(uint param_1)

{
  if (param_1 < 0xc9) {
    VMInstance._1756_4_ = param_1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* AdjustObjectIp @ 000101f4  (52 bytes) */

void AdjustObjectIp(int param_1)

{
  VMInstance._1688_4_ = VMInstance._1688_4_ + param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetObjectIp @ 0001022c  (32 bytes) */

undefined4 GetObjectIp(void)

{
  return VMInstance._1688_4_;
}



/* ---------------------------------------------------------------- */
/* SetObjectIp @ 00010250  (40 bytes) */

void SetObjectIp(undefined4 param_1)

{
  VMInstance._1688_4_ = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetTime @ 0001027c  (88 bytes) */

int GetTime(void)

{
  int iVar1;
  
  iVar1 = cTimerGetuS();
  return iVar1 - *(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 300);
}



/* ---------------------------------------------------------------- */
/* GetTimeMS @ 000102dc  (24 bytes) */

undefined4 GetTimeMS(void)

{
  undefined4 uVar1;
  
  uVar1 = cTimerGetmS();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* GetTimeUS @ 000102f4  (24 bytes) */

undefined4 GetTimeUS(void)

{
  undefined4 uVar1;
  
  uVar1 = cTimerGetuS();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* CurrentObjectIp @ 0001030c  (48 bytes) */

int CurrentObjectIp(void)

{
  return VMInstance._1688_4_ - VMInstance._1672_4_;
}



/* ---------------------------------------------------------------- */
/* VmPrint @ 00010340  (52 bytes) */

void VmPrint(undefined4 param_1)

{
  if (VMInstance[0x11a] != '\0') {
    printf("%s",param_1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* SetTerminalEnable @ 0001037c  (44 bytes) */

void SetTerminalEnable(undefined1 param_1)

{
  VMInstance[0x11a] = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetTerminalEnable @ 000103ac  (40 bytes) */

int GetTerminalEnable(void)

{
  return (int)VMInstance[0x11a];
}



/* ---------------------------------------------------------------- */
/* GetResourcePath @ 000103d8  (60 bytes) */

void GetResourcePath(undefined4 param_1,char param_2)

{
  cMemoryGetResourcePath(VMInstance._286_2_,param_1,(int)param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* VmMemoryResize @ 0001041c  (72 bytes) */

undefined4 VmMemoryResize(short param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = cMemoryResize(VMInstance._286_2_,(int)param_1,param_2);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* SetVolumePercent @ 0001046c  (44 bytes) */

void SetVolumePercent(undefined1 param_1)

{
  VMInstance[0] = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetVolumePercent @ 0001049c  (40 bytes) */

int GetVolumePercent(void)

{
  return (int)VMInstance[0];
}



/* ---------------------------------------------------------------- */
/* SetSleepMinutes @ 000104c8  (44 bytes) */

void SetSleepMinutes(undefined1 param_1)

{
  VMInstance[1] = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetSleepMinutes @ 000104f8  (40 bytes) */

int GetSleepMinutes(void)

{
  return (int)VMInstance[1];
}



/* ---------------------------------------------------------------- */
/* SetUiUpdate @ 00010524  (36 bytes) */

void SetUiUpdate(void)

{
  DAT_00023b8a = 1;
  return;
}



/* ---------------------------------------------------------------- */
/* LogErrorNumber @ 00010550  (172 bytes) */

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
               s_TOO_MANY_ERRORS_TO_BUFFER_00018927 + 1);
      VmPrint(0x1a079);
    }
    else {
      *(int *)(VMInstance + (VMInstance[0x708] + 0x1ba) * 4) = param_1;
      VMInstance[0x708] = local_9;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* LogErrorNumberExists @ 0001060c  (176 bytes) */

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
/* LogErrorGet @ 000106c0  (144 bytes) */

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
/* CleanLogErrors @ 00010754  (44 bytes) */

void CleanLogErrors(void)

{
  VMInstance[0x708] = 0;
  VMInstance[0x709] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* ExecuteByteCode @ 00010784  (692 bytes) */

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
  DAT_00023b53 = DAT_00023b53 & 0xf7;
  VMInstance._1676_4_ = param_2;
  VMInstance._1688_4_ = param_1;
  VMInstance._1692_4_ = param_3;
  while ((uVar2 = VMInstance._1752_4_, *(char *)VMInstance._1688_4_ != '\n' &&
         ((DAT_00023b53 & 8) == 0))) {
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
  DAT_00023b53 = DAT_00023b53 & 0xf7;
  VMInstance._1756_4_ = VMInstance._1716_4_;
  VMInstance._1752_4_ = VMInstance._1712_4_;
  VMInstance._1692_4_ = VMInstance._1708_4_;
  VMInstance._1676_4_ = VMInstance._1704_4_;
  VMInstance._1688_4_ = VMInstance._1700_4_;
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* PrimParPointer @ 00010a48  (1596 bytes) */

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
/* PrimParAdvance @ 000110a8  (548 bytes) */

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
/* CopyParsToLocals @ 000112e4  (900 bytes) */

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
/* CopyLocalsToPars @ 00011698  (948 bytes) */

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
/* ObjectReset @ 00011a80  (172 bytes) */

void ObjectReset(ushort param_1)

{
  **(int **)(VMInstance._1684_4_ + (uint)param_1 * 4) =
       VMInstance._1672_4_ + *(int *)(VMInstance._1680_4_ + (uint)param_1 * 0xc);
  *(undefined2 *)(*(int *)(VMInstance._1684_4_ + (uint)param_1 * 4) + 10) =
       *(undefined2 *)(VMInstance._1680_4_ + (uint)param_1 * 0xc + 6);
  return;
}



/* ---------------------------------------------------------------- */
/* GetAmountOfRamForImage @ 00011b30  (428 bytes) */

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
/* ProgramReset @ 00011cdc  (3168 bytes) */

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
      iVar1 = cValidateProgram(param_1,param_2,(uint)param_1 * 0x114 + 0x1a17c,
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
/* ProgramEnd @ 00012944  (696 bytes) */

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
/* ProgramInit @ 00012c08  (300 bytes) */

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
/* ProgramExit @ 00012d44  (316 bytes) */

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
/* ProgramExec @ 00012e90  (312 bytes) */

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
/* ObjectInit @ 00012fd0  (300 bytes) */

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
/* ObjectExit @ 00013108  (228 bytes) */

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
/* ObjectExec @ 000131f8  (364 bytes) */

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
/* ObjectEnQueue @ 00013370  (240 bytes) */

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
/* ObjectDeQueue @ 00013464  (140 bytes) */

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
/* CheckSdcard @ 000134f4  (780 bytes) */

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
    iVar1 = cMemoryGetMediaName(&DAT_000193b0,auStack_31);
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
      local_10 = __aeabi_ui2f(local_174.f_blocks);
      uVar2 = __aeabi_fadd(local_10,0x447fc000);
      local_10 = __aeabi_fdiv(uVar2,0x44800000);
      uVar2 = __aeabi_ui2f(local_174.f_bsize);
      local_10 = __aeabi_fmul(local_10,uVar2);
      VMInstance._1816_4_ = __aeabi_f2iz(local_10);
      local_10 = __aeabi_ui2f(local_174.f_bavail);
      uVar2 = __aeabi_fadd(local_10,0x447fc000);
      local_10 = __aeabi_fdiv(uVar2,0x44800000);
      uVar2 = __aeabi_ui2f(local_174.f_bsize);
      local_10 = __aeabi_fmul(local_10,uVar2);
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
/* CheckUsbstick @ 00013824  (100 bytes) */

undefined4 CheckUsbstick(undefined1 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_1 = 0;
  *param_2 = 0;
  *param_3 = 0;
  return 0;
}



/* ---------------------------------------------------------------- */
/* mSchedInit @ 00013888  (1972 bytes) */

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
    memcpy(local_1a3,&DAT_00019434,3);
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
      memcpy(local_1a3,&DAT_00019434,3);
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
  DAT_00018904 = 0x28;
  openlog("LMS2012",8,8);
  syslog(6,"VM Started");
  if (param_1 < 2) {
    snprintf(VMInstance + 2,0x77,"ui");
  }
  else {
    snprintf(VMInstance + 2,0x77,"%s",*(undefined4 *)(param_2 + 4));
  }
  ProgramReset(VMInstance._286_2_,&UiImage,0x1a002,0);
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* mSchedCtrl @ 000140bc  (1376 bytes) */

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
      VmPrint(0x1a079);
      LogErrorNumber(0x12);
      *param_1 = '\x01';
    }
    else {
      if (VMInstance._286_2_ != 2) {
        DAT_00023b87 = DAT_00023b87 | 0x10;
      }
      snprintf(VMInstance + 0x79,0xa0,"}\r\nPROGRAM \"%d\" FAIL BREAK just before %lu!\r\n",
               (uint)(ushort)VMInstance._286_2_,
               VMInstance._1688_4_ -
               *(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x130));
      VmPrint(0x1a079);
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
      VmPrint(0x1a079);
      snprintf(VMInstance + 0x79,0xa0,"VM       ERROR    [0x%02X]\r\n",(uint)*pbVar4);
      VmPrint(0x1a079);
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
/* mSchedExit @ 00014650  (272 bytes) */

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
/* main @ 00014770  (140 bytes) */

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
/* Error @ 000147fc  (104 bytes) */

void Error(void)

{
  ProgramEnd(VMInstance._286_2_);
  *(undefined4 *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x158) = 2;
  SetDispatchStatus(0x800);
  return;
}



/* ---------------------------------------------------------------- */
/* Nop @ 0001486c  (20 bytes) */

void Nop(void)

{
  return;
}



/* ---------------------------------------------------------------- */
/* ProgramStop @ 00014880  (132 bytes) */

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
/* ProgramStart @ 00014904  (316 bytes) */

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
/* ObjectStop @ 00014a44  (32 bytes) */

void ObjectStop(void)

{
  undefined2 *puVar1;
  
  puVar1 = (undefined2 *)PrimParPointer();
  ObjectDeQueue(*puVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectStart @ 00014a64  (32 bytes) */

void ObjectStart(void)

{
  undefined2 *puVar1;
  
  puVar1 = (undefined2 *)PrimParPointer();
  ObjectEnQueue(*puVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* ObjectTrig @ 00014a84  (208 bytes) */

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
/* ObjectWait @ 00014b58  (108 bytes) */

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
/* ObjectReturn @ 00014bc8  (428 bytes) */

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
/* ObjectCall @ 00014d7c  (440 bytes) */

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
/* ObjectEnd @ 00014f3c  (260 bytes) */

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
/* Sleep @ 0001504c  (20 bytes) */

void Sleep(void)

{
  SetDispatchStatus(0x400);
  return;
}



/* ---------------------------------------------------------------- */
/* ProgramInfo @ 00015060  (1340 bytes) */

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
    uVar7 = __aeabi_ui2f(*(undefined4 *)(VMInstance + (uint)uVar2 * 0x114 + 0x120));
    uVar7 = __aeabi_fmul(uVar7,0x49742400);
    uVar8 = __aeabi_ui2f(*(undefined4 *)(VMInstance + (uint)uVar2 * 0x114 + 0x124));
    uVar7 = __aeabi_fdiv(uVar7,uVar8);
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
/* DefLabel @ 0001560c  (16 bytes) */

void DefLabel(void)

{
  PrimParPointer();
  return;
}



/* ---------------------------------------------------------------- */
/* Probe @ 0001561c  (740 bytes) */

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
      VmPrint(0x1a079);
      local_10 = 0;
      while( true ) {
        if (local_14 <= local_10) break;
        if (local_c <= local_10) break;
        if (0x3ff < local_10) break;
        if ((local_10 & 0xf) == 0) {
          snprintf(VMInstance + 0x79,0xa0,"    %08lX ",param5 + local_10);
          VmPrint(0x1a079);
        }
        snprintf(VMInstance + 0x79,0xa0,"%02X ",(uint)*local_18);
        VmPrint(0x1a079);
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
/* Do @ 00015920  (196 bytes) */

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
/* BreakPoint @ 000159e4  (516 bytes) */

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
    uVar3 = __aeabi_ui2f(*(int *)(VMInstance + (uint)(ushort)VMInstance._286_2_ * 0x114 + 0x120) +
                         VMInstance._1668_4_);
    param4 = (double)__aeabi_f2d(uVar3);
    snprintf(VMInstance + 0x79,0xa0,"\r\nBREAKPOINT #%d (%.0f)",bVar1 & 3,param4);
    VmPrint(0x1a079);
    VMInstance._1728_2_ = 1;
  }
  bVar2 = *(byte *)VMInstance._1688_4_;
  VMInstance._1688_4_ = VMInstance._1688_4_ + 1;
  (*(code *)(&PrimDispatchTabel)[bVar2])();
  *pbVar4 = bVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* BreakSet @ 00015bfc  (896 bytes) */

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
/* Random @ 00015f80  (188 bytes) */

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
/* Info @ 00016040  (592 bytes) */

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
        sVar4 = strlen(s_TOO_MANY_ERRORS_TO_BUFFER_00018927 + cVar1 * 0x20 + 1);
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
        snprintf(local_18,(int)local_19,"%s",s_TOO_MANY_ERRORS_TO_BUFFER_00018927 + cVar1 * 0x20 + 1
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
/* Strings @ 000162c0  (2996 bytes) */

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
      uVar11 = __aeabi_f2d(local_44);
      uVar9 = (undefined4)((ulonglong)uVar11 >> 0x20);
      iVar3 = __aeabi_dcmpun((int)uVar11,uVar9,(int)uVar11,uVar9);
      pcVar8 = local_34;
      if (iVar3 == 0) {
        if (local_22 < '\0') {
          local_22 = -local_22;
          iVar3 = (int)local_22;
          iVar10 = (int)local_21;
          uVar11 = __aeabi_f2d(local_44);
          snprintf(pcVar8,iVar3 + 1,"%.*f",iVar10,(int)uVar11,(int)((ulonglong)uVar11 >> 0x20));
        }
        else {
          iVar3 = (int)local_22;
          param3 = (int)local_22;
          iVar10 = (int)local_21;
          param5 = (double)__aeabi_f2d(local_44);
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
    uVar11 = __aeabi_f2d(local_44);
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
/* MemoryWrite @ 00016ec4  (608 bytes) */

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
/* MemoryRead @ 00017128  (628 bytes) */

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
/* PortCnvOutput @ 000173a0  (440 bytes) */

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
/* PortCnvInput @ 0001755c  (276 bytes) */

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
/* NoteToFreq @ 00017678  (196 bytes) */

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
/* System @ 00017740  (84 bytes) */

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
/* Monitor @ 00017794  (1616 bytes) */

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
    VmPrint(0x1a079);
    local_18 = 0x10;
    for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
      snprintf(VMInstance + 0x79,0xa0,"%02X ",(uint)*(byte *)(VMInstance._1688_4_ + local_1c));
      VmPrint(0x1a079);
      if (((local_1c & 3) == 3) && ((local_1c & 0xf) != 0xf)) {
        VmPrint(&DAT_00019604);
      }
      if (((local_1c & 0xf) == 0xf) && (local_1c < local_18 - 1)) {
        VmPrint(&DAT_00019608);
      }
    }
    VmPrint(&DAT_00019608);
    snprintf(VMInstance + 0x79,0xa0,"              GV=%08lX -> ",VMInstance._1676_4_);
    VmPrint(0x1a079);
    local_18 = *(uint *)(VMInstance._1672_4_ + 0xc);
    for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
      snprintf(VMInstance + 0x79,0xa0,"%02X ",(uint)*(byte *)(VMInstance._1676_4_ + local_1c));
      VmPrint(0x1a079);
      if (((local_1c & 3) == 3) && ((local_1c & 0xf) != 0xf)) {
        VmPrint(&DAT_00019604);
      }
      if (((local_1c & 0xf) == 0xf) && (local_1c < local_18 - 1)) {
        VmPrint("\r\n                             ");
      }
    }
    VmPrint(&DAT_00019608);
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
LAB_00017a48:
          local_a = '?';
        }
      }
      else if (bVar1 == 0x40) {
        local_a = 's';
      }
      else {
        if (bVar1 != 0x80) goto LAB_00017a48;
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
      VmPrint(0x1a079);
      for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
        snprintf(VMInstance + 0x79,0xa0,"%02X ",(uint)*(byte *)(local_10 + local_1c));
        VmPrint(0x1a079);
        if (((local_1c & 3) == 3) && ((local_1c & 0xf) != 0xf)) {
          VmPrint(&DAT_00019604);
        }
        if (((local_1c & 0xf) == 0xf) && (local_1c < local_18 - 1)) {
          VmPrint("\r\n                             ");
        }
      }
      VmPrint(&DAT_00019608);
    }
    VmPrint(&DAT_00019608);
    local_20 = VMInstance._1688_4_ - VMInstance._1672_4_;
    cValidateDisassemble
              (VMInstance._1672_4_,&local_20,(uint)(ushort)VMInstance._286_2_ * 0x114 + 0x1a17c);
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
/* TstOpen @ 00017e18  (256 bytes) */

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
/* TstClose @ 00017f38  (168 bytes) */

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
/* Tst @ 00017ffc  (1952 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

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
        local_12 = *(undefined2 *)(_DAT_0001df30 + local_14 * 2);
      }
      if (('\x03' < local_14) && (local_14 < '\b')) {
        local_12 = *(undefined2 *)(_DAT_0001df30 + local_14 * 2);
      }
      if (('\a' < local_14) && (local_14 < '\f')) {
        local_12 = *(undefined2 *)(_DAT_0001df30 + local_14 * 2);
      }
      if (local_14 == '\f') {
        local_12 = *(undefined2 *)(_DAT_0001df30 + 0x18);
      }
      if (local_14 == '\r') {
        local_12 = *(undefined2 *)(_DAT_0001df30 + 0x1a);
      }
      if (local_14 == '\x0e') {
        local_12 = *(undefined2 *)(_DAT_0001df30 + 0x1c);
      }
      if (local_14 == '\x0f') {
        local_12 = *(undefined2 *)(_DAT_0001df30 + 0x1e);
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
      if ((2 < _DAT_00023aec) && (read(_DAT_00023aec,local_1b,2), local_1b[0] == '1')) {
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
/* ValidateChar @ 00018814  (120 bytes) */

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
/* ValidateString @ 00018890  (112 bytes) */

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



