/* d_analog.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* SpiSaveReg @ 00010000  (88 bytes) */

void SpiSaveReg(void)

{
  SpiSave0 = *Spi0;
  SpiSave1 = Spi0[1];
  SpiSave2 = Spi0[5];
  SpiSave3 = Spi0[0xf];
  SpiSave4 = Spi0[0x14];
  SpiSave5 = Spi0[0x12];
  SpiSave6 = Spi0[2];
  SpiSave7 = Spi0[0x13];
  return;
}



/* ---------------------------------------------------------------- */
/* SpiRestoreReg @ 0001005c  (84 bytes) */

void SpiRestoreReg(void)

{
  undefined4 *puVar1;
  
  puVar1 = Spi0;
  *Spi0 = SpiSave0;
  puVar1[1] = SpiSave1;
  puVar1[5] = SpiSave2;
  puVar1[0xf] = SpiSave3;
  puVar1[0x14] = SpiSave4;
  puVar1[0x12] = SpiSave5;
  puVar1[2] = SpiSave6;
  puVar1[0x13] = SpiSave7;
  return;
}



/* ---------------------------------------------------------------- */
/* SpiUpdate @ 000100b4  (68 bytes) */

uint SpiUpdate(undefined4 param_1)

{
  int iVar1;
  uint *puVar2;
  
  iVar1 = Spi0;
  puVar2 = (uint *)(Spi0 + 0x40);
  do {
  } while ((*puVar2 & 0x20000000) != 0);
  *(undefined4 *)(Spi0 + 0x38) = param_1;
  do {
  } while ((int)*puVar2 < 0);
  return *(uint *)(iVar1 + 0x40) & 0xffff;
}



/* ---------------------------------------------------------------- */
/* InputPortFloat @ 000100fc  (152 bytes) */

void InputPortFloat(int param_1)

{
  param_1 = param_1 * 0x3c;
  *(undefined4 *)(*(int *)(InputPortPin + param_1 + 4) + 0xc) =
       *(undefined4 *)(InputPortPin + param_1 + 8);
  **(uint **)(InputPortPin + param_1 + 4) =
       **(uint **)(InputPortPin + param_1 + 4) & ~*(uint *)(InputPortPin + param_1 + 8);
  **(uint **)(InputPortPin + param_1 + 0x10) =
       **(uint **)(InputPortPin + param_1 + 0x10) | *(uint *)(InputPortPin + param_1 + 0x14);
  **(uint **)(InputPortPin + param_1 + 0x1c) =
       **(uint **)(InputPortPin + param_1 + 0x1c) | *(uint *)(InputPortPin + param_1 + 0x20);
  **(uint **)(InputPortPin + param_1 + 0x28) =
       **(uint **)(InputPortPin + param_1 + 0x28) | *(uint *)(InputPortPin + param_1 + 0x2c);
  *(undefined4 *)(*(int *)(InputPortPin + param_1 + 0x34) + 8) =
       *(undefined4 *)(InputPortPin + param_1 + 0x38);
  **(uint **)(InputPortPin + param_1 + 0x34) =
       **(uint **)(InputPortPin + param_1 + 0x34) & ~*(uint *)(InputPortPin + param_1 + 0x38);
  return;
}



/* ---------------------------------------------------------------- */
/* OutputPortFloat @ 00010198  (144 bytes) */

void OutputPortFloat(int param_1)

{
  param_1 = param_1 * 0x3c;
  *(undefined4 *)(*(int *)(OutputPortPin + param_1 + 4) + 0xc) =
       *(undefined4 *)(OutputPortPin + param_1 + 8);
  **(uint **)(OutputPortPin + param_1 + 4) =
       **(uint **)(OutputPortPin + param_1 + 4) & ~*(uint *)(OutputPortPin + param_1 + 8);
  *(undefined4 *)(*(int *)(OutputPortPin + param_1 + 0x10) + 0xc) =
       *(undefined4 *)(OutputPortPin + param_1 + 0x14);
  **(uint **)(OutputPortPin + param_1 + 0x10) =
       **(uint **)(OutputPortPin + param_1 + 0x10) & ~*(uint *)(OutputPortPin + param_1 + 0x14);
  *(undefined4 *)(*(int *)(OutputPortPin + param_1 + 0x1c) + 0xc) =
       *(undefined4 *)(OutputPortPin + param_1 + 0x20);
  **(uint **)(OutputPortPin + param_1 + 0x1c) =
       **(uint **)(OutputPortPin + param_1 + 0x1c) & ~*(uint *)(OutputPortPin + param_1 + 0x20);
  **(uint **)(OutputPortPin + param_1 + 0x34) =
       **(uint **)(OutputPortPin + param_1 + 0x34) | *(uint *)(OutputPortPin + param_1 + 0x38);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1GetInputPins @ 0001022c  (104 bytes) */

uint Device1GetInputPins(int param_1)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  
  piVar5 = (int *)(InputPortPin + param_1 * 0x3c + 4);
  uVar4 = 0;
  uVar2 = 1;
  do {
    iVar3 = *piVar5;
    puVar1 = (uint *)(piVar5 + 1);
    piVar5 = piVar5 + 3;
    if ((*puVar1 & *(uint *)(iVar3 + 0x10)) != 0) {
      uVar4 = uVar2 | uVar4;
    }
    uVar2 = (uVar2 & 0x7fff) << 1;
  } while (piVar5 != (int *)(InputPortPin + param_1 * 0x3c + 0x40));
  return uVar4;
}



/* ---------------------------------------------------------------- */
/* Device1GetOutputPins @ 00010298  (104 bytes) */

uint Device1GetOutputPins(int param_1)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  
  piVar5 = (int *)(OutputPortPin + param_1 * 0x3c + 4);
  uVar4 = 0;
  uVar2 = 1;
  do {
    iVar3 = *piVar5;
    puVar1 = (uint *)(piVar5 + 1);
    piVar5 = piVar5 + 3;
    if ((*puVar1 & *(uint *)(iVar3 + 0x10)) != 0) {
      uVar4 = uVar2 | uVar4;
    }
    uVar2 = (uVar2 & 0x7fff) << 1;
  } while (piVar5 != (int *)(OutputPortPin + param_1 * 0x3c + 0x40));
  return uVar4;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 00010304  (20 bytes) */

