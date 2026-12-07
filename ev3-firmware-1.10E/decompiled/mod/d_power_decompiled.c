/* d_power.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* Device1Ioctl @ 00010000  (32 bytes) */

undefined4 Device1Ioctl(void)

{
  PowerOffFlag = 1;
  return 0;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 00010024  (144 bytes) */

void cleanup_module(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  uVar2 = PowerPin._44_4_;
  uVar1 = PowerPin._40_4_;
  uVar4 = *(uint *)PowerPin._40_4_;
  *(undefined4 *)(PowerPin._40_4_ + 0xc) = PowerPin._44_4_;
  *(uint *)uVar1 = uVar4 & ~uVar2;
  misc_deregister(&Device1);
  if (PowerOffFlag != '\0') {
    iVar5 = 0;
    do {
      iVar3 = 0;
      do {
        uVar2 = PowerPin._20_4_;
        uVar1 = PowerPin._16_4_;
        bVar6 = iVar3 != -2;
        *(uint *)PowerPin._16_4_ = *(uint *)PowerPin._16_4_ & ~PowerPin._20_4_;
        *(undefined4 *)(uVar1 + 0xc) = uVar2;
        iVar3 = iVar3 + 1;
      } while (bVar6);
      bVar6 = iVar5 != -2;
      iVar5 = iVar5 + 1;
    } while (bVar6);
  }
  davinci_iounmap(GpioBase);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 000100bc  (148 bytes) */

int Device1Write(undefined4 param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined1 auStack_20 [7];
  char local_19 [5];
  
  if (param_3 == 1) {
    uVar3 = *(uint *)(((uint)auStack_20 & 0xffffe000) + 8);
    if (param_2 != -1 && param_2 + 1U <= uVar3) {
      uVar3 = 0;
    }
    if (uVar3 == 0) {
      __copy_from_user();
    }
    else {
      __memzero(local_19,1);
    }
    uVar2 = PowerPin._44_4_;
    uVar1 = PowerPin._40_4_;
    if (local_19[0] != '\0') {
      uVar3 = *(uint *)PowerPin._40_4_;
      *(undefined4 *)(PowerPin._40_4_ + 8) = PowerPin._44_4_;
    }
    else {
      uVar3 = *(uint *)PowerPin._40_4_;
    }
    if (local_19[0] == '\0') {
      *(undefined4 *)(uVar1 + 0xc) = uVar2;
    }
    *(uint *)uVar1 = uVar3 & ~uVar2;
  }
  return param_3;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 00010154  (60 bytes) */

void Device1Read(undefined4 param_1,char *param_2,size_t param_3)

{
  undefined4 uVar1;
  
  if ((PowerPin._32_4_ & *(uint *)(PowerPin._28_4_ + 0x10)) == 0) {
    uVar1 = 0x31;
  }
  else {
    uVar1 = 0x30;
  }
  snprintf(param_2,param_3,"%c\r",uVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* SetGpio @ 00010198  (148 bytes) */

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
/* InitGpio @ 00010238  (244 bytes) */

void InitGpio(void)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  undefined4 *__s2;
  
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  __s2 = *(undefined4 **)(pPowerPin + Hw * 4);
  PowerPin._0_4_ = *__s2;
  PowerPin._4_4_ = __s2[1];
  PowerPin._8_4_ = __s2[2];
  PowerPin._12_4_ = __s2[3];
  PowerPin._16_4_ = __s2[4];
  PowerPin._20_4_ = __s2[5];
  PowerPin._24_4_ = __s2[6];
  PowerPin._28_4_ = __s2[7];
  PowerPin._32_4_ = __s2[8];
  PowerPin._36_4_ = __s2[9];
  PowerPin._40_4_ = __s2[10];
  PowerPin._44_4_ = __s2[0xb];
  iVar1 = memcmp(PowerPin,__s2,0x30);
  if (iVar1 != 0) {
    printk("%s PowerPin tabel broken!\n","power_module");
  }
  piVar3 = (int *)(PowerPin + 8);
  do {
    iVar1 = GpioBase;
    uVar2 = piVar3[-2];
    if (-1 < (int)uVar2) {
      *piVar3 = 1 << (uVar2 & 0x1f);
      piVar3[-1] = iVar1 + ((int)uVar2 >> 5) * 0x28 + 0x10;
      SetGpio();
    }
    piVar3 = piVar3 + 3;
  } while (piVar3 != (int *)0x1145c);
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* init_module @ 00010350  (292 bytes) */

undefined4 init_module(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  Hw = (uint)*HwId * 10 + (uint)HwId[1] + -0x210;
  if (Hw < 2) {
    Hw = 2;
  }
  if (4 < Hw) {
    Hw = 4;
  }
  __request_region(&iomem_resource,0x1e26000,0xd8,"power_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase != 0) {
    InitGpio();
    uVar1 = PowerPin._4_4_;
    uVar4 = *(uint *)PowerPin._4_4_;
    *(undefined4 *)(PowerPin._4_4_ + 8) = PowerPin._8_4_;
    *(uint *)uVar1 = uVar4 & ~PowerPin._8_4_;
    uVar1 = PowerPin._16_4_;
    uVar4 = *(uint *)PowerPin._16_4_;
    *(undefined4 *)(PowerPin._16_4_ + 8) = PowerPin._20_4_;
    *(uint *)uVar1 = uVar4 & ~PowerPin._20_4_;
    uVar2 = PowerPin._44_4_;
    uVar1 = PowerPin._40_4_;
    uVar4 = *(uint *)PowerPin._40_4_;
    *(undefined4 *)(PowerPin._40_4_ + 0xc) = PowerPin._44_4_;
    *(uint *)uVar1 = uVar4 & ~uVar2;
    *(uint *)PowerPin._28_4_ = *(uint *)PowerPin._28_4_ | PowerPin._32_4_;
    iVar3 = misc_register(&Device1);
    if (iVar3 == 0) {
      PowerOffFlag = 0;
    }
    else {
      printk("  %s device register failed\n","lms_power");
    }
  }
  return 0;
}



