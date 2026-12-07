/* d_bt.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* Device1Read @ 00010000  (64 bytes) */

undefined4 Device1Read(undefined4 param_1,undefined1 *param_2)

{
  if ((*(uint *)(*(int *)(&pBluetoothPin + Hw * 4) + 8) &
      *(uint *)(*(int *)(*(int *)(&pBluetoothPin + Hw * 4) + 4) + 0x10)) == 0) {
    *param_2 = 0;
  }
  else {
    *param_2 = 1;
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* Device2Write @ 00010048  (36 bytes) */

undefined4 Device2Write(void)

{
  *(undefined4 *)(pLocalRam + 2) = 0x5555aaaa;
  return 1;
}



/* ---------------------------------------------------------------- */
/* Device2Read @ 00010074  (44 bytes) */

undefined4 Device2Read(undefined4 param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  
  puVar1 = pLocalRam;
  *param_2 = *pLocalRam;
  param_2[1] = puVar1[1];
  return 1;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 000100a4  (144 bytes) */

void cleanup_module(void)

{
  uint *puVar1;
  
  *(undefined4 *)(*(int *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x10) + 8) =
       *(undefined4 *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x14);
  puVar1 = *(uint **)(*(int *)(&pBluetoothPin + Hw * 4) + 0x10);
  *puVar1 = *puVar1 & ~*(uint *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x14);
  *(undefined4 *)(*(int *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x1c) + 0xc) =
       *(undefined4 *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x20);
  puVar1 = *(uint **)(*(int *)(&pBluetoothPin + Hw * 4) + 0x1c);
  *puVar1 = *puVar1 & ~*(uint *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x20);
  misc_deregister(Device1);
  misc_deregister(Device2);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 0001013c  (300 bytes) */

uint Device1Write(undefined4 param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  undefined1 auStack_30 [4];
  char local_2c;
  byte local_2b;
  
  uVar2 = *(uint *)(((uint)auStack_30 & 0xffffe000) + 8);
  if (!CARRY4(param_2,param_3) && param_2 + param_3 <= uVar2) {
    uVar2 = 0;
  }
  if (uVar2 == 0) {
    __copy_from_user(&local_2c);
  }
  else if (param_3 != 0) {
    __memzero(&local_2c,param_3);
  }
  if (local_2c == '\0') {
    if (2 < local_2b) {
      return param_3;
    }
    iVar3 = (uint)local_2b * 0xc + *(int *)(&pBluetoothPin + Hw * 4);
    *(undefined4 *)(*(int *)(iVar3 + 4) + 8) = *(undefined4 *)(iVar3 + 8);
  }
  else {
    uVar2 = (uint)local_2b;
    if (local_2c != '\x01') {
      if (2 < uVar2) {
        return param_3;
      }
      iVar3 = uVar2 * 0xc + *(int *)(&pBluetoothPin + Hw * 4);
      puVar1 = *(uint **)(iVar3 + 4);
      uVar2 = *puVar1 | *(uint *)(iVar3 + 8);
      goto LAB_00010258;
    }
    if (2 < uVar2) {
      return param_3;
    }
    iVar3 = uVar2 * 0xc + *(int *)(&pBluetoothPin + Hw * 4);
    *(undefined4 *)(*(int *)(iVar3 + 4) + 0xc) = *(undefined4 *)(iVar3 + 8);
  }
  iVar3 = (uint)local_2b * 0xc + *(int *)(&pBluetoothPin + Hw * 4);
  puVar1 = *(uint **)(iVar3 + 4);
  uVar2 = *puVar1 & ~*(uint *)(iVar3 + 8);
LAB_00010258:
  *puVar1 = uVar2;
  return param_3;
}



/* ---------------------------------------------------------------- */
/* SetGpio @ 00010270  (168 bytes) */

void SetGpio(uint param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = da8xx_syscfg0_base;
  for (iVar4 = 0; *(uint *)(MuxRegMap + iVar4 * 0x10) != 0xffffffff; iVar4 = iVar4 + 1) {
    if (*(uint *)(MuxRegMap + iVar4 * 0x10) == param_1) goto LAB_000102b4;
  }
  if (param_1 == 0xffffffff) {
LAB_000102b4:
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
/* InitGpio @ 00010328  (184 bytes) */

void InitGpio(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  do {
    *(int *)(*(int *)(&pBluetoothPin + Hw * 4) + iVar2 + 4) =
         GpioBase + (*(int *)(*(int *)(&pBluetoothPin + Hw * 4) + iVar2) >> 5) * 0x28 + 0x10;
    *(int *)(*(int *)(&pBluetoothPin + Hw * 4) + iVar2 + 8) =
         1 << (*(uint *)(*(int *)(&pBluetoothPin + Hw * 4) + iVar2) & 0x1f);
    puVar1 = (undefined4 *)(*(int *)(&pBluetoothPin + Hw * 4) + iVar2);
    iVar2 = iVar2 + 0xc;
    SetGpio(*puVar1);
  } while (iVar2 != 0x24);
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* init_module @ 000103f4  (396 bytes) */

undefined4 init_module(void)

{
  int iVar1;
  uint *puVar2;
  
  Hw = (uint)*HwId * 10 + (uint)HwId[1] + -0x210;
  if (Hw < 2) {
    Hw = 2;
  }
  if (4 < Hw) {
    Hw = 4;
  }
  __request_region(&iomem_resource,0xffff1ffc,4,"bluetooth_module",0);
  pLocalRam = davinci_ioremap(0xffff1ffa,6,0);
  __request_region(&iomem_resource,0x1e26000,0xd8,"bluetooth_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase != 0) {
    InitGpio();
    iVar1 = misc_register(Device1);
    if (iVar1 != 0) {
      printk("  %s device register failed\n","lms_bt");
    }
    iVar1 = misc_register(Device2);
    if (iVar1 != 0) {
      printk("  %s device register failed\n","lms_update");
    }
    *(undefined4 *)(*(int *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x10) + 8) =
         *(undefined4 *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x14);
    puVar2 = *(uint **)(*(int *)(&pBluetoothPin + Hw * 4) + 0x10);
    *puVar2 = *puVar2 & ~*(uint *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x14);
    *(undefined4 *)(*(int *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x1c) + 0xc) =
         *(undefined4 *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x20);
    puVar2 = *(uint **)(*(int *)(&pBluetoothPin + Hw * 4) + 0x1c);
    *puVar2 = *puVar2 & ~*(uint *)(*(int *)(&pBluetoothPin + Hw * 4) + 0x20);
    puVar2 = *(uint **)(*(int *)(&pBluetoothPin + Hw * 4) + 4);
    *puVar2 = *puVar2 | *(uint *)(*(int *)(&pBluetoothPin + Hw * 4) + 8);
  }
  return 0;
}



