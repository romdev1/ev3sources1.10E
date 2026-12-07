/* d_pwm.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* CheckSpeedPowerLimits @ 00010000  (48 bytes) */

void CheckSpeedPowerLimits(char *param_1)

{
  if ('d' < *param_1) {
    *param_1 = 'd';
  }
  if (*param_1 < -100) {
    *param_1 = -100;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* CheckLessThanSpecial @ 00010030  (36 bytes) */

bool CheckLessThanSpecial(int param_1,int param_2,int param_3)

{
  return param_3 * param_1 < param_2 * param_3;
}



/* ---------------------------------------------------------------- */
/* IncSpeed @ 00010054  (80 bytes) */

void IncSpeed(int param_1,char *param_2)

{
  char cVar1;
  
  if (param_1 == 1) {
    if ('c' < *param_2) {
      return;
    }
    cVar1 = *param_2 + '\x01';
  }
  else {
    if (param_1 != -1) {
      return;
    }
    if (*param_2 < -99) {
      return;
    }
    cVar1 = *param_2 + -1;
  }
  *param_2 = cVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* DecSpeed @ 000100a4  (80 bytes) */

void DecSpeed(int param_1,char *param_2)

{
  char cVar1;
  
  if (param_1 == 1) {
    if (*param_2 < '\x01') {
      return;
    }
    cVar1 = *param_2 + -1;
  }
  else {
    if (param_1 != -1) {
      return;
    }
    if (-1 < *param_2) {
      return;
    }
    cVar1 = *param_2 + '\x01';
  }
  *param_2 = cVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* SetDirRwd @ 000100f4  (120 bytes) */

void SetDirRwd(int param_1)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  
  iVar1 = param_1 * 0x54 + 0x18;
  iVar3 = *(int *)(&pOutputPortPin + Hw * 4) + param_1 * 0x54;
  puVar2 = *(uint **)(iVar3 + 0x10);
  *puVar2 = *puVar2 | *(uint *)(iVar3 + 0x14);
  iVar3 = *(int *)(&pOutputPortPin + Hw * 4) + iVar1;
  *(undefined4 *)(*(int *)(iVar3 + 4) + 8) = *(undefined4 *)(iVar3 + 8);
  iVar1 = *(int *)(&pOutputPortPin + Hw * 4) + iVar1;
  puVar2 = *(uint **)(iVar1 + 4);
  *puVar2 = *puVar2 & ~*(uint *)(iVar1 + 8);
  return;
}



/* ---------------------------------------------------------------- */
/* SetDirFwd @ 00010174  (120 bytes) */

void SetDirFwd(int param_1)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  
  iVar1 = param_1 * 0x54 + 0xc;
  iVar3 = *(int *)(&pOutputPortPin + Hw * 4) + iVar1;
  *(undefined4 *)(*(int *)(iVar3 + 4) + 8) = *(undefined4 *)(iVar3 + 8);
  iVar1 = *(int *)(&pOutputPortPin + Hw * 4) + iVar1;
  puVar2 = *(uint **)(iVar1 + 4);
  *puVar2 = *puVar2 & ~*(uint *)(iVar1 + 8);
  iVar1 = *(int *)(&pOutputPortPin + Hw * 4) + param_1 * 0x54;
  puVar2 = *(uint **)(iVar1 + 0x1c);
  *puVar2 = *puVar2 | *(uint *)(iVar1 + 0x20);
  return;
}



/* ---------------------------------------------------------------- */
/* SetBrake @ 000101f4  (144 bytes) */

void SetBrake(int param_1)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  
  iVar2 = param_1 * 0x54 + 0xc;
  iVar1 = param_1 * 0x54 + 0x18;
  iVar4 = *(int *)(&pOutputPortPin + Hw * 4) + iVar2;
  *(undefined4 *)(*(int *)(iVar4 + 4) + 8) = *(undefined4 *)(iVar4 + 8);
  iVar2 = *(int *)(&pOutputPortPin + Hw * 4) + iVar2;
  puVar3 = *(uint **)(iVar2 + 4);
  *puVar3 = *puVar3 & ~*(uint *)(iVar2 + 8);
  iVar2 = *(int *)(&pOutputPortPin + Hw * 4) + iVar1;
  *(undefined4 *)(*(int *)(iVar2 + 4) + 8) = *(undefined4 *)(iVar2 + 8);
  iVar1 = *(int *)(&pOutputPortPin + Hw * 4) + iVar1;
  puVar3 = *(uint **)(iVar1 + 4);
  *puVar3 = *puVar3 & ~*(uint *)(iVar1 + 8);
  return;
}



/* ---------------------------------------------------------------- */
/* SetCoast @ 0001028c  (144 bytes) */

void SetCoast(int param_1)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  
  iVar2 = param_1 * 0x54 + 0xc;
  iVar1 = param_1 * 0x54 + 0x18;
  iVar4 = *(int *)(&pOutputPortPin + Hw * 4) + iVar2;
  *(undefined4 *)(*(int *)(iVar4 + 4) + 0xc) = *(undefined4 *)(iVar4 + 8);
  iVar2 = *(int *)(&pOutputPortPin + Hw * 4) + iVar2;
  puVar3 = *(uint **)(iVar2 + 4);
  *puVar3 = *puVar3 & ~*(uint *)(iVar2 + 8);
  iVar2 = *(int *)(&pOutputPortPin + Hw * 4) + iVar1;
  *(undefined4 *)(*(int *)(iVar2 + 4) + 0xc) = *(undefined4 *)(iVar2 + 8);
  iVar1 = *(int *)(&pOutputPortPin + Hw * 4) + iVar1;
  puVar3 = *(uint **)(iVar1 + 4);
  *puVar3 = *puVar3 & ~*(uint *)(iVar1 + 8);
  return;
}



/* ---------------------------------------------------------------- */
/* GetTachoDir @ 00010324  (72 bytes) */

uint GetTachoDir(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(&pOutputPortPin + Hw * 4) + param_1 * 0x54 + 0x30;
  return *(uint *)(iVar1 + 8) & *(uint *)(*(int *)(iVar1 + 4) + 0x10) & 0xffff;
}



/* ---------------------------------------------------------------- */
/* GetTachoInt @ 00010374  (72 bytes) */

uint GetTachoInt(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(&pOutputPortPin + Hw * 4) + param_1 * 0x54 + 0x24;
  return *(uint *)(iVar1 + 8) & *(uint *)(*(int *)(iVar1 + 4) + 0x10) & 0xffff;
}



/* ---------------------------------------------------------------- */
/* SetPower @ 000103c4  (248 bytes) */

void SetPower(int param_1,int param_2)

