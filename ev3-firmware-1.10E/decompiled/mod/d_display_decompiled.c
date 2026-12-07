/* d_display.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* Device1Read @ 00010000  (20 bytes) */

undefined4 Device1Read(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* CreateDisplayMemGen @ 00010014  (280 bytes) */

void CreateDisplayMemGen(int param_1,int param_2,int param_3,int param_4)

{
  byte *pbVar1;
  ushort uVar2;
  byte bVar3;
  short sVar4;
  uint uVar5;
  uint uVar6;
  short sVar7;
  uint uVar8;
  
  uVar5 = 0;
  uVar2 = 0;
  sVar4 = 0;
  for (uVar6 = param_3 * 0x17; (int)uVar6 < (param_4 + param_3) * 0x17; uVar6 = uVar6 + 1 & 0xffff)
  {
    uVar8 = 0;
    sVar7 = sVar4;
    do {
      sVar4 = sVar7 + 1;
      pbVar1 = (byte *)(param_1 + uVar5);
      if (uVar2 < 2) {
        uVar2 = uVar2 + 1;
        bVar3 = *(char *)(param_1 + uVar5) << 3;
        *(byte *)(param_1 + uVar5) = bVar3;
        if (((int)(uint)*(byte *)(param_2 + uVar6) >> (uVar8 & 0xff) & 1U) != 0) {
          *pbVar1 = bVar3 | 7;
        }
        sVar4 = sVar7;
        if ((sVar7 == 0x3b) && (uVar2 == 1)) {
          uVar2 = 0;
          *pbVar1 = *pbVar1 << 5;
          uVar5 = uVar5 + 1 & 0xffff;
          uVar8 = 8;
          sVar4 = 0;
        }
      }
      else {
        bVar3 = *(char *)(param_1 + uVar5) << 2;
        *(byte *)(param_1 + uVar5) = bVar3;
        uVar5 = uVar5 + 1 & 0xffff;
        uVar2 = 0;
        if (((int)(uint)*(byte *)(param_2 + uVar6) >> (uVar8 & 0xff) & 1U) != 0) {
          *pbVar1 = bVar3 | 3;
        }
      }
      uVar8 = uVar8 + 1 & 0xffff;
      sVar7 = sVar4;
    } while (uVar8 < 8);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* WriteCommand @ 0001012c  (368 bytes) */

void WriteCommand(byte *param_1)

{
  int iVar1;
  byte bVar2;
  uint *puVar3;
  
  iVar1 = Spi1;
  puVar3 = (uint *)(Spi1 + 0x40);
  do {
  } while ((*puVar3 & 0x20000000) != 0);
  DAT_000115bc[3] = DAT_000115c0;
  *DAT_000115bc = *DAT_000115bc & ~DAT_000115c0;
  DAT_000115d4[3] = DAT_000115d8;
  *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
  do {
  } while (-1 < (int)*puVar3);
  *(uint *)(iVar1 + 0x38) = (uint)*param_1;
  bVar2 = param_1[1];
  do {
  } while ((int)*puVar3 < 0);
  DAT_000115d4[2] = DAT_000115d8;
  *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
  DAT_000115bc[2] = DAT_000115c0;
  *DAT_000115bc = *DAT_000115bc & ~DAT_000115c0;
  for (; bVar2 != 0; bVar2 = bVar2 - 1) {
    do {
    } while ((*puVar3 & 0x20000000) != 0);
    DAT_000115d4[3] = DAT_000115d8;
    *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
    *(uint *)(iVar1 + 0x38) = (uint)param_1[2];
    do {
    } while ((int)*puVar3 < 0);
    DAT_000115d4[2] = DAT_000115d8;
    *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
    param_1 = param_1 + 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* WriteDisplayDataGen @ 000102a4  (212 bytes) */

void WriteDisplayDataGen(int param_1,undefined1 param_2,int param_3)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  
  SetRowAdrGen._3_1_ = param_2;
  WriteCommand(&SetColAdr);
  WriteCommand(&SetRowAdrGen);
  WriteCommand(&WriteDispData);
  DAT_000115d4[3] = DAT_000115d8;
  *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
  iVar1 = Spi1;
  puVar2 = (uint *)(Spi1 + 0x40);
  for (uVar3 = 0; uVar3 < (uint)(param_3 * 0x3c); uVar3 = uVar3 + 1) {
    do {
    } while ((*puVar2 & 0x20000000) != 0);
    *(uint *)(iVar1 + 0x38) = (uint)*(byte *)(param_1 + uVar3);
  }
  do {
  } while ((*puVar2 & 0x20000000) != 0);
  do {
  } while ((int)*puVar2 < 0);
  DAT_000115d4[2] = DAT_000115d8;
  *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
  return;
}



/* ---------------------------------------------------------------- */
/* ClearDispRam @ 00010388  (156 bytes) */

void ClearDispRam(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  
  WriteCommand(&WriteDispData);
  iVar2 = 0;
  DAT_000115d4[3] = DAT_000115d8;
  *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
  iVar1 = Spi1;
  puVar3 = (uint *)(Spi1 + 0x40);
  do {
    do {
    } while ((*puVar3 & 0x20000000) != 0);
    iVar2 = iVar2 + 1;
    *(undefined4 *)(iVar1 + 0x38) = 0;
  } while (iVar2 != 0x4000);
  do {
  } while ((int)*puVar3 < 0);
  DAT_000115d4[2] = DAT_000115d8;
  *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
  return;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 00010430  (44 bytes) */

void cleanup_module(void)

{
  hrtimer_cancel(Device1Timer);
  misc_deregister(Device1);
  davinci_iounmap(GpioBase);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 00010464  (148 bytes) */

undefined4 Device1Write(undefined4 param_1,uint param_2)

{
  uint uVar1;
  undefined1 auStack_b90 [2944];
  
  if (DispInitStatus != '\0') {
    uVar1 = *(uint *)(((uint)auStack_b90 & 0xffffe000) + 8);
    if (param_2 < 0xfffff480 && param_2 + 0xb80 <= uVar1) {
      uVar1 = 0;
    }
    if (uVar1 == 0) {
      __copy_from_user(auStack_b90,param_2,0xb80);
    }
    else {
      __memzero(auStack_b90,0xb80);
    }
    CreateDisplayMemGen(pLcdMem,auStack_b90,0,0x80);
    WriteDisplayDataGen(pLcdMem,0,0x80);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* SetGpio @ 00010500  (168 bytes) */

void SetGpio(uint param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = da8xx_syscfg0_base;
  for (iVar4 = 0; *(uint *)(MuxRegMap + iVar4 * 0x10) != 0xffffffff; iVar4 = iVar4 + 1) {
    if (*(uint *)(MuxRegMap + iVar4 * 0x10) == param_1) goto LAB_00010544;
  }
  if (param_1 == 0xffffffff) {
LAB_00010544:
    iVar4 = iVar4 * 0x10;
    iVar2 = (uint)*(ushort *)(MuxRegMap + iVar4 + 4) * 4 + 0x120;
    uVar3 = *(uint *)(da8xx_syscfg0_base + iVar2) & *(uint *)(MuxRegMap + iVar4 + 8);
    *(uint *)(da8xx_syscfg0_base + iVar2) = uVar3;
    *(uint *)(iVar1 + iVar2) = uVar3 | *(uint *)(MuxRegMap + iVar4 + 0xc);
  }
  else {
    printk("    GP%d_%-2d Not found (Const no. %d, Tmp = %d)\n",(int)param_1 >> 4,param_1 & 0xf,
           param_1,iVar4);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* InitGpio @ 000105b8  (140 bytes) */

void InitGpio(void)

{
  int *piVar1;
  int *piVar2;
  
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  piVar1 = &DAT_000115b4;
  do {
    piVar1[-1] = GpioBase + (piVar1[-2] >> 5) * 0x28 + 0x10;
    piVar2 = piVar1 + 3;
    *piVar1 = 1 << (piVar1[-2] & 0x1fU);
    SetGpio();
    piVar1 = piVar2;
  } while (piVar2 != (int *)Device1);
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* init_module @ 0001065c  (256 bytes) */

undefined4 init_module(void)

{
  int iVar1;
  
  printk("HwId = %d\n",(uint)*HwId * 10 + (uint)HwId[1] + -0x210);
  __request_region(&iomem_resource,0x1e26000,0xd8,"display_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase != 0) {
    InitGpio();
    iVar1 = misc_register(Device1);
    if (iVar1 == 0) {
      Device1Time._0_4_ = 1000000;
      Device1Time._4_4_ = 0;
      hrtimer_init(Device1Timer,1,1);
      Device1Timer._32_4_ = Device1TimerInterrupt1;
      __request_region(&iomem_resource,0x1f0e000,0x68,"display_module",0);
      Spi1 = davinci_ioremap(0x1f0e000,0x68,0);
      DispInitStatus = 1;
    }
    else {
      printk("  %s device register failed\n","lms_display");
    }
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device1TimerInterrupt1 @ 00010790  (656 bytes) */

undefined2 Device1TimerInterrupt1(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 extraout_r1;
  undefined4 local_28;
  undefined4 uStack_24;
  
  uVar2 = Device1Time._4_4_;
  uVar1 = (undefined4)Device1Time;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_28);
  hrtimer_forward(param_1,extraout_r1,local_28,uStack_24,uVar1,uVar2);
  switch(DispInitCnt) {
  case '\0':
    DAT_000115e0[3] = DAT_000115e4;
    *DAT_000115e0 = *DAT_000115e0 & ~DAT_000115e4;
    DispInitCnt = DispInitCnt + '\x01';
    ResetTimer = 0xb;
    return 1;
  case '\x01':
    if (ResetTimer == '\0') {
      DispInitCnt = DispInitCnt + '\x01';
      ResetTimer = 0x79;
      DAT_000115e0[2] = DAT_000115e4;
      *DAT_000115e0 = *DAT_000115e0 & ~DAT_000115e4;
      return 1;
    }
    ResetTimer = ResetTimer + -1;
    break;
  case '\x02':
    if (ResetTimer == '\0') {
      WriteCommand(&DisableAutoRead);
      WriteCommand(&EnableOtpRead);
      DispInitCnt = DispInitCnt + '\x01';
      WaitTimer = 0xb;
    }
    else {
      ResetTimer = ResetTimer + -1;
    }
    break;
  case '\x03':
    if (WaitTimer == 0) {
      WriteCommand(&OtpUpload);
      WaitTimer = 0x15;
LAB_00010950:
      DispInitCnt = DispInitCnt + '\x01';
      return 1;
    }
    goto LAB_00010924;
  case '\x04':
    if (WaitTimer == 0) {
      WriteCommand(&OtpControlOut);
      WriteCommand(&SleepOut);
      WriteCommand(&DisplayOff);
      WaitTimer = 0x33;
      goto LAB_00010950;
    }
LAB_00010924:
    WaitTimer = WaitTimer + -1;
    break;
  case '\x05':
    if (WaitTimer == 0) {
      WriteCommand(&VopOffset0);
      WriteCommand(&SetVop);
      WriteCommand(&SetBias);
      WriteCommand(&SetBooster);
      WriteCommand(&EnableAnalog);
      WriteCommand(&SetNLine);
      WriteCommand(&SetMonochromeMode);
      WriteCommand(&EnableDDRRam);
      WriteCommand(&SetScanDirection);
      WriteCommand(&SetDuty);
      WriteCommand(&SetPartialDisp);
      WriteCommand(&SetPartialArea);
      WriteCommand(&SetDisplayInvOff);
      WriteCommand(&SetColAdrAll);
      WriteCommand(&SetRowAdrAll);
      ClearDispRam();
      WriteCommand(&SetColAdr);
      WriteCommand(&SetRowAdr);
      WriteCommand(&DisplayOn);
      DispInitStatus = 1;
      DispInitCnt = DispInitCnt + '\x01';
      return 0;
    }
    WaitTimer = WaitTimer + -1;
    break;
  default:
    return 0;
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* StartEdma @ 00010aac  (284 bytes) */

undefined4 StartEdma(void)

{
  undefined4 uVar1;
  uint local_40 [5];
  undefined4 local_2c;
  
  Edma_Ch_No = edma_alloc_channel(0xffffffff,davinci_spi_dma_tx_callback,0,0);
  if ((int)Edma_Ch_No < 0) {
    printk("Unable to request DMA channel for SPI TX\n");
    uVar1 = 0xfffffff5;
  }
  else {
    printk("EDMA ch allocated    No %d \n",Edma_Ch_No);
    edma_set_src(Edma_Ch_No,pLcdMem,0,0);
    edma_set_dest(Edma_Ch_No,Spi1 + 0x38,0,0);
    edma_set_src_index(Edma_Ch_No,1,0);
    edma_set_transfer_params(Edma_Ch_No,100,0x1e00,1,0,0);
    edma_read_slot(Edma_Ch_No,local_40);
    local_40[0] = (Edma_Ch_No & 0xffff) << 0xc | 0x100000;
    local_2c = 0xffff;
    edma_write_slot(Edma_Ch_No,local_40);
    *(uint *)(Spi1 + 8) = *(uint *)(Spi1 + 8) | 0x10000;
    uVar1 = edma_start(Edma_Ch_No);
    printk("VALUE OF RESULT FOR EDMA START: %d \n",uVar1);
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* davinci_spi_dma_tx_callback @ 00010be4  (128 bytes) */

void davinci_spi_dma_tx_callback(void)

{
  printk(" TX call back is reached ...... \n");
  edma_stop(Edma_Ch_No);
  edma_free_slot(Edma_Ch_No);
  edma_free_channel(Edma_Ch_No);
  do {
  } while ((*(uint *)(Spi1 + 0x40) & 0x20000000) != 0);
  do {
  } while ((int)*(uint *)(Spi1 + 0x40) < 0);
  DAT_000115d4[2] = DAT_000115d8;
  *DAT_000115d4 = *DAT_000115d4 & ~DAT_000115d8;
  return;
}