undefined4 Device1Write(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device2Write @ 00010318  (20 bytes) */

undefined4 Device2Write(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device2Read @ 0001032c  (232 bytes) */

undefined4 Device2Read(undefined4 param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 uVar5;
  char cVar6;
  char cVar7;
  int iVar8;
  
  if (param_3 < 0x2e) {
    return 0;
  }
  cVar7 = '\0';
  iVar8 = 0;
  do {
    uVar1 = Device1GetInputPins(cVar7);
    puVar3 = (undefined1 *)(param_2 + iVar8);
    cVar6 = '\0';
    iVar2 = iVar8;
    do {
      iVar4 = iVar2;
      iVar2 = iVar4 + 1;
      if ((uVar1 & 1) == 0) {
        uVar5 = 0x30;
      }
      else {
        uVar5 = 0x31;
      }
      *puVar3 = uVar5;
      cVar6 = cVar6 + '\x01';
      uVar1 = (uVar1 & 0x1ffff) >> 1;
      puVar3 = puVar3 + 1;
    } while (cVar6 != '\x05');
    uVar1 = Device1GetOutputPins(cVar7);
    puVar3 = (undefined1 *)(param_2 + iVar2);
    cVar6 = '\0';
    iVar2 = iVar4 + 2;
    do {
      iVar4 = iVar2;
      if ((uVar1 & 1) == 0) {
        uVar5 = 0x30;
      }
      else {
        uVar5 = 0x31;
      }
      *puVar3 = uVar5;
      cVar6 = cVar6 + '\x01';
      uVar1 = (uVar1 & 0x1ffff) >> 1;
      puVar3 = puVar3 + 1;
      iVar2 = iVar4 + 1;
    } while (cVar6 != '\x05');
    cVar7 = cVar7 + '\x01';
    *(undefined1 *)(param_2 + iVar4) = 0x20;
    iVar8 = iVar8 + 0xb;
  } while (cVar7 != '\x04');
  *(undefined1 *)(param_2 + 0x2d) = 0;
  *(undefined1 *)(param_2 + 0x2c) = 0xd;
  return 0x2e;
}



/* ---------------------------------------------------------------- */
/* NxtColorCommReady @ 00010414  (36 bytes) */

int NxtColorCommReady(int param_1)

{
  int iVar1;
  
  iVar1 = 1 - (uint)*(byte *)((int)&NxtColorState + param_1);
  if (1 < *(byte *)((int)&NxtColorState + param_1)) {
    iVar1 = 0;
  }
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* Device3Read @ 0001043c  (140 bytes) */

undefined4 Device3Read(undefined4 param_1,int param_2,uint param_3)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = pAnalog;
  if (param_3 < 10) {
    return 0;
  }
  iVar3 = 0;
  do {
    *(undefined1 *)(param_2 + iVar3) = *(undefined1 *)(iVar2 + iVar3 + 0x1424);
    iVar3 = iVar3 + 1;
  } while (iVar3 != 4);
  *(undefined1 *)(param_2 + 4) = *(undefined1 *)(iVar2 + 0x142c);
  *(undefined1 *)(param_2 + 5) = *(undefined1 *)(iVar2 + 0x142d);
  *(undefined1 *)(param_2 + 6) = *(undefined1 *)(iVar2 + 0x142e);
  uVar1 = *(undefined1 *)(iVar2 + 0x142f);
  *(undefined1 *)(param_2 + 9) = 0;
  *(undefined1 *)(param_2 + 7) = uVar1;
  *(undefined1 *)(param_2 + 8) = 0xd;
  return 10;
}



/* ---------------------------------------------------------------- */
/* SpiExit @ 000104dc  (32 bytes) */

void SpiExit(void)

{
  SpiRestoreReg();
  davinci_iounmap(Spi0);
  return;
}



/* ---------------------------------------------------------------- */
/* NxtColorCommStop @ 00010500  (72 bytes) */

void NxtColorCommStop(uint param_1)

{
  uint uVar1;
  
  uVar1 = (uint)NxtColorInitInUse & ~(1 << (param_1 & 0xff));
  NxtColorInitInUse = (byte)uVar1;
  if (uVar1 == 0) {
    hrtimer_cancel(NxtColorTimer);
  }
  *(undefined1 *)((int)&NxtColorState + param_1) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* Device3Write @ 0001054c  (308 bytes) */

uint Device3Write(undefined4 param_1,uint param_2,uint param_3)

{
  byte bVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_28 [3];
  byte local_25 [5];
  
  if (param_3 < 4) {
    param_3 = 0;
  }
  else {
    uVar2 = *(uint *)(((uint)auStack_28 & 0xffffe000) + 8);
    if (param_2 < 0xfffffffc && param_2 + 4 <= uVar2) {
      uVar2 = 0;
    }
    if (uVar2 == 0) {
      __copy_from_user(local_25,param_2,4);
    }
    else {
      __memzero(local_25,4);
    }
    iVar4 = 0;
    piVar3 = (int *)(InputPortPin + 0x1c);
    iVar5 = 0;
    do {
      bVar1 = local_25[iVar4];
      uVar2 = (uint)bVar1;
      if (uVar2 != 0x2d) {
        if (uVar2 == 0x66) {
          InputPortFloat(iVar4);
        }
        else if (InputPort[iVar5 + 2] != '\0') {
          if ((uVar2 & 0xf8) == 0x30) {
            if ((bVar1 & 1) == 0) {
              *(int *)(piVar3[-6] + 0xc) = piVar3[-5];
            }
            else {
              *(int *)(piVar3[-6] + 8) = piVar3[-5];
            }
            *(uint *)piVar3[-6] = *(uint *)piVar3[-6] & ~piVar3[-5];
            if ((bVar1 & 2) == 0) {
              *(int *)(*piVar3 + 0xc) = piVar3[1];
            }
            else {
              *(int *)(*piVar3 + 8) = piVar3[1];
            }
            *(uint *)*piVar3 = *(uint *)*piVar3 & ~piVar3[1];
          }
          else if (uVar2 - 0xd < 5) {
            InputPort[iVar5 + 4] = 8;
            InputPort[iVar5 + 3] = bVar1;
            InputPort[iVar5 + 7] = 0;
          }
        }
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 8;
      piVar3 = piVar3 + 0xf;
    } while (iVar4 != 4);
  }
  return param_3;
}



/* ---------------------------------------------------------------- */
/* Device2Ioctl @ 00010688  (1068 bytes) */

undefined4 Device2Ioctl(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined1 *puVar9;
  int iVar10;
  undefined1 auStack_30 [5];
  byte local_2b;
  char local_2a;
  char local_29 [13];
  
  uVar3 = *(uint *)(((uint)auStack_30 & 0xffffe000) + 8);
  uVar5 = param_4 + 0xb;
  uVar6 = uVar5;
  if (param_4 < 0xfffffff5) {
    uVar6 = uVar5 - (uVar3 + 1);
  }
  if (param_4 < 0xfffffff5 && uVar5 <= uVar3) {
    uVar3 = 0;
  }
  if (uVar3 == 0) {
    __copy_from_user(&local_2b,param_4,0xb);
  }
  else {
    __memzero(&local_2b,0xb,param_3,uVar6);
  }
  iVar10 = pAnalog;
  uVar6 = (uint)local_2b;
  iVar8 = (int)local_2a;
  switch(param_3) {
  case 0xc00b7401:
    TestMode = 1;
    Device3State = 0;
    puVar9 = (undefined1 *)(pAnalog + 0x1424);
    iVar8 = 0;
    do {
      iVar7 = iVar8 + 1;
      InputPortFloat(iVar8);
      puVar9[4] = 0x7e;
      *puVar9 = 0x7e;
      puVar9 = puVar9 + 1;
      iVar8 = iVar7;
    } while (iVar7 != 4);
    puVar9 = (undefined1 *)(iVar10 + 0x142c);
    iVar10 = 0;
    do {
      iVar8 = iVar10 + 1;
      OutputPortFloat(iVar10);
      puVar9[4] = 0x7e;
      *puVar9 = 0x7e;
      puVar9 = puVar9 + 1;
      iVar10 = iVar8;
    } while (iVar8 != 4);
    break;
  case 0xc00b7402:
    OutputPort[0x2b] = 0;
    Device3State = 0;
    TestMode = 0;
    InputPort[4] = 0;
    InputPort[0xc] = 0;
    InputPort[0x14] = 0;
    InputPort[0x1c] = 0;
    OutputPort[7] = 0;
    OutputPort[0x13] = 0;
    OutputPort[0x1f] = 0;
    break;
  case 0xc00b7403:
    if (iVar8 != 0) {
      iVar8 = iVar8 + -1;
      if (uVar6 < 4) {
        uVar3 = Device1GetInputPins();
        for (uVar6 = 0; (uVar6 & 0xff) < 5 && (int)uVar6 < iVar8; uVar6 = uVar6 + 1) {
          if ((uVar3 & 1) == 0) {
            local_29[uVar6] = '0';
          }
          else {
            local_29[uVar6] = '1';
          }
          uVar3 = (uVar3 & 0x1ffff) >> 1;
        }
      }
      else if ((uVar6 < 0x10) || (3 < (uVar6 - 0x10 & 0xff))) {
        uVar6 = 0;
      }
      else {
        uVar3 = Device1GetOutputPins();
        for (uVar6 = 0; (uVar6 & 0xff) < 5 && (int)uVar6 < iVar8; uVar6 = uVar6 + 1) {
          if ((uVar3 & 1) == 0) {
            local_29[uVar6] = '0';
          }
          else {
            local_29[uVar6] = '1';
          }
          uVar3 = (uVar3 & 0x1ffff) >> 1;
        }
      }
      pcVar4 = local_29 + uVar6;
      for (; (int)uVar6 < iVar8; uVar6 = uVar6 + 1) {
        *pcVar4 = ' ';
        pcVar4 = pcVar4 + 1;
      }
      local_29[uVar6] = '\0';
    }
    uVar6 = *(uint *)(((uint)auStack_30 & 0xffffe000) + 8);
    if (param_4 < 0xfffffff5 && param_4 + 0xb <= uVar6) {
      uVar6 = 0;
    }
    if (uVar6 == 0) {
      __copy_to_user(param_4,&local_2b,0xb);
    }
    break;
  case 0xc00b7404:
    if (iVar8 - 1U < 0xf) {
      if (uVar6 < 4) {
        piVar1 = (int *)(InputPortPin + uVar6 * 0x3c + 4);
        uVar6 = 0;
        while (piVar2 = piVar1, uVar3 = uVar6 + 1, (uVar6 & 0xff) < 5 && (int)uVar6 < iVar8) {
          if (local_29[uVar6] == '0') {
            *(int *)(*piVar2 + 0xc) = piVar2[1];
            *(uint *)*piVar2 = *(uint *)*piVar2 & ~piVar2[1];
          }
          if (local_29[uVar6] == '1') {
            *(int *)(*piVar2 + 8) = piVar2[1];
            *(uint *)*piVar2 = *(uint *)*piVar2 & ~piVar2[1];
          }
          pcVar4 = local_29 + uVar6;
          piVar1 = piVar2 + 3;
          uVar6 = uVar3;
          if (*pcVar4 == 'X' || *pcVar4 == 'x') {
            *(uint *)*piVar2 = *(uint *)*piVar2 | piVar2[1];
            piVar1 = piVar2 + 3;
          }
        }
      }
      else if ((0xf < uVar6) && (uVar6 = uVar6 - 0x10 & 0xff, uVar6 < 4)) {
        Device1GetOutputPins(uVar6);
        piVar1 = (int *)(OutputPortPin + uVar6 * 0x3c + 4);
        uVar6 = 0;
        while (piVar2 = piVar1, uVar3 = uVar6 + 1, (uVar6 & 0xff) < 5 && (int)uVar6 < iVar8) {
          if (local_29[uVar6] == '0') {
            *(int *)(*piVar2 + 0xc) = piVar2[1];
            *(uint *)*piVar2 = *(uint *)*piVar2 & ~piVar2[1];
          }
          if (local_29[uVar6] == '1') {
            *(int *)(*piVar2 + 8) = piVar2[1];
            *(uint *)*piVar2 = *(uint *)*piVar2 & ~piVar2[1];
          }
          pcVar4 = local_29 + uVar6;
          piVar1 = piVar2 + 3;
          uVar6 = uVar3;
          if (*pcVar4 == 'X' || *pcVar4 == 'x') {
            *(uint *)*piVar2 = *(uint *)*piVar2 | piVar2[1];
            piVar1 = piVar2 + 3;
          }
        }
      }
    }
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 00010ad8  (248 bytes) */

void cleanup_module(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  uVar2 = AdcPowerPin._20_4_;
  uVar1 = AdcPowerPin._16_4_;
  uVar4 = *(uint *)AdcPowerPin._16_4_;
  *(undefined4 *)(AdcPowerPin._16_4_ + 0xc) = AdcPowerPin._20_4_;
  *(uint *)uVar1 = uVar4 & ~uVar2;
  *(undefined4 *)(OutputPortPin._148_4_ + 8) = OutputPortPin._152_4_;
  *(uint *)OutputPortPin._148_4_ = *(uint *)OutputPortPin._148_4_ & ~OutputPortPin._152_4_;
  hrtimer_cancel(Device3Timer);
  iVar5 = 0;
  do {
    iVar6 = iVar5 + 1;
    InputPortFloat(iVar5);
    iVar5 = iVar6;
  } while (iVar6 != 4);
  misc_deregister(Device3);
  misc_deregister(Device2);
  hrtimer_cancel(Device1Timer);
  SpiExit();
  iVar5 = (int)pInputs;
  pAnalog = AnalogDefault;
  pInputs = AnalogDefault;
  iVar6 = 0;
  do {
    iVar3 = ((uint)(iVar5 + iVar6) >> 0xc) - 0xc0000;
    *(uint *)(mem_map + iVar3 * 0x20) = *(uint *)(mem_map + iVar3 * 0x20) & 0xfffffbff;
    iVar6 = iVar6 + 0x1000;
  } while (iVar6 != 0x2000);
  kfree(kmalloc_ptr);
  misc_deregister(Device1);
  davinci_iounmap(GpioBase);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Mmap @ 00010bec  (80 bytes) */

undefined4 Device1Mmap(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = remap_pfn_range(param_2,*(int *)(param_2 + 4),pAnalog >> 0xc,
                          *(int *)(param_2 + 8) - *(int *)(param_2 + 4),pgprot_user | 0x180);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = 0xfffffff5;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 00010c44  (380 bytes) */

int Device1Read(undefined4 param_1,int param_2,uint param_3)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  size_t __maxlen;
  undefined1 *puVar4;
  int iVar5;
  char *__format;
  undefined1 uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = 0;
  uVar2 = 0;
  do {
    uVar7 = uVar2;
    uVar2 = Device1GetInputPins(uVar7 & 0xff);
    puVar4 = (undefined1 *)(param_2 + iVar8);
    iVar9 = 0;
    iVar3 = iVar8;
    do {
      iVar5 = iVar3;
      iVar3 = iVar5 + 1;
      if ((uVar2 & 1) == 0) {
        uVar6 = 0x30;
      }
      else {
        uVar6 = 0x31;
      }
      iVar9 = iVar9 + 1;
      *puVar4 = uVar6;
      uVar2 = (uVar2 & 0x1ffff) >> 1;
      puVar4 = puVar4 + 1;
    } while (iVar9 != 5);
    uVar2 = Device1GetOutputPins(uVar7 & 0xff);
    puVar4 = (undefined1 *)(param_2 + iVar3);
    iVar9 = 0;
    iVar3 = iVar5 + 2;
    do {
      iVar5 = iVar3;
      if ((uVar2 & 1) == 0) {
        uVar6 = 0x30;
      }
      else {
        uVar6 = 0x31;
      }
      iVar9 = iVar9 + 1;
      *puVar4 = uVar6;
      uVar2 = (uVar2 & 0x1ffff) >> 1;
      puVar4 = puVar4 + 1;
      iVar3 = iVar5 + 1;
    } while (iVar9 != 5);
    *(undefined1 *)(param_2 + iVar5) = 0x20;
    iVar8 = iVar8 + 0xb;
    uVar2 = uVar7 + 1;
  } while (uVar7 + 1 != 4);
  *(undefined1 *)(param_2 + 0x2c) = 0xd;
  *(undefined1 *)(param_2 + 0x2d) = 0x1b;
  *(undefined1 *)(param_2 + 0x2e) = 0x5b;
  *(undefined1 *)(param_2 + 0x2f) = 0x42;
  iVar3 = uVar7 + 0x2d;
  iVar8 = 0;
  uVar2 = 5;
  while( true ) {
    __maxlen = 6;
    __format = "%04u ";
    if (0xf < iVar8 || param_3 <= uVar2) break;
    if (iVar8 == 0xf) {
      uVar1 = *(ushort *)(pInputs + 0x1e);
      __maxlen = 7;
      __format = "%04u\r";
    }
    else {
      uVar1 = *(ushort *)(pInputs + iVar8 * 2);
    }
    uVar2 = snprintf((char *)(param_2 + iVar3),__maxlen,__format,(uint)uVar1);
    iVar8 = iVar8 + 1;
    iVar3 = iVar3 + uVar2;
    param_3 = param_3 - uVar2;
  }
  *(undefined1 *)(param_2 + iVar3) = 0x1b;
  *(undefined1 *)(param_2 + iVar3 + 1) = 0x5b;
  *(undefined1 *)(param_2 + iVar3 + 2) = 0x41;
  return iVar3 + 3;
}



/* ---------------------------------------------------------------- */
/* SpiInit @ 00010dcc  (144 bytes) */

void SpiInit(void)

{
  int iVar1;
  
  __request_region(&iomem_resource,0x1c41000,0x68,"analog_module",0);
  iVar1 = davinci_ioremap(0x1c41000,0x68,0);
  Spi0 = iVar1;
  SpiSaveReg();
  *(undefined4 *)(iVar1 + 4) = 3;
  *(undefined4 *)(iVar1 + 0x14) = 0xe08;
  *(undefined4 *)(iVar1 + 0x3c) = 0;
  *(undefined **)(iVar1 + 0x50) = &DAT_00014a10;
  *(undefined4 *)(iVar1 + 0x48) = 0xa0a0a0a;
  *(undefined4 *)(iVar1 + 8) = 0;
  *(undefined4 *)(iVar1 + 0x4c) = 8;
  *(undefined4 *)(iVar1 + 4) = 0x1000003;
  return;
}



/* ---------------------------------------------------------------- */
/* SetGpio @ 00010e7c  (148 bytes) */

void SetGpio(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = da8xx_syscfg0_base;
  if ((int)param_1 < 0) {
    return;
  }
  iVar3 = 0;
  while( true ) {
    if (*(uint *)(MuxRegMap + iVar3 * 0x10) == 0xffffffff) {
      printk("*   GP%d_%-2d  ********* ERROR not found *********\n",(int)param_1 >> 4,param_1 & 0xf)
      ;
      return;
    }
    if (*(uint *)(MuxRegMap + iVar3 * 0x10) == param_1) break;
    iVar3 = iVar3 + 1;
  }
  iVar2 = (uint)*(ushort *)(MuxRegMap + iVar3 * 0x10 + 4) * 4 + 0x120;
  uVar4 = *(uint *)(da8xx_syscfg0_base + iVar2) & *(uint *)(MuxRegMap + iVar3 * 0x10 + 8);
  *(uint *)(da8xx_syscfg0_base + iVar2) = uVar4;
  *(uint *)(iVar1 + iVar2) = uVar4 | *(uint *)(MuxRegMap + iVar3 * 0x10 + 0xc);
  return;
}



/* ---------------------------------------------------------------- */
/* NxtColorCommStart @ 00010f1c  (164 bytes) */

void NxtColorCommStart(uint param_1,undefined1 param_2)

{
  bool bVar1;
  
  bVar1 = NxtColorInitInUse == 0;
  *(undefined1 *)((int)&NxtColorCmd + param_1) = param_2;
  *(undefined1 *)((int)&NxtColorState + param_1) = 1;
  *(undefined1 *)((int)&NxtColorBitCnt + param_1) = 0;
  *(undefined1 *)((int)&NxtColorInitCnt + param_1) = 0;
  *(undefined1 *)((int)&NxtColorBytePnt + param_1) = 0;
  *(undefined1 *)((int)&NxtColorByteCnt + param_1) = 0;
  if (bVar1) {
    NxtColorTime._0_4_ = 200000;
    NxtColorTime._4_4_ = 0;
    hrtimer_init(NxtColorTimer,1,1);
    NxtColorTimer._32_4_ = NxtColorCommIntr;
    hrtimer_start(NxtColorTimer,NxtColorCommIntr,(undefined4)NxtColorTime,NxtColorTime._4_4_,1);
  }
  NxtColorInitInUse = NxtColorInitInUse | (byte)(1 << (param_1 & 0xff));
  return;
}



/* ---------------------------------------------------------------- */
/* Device1TimerInterrupt1 @ 00010fd4  (1044 bytes) */

undefined4 Device1TimerInterrupt1(int param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined2 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  ushort uVar9;
  undefined4 extraout_r1;
  uint *puVar10;
  int iVar11;
  undefined4 *puVar12;
  undefined1 *puVar13;
  uint uVar14;
  uint uVar15;
  ushort *puVar16;
  uint uVar17;
  undefined2 *puVar18;
  uint uVar19;
  int iVar20;
  bool bVar21;
  bool bVar22;
  undefined4 local_40;
  undefined4 uStack_3c;
  ushort auStack_32 [3];
  
  uVar8 = NextTime._4_4_;
  uVar7 = (undefined4)NextTime;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_40);
  hrtimer_forward(param_1,extraout_r1,local_40,uStack_3c,uVar7,uVar8);
  iVar20 = pInputs;
  puVar6 = pAnalog;
  uVar17 = (uint)NxtPointer;
  if ((uVar17 == 0) && (InputPoint2 = InputPoint2 + 1, 3 < InputPoint2)) {
    InputPoint2 = NxtPointer;
  }
  if (Color == '\0') {
    uVar15 = (uint)InputPoint1;
    do {
      puVar16 = (ushort *)(iVar20 + uVar15 * 2);
      bVar1 = Reading1[uVar17];
      if (((&MuxSetup1)[uVar17] & 0x20) == 0) {
        bVar2 = InputReadMap[(byte)(&MuxSetup1)[uVar17] & 0xf];
      }
      else {
        bVar2 = InputReadMap[uVar15];
      }
      if ((bVar1 & 0x20) == 0) {
        if ((bVar1 & 0xf0) == 0) {
          puVar16 = (ushort *)(iVar20 + (uint)bVar1 * 2);
        }
        else {
          puVar16 = auStack_32;
        }
      }
      else {
        uVar15 = uVar15 + 1 & 0xff;
        if (0xf < uVar15) {
          uVar15 = 8;
        }
      }
      uVar9 = SpiUpdate((bVar2 & 0xf) << 7 | 0x1840);
      uVar17 = uVar17 + 1 & 0xff;
      bVar1 = Reading1[uVar17 + 9];
      *puVar16 = uVar9 & 0xfff;
    } while (bVar1 == 0);
    bVar22 = 8 < uVar17;
    bVar21 = uVar17 == 9;
    puVar12 = (undefined4 *)(Time1 + (bVar1 - 1) * 8);
    InputPoint1 = (byte)uVar15;
  }
  else {
    uVar19 = (uint)InputPoint2;
    uVar15 = (uint)InputPoint1;
    do {
      bVar1 = MuxSetup2[uVar17];
      if ((bVar1 & 0x20) == 0) {
        if ((bVar1 & 0x10) == 0) {
          puVar13 = &MuxSetup1 + (bVar1 & 0xf);
        }
        else {
          puVar13 = &UNK_00012efc + uVar19;
        }
      }
      else {
        puVar13 = &MuxSetup1 + uVar15;
      }
      bVar1 = Reading2[uVar17];
      if ((bVar1 & 0x20) == 0) {
        if ((bVar1 & 0x10) == 0) {
          if ((bVar1 & 0xf0) == 0) {
            puVar16 = (ushort *)(iVar20 + (uint)bVar1 * 2);
          }
          else {
            puVar16 = auStack_32;
          }
        }
        else {
          puVar16 = puVar6 + uVar19 * 0x24 + (bVar1 & 3) + 0x997;
        }
      }
      else {
        puVar16 = (ushort *)(iVar20 + uVar15 * 2);
        uVar15 = uVar15 + 1 & 0xff;
        if (0xf < uVar15) {
          uVar15 = 8;
        }
      }
      uVar9 = SpiUpdate(((byte)puVar13[10] & 0xf) << 7 | 0x1840);
      *puVar16 = uVar9 & 0xfff;
      if (*(char *)((int)&NxtcolorLatchedCmd + uVar19) == '\r') {
        if ((ClockHigh2[uVar17] != '\0') && (*(char *)((int)&Nxtcolor + uVar19) != '\0')) {
          if (ClockHigh2[uVar17] == '\x01') {
            iVar11 = uVar19 * 0x3c;
            *(undefined4 *)(*(int *)(InputPortPin + iVar11 + 0x1c) + 8) =
                 *(undefined4 *)(InputPortPin + iVar11 + 0x20);
            puVar10 = *(uint **)(InputPortPin + iVar11 + 0x1c);
            uVar14 = *puVar10 & ~*(uint *)(InputPortPin + iVar11 + 0x20);
          }
          else {
            puVar10 = *(uint **)(InputPortPin + uVar19 * 0x3c + 0x1c);
            uVar14 = *puVar10 | *(uint *)(InputPortPin + uVar19 * 0x3c + 0x20);
          }
          *puVar10 = uVar14;
        }
        if ((ClockLow2[uVar17] != '\0') && (*(char *)((int)&Nxtcolor + uVar19) != '\0')) {
          iVar11 = uVar19 * 0x3c;
          *(undefined4 *)(*(int *)(InputPortPin + iVar11 + 0x1c) + 0xc) =
               *(undefined4 *)(InputPortPin + iVar11 + 0x20);
          **(uint **)(InputPortPin + iVar11 + 0x1c) =
               **(uint **)(InputPortPin + iVar11 + 0x1c) & ~*(uint *)(InputPortPin + iVar11 + 0x20);
        }
      }
      uVar17 = uVar17 + 1 & 0xff;
    } while ((byte)ClockLow2[uVar17 + 0xe] == 0);
    bVar22 = 0xd < uVar17;
    bVar21 = uVar17 == 0xe;
    puVar12 = (undefined4 *)(Time2 + ((byte)ClockLow2[uVar17 + 0xe] - 1) * 8);
    InputPoint1 = (byte)uVar15;
  }
  puVar6 = pAnalog;
  NextTime._0_4_ = *puVar12;
  NextTime._4_4_ = puVar12[1];
  NxtPointer = (byte)uVar17;
  if (bVar22 && !bVar21) {
    NxtPointer = '\0';
  }
  if (NxtPointer == '\0') {
    puVar16 = pAnalog + 0x970;
    Color = '\0';
    puVar18 = pAnalog;
    iVar20 = 0;
    do {
      cVar3 = *(char *)((int)&NxtColorActive + iVar20);
      if (cVar3 == '\0') {
        uVar9 = puVar16[4];
        iVar11 = iVar20 * 300 + (uint)uVar9;
        uVar17 = uVar9 + 1;
        puVar6[iVar11 + 0x10] = *puVar18;
        uVar4 = puVar18[4];
        puVar16[4] = (ushort)uVar17;
        if (299 < (uVar17 & 0xffff)) {
          puVar16[4] = 0;
        }
        puVar6[iVar11 + 0x4c0] = uVar4;
        uVar5 = puVar16[8];
        *puVar16 = uVar9;
        if ((uVar5 == puVar16[4]) && (puVar16[8] = uVar5 + 1, 299 < (ushort)(uVar5 + 1))) {
          puVar16[8] = 0;
        }
      }
      else {
        Color = '\x01';
      }
      *(char *)((int)&Nxtcolor + iVar20) = cVar3;
      iVar11 = iVar20 + 1;
      *(undefined1 *)((int)puVar6 + iVar20 + 0x1420) = 1;
      puVar18 = puVar18 + 1;
      puVar16 = puVar16 + 1;
      iVar20 = iVar11;
    } while (iVar11 != 4);
    *(undefined1 *)((int)&NxtcolorLatchedCmd + (uint)InputPoint2) =
         *(undefined1 *)((int)&NxtcolorCmd + (uint)InputPoint2);
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* Device3TimerInterrupt1 @ 00011404  (3580 bytes) */

undefined4 Device3TimerInterrupt1(int param_1)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined2 uVar6;
  int iVar7;
  undefined4 extraout_r1;
  byte bVar8;
  undefined1 uVar9;
  undefined1 *puVar10;
  uint uVar11;
  uint uVar12;
  undefined1 *puVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  undefined4 local_38;
  undefined4 uStack_34;
  
  uVar5 = Device3Time._4_4_;
  uVar4 = (undefined4)Device3Time;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_38);
  hrtimer_forward(param_1,extraout_r1,local_38,uStack_34,uVar4,uVar5);
  if (Device3State == '\x01') {
    Device3StateTimer = 0;
    Device3State = 2;
  }
  else if (Device3State == '\0') {
    if (TestMode != '\0') {
      return 1;
    }
    Device3State = 1;
  }
  else {
    if (Device3State != '\x02') {
      uVar12 = 0;
      puVar13 = InputPortPin;
      iVar16 = 0;
      iVar15 = 0;
      do {
        uVar11 = uVar12 & 0xff;
        switch(InputPort[iVar16 + 4]) {
        case 0:
          *(undefined1 *)((int)&NxtColorActive + uVar12) = 0;
          NxtColorCommStop(uVar11);
          InputPortFloat(uVar12);
          *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 0x7e;
          *(undefined1 *)(pAnalog + uVar12 + 0x1428) = 0x7e;
          InputPort[iVar16 + 4] = 1;
          InputPort[iVar16 + 6] = 0;
          goto LAB_00011980;
        case 1:
          cVar1 = InputPort[iVar16 + 7];
          InputPort[iVar16 + 7] = cVar1 + 1U;
          if ((byte)(cVar1 + 1U) < 2) break;
          InputPort[iVar16 + 4] = 2;
          goto LAB_00011be0;
        case 2:
          if ((*(uint *)(puVar13 + 0x14) & *(uint *)(*(int *)(puVar13 + 0x10) + 0x10)) == 0) {
            bVar8 = 2;
          }
          else {
            bVar8 = 0;
          }
          if (*(short *)(pAnalog + uVar12 * 2) < 0xf5b) {
            if (bVar8 == 0) {
              bVar8 = 0x40;
            }
            else {
              bVar8 = 0x42;
            }
          }
          if ((*(uint *)(puVar13 + 0x20) & *(uint *)(*(int *)(puVar13 + 0x1c) + 0x10)) == 0) {
            bVar8 = bVar8 | 4;
          }
          if ((*(uint *)(puVar13 + 0x2c) & *(uint *)(*(int *)(puVar13 + 0x28) + 0x10)) != 0) {
            bVar8 = bVar8 | 8;
          }
          if (InputPort[iVar16 + 6] != bVar8) {
            InputPort[iVar16 + 6] = bVar8;
            InputPort[iVar16 + 7] = 0;
          }
          if ((InputPort[iVar16 + 6] != '\0') &&
             (cVar1 = InputPort[iVar16 + 7], InputPort[iVar16 + 7] = cVar1 + 1U,
             0x22 < (byte)(cVar1 + 1U))) {
            uVar9 = 5;
            goto LAB_00011c2c;
          }
          break;
        default:
          uVar9 = 0;
LAB_00011c2c:
          InputPort[iVar16 + 4] = uVar9;
          break;
        case 5:
          bVar8 = InputPort[iVar16 + 6];
          if ((bVar8 & 2) == 0) {
            if ((bVar8 & 0x40) == 0) {
              if ((bVar8 & 8) == 0) {
                uVar9 = 0;
                if ((bVar8 & 4) != 0) {
                  uVar9 = 0x11;
                }
              }
              else {
                uVar9 = 0xf;
              }
            }
            else {
              uVar9 = 0xd;
            }
          }
          else {
            uVar9 = 6;
          }
          InputPort[iVar16 + 4] = uVar9;
          *(undefined2 *)(pAnalog + (uVar12 + 0x970) * 2) = 0;
          *(undefined2 *)(pAnalog + (uVar12 + 0x974) * 2) = 0;
          *(undefined2 *)(pAnalog + (uVar12 + 0x978) * 2) = 0;
          break;
        case 6:
          InputPort[iVar16 + 2] = 1;
          InputPortFloat(uVar12);
          bVar8 = InputPort[iVar16 + 6];
          InputPort[iVar16 + 7] = 0;
          InputPort[iVar16 + 4] = 0xc;
          iVar14 = pAnalog;
          if ((bVar8 & 0xc) == 8) {
            if (0x50 < *(short *)(pAnalog + uVar12 * 2)) {
              *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 0x7b;
              uVar9 = 0x78;
              puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
              goto LAB_000118c0;
            }
            *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 4;
            *(undefined1 *)(pAnalog + uVar12 + 0x1428) = 0x76;
            InputPort[iVar16 + 4] = 8;
          }
          else {
            if ((bVar8 & 4) == 0) {
              iVar7 = uVar12 * 2;
              if (*(short *)(pAnalog + iVar7) < 0x51) {
                *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 4;
                *(undefined1 *)(pAnalog + uVar12 + 0x1428) = 0x76;
                uVar9 = 8;
              }
              else {
                if (0xf5b < *(short *)(pAnalog + iVar7)) {
                  *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 1;
                  uVar9 = 0x77;
                  puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
                  goto LAB_000118c0;
                }
                if (0x50 < (ushort)(*(short *)(pAnalog + iVar7) - 0x2b9U)) {
                  *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 3;
                  goto LAB_000118b0;
                }
                InputPort[iVar16 + 7] = 0;
                *(undefined2 *)(InputPort + iVar16) = *(undefined2 *)(iVar14 + iVar7);
                uVar9 = 7;
              }
              goto LAB_00011c2c;
            }
            if ((bVar8 & 8) == 0) {
              *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 2;
              uVar9 = 0x77;
              puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
            }
            else {
              *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 0x65;
              uVar9 = 0x77;
              puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
            }
LAB_000118c0:
            *puVar10 = uVar9;
          }
          break;
        case 7:
          cVar1 = InputPort[iVar16 + 7];
          InputPort[iVar16 + 7] = cVar1 + 1U;
          iVar14 = pAnalog;
          if (1 < (byte)(cVar1 + 1U)) {
            InputPort[iVar16 + 4] = 0xc;
            iVar7 = (int)*(short *)(iVar14 + uVar12 * 2);
            if (((int)(*(ushort *)(InputPort + iVar16) - 10) < iVar7) &&
               (iVar7 < (int)(*(ushort *)(InputPort + iVar16) + 10))) {
              *(undefined1 *)(iVar14 + uVar12 + 0x1424) = 1;
              uVar9 = 0x77;
              puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
            }
            else {
              *(undefined1 *)(iVar14 + uVar12 + 0x1424) = 3;
LAB_000118b0:
              puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
              uVar9 = 0x77;
            }
            goto LAB_000118c0;
          }
          break;
        case 8:
          *(undefined1 *)((int)&NxtcolorCmd + uVar12) = 0;
          NxtColorCommStop(uVar11);
          InputPort[iVar16 + 4] = 9;
LAB_00011980:
          InputPort[iVar16 + 7] = 0;
          break;
        case 9:
          if (*(char *)((int)&NxtcolorCmd + uVar12) == *(char *)((int)&NxtcolorLatchedCmd + uVar12))
          {
            NxtColorCommStart(uVar11,InputPort[iVar16 + 3]);
            uVar9 = 0xb;
            goto LAB_00011c2c;
          }
          break;
        case 0xb:
          iVar7 = NxtColorCommReady(uVar11);
          iVar14 = pAnalog;
          if (iVar7 != 0) {
            *(undefined1 *)((int)&NxtcolorCmd + uVar12) = InputPort[iVar16 + 3];
            iVar7 = 0;
            InputPort[iVar16 + 4] = 0xc;
            InputPort[iVar16 + 7] = 0;
            puVar10 = NxtColorBuffer + uVar12 * 0x36;
            do {
              *(undefined1 *)(iVar14 + 0x12f8 + iVar15 + iVar7) = *puVar10;
              iVar7 = iVar7 + 1;
              puVar10 = puVar10 + 1;
            } while (iVar7 != 0x36);
            NxtColorCommStop(uVar11);
            *(undefined1 *)((int)&NxtColorActive + uVar12) = 1;
          }
          cVar1 = InputPort[iVar16 + 7];
          InputPort[iVar16 + 7] = cVar1 + 1U;
          if (0x32 < (byte)(cVar1 + 1U)) {
            InputPort[iVar16 + 4] = 0xc;
            InputPort[iVar16 + 7] = 0;
            NxtColorCommStop(uVar11);
          }
          break;
        case 0xc:
          iVar14 = *(int *)(puVar13 + 0x10);
          uVar11 = *(uint *)(puVar13 + 0x14);
          goto LAB_00011bf4;
        case 0xd:
          sVar3 = *(short *)(pAnalog + uVar12 * 2);
          if (sVar3 < 0x9eb) {
            if (sVar3 < 0x51) {
              *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 0x7d;
              uVar9 = 0x7a;
              puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
            }
            else {
              *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 0x7d;
              uVar9 = 0x79;
              puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
            }
          }
          else {
            uVar9 = 0x7f;
            *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 0x7f;
            puVar10 = (undefined1 *)(pAnalog + uVar12 + 0x1428);
          }
          *puVar10 = uVar9;
          uVar9 = 0xe;
          goto LAB_00011bd4;
        case 0xe:
          if (*(short *)(pAnalog + uVar12 * 2) < 0xf5c) goto LAB_00011be0;
          goto LAB_00011c04;
        case 0xf:
          *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 0x7b;
          *(undefined1 *)(pAnalog + uVar12 + 0x1428) = 0x78;
          uVar9 = 0x10;
          goto LAB_00011bd4;
        case 0x10:
          if ((*(uint *)(puVar13 + 0x2c) & *(uint *)(*(int *)(puVar13 + 0x28) + 0x10)) != 0)
          goto LAB_00011be0;
          cVar1 = InputPort[iVar16 + 7];
          InputPort[iVar16 + 7] = cVar1 + 1U;
          if (9 < (byte)(cVar1 + 1U)) {
            InputPort[iVar16 + 4] = 0;
            InputPort[iVar16 + 2] = 0;
          }
          break;
        case 0x11:
          *(undefined1 *)(pAnalog + uVar12 + 0x1424) = 0x7f;
          *(undefined1 *)(pAnalog + uVar12 + 0x1428) = 0x7f;
          uVar9 = 0x12;
LAB_00011bd4:
          InputPort[iVar16 + 4] = uVar9;
          InputPort[iVar16 + 2] = 1;
LAB_00011be0:
          InputPort[iVar16 + 7] = 0;
          break;
        case 0x12:
          iVar14 = *(int *)(puVar13 + 0x1c);
          uVar11 = *(uint *)(puVar13 + 0x20);
LAB_00011bf4:
          if ((uVar11 & *(uint *)(iVar14 + 0x10)) == 0) {
            InputPort[iVar16 + 7] = 0;
          }
          else {
LAB_00011c04:
            cVar1 = InputPort[iVar16 + 7];
            InputPort[iVar16 + 7] = cVar1 + 1U;
            if (9 < (byte)(cVar1 + 1U)) {
              InputPort[iVar16 + 4] = 0;
              InputPort[iVar16 + 2] = 0;
            }
          }
        }
        iVar16 = iVar16 + 8;
        uVar12 = uVar12 + 1;
        puVar13 = puVar13 + 0x3c;
        iVar15 = iVar15 + 0x48;
      } while (iVar16 != 0x20);
      iVar14 = 0x14ff9;
      puVar13 = OutputPortPin;
      iVar16 = 0x14ffc;
      iVar15 = 0;
      do {
        switch(*(undefined1 *)(iVar16 + -3)) {
        case 0:
          OutputPortFloat(iVar15);
          *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 0x7e;
          *(undefined1 *)(pAnalog + iVar15 + 0x1430) = 0x7e;
          *(undefined1 *)(iVar14 + 2) = 0;
          *(undefined1 *)(iVar16 + -3) = 1;
          *(undefined1 *)(iVar14 + 3) = 0;
          break;
        case 1:
          bVar8 = *(char *)(iVar14 + 3) + 1;
          *(byte *)(iVar14 + 3) = bVar8;
          if (1 < bVar8) {
            *(undefined1 *)(iVar14 + 3) = 0;
            uVar9 = 2;
            goto LAB_00012274;
          }
          break;
        case 2:
          bVar8 = 0;
          if ((*(uint *)(puVar13 + 0x38) & *(uint *)(*(int *)(puVar13 + 0x34) + 0x10)) != 0) {
            bVar8 = 0x10;
          }
          if (0xa4 < (ushort)(*(short *)(pAnalog + iVar15 * 2 + 0x10) - 0x7adU)) {
            bVar8 = bVar8 | 0x40;
          }
          if (*(byte *)(iVar14 + 2) != bVar8) {
            *(byte *)(iVar14 + 2) = bVar8;
            *(undefined1 *)(iVar14 + 3) = 0;
          }
          if ((*(char *)(iVar14 + 2) != '\0') &&
             (bVar8 = *(char *)(iVar14 + 3) + 1, *(byte *)(iVar14 + 3) = bVar8, 0x22 < bVar8)) {
            uVar6 = __aeabi_idiv(*(short *)(pAnalog + iVar15 * 2 + 0x10) * 5000,0xfff);
            *(undefined1 *)(iVar14 + 3) = 0;
            *(undefined2 *)(iVar16 + -10) = uVar6;
            uVar9 = 4;
LAB_00011e18:
            *(undefined1 *)(iVar16 + -3) = uVar9;
            **(uint **)(puVar13 + 0x34) = **(uint **)(puVar13 + 0x34) | *(uint *)(puVar13 + 0x38);
          }
          break;
        case 3:
          bVar8 = *(char *)(iVar14 + 3) + 1;
          *(byte *)(iVar14 + 3) = bVar8;
          if (1 < bVar8) {
            uVar6 = __aeabi_idiv(*(short *)(pAnalog + iVar15 * 2 + 0x10) * 5000,0xfff);
            *(undefined2 *)(iVar16 + -8) = uVar6;
            *(undefined1 *)(iVar16 + -3) = 5;
            *(undefined4 *)(*(int *)(puVar13 + 0x1c) + 0xc) = *(undefined4 *)(puVar13 + 0x20);
            **(uint **)(puVar13 + 0x1c) = **(uint **)(puVar13 + 0x1c) & ~*(uint *)(puVar13 + 0x20);
            if ((ushort)(*(short *)(iVar16 + -8) - 0x4b0U) < 400) {
              *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 9;
              puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
            }
            else if ((ushort)(*(short *)(iVar16 + -8) - 0x640U) < 400) {
              *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 8;
              puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
            }
            else {
              *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 7;
              puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
            }
            *puVar10 = 0x7d;
            *(undefined1 *)(iVar16 + -6) = 1;
            uVar9 = 0x13;
            goto LAB_00012274;
          }
          break;
        case 4:
          bVar8 = *(char *)(iVar14 + 3) + 1;
          *(byte *)(iVar14 + 3) = bVar8;
          if (1 < bVar8) {
            uVar6 = __aeabi_idiv(*(short *)(pAnalog + iVar15 * 2 + 0x10) * 5000,0xfff);
            uVar9 = 5;
            *(undefined2 *)(iVar16 + -8) = uVar6;
            goto LAB_00011e18;
          }
          break;
        case 5:
          uVar12 = (uint)*(ushort *)(iVar16 + -10);
          uVar2 = *(ushort *)(iVar16 + -8);
          *(undefined1 *)(iVar16 + -3) = 0x13;
          if (((uVar12 + 0x31) - (uint)uVar2) * 0x10000 < 0x620001) {
            if (((((uVar12 - 0x960) * 0x10000 < 0xc80001) && ((*(byte *)(iVar14 + 2) & 0x10) != 0))
                || (uVar12 < 100)) ||
               (((uVar12 - 0x28a) * 0x10000 < 0xc80001 || ((uVar12 - 0xaf0) * 0x10000 < 0x3840001)))
               ) {
              *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 0x7f;
              *(undefined1 *)(pAnalog + iVar15 + 0x1430) = 0x7f;
              goto LAB_000120cc;
            }
            if (uVar12 < 0x960) {
              if ((uVar12 - 0x47e & 0xffff) < 0x4b0) {
                *(ushort *)(pAnalog + (iVar15 + 0xa0c) * 2) = *(ushort *)(iVar16 + -10);
                goto LAB_00012070;
              }
              if ((uVar12 - 0x352 & 0xffff) < 300) {
                *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 0x7d;
                uVar9 = 0x7c;
                puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
              }
              else if ((uVar12 - 0x1c2) * 0x10000 < 0xc70001) {
                *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 9;
                uVar9 = 0x7d;
                puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
              }
              else if ((uVar12 - 0xfa) * 0x10000 < 0xc70001) {
                *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 8;
                uVar9 = 0x7d;
                puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
              }
              else {
                *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 7;
                uVar9 = 0x7d;
                puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
              }
              goto LAB_000120c8;
            }
            *(undefined4 *)(*(int *)(puVar13 + 0x1c) + 8) = *(undefined4 *)(puVar13 + 0x20);
            **(uint **)(puVar13 + 0x1c) = **(uint **)(puVar13 + 0x1c) & ~*(uint *)(puVar13 + 0x20);
            *(undefined1 *)(iVar16 + -3) = 3;
          }
          else {
            if ((uVar2 - 0x65 & 0xffff) < 0x8fb) {
              *(ushort *)(pAnalog + (iVar15 + 0xa0c) * 2) = uVar2;
LAB_00012070:
              *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 0x7d;
              uVar9 = 0x7b;
              puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
            }
            else {
              uVar9 = 0x7f;
              *(undefined1 *)(pAnalog + iVar15 + 0x142c) = 0x7f;
              puVar10 = (undefined1 *)(pAnalog + iVar15 + 0x1430);
            }
LAB_000120c8:
            *puVar10 = uVar9;
LAB_000120cc:
            *(undefined1 *)(iVar16 + -6) = 1;
          }
          *(undefined1 *)(iVar14 + 3) = 0;
          break;
        default:
          uVar9 = 0;
LAB_00012274:
          *(undefined1 *)(iVar16 + -3) = uVar9;
          break;
        case 0x13:
          if (0xa4 < (ushort)(*(short *)(pAnalog + iVar15 * 2 + 0x10) - 0x7adU)) {
            *(undefined1 *)(iVar14 + 3) = 0;
          }
          if ((*(uint *)(puVar13 + 0x38) & *(uint *)(*(int *)(puVar13 + 0x34) + 0x10)) != 0) {
            *(undefined1 *)(iVar14 + 3) = 0;
          }
          bVar8 = *(char *)(iVar14 + 3) + 1;
          *(byte *)(iVar14 + 3) = bVar8;
          if (9 < bVar8) {
            *(undefined1 *)(iVar16 + -3) = 0;
            *(undefined1 *)(iVar16 + -6) = 0;
          }
        }
        iVar15 = iVar15 + 1;
        iVar14 = iVar14 + 0xc;
        iVar16 = iVar16 + 0xc;
        puVar13 = puVar13 + 0x3c;
        if (iVar15 == 4) {
          return 1;
        }
      } while( true );
    }
    Device3StateTimer = Device3StateTimer + 1;
    if (Device3StateTimer < 200) {
      return 1;
    }
    Device3State = 3;
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* NxtColorCommIntr @ 000122e4  (1104 bytes) */

undefined4 NxtColorCommIntr(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 extraout_r1;
  uint *puVar3;
  int iVar4;
  undefined1 uVar5;
  uint uVar6;
  byte bVar7;
  char cVar8;
  ushort uVar9;
  undefined1 *puVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 local_30;
  undefined4 uStack_2c;
  
  uVar2 = NxtColorTime._4_4_;
  uVar1 = (undefined4)NxtColorTime;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_30);
  puVar10 = InputPortPin;
  hrtimer_forward(param_1,extraout_r1,local_30,uStack_2c,uVar1,uVar2);
  iVar13 = 0;
  iVar12 = 0;
  iVar11 = 0;
  do {
    if (*(char *)((int)&NxtColorState + iVar13) != '\0') {
      switch(*(char *)((int)&NxtColorState + iVar13)) {
      case '\x01':
        puVar3 = *(uint **)(puVar10 + 0x1c);
        uVar6 = *puVar3 | *(uint *)(puVar10 + 0x20);
LAB_00012400:
        *puVar3 = uVar6;
        *(char *)((int)&NxtColorState + iVar13) = *(char *)((int)&NxtColorState + iVar13) + '\x01';
        break;
      case '\x02':
        iVar4 = *(int *)(puVar10 + 0x1c);
        uVar6 = *(uint *)(puVar10 + 0x20);
        if ((uVar6 & *(uint *)(iVar4 + 0x10)) == 0) {
          *(uint *)(iVar4 + 8) = uVar6;
          puVar3 = *(uint **)(puVar10 + 0x1c);
          uVar6 = *puVar3 & ~*(uint *)(puVar10 + 0x20);
          goto LAB_00012400;
        }
        if (*(char *)((int)&NxtColorInitCnt + iVar13) == '\0') {
          *(uint *)(iVar4 + 8) = uVar6;
          **(uint **)(puVar10 + 0x1c) = **(uint **)(puVar10 + 0x1c) & ~*(uint *)(puVar10 + 0x20);
          goto LAB_00012458;
        }
        *(undefined1 *)((int)&NxtColorState + iVar13) = 4;
        *(undefined2 *)((int)&NxtColorInitTimer + iVar11) = 0;
        break;
      case '\x03':
        *(undefined4 *)(*(int *)(puVar10 + 0x1c) + 0xc) = *(undefined4 *)(puVar10 + 0x20);
        **(uint **)(puVar10 + 0x1c) = **(uint **)(puVar10 + 0x1c) & ~*(uint *)(puVar10 + 0x20);
        bVar7 = *(char *)((int)&NxtColorInitCnt + iVar13) + 1;
        *(byte *)((int)&NxtColorInitCnt + iVar13) = bVar7;
        if (bVar7 < 2) {
          cVar8 = '\x01';
        }
        else {
LAB_00012458:
          cVar8 = *(char *)((int)&NxtColorState + iVar13) + '\x01';
        }
        *(char *)((int)&NxtColorState + iVar13) = cVar8;
        break;
      case '\x04':
        *(undefined4 *)(*(int *)(puVar10 + 0x1c) + 0xc) = *(undefined4 *)(puVar10 + 0x20);
        **(uint **)(puVar10 + 0x1c) = **(uint **)(puVar10 + 0x1c) & ~*(uint *)(puVar10 + 0x20);
        uVar9 = *(short *)((int)&NxtColorInitTimer + iVar11) + 1;
        *(ushort *)((int)&NxtColorInitTimer + iVar11) = uVar9;
        if (499 < uVar9) {
          *(char *)((int)&NxtColorState + iVar13) = *(char *)((int)&NxtColorState + iVar13) + '\x01'
          ;
        }
        break;
      case '\x05':
        *(undefined1 *)((int)&NxtColorBytePnt + iVar13) = 0;
        *(undefined1 *)((int)&NxtColorState + iVar13) = 6;
        *(undefined1 *)((int)&NxtColorTx + iVar13) = 1;
        NxtColorBuffer[iVar12] = *(undefined1 *)((int)&NxtColorCmd + iVar13);
        *(undefined1 *)((int)&NxtColorByteCnt + iVar13) = 1;
        break;
      case '\x06':
        if ((*(char *)((int)&NxtColorBitCnt + iVar13) == '\0') &&
           (*(char *)((int)&NxtColorByteCnt + iVar13) == '\0')) {
          *(undefined1 *)((int)&NxtColorByteCnt + iVar13) = 0x36;
          *(undefined1 *)((int)&NxtColorTx + iVar13) = 0;
          *(undefined1 *)((int)&NxtColorState + iVar13) = 7;
          *(undefined1 *)((int)&NxtColorBytePnt + iVar13) = 0;
        }
        break;
      case '\a':
        if ((*(char *)((int)&NxtColorBitCnt + iVar13) == '\0') &&
           (*(char *)((int)&NxtColorByteCnt + iVar13) == '\0')) {
          uVar5 = 8;
          goto LAB_00012564;
        }
        break;
      default:
        uVar5 = 0;
LAB_00012564:
        *(undefined1 *)((int)&NxtColorState + iVar13) = uVar5;
      }
      cVar8 = *(char *)((int)&NxtColorBitCnt + iVar13);
      if (cVar8 == '\0') {
        if (*(char *)((int)&NxtColorByteCnt + iVar13) != '\0') {
          if (*(char *)((int)&NxtColorTx + iVar13) != '\0') {
            *(undefined1 *)((int)&NxtColorByte + iVar13) =
                 NxtColorBuffer[iVar13 * 0x36 + (uint)*(byte *)((int)&NxtColorBytePnt + iVar13)];
            *(byte *)((int)&NxtColorBytePnt + iVar13) =
                 *(byte *)((int)&NxtColorBytePnt + iVar13) + 1;
          }
          *(undefined1 *)((int)&NxtColorBitCnt + iVar13) = 8;
          *(char *)((int)&NxtColorByteCnt + iVar13) = *(char *)((int)&NxtColorByteCnt + iVar13) + -1
          ;
        }
      }
      else {
        if (*(char *)((int)&NxtColorClkHigh + iVar13) == '\0') {
          if (*(char *)((int)&NxtColorTx + iVar13) == '\0') {
            **(uint **)(puVar10 + 0x28) = **(uint **)(puVar10 + 0x28) | *(uint *)(puVar10 + 0x2c);
          }
          else {
            bVar7 = *(byte *)((int)&NxtColorByte + iVar13);
            if ((bVar7 & 1) == 0) {
              *(undefined4 *)(*(int *)(puVar10 + 0x28) + 0xc) = *(undefined4 *)(puVar10 + 0x2c);
            }
            else {
              *(undefined4 *)(*(int *)(puVar10 + 0x28) + 8) = *(undefined4 *)(puVar10 + 0x2c);
            }
            **(uint **)(puVar10 + 0x28) = **(uint **)(puVar10 + 0x28) & ~*(uint *)(puVar10 + 0x2c);
            *(byte *)((int)&NxtColorByte + iVar13) = bVar7 >> 1;
          }
          *(undefined4 *)(*(int *)(puVar10 + 0x1c) + 8) = *(undefined4 *)(puVar10 + 0x20);
          **(uint **)(puVar10 + 0x1c) = **(uint **)(puVar10 + 0x1c) & ~*(uint *)(puVar10 + 0x20);
          uVar5 = 1;
        }
        else {
          *(char *)((int)&NxtColorBitCnt + iVar13) = cVar8 + -1;
          if (*(char *)((int)&NxtColorTx + iVar13) == '\0') {
            iVar4 = *(int *)(puVar10 + 0x28);
            uVar6 = *(uint *)(puVar10 + 0x2c);
            bVar7 = *(byte *)((int)&NxtColorByte + iVar13) >> 1;
            *(byte *)((int)&NxtColorByte + iVar13) = bVar7;
            if ((uVar6 & *(uint *)(iVar4 + 0x10)) == 0) {
              *(byte *)((int)&NxtColorByte + iVar13) = bVar7;
            }
            else {
              *(byte *)((int)&NxtColorByte + iVar13) =
                   ~((byte)~(byte)(((uint)bVar7 << 0x19) >> 0x18) >> 1);
            }
            if (cVar8 == '\x01') {
              bVar7 = *(byte *)((int)&NxtColorBytePnt + iVar13);
              NxtColorBuffer[iVar13 * 0x36 + (uint)bVar7] =
                   *(undefined1 *)((int)&NxtColorByte + iVar13);
              *(byte *)((int)&NxtColorBytePnt + iVar13) = bVar7 + 1;
            }
          }
          *(undefined4 *)(*(int *)(puVar10 + 0x1c) + 0xc) = *(undefined4 *)(puVar10 + 0x20);
          **(uint **)(puVar10 + 0x1c) = **(uint **)(puVar10 + 0x1c) & ~*(uint *)(puVar10 + 0x20);
          uVar5 = 0;
        }
        *(undefined1 *)((int)&NxtColorClkHigh + iVar13) = uVar5;
      }
    }
    iVar13 = iVar13 + 1;
    puVar10 = puVar10 + 0x3c;
    iVar12 = iVar12 + 0x36;
    iVar11 = iVar11 + 2;
    if (iVar13 == 4) {
      return 1;
    }
  } while( true );
}



/* ---------------------------------------------------------------- */
/* InitGpio @ 00012788  (772 bytes) */

undefined4 InitGpio(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  undefined4 *__s2;
  
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  memcpy(InputPortPin,*(void **)(pInputPortPin + Hw * 4),0xf0);
  iVar2 = memcmp(InputPortPin,*(void **)(pInputPortPin + Hw * 4),0xf0);
  if (iVar2 != 0) {
    printk("%s InputPortPin tabel broken!\n","analog_module");
  }
  iVar2 = 0;
  do {
    iVar7 = 0;
    piVar5 = (int *)(InputPortPin + iVar2 * 0x3c + 8);
    do {
      iVar1 = GpioBase;
      uVar3 = piVar5[-2];
      iVar7 = iVar7 + 1;
      if (-1 < (int)uVar3) {
        *piVar5 = 1 << (uVar3 & 0x1f);
        piVar5[-1] = iVar1 + ((int)uVar3 >> 5) * 0x28 + 0x10;
        SetGpio();
      }
      piVar5 = piVar5 + 3;
    } while (iVar7 != 5);
    iVar2 = iVar2 + 1;
  } while (iVar2 != 4);
  piVar5 = (int *)(AdcSpiPin + 8);
  do {
    piVar5[-1] = GpioBase + (piVar5[-2] >> 5) * 0x28 + 0x10;
    piVar6 = piVar5 + 3;
    *piVar5 = 1 << (piVar5[-2] & 0x1fU);
    SetGpio();
    piVar5 = piVar6;
  } while (piVar6 != (int *)(pOutputPortPin + 8));
  memcpy(OutputPortPin,*(void **)(pOutputPortPin + Hw * 4),0xf0);
  iVar2 = memcmp(OutputPortPin,*(void **)(pOutputPortPin + Hw * 4),0xf0);
  if (iVar2 != 0) {
    printk("%s OutputPortPin tabel broken!\n","analog_module");
  }
  iVar2 = 0;
  do {
    iVar7 = 0;
    piVar5 = (int *)(OutputPortPin + iVar2 * 0x3c + 8);
    do {
      iVar1 = GpioBase;
      uVar3 = piVar5[-2];
      iVar7 = iVar7 + 1;
      if (-1 < (int)uVar3) {
        *piVar5 = 1 << (uVar3 & 0x1f);
        piVar5[-1] = iVar1 + ((int)uVar3 >> 5) * 0x28 + 0x10;
        SetGpio();
      }
      piVar5 = piVar5 + 3;
    } while (iVar7 != 5);
    iVar2 = iVar2 + 1;
  } while (iVar2 != 4);
  __s2 = *(undefined4 **)(pAdcPowerPin + Hw * 4);
  AdcPowerPin._0_4_ = *__s2;
  AdcPowerPin._4_4_ = __s2[1];
  AdcPowerPin._8_4_ = __s2[2];
  AdcPowerPin._12_4_ = __s2[3];
  AdcPowerPin._16_4_ = __s2[4];
  AdcPowerPin._20_4_ = __s2[5];
  iVar2 = memcmp(AdcPowerPin,__s2,0x18);
  if (iVar2 != 0) {
    printk("%s AdcPowerPin tabel broken!\n","analog_module");
  }
  if (-1 < (int)AdcPowerPin._0_4_) {
    AdcPowerPin._8_4_ = 1 << ((byte)AdcPowerPin[0] & 0x1f);
    AdcPowerPin._4_4_ = GpioBase + ((int)AdcPowerPin._0_4_ >> 5) * 0x28 + 0x10;
    SetGpio();
  }
  if (-1 < (int)AdcPowerPin._12_4_) {
    AdcPowerPin._20_4_ = 1 << ((byte)AdcPowerPin[0xc] & 0x1f);
    AdcPowerPin._16_4_ = GpioBase + ((int)AdcPowerPin._12_4_ >> 5) * 0x28 + 0x10;
    SetGpio();
  }
  uVar4 = *(undefined4 *)(da8xx_syscfg1_base + 0xc);
  *(undefined4 *)(da8xx_syscfg1_base + 0xc) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
  return uVar4;
}



/* ---------------------------------------------------------------- */
/* init_module @ 00012acc  (936 bytes) */

undefined4 init_module(void)

{
  char *pcVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined8 uVar7;
  
  Hw = (uint)*HwId * 10 + (uint)HwId[1] + -0x210;
  if (Hw < 2) {
    Hw = 2;
  }
  if (4 < Hw) {
    Hw = 4;
  }
  __request_region(&iomem_resource,0x1e26000,0xd8,"analog_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase == 0) {
    return 0;
  }
  InitGpio();
  *(undefined4 *)(AdcPowerPin._16_4_ + 8) = AdcPowerPin._20_4_;
  *(uint *)AdcPowerPin._16_4_ = *(uint *)AdcPowerPin._16_4_ & ~AdcPowerPin._20_4_;
  uVar7 = misc_register(Device1);
  if ((int)uVar7 == 0) {
    SpiInit(0,(int)((ulonglong)uVar7 >> 0x20));
    SpiUpdate(0x400f);
    SpiUpdate(0x400f);
    SpiUpdate(0x400f);
    SpiUpdate(0x400f);
    SpiUpdate(0x400f);
    SpiUpdate(0x400f);
    kmalloc_ptr = __get_free_pages(0x40d0,2);
    if (kmalloc_ptr != 0) {
      uVar5 = kmalloc_ptr + 0xfffU & 0xfffff000;
      for (uVar6 = uVar5; uVar6 != uVar5 + 0x2000; uVar6 = uVar6 + 0x1000) {
        iVar3 = (uVar6 >> 0xc) - 0xc0000;
        *(uint *)(mem_map + iVar3 * 0x20) = *(uint *)(mem_map + iVar3 * 0x20) | 0x400;
      }
      pAnalog = uVar5;
      __memzero(uVar5,0x1434);
      iVar3 = 0;
      pInputs = uVar5;
      do {
        *(undefined1 *)(pAnalog + iVar3 + 0x1424) = 0;
        iVar4 = pAnalog + iVar3;
        iVar3 = iVar3 + 1;
        *(undefined1 *)(iVar4 + 0x1428) = 0;
      } while (iVar3 != 4);
      iVar3 = 0;
      do {
        *(undefined1 *)(pAnalog + iVar3 + 0x142c) = 0;
        iVar4 = pAnalog + iVar3;
        iVar3 = iVar3 + 1;
        *(undefined1 *)(iVar4 + 0x1430) = 0;
      } while (iVar3 != 4);
      Time1._8_4_ = 600000;
      Time1._12_4_ = 0;
      Time2._0_4_ = 200000;
      Time2._4_4_ = 0;
      Time2._8_4_ = 400000;
      Time2._12_4_ = 0;
      NextTime._0_4_ = 200000;
      NextTime._4_4_ = 0;
      Time1._0_4_ = 200000;
      Time1._4_4_ = 0;
      Device1Time._0_4_ = 1000000;
      Device1Time._4_4_ = 0;
      hrtimer_init(Device1Timer,1,1);
      Device1Timer._32_4_ = Device1TimerInterrupt1;
      hrtimer_start(Device1Timer,1,(undefined4)Device1Time,Device1Time._4_4_,1);
      goto LAB_00012d94;
    }
    pcVar1 = "  %s kmalloc failed !!\n";
  }
  else {
    pcVar1 = "  %s device register failed\n";
  }
  printk(pcVar1,"lms_analog");
LAB_00012d94:
  iVar3 = misc_register(Device2);
  if (iVar3 != 0) {
    printk("  %s device register failed\n","lms_tst_pin");
  }
  iVar3 = misc_register(Device3);
  if (iVar3 == 0) {
    iVar3 = 0;
    do {
      puVar2 = InputPort + iVar3;
      iVar3 = iVar3 + 8;
      memcpy(puVar2,&InputPortDefault,8);
    } while (iVar3 != 0x20);
    iVar3 = 0;
    do {
      puVar2 = OutputPort + iVar3;
      iVar3 = iVar3 + 0xc;
      memcpy(puVar2,OutputPortDefault,0xc);
    } while (iVar3 != 0x30);
    Device3State = 0;
    TestMode = 0;
    Device3Time._0_4_ = 10000000;
    Device3Time._4_4_ = 0;
    hrtimer_init(Device3Timer,1,1);
    Device3Timer._32_4_ = Device3TimerInterrupt1;
    hrtimer_start(Device3Timer,1,(undefined4)Device3Time,Device3Time._4_4_,1);
  }
  else {
    printk("  %s device register failed\n","lms_dcm");
  }
  return 0;
}