{
  if (param_2 < 0x2711) {
    if (param_2 < -10000) {
      *(undefined4 *)(Motor + param_1 * 0x5c + 0x40) = 0xffffd8f0;
      param_2 = -10000;
    }
  }
  else {
    *(undefined4 *)(Motor + param_1 * 0x5c + 0x40) = 10000;
    param_2 = 10000;
  }
  if (Motor[param_1 * 0x5c + 0x53] == '\b') {
    if (param_2 != 0) {
      if (param_2 < 1) {
        SetDirRwd(param_1);
        param_2 = -param_2;
      }
      else {
        SetDirFwd(param_1);
      }
      param_2 = __aeabi_idiv(param_2 * 8000,10000);
      param_2 = param_2 + 2000;
    }
  }
  else if (param_2 != 0) {
    if (param_2 < 1) {
      SetDirRwd(param_1);
      param_2 = -param_2;
    }
    else {
      SetDirFwd(param_1);
    }
    param_2 = __aeabi_idiv(param_2 * 0x251c,10000);
    param_2 = param_2 + 500;
  }
  (**(code **)(SetDuty + param_1 * 4))(param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* SetRegulationPower @ 000104d0  (244 bytes) */

void SetRegulationPower(int param_1,int param_2)

{
  if (param_2 < 0x2711) {
    if (param_2 < -10000) {
      *(undefined4 *)(Motor + param_1 * 0x5c + 0x40) = 0xffffd8f0;
      param_2 = -10000;
    }
  }
  else {
    *(undefined4 *)(Motor + param_1 * 0x5c + 0x40) = 10000;
    param_2 = 10000;
  }
  if (Motor[param_1 * 0x5c + 0x53] == '\b') {
    if (param_2 != 0) {
      if (param_2 < 1) {
        SetDirRwd(param_1);
        param_2 = -param_2;
      }
      else {
        SetDirFwd(param_1);
      }
      param_2 = __aeabi_idiv(param_2 * 9000,10000);
      param_2 = param_2 + 1000;
    }
  }
  else if (param_2 != 0) {
    if (param_2 < 1) {
      SetDirRwd(param_1);
      param_2 = -param_2;
    }
    else {
      SetDirFwd(param_1);
    }
    param_2 = __aeabi_idiv(param_2 * 10000);
  }
  (**(code **)(SetDuty + param_1 * 4))(param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* SetDutyMA @ 000105d8  (28 bytes) */

void SetDutyMA(undefined2 param_1)

{
  *(undefined2 *)(eHRPWM1 + 0x12) = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* SetDutyMB @ 000105f8  (28 bytes) */

void SetDutyMB(undefined2 param_1)

{
  *(undefined2 *)(eHRPWM1 + 0x14) = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* SetDutyMC @ 00010618  (28 bytes) */

void SetDutyMC(undefined2 param_1)

{
  *(undefined2 *)(eCAP1 + 0xc) = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* SetDutyMD @ 00010638  (28 bytes) */

void SetDutyMD(undefined2 param_1)

{
  *(undefined2 *)(eCAP0 + 0xc) = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* ClearPIDParameters @ 00010658  (48 bytes) */

void ClearPIDParameters(int param_1)

{
  param_1 = param_1 * 0x5c;
  *(undefined4 *)(Motor + param_1 + 0x3c) = 0;
  *(undefined4 *)(Motor + param_1 + 0x30) = 0;
  *(undefined4 *)(Motor + param_1 + 0x34) = 0;
  *(undefined4 *)(Motor + param_1 + 0x38) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* StepPowerStopMotor @ 0001068c  (236 bytes) */

void StepPowerStopMotor(uint param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  
  **(int **)(StepPowerSteps + param_1 * 4) = **(int **)(StepPowerSteps + param_1 * 4) - param_2;
  SetPower(param_1,0);
  iVar2 = param_1 * 0x5c;
  if (Motor[iVar2 + 0x4e] == '\0') {
    Motor[iVar2 + 0x54] = 0x16;
    SetCoast(param_1);
  }
  else {
    if (*(int *)(StepPowerSteps + param_1 * 4) != iVar2 + 0x16188) {
      *(undefined4 *)(Motor + iVar2 + 4) = 0;
    }
    Motor[param_1 * 0x5c + 0x54] = 0x14;
  }
  Motor[param_1 * 0x5c + 0x55] = 0;
  if ((byte)SyncMNos == param_1) {
    SyncMNos._0_1_ = 0xff;
  }
  if (SyncMNos._1_1_ == param_1) {
    SyncMNos._1_1_ = 0xff;
  }
  bVar1 = ~(byte)(1 << (param_1 & 0xff));
  TestStatus = bVar1 & TestStatus;
  ReadyStatus = bVar1 & ReadyStatus;
  return;
}



/* ---------------------------------------------------------------- */
/* StepSpeedCheckTachoCntUp @ 0001077c  (268 bytes) */

undefined4 StepSpeedCheckTachoCntUp(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 extraout_r3;
  undefined4 uVar3;
  bool bVar4;
  
  iVar2 = 0x5c;
  iVar1 = param_1 * 0x5c;
  if (*(int *)(Motor + iVar1 + 0x18) == 0) {
    return 0;
  }
  bVar4 = Motor[iVar1 + 0x4c] != '\0';
  if (bVar4) {
    iVar2 = *(int *)(Motor + iVar1 + 0x44);
  }
  Motor[iVar1 + 0x54] = 2;
  if (bVar4) {
    register0x00000054 = (BADSPACEBASE *)(iVar2 - (char)Motor[iVar1 + 0x4c]);
  }
  iVar2 = param_1 * 0x5c;
  if (!bVar4) {
    register0x00000054 = *(BADSPACEBASE **)(Motor + iVar1 + 0x44);
  }
  iVar1 = __aeabi_idiv((int)register0x00000054 * 1000 + *(int *)(Motor + iVar2 + 0x18) / 2);
  uVar3 = extraout_r3;
  if (iVar1 == 0) {
    uVar3 = 1;
  }
  *(int *)(Motor + iVar2 + 0x24) = iVar1;
  if (iVar1 == 0) {
    *(undefined4 *)(Motor + iVar2 + 0x24) = uVar3;
  }
  *(int *)(Motor + param_1 * 0x5c + 0x28) = (int)(char)Motor[param_1 * 0x5c + 0x4c];
  if ((char)Motor[param_1 * 0x5c + 0x4c] == 0) {
    ClearPIDParameters(param_1);
  }
  iVar1 = param_1 * 0x5c;
  if (((*(int *)(Motor + iVar1 + 0x1c) == 0) && (*(int *)(Motor + iVar1 + 0x20) == 0)) &&
     (Motor[iVar1 + 0x4e] == '\x01')) {
    Motor[iVar1 + 0x4f] = 1;
  }
  else {
    Motor[param_1 * 0x5c + 0x4f] = 0;
  }
  Motor[param_1 * 0x5c + 0x50] = 0;
  return 1;
}



/* ---------------------------------------------------------------- */
/* StepSpeedCheckTachoCntConst @ 0001088c  (168 bytes) */

undefined4 StepSpeedCheckTachoCntConst(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x5c;
  if (*(int *)(Motor + iVar1 + 0x1c) == 0) {
    return 0;
  }
  **(int **)(StepPowerSteps + param_1 * 4) = **(int **)(StepPowerSteps + param_1 * 4) - param_2;
  Motor[iVar1 + 0x54] = 3;
  Motor[iVar1 + 0x4d] = (char)*(undefined4 *)(Motor + iVar1 + 0x44);
  ClearPIDParameters(param_1);
  if ((*(int *)(Motor + iVar1 + 0x20) == 0) && (Motor[iVar1 + 0x4e] == '\x01')) {
    Motor[iVar1 + 0x4f] = 1;
  }
  else {
    Motor[param_1 * 0x5c + 0x4f] = 0;
  }
  Motor[param_1 * 0x5c + 0x50] = 0;
  return 1;
}



/* ---------------------------------------------------------------- */
/* StepSpeedCheckTachoCntDown @ 00010938  (136 bytes) */

void StepSpeedCheckTachoCntDown(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = param_1 * 0x5c;
  iVar3 = *(int *)(Motor + iVar1 + 0x20);
  if (iVar3 == 0) {
    StepPowerStopMotor();
    return;
  }
  uVar2 = __aeabi_idiv(*(int *)(Motor + iVar1 + 0x44) * 1000 + iVar3 / 2,iVar3);
  *(undefined4 *)(Motor + iVar1 + 0x2c) = uVar2;
  **(int **)(StepPowerSteps + param_1 * 4) = **(int **)(StepPowerSteps + param_1 * 4) - param_2;
  Motor[iVar1 + 0x54] = 4;
  *(undefined1 *)((int)&MinRegEnabled + param_1) = 0;
  ClearPIDParameters(param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* StepPowerCheckTachoCntUp @ 000109c4  (184 bytes) */

undefined4 StepPowerCheckTachoCntUp(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = param_1 * 0x5c;
  if (*(int *)(Motor + iVar1 + 0x18) == 0) {
    return 0;
  }
  Motor[iVar1 + 0x54] = 5;
  uVar2 = __aeabi_idiv(*(int *)(Motor + iVar1 + 0x44) * 1000 + *(int *)(Motor + iVar1 + 0x18) / 2);
  *(undefined4 *)(Motor + iVar1 + 0x24) = uVar2;
  ClearPIDParameters(param_1);
  if (((*(int *)(Motor + iVar1 + 0x1c) == 0) && (*(int *)(Motor + iVar1 + 0x20) == 0)) &&
     (Motor[iVar1 + 0x4e] == '\x01')) {
    Motor[iVar1 + 0x4f] = 1;
  }
  else {
    Motor[param_1 * 0x5c + 0x4f] = 0;
  }
  Motor[param_1 * 0x5c + 0x50] = 0;
  return 1;
}



/* ---------------------------------------------------------------- */
/* StepPowerCheckTachoCntConst @ 00010a80  (180 bytes) */

undefined4 StepPowerCheckTachoCntConst(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x5c;
  if (*(int *)(Motor + iVar1 + 0x1c) == 0) {
    return 0;
  }
  **(int **)(StepPowerSteps + param_1 * 4) = **(int **)(StepPowerSteps + param_1 * 4) - param_2;
  Motor[iVar1 + 0x54] = 6;
  *(undefined4 *)(Motor + iVar1 + 0x40) = *(undefined4 *)(Motor + iVar1 + 0x44);
  SetPower(param_1,*(undefined4 *)(Motor + iVar1 + 0x44));
  ClearPIDParameters(param_1);
  if ((*(int *)(Motor + iVar1 + 0x20) == 0) && (Motor[iVar1 + 0x4e] == '\x01')) {
    Motor[iVar1 + 0x4f] = 1;
  }
  else {
    Motor[param_1 * 0x5c + 0x4f] = 0;
  }
  Motor[param_1 * 0x5c + 0x50] = 0;
  return 1;
}



/* ---------------------------------------------------------------- */
/* StepPowerCheckTachoCntDown @ 00010b38  (136 bytes) */

void StepPowerCheckTachoCntDown(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = param_1 * 0x5c;
  iVar3 = *(int *)(Motor + iVar1 + 0x20);
  if (iVar3 == 0) {
    StepPowerStopMotor();
    return;
  }
  uVar2 = __aeabi_idiv(*(int *)(Motor + iVar1 + 0x44) * 1000 + iVar3 / 2,iVar3);
  *(undefined4 *)(Motor + iVar1 + 0x2c) = uVar2;
  **(int **)(StepPowerSteps + param_1 * 4) = **(int **)(StepPowerSteps + param_1 * 4) - param_2;
  Motor[iVar1 + 0x54] = 7;
  *(undefined1 *)((int)&MinRegEnabled + param_1) = 0;
  ClearPIDParameters(param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* dRegulateSpeed @ 00010bc4  (388 bytes) */

void dRegulateSpeed(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = param_1 * 0x5c;
  if (Motor[iVar4 + 0x53] == '\b') {
    iVar5 = (int)(char)Motor[iVar4 + 0x4d] - (int)(char)Motor[iVar4 + 0x4c];
    *(int *)(Motor + iVar4 + 0x30) = iVar5 * 4;
    iVar1 = __aeabi_idiv(iVar5,3);
    iVar3 = *(int *)(Motor + iVar4 + 0x34);
  }
  else {
    iVar3 = *(int *)(Motor + iVar4 + 0x34);
    iVar5 = (int)(char)Motor[iVar4 + 0x4d] - (int)(char)Motor[iVar4 + 0x4c];
    iVar1 = iVar5 + 3;
    if (-1 < iVar5) {
      iVar1 = iVar5;
    }
    *(int *)(Motor + iVar4 + 0x30) = iVar5 * 2;
    iVar1 = iVar1 >> 2;
  }
  iVar2 = __aeabi_idiv(iVar3 * 9,10);
  *(int *)(Motor + iVar4 + 0x38) = ((iVar5 - *(int *)(Motor + iVar4 + 0x3c)) * 4 >> 1) * 0x28;
  iVar3 = param_1 * 0x5c;
  *(int *)(Motor + iVar4 + 0x34) = iVar1 + iVar2;
  iVar4 = *(int *)(Motor + iVar3 + 0x30) + *(int *)(Motor + iVar3 + 0x40) +
          *(int *)(Motor + iVar3 + 0x34) + *(int *)(Motor + iVar3 + 0x38);
  *(int *)(Motor + iVar3 + 0x40) = iVar4;
  if (10000 < iVar4) {
    *(undefined4 *)(Motor + iVar3 + 0x40) = 10000;
  }
  if (*(int *)(Motor + param_1 * 0x5c + 0x40) < -10000) {
    *(undefined4 *)(Motor + param_1 * 0x5c + 0x40) = 0xffffd8f0;
  }
  iVar4 = param_1 * 0x5c;
  *(int *)(Motor + iVar4 + 0x3c) = iVar5;
  if (('\0' < (char)Motor[iVar4 + 0x4d]) && (*(int *)(Motor + iVar4 + 0x40) < 0)) {
    *(undefined4 *)(Motor + iVar4 + 0x40) = 0;
  }
  iVar4 = param_1 * 0x5c;
  if (((char)Motor[iVar4 + 0x4d] < '\0') && (0 < *(int *)(Motor + iVar4 + 0x40))) {
    *(undefined4 *)(Motor + iVar4 + 0x40) = 0;
  }
  SetRegulationPower(param_1,*(undefined4 *)(Motor + param_1 * 0x5c + 0x40));
  return;
}



/* ---------------------------------------------------------------- */
/* BrakeMotor @ 00010d54  (84 bytes) */

void BrakeMotor(int param_1,int param_2)

{
  param_2 = param_2 * 400;
  if (param_2 < 0x2711) {
    if (param_2 < -10000) {
      param_2 = -10000;
    }
  }
  else {
    param_2 = 10000;
  }
  *(int *)(Motor + param_1 * 0x5c + 0x40) = -param_2;
  SetRegulationPower(param_1,-param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* RampDownToBrake @ 00010db4  (144 bytes) */

undefined4 RampDownToBrake(int param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = CheckLessThanSpecial(param_2,param_3,param_4);
  if (iVar1 != 1) {
    return 1;
  }
  uVar3 = param_3 - param_2;
  iVar1 = param_1 * 0x5c;
  Motor[iVar1 + 0x4d] = (char)uVar3;
  if ((10 < ((uVar3 & 0xff) + 5 & 0xff)) &&
     (iVar2 = CheckLessThanSpecial
                        ((int)(uVar3 * 0x1000000) >> 0x18,(int)(char)Motor[iVar1 + 0x4c],param_4),
     iVar2 == 1)) {
    Motor[iVar1 + 0x4d] = (char)param_4;
  }
  dRegulateSpeed(param_1);
  return 0;
}



/* ---------------------------------------------------------------- */
/* CalcRampDownFactor @ 00010e48  (64 bytes) */

void CalcRampDownFactor(int param_1,int param_2,uint param_3)

{
  undefined4 uVar1;
  
  if (param_3 == 0) {
    return;
  }
  uVar1 = __aeabi_uidiv(param_2 * 1000 + (param_3 >> 1),param_3);
  *(undefined4 *)(Motor + param_1 * 0x5c + 0x2c) = uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetCompareCounts @ 00010e8c  (148 bytes) */

void GetCompareCounts(int param_1,int *param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = param_1 * 0x5c;
  iVar2 = **(int **)(StepPowerSteps + param_1 * 4);
  *param_2 = iVar2;
  if (Motor[iVar3 + 0x4f] != '\x01') {
    *param_3 = iVar2;
    return;
  }
  if (*(int *)(StepPowerSteps + param_1 * 4) == iVar3 + 0x16188) {
    if (Motor[iVar3 + 0x53] != '\a') {
      cVar1 = __aeabi_idiv((int)(char)Motor[iVar3 + 0x4c],3);
      *param_3 = iVar2 + cVar1;
      return;
    }
    iVar3 = (int)(char)Motor[iVar3 + 0x4c] / 2;
  }
  else {
    iVar3 = (int)(char)Motor[iVar3 + 0x4c];
  }
  *param_3 = iVar2 + iVar3;
  return;
}



/* ---------------------------------------------------------------- */
/* GetSyncDurationCnt @ 00010f24  (104 bytes) */

void GetSyncDurationCnt(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = (uint)(byte)SyncMNos * 4;
  if (*(undefined4 **)(StepPowerSteps + iVar1) == (undefined4 *)(&TimerSteps)[(byte)SyncMNos]) {
    *param_1 = **(undefined4 **)(StepPowerSteps + iVar1);
    puVar2 = (undefined4 *)(&TimerSteps)[SyncMNos._1_1_];
  }
  else {
    *param_1 = **(undefined4 **)(TachoSteps + iVar1);
    puVar2 = *(undefined4 **)(TachoSteps + (uint)SyncMNos._1_1_ * 4);
  }
  *param_2 = *puVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* CheckforEndOfSync @ 00010f94  (160 bytes) */

void CheckforEndOfSync(void)

{
  int iVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined1 auStack_20 [4];
  int local_1c;
  
  GetSyncDurationCnt(&local_1c,auStack_20);
  uVar4 = (uint)(byte)SyncMNos;
  if (*(int *)(StepPowerSteps + uVar4 * 4) == (&TimerSteps)[uVar4]) {
    cVar2 = Motor[uVar4 * 0x5c + 0x4c];
  }
  else {
    cVar2 = (char)Motor[uVar4 * 0x5c + 0x4c] / '\x02';
  }
  iVar1 = uVar4 * 0x5c;
  iVar5 = *(int *)(Motor + iVar1 + 0x1c);
  iVar3 = CheckLessThanSpecial(local_1c + cVar2,iVar5,*(undefined4 *)(Motor + iVar1 + 0x48));
  if ((iVar3 != 1) && (iVar5 != 0)) {
    Motor[iVar1 + 0x54] = 0x12;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* IntA @ 0001103c  (404 bytes) */

undefined4 IntA(void)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  
  uVar5 = HwInvBits;
  iVar8 = *(int *)(&pOutputPortPin + Hw * 4);
  uVar7 = TachoSamples[0x200] + 1 & 0x7f;
  uVar2 = *(uint *)(TIMER64P3 + 0x14) >> 8;
  iVar1 = uVar7 * 4;
  uVar11 = *(uint *)(*(int *)(iVar8 + 0x28) + 0x10);
  uVar10 = *(uint *)(*(int *)(iVar8 + 0x34) + 0x10);
  uVar6 = *(uint *)(iVar8 + 0x2c);
  uVar9 = *(uint *)(iVar8 + 0x38);
  *(uint *)(TachoSamples + iVar1) = uVar2;
  uVar4 = SamplesPerSpeed._0_4_;
  TachoSamples[0x200] = (byte)uVar7;
  if (0x46 < (byte)(Motor[0x4c] + 0x23U)) {
    if (Motor[0x52] == '\0') {
      Motor._0_4_ = Motor._0_4_ + 1;
    }
    else {
      Motor._0_4_ = Motor._0_4_ + -1;
    }
    if (Motor[0x58] < *(byte *)(SamplesPerSpeed._0_4_ + 3)) {
      Motor[0x58] = Motor[0x58] + 1;
      return 1;
    }
    return 1;
  }
  uVar9 = (uVar5 ^ uVar10) & uVar9;
  if ((uVar6 & uVar11) == 0) {
    if (uVar9 == 0) {
      bVar3 = 0;
      if (Motor[0x52] == '\0') goto LAB_00011194;
      goto LAB_000111ac;
    }
    if (Motor[0x52] != '\x01') {
      Motor[0x58] = 0;
      goto LAB_00011174;
    }
    bVar3 = *(byte *)(SamplesPerSpeed._0_4_ + 3);
LAB_00011164:
    if (bVar3 <= Motor[0x58]) goto LAB_00011174;
    bVar3 = Motor[0x58] + 1;
  }
  else {
    if (uVar9 != 0) {
      if (Motor[0x52] == '\0') {
LAB_00011194:
        if (*(byte *)(SamplesPerSpeed._0_4_ + 3) <= Motor[0x58]) goto LAB_000111b0;
        bVar3 = Motor[0x58] + 1;
      }
      else {
        bVar3 = 0;
      }
LAB_000111ac:
      Motor[0x58] = bVar3;
LAB_000111b0:
      Motor._0_4_ = Motor._0_4_ + 1;
      Motor[0x52] = 0;
      return 1;
    }
    bVar3 = 0;
    if (Motor[0x52] == '\x01') {
      *(uint *)(TachoSamples + iVar1) = uVar2;
      bVar3 = *(byte *)(uVar4 + 3);
      goto LAB_00011164;
    }
  }
  Motor[0x58] = bVar3;
LAB_00011174:
  Motor[0x52] = 1;
  Motor._0_4_ = Motor._0_4_ + -1;
  return 1;
}



/* ---------------------------------------------------------------- */
/* IntB @ 000111d8  (436 bytes) */

undefined4 IntB(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = *(int *)(&pOutputPortPin + Hw * 4);
  uVar4 = *(uint *)(iVar3 + 0x80);
  uVar2 = *(uint *)(*(int *)(iVar3 + 0x7c) + 0x10);
  uVar1 = (HwInvBits ^ *(uint *)(*(int *)(iVar3 + 0x88) + 0x10)) & *(uint *)(iVar3 + 0x8c);
  TachoSamples[0x404] = TachoSamples[0x404] + 1 & 0x7f;
  *(uint *)(TachoSamples + (uint)TachoSamples[0x404] * 4 + 0x204) = *(uint *)(TIMER64P3 + 0x14) >> 8
  ;
  if (0x46 < (byte)(Motor[0xa8] + 0x23U)) {
    if (Motor[0xae] == '\0') {
      Motor._92_4_ = Motor._92_4_ + 1;
    }
    else {
      Motor._92_4_ = Motor._92_4_ + -1;
    }
    if (Motor[0xb4] < *(byte *)(SamplesPerSpeed._4_4_ + 3)) {
      Motor[0xb4] = Motor[0xb4] + 1;
      return 1;
    }
    return 1;
  }
  if ((uVar4 & uVar2) == 0) {
    if (uVar1 == 0) {
      if (Motor[0xae] != '\0') {
        Motor[0xb4] = 0;
        goto LAB_00011368;
      }
      goto LAB_00011350;
    }
    if (Motor[0xae] != '\x01') {
      Motor[0xb4] = 0;
      goto LAB_0001132c;
    }
  }
  else {
    if (uVar1 != 0) {
      if (Motor[0xae] != '\0') {
        Motor[0xb4] = 0;
        goto LAB_00011368;
      }
LAB_00011350:
      if (Motor[0xb4] < *(byte *)(SamplesPerSpeed._4_4_ + 3)) {
        Motor[0xb4] = Motor[0xb4] + 1;
      }
LAB_00011368:
      Motor._92_4_ = Motor._92_4_ + 1;
      Motor[0xae] = 0;
      return 1;
    }
    if (Motor[0xae] != '\x01') {
      Motor[0xb4] = 0;
      goto LAB_0001132c;
    }
  }
  if (Motor[0xb4] < *(byte *)(SamplesPerSpeed._4_4_ + 3)) {
    Motor[0xb4] = Motor[0xb4] + 1;
  }
LAB_0001132c:
  Motor[0xae] = 1;
  Motor._92_4_ = Motor._92_4_ + -1;
  return 1;
}



/* ---------------------------------------------------------------- */
/* IntC @ 00011394  (384 bytes) */

undefined4 IntC(void)

{
  uint uVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  uVar1 = HwInvBits;
  iVar5 = *(int *)(&pOutputPortPin + Hw * 4);
  uVar4 = TachoSamples[0x608] + 1 & 0x7f;
  uVar7 = *(uint *)(*(int *)(iVar5 + 0xd0) + 0x10);
  uVar8 = *(uint *)(*(int *)(iVar5 + 0xdc) + 0x10);
  uVar3 = *(uint *)(iVar5 + 0xd4);
  uVar6 = *(uint *)(iVar5 + 0xe0);
  *(uint *)(TachoSamples + uVar4 * 4 + 0x408) = *(uint *)(TIMER64P3 + 0x14) >> 8;
  TachoSamples[0x608] = (byte)uVar4;
  if (0x46 < (byte)(Motor[0x104] + 0x23U)) {
    if (Motor[0x10a] == '\0') {
      Motor._184_4_ = Motor._184_4_ + 1;
    }
    else {
      Motor._184_4_ = Motor._184_4_ + -1;
    }
    if (Motor[0x110] < *(byte *)(SamplesPerSpeed._8_4_ + 3)) {
      Motor[0x110] = Motor[0x110] + 1;
      return 1;
    }
    return 1;
  }
  uVar6 = (uVar1 ^ uVar8) & uVar6;
  if ((uVar3 & uVar7) == 0) {
    if (uVar6 == 0) {
      bVar2 = 0;
      if (Motor[0x10a] == '\0') goto LAB_000114d8;
      goto LAB_000114f0;
    }
    if (Motor[0x10a] != '\x01') {
      Motor[0x110] = 0;
      goto LAB_000114b8;
    }
LAB_0001149c:
    if (*(byte *)(SamplesPerSpeed._8_4_ + 3) <= Motor[0x110]) goto LAB_000114b8;
    bVar2 = Motor[0x110] + 1;
  }
  else {
    if (uVar6 != 0) {
      if (Motor[0x10a] == '\0') {
LAB_000114d8:
        if (*(byte *)(SamplesPerSpeed._8_4_ + 3) <= Motor[0x110]) goto LAB_000114f4;
        bVar2 = Motor[0x110] + 1;
      }
      else {
        bVar2 = 0;
      }
LAB_000114f0:
      Motor[0x110] = bVar2;
LAB_000114f4:
      Motor._184_4_ = Motor._184_4_ + 1;
      Motor[0x10a] = 0;
      return 1;
    }
    bVar2 = 0;
    if (Motor[0x10a] == '\x01') goto LAB_0001149c;
  }
  Motor[0x110] = bVar2;
LAB_000114b8:
  Motor[0x10a] = 1;
  Motor._184_4_ = Motor._184_4_ + -1;
  return 1;
}



/* ---------------------------------------------------------------- */
/* IntD @ 0001151c  (384 bytes) */

undefined4 IntD(void)

{
  uint uVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  uVar1 = HwInvBits;
  iVar5 = *(int *)(&pOutputPortPin + Hw * 4);
  uVar4 = TachoSamples[0x80c] + 1 & 0x7f;
  uVar7 = *(uint *)(*(int *)(iVar5 + 0x124) + 0x10);
  uVar8 = *(uint *)(*(int *)(iVar5 + 0x130) + 0x10);
  uVar3 = *(uint *)(iVar5 + 0x128);
  uVar6 = *(uint *)(iVar5 + 0x134);
  *(uint *)(TachoSamples + uVar4 * 4 + 0x60c) = *(uint *)(TIMER64P3 + 0x14) >> 8;
  TachoSamples[0x80c] = (byte)uVar4;
  if (0x46 < (byte)(Motor[0x160] + 0x23U)) {
    if (Motor[0x166] == '\0') {
      Motor._276_4_ = Motor._276_4_ + 1;
    }
    else {
      Motor._276_4_ = Motor._276_4_ + -1;
    }
    if (Motor[0x16c] < *(byte *)(SamplesPerSpeed._12_4_ + 3)) {
      Motor[0x16c] = Motor[0x16c] + 1;
      return 1;
    }
    return 1;
  }
  uVar6 = (uVar1 ^ uVar8) & uVar6;
  if ((uVar3 & uVar7) == 0) {
    if (uVar6 == 0) {
      bVar2 = 0;
      if (Motor[0x166] == '\0') goto LAB_00011660;
      goto LAB_00011678;
    }
    if (Motor[0x166] != '\x01') {
      Motor[0x16c] = 0;
      goto LAB_00011640;
    }
LAB_00011624:
    if (*(byte *)(SamplesPerSpeed._12_4_ + 3) <= Motor[0x16c]) goto LAB_00011640;
    bVar2 = Motor[0x16c] + 1;
  }
  else {
    if (uVar6 != 0) {
      if (Motor[0x166] == '\0') {
LAB_00011660:
        if (*(byte *)(SamplesPerSpeed._12_4_ + 3) <= Motor[0x16c]) goto LAB_0001167c;
        bVar2 = Motor[0x16c] + 1;
      }
      else {
        bVar2 = 0;
      }
LAB_00011678:
      Motor[0x16c] = bVar2;
LAB_0001167c:
      Motor._276_4_ = Motor._276_4_ + 1;
      Motor[0x166] = 0;
      return 1;
    }
    bVar2 = 0;
    if (Motor[0x166] == '\x01') goto LAB_00011624;
  }
  Motor[0x16c] = bVar2;
LAB_00011640:
  Motor[0x166] = 1;
  Motor._276_4_ = Motor._276_4_ + -1;
  return 1;
}



/* ---------------------------------------------------------------- */
/* dCalculateSpeed @ 000116a4  (564 bytes) */

undefined4 dCalculateSpeed(int param_1,undefined1 *param_2)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  uint3 uVar5;
  undefined4 uVar6;
  undefined1 uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  
  bVar2 = Motor[param_1 * 0x5c + 0x58];
  bVar3 = TachoSamples[param_1 * 0x204 + 0x200];
  uVar10 = (uint)bVar3;
  if (bVar2 != 0) {
    iVar1 = param_1 * 4;
    if ((*(int *)(TachoSamples + (param_1 * 0x81 + uVar10) * 4) -
         *(int *)(TachoSamples + (param_1 * 0x81 + (uVar10 - 1 & 0x7f)) * 4) & 0xffffffU) == 0) {
      iVar9 = *(int *)(CountsPerPulse + iVar1);
      bVar4 = **(byte **)(SamplesPerSpeed + iVar1);
      *(byte *)((int)&AVG_TACHO_COUNTS + param_1) = bVar4;
      *(uint *)(AVG_COUNTS + iVar1) = iVar9 * (uint)bVar4;
    }
    else {
      iVar9 = *(int *)(CountsPerPulse + iVar1);
      uVar5 = __aeabi_uidiv(iVar9);
      if (uVar5 < 0x51) {
        if (uVar5 < 0x3d) {
          if (uVar5 < 0x29) {
            bVar4 = **(byte **)(SamplesPerSpeed + iVar1);
          }
          else {
            bVar4 = *(byte *)(*(int *)(SamplesPerSpeed + iVar1) + 1);
          }
          uVar8 = (uint)bVar4;
        }
        else {
          uVar8 = (uint)*(byte *)(*(int *)(SamplesPerSpeed + iVar1) + 2);
        }
      }
      else {
        uVar8 = (uint)*(byte *)(*(int *)(SamplesPerSpeed + iVar1) + 3);
      }
      *(char *)((int)&AVG_TACHO_COUNTS + param_1) = (char)uVar8;
      *(uint *)(AVG_COUNTS + iVar1) = iVar9 * uVar8;
    }
  }
  uVar7 = *param_2;
  if (((byte)TachoSamples[param_1 * 0x204 + 0x201] == uVar10) ||
     ((uint)bVar2 < (uint)*(byte *)((int)&AVG_TACHO_COUNTS + param_1))) {
    iVar1 = param_1 * 4;
    uVar10 = *(uint *)(TIMER64P3 + 0x14) >> 8;
    if ((uVar10 - *(int *)(TimeOutSpeed0 + iVar1) & 0xffffff) <= *(uint *)(CountsPerPulse + iVar1))
    {
      uVar6 = 0;
      goto LAB_000118c8;
    }
    *(uint *)(TimeOutSpeed0 + iVar1) = uVar10;
    uVar7 = 0;
    Motor[param_1 * 0x5c + 0x58] = 0;
  }
  else {
    uVar8 = *(int *)(TachoSamples + (param_1 * 0x81 + uVar10) * 4) -
            *(int *)(TachoSamples +
                    (param_1 * 0x81 + (uVar10 - *(byte *)((int)&AVG_TACHO_COUNTS + param_1) & 0x7f))
                    * 4) & 0xffffff;
    bVar11 = uVar8 == 0;
    *(int *)(TimeOutSpeed0 + param_1 * 4) = *(int *)(TachoSamples + (param_1 * 0x81 + uVar10) * 4);
    if (bVar11) {
      uVar8 = 1;
    }
    TachoSamples[param_1 * 0x204 + 0x201] = bVar3;
    if (!bVar11) {
      uVar8 = __aeabi_uidiv(*(undefined4 *)(AVG_COUNTS + param_1 * 4));
      if ((int)(uVar8 * 0x10000) < 0x640001) {
        uVar8 = uVar8 & 0xffff;
      }
      else {
        uVar8 = 100;
      }
    }
    uVar7 = (undefined1)uVar8;
    if (Motor[param_1 * 0x5c + 0x52] == '\x01') {
      uVar7 = (undefined1)(uVar8 * -0x10000 >> 0x10);
      uVar6 = 1;
      goto LAB_000118c8;
    }
  }
  uVar6 = 1;
LAB_000118c8:
  *param_2 = uVar7;
  return uVar6;
}



/* ---------------------------------------------------------------- */
/* Device2Read @ 000118e0  (20 bytes) */

undefined4 Device2Read(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* StopAndFloatMotor @ 000118f4  (140 bytes) */

void StopAndFloatMotor(uint param_1)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = ~(byte)(1 << (param_1 & 0xff));
  iVar1 = param_1 * 0x5c;
  TestStatus = bVar2 & TestStatus;
  ReadyStatus = bVar2 & ReadyStatus;
  Motor[iVar1 + 0x4c] = 0;
  Motor[iVar1 + 0x54] = 0x16;
  Motor[iVar1 + 0x58] = 0;
  *(undefined4 *)(Motor + iVar1 + 0x40) = 0;
  *(undefined4 *)(Motor + iVar1 + 4) = 0;
  __memzero(TachoSamples + param_1 * 0x204,0x204);
  SetPower(param_1,*(undefined4 *)(Motor + iVar1 + 0x40));
  SetCoast(param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* FloatSyncedMotors @ 00011984  (116 bytes) */

void FloatSyncedMotors(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = (uint)SyncMNos._1_1_;
  iVar1 = (uint)(byte)SyncMNos * 0x5c;
  iVar2 = uVar3 * 0x5c;
  Motor[iVar1 + 0x57] = 1;
  Motor[iVar2 + 0x57] = 1;
  StopAndFloatMotor();
  StopAndFloatMotor(uVar3);
  SyncMNos._1_1_ = 0xff;
  MaxSyncSpeed = 0;
  SyncMNos._0_1_ = 0xff;
  Motor[iVar1 + 0x4d] = 0;
  Motor[iVar1 + 0x57] = 0;
  Motor[iVar2 + 0x4d] = 0;
  Motor[iVar2 + 0x57] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* TestAndFloatSyncedMotors @ 000119fc  (100 bytes) */

void TestAndFloatSyncedMotors(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  if ((byte)SyncMNos == 0xff) {
    return;
  }
  if (SyncMNos._1_1_ == 0xff) {
    return;
  }
  uVar1 = param_1 >> (uint)(byte)SyncMNos;
  uVar2 = param_1 >> (uint)SyncMNos._1_1_;
  if (param_2 == 1) {
    if (((uVar1 & 1) != 0) && ((uVar2 & 1) != 0)) {
      return;
    }
  }
  else if (((uVar1 | uVar2) & 1) == 0) {
    return;
  }
  FloatSyncedMotors();
  return;
}



/* ---------------------------------------------------------------- */
/* StopAndBrakeMotor @ 00011a64  (140 bytes) */

void StopAndBrakeMotor(uint param_1)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = ~(byte)(1 << (param_1 & 0xff));
  iVar1 = param_1 * 0x5c;
  TestStatus = bVar2 & TestStatus;
  ReadyStatus = bVar2 & ReadyStatus;
  Motor[iVar1 + 0x4c] = 0;
  Motor[iVar1 + 0x54] = 0x14;
  Motor[iVar1 + 0x58] = 0;
  *(undefined4 *)(Motor + iVar1 + 0x40) = 0;
  *(undefined4 *)(Motor + iVar1 + 4) = 0;
  __memzero(TachoSamples + param_1 * 0x204,0x204);
  SetPower(param_1,*(undefined4 *)(Motor + iVar1 + 0x40));
  SetBrake(param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 00011af4  (4968 bytes) */

undefined4 Device1Write(undefined4 param_1,uint param_2,uint param_3)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  undefined1 uVar9;
  short sVar10;
  uint uVar11;
  undefined1 *puVar12;
  undefined4 uVar13;
  undefined1 *puVar14;
  int iVar15;
  undefined4 *puVar16;
  uint uVar17;
  undefined4 uVar18;
  undefined1 *puVar19;
  undefined1 auStack_60 [4];
  uint local_5c;
  undefined4 local_58;
  uint local_54;
  int local_50;
  int local_4c;
  undefined4 local_48;
  undefined4 local_44;
  uint uStack_40;
  int iStack_3c;
  int iStack_38;
  undefined4 local_34;
  
  uVar11 = *(uint *)(((uint)auStack_60 & 0xffffe000) + 8);
  if (!CARRY4(param_2,param_3) && param_2 + param_3 <= uVar11) {
    uVar11 = 0;
  }
  if (uVar11 == 0) {
    __copy_from_user(&local_44);
  }
  else if (param_3 != 0) {
    __memzero(&local_44,param_3);
  }
  uVar11 = local_44 & 0xff;
  if (uVar11 == 0xa6) {
    puVar14 = Motor;
    uVar11 = 0;
    do {
      uVar17 = uVar11 & 0xff;
      uVar11 = uVar11 + 1;
      if (((int)local_44._1_1_ >> uVar17 & 1U) != 0) {
        puVar14[0x57] = 1;
        if (puVar14[0x54] == '\x14' || puVar14[0x54] == '\x16') {
          puVar14[0x54] = puVar14[0x55];
        }
        puVar14[0x57] = 0;
      }
      puVar14 = puVar14 + 0x5c;
    } while (uVar11 != 4);
    return 0;
  }
  if (uVar11 < 0xa7) {
    if (uVar11 == 0xa2) {
      TestAndFloatSyncedMotors(local_44._1_1_,0);
      uVar11 = 0;
      puVar14 = Motor;
      iVar15 = 0;
      do {
        iVar4 = pMotor;
        uVar17 = uVar11 & 0xff;
        uVar11 = uVar11 + 1;
        if (((int)local_44._1_1_ >> uVar17 & 1U) != 0) {
          *(undefined4 *)(puVar14 + 4) = 0;
          *(undefined4 *)(iVar4 + iVar15) = 0;
          puVar14[0x57] = 0;
          *(undefined4 *)(puVar14 + 0xc) = 0;
        }
        puVar14 = puVar14 + 0x5c;
        iVar15 = iVar15 + 0xc;
      } while (uVar11 != 4);
      return 0;
    }
    if (0xa2 < uVar11) {
      if (uVar11 == 0xa4) {
        TestAndFloatSyncedMotors(local_44._1_1_,0);
        CheckSpeedPowerLimits((int)&local_44 + 2);
        puVar14 = Motor;
        uVar11 = 0;
        do {
          uVar17 = uVar11 & 0xff;
          uVar11 = uVar11 + 1;
          if (((int)local_44._1_1_ >> uVar17 & 1U) != 0) {
            puVar14[0x57] = 1;
            if (puVar14[0x54] == '\x14' || puVar14[0x54] == '\x16') {
              puVar14[0x55] = 0;
            }
            *(int *)(puVar14 + 0x44) = (int)local_44._2_1_ * (int)(char)puVar14[0x51] * 100;
            puVar14[0x57] = 0;
          }
          puVar14 = puVar14 + 0x5c;
        } while (uVar11 != 4);
        return 0;
      }
      if (0xa4 < uVar11) {
        TestAndFloatSyncedMotors(local_44._1_1_,0);
        CheckSpeedPowerLimits((int)&local_44 + 2);
        puVar14 = Motor;
        uVar11 = 0;
        do {
          uVar17 = uVar11 & 0xff;
          uVar11 = uVar11 + 1;
          if (((int)local_44._1_1_ >> uVar17 & 1U) != 0) {
            puVar14[0x4d] = puVar14[0x51] * local_44._2_1_;
            puVar14[0x57] = 1;
            if (puVar14[0x54] == '\x14' || puVar14[0x54] == '\x16') {
              puVar14[0x55] = 1;
            }
            puVar14[0x57] = 0;
          }
          puVar14 = puVar14 + 0x5c;
        } while (uVar11 != 4);
        return 0;
      }
      TestAndFloatSyncedMotors(local_44._1_1_,0);
      puVar14 = Motor;
      uVar11 = 0;
      do {
        if (((int)local_44._1_1_ >> (uVar11 & 0xff) & 1U) != 0) {
          puVar14[0x57] = 1;
          if (local_44._2_1_ == '\0') {
            StopAndFloatMotor(uVar11 & 0xff);
          }
          else {
            StopAndBrakeMotor(uVar11 & 0xff);
          }
          puVar14[0x57] = 0;
        }
        uVar11 = uVar11 + 1;
        puVar14 = puVar14 + 0x5c;
      } while (uVar11 != 4);
      return 0;
    }
    if (uVar11 != 3) {
      if (uVar11 == 0xa1) {
        puVar14 = Motor;
        uVar11 = 0;
        puVar16 = &local_44;
        puVar19 = TachoSamples;
        iVar4 = 0;
        iVar15 = 0;
        do {
          if ((int)*(char *)((int)puVar16 + 1) != (uint)(byte)puVar14[0x53]) {
            bVar2 = *(byte *)((int)puVar16 + 1);
            puVar14[0x57] = 1;
            if (bVar2 - 7 < 2) {
              puVar14[0x58] = 0;
              __memzero(puVar19,0x204);
              cVar1 = *(char *)((int)puVar16 + 1);
              puVar14[0x53] = *(undefined1 *)((int)puVar16 + 1);
              if (cVar1 == '\b') {
                *(undefined4 **)(SamplesPerSpeed + iVar15) = &SamplesMediumMotor;
                puVar12 = &DAT_00001fa4;
              }
              else {
                *(undefined4 **)(SamplesPerSpeed + iVar15) = &SamplesLargeMotor;
                puVar12 = (undefined1 *)0x3200;
              }
              *(undefined1 **)(CountsPerPulse + iVar15) = puVar12;
              pbVar3 = *(byte **)(SamplesPerSpeed + iVar15);
              iVar6 = *(int *)(CountsPerPulse + iVar15);
              *(byte *)((int)&AVG_TACHO_COUNTS + uVar11) = *pbVar3;
              *(uint *)(AVG_COUNTS + iVar15) = iVar6 * (uint)*pbVar3;
            }
            else {
              puVar14[0x54] = 0x16;
              SetCoast(uVar11 & 0xff);
            }
            iVar6 = pMotor;
            puVar14[0x53] = *(undefined1 *)((int)puVar16 + 1);
            *(undefined4 *)(puVar14 + 4) = 0;
            *(undefined4 *)(iVar6 + iVar4) = 0;
            iVar6 = pMotor;
            *(undefined4 *)(puVar14 + 0xc) = 0;
            *(undefined4 *)(iVar6 + iVar4 + 8) = 0;
            puVar14[0x57] = 0;
            *(undefined4 *)(puVar14 + 8) = 0;
          }
          uVar11 = uVar11 + 1;
          puVar16 = (undefined4 *)((int)puVar16 + 1);
          puVar14 = puVar14 + 0x5c;
          iVar4 = iVar4 + 0xc;
          iVar15 = iVar15 + 4;
          puVar19 = puVar19 + 0x204;
        } while (uVar11 != 4);
        return 0;
      }
      if (uVar11 != 2) {
        return 0;
      }
      puVar14 = Motor;
      uVar11 = 0;
      iVar15 = 0x18;
      do {
        bVar2 = ~(byte)(1 << (uVar11 & 0xff));
        puVar14[0x57] = 1;
        TestStatus = bVar2 & TestStatus;
        ReadyStatus = bVar2 & ReadyStatus;
        *(undefined4 *)(puVar14 + 0x40) = 0;
        puVar14[0x4c] = 0;
        MaxSyncSpeed = '\0';
        puVar14[0x4d] = 0;
        if (puVar14[0x54] == '\x16') {
          iVar6 = *(int *)(&pOutputPortPin + Hw * 4) + iVar15 + -0xc;
          iVar4 = *(int *)(&pOutputPortPin + Hw * 4) + iVar15;
          if (((*(uint *)(iVar6 + 8) & *(uint *)(*(int *)(iVar6 + 4) + 0x10)) != 0) &&
             ((*(uint *)(iVar4 + 8) & *(uint *)(*(int *)(iVar4 + 4) + 0x10)) != 0))
          goto LAB_00011cac;
LAB_00011cd0:
          puVar14[0x54] = 0x16;
          puVar14[0x55] = 0;
          SetCoast(uVar11 & 0xff);
        }
        else {
          if (puVar14[0x54] != '\x14') goto LAB_00011cd0;
LAB_00011cac:
          *(undefined1 *)((int)&PrgStopTimer + uVar11) = 0x32;
          puVar14[0x54] = 0x15;
          puVar14[0x55] = 0;
          SetBrake(uVar11 & 0xff);
        }
        uVar11 = uVar11 + 1;
        puVar14[0x57] = 0;
        iVar15 = iVar15 + 0x54;
        puVar14 = puVar14 + 0x5c;
      } while (uVar11 != 4);
    }
    Motor[0x51] = 1;
    Motor[0xad] = 1;
    Motor[0x109] = 1;
    Motor[0x165] = 1;
    SyncMNos._0_1_ = 0xff;
    SyncMNos._1_1_ = 0xff;
    return 0;
  }
  if (uVar11 == 0xae) {
    local_58 = local_44;
    local_54 = uStack_40;
    local_50 = iStack_3c;
    local_4c = iStack_38;
    local_48 = local_34;
    TestAndFloatSyncedMotors(local_44._1_1_,0);
    CheckSpeedPowerLimits((int)&local_58 + 2);
    if (local_58._2_1_ < '\0') {
      if ((((int)local_54 < 1) && (local_50 < 1)) && (local_4c < 1)) goto LAB_000125b4;
    }
    else if ((local_58._2_1_ == '\0') ||
            (((-1 < (int)local_54 && (-1 < local_50)) && (-1 < local_4c)))) goto LAB_000125b4;
    local_54 = -local_54;
    local_50 = -local_50;
    local_4c = -local_4c;
LAB_000125b4:
    uVar11 = 0;
    puVar14 = Motor;
    iVar15 = 0;
    do {
      uVar17 = uVar11 & 0xff;
      if (((int)local_58._1_1_ >> (uVar11 & 0xff) & 1U) != 0) {
        puVar14[0x57] = 1;
        bVar2 = (byte)(1 << (uVar11 & 0xff));
        TestStatus = bVar2 | TestStatus;
        ReadyStatus = bVar2 | ReadyStatus;
        *(undefined4 *)(StepPowerSteps + iVar15) = *(undefined4 *)(TachoSteps + iVar15);
        iVar6 = (int)(char)puVar14[0x51];
        iVar4 = local_58._2_1_ * iVar6;
        *(int *)(puVar14 + 0x1c) = iVar6 * local_50;
        if (iVar4 < 0) {
          *(undefined4 *)(puVar14 + 0x48) = 0xffffffff;
        }
        *(int *)(puVar14 + 0x44) = iVar4;
        if (iVar4 >= 0) {
          *(undefined4 *)(puVar14 + 0x48) = 1;
        }
        *(uint *)(puVar14 + 0x18) = local_54 * iVar6;
        *(int *)(puVar14 + 0x20) = local_4c * iVar6;
        puVar14[0x4e] = (undefined1)local_48;
        *(uint *)(TimeOutSpeed0 + iVar15) = *(uint *)(TIMER64P3 + 0x14) >> 8;
        iVar4 = StepSpeedCheckTachoCntUp(uVar17);
        if ((iVar4 == 0) && (iVar4 = StepSpeedCheckTachoCntConst(uVar17,0), iVar4 == 0)) {
          StepSpeedCheckTachoCntDown(uVar17);
        }
        puVar14[0x4d] = (char)*(undefined4 *)(puVar14 + 0x44);
        puVar14[0x57] = 0;
      }
      uVar11 = uVar11 + 1;
      puVar14 = puVar14 + 0x5c;
      iVar15 = iVar15 + 4;
    } while (uVar11 != 4);
    return 0;
  }
  if (uVar11 < 0xaf) {
    if (uVar11 != 0xac) {
      if (uVar11 < 0xad) {
        if (uVar11 != 0xa7) {
          return 0;
        }
        TestAndFloatSyncedMotors(local_44._1_1_,0);
        puVar14 = Motor;
        uVar11 = 0;
        do {
          if (((int)local_44._1_1_ >> (uVar11 & 0xff) & 1U) != 0) {
            cVar1 = puVar14[0x51];
            puVar14[0x57] = 1;
            if (local_44._2_1_ == '\0') {
              iVar15 = -*(int *)(puVar14 + 0x44);
              *(int *)(puVar14 + 0x44) = iVar15;
              if (cVar1 == '\x01') {
                iVar15 = -1;
              }
              puVar14[0x4d] = -puVar14[0x4d];
              if (cVar1 == '\x01') {
                puVar14[0x51] = (char)iVar15;
              }
              else {
                puVar14[0x51] = 1;
              }
            }
            else if (cVar1 != local_44._2_1_) {
              *(int *)(puVar14 + 0x44) = -*(int *)(puVar14 + 0x44);
              puVar14[0x4d] = -puVar14[0x4d];
              puVar14[0x51] = local_44._2_1_;
            }
            SetPower(uVar11 & 0xff,*(undefined4 *)(puVar14 + 0x44));
            puVar14[0x57] = 0;
          }
          uVar11 = uVar11 + 1;
          puVar14 = puVar14 + 0x5c;
        } while (uVar11 != 4);
        return 0;
      }
      local_58 = local_44;
      local_54 = uStack_40;
      local_50 = iStack_3c;
      local_4c = iStack_38;
      local_48 = local_34;
      TestAndFloatSyncedMotors(local_44._1_1_,0);
      if (local_58._2_1_ < '\0') {
        if ((((int)local_54 < 1) && (local_50 < 1)) && (local_4c < 1)) goto LAB_000123a4;
      }
      else if ((local_58._2_1_ == '\0') ||
              (((-1 < (int)local_54 && (-1 < local_50)) && (-1 < local_4c)))) goto LAB_000123a4;
      local_54 = -local_54;
      local_50 = -local_50;
      local_4c = -local_4c;
LAB_000123a4:
      if ((((int)local_54 < 1) && (local_50 < 1)) && (local_4c < 1)) {
        iVar15 = -2;
      }
      else {
        iVar15 = 2;
      }
      uVar11 = 0;
      puVar14 = Motor;
      iVar4 = 0;
      do {
        uVar17 = uVar11 & 0xff;
        if (((int)local_58._1_1_ >> (uVar11 & 0xff) & 1U) != 0) {
          puVar14[0x57] = 1;
          bVar2 = (byte)(1 << (uVar11 & 0xff));
          *(undefined4 *)(StepPowerSteps + iVar4) = *(undefined4 *)((int)&TimerSteps + iVar4);
          *(int *)(puVar14 + 0x10) = iVar15 * (char)puVar14[0x51];
          **(undefined4 **)(StepPowerSteps + iVar4) = 0;
          ReadyStatus = bVar2 | ReadyStatus;
          TestStatus = bVar2 | TestStatus;
          iVar7 = (int)(char)puVar14[0x51];
          iVar6 = iVar7 * local_58._2_1_ * 100;
          *(int *)(puVar14 + 0x1c) = iVar7 * local_50;
          if (iVar6 < 0) {
            *(undefined4 *)(puVar14 + 0x48) = 0xffffffff;
          }
          *(int *)(puVar14 + 0x44) = iVar6;
          if (iVar6 >= 0) {
            *(undefined4 *)(puVar14 + 0x48) = 1;
          }
          *(uint *)(puVar14 + 0x18) = local_54 * iVar7;
          *(int *)(puVar14 + 0x20) = local_4c * iVar7;
          puVar14[0x4e] = (undefined1)local_48;
          *(uint *)(TimeOutSpeed0 + iVar4) = *(uint *)(TIMER64P3 + 0x14) >> 8;
          iVar6 = StepPowerCheckTachoCntUp(uVar17);
          if ((iVar6 == 0) && (iVar6 = StepPowerCheckTachoCntConst(uVar17,0), iVar6 == 0)) {
            StepPowerCheckTachoCntDown(uVar17);
          }
          puVar14[0x57] = 0;
        }
        uVar11 = uVar11 + 1;
        puVar14 = puVar14 + 0x5c;
        iVar4 = iVar4 + 4;
      } while (uVar11 != 4);
      return 0;
    }
    local_58 = local_44;
    local_54 = uStack_40;
    local_50 = iStack_3c;
    local_4c = iStack_38;
    local_48 = local_34;
    TestAndFloatSyncedMotors(local_44._1_1_,0);
    CheckSpeedPowerLimits((int)&local_58 + 2);
    if (local_58._2_1_ < '\0') {
      if ((((int)local_54 < 1) && (local_50 < 1)) && (local_4c < 1)) goto LAB_000121e4;
    }
    else if ((local_58._2_1_ == '\0') ||
            (((-1 < (int)local_54 && (-1 < local_50)) && (-1 < local_4c)))) goto LAB_000121e4;
    local_54 = -local_54;
    local_50 = -local_50;
    local_4c = -local_4c;
LAB_000121e4:
    uVar11 = 0;
    puVar14 = Motor;
    iVar15 = 0;
    do {
      uVar17 = uVar11 & 0xff;
      if (((int)local_58._1_1_ >> (uVar11 & 0xff) & 1U) != 0) {
        puVar14[0x57] = 1;
        bVar2 = (byte)(1 << (uVar11 & 0xff));
        TestStatus = bVar2 | TestStatus;
        ReadyStatus = bVar2 | ReadyStatus;
        *(undefined4 *)(StepPowerSteps + iVar15) = *(undefined4 *)(TachoSteps + iVar15);
        iVar6 = (int)(char)puVar14[0x51];
        iVar4 = iVar6 * local_58._2_1_ * 100;
        *(int *)(puVar14 + 0x1c) = iVar6 * local_50;
        if (iVar4 < 0) {
          *(undefined4 *)(puVar14 + 0x48) = 0xffffffff;
        }
        *(int *)(puVar14 + 0x44) = iVar4;
        if (iVar4 >= 0) {
          *(undefined4 *)(puVar14 + 0x48) = 1;
        }
        *(uint *)(puVar14 + 0x18) = local_54 * iVar6;
        *(int *)(puVar14 + 0x20) = local_4c * iVar6;
        puVar14[0x4e] = (undefined1)local_48;
        *(uint *)(TimeOutSpeed0 + iVar15) = *(uint *)(TIMER64P3 + 0x14) >> 8;
        iVar4 = StepPowerCheckTachoCntUp(uVar17);
        if ((iVar4 == 0) && (iVar4 = StepPowerCheckTachoCntConst(uVar17,0), iVar4 == 0)) {
          StepPowerCheckTachoCntDown(uVar17);
        }
        puVar14[0x57] = 0;
      }
      uVar11 = uVar11 + 1;
      puVar14 = puVar14 + 0x5c;
      iVar15 = iVar15 + 4;
    } while (uVar11 != 4);
    return 0;
  }
  if (uVar11 != 0xb0) {
    if (uVar11 < 0xb0) {
      local_58 = local_44;
      local_54 = uStack_40;
      local_50 = iStack_3c;
      local_4c = iStack_38;
      local_48 = local_34;
      TestAndFloatSyncedMotors(local_44._1_1_,0);
      CheckSpeedPowerLimits((int)&local_58 + 2);
      if (local_58._2_1_ < '\0') {
        if ((((int)local_54 < 1) && (local_50 < 1)) && (local_4c < 1)) goto LAB_00012780;
      }
      else if ((local_58._2_1_ == '\0') ||
              (((-1 < (int)local_54 && (-1 < local_50)) && (-1 < local_4c)))) goto LAB_00012780;
      local_54 = -local_54;
      local_50 = -local_50;
      local_4c = -local_4c;
LAB_00012780:
      if ((((int)local_54 < 1) && (local_50 < 1)) && (local_4c < 1)) {
        iVar15 = -2;
      }
      else {
        iVar15 = 2;
      }
      uVar11 = 0;
      puVar14 = Motor;
      iVar4 = 0;
      do {
        uVar17 = uVar11 & 0xff;
        if (((int)local_58._1_1_ >> (uVar11 & 0xff) & 1U) != 0) {
          puVar14[0x57] = 1;
          bVar2 = (byte)(1 << (uVar11 & 0xff));
          *(undefined4 *)(StepPowerSteps + iVar4) = *(undefined4 *)((int)&TimerSteps + iVar4);
          *(int *)(puVar14 + 0x10) = iVar15 * (char)puVar14[0x51];
          **(undefined4 **)(StepPowerSteps + iVar4) = 0;
          ReadyStatus = bVar2 | ReadyStatus;
          TestStatus = bVar2 | TestStatus;
          iVar7 = (int)(char)puVar14[0x51];
          iVar6 = local_58._2_1_ * iVar7;
          *(int *)(puVar14 + 0x1c) = iVar7 * local_50;
          if (iVar6 < 0) {
            *(undefined4 *)(puVar14 + 0x48) = 0xffffffff;
          }
          *(int *)(puVar14 + 0x44) = iVar6;
          if (iVar6 >= 0) {
            *(undefined4 *)(puVar14 + 0x48) = 1;
          }
          *(uint *)(puVar14 + 0x18) = local_54 * iVar7;
          *(int *)(puVar14 + 0x20) = local_4c * iVar7;
          puVar14[0x4e] = (undefined1)local_48;
          *(uint *)(TimeOutSpeed0 + iVar4) = *(uint *)(TIMER64P3 + 0x14) >> 8;
          iVar6 = StepSpeedCheckTachoCntUp(uVar17);
          if ((iVar6 == 0) && (iVar6 = StepSpeedCheckTachoCntConst(uVar17,0), iVar6 == 0)) {
            StepSpeedCheckTachoCntDown(uVar17);
          }
          puVar14[0x4d] = (char)*(undefined4 *)(puVar14 + 0x44);
          puVar14[0x57] = 0;
        }
        uVar11 = uVar11 + 1;
        puVar14 = puVar14 + 0x5c;
        iVar4 = iVar4 + 4;
      } while (uVar11 != 4);
      return 0;
    }
    if (uVar11 != 0xb1) {
      if (uVar11 != 0xb2) {
        return 0;
      }
      uVar11 = 0;
      puVar14 = Motor;
      iVar15 = 0;
      do {
        uVar17 = uVar11 & 0xff;
        uVar11 = uVar11 + 1;
        if (((int)local_44._1_1_ >> uVar17 & 1U) != 0) {
          *(undefined4 *)(pMotor + iVar15 + 8) = 0;
          puVar14[0x57] = 0;
          *(undefined4 *)(puVar14 + 8) = 0;
        }
        puVar14 = puVar14 + 0x5c;
        iVar15 = iVar15 + 0xc;
      } while (uVar11 != 4);
      return 0;
    }
    local_58 = local_44;
    local_54 = uStack_40;
    local_50 = iStack_3c;
    local_4c = iStack_38;
    TestAndFloatSyncedMotors(local_44._1_1_,1);
    CheckSpeedPowerLimits((int)&local_58 + 2);
    if (local_58._2_1_ < '\0') {
      if (0 < local_50) goto LAB_00012c00;
    }
    else if ((local_58._2_1_ != '\0') && (local_50 < 0)) {
LAB_00012c00:
      local_50 = -local_50;
    }
    uVar11 = 0;
    puVar14 = Motor;
    if (local_50 < 1) {
      uVar18 = 0xfffffffe;
    }
    else {
      uVar18 = 2;
    }
    uVar17 = 0;
    iVar15 = 0;
    do {
      iVar4 = local_50;
      if (((int)local_58._1_1_ >> (uVar17 & 0xff) & 1U) != 0) {
        puVar14[0x57] = 1;
        puVar16 = *(undefined4 **)((int)&TimerSteps + iVar15);
        bVar2 = (byte)(1 << (uVar17 & 0xff));
        *(undefined4 **)(StepPowerSteps + iVar15) = puVar16;
        TestStatus = bVar2 | TestStatus;
        ReadyStatus = bVar2 | ReadyStatus;
        *(undefined4 *)(puVar14 + 0x10) = uVar18;
        *puVar16 = 0;
        uVar8 = local_54 & 0xffff;
        puVar14[0x4e] = (undefined1)local_4c;
        if (uVar8 == 0) {
          iVar6 = (int)local_58._2_1_;
          *(int *)(puVar14 + 0x44) = iVar6;
          *(undefined2 *)(puVar14 + 0x5a) = 100;
          *(int *)(puVar14 + 0x1c) = local_50;
          iVar4 = TIMER64P3;
          *(char *)((int)&SyncMNos + uVar11) = (char)uVar17;
          puVar19 = TimeOutSpeed0;
          *(uint *)(TimeOutSpeed0 + iVar15) = *(uint *)(iVar4 + 0x14) >> 8;
          if (iVar6 < 0) {
            puVar19 = (undefined1 *)0xffffffff;
          }
          MaxSyncSpeed = local_58._2_1_;
          if (iVar6 < 0) {
            *(undefined1 **)(puVar14 + 0x48) = puVar19;
          }
          else {
            *(undefined4 *)(puVar14 + 0x48) = 1;
          }
          if (uVar11 == 0) {
            puVar14[0x54] = 0xe;
          }
          else {
            puVar14[0x54] = 0x11;
            *(undefined4 *)(puVar14 + 0x48) = 1;
          }
        }
        else {
          uVar5 = uVar11;
          if (uVar8 == 0 || (int)(local_54 * 0x10000) < 0) {
            uVar5 = 1 - uVar11 & 0xff;
          }
          if (uVar5 == 0) {
            if (local_58._2_1_ < '\x01') {
              uVar13 = 0xffffffff;
            }
            else {
              uVar13 = 1;
            }
            *(undefined4 *)(puVar14 + 0x48) = uVar13;
            *(short *)(puVar14 + 0x5a) = (short)local_54;
          }
          else {
            if ((uVar8 + 99) * 0x10000 < 0xc60001) {
              *(undefined4 *)(puVar14 + 0x48) = 1;
              if ((local_54 & 0xffff) == 0 || (int)(local_54 * 0x10000) < 0) {
                sVar10 = -100 - (short)local_54;
              }
              else {
                sVar10 = 100 - (short)local_54;
              }
            }
            else {
              *(undefined4 *)(puVar14 + 0x48) = 0xffffffff;
              if ((int)(local_54 * 0x10000) < -0x630000) {
                sVar10 = (short)local_54 + 100;
              }
              else {
                sVar10 = (short)local_54 + -100;
              }
            }
            *(short *)(puVar14 + 0x5a) = sVar10;
          }
          *(char *)((int)&SyncMNos + uVar5) = (char)uVar17;
          if ((short)local_54 < 0) {
            *(short *)(puVar14 + 0x5a) = -*(short *)(puVar14 + 0x5a);
          }
          if (uVar5 == 0) {
            *(int *)(puVar14 + 0x44) = (int)local_58._2_1_;
            *(int *)(puVar14 + 0x1c) = local_50;
            MaxSyncSpeed = local_58._2_1_;
            uVar9 = 0x10;
          }
          else {
            iVar6 = *(int *)(puVar14 + 0x48);
            uVar13 = __aeabi_idiv((int)local_58._2_1_ * (int)*(short *)(puVar14 + 0x5a),iVar6 * 100)
            ;
            *(undefined4 *)(puVar14 + 0x44) = uVar13;
            *(int *)(puVar14 + 0x10) = iVar6 * *(int *)(puVar14 + 0x10);
            *(int *)(puVar14 + 0x1c) = iVar4 * iVar6;
            uVar9 = 0x11;
          }
          puVar14[0x54] = uVar9;
          *(uint *)(TimeOutSpeed0 + iVar15) = *(uint *)(TIMER64P3 + 0x14) >> 8;
        }
        uVar11 = uVar11 + 1 & 0xff;
      }
      uVar17 = uVar17 + 1;
      puVar14 = puVar14 + 0x5c;
      iVar15 = iVar15 + 4;
    } while (uVar17 != 4);
    goto LAB_00012e4c;
  }
  local_58 = local_44;
  local_54 = uStack_40;
  local_50 = iStack_3c;
  local_4c = iStack_38;
  TestAndFloatSyncedMotors(local_44._1_1_,1);
  CheckSpeedPowerLimits((int)&local_58 + 2);
  if (local_58._2_1_ < '\0') {
    if (0 < local_50) goto LAB_00012930;
  }
  else if ((local_58._2_1_ != '\0') && (local_50 < 0)) {
LAB_00012930:
    local_50 = -local_50;
  }
  uVar11 = 0;
  puVar14 = Motor;
  local_5c = 0;
  iVar15 = 0;
  do {
    iVar4 = local_50;
    if (((int)local_58._1_1_ >> (local_5c & 0xff) & 1U) != 0) {
      puVar14[0x57] = 1;
      bVar2 = (byte)(1 << (local_5c & 0xff));
      TestStatus = bVar2 | TestStatus;
      ReadyStatus = bVar2 | ReadyStatus;
      *(undefined4 *)(StepPowerSteps + iVar15) = *(undefined4 *)(TachoSteps + iVar15);
      puVar14[0x4e] = (undefined1)local_4c;
      if (local_50 == 0) {
        **(undefined4 **)(StepPowerSteps + iVar15) = 0;
      }
      uVar17 = local_54 & 0xffff;
      if (uVar17 == 0) {
        *(int *)(puVar14 + 0x1c) = local_50;
        *(int *)(puVar14 + 0x44) = (int)local_58._2_1_;
        *(undefined2 *)(puVar14 + 0x5a) = 100;
        iVar4 = TIMER64P3;
        *(char *)((int)&SyncMNos + uVar11) = (char)local_5c;
        *(uint *)(TimeOutSpeed0 + iVar15) = *(uint *)(iVar4 + 0x14) >> 8;
        if (local_58._2_1_ < 0) {
          uVar18 = 0xffffffff;
        }
        else {
          uVar18 = 1;
        }
        MaxSyncSpeed = local_58._2_1_;
        *(undefined4 *)(puVar14 + 0x48) = uVar18;
        if (uVar11 == 0) {
          puVar14[0x54] = 0xe;
        }
        else {
          puVar14[0x54] = 0x11;
          *(undefined4 *)(puVar14 + 0x48) = 1;
        }
      }
      else {
        uVar8 = uVar11;
        if (uVar17 == 0 || (int)(local_54 * 0x10000) < 0) {
          uVar8 = 1 - uVar11 & 0xff;
        }
        if (uVar8 == 0) {
          if (local_58._2_1_ < '\x01') {
            uVar18 = 0xffffffff;
          }
          else {
            uVar18 = 1;
          }
          *(undefined4 *)(puVar14 + 0x48) = uVar18;
          sVar10 = (short)local_54;
        }
        else if ((uVar17 + 99) * 0x10000 < 0xc60001) {
          *(undefined4 *)(puVar14 + 0x48) = 1;
          if ((local_54 & 0xffff) == 0 || (int)(local_54 * 0x10000) < 0) {
            sVar10 = -100 - (short)local_54;
          }
          else {
            sVar10 = 100 - (short)local_54;
          }
        }
        else {
          *(undefined4 *)(puVar14 + 0x48) = 0xffffffff;
          if ((int)(local_54 * 0x10000) < -0x630000) {
            sVar10 = (short)local_54 + 100;
          }
          else {
            sVar10 = (short)local_54 + -100;
          }
        }
        *(short *)(puVar14 + 0x5a) = sVar10;
        *(char *)((int)&SyncMNos + uVar8) = (char)local_5c;
        if ((short)local_54 < 0) {
          *(short *)(puVar14 + 0x5a) = -*(short *)(puVar14 + 0x5a);
        }
        if (uVar8 == 0) {
          *(int *)(puVar14 + 0x44) = (int)local_58._2_1_;
          *(int *)(puVar14 + 0x1c) = local_50;
          MaxSyncSpeed = local_58._2_1_;
          uVar9 = 0x10;
        }
        else {
          sVar10 = *(short *)(puVar14 + 0x5a);
          iVar6 = *(int *)(puVar14 + 0x48);
          uVar18 = __aeabi_idiv((int)local_58._2_1_ * (int)sVar10,iVar6 * 100);
          *(undefined4 *)(puVar14 + 0x44) = uVar18;
          iVar4 = __aeabi_idiv(iVar4 * sVar10,100);
          *(int *)(puVar14 + 0x1c) = iVar6 * iVar4;
          uVar9 = 0x11;
        }
        puVar14[0x54] = uVar9;
        *(uint *)(TimeOutSpeed0 + iVar15) = *(uint *)(TIMER64P3 + 0x14) >> 8;
      }
      uVar11 = uVar11 + 1 & 0xff;
    }
    puVar14 = puVar14 + 0x5c;
    local_5c = local_5c + 1;
    iVar15 = iVar15 + 4;
  } while (local_5c != 4);
LAB_00012e4c:
  Motor[(uint)(byte)SyncMNos * 0x5c + 0x57] = 0;
  Motor[(uint)SyncMNos._1_1_ * 0x5c + 0x57] = 0;
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device2Write @ 00012e84  (128 bytes) */

undefined4 Device2Write(undefined4 param_1,uint param_2,uint param_3)

{
  uint uVar1;
  undefined1 auStack_28 [4];
  byte local_24 [20];
  
  uVar1 = *(uint *)(((uint)auStack_28 & 0xffffe000) + 8);
  if (!CARRY4(param_2,param_3) && param_2 + param_3 <= uVar1) {
    uVar1 = 0;
  }
  if (uVar1 == 0) {
    __copy_from_user(local_24);
  }
  else if (param_3 != 0) {
    __memzero(local_24,param_3);
  }
  TestStatus = TestStatus | local_24[0];
  ReadyStatus = ReadyStatus | local_24[0];
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 00012f08  (80 bytes) */

int Device1Read(undefined4 param_1,char *param_2,size_t param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = snprintf(param_2,param_3,"%01u ",(uint)ReadyStatus);
  iVar2 = snprintf(param_2 + iVar1,param_3 - iVar1,"%01u ",(uint)TestStatus);
  return iVar2 + iVar1;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 00012f60  (352 bytes) */

void cleanup_module(void)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  
  *(undefined2 *)(eCAP0 + 0x2a) = 0;
  *(undefined2 *)(eCAP1 + 0x2a) = 0;
  *(undefined4 *)(TIMER64P3 + 0x24) = 0;
  *eHRPWM1 = 0;
  eHRPWM1[7] = 0;
  *eHRPWM1 = 0x2033;
  uVar2 = __gpio_to_irq(*(undefined4 *)(*(int *)(&pOutputPortPin + Hw * 4) + 0x24));
  free_irq(uVar2,0);
  uVar2 = __gpio_to_irq(*(undefined4 *)(*(int *)(&pOutputPortPin + Hw * 4) + 0x78));
  free_irq(uVar2,0);
  uVar2 = __gpio_to_irq(*(undefined4 *)(*(int *)(&pOutputPortPin + Hw * 4) + 0xcc));
  free_irq(uVar2,0);
  uVar2 = __gpio_to_irq(*(undefined4 *)(*(int *)(&pOutputPortPin + Hw * 4) + 0x120));
  free_irq(uVar2,0);
  hrtimer_cancel(Device1Timer);
  misc_deregister(Device1);
  davinci_iounmap(SYSCFG0);
  davinci_iounmap(SYSCFG1);
  davinci_iounmap(GPIO);
  davinci_iounmap(eCAP0);
  davinci_iounmap(eCAP1);
  davinci_iounmap(TIMER64P3);
  davinci_iounmap(eHRPWM1);
  davinci_iounmap(PLLC1);
  davinci_iounmap(PSC1);
  uVar1 = (uint)pMotor;
  pMotor = MotorData;
  iVar3 = (uVar1 >> 0xc) - 0xc0000;
  *(uint *)(mem_map + iVar3 * 0x20) = *(uint *)(mem_map + iVar3 * 0x20) & 0xfffffbff;
  kfree(kmalloc_ptr);
  misc_deregister(Device2);
  davinci_iounmap(GpioBase);
  return;
}



/* ---------------------------------------------------------------- */
/* Device2Mmap @ 000130d0  (80 bytes) */

undefined4 Device2Mmap(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = remap_pfn_range(param_2,*(int *)(param_2 + 4),pMotor >> 0xc,
                          *(int *)(param_2 + 8) - *(int *)(param_2 + 4),pgprot_user | 0x180);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = 0xfffffff5;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* SetGpio @ 00013128  (164 bytes) */

void SetGpio(uint param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = da8xx_syscfg0_base;
  if (-1 < (int)param_1) {
    iVar4 = 0;
    while( true ) {
      if (*(uint *)(MuxRegMap + iVar4 * 0x10) == 0xffffffff) break;
      if (*(uint *)(MuxRegMap + iVar4 * 0x10) == param_1) {
        iVar2 = (uint)*(ushort *)(MuxRegMap + iVar4 * 0x10 + 4) * 4 + 0x120;
        uVar3 = *(uint *)(da8xx_syscfg0_base + iVar2) & *(uint *)(MuxRegMap + iVar4 * 0x10 + 8);
        *(uint *)(da8xx_syscfg0_base + iVar2) = uVar3;
        *(uint *)(iVar1 + iVar2) = uVar3 | *(uint *)(MuxRegMap + iVar4 * 0x10 + 0xc);
        return;
      }
      iVar4 = iVar4 + 1;
    }
    printk("    GP%d_%-2d Not found (Const no. %d, Tmp = %d)\n",(int)param_1 >> 4,param_1 & 0xf,
           param_1,iVar4);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* InitGpio @ 000131d8  (224 bytes) */

void InitGpio(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  do {
    iVar4 = 0;
    iVar2 = iVar3;
    do {
      iVar4 = iVar4 + 1;
      iVar1 = *(int *)(*(int *)(&pOutputPortPin + Hw * 4) + iVar2);
      if (-1 < iVar1) {
        *(int *)(*(int *)(&pOutputPortPin + Hw * 4) + iVar2 + 4) =
             GpioBase + (iVar1 >> 5) * 0x28 + 0x10;
        *(int *)(*(int *)(&pOutputPortPin + Hw * 4) + iVar2 + 8) =
             1 << (*(uint *)(*(int *)(&pOutputPortPin + Hw * 4) + iVar2) & 0x1f);
        SetGpio(*(undefined4 *)(*(int *)(&pOutputPortPin + Hw * 4) + iVar2));
      }
      iVar2 = iVar2 + 0xc;
    } while (iVar4 != 7);
    iVar3 = iVar3 + 0x54;
  } while (iVar3 != 0x150);
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* GetPeriphealBasePtr @ 000132cc  (100 bytes) */

void GetPeriphealBasePtr(undefined4 param_1,undefined4 param_2,int *param_3)

{
  int iVar1;
  
  __request_region(&iomem_resource,param_1,param_2,"pwm_module",0);
  iVar1 = davinci_ioremap(param_1,param_2,0);
  *param_3 = iVar1;
  if (iVar1 == 0) {
    printk("Memory remap ERROR");
  }
  return;
}



/* ---------------------------------------------------------------- */
/* Device1TimerInterrupt1 @ 0001333c  (3784 bytes) */

undefined4 Device1TimerInterrupt1(int param_1)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 extraout_r1;
  int *piVar6;
  uint uVar7;
  undefined1 *puVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  int iVar12;
  undefined4 uVar13;
  uint uVar14;
  bool bVar15;
  uint local_58;
  int local_54;
  int local_50;
  int local_4c;
  undefined4 local_40;
  undefined4 uStack_3c;
  int local_38;
  int local_34 [2];
  
  uVar13 = Device1Time._4_4_;
  uVar11 = (undefined4)Device1Time;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_40);
  hrtimer_forward(param_1,extraout_r1,local_40,uStack_3c,uVar11,uVar13);
  local_58 = 0;
  puVar8 = Motor;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  do {
    iVar5 = pMotor;
    TmpTacho_28374 = *(int *)(Motor + local_54);
    uVar7 = local_58 & 0xff;
    Tmp_28375 = TmpTacho_28374 - *(int *)(puVar8 + 0x14);
    iVar3 = *(int *)(Motor + local_54 + 4) + Tmp_28375;
    *(int *)(Motor + local_54 + 4) = iVar3;
    *(int *)(puVar8 + 8) = *(int *)(puVar8 + 8) + Tmp_28375;
    *(int *)(puVar8 + 0x14) = TmpTacho_28374;
    *(int *)(iVar5 + local_50) = iVar3;
    *(undefined1 *)(pMotor + local_50 + 4) = puVar8[0x4c];
    *(undefined4 *)(pMotor + local_50 + 8) = *(undefined4 *)(puVar8 + 8);
    *(int *)(puVar8 + 0xc) = *(int *)(puVar8 + 0xc) + *(int *)(puVar8 + 0x10);
    if (puVar8[0x57] != '\0') goto switchD_00013458_caseD_8;
    dCalculateSpeed(uVar7,local_58 * 0x5c + 0x161d0);
    switch(puVar8[0x54]) {
    case 0:
      iVar5 = *(int *)(puVar8 + 0x44);
      if (iVar5 != *(int *)(puVar8 + 0x40)) {
        *(int *)(puVar8 + 0x40) = iVar5;
        SetPower(uVar7,iVar5);
      }
      goto LAB_000134e4;
    case 1:
      dRegulateSpeed(uVar7);
LAB_000134e4:
      *(undefined4 *)(Motor + local_54 + 4) = 0;
LAB_00013cc0:
      *(undefined4 *)(puVar8 + 0xc) = 0;
      break;
    case 2:
      if (*(int *)(StepPowerSteps + local_4c) == local_58 * 0x5c + 0x16188) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      else {
        *(undefined4 *)(Motor + local_54 + 4) = 0;
      }
      GetCompareCounts(uVar7,local_34,&local_38);
      iVar5 = CheckLessThanSpecial
                        (local_38,*(undefined4 *)(puVar8 + 0x18),*(undefined4 *)(puVar8 + 0x48));
      if ((iVar5 == 1) && (puVar8[0x50] == '\0')) {
        iVar5 = __aeabi_idiv(local_34[0] * *(int *)(puVar8 + 0x24),1000);
        iVar3 = *(int *)(puVar8 + 0x48);
        puVar8[0x4d] = (char)(iVar5 + *(int *)(puVar8 + 0x28));
        iVar5 = CheckLessThanSpecial
                          ((iVar5 + *(int *)(puVar8 + 0x28)) * 0x1000000 >> 0x18,iVar3 * 6);
        if (iVar5 == 1) {
          puVar8[0x4d] = (char)(iVar3 * 6);
        }
        goto LAB_00013a00;
      }
      if (puVar8[0x4f] == '\x01') {
        puVar8[0x50] = 1;
        iVar5 = RampDownToBrake(uVar7,local_34[0],*(undefined4 *)(puVar8 + 0x18),
                                *(undefined4 *)(puVar8 + 0x48));
        if (iVar5 != 1) break;
      }
      iVar5 = StepSpeedCheckTachoCntConst(uVar7,*(undefined4 *)(puVar8 + 0x18));
      if (iVar5 == 0) {
        uVar11 = *(undefined4 *)(puVar8 + 0x18);
        goto LAB_00013698;
      }
      break;
    case 3:
      if (*(int *)(StepPowerSteps + local_4c) == local_58 * 0x5c + 0x16188) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      else {
        *(undefined4 *)(Motor + local_54 + 4) = 0;
      }
      GetCompareCounts(uVar7,&local_38,local_34);
      uVar11 = *(undefined4 *)(puVar8 + 0x1c);
      iVar5 = CheckLessThanSpecial(local_34[0],uVar11,*(undefined4 *)(puVar8 + 0x48));
      if ((iVar5 == 1) && (puVar8[0x50] == '\0')) goto LAB_00013a00;
      if (puVar8[0x4f] == '\x01') {
        puVar8[0x50] = 1;
        iVar5 = RampDownToBrake(uVar7,local_38,*(undefined4 *)(puVar8 + 0x1c),
                                *(undefined4 *)(puVar8 + 0x48));
        if (iVar5 != 1) break;
        uVar11 = *(undefined4 *)(puVar8 + 0x1c);
      }
LAB_00013698:
      StepSpeedCheckTachoCntDown(uVar7,uVar11);
      break;
    case 4:
      piVar6 = (int *)(Motor + local_58 * 0x5c + 4);
      iVar5 = *(int *)(puVar8 + 0x48);
      bVar15 = *(int **)(StepPowerSteps + local_4c) != piVar6;
      if (bVar15) {
        piVar6 = (int *)0x0;
      }
      iVar3 = **(int **)(StepPowerSteps + local_4c);
      if (bVar15) {
        *(int **)(Motor + local_54 + 4) = piVar6;
      }
      uVar11 = *(undefined4 *)(puVar8 + 0x20);
      if (!bVar15) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      iVar4 = CheckLessThanSpecial(iVar3,uVar11,iVar5);
      if (iVar4 == 1) {
        iVar3 = __aeabi_idiv(*(int *)(puVar8 + 0x2c) * iVar3,1000);
        iVar4 = *(int *)(puVar8 + 0x44);
        iVar5 = CheckLessThanSpecial(iVar5 << 2,(iVar4 - iVar3) * 0x1000000 >> 0x18,iVar5);
        if (iVar5 == 1) {
          puVar8[0x4d] = (char)(iVar4 - iVar3);
        }
        goto LAB_00013a00;
      }
LAB_000141c8:
      StepPowerStopMotor(uVar7,uVar11);
      break;
    case 5:
      if (*(int *)(StepPowerSteps + local_4c) == local_58 * 0x5c + 0x16188) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      else {
        *(undefined4 *)(Motor + local_54 + 4) = 0;
      }
      GetCompareCounts(uVar7,local_34,&local_38);
      iVar3 = *(int *)(puVar8 + 0x48);
      iVar5 = CheckLessThanSpecial(local_38,*(undefined4 *)(puVar8 + 0x18),iVar3);
      if ((iVar5 == 1) && (puVar8[0x50] == '\0')) {
        if (puVar8[0x4c] == '\0') {
          iVar5 = iVar3 * 0x14 + *(int *)(puVar8 + 0x40);
        }
        else {
          iVar4 = local_34[0] * *(int *)(puVar8 + 0x24);
          iVar5 = CheckLessThanSpecial(*(undefined4 *)(puVar8 + 0x40),iVar4,iVar3);
          if (iVar5 == 1) {
            uVar11 = __aeabi_idiv(iVar4,1000);
            *(undefined4 *)(puVar8 + 0x40) = uVar11;
          }
          iVar5 = *(int *)(puVar8 + 0x40);
          iVar3 = CheckLessThanSpecial(iVar5,0,*(undefined4 *)(puVar8 + 0x48));
          if (iVar3 != 1) goto LAB_000139d0;
          iVar5 = -iVar5;
        }
        *(int *)(puVar8 + 0x40) = iVar5;
LAB_000139d0:
        SetPower(uVar7,*(undefined4 *)(puVar8 + 0x40));
      }
      else {
        puVar8[0x50] = 1;
        if (((puVar8[0x4f] != '\x01') ||
            (iVar5 = RampDownToBrake(uVar7,local_34[0],*(undefined4 *)(puVar8 + 0x18),
                                     *(undefined4 *)(puVar8 + 0x48)), iVar5 == 1)) &&
           (iVar5 = StepPowerCheckTachoCntConst(uVar7,*(undefined4 *)(puVar8 + 0x18)), iVar5 == 0))
        {
          uVar11 = *(undefined4 *)(puVar8 + 0x18);
          goto LAB_00013914;
        }
      }
      break;
    case 6:
      if (*(int *)(StepPowerSteps + local_4c) == local_58 * 0x5c + 0x16188) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      else {
        *(undefined4 *)(Motor + local_54 + 4) = 0;
      }
      GetCompareCounts(uVar7,&local_38,local_34);
      uVar11 = *(undefined4 *)(puVar8 + 0x1c);
      iVar5 = CheckLessThanSpecial(local_34[0],uVar11,*(undefined4 *)(puVar8 + 0x48));
      if ((iVar5 != 1) || (puVar8[0x50] != '\0')) {
        if (puVar8[0x4f] == '\x01') {
          puVar8[0x50] = 1;
          iVar5 = RampDownToBrake(uVar7,local_38,*(undefined4 *)(puVar8 + 0x1c),
                                  *(undefined4 *)(puVar8 + 0x48));
          if (iVar5 != 1) break;
          uVar11 = *(undefined4 *)(puVar8 + 0x1c);
        }
LAB_00013914:
        StepPowerCheckTachoCntDown(uVar7,uVar11);
      }
      break;
    case 7:
      piVar6 = (int *)(Motor + local_58 * 0x5c + 4);
      iVar5 = *(int *)(puVar8 + 0x48);
      bVar15 = *(int **)(StepPowerSteps + local_4c) != piVar6;
      if (bVar15) {
        piVar6 = (int *)0x0;
      }
      iVar3 = **(int **)(StepPowerSteps + local_4c);
      if (bVar15) {
        *(int **)(Motor + local_54 + 4) = piVar6;
      }
      uVar11 = *(undefined4 *)(puVar8 + 0x20);
      if (!bVar15) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      iVar4 = CheckLessThanSpecial(iVar3,uVar11,iVar5);
      if (iVar4 != 1) goto LAB_000141c8;
      iVar4 = CheckLessThanSpecial(iVar5 << 1,(int)(char)puVar8[0x4c],iVar5);
      if ((iVar4 == 1) && (*(char *)((int)&MinRegEnabled + local_58) == '\0')) {
        iVar3 = __aeabi_idiv(*(int *)(puVar8 + 0x2c) * iVar3,1000);
        iVar4 = *(int *)(puVar8 + 0x44);
        iVar5 = CheckLessThanSpecial(iVar5 << 2,iVar4 - iVar3,iVar5);
        if (iVar5 == 1) {
          *(int *)(puVar8 + 0x40) = iVar4 - iVar3;
        }
        goto LAB_000139d0;
      }
      *(undefined1 *)((int)&MinRegEnabled + local_58) = 1;
      puVar8[0x4d] = (char)(*(int *)(puVar8 + 0x48) << 1);
LAB_00013a00:
      dRegulateSpeed(uVar7);
      break;
    case 0xe:
      if (*(int *)(StepPowerSteps + local_4c) == local_58 * 0x5c + 0x16188) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      else {
        *(undefined4 *)(Motor + local_54 + 4) = 0;
      }
      iVar5 = (uint)(byte)SyncMNos * 0x5c;
      if (*(int *)(Motor + iVar5 + 0x40) + 0x26acU < 0x4d59) {
        bVar15 = false;
      }
      else {
        uVar11 = *(undefined4 *)(Motor + iVar5 + 0x48);
        iVar4 = (int)(char)Motor[iVar5 + 0x4d];
        iVar3 = (int)(char)Motor[iVar5 + 0x4c];
        cVar2 = Motor[iVar5 + 0x4c];
        iVar5 = CheckLessThanSpecial(iVar3,iVar4,uVar11);
        if (((iVar5 == 1) &&
            (iVar5 = CheckLessThanSpecial(iVar3,(int)MaxSyncSpeed,uVar11), iVar5 == 1)) &&
           (((iVar5 = iVar4, iVar3 < 1 && (iVar5 = iVar3, iVar4 < 1)) || (-1 < iVar5)))) {
          bVar15 = true;
          MaxSyncSpeed = cVar2;
        }
        else {
          bVar15 = true;
        }
      }
      iVar5 = (uint)SyncMNos._1_1_ * 0x5c;
      if (*(int *)(Motor + iVar5 + 0x40) + 0x26acU < 0x4d59) {
        if (!bVar15) {
          uVar11 = *(undefined4 *)(Motor + (uint)(byte)SyncMNos * 0x5c + 0x48);
          iVar5 = CheckLessThanSpecial
                            ((int)MaxSyncSpeed,
                             *(undefined4 *)(Motor + (uint)(byte)SyncMNos * 0x5c + 0x44),uVar11);
          if (iVar5 == 1) {
            IncSpeed((int)(char)uVar11,&MaxSyncSpeed);
          }
        }
      }
      else {
        iVar3 = *(int *)(Motor + iVar5 + 0x48);
        iVar4 = *(int *)(Motor + (uint)(byte)SyncMNos * 0x5c + 0x48);
        iVar10 = (int)(char)Motor[iVar5 + 0x4d];
        iVar9 = (int)(char)Motor[iVar5 + 0x4c];
        cVar2 = Motor[iVar5 + 0x4c];
        iVar5 = CheckLessThanSpecial(iVar9,iVar10,iVar4 * iVar3);
        if (iVar5 == 1) {
          iVar5 = CheckLessThanSpecial(iVar9,(int)MaxSyncSpeed,iVar4 * iVar3);
          if ((iVar5 == 1) &&
             (((iVar5 = iVar10, iVar9 < 1 && (iVar5 = iVar9, iVar10 < 1)) || (-1 < iVar5)))) {
            MaxSyncSpeed = cVar2;
          }
        }
      }
      Motor[(uint)(byte)SyncMNos * 0x5c + 0x4d] = MaxSyncSpeed;
      Motor[(uint)SyncMNos._1_1_ * 0x5c + 0x4d] = MaxSyncSpeed;
      iVar3 = (uint)(byte)SyncMNos * 0x5c;
      uVar11 = *(undefined4 *)(Motor + iVar3 + 0x48);
      iVar5 = CheckLessThanSpecial
                        (*(undefined4 *)(Motor + (uint)SyncMNos._1_1_ * 0x5c + 4),
                         *(undefined4 *)(Motor + iVar3 + 4),uVar11);
      if (iVar5 == 1) {
        DecSpeed((int)(char)uVar11,iVar3 + 0x161d1);
      }
      iVar5 = (uint)SyncMNos._1_1_ * 0x5c;
      iVar3 = *(int *)(Motor + (uint)(byte)SyncMNos * 0x5c + 0x48);
      iVar4 = CheckLessThanSpecial
                        (*(undefined4 *)(Motor + (uint)(byte)SyncMNos * 0x5c + 4),
                         *(undefined4 *)(Motor + iVar5 + 4),iVar3);
      if (iVar4 == 1) {
        iVar3 = iVar3 << 0x18;
LAB_0001403c:
        DecSpeed(iVar3 >> 0x18,iVar5 + 0x161d1);
      }
      goto LAB_00014048;
    case 0x10:
      if (*(int *)(StepPowerSteps + local_4c) == local_58 * 0x5c + 0x16188) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      else {
        *(undefined4 *)(Motor + local_54 + 4) = 0;
      }
      iVar5 = (uint)(byte)SyncMNos * 0x5c;
      if (*(int *)(Motor + iVar5 + 0x40) + 0x26acU < 0x4d59) {
        bVar15 = false;
      }
      else {
        uVar11 = *(undefined4 *)(Motor + iVar5 + 0x48);
        iVar4 = (int)(char)Motor[iVar5 + 0x4d];
        iVar3 = (int)(char)Motor[iVar5 + 0x4c];
        cVar2 = Motor[iVar5 + 0x4c];
        iVar5 = CheckLessThanSpecial(iVar3,iVar4,uVar11);
        if (((iVar5 == 1) &&
            (iVar5 = CheckLessThanSpecial(iVar3,(int)MaxSyncSpeed,uVar11), iVar5 == 1)) &&
           (((iVar5 = iVar4, iVar3 < 1 && (iVar5 = iVar3, iVar4 < 1)) || (-1 < iVar5)))) {
          bVar15 = true;
          MaxSyncSpeed = cVar2;
        }
        else {
          bVar15 = true;
        }
      }
      iVar5 = (uint)SyncMNos._1_1_ * 0x5c;
      if (*(int *)(Motor + iVar5 + 0x40) + 0x26acU < 0x4d59) {
        if (!bVar15) {
          uVar11 = *(undefined4 *)(Motor + (uint)(byte)SyncMNos * 0x5c + 0x48);
          iVar5 = CheckLessThanSpecial
                            ((int)MaxSyncSpeed,
                             *(undefined4 *)(Motor + (uint)(byte)SyncMNos * 0x5c + 0x44),uVar11);
          if (iVar5 == 1) {
            IncSpeed((int)(char)uVar11,&MaxSyncSpeed);
          }
        }
      }
      else {
        iVar9 = (int)(char)Motor[iVar5 + 0x4d];
        iVar10 = *(int *)(Motor + (uint)(byte)SyncMNos * 0x5c + 0x48);
        iVar4 = (int)(char)Motor[iVar5 + 0x4c];
        iVar12 = *(int *)(Motor + iVar5 + 0x48);
        cVar2 = Motor[iVar5 + 0x4c];
        iVar3 = CheckLessThanSpecial(iVar4,iVar9,iVar12 * iVar10);
        if (iVar3 == 1) {
          sVar1 = *(short *)(Motor + iVar5 + 0x5a);
          uVar11 = __aeabi_idiv(iVar4 * 100,iVar12 * sVar1);
          iVar3 = CheckLessThanSpecial(uVar11,(int)MaxSyncSpeed,iVar10);
          if (iVar3 == 1) {
            if ((*(short *)(Motor + iVar5 + 0x5a) == 0) || (cVar2 == '\0')) {
              MaxSyncSpeed = '\0';
            }
            else {
              iVar5 = iVar9;
              if (((iVar4 < 1) && (iVar5 = iVar4, iVar9 < 1)) || (-1 < iVar5)) {
                cVar2 = __aeabi_idiv(iVar4 * 100,(int)sVar1);
                MaxSyncSpeed = (char)iVar12 * cVar2;
              }
            }
          }
        }
      }
      Motor[(uint)(byte)SyncMNos * 0x5c + 0x4d] = MaxSyncSpeed;
      iVar5 = (uint)SyncMNos._1_1_ * 0x5c;
      if ((*(short *)(Motor + iVar5 + 0x5a) == 0) || (MaxSyncSpeed == '\0')) {
        Motor[(uint)SyncMNos._1_1_ * 0x5c + 0x4d] = 0;
      }
      else {
        cVar2 = __aeabi_idiv((int)MaxSyncSpeed * (int)*(short *)(Motor + iVar5 + 0x5a),100);
        Motor[iVar5 + 0x4d] = cVar2 * (char)*(undefined4 *)(Motor + iVar5 + 0x48);
      }
      iVar5 = (uint)SyncMNos._1_1_ * 0x5c;
      if (*(short *)(Motor + iVar5 + 0x5a) != 0) {
        iVar4 = (uint)(byte)SyncMNos * 0x5c;
        iVar3 = __aeabi_idiv(*(int *)(Motor + iVar5 + 4) * 100,(int)*(short *)(Motor + iVar5 + 0x5a)
                            );
        uVar11 = *(undefined4 *)(Motor + iVar4 + 0x48);
        iVar5 = CheckLessThanSpecial
                          (*(int *)(Motor + iVar5 + 0x48) * iVar3,*(undefined4 *)(Motor + iVar4 + 4)
                           ,uVar11);
        if (iVar5 == 1) {
          DecSpeed((int)(char)uVar11,iVar4 + 0x161d1);
        }
      }
      iVar5 = (uint)SyncMNos._1_1_ * 0x5c;
      if (*(short *)(Motor + iVar5 + 0x5a) != 0) {
        uVar7 = (uint)(byte)SyncMNos;
        iVar9 = *(int *)(Motor + iVar5 + 0x48);
        iVar3 = __aeabi_idiv(*(int *)(Motor + iVar5 + 4) * 100,(int)*(short *)(Motor + iVar5 + 0x5a)
                            );
        iVar4 = *(int *)(Motor + uVar7 * 0x5c + 0x48);
        iVar3 = CheckLessThanSpecial(*(undefined4 *)(Motor + uVar7 * 0x5c + 4),iVar9 * iVar3,iVar4);
        if (iVar3 == 1) {
          iVar3 = iVar9 * iVar4 * 0x1000000;
          goto LAB_0001403c;
        }
      }
LAB_00014048:
      dRegulateSpeed((byte)SyncMNos);
      dRegulateSpeed(SyncMNos._1_1_);
      CheckforEndOfSync();
      break;
    case 0x11:
      if (*(int *)(StepPowerSteps + local_4c) != local_58 * 0x5c + 0x16188) {
        *(undefined4 *)(Motor + local_54 + 4) = 0;
        break;
      }
      goto LAB_00013cc0;
    case 0x12:
      if (*(int *)(StepPowerSteps + local_4c) == local_58 * 0x5c + 0x16188) {
        *(undefined4 *)(puVar8 + 0xc) = 0;
      }
      else {
        *(undefined4 *)(Motor + local_54 + 4) = 0;
      }
      GetSyncDurationCnt(local_34,&local_38);
      iVar3 = local_34[0];
      uVar7 = (uint)(byte)SyncMNos;
      iVar5 = uVar7 * 0x5c;
      uVar11 = *(undefined4 *)(Motor + iVar5 + 0x48);
      uVar13 = *(undefined4 *)(Motor + iVar5 + 0x1c);
      iVar4 = CheckLessThanSpecial(local_34[0],uVar13,uVar11);
      if (iVar4 != 1) {
        MaxSyncSpeed = '\0';
        Motor[iVar5 + 0x4d] = 0;
        Motor[(uint)SyncMNos._1_1_ * 0x5c + 0x4d] = 0;
        StepPowerStopMotor((uint)(byte)SyncMNos,
                           *(undefined4 *)(Motor + (uint)(byte)SyncMNos * 0x5c + 0x1c));
        uVar7 = (uint)SyncMNos._1_1_;
        uVar11 = *(undefined4 *)(Motor + uVar7 * 0x5c + 0x1c);
        goto LAB_000141c8;
      }
      RampDownToBrake(uVar7,iVar3,uVar13,uVar11);
      uVar7 = (uint)(byte)SyncMNos;
      uVar14 = (uint)SyncMNos._1_1_;
      if (*(int *)(StepPowerSteps + uVar7 * 4) == (&TimerSteps)[uVar7]) {
        iVar3 = uVar14 * 0x5c;
        sVar1 = *(short *)(Motor + iVar3 + 0x5a);
        iVar5 = __aeabi_idiv(local_38 * sVar1,100);
        uVar11 = __aeabi_idiv(*(int *)(Motor + iVar3 + 0x1c) * (int)sVar1,100);
        iVar3 = *(int *)(Motor + iVar3 + 0x48) * *(int *)(Motor + uVar7 * 0x5c + 0x48);
      }
      else {
        iVar3 = *(int *)(Motor + uVar7 * 0x5c + 0x48) * *(int *)(Motor + uVar14 * 0x5c + 0x48);
        uVar11 = *(undefined4 *)(Motor + uVar14 * 0x5c + 0x1c);
        iVar5 = local_38;
      }
      RampDownToBrake(uVar14,iVar5,uVar11,iVar3);
      break;
    case 0x14:
      BrakeMotor(uVar7,*(undefined4 *)(Motor + local_54 + 4));
      break;
    case 0x15:
      if (*(char *)((int)&PrgStopTimer + local_58) == '\0') {
        puVar8[0x54] = 0x16;
        puVar8[0x55] = 0;
        SetCoast(uVar7);
      }
      else {
        *(char *)((int)&PrgStopTimer + local_58) = *(char *)((int)&PrgStopTimer + local_58) + -1;
      }
    }
switchD_00013458_caseD_8:
    local_54 = local_54 + 0x5c;
    local_58 = local_58 + 1;
    local_50 = local_50 + 0xc;
    local_4c = local_4c + 4;
    puVar8 = puVar8 + 0x5c;
    if (local_54 == 0x170) {
      return 1;
    }
  } while( true );
}



/* ---------------------------------------------------------------- */
/* SetGpioRisingIrq @ 0001427c  (84 bytes) */

void SetGpioRisingIrq(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = __gpio_to_irq();
  request_threaded_irq(uVar1,param_2,0,0,"PWM_DEVICE",0);
  uVar1 = __gpio_to_irq(param_1);
  set_irq_type(uVar1,3);
  return;
}



/* ---------------------------------------------------------------- */
/* init_module @ 000142d4  (1644 bytes) */

undefined4 init_module(void)

{
  int iVar1;
  char *pcVar2;
  uint *puVar3;
  uint uVar4;
  char cVar5;
  code *pcVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined1 *puVar9;
  
  Hw = (uint)*HwId * 10 + (uint)HwId[1] + -0x210;
  if (Hw < 2) {
    Hw = 2;
  }
  if (4 < Hw) {
    Hw = 4;
  }
  __request_region(&iomem_resource,0x1e26000,0xd8,"pwm_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase == 0) {
    return 0;
  }
  if (Hw == 3) {
    HwInvBits = 0xffffffff;
LAB_000143c8:
    SetDuty._12_4_ = SetDutyMD;
    SetDuty._0_4_ = SetDutyMA;
    SetDuty._4_4_ = SetDutyMB;
    pcVar6 = SetDutyMC;
LAB_000143e4:
    SetDuty._8_4_ = pcVar6;
  }
  else {
    if (Hw == 4) {
      HwInvBits = 0xffffffff;
      SetDuty._12_4_ = SetDutyMC;
      SetDuty._0_4_ = SetDutyMB;
      SetDuty._4_4_ = SetDutyMA;
      pcVar6 = SetDutyMD;
      goto LAB_000143e4;
    }
    if (Hw == 2) {
      HwInvBits = 0;
      goto LAB_000143c8;
    }
  }
  InitGpio();
  GetPeriphealBasePtr(0x1c14000,400,&SYSCFG0);
  GetPeriphealBasePtr(0x1e2c000,0x1c,&SYSCFG1);
  GetPeriphealBasePtr(0x1f02000,0x2854,&eHRPWM1);
  GetPeriphealBasePtr(0x1f06000,0x60,&eCAP0);
  GetPeriphealBasePtr(0x1f07000,0x60,&eCAP1);
  GetPeriphealBasePtr(0x1f0d000,0x80,&TIMER64P3);
  GetPeriphealBasePtr(0x1e26000,0xd4,&GPIO);
  GetPeriphealBasePtr(0x1e1a000,0x1f8,&PLLC1);
  GetPeriphealBasePtr(0x1e27000,0xa80,&PSC1);
  iVar1 = misc_register(Device1);
  if (iVar1 == 0) {
    *(undefined4 *)(PSC1 + 0xa44) = 3;
    *(undefined4 *)(PSC1 + 0x120) = 3;
    puVar9 = TachoSamples;
    puVar7 = Motor;
    *(uint *)(PSC1 + 0xa50) = *(uint *)(PSC1 + 0xa50) | 3;
    *(uint *)(PSC1 + 0x120) = *(uint *)(PSC1 + 0x120) | 3;
    iVar1 = 0;
    iVar8 = 0;
    do {
      __memzero(puVar7,0x5c);
      puVar7[0x4e] = 3;
      puVar7[0x51] = 1;
      puVar7[0x54] = 0x16;
      puVar7[0x52] = 0;
      puVar7[0x53] = 0x7e;
      puVar7[0x55] = 0;
      puVar7[0x57] = 0;
      puVar7[0x4f] = 0;
      puVar7[0x58] = 0;
      __memzero(puVar9,0x204);
      uVar4 = (uint)(byte)SamplesLargeMotor;
      *(byte *)((int)&AVG_TACHO_COUNTS + iVar8) = (byte)SamplesLargeMotor;
      iVar8 = iVar8 + 1;
      *(undefined4 **)(SamplesPerSpeed + iVar1) = &SamplesLargeMotor;
      *(uint *)(AVG_COUNTS + iVar1) = uVar4 * 0x3200;
      puVar9 = puVar9 + 0x204;
      puVar7[0x53] = 0x7e;
      *(undefined4 *)(CountsPerPulse + iVar1) = 0x3200;
      puVar7 = puVar7 + 0x5c;
      iVar1 = iVar1 + 4;
    } while (iVar8 != 4);
    cVar5 = '\0';
    iVar1 = 0x24;
    do {
      puVar3 = *(uint **)(*(int *)(&pOutputPortPin + Hw * 4) + iVar1 + 4);
      *puVar3 = *puVar3 | *(uint *)(*(int *)(&pOutputPortPin + Hw * 4) + iVar1 + 8);
      puVar3 = *(uint **)(*(int *)(&pOutputPortPin + Hw * 4) + iVar1 + 0x10);
      *puVar3 = *puVar3 | *(uint *)(*(int *)(&pOutputPortPin + Hw * 4) + iVar1 + 0x14);
      SetCoast(cVar5);
      cVar5 = cVar5 + '\x01';
      iVar1 = iVar1 + 0x54;
    } while (cVar5 != '\x04');
    SyncMNos._0_1_ = 0xff;
    SyncMNos._1_1_ = 0xff;
    *eHRPWM1 = 0x2033;
    eHRPWM1[3] = 0;
    eHRPWM1[4] = 0;
    eHRPWM1[7] = 0;
    eHRPWM1[0xb] = 0x21;
    eHRPWM1[0xc] = 0x201;
    *eHRPWM1 = 0x2030;
    *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
    *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
    *(uint *)(SYSCFG0 + 0x180) = *(uint *)(SYSCFG0 + 0x180) | 0x1000;
    *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
    *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
    *eCAP0 = 0;
    *eCAP1 = 0;
    eCAP0[2] = 0;
    eCAP1[2] = 0;
    eCAP0[0x15] = 0x690;
    eCAP1[0x15] = 0x690;
    *(undefined4 *)(TIMER64P3 + 0x24) = 0x3304;
    *(uint *)(TIMER64P3 + 0x24) = *(uint *)(TIMER64P3 + 0x24) | 2;
    *(undefined4 *)(TIMER64P3 + 0x1c) = 0xffffffff;
    *(undefined4 *)(TIMER64P3 + 0x20) = 0x800000;
    SetDutyMA(0);
    SetDutyMB(0);
    SetDutyMC(0);
    SetDutyMD(0);
    eHRPWM1[5] = 9999;
    eCAP0[4] = 9999;
    eCAP1[4] = 9999;
    iVar1 = *(int *)(&pOutputPortPin + Hw * 4);
    if (*(int *)(iVar1 + 0x48) != -1) {
      **(uint **)(iVar1 + 0x4c) = **(uint **)(iVar1 + 0x4c) | *(uint *)(iVar1 + 0x50);
    }
    iVar1 = *(int *)(&pOutputPortPin + Hw * 4);
    if (*(int *)(iVar1 + 0xf0) != -1) {
      **(uint **)(iVar1 + 0xf4) = **(uint **)(iVar1 + 0xf4) | *(uint *)(iVar1 + 0xf8);
    }
    iVar1 = *(int *)(&pOutputPortPin + Hw * 4);
    if (*(int *)(iVar1 + 0x3c) != -1) {
      *(undefined4 *)(*(int *)(iVar1 + 0x40) + 8) = *(undefined4 *)(iVar1 + 0x44);
      puVar3 = *(uint **)(*(int *)(&pOutputPortPin + Hw * 4) + 0x40);
      *puVar3 = *puVar3 & ~*(uint *)(*(int *)(&pOutputPortPin + Hw * 4) + 0x44);
    }
    iVar1 = *(int *)(&pOutputPortPin + Hw * 4);
    if (*(int *)(iVar1 + 0xe4) != -1) {
      *(undefined4 *)(*(int *)(iVar1 + 0xe8) + 8) = *(undefined4 *)(iVar1 + 0xec);
      puVar3 = *(uint **)(*(int *)(&pOutputPortPin + Hw * 4) + 0xe8);
      *puVar3 = *puVar3 & ~*(uint *)(*(int *)(&pOutputPortPin + Hw * 4) + 0xec);
    }
    SetGpioRisingIrq(*(undefined1 *)(*(int *)(&pOutputPortPin + Hw * 4) + 0x24),IntA);
    SetGpioRisingIrq(*(undefined1 *)(*(int *)(&pOutputPortPin + Hw * 4) + 0x78),IntB);
    SetGpioRisingIrq(*(undefined1 *)(*(int *)(&pOutputPortPin + Hw * 4) + 0xcc),IntC);
    SetGpioRisingIrq(*(undefined1 *)(*(int *)(&pOutputPortPin + Hw * 4) + 0x120),IntD);
  }
  else {
    printk("  %s device register failed\n","lms_pwm");
  }
  iVar1 = misc_register(Device2);
  if (iVar1 == 0) {
    kmalloc_ptr = __get_free_pages(0x40d0,2);
    if (kmalloc_ptr != 0) {
      pMotor = kmalloc_ptr + 0xfffU & 0xfffff000;
      iVar1 = (kmalloc_ptr + 0xfffU >> 0xc) - 0xc0000;
      *(uint *)(mem_map + iVar1 * 0x20) = *(uint *)(mem_map + iVar1 * 0x20) | 0x400;
      __memzero(pMotor,0x30);
      goto LAB_000148f4;
    }
    pcVar2 = "  %s kmalloc failed !!\n";
  }
  else {
    pcVar2 = "  %s device register failed\n";
  }
  printk(pcVar2,"lms_motor");
LAB_000148f4:
  Device1Time._0_4_ = 2000000;
  Device1Time._4_4_ = 0;
  hrtimer_init(Device1Timer,1,1);
  Device1Timer._32_4_ = Device1TimerInterrupt1;
  hrtimer_start(Device1Timer,1,(undefined4)Device1Time,Device1Time._4_4_,1);
  return 0;
}



