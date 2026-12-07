/* d_ui.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* cleanup_module @ 00010000  (172 bytes) */

void cleanup_module(void)

{
  uint uVar1;
  int iVar2;
  
  hrtimer_cancel(&Device1Timer);
  hrtimer_cancel(Device2Timer);
  *(undefined4 *)(UiLedPin._4_4_ + 0xc) = UiLedPin._8_4_;
  *(undefined4 *)(UiLedPin._16_4_ + 0xc) = UiLedPin._20_4_;
  *(undefined4 *)(UiLedPin._28_4_ + 0xc) = UiLedPin._32_4_;
  *(undefined4 *)(UiLedPin._40_4_ + 0xc) = UiLedPin._44_4_;
  uVar1 = (uint)pUi >> 0xc;
  pUi = &UiDefault;
  iVar2 = uVar1 - 0xc0000;
  *(uint *)(mem_map + iVar2 * 0x20) = *(uint *)(mem_map + iVar2 * 0x20) & 0xfffffbff;
  kfree(kmalloc_ptr);
  misc_deregister(Device1);
  davinci_iounmap(GpioBase);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Mmap @ 000100b8  (80 bytes) */

undefined4 Device1Mmap(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = remap_pfn_range(param_2,*(int *)(param_2 + 4),pUi >> 0xc,
                          *(int *)(param_2 + 8) - *(int *)(param_2 + 4),pgprot_user | 0x180);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = 0xfffffff5;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 00010110  (192 bytes) */

uint Device1Write(undefined4 param_1,uint param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  undefined1 auStack_28 [6];
  byte local_22 [2];
  
  if (param_3 < 2) {
    param_3 = 0;
  }
  else {
    uVar2 = *(uint *)(((uint)auStack_28 & 0xffffe000) + 8);
    if (param_2 < 0xfffffffe && param_2 + 2 <= uVar2) {
      uVar2 = 0;
    }
    if (uVar2 == 0) {
      __copy_from_user(local_22,param_2,2);
    }
    else {
      __memzero(local_22,2);
    }
    uVar2 = local_22[0] - 0x30 & 0xff;
    if (uVar2 < 10) {
      iVar1 = uVar2 * 4;
      ActPattern._0_4_ = *(undefined4 *)(LEDPATTERNDATA + iVar1);
      ActPattern._4_4_ = *(undefined4 *)(LEDPATTERNDATA + iVar1 + 0x28);
      ActPattern._8_4_ = *(undefined4 *)(LEDPATTERNDATA + iVar1 + 0x50);
      ActPattern._12_4_ = *(undefined4 *)(LEDPATTERNDATA + iVar1 + 0x78);
      PatternBlock._0_1_ = 0;
      PatternBits = 0x14;
      PatternBit = 0;
    }
  }
  return param_3;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 000101d8  (60 bytes) */

void Device1Read(undefined4 param_1,char *param_2,size_t param_3)

{
  snprintf(param_2,param_3,"V%c.%c0",*HwId,HwId[1]);
  return;
}



/* ---------------------------------------------------------------- */
/* SetGpio @ 0001021c  (148 bytes) */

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
/* Device1TimerInterrupt1 @ 000102bc  (232 bytes) */

undefined4 Device1TimerInterrupt1(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 extraout_r1;
  int iVar4;
  undefined4 local_28;
  undefined4 uStack_24;
  
  if ((char)PatternBlock == '\0') {
    piVar2 = (int *)(UiLedPin + 4);
    iVar3 = 0;
    do {
      if (PatternBit == 0) {
        *(undefined4 *)(TmpPattern + iVar3) = *(undefined4 *)(ActPattern + iVar3);
      }
      iVar4 = *piVar2;
      piVar1 = piVar2 + 1;
      piVar2 = piVar2 + 3;
      if ((*(uint *)(TmpPattern + iVar3) & 1) == 0) {
        *(int *)(iVar4 + 0xc) = *piVar1;
      }
      else {
        *(int *)(iVar4 + 8) = *piVar1;
      }
      *(uint *)(TmpPattern + iVar3) = *(uint *)(TmpPattern + iVar3) >> 1;
      iVar3 = iVar3 + 4;
    } while (iVar3 != 0x10);
    PatternBit = PatternBit + 1;
    if (PatternBits <= PatternBit) {
      PatternBit = 0;
    }
  }
  else {
    PatternBlock._0_1_ = '\0';
  }
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_28);
  hrtimer_forward(param_1,extraout_r1,local_28,uStack_24,50000000,0);
  return 1;
}



/* ---------------------------------------------------------------- */
/* Device2TimerInterrupt1 @ 000103b4  (132 bytes) */

undefined4 Device2TimerInterrupt1(int param_1)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  undefined4 extraout_r1;
  int iVar4;
  int *piVar5;
  undefined4 local_28;
  undefined4 uStack_24;
  
  iVar2 = pUi;
  piVar5 = (int *)(UiButPin + 4);
  iVar3 = 0;
  do {
    iVar4 = *piVar5;
    puVar1 = (uint *)(piVar5 + 1);
    piVar5 = piVar5 + 3;
    if ((*puVar1 & *(uint *)(iVar4 + 0x10)) == 0) {
      *(undefined1 *)(iVar2 + iVar3) = 0;
    }
    else {
      *(undefined1 *)(iVar2 + iVar3) = 1;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 != 6);
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_28);
  hrtimer_forward(param_1,extraout_r1,local_28,uStack_24,10000000,0);
  return 1;
}



/* ---------------------------------------------------------------- */
/* InitGpio @ 00010444  (384 bytes) */

void InitGpio(void)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  memcpy(UiLedPin,*(void **)(pUiLedPin + Hw * 4),0x48);
  iVar1 = memcmp(UiLedPin,*(void **)(pUiLedPin + Hw * 4),0x48);
  if (iVar1 != 0) {
    printk("%s UiLedPin tabel broken!\n","ui_module");
  }
  piVar3 = (int *)(UiLedPin + 8);
  do {
    uVar2 = piVar3[-2];
    if (-1 < (int)uVar2) {
      piVar3[-1] = GpioBase + ((int)uVar2 >> 5) * 0x28 + 0x10;
      *piVar3 = 1 << (uVar2 & 0x1f);
      SetGpio();
    }
    piVar3 = piVar3 + 3;
  } while (piVar3 != (int *)(UiLedPin + 0x38));
  memcpy(UiButPin,*(void **)(pUiButPin + Hw * 4),0x48);
  iVar1 = memcmp(UiButPin,*(void **)(pUiButPin + Hw * 4),0x48);
  if (iVar1 != 0) {
    printk("%s UiButPin tabel broken!\n","ui_module");
  }
  piVar3 = (int *)(UiButPin + 8);
  do {
    iVar1 = GpioBase;
    uVar2 = piVar3[-2];
    if (-1 < (int)uVar2) {
      *piVar3 = 1 << (uVar2 & 0x1f);
      piVar3[-1] = iVar1 + ((int)uVar2 >> 5) * 0x28 + 0x10;
      SetGpio();
    }
    piVar3 = piVar3 + 3;
  } while (piVar3 != (int *)&Device2Time);
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* init_module @ 000105f0  (500 bytes) */

undefined4 init_module(void)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  uint *puVar4;
  int *piVar5;
  
  Hw = (uint)*HwId * 10 + (uint)HwId[1] + -0x210;
  if (Hw < 2) {
    Hw = 2;
  }
  if (4 < Hw) {
    Hw = 4;
  }
  __request_region(&iomem_resource,0x1e26000,0xd8,"ui_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase != 0) {
    InitGpio();
    iVar3 = misc_register(Device1);
    if (iVar3 == 0) {
      kmalloc_ptr = __get_free_pages(0x40d0,2);
      if (kmalloc_ptr != 0) {
        pUi = kmalloc_ptr + 0xfffU & 0xfffff000;
        iVar3 = (kmalloc_ptr + 0xfffU >> 0xc) - 0xc0000;
        *(uint *)(mem_map + iVar3 * 0x20) = *(uint *)(mem_map + iVar3 * 0x20) | 0x400;
        __memzero(pUi,6);
        piVar2 = (int *)(UiLedPin + 4);
        do {
          piVar5 = piVar2;
          *(int *)(*piVar5 + 0xc) = piVar5[1];
          *(uint *)*piVar5 = *(uint *)*piVar5 & ~piVar5[1];
          piVar2 = piVar5 + 3;
        } while (piVar5 + 3 != (int *)(UiLedPin + 0x34));
        piVar5 = piVar5 + 0x17;
        do {
          puVar4 = (uint *)*piVar5;
          puVar1 = (uint *)(piVar5 + 1);
          piVar5 = piVar5 + 3;
          *puVar4 = *puVar4 | *puVar1;
        } while (piVar5 != (int *)0x11d74);
        Device2Time._0_4_ = 10000000;
        Device2Time._4_4_ = 0;
        hrtimer_init(Device2Timer,1,1);
        Device2Timer._32_4_ = Device2TimerInterrupt1;
        hrtimer_start(Device2Timer,Device2TimerInterrupt1,(undefined4)Device2Time,Device2Time._4_4_,
                      1);
        Device1Time._0_4_ = 50000000;
        Device1Time._4_4_ = 0;
        hrtimer_init(&Device1Timer,1,1);
        DAT_00011c68 = Device1TimerInterrupt1;
        hrtimer_start(&Device1Timer,Device1TimerInterrupt1,(undefined4)Device1Time,Device1Time._4_4_
                      ,1);
      }
    }
    else {
      printk("  %s device register failed\n","lms_ui");
    }
  }
  return 0;
}



