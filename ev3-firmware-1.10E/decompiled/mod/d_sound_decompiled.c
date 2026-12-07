/* d_sound.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* SetGpio @ 00010000  (132 bytes) */

void SetGpio(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = da8xx_syscfg0_base;
  for (iVar3 = 0; (&MuxRegMap)[iVar3 * 4] != -1; iVar3 = iVar3 + 1) {
    if ((&MuxRegMap)[iVar3 * 4] == param_1) goto LAB_0001003c;
  }
  if (param_1 != -1) {
    return;
  }
LAB_0001003c:
  iVar2 = (uint)(ushort)(&DAT_000112cc)[iVar3 * 8] * 4 + 0x120;
  iVar3 = iVar3 * 2 + 1;
  uVar4 = *(uint *)(da8xx_syscfg0_base + iVar2) & (&MuxRegMap)[iVar3 * 2];
  *(uint *)(da8xx_syscfg0_base + iVar2) = uVar4;
  *(uint *)(iVar1 + iVar2) = uVar4 | *(uint *)(&DAT_000112cc + iVar3 * 4);
  return;
}



/* ---------------------------------------------------------------- */
/* InitGpio @ 0001008c  (156 bytes) */

void InitGpio(void)

{
  int iVar1;
  
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  iVar1 = GpioBase;
  SoundPin._8_4_ = 1 << ((byte)SoundPin[0] & 0x1f);
  SoundPin._4_4_ = ((int)SoundPin._0_4_ >> 5) * 0x28 + GpioBase + 0x10;
  SetGpio();
  SoundPin._20_4_ = 1 << ((byte)SoundPin[0xc] & 0x1f);
  SoundPin._16_4_ = ((int)SoundPin._12_4_ >> 5) * 0x28 + iVar1 + 0x10;
  SetGpio();
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* Device1TimerSetTiming @ 0001013c  (32 bytes) */

void Device1TimerSetTiming(undefined4 param_1,undefined4 param_2)

{
  Device1Time._0_4_ = param_2;
  Device1Time._4_4_ = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Mmap @ 00010160  (80 bytes) */

undefined4 Device1Mmap(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = remap_pfn_range(param_2,*(int *)(param_2 + 4),pSound >> 0xc,
                          *(int *)(param_2 + 8) - *(int *)(param_2 + 4),pgprot_user | 0x180);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = 0xfffffff5;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* Device1TimerStart @ 000101b8  (48 bytes) */

void Device1TimerStart(void)

{
  hrtimer_start(Device1Timer,1,(undefined4)Device1Time,Device1Time._4_4_,1);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1TimerCancel @ 000101ec  (36 bytes) */

void Device1TimerCancel(void)

{
  TimerMode = 4;
  hrtimer_cancel(Device1Timer);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 00010218  (1064 bytes) */

int Device1Write(undefined4 param_1,uint param_2,uint param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  short sVar3;
  undefined2 uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined1 auStack_120 [3];
  byte local_11d [2];
  ushort local_11b;
  ushort local_119;
  
  uVar7 = *(uint *)(((uint)auStack_120 & 0xffffe000) + 8);
  if (!CARRY4(param_2,param_3) && param_2 + param_3 <= uVar7) {
    uVar7 = 0;
  }
  if (uVar7 == 0) {
    __copy_from_user(local_11d);
  }
  else if (param_3 != 0) {
    __memzero(local_11d,param_3);
  }
  uVar2 = SoundPin._8_4_;
  uVar1 = SoundPin._4_4_;
  switch(local_11d[0]) {
  case 0:
    Device1TimerCancel();
    uVar2 = SoundPin._8_4_;
    uVar1 = SoundPin._4_4_;
    uVar7 = *(uint *)SoundPin._4_4_;
    *(undefined4 *)(SoundPin._4_4_ + 0xc) = SoundPin._8_4_;
    *(uint *)uVar1 = uVar7 & ~uVar2;
    *eHRPWM0 = 0xc033;
    TimerMode = 4;
    *pSound = 0;
    iVar6 = 0;
    break;
  case 1:
    uVar7 = *(uint *)SoundPin._4_4_;
    *(undefined4 *)(SoundPin._4_4_ + 0xc) = SoundPin._8_4_;
    *(uint *)uVar1 = uVar7 & ~uVar2;
    *eHRPWM0 = 0xc033;
    eHRPWM0[3] = 0;
    eHRPWM0[4] = 0;
    eHRPWM0[7] = 0;
    eHRPWM0[0xc] = 0x102;
    *eHRPWM0 = 0xdc30;
    *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
    *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
    *(uint *)(SYSCFG0 + 0x180) = *(uint *)(SYSCFG0 + 0x180) | 0x1000;
    *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
    *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
    Level = local_11d[1];
    Duration = local_119;
    if (local_11b < 0xfa) {
      local_11b = 0xfa;
    }
    else if (9999 < local_11b) {
      local_11b = 10000;
    }
    sVar3 = __aeabi_idiv(0xfbc52,local_11b);
    Period = sVar3 - 1;
    eHRPWM0[5] = Period;
    if (100 < Level) {
      Level = 100;
    }
    uVar4 = __aeabi_uidiv((uint)Period * (uint)Level,200);
    eHRPWM0[10] = uVar4;
    uVar7 = (uint)Duration;
    if (uVar7 == 0) {
      TimerMode = 2;
    }
    else {
      uVar5 = __aeabi_uidiv(uVar7,1000);
      TimerMode = 1;
      Device1TimerSetTiming(uVar5 & 0xffff,((uVar5 & 0xffff) * -1000 + uVar7) * 1000000);
      Device1TimerStart();
      TimerMode = 1;
    }
    uVar2 = SoundPin._8_4_;
    uVar1 = SoundPin._4_4_;
    iVar6 = 0;
    uVar7 = *(uint *)SoundPin._4_4_;
    *(undefined4 *)(SoundPin._4_4_ + 8) = SoundPin._8_4_;
    *(uint *)uVar1 = uVar7 & ~uVar2;
    break;
  case 2:
    uVar7 = *(uint *)SoundPin._4_4_;
    *(undefined4 *)(SoundPin._4_4_ + 0xc) = SoundPin._8_4_;
    *(uint *)uVar1 = uVar7 & ~uVar2;
    *eHRPWM0 = 0xc033;
    eHRPWM0[3] = 0;
    eHRPWM0[4] = 0;
    eHRPWM0[7] = 0;
    eHRPWM0[0xc] = 0x102;
    *eHRPWM0 = 0xc030;
    *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
    *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
    *(uint *)(SYSCFG0 + 0x180) = *(uint *)(SYSCFG0 + 0x180) | 0x1000;
    *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
    *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
    Level = local_11d[1];
    Period = 0x80e;
    eHRPWM0[5] = 0x80e;
    BufferWriteIndex = 0;
    BufferReadPointer = 0;
    SoundChunkSize._2_1_ = 0;
    BufferReadIndex = 0;
    SoundChunkSize._0_1_ = 0;
    SoundChunkSize._1_1_ = 0;
    TimerMode = 3;
    Device1TimerSetTiming(0,0x1e848);
    Device1TimerStart();
    uVar2 = SoundPin._8_4_;
    uVar1 = SoundPin._4_4_;
    iVar6 = 2;
    if (Level != 0) {
      uVar7 = *(uint *)SoundPin._4_4_;
      *(undefined4 *)(SoundPin._4_4_ + 8) = SoundPin._8_4_;
      *(uint *)uVar1 = uVar7 & ~uVar2;
    }
    break;
  case 4:
    if ((1 < param_3) && (*(char *)((int)&SoundChunkSize + (uint)BufferWriteIndex) == '\0')) {
      for (uVar7 = 1; uVar7 < param_3; uVar7 = uVar7 + 1) {
        *(ushort *)(SoundBuffers + (1 - ((uint)BufferWriteIndex * 0xfc + uVar7)) * -2) =
             (ushort)local_11d[uVar7];
      }
      uVar7 = BufferWriteIndex + 1;
      *(char *)((int)&SoundChunkSize + (uint)BufferWriteIndex) = (char)param_3 + -1;
      BufferWriteIndex = (byte)uVar7;
      if (2 < (uVar7 & 0xff)) {
        BufferWriteIndex = 0;
      }
      return param_3 - 1;
    }
  default:
    iVar6 = 0;
  }
  return iVar6;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 00010698  (160 bytes) */

void cleanup_module(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = SoundPin._8_4_;
  uVar1 = SoundPin._4_4_;
  uVar4 = *(uint *)SoundPin._4_4_;
  *(undefined4 *)(SoundPin._4_4_ + 0xc) = SoundPin._8_4_;
  *(uint *)uVar1 = uVar4 & ~uVar2;
  Device1TimerCancel();
  misc_deregister(Device1);
  davinci_iounmap(SYSCFG0);
  davinci_iounmap(eHRPWM0);
  davinci_iounmap(PSC1);
  uVar4 = (uint)pSound;
  pSound = &SoundDefault;
  iVar3 = (uVar4 >> 0xc) - 0xc0000;
  *(uint *)(mem_map + iVar3 * 0x20) = *(uint *)(mem_map + iVar3 * 0x20) & 0xfffffbff;
  kfree(kmalloc_ptr);
  davinci_iounmap(GpioBase);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 00010744  (36 bytes) */

void Device1Read(undefined4 param_1,char *param_2,size_t param_3)

{
  snprintf(param_2,param_3,"%s\r","lms_sound");
  return;
}



/* ---------------------------------------------------------------- */
/* GetPeriphealBasePtr @ 00010770  (84 bytes) */

void GetPeriphealBasePtr(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  
  __request_region(&iomem_resource,param_1,param_2,"sound_module",0);
  uVar1 = davinci_ioremap(param_1,param_2,0);
  *param_3 = uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* init_module @ 000107cc  (464 bytes) */

undefined4 init_module(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  __request_region(&iomem_resource,0x1e26000,0xd8,"sound_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase != 0) {
    InitGpio();
    GetPeriphealBasePtr(0x1c14000,400,&SYSCFG0);
    GetPeriphealBasePtr(0x1f00000,0x1042,&eHRPWM0);
    GetPeriphealBasePtr(0x1e27000,0xa80,&PSC1);
    iVar3 = misc_register(Device1);
    if (iVar3 == 0) {
      kmalloc_ptr = __get_free_pages(0x40d0,2);
      if (kmalloc_ptr != 0) {
        pSound = (undefined1 *)(kmalloc_ptr + 0xfffU & 0xfffff000);
        iVar3 = (kmalloc_ptr + 0xfffU >> 0xc) - 0xc0000;
        *(uint *)(mem_map + iVar3 * 0x20) = *(uint *)(mem_map + iVar3 * 0x20) | 0x400;
        *(undefined4 *)(PSC1 + 0xa44) = 3;
        *(undefined4 *)(PSC1 + 0x120) = 3;
        *eHRPWM0 = 0xc033;
        eHRPWM0[3] = 0;
        eHRPWM0[4] = 0;
        eHRPWM0[7] = 0;
        eHRPWM0[0xc] = 0x102;
        *eHRPWM0 = 0xc030;
        *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
        *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
        *(uint *)(SYSCFG0 + 0x180) = *(uint *)(SYSCFG0 + 0x180) | 0x1000;
        *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
        *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
        Device1TimerSetTiming(0,0x1e848);
        hrtimer_init(Device1Timer,1,1);
        Device1Timer._32_4_ = Device1TimerInterrupt1;
        Device1TimerCancel();
        uVar2 = SoundPin._8_4_;
        uVar1 = SoundPin._4_4_;
        uVar4 = *(uint *)SoundPin._4_4_;
        *(undefined4 *)(SoundPin._4_4_ + 0xc) = SoundPin._8_4_;
        *(uint *)uVar1 = uVar4 & ~uVar2;
        *pSound = 0;
      }
    }
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device1TimerInterrupt1 @ 000109e8  (392 bytes) */

undefined1 Device1TimerInterrupt1(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 extraout_r1;
  char cVar3;
  short sVar4;
  uint uVar5;
  undefined4 local_28;
  undefined4 uStack_24;
  
  uVar2 = Device1Time._4_4_;
  uVar1 = (undefined4)Device1Time;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_28);
  hrtimer_forward(param_1,extraout_r1,local_28,uStack_24,uVar1,uVar2);
  uVar2 = SoundPin._8_4_;
  uVar1 = SoundPin._4_4_;
  switch(TimerMode) {
  case 0:
    uVar5 = (uint)BufferReadIndex;
    if (*(char *)((int)&SoundChunkSize + uVar5) == '\0') {
      uVar5 = *(uint *)SoundPin._4_4_;
      *(undefined4 *)(SoundPin._4_4_ + 0xc) = SoundPin._8_4_;
      *(uint *)uVar1 = uVar5 & ~uVar2;
      TimerMode = 4;
      *pSound = 0;
      return 0;
    }
    sVar4 = *(short *)(SoundBuffers + (uVar5 * 0xfc + (uint)BufferReadPointer) * 2);
    if (sVar4 == 0) {
      sVar4 = 1;
    }
    BufferReadPointer = BufferReadPointer + 1;
    eHRPWM0[10] = (ushort)Level * sVar4;
    cVar3 = *(char *)((int)&SoundChunkSize + uVar5) + -1;
    *(char *)((int)&SoundChunkSize + uVar5) = cVar3;
    if (cVar3 == '\0') {
      BufferReadIndex = (byte)(uVar5 + 1);
      BufferReadPointer = 0;
      if (2 < (uVar5 + 1 & 0xff)) {
        BufferReadIndex = 0;
      }
    }
    break;
  case 1:
    *eHRPWM0 = 0xc033;
    uVar2 = SoundPin._8_4_;
    uVar1 = SoundPin._4_4_;
    uVar5 = *(uint *)SoundPin._4_4_;
    *(undefined4 *)(SoundPin._4_4_ + 0xc) = SoundPin._8_4_;
    *(uint *)uVar1 = uVar5 & ~uVar2;
    TimerMode = 4;
    *pSound = 0;
    return 0;
  case 2:
  case 4:
    break;
  case 3:
    if (*(char *)((int)&SoundChunkSize + (uint)BufferReadIndex) != '\0') {
      TimerMode = 0;
    }
    break;
  default:
    return 0;
  }
  return 1;
}



