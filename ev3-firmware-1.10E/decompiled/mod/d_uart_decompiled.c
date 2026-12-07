/* d_uart.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* Uart1Interrupt @ 00010000  (128 bytes) */

undefined4 Uart1Interrupt(void)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  puVar1 = Uart1Base;
  puVar5 = Uart1Base + 2;
  uVar4 = Uart1Base[2];
  uVar3 = (uint)Uart1RecBufIn;
  while( true ) {
    if ((uVar4 & 1) != 0) break;
    uVar2 = uVar3;
    if ((uVar4 & 0xf) != 2) {
      if ((uVar4 & 2) != 0) {
        Uart1RecBuf[uVar3] = (char)puVar1[5];
      }
      if ((uVar3 + 1) * 0x10000 < 0xff0001) {
        uVar2 = uVar3 + 1 & 0xffff;
      }
      else {
        uVar2 = 0;
      }
      Uart1RecBuf[uVar3] = (char)*puVar1;
    }
    uVar4 = *puVar5;
    uVar3 = uVar2;
  }
  Uart1RecBufIn = (short)uVar3;
  return 1;
}



/* ---------------------------------------------------------------- */
/* Uart1Read @ 00010084  (92 bytes) */

undefined4 Uart1Read(undefined1 *param_1)

{
  uint uVar1;
  
  uVar1 = (uint)Uart1RecBufOut;
  if (Uart1RecBufIn == uVar1) {
    return 0;
  }
  *param_1 = Uart1RecBuf[uVar1];
  Uart1RecBufOut = (ushort)(uVar1 + 1);
  if (0xff < (uVar1 + 1 & 0xffff)) {
    Uart1RecBufOut = 0;
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* Uart1Flush @ 000100e8  (52 bytes) */

void Uart1Flush(void)

{
  *(undefined4 *)(Uart1Base + 8) = 7;
  Uart1RecBufOut = 0;
  Uart1RecMesIn = 0;
  Uart1RecBufIn = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* Uart2Interrupt @ 00010120  (136 bytes) */

undefined4 Uart2Interrupt(void)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  puVar1 = Uart2Base;
  puVar5 = Uart2Base + 2;
  uVar4 = Uart2Base[2];
  uVar3 = (uint)Uart2RecBufIn;
  while( true ) {
    if ((uVar4 & 1) != 0) break;
    uVar2 = uVar3;
    if ((uVar4 & 0xf) != 2) {
      if ((uVar4 & 2) != 0) {
        Uart2RecBuf[uVar3] = (char)puVar1[5];
      }
      if ((uVar3 + 1) * 0x10000 < 0xff0001) {
        uVar2 = uVar3 + 1 & 0xffff;
      }
      else {
        uVar2 = 0;
      }
      Uart2RecBuf[uVar3] = (char)*puVar1;
    }
    uVar4 = *puVar5;
    uVar3 = uVar2;
  }
  Uart2RecBufIn = (short)uVar3;
  return 1;
}



/* ---------------------------------------------------------------- */
/* Uart2Read @ 000101ac  (96 bytes) */

undefined4 Uart2Read(undefined1 *param_1)

{
  uint uVar1;
  
  uVar1 = (uint)Uart2RecBufOut;
  if (Uart2RecBufIn == uVar1) {
    return 0;
  }
  *param_1 = Uart2RecBuf[uVar1];
  Uart2RecBufOut = (ushort)(uVar1 + 1);
  if (0xff < (uVar1 + 1 & 0xffff)) {
    Uart2RecBufOut = 0;
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* Uart2Flush @ 00010214  (56 bytes) */

void Uart2Flush(void)

{
  *(undefined4 *)(Uart2Base + 8) = 7;
  Uart2RecMesIn = 0;
  Uart2RecBufOut = 0;
  Uart2RecBufIn = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* Device2Write @ 00010254  (20 bytes) */

undefined4 Device2Write(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device2Read @ 00010268  (20 bytes) */

undefined4 Device2Read(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 0001027c  (240 bytes) */

uint Device1Write(undefined4 param_1,uint param_2,uint param_3)

{
  int iVar1;
  char *pcVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  undefined1 auStack_48 [7];
  char local_41 [37];
  
  if (param_3 < 0x22) {
    uVar4 = *(uint *)(((uint)auStack_48 & 0xffffe000) + 8);
    if (!CARRY4(param_2,param_3) && param_2 + param_3 <= uVar4) {
      uVar4 = 0;
    }
    if (uVar4 == 0) {
      __copy_from_user(local_41);
    }
    else if (param_3 != 0) {
      __memzero(local_41,param_3);
    }
    iVar1 = pUart;
    iVar5 = (int)local_41[0];
    if (iVar5 < 4) {
      pcVar2 = (char *)(pUart + iVar5 * 0x20 + 0xa674);
      for (uVar4 = 1; uVar4 < param_3; uVar4 = uVar4 + 1) {
        *pcVar2 = local_41[uVar4];
        pcVar2 = pcVar2 + 1;
      }
      pbVar3 = (byte *)(iVar1 + iVar5 + 0xa670);
      *(char *)(iVar1 + iVar5 + 0xa6f4) = (char)uVar4 + -1;
      *pbVar3 = *pbVar3 | 0x10;
      *(undefined1 *)((int)&WriteRequest + iVar5) = 1;
      return uVar4;
    }
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* UartPortDisable @ 00010374  (100 bytes) */

void UartPortDisable(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 2) {
    uVar1 = 1;
  }
  else {
    if (param_1 != 3) goto LAB_000103a8;
    uVar1 = 0;
  }
  lego_pru_uart_deactivate(uVar1);
LAB_000103a8:
  param_1 = param_1 * 0x3c;
  *(undefined4 *)(*(int *)(InputUartPin + param_1 + 4) + 8) =
       *(undefined4 *)(InputUartPin + param_1 + 8);
  **(uint **)(InputUartPin + param_1 + 4) =
       **(uint **)(InputUartPin + param_1 + 4) & ~*(uint *)(InputUartPin + param_1 + 8);
  return;
}



/* ---------------------------------------------------------------- */
/* Device2Ioctl @ 000103dc  (784 bytes) */

undefined4 Device2Ioctl(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined4 local_68;
  byte local_64;
  byte local_63;
  undefined1 local_62 [70];
  
  uVar3 = *(uint *)(((uint)&local_68 & 0xffffe000) + 8);
  uVar4 = param_4 + 0x48;
  uVar5 = uVar4;
  if (param_4 < 0xffffffb8) {
    uVar5 = uVar4 - (uVar3 + 1);
  }
  if (param_4 < 0xffffffb8 && uVar4 <= uVar3) {
    uVar3 = 0;
  }
  if (uVar3 == 0) {
    __copy_from_user(&local_68,param_4,0x48);
  }
  else {
    __memzero(&local_68,0x48,param_3,uVar5);
  }
  iVar6 = pUart;
  uVar5 = (uint)local_64;
  switch(param_3) {
  case 0xc0487405:
    TestMode = 1;
    puVar8 = UartPort;
    uVar5 = 0;
    do {
      UartPortDisable(uVar5 & 0xff);
      memcpy(puVar8,UartPortDefault,0xb0);
      iVar6 = pUart + uVar5;
      uVar5 = uVar5 + 1;
      *(undefined1 *)(iVar6 + 0xa670) = 0;
      puVar8[0x14] = 0;
      puVar8 = puVar8 + 0xb0;
    } while (uVar5 != 4);
    break;
  case 0xc0487406:
    *(byte *)(pUart + 0xa670) = *(byte *)(pUart + 0xa670) & 0xf7;
    UartPort[0x14] = 0x13;
    *(byte *)(iVar6 + 0xa671) = *(byte *)(iVar6 + 0xa671) & 0xf7;
    UartPort[0xc4] = 0x13;
    *(byte *)(iVar6 + 0xa672) = *(byte *)(iVar6 + 0xa672) & 0xf7;
    UartPort[0x174] = 0x13;
    *(byte *)(iVar6 + 0xa673) = *(byte *)(iVar6 + 0xa673) & 0xf7;
    TestMode = 0;
    UartPort[0x224] = 0x13;
    break;
  case 0xc0487407:
    puVar8 = UartPort + 0x14;
    do {
      memcpy(puVar8 + -0x14,UartPortDefault,0xb0);
      *(undefined4 *)(puVar8 + -0x10) = local_68;
      puVar7 = puVar8 + 0xb0;
      *puVar8 = 1;
      puVar8 = puVar7;
    } while (puVar7 != TypeData + 0xc);
    break;
  case 0xc0487408:
    *(byte *)(pUart + 0xa670) = *(byte *)(pUart + 0xa670) & 0xf7;
    UartPort[0x14] = 0x13;
    *(byte *)(iVar6 + 0xa671) = *(byte *)(iVar6 + 0xa671) & 0xf7;
    UartPort[0xc4] = 0x13;
    *(byte *)(iVar6 + 0xa672) = *(byte *)(iVar6 + 0xa672) & 0xf7;
    UartPort[0x174] = 0x13;
    *(byte *)(iVar6 + 0xa673) = *(byte *)(iVar6 + 0xa673) & 0xf7;
    UartPort[0x224] = 0x13;
    break;
  case 0xc0487409:
    bVar1 = UartPort[uVar5 * 0xb0 + 0x2d];
    cVar2 = '\0';
    while( true ) {
      iVar6 = (int)cVar2;
      cVar2 = cVar2 + '\x01';
      if (((int)(uint)bVar1 <= iVar6) || (0x3f < iVar6 || (char)local_63 <= iVar6)) break;
      local_62[iVar6] = UartPort[uVar5 * 0xb0 + iVar6 + 0x30];
    }
    uVar3 = *(uint *)(((uint)&local_68 & 0xffffe000) + 8);
    if (param_4 < 0xffffffb8 && param_4 + 0x48 <= uVar3) {
      uVar3 = 0;
    }
    if (uVar3 == 0) {
      __copy_to_user(param_4,&local_68,0x48);
    }
    UartPort[uVar5 * 0xb0 + 0x2d] = 0;
    break;
  case 0xc048740a:
    bVar1 = 0;
    while( true ) {
      iVar6 = (int)((uint)bVar1 * 0x1000000) >> 0x18;
      if (0x3f < iVar6 || (int)((uint)local_63 * 0x1000000) <= (int)((uint)bVar1 * 0x1000000))
      break;
      UartPort[uVar5 * 0xb0 + iVar6 + 0x70] = local_62[iVar6];
      bVar1 = bVar1 + 1;
    }
    UartPort[uVar5 * 0xb0 + 0x2e] = bVar1;
    UartPort[uVar5 * 0xb0 + 0x2f] = 0;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device1Ioctl @ 00010724  (612 bytes) */

undefined4 Device1Ioctl(undefined4 param_1,undefined4 param_2,uint param_3,undefined1 *param_4)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined1 uVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined1 *puVar9;
  char *pcVar10;
  byte *pbVar11;
  byte *pbVar12;
  bool bVar13;
  bool bVar14;
  undefined1 auStack_30 [4];
  char local_2c [8];
  char local_24 [8];
  
  if (param_3 == 0xc03c7501) {
    iVar3 = (int)(char)param_4[0x39];
    iVar8 = (int)(char)param_4[0x38];
    cVar1 = param_4[0x39];
    bVar14 = SBORROW4(iVar3,7);
    iVar4 = iVar3 + -7;
    bVar13 = iVar3 == 7;
    if (iVar3 < 8) {
      bVar14 = SBORROW4(iVar8,3);
      iVar4 = iVar8 + -3;
      bVar13 = iVar8 == 3;
    }
    cVar2 = param_4[0x38];
    if (!bVar13 && iVar4 < 0 == bVar14) {
      return 0;
    }
    puVar7 = *(undefined1 **)(((uint)auStack_30 & 0xffffe000) + 8);
    if (param_4 < (undefined1 *)0xffffffc8 && param_4 + 0x38 <= puVar7) {
      puVar7 = (undefined1 *)0x0;
    }
    if (puVar7 == (undefined1 *)0x0) {
      __copy_to_user(param_4,TypeData + iVar3 * 0x38 + iVar8 * 0x1c0);
    }
    if (Changed[cVar2 * 8 + (int)cVar1] == '\0') {
      *param_4 = 0;
    }
    iVar4 = (int)&Uart1Base + (int)cVar1 + cVar2 * 8;
    uVar5 = 0;
  }
  else {
    if (param_3 < 0xc03c7501) {
      if (param_3 != 0xc00c7500) {
        return 0;
      }
      puVar9 = *(undefined1 **)(((uint)auStack_30 & 0xffffe000) + 8);
      puVar6 = param_4 + 0xc;
      puVar7 = puVar6;
      if (param_4 < (undefined1 *)0xfffffff4) {
        puVar7 = puVar6 + -(int)(puVar9 + 1);
      }
      if (param_4 < (undefined1 *)0xfffffff4 && puVar6 <= puVar9) {
        puVar9 = (undefined1 *)0x0;
      }
      if (puVar9 == (undefined1 *)0x0) {
        __copy_from_user(local_2c,param_4,0xc);
      }
      else {
        __memzero(local_2c,0xc,puVar7);
      }
      pcVar10 = local_2c;
      puVar7 = UartPort;
      pbVar11 = (byte *)(pUart + 0xa670);
      iVar4 = 0;
      pbVar12 = pbVar11;
      do {
        if (local_2c[iVar4] == 'z') {
          if (*(char *)((int)&UartConfigured + iVar4) == '\0') {
            *(undefined1 *)((int)&UartConfigured + iVar4) = 1;
            puVar7[0x14] = 1;
          }
          else if ((puVar7[0x12] != '\0') && ((uint)(byte)puVar7[0x1c] != (int)pcVar10[8])) {
            puVar7[0x1c] = pcVar10[8];
            puVar7[0x13] = 1;
            *pbVar12 = *pbVar12 & 0xf7;
          }
        }
        else {
          *pbVar11 = *pbVar11 & 0xf7;
          if (*(char *)((int)&UartConfigured + iVar4) != '\0') {
            *(undefined1 *)((int)&UartConfigured + iVar4) = 0;
            puVar7[0x14] = 0x13;
          }
        }
        iVar4 = iVar4 + 1;
        pcVar10 = pcVar10 + 1;
        puVar7 = puVar7 + 0xb0;
        pbVar11 = pbVar11 + 1;
        pbVar12 = pbVar12 + 1;
      } while (iVar4 != 4);
      return 0;
    }
    if (param_3 != 0xc03c7502) {
      if (param_3 == 0xc03c7503) {
        pbVar12 = (byte *)(pUart + (char)param_4[0x38] + 0xa670);
        *pbVar12 = *pbVar12 & 0xfe;
        return 0;
      }
      return 0;
    }
    iVar8 = (int)(char)param_4[0x38];
    iVar3 = (int)(char)param_4[0x39];
    bVar14 = SBORROW4(iVar3,7);
    iVar4 = iVar3 + -7;
    bVar13 = iVar3 == 7;
    if (iVar3 < 8) {
      bVar14 = SBORROW4(iVar8,3);
      iVar4 = iVar8 + -3;
      bVar13 = iVar8 == 3;
    }
    if (!bVar13 && iVar4 < 0 == bVar14) {
      return 0;
    }
    iVar4 = (int)&Uart1Base + iVar3 + iVar8 * 8;
    uVar5 = 1;
  }
  *(undefined1 *)(iVar4 + 0xcd4) = uVar5;
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device1Mmap @ 000109a8  (80 bytes) */

undefined4 Device1Mmap(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = remap_pfn_range(param_2,*(int *)(param_2 + 4),pUart >> 0xc,
                          *(int *)(param_2 + 8) - *(int *)(param_2 + 4),pgprot_user | 0x180);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = 0xfffffff5;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 00010a00  (140 bytes) */

int Device1Read(undefined4 param_1,int param_2,uint param_3)

{
  byte bVar1;
  uint uVar2;
  size_t __maxlen;
  char *__format;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  
  iVar4 = 0;
  puVar5 = UartPort;
  uVar2 = 5;
  iVar3 = 0;
  while( true ) {
    __maxlen = 4;
    __format = "%2u ";
    if (3 < iVar3 || param_3 <= uVar2) break;
    if (iVar3 == 3) {
      __maxlen = 5;
      __format = "%2u\r";
      bVar1 = UartPort[0x224];
    }
    else {
      bVar1 = puVar5[0x14];
    }
    uVar2 = snprintf((char *)(param_2 + iVar4),__maxlen,__format,(uint)bVar1);
    iVar3 = iVar3 + 1;
    iVar4 = iVar4 + uVar2;
    param_3 = param_3 - uVar2;
    puVar5 = puVar5 + 0xb0;
  }
  return iVar4;
}



/* ---------------------------------------------------------------- */
/* SetGpio @ 00010a9c  (200 bytes) */

void SetGpio(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  if ((int)param_1 < 0) {
    return;
  }
  iVar2 = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  iVar1 = da8xx_syscfg0_base;
  do {
    if (*(uint *)(MuxRegMap + iVar2 * 0x10) == 0xffffffff) {
      printk("*   GP%d_%-2d  ********* ERROR not found *********\n",(int)param_1 >> 4,param_1 & 0xf)
      ;
LAB_00010b48:
      *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
      *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
      return;
    }
    if (*(uint *)(MuxRegMap + iVar2 * 0x10) == param_1) {
      iVar3 = (uint)*(ushort *)(MuxRegMap + iVar2 * 0x10 + 4) * 4 + 0x120;
      uVar4 = *(uint *)(da8xx_syscfg0_base + iVar3) & *(uint *)(MuxRegMap + iVar2 * 0x10 + 8);
      *(uint *)(da8xx_syscfg0_base + iVar3) = uVar4;
      *(uint *)(iVar1 + iVar3) = uVar4 | *(uint *)(MuxRegMap + iVar2 * 0x10 + 0xc);
      goto LAB_00010b48;
    }
    iVar2 = iVar2 + 1;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* UartPortEnable @ 00010b78  (120 bytes) */

void UartPortEnable(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x3c;
  SetGpio(*(undefined4 *)(InputUartPin + iVar1 + 0xc));
  *(undefined4 *)(*(int *)(InputUartPin + iVar1 + 4) + 0xc) =
       *(undefined4 *)(InputUartPin + iVar1 + 8);
  **(uint **)(InputUartPin + iVar1 + 4) =
       **(uint **)(InputUartPin + iVar1 + 4) & ~*(uint *)(InputUartPin + iVar1 + 8);
  switch(param_1) {
  case 0:
    Uart1Flush();
    return;
  case 1:
    Uart2Flush();
    return;
  case 2:
    lego_pru_uart_activate(1);
    return;
  case 3:
    lego_pru_uart_activate(0);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* Uart1ReceiveInterruptFake @ 00010c04  (144 bytes) */

undefined4 Uart1ReceiveInterruptFake(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 extraout_r1;
  uint uVar4;
  uint *puVar5;
  undefined4 local_28;
  undefined4 uStack_24;
  
  uVar3 = Uart1ReceiveTime._4_4_;
  uVar2 = (undefined4)Uart1ReceiveTime;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_28);
  hrtimer_forward(param_1,extraout_r1,local_28,uStack_24,uVar2,uVar3);
  puVar1 = Uart1Base;
  uVar4 = (uint)Uart1RecBufIn;
  puVar5 = Uart1Base + 5;
  while( true ) {
    if ((*puVar5 & 1) == 0) break;
    Uart1RecBuf[uVar4] = (char)*puVar1;
    if ((uVar4 + 1) * 0x10000 < 0xff0001) {
      uVar4 = uVar4 + 1 & 0xffff;
    }
    else {
      uVar4 = 0;
    }
  }
  Uart1RecBufIn = (short)uVar4;
  return 1;
}



/* ---------------------------------------------------------------- */
/* UartPortSetup @ 00010c9c  (248 bytes) */

void UartPortSetup(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  switch(param_1) {
  case 0:
    uVar1 = __aeabi_uidiv(132000000,param_2 << 4);
    *(undefined4 *)(Uart1Base + 0xc) = 3;
    *(undefined4 *)(Uart1Base + 0x34) = 0;
    *(uint *)(Uart1Base + 0x20) = uVar1 & 0xff;
    *(uint *)(Uart1Base + 0x24) = uVar1 >> 8 & 0xff;
    *(undefined4 *)(Uart1Base + 8) = 1;
    *(undefined4 *)(Uart1Base + 0x10) = 0;
    *(undefined4 *)(Uart1Base + 4) = 0;
    return;
  case 1:
    uVar1 = __aeabi_uidiv(150000000,param_2 << 4);
    *(undefined4 *)(Uart2Base + 0xc) = 3;
    *(undefined4 *)(Uart2Base + 0x34) = 0;
    *(uint *)(Uart2Base + 0x20) = uVar1 & 0xff;
    *(uint *)(Uart2Base + 0x24) = uVar1 >> 8 & 0xff;
    *(undefined4 *)(Uart2Base + 8) = 1;
    *(undefined4 *)(Uart2Base + 0x10) = 0;
    *(undefined4 *)(Uart2Base + 4) = 1;
    return;
  case 2:
    lego_pru_set_baudrate(1);
    return;
  case 3:
    lego_pru_set_baudrate(0);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* Uart3Read @ 00010db0  (40 bytes) */

bool Uart3Read(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = lego_pru_read_bytes(1,param_1,1);
  return iVar1 != 0;
}



/* ---------------------------------------------------------------- */
/* Uart4Read @ 00010dd8  (40 bytes) */

bool Uart4Read(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = lego_pru_read_bytes(0,param_1,1);
  return iVar1 != 0;
}



/* ---------------------------------------------------------------- */
/* UartPortFlush @ 00010e00  (104 bytes) */

void UartPortFlush(undefined4 param_1)

{
  int iVar1;
  undefined1 uStack_11;
  
  switch(param_1) {
  case 0:
    Uart1Flush();
    break;
  case 1:
    Uart2Flush();
    break;
  case 2:
    do {
      iVar1 = Uart3Read(&uStack_11);
    } while (iVar1 != 0);
    Uart3RecMesIn = 0;
    break;
  case 3:
    do {
      iVar1 = Uart4Read(&uStack_11);
    } while (iVar1 != 0);
    Uart4RecMesIn = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* UartPortReceive @ 00010e7c  (80 bytes) */

undefined4 UartPortReceive(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  switch(param_1) {
  case 0:
    uVar1 = Uart1Read(param_2);
    return uVar1;
  case 1:
    uVar1 = Uart2Read(param_2);
    return uVar1;
  case 2:
    uVar1 = Uart3Read(param_2);
    return uVar1;
  case 3:
    uVar1 = Uart4Read(param_2);
    return uVar1;
  default:
    return 0;
  }
}



/* ---------------------------------------------------------------- */
/* UartPortSend @ 00010edc  (132 bytes) */

undefined4 UartPortSend(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined1 local_11;
  
  local_11 = (undefined1)param_2;
  switch(param_1) {
  case 0:
    puVar3 = Uart1Base;
    break;
  case 1:
    puVar3 = Uart2Base;
    break;
  case 2:
    uVar1 = 1;
    goto LAB_00010f5c;
  case 3:
    uVar1 = 0;
LAB_00010f5c:
    iVar2 = lego_pru_write_bytes(uVar1,&local_11,1);
    if (iVar2 == 0) {
      return 0;
    }
    return 1;
  default:
    goto switchD_00010ef4_default;
  }
  uVar1 = 0;
  if ((puVar3[5] & 0x20) != 0) {
    *puVar3 = param_2;
switchD_00010ef4_default:
    uVar1 = 1;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* Device1TimerInterrupt1 @ 00010f74  (7040 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 Device1TimerInterrupt1(int param_1)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  byte bVar4;
  int iVar5;
  size_t sVar6;
  uint uVar7;
  int iVar8;
  byte bVar9;
  undefined4 extraout_r1;
  undefined4 *puVar10;
  undefined1 *puVar11;
  undefined1 uVar12;
  byte *pbVar13;
  char cVar14;
  byte bVar15;
  char cVar16;
  ushort uVar17;
  uint uVar18;
  undefined1 *puVar19;
  uint uVar20;
  int iVar21;
  uint uVar22;
  uint uVar23;
  undefined4 uVar24;
  bool bVar25;
  undefined4 local_60;
  undefined4 uStack_5c;
  byte local_52 [32];
  byte local_32;
  byte local_31 [5];
  
  uVar2 = Device1Time._4_4_;
  uVar24 = (undefined4)Device1Time;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_60);
  uVar20 = 0;
  hrtimer_forward(param_1,extraout_r1,local_60,uStack_5c,uVar24,uVar2);
  bVar9 = 0;
  cVar16 = '\x04';
  do {
    if ((3 < (byte)UartPort[uVar20 * 0xb0 + 0x14]) && (TestMode == '\0')) {
      uVar17 = *(ushort *)(UartPort + uVar20 * 0xb0 + 0x10) + 1;
      *(ushort *)(UartPort + uVar20 * 0xb0 + 0x10) = uVar17;
      if ((99 < uVar17) &&
         ((*(uint *)(InputUartPin + uVar20 * 0x3c + 0x38) &
          *(uint *)(*(int *)(InputUartPin + uVar20 * 0x3c + 0x34) + 0x10)) != 0)) {
        UartPortDisable(uVar20);
        memcpy(UartPort + uVar20 * 0xb0,UartPortDefault,0xb0);
        UartPortEnable(uVar20);
        UartPortSetup(uVar20,*(undefined4 *)(UartPort + uVar20 * 0xb0 + 4));
        puVar19 = TypeData + uVar20 * 0x1c0;
        cVar14 = '\0';
        puVar11 = Changed + uVar20 * 8;
        do {
          memcpy(puVar19,&TypeDefaultUart,0x38);
          cVar14 = cVar14 + '\x01';
          *puVar11 = 0;
          puVar19 = puVar19 + 0x38;
          puVar11 = puVar11 + 1;
        } while (cVar14 != '\b');
        *(undefined2 *)(pUart + (uVar20 + 0x5330) * 2) = 0;
        *(undefined2 *)(pUart + (uVar20 + 0x5334) * 2) = 0;
        *(undefined1 *)(pUart + uVar20 + 0xa670) = 0;
        UartPortFlush(uVar20);
        UartPort[uVar20 * 0xb0 + 0x14] = 5;
      }
      if ((*(uint *)(InputUartPin + uVar20 * 0x3c + 0x38) &
          *(uint *)(*(int *)(InputUartPin + uVar20 * 0x3c + 0x34) + 0x10)) != 0) {
        *(undefined2 *)(UartPort + uVar20 * 0xb0 + 0x10) = 0;
      }
    }
    if (TestMode != '\0') {
      cVar14 = UartPort[uVar20 * 0xb0 + 0x14];
      if (cVar14 == '\x03') {
        UartPortEnable(uVar20);
        UartPortSetup(uVar20,*(undefined4 *)(UartPort + uVar20 * 0xb0 + 4));
        *(undefined1 *)(pUart + uVar20 + 0xa670) = 0;
        UartPortFlush(uVar20);
        UartPort[uVar20 * 0xb0 + 0x2d] = 0;
        uVar12 = 6;
LAB_00012b34:
        UartPort[uVar20 * 0xb0 + 0x14] = uVar12;
      }
      else if (cVar14 == '\x06') {
        iVar5 = uVar20 * 0xb0;
        if (((uint)(byte)UartPort[iVar5 + 0x2f] < (uint)(byte)UartPort[iVar5 + 0x2e]) &&
           (iVar8 = UartPortSend(uVar20,UartPort[iVar5 + (uint)(byte)UartPort[iVar5 + 0x2f] + 0x70])
           , iVar8 != 0)) {
          UartPort[iVar5 + 0x2f] = UartPort[iVar5 + 0x2f] + '\x01';
        }
        iVar5 = UartPortReceive(uVar20,local_31);
        if (iVar5 != 0) {
          iVar5 = uVar20 * 0xb0;
          bVar4 = UartPort[iVar5 + 0x2d];
          if (bVar4 < 0x40) {
            UartPort[iVar5 + (uint)bVar4 + 0x30] = local_31[0];
            UartPort[iVar5 + 0x2d] = bVar4 + 1;
          }
        }
      }
      else if (cVar14 == '\x01') {
        UartPortDisable(uVar20);
        iVar5 = uVar20 * 0x3c;
        **(uint **)(InputUartPin + iVar5 + 0x28) =
             **(uint **)(InputUartPin + iVar5 + 0x28) | *(uint *)(InputUartPin + iVar5 + 0x2c);
        **(uint **)(InputUartPin + iVar5 + 0x34) =
             **(uint **)(InputUartPin + iVar5 + 0x34) | *(uint *)(InputUartPin + iVar5 + 0x38);
        uVar12 = 3;
        goto LAB_00012b34;
      }
      goto LAB_00012bb0;
    }
    switch(UartPort[uVar20 * 0xb0 + 0x14]) {
    case 0:
      pbVar13 = (byte *)(pUart + uVar20 + 0xa670);
      *pbVar13 = *pbVar13 & 0xef;
      pbVar13 = (byte *)(pUart + uVar20 + 0xa670);
      *pbVar13 = *pbVar13 & 0xf7;
      *(undefined1 *)((int)&WriteRequest + uVar20) = 0;
      break;
    case 1:
      iVar5 = uVar20 * 0x3c;
      **(uint **)(InputUartPin + iVar5 + 0x28) =
           **(uint **)(InputUartPin + iVar5 + 0x28) | *(uint *)(InputUartPin + iVar5 + 0x2c);
      **(uint **)(InputUartPin + iVar5 + 0x34) =
           **(uint **)(InputUartPin + iVar5 + 0x34) | *(uint *)(InputUartPin + iVar5 + 0x38);
      UartPort[uVar20 * 0xb0 + 0x14] = 3;
      break;
    case 2:
      UartPortDisable(uVar20);
      uVar12 = 3;
      puVar10 = &Uart1Base + uVar20 * 0x2c;
      goto LAB_0001132c;
    case 3:
      memcpy(UartPort + uVar20 * 0xb0,UartPortDefault,0xb0);
      UartPortEnable(uVar20);
      UartPortSetup(uVar20,*(undefined4 *)(UartPort + uVar20 * 0xb0 + 4));
      puVar19 = TypeData + uVar20 * 0x1c0;
      cVar14 = '\0';
      puVar11 = Changed + uVar20 * 8;
      do {
        memcpy(puVar19,&TypeDefaultUart,0x38);
        cVar14 = cVar14 + '\x01';
        *puVar11 = 0;
        puVar19 = puVar19 + 0x38;
        puVar11 = puVar11 + 1;
      } while (cVar14 != '\b');
      *(undefined2 *)(pUart + (uVar20 + 0x5330) * 2) = 0;
      *(undefined2 *)(pUart + (uVar20 + 0x5334) * 2) = 0;
      *(undefined1 *)(pUart + uVar20 + 0xa670) = 0;
      UartPortFlush(uVar20);
      puVar10 = &Uart1Base + uVar20 * 0x2c;
      uVar12 = 5;
      goto LAB_0001132c;
    default:
      iVar5 = UartPortReceive(uVar20,local_31);
      if (iVar5 == 0) break;
      switch(UartPort[uVar20 * 0xb0 + 0x14]) {
      case 6:
        iVar8 = uVar20 * 0xb0;
        bVar4 = local_31[0] & 0xc0;
        iVar5 = (uVar20 * 0xb + 1) * 0x10;
        UartPort[iVar5 + 6] = 0;
        UartPort[iVar8 + 0x2d] = 0;
        UartPort[iVar8 + 0x19] = 0xff;
        UartPort[iVar5 + 7] = local_31[0];
        if (bVar4 == 0x80) {
          uVar12 = 9;
          UartPort[iVar8 + 0x2c] = (char)(1 << (local_31[0] >> 3 & 7));
        }
        else {
          if (bVar4 == 0xc0) break;
          if (bVar4 == 0x40) {
            uVar12 = 8;
            UartPort[iVar8 + 0x2c] = (char)(1 << (local_31[0] >> 3 & 7));
          }
          else {
            if (local_31[0] == 2) break;
            if (local_31[0] == 4) {
              if ((UartPort[iVar8 + 0x1a] == '\0') &&
                 ((*(uint *)(UartPort + iVar8) & 0x2103) == 0x2103)) {
                *(undefined2 *)(UartPort + uVar20 * 0xb0 + 0xc) = 0;
                uVar12 = 0xc;
              }
              else {
                uVar12 = 0xf;
              }
            }
            else {
              if (local_31[0] == 0) break;
              uVar12 = 7;
              UartPort[iVar8 + 0x2c] = (char)(1 << (local_31[0] >> 3 & 7));
            }
          }
        }
        UartPort[iVar5 + 4] = uVar12;
        break;
      case 7:
        iVar5 = uVar20 * 0xb0;
        bVar4 = UartPort[iVar5 + 0x2d];
        iVar8 = (uint)bVar4 + iVar5;
        if ((uint)bVar4 < (uint)(byte)UartPort[iVar5 + 0x2c]) {
          *(byte *)((int)&Uart1Base + iVar8 + 0x33c) = local_31[0];
          UartPort[iVar5 + 0x2d] = bVar4 + 1;
        }
        else {
          *(undefined1 *)((int)&Uart1Base + iVar8 + 0x33c) = 0;
          UartPort[uVar20 * 0xb0 + 0x14] = 6;
        }
        break;
      case 8:
        iVar8 = uVar20 * 0xb0;
        bVar4 = UartPort[iVar8 + 0x2d];
        uVar18 = (uint)(byte)UartPort[iVar8 + 0x2c];
        iVar5 = (uint)bVar4 + iVar8;
        if (bVar4 < uVar18) {
          *(byte *)((int)&Uart1Base + iVar5 + 0x33c) = local_31[0];
          UartPort[iVar8 + 0x2d] = bVar4 + 1;
        }
        else {
          bVar4 = UartPort[iVar8 + 0x19];
          iVar21 = (uVar20 * 0xb + 1) * 0x10;
          uVar7 = 0;
          UartPort[iVar21 + 4] = 6;
          *(undefined1 *)((int)&Uart1Base + iVar5 + 0x33c) = 0;
          if (bVar4 == local_31[0]) {
            if ((UartPort[iVar21 + 7] & 7) == 1) {
              if ((7 < (byte)UartPort[iVar8 + 0x30]) || ((*(uint *)(UartPort + iVar8) & 2) != 0))
              goto LAB_00011788;
              cVar14 = UartPort[iVar8 + 0x30] + 1;
              UartPort[iVar8 + 0x1a] = cVar14;
              if (1 < uVar18) {
                cVar14 = UartPort[iVar8 + 0x31] + '\x01';
              }
              UartPort[iVar8 + 0x1b] = cVar14;
              uVar18 = *(uint *)(UartPort + uVar20 * 0xb0) | 2;
            }
            else {
              if ((UartPort[iVar21 + 7] & 7) != 2) break;
              uVar23 = 0;
              pbVar13 = UartPort + iVar8 + 0x30;
              for (; uVar7 != uVar18 * 8; uVar7 = uVar7 + 8) {
                uVar23 = uVar23 | (uint)*pbVar13 << (uVar7 & 0xff);
                pbVar13 = pbVar13 + 1;
              }
              if ((0x6fea0 < uVar23 - 0x960) || ((*(uint *)(UartPort + uVar20 * 0xb0) & 4) != 0)) {
                uVar12 = 0xe;
                puVar10 = &Uart1Base + uVar20 * 0x2c;
                goto LAB_00011ff0;
              }
              if (uVar23 < 0xe101 && *(int *)(UartPort + uVar20 * 0xb0 + 4) != 0x960) {
                uVar24 = __aeabi_uidiv(*(int *)(UartPort + uVar20 * 0xb0 + 4) * uVar23,0x960);
                *(undefined4 *)(UartPort + (uVar20 * 0x16 + 1) * 8) = uVar24;
              }
              else {
                *(uint *)(UartPort + uVar20 * 0xb0 + 8) = uVar23;
              }
              uVar18 = *(uint *)(UartPort + uVar20 * 0xb0) | 4;
            }
            *(uint *)(UartPort + uVar20 * 0xb0) = uVar18;
          }
          else {
LAB_00011788:
            UartPort[iVar21 + 4] = 0xe;
          }
        }
        break;
      case 9:
        iVar5 = (uVar20 * 0xb + 1) * 0x10;
        if (UartPort[iVar5 + 6] == '\0') {
          UartPort[uVar20 * 0xb0 + 0x18] = local_31[0];
          if ((local_31[0] == 0x80) && ((byte)UartPort[uVar20 * 0xb0 + 0x2c] < 2)) {
            UartPort[iVar5 + 4] = 0xf;
          }
          iVar5 = (uVar20 * 0xb + 1) * 0x10;
          UartPort[iVar5 + 6] = UartPort[iVar5 + 6] + '\x01';
        }
        else {
          iVar21 = uVar20 * 0xb0;
          bVar4 = UartPort[iVar21 + 0x2d];
          uVar18 = (uint)(byte)UartPort[iVar21 + 0x2c];
          iVar8 = (uint)bVar4 + iVar21;
          if (bVar4 < uVar18) {
            *(byte *)((int)&Uart1Base + iVar8 + 0x33c) = local_31[0];
            UartPort[iVar21 + 0x2d] = bVar4 + 1;
          }
          else {
            bVar4 = UartPort[iVar21 + 0x19];
            UartPort[iVar5 + 4] = 6;
            *(undefined1 *)((int)&Uart1Base + iVar8 + 0x33c) = 0;
            if (bVar4 == local_31[0]) {
              bVar4 = UartPort[iVar21 + 0x18];
              uVar7 = (byte)UartPort[iVar5 + 7] & 7;
              if (bVar4 == 2) {
                uVar22 = 0;
                uVar23 = 0;
                while( true ) {
                  bVar25 = 2 < uVar23;
                  if (uVar23 < 4) {
                    bVar25 = uVar18 <= uVar23;
                  }
                  if (bVar25) break;
                  uVar22 = uVar22 | (uint)(byte)UartPort[uVar20 * 0xb0 + uVar23 + 0x30] <<
                                    ((uVar23 & 0x1f) << 3);
                  uVar23 = uVar23 + 1 & 0xff;
                }
                *(uint *)(TypeData + uVar7 * 0x38 + uVar20 * 0x1c0 + 0x1c) = uVar22;
                uVar23 = 0;
                for (uVar18 = 0;
                    uVar18 < 4 && (int)uVar18 < (int)((byte)UartPort[uVar20 * 0xb0 + 0x2c] - 4);
                    uVar18 = uVar18 + 1 & 0xff) {
                  uVar23 = uVar23 | (uint)(byte)UartPort[uVar20 * 0xb0 + uVar18 + 0x34] <<
                                    ((uVar18 & 0x1f) << 3);
                }
                iVar8 = uVar7 * 0x38 + uVar20 * 0x1c0;
                *(uint *)(TypeData + iVar8 + 0x20) = uVar23;
                iVar5 = (uVar20 * 0xb + 1) * 0x10;
                puVar11 = UartPort + iVar5;
                if ((int)(char)TypeData[iVar8 + 0xe] == ((byte)UartPort[iVar5 + 7] & 7)) {
                  puVar10 = &Uart1Base + uVar20 * 0x2c;
                  if ((*(uint *)(UartPort + uVar20 * 0xb0) & 0x400) == 0) {
                    uVar18 = *(uint *)(UartPort + uVar20 * 0xb0) | 0x400;
LAB_00011d4c:
                    puVar10[0xc3] = uVar18;
                    goto LAB_00011f98;
                  }
                }
LAB_00011d54:
                puVar11[4] = 0xf;
              }
              else if (bVar4 < 3) {
                if (bVar4 == 0) {
                  *(uint *)(UartPort + iVar21) = *(uint *)(UartPort + iVar21) & 0xffffc0ff;
                  if ((byte)UartPort[iVar21 + 0x30] - 0x41 < 0x3a) {
                    sVar6 = strlen(UartPort + iVar21 + 0x30);
                    if (sVar6 < 0xc) {
                      snprintf(UartPort + iVar21 + 0x20,0xc,"%s",UartPort + iVar21 + 0x30);
                      TypeData[uVar7 * 0x38 + uVar20 * 0x1c0 + 0xe] = (char)uVar7;
                      uVar18 = *(uint *)(UartPort + iVar21) | 0x100;
                      goto LAB_00011da0;
                    }
                  }
                  puVar10 = &Uart1Base + uVar20 * 0x2c;
                  goto LAB_00011f90;
                }
                if (bVar4 == 1) {
                  uVar22 = 0;
                  uVar23 = 0;
                  while( true ) {
                    bVar25 = 2 < uVar23;
                    if (uVar23 < 4) {
                      bVar25 = uVar18 <= uVar23;
                    }
                    if (bVar25) break;
                    uVar22 = uVar22 | (uint)(byte)UartPort[uVar20 * 0xb0 + uVar23 + 0x30] <<
                                      ((uVar23 & 0x1f) << 3);
                    uVar23 = uVar23 + 1 & 0xff;
                  }
                  *(uint *)(TypeData + uVar7 * 0x38 + uVar20 * 0x1c0 + 0x14) = uVar22;
                  uVar23 = 0;
                  for (uVar18 = 0;
                      uVar18 < 4 && (int)uVar18 < (int)((byte)UartPort[uVar20 * 0xb0 + 0x2c] - 4);
                      uVar18 = uVar18 + 1 & 0xff) {
                    uVar23 = uVar23 | (uint)(byte)UartPort[uVar20 * 0xb0 + uVar18 + 0x34] <<
                                      ((uVar18 & 0x1f) << 3);
                  }
                  iVar8 = uVar7 * 0x38 + uVar20 * 0x1c0;
                  *(uint *)(TypeData + iVar8 + 0x18) = uVar23;
                  iVar5 = (uVar20 * 0xb + 1) * 0x10;
                  puVar11 = UartPort + iVar5;
                  if ((int)(char)TypeData[iVar8 + 0xe] == ((byte)UartPort[iVar5 + 7] & 7)) {
                    puVar10 = &Uart1Base + uVar20 * 0x2c;
                    if ((*(uint *)(UartPort + uVar20 * 0xb0) & 0x200) == 0) {
                      uVar18 = *(uint *)(UartPort + uVar20 * 0xb0) | 0x200;
                      goto LAB_00011d4c;
                    }
                  }
                  goto LAB_00011d54;
                }
              }
              else if (bVar4 == 4) {
                if ((*(uint *)(UartPort + iVar21) & 0x1000) != 0) goto LAB_00011db8;
                snprintf(TypeData + uVar7 * 0x38 + uVar20 * 0x1c0 + 0x31,5,"%s",iVar21 + 0x1a89c);
                uVar18 = *(uint *)(UartPort + iVar21) | 0x1000;
LAB_00011da0:
                *(uint *)(UartPort + iVar21) = uVar18;
              }
              else {
                if (bVar4 < 4) {
                  uVar22 = 0;
                  uVar23 = uVar22;
                  while( true ) {
                    bVar25 = 2 < uVar23;
                    if (uVar23 < 4) {
                      bVar25 = uVar18 <= uVar23;
                    }
                    if (bVar25) break;
                    uVar22 = uVar22 | (uint)(byte)UartPort[uVar20 * 0xb0 + uVar23 + 0x30] <<
                                      ((uVar23 & 0x1f) << 3);
                    uVar23 = uVar23 + 1 & 0xff;
                  }
                  *(uint *)(TypeData + uVar7 * 0x38 + uVar20 * 0x1c0 + 0x24) = uVar22;
                  uVar23 = 0;
                  for (uVar18 = 0;
                      uVar18 < 4 && (int)uVar18 < (int)((byte)UartPort[uVar20 * 0xb0 + 0x2c] - 4);
                      uVar18 = uVar18 + 1 & 0xff) {
                    uVar23 = uVar23 | (uint)(byte)UartPort[uVar20 * 0xb0 + uVar18 + 0x34] <<
                                      ((uVar18 & 0x1f) << 3);
                  }
                  iVar8 = uVar7 * 0x38 + uVar20 * 0x1c0;
                  *(uint *)(TypeData + iVar8 + 0x28) = uVar23;
                  iVar5 = (uVar20 * 0xb + 1) * 0x10;
                  puVar11 = UartPort + iVar5;
                  if ((int)(char)TypeData[iVar8 + 0xe] == ((byte)UartPort[iVar5 + 7] & 7)) {
                    puVar10 = &Uart1Base + uVar20 * 0x2c;
                    if ((*(uint *)(UartPort + uVar20 * 0xb0) & 0x800) == 0) {
                      uVar18 = *(uint *)(UartPort + uVar20 * 0xb0) | 0x800;
                      goto LAB_00011d4c;
                    }
                  }
                  goto LAB_00011d54;
                }
                if (bVar4 == 0x80) {
                  if ((*(uint *)(UartPort + iVar21) & 0x2000) != 0) goto LAB_00011db8;
                  iVar5 = uVar7 * 0x38 + uVar20 * 0x1c0;
                  TypeData[iVar5 + 0xf] = UartPort[iVar21 + 0x30];
                  TypeData[iVar5 + 0x10] = UartPort[iVar21 + 0x31];
                  if ((char)TypeData[iVar5 + 0xf] < '\x01') {
                    puVar10 = &Uart1Base + uVar20 * 0x2c;
                  }
                  else {
                    iVar5 = uVar20 * 0xb0;
                    if (UartPort[iVar5 + 0x1a] != '\0') {
                      iVar21 = uVar7 * 0x38 + uVar20 * 0x1c0;
                      iVar8 = (uVar20 * 0xb + 1) * 0x10;
                      UartPort[iVar5 + 0x1a] = UartPort[iVar5 + 0x1a] + -1;
                      if ((((int)(char)TypeData[iVar21 + 0xe] == ((byte)UartPort[iVar8 + 7] & 7)) &&
                          (3 < (byte)UartPort[iVar5 + 0x2c])) &&
                         (uVar18 = *(uint *)(UartPort + iVar5),
                         *(uint *)(UartPort + iVar5) = uVar18 | 0x2000,
                         (uVar18 & 0x2103 | 0x2000) == 0x2103)) {
                        snprintf(TypeData + iVar21,0xc,"%s",iVar5 + 0x1a88c);
                        TypeData[iVar21 + 0xc] = UartPort[iVar5 + 0x1d];
                        TypeData[iVar21 + 0xd] = 0x7a;
                        iVar8 = (int)(char)TypeData[iVar21 + 0xc];
                        TypeData[iVar21 + 0x13] = UartPort[iVar5 + 0x1b];
                        bVar25 = iVar8 == 0x21;
                        TypeData[iVar21 + 0x11] = UartPort[iVar5 + 0x32];
                        if (bVar25) {
                          iVar8 = 0x44c;
                        }
                        TypeData[iVar21 + 0x12] = UartPort[iVar5 + 0x33];
                        if (bVar25) {
                          *(short *)(TypeData + iVar21 + 0x2c) = (short)iVar8;
                        }
                        Changed[uVar20 * 8 + uVar7] = 1;
                      }
                      else {
                        UartPort[iVar8 + 4] = 0xf;
                      }
                      goto LAB_00011f98;
                    }
                    puVar10 = &Uart1Base + uVar20 * 0x2c;
                  }
LAB_00011f90:
                  *(undefined1 *)(puVar10 + 200) = 0xf;
                }
              }
            }
            else {
LAB_00011db8:
              UartPort[iVar5 + 4] = 0xf;
            }
          }
        }
LAB_00011f98:
        if (UartPort[uVar20 * 0xb0 + 0x1d] == UartPortDefault[0x1d]) {
          uVar12 = 0xf;
          puVar10 = &Uart1Base + uVar20 * 0x2c;
          goto LAB_00011ff0;
        }
        break;
      default:
        puVar10 = &Uart1Base + uVar20 * 0x2c;
        uVar12 = 6;
        goto LAB_00011ff0;
      case 0xe:
      case 0xf:
        puVar10 = &Uart1Base + uVar20 * 0x2c;
        uVar12 = 0x12;
LAB_00011ff0:
        *(undefined1 *)(puVar10 + 200) = uVar12;
      }
      UartPort[uVar20 * 0xb0 + 0x19] = local_31[0] ^ UartPort[uVar20 * 0xb0 + 0x19];
      break;
    case 5:
      iVar5 = UartPortReceive(uVar20,local_31);
      if (iVar5 != 0) {
        iVar5 = uVar20 * 0xb0;
        bVar4 = UartPort[iVar5 + 0x2d];
        if (bVar4 < 3) {
          UartPort[iVar5 + (uint)bVar4 + 0x30] = local_31[0];
          UartPort[iVar5 + 0x2d] = bVar4 + 1;
        }
        iVar5 = uVar20 * 0xb0;
        if (2 < (byte)UartPort[iVar5 + 0x2d]) {
          bVar4 = UartPort[iVar5 + 0x31];
          bVar15 = ~UartPort[iVar5 + 0x30] ^ bVar4;
          UartPort[iVar5 + 0x19] = bVar15;
          if ((((UartPort[iVar5 + 0x32] == bVar15) && (UartPort[iVar5 + 0x30] == 0x40)) &&
              (bVar4 != 0)) && (bVar4 < 0x66)) {
            *(uint *)(UartPort + iVar5) = *(uint *)(UartPort + iVar5) | 1;
            UartPort[uVar20 * 0xb0 + 0x14] = 6;
            UartPort[iVar5 + 0x1d] = bVar4;
          }
          else {
            iVar5 = uVar20 * 0xb0;
            UartPort[iVar5 + 0x2d] = UartPort[iVar5 + 0x2d] + -1;
            UartPort[iVar5 + 0x30] = UartPort[iVar5 + 0x31];
            UartPort[iVar5 + 0x31] = UartPort[iVar5 + 0x32];
          }
        }
      }
      sVar1 = *(short *)(UartPort + uVar20 * 0xb0 + 0xc);
      *(ushort *)(UartPort + uVar20 * 0xb0 + 0xc) = sVar1 + 1U;
      if (1999 < (ushort)(sVar1 + 1U)) {
        *(undefined4 *)(UartPort + uVar20 * 0xb0 + 4) = 0x1c200;
        UartPortSetup(uVar20,0x1c200);
        uVar3 = _DAT_00019984;
        uVar2 = ram0x00019980;
        uVar24 = s_TERMINAL_00019978._4_4_;
        iVar5 = uVar20 * 0x1c0;
        *(undefined4 *)(TypeData + iVar5) = s_TERMINAL_00019978._0_4_;
        *(undefined4 *)(TypeData + iVar5 + 4) = uVar24;
        *(undefined4 *)(TypeData + iVar5 + 8) = uVar2;
        *(undefined4 *)(TypeData + iVar5 + 0xc) = uVar3;
        uVar3 = _DAT_00019994;
        uVar2 = _DAT_00019990;
        uVar24 = _DAT_0001998c;
        *(undefined4 *)(TypeData + iVar5 + 0x10) = _DAT_00019988;
        *(undefined4 *)(TypeData + iVar5 + 0x14) = uVar24;
        *(undefined4 *)(TypeData + iVar5 + 0x18) = uVar2;
        *(undefined4 *)(TypeData + iVar5 + 0x1c) = uVar3;
        uVar3 = _DAT_000199a4;
        uVar2 = _DAT_000199a0;
        uVar24 = _DAT_0001999c;
        *(undefined4 *)(TypeData + iVar5 + 0x20) = _DAT_00019998;
        *(undefined4 *)(TypeData + iVar5 + 0x24) = uVar24;
        *(undefined4 *)(TypeData + iVar5 + 0x28) = uVar2;
        *(undefined4 *)(TypeData + iVar5 + 0x2c) = uVar3;
        uVar24 = _DAT_000199ac;
        *(undefined4 *)(TypeData + iVar5 + 0x30) = _DAT_000199a8;
        *(undefined4 *)(TypeData + iVar5 + 0x34) = uVar24;
        iVar5 = pUart + uVar20;
        UartPort[uVar20 * 0xb0 + 0x14] = 0x10;
        Changed[uVar20 * 8] = 1;
        pbVar13 = (byte *)(iVar5 + 0xa670);
        *pbVar13 = *pbVar13 | 1;
      }
      break;
    case 10:
      iVar8 = uVar20 * 0xb0;
      iVar5 = (uVar20 * 0xb + 1) * 0x10;
      switch(uVar20) {
      case 0:
        uVar18 = 0;
        bVar9 = 0xff;
        do {
          while( true ) {
            iVar21 = Uart1Read(&local_32);
            if (iVar21 == 0) goto LAB_000123e4;
            uVar7 = (uint)Uart1RecMesIn;
            if (uVar7 != 0) break;
            if (((local_32 & 0xc0) == 0xc0) &&
               (uVar7 = (1 << (local_32 >> 3 & 7)) + 2, Uart1RecMesLng = (byte)uVar7,
               (uVar7 & 0xff) < 0x41)) {
              Uart1RecMesIn = 1;
              Uart1RecMes[0] = local_32;
            }
          }
          uVar23 = (uint)Uart1RecMesLng;
          Uart1RecMes[uVar7] = local_32;
          bVar4 = Uart1RecMes[0];
          Uart1RecMesIn = (byte)(uVar7 + 1);
        } while ((uVar7 + 1 & 0xff) < uVar23);
        UartPort[iVar5 + 7] = Uart1RecMes[0];
        bVar4 = bVar4 ^ 0xff;
        for (; (int)uVar18 < (int)(Uart1RecMesLng - 2); uVar18 = uVar18 + 1 & 0xff) {
          bVar9 = Uart1RecMes[uVar18 + 1];
          local_52[uVar18] = bVar9;
          bVar4 = bVar9 ^ bVar4;
        }
        bVar9 = Uart1RecMes[uVar18 + 1] ^ bVar4;
        UartPort[iVar8 + 0x19] = Uart1RecMes[uVar18 + 1];
        Uart1RecMesIn = 0;
        goto LAB_000123e4;
      case 1:
        uVar18 = 0;
        bVar9 = 0xff;
        do {
          while( true ) {
            iVar21 = Uart2Read(&local_32);
            if (iVar21 == 0) goto LAB_000123e4;
            uVar7 = (uint)Uart2RecMesIn;
            if (uVar7 != 0) break;
            if (((local_32 & 0xc0) == 0xc0) &&
               (uVar7 = (1 << (local_32 >> 3 & 7)) + 2, Uart2RecMesLng = (byte)uVar7,
               (uVar7 & 0xff) < 0x41)) {
              Uart2RecMesIn = 1;
              Uart2RecMes[0] = local_32;
            }
          }
          uVar23 = (uint)Uart2RecMesLng;
          Uart2RecMes[uVar7] = local_32;
          bVar4 = Uart2RecMes[0];
          Uart2RecMesIn = (byte)(uVar7 + 1);
        } while ((uVar7 + 1 & 0xff) < uVar23);
        UartPort[iVar5 + 7] = Uart2RecMes[0];
        bVar4 = bVar4 ^ 0xff;
        for (; (int)uVar18 < (int)(Uart2RecMesLng - 2); uVar18 = uVar18 + 1 & 0xff) {
          bVar9 = Uart2RecMes[uVar18 + 1];
          local_52[uVar18] = bVar9;
          bVar4 = bVar9 ^ bVar4;
        }
        bVar9 = Uart2RecMes[uVar18 + 1];
        UartPort[iVar8 + 0x19] = bVar9;
        Uart2RecMesIn = 0;
        break;
      case 2:
        uVar18 = 0;
        bVar9 = 0xff;
        do {
          while( true ) {
            iVar21 = Uart3Read(&local_32);
            if (iVar21 == 0) goto LAB_000123e4;
            uVar7 = (uint)Uart3RecMesIn;
            if (uVar7 != 0) break;
            if (((local_32 & 0xc0) == 0xc0) &&
               (uVar7 = (1 << (local_32 >> 3 & 7)) + 2, Uart3RecMesLng = (byte)uVar7,
               (uVar7 & 0xff) < 0x41)) {
              Uart3RecMesIn = 1;
              Uart3RecMes[0] = local_32;
            }
          }
          uVar23 = (uint)Uart3RecMesLng;
          Uart3RecMes[uVar7] = local_32;
          bVar4 = Uart3RecMes[0];
          Uart3RecMesIn = (byte)(uVar7 + 1);
        } while ((uVar7 + 1 & 0xff) < uVar23);
        UartPort[iVar5 + 7] = Uart3RecMes[0];
        bVar4 = bVar4 ^ 0xff;
        for (; (int)uVar18 < (int)(Uart3RecMesLng - 2); uVar18 = uVar18 + 1 & 0xff) {
          bVar9 = Uart3RecMes[uVar18 + 1];
          local_52[uVar18] = bVar9;
          bVar4 = bVar9 ^ bVar4;
        }
        bVar9 = Uart3RecMes[uVar18 + 1];
        UartPort[iVar8 + 0x19] = bVar9;
        Uart3RecMesIn = 0;
        break;
      case 3:
        uVar18 = 0;
        bVar9 = 0xff;
        do {
          while( true ) {
            iVar21 = Uart4Read(&local_32);
            if (iVar21 == 0) goto LAB_000123e4;
            uVar7 = (uint)Uart4RecMesIn;
            if (uVar7 != 0) break;
            if (((local_32 & 0xc0) == 0xc0) &&
               (uVar7 = (1 << (local_32 >> 3 & 7)) + 2, Uart4RecMesLng = (byte)uVar7,
               (uVar7 & 0xff) < 0x41)) {
              Uart4RecMesIn = 1;
              Uart4RecMes[0] = local_32;
            }
          }
          uVar23 = (uint)Uart4RecMesLng;
          Uart4RecMes[uVar7] = local_32;
          bVar4 = Uart4RecMes[0];
          Uart4RecMesIn = (byte)(uVar7 + 1);
        } while ((uVar7 + 1 & 0xff) < uVar23);
        UartPort[iVar5 + 7] = Uart4RecMes[0];
        bVar4 = bVar4 ^ 0xff;
        for (; (int)uVar18 < (int)(Uart4RecMesLng - 2); uVar18 = uVar18 + 1 & 0xff) {
          bVar9 = Uart4RecMes[uVar18 + 1];
          local_52[uVar18] = bVar9;
          bVar4 = bVar9 ^ bVar4;
        }
        bVar9 = Uart4RecMes[uVar18 + 1];
        UartPort[iVar8 + 0x19] = bVar9;
        Uart4RecMesIn = 0;
        break;
      default:
        uVar18 = 0;
        goto LAB_000123e4;
      }
      bVar9 = bVar9 ^ bVar4;
LAB_000123e4:
      UartPort[uVar20 * 0xb0 + 0x2c] = (char)uVar18;
      if (uVar18 != 0) {
        if (((UartPort[uVar20 * 0xb0 + 0x1d] == '\x1d') &&
            ((UartPort[uVar20 * 0xb0 + 0x17] & 7) == 4)) || (bVar9 == 0)) {
          iVar5 = (uVar20 * 0xb + 1) * 0x10;
          if (UartPort[iVar5 + 2] == '\0') {
            UartPort[iVar5 + 2] = 1;
          }
          pbVar13 = (byte *)(pUart + uVar20 + 0xa670);
          bVar4 = *pbVar13;
          bVar9 = bVar4 & 1;
          if ((bVar4 & 1) == 0) {
            iVar5 = (uVar20 * 0xb + 1) * 0x10;
            if (UartPort[uVar20 * 0xb0 + 0x1c] != (UartPort[iVar5 + 7] & 7)) {
              UartPort[iVar5 + 3] = 1;
              goto LAB_000125c0;
            }
            if ((bVar4 & 8) == 0) {
              *pbVar13 = bVar4 | 8;
            }
            iVar5 = (uVar20 + 0x5334) * 2;
            memcpy((void *)(pUart + 0x1060 +
                           ((uint)*(ushort *)(pUart + iVar5) + uVar20 * 300) * 0x20),local_52,0x20);
            iVar8 = (uVar20 + 0x5330) * 2;
            *(undefined2 *)(pUart + iVar8) = *(undefined2 *)(pUart + iVar5);
            *(undefined2 *)(pUart + (uVar20 * 300 + (uint)*(ushort *)(pUart + iVar8) + 0x380) * 2) =
                 0;
            uVar17 = *(short *)(pUart + iVar5) + 1;
            *(ushort *)(pUart + iVar5) = uVar17;
            if (299 < uVar17) {
              *(undefined2 *)(pUart + iVar5) = 0;
            }
            if (UartPort[uVar20 * 0xb0 + 0x1f] != '\0') {
              UartPort[uVar20 * 0xb0 + 0x1f] = UartPort[uVar20 * 0xb0 + 0x1f] + -1;
            }
            UartPort[uVar20 * 0xb0 + 0x1e] = 1;
          }
          bVar9 = 0;
        }
        else {
          cVar14 = UartPort[uVar20 * 0xb0 + 0x1f];
          UartPort[uVar20 * 0xb0 + 0x1f] = cVar14 + 1U;
          if (5 < (byte)(cVar14 + 1U)) {
            UartPort[uVar20 * 0xb0 + 0x14] = 0x11;
          }
        }
      }
LAB_000125c0:
      iVar5 = (uVar20 * 0xb + 1) * 0x10;
      if (UartPort[iVar5 + 3] != '\0') {
        iVar8 = uVar20 * 0xb0;
        if ((byte)UartPort[iVar8 + 0x2e] <= (byte)UartPort[iVar8 + 0x2f]) {
          UartPort[iVar8 + 0x70] = 0x43;
          bVar4 = UartPort[iVar8 + 0x70];
          bVar15 = UartPort[iVar8 + 0x1c];
          UartPort[iVar8 + 0x2e] = 3;
          UartPort[iVar5 + 3] = 0;
          UartPort[iVar8 + 0x72] = bVar15 ^ ~bVar4;
          UartPort[iVar5 + 7] = bVar15;
          UartPort[iVar8 + 0x71] = bVar15;
          UartPort[iVar8 + 0x2f] = 0;
        }
        pbVar13 = (byte *)(pUart + uVar20 + 0xa670);
        *pbVar13 = *pbVar13 & 0xf7;
      }
      iVar5 = uVar20 * 0xb0;
      sVar1 = *(short *)(UartPort + iVar5 + 0xe);
      *(ushort *)(UartPort + iVar5 + 0xe) = sVar1 + 1U;
      if ((99 < (ushort)(sVar1 + 1U)) &&
         (iVar8 = uVar20 * 0xb0, (byte)UartPort[iVar8 + 0x2e] <= (byte)UartPort[iVar8 + 0x2f])) {
        *(undefined2 *)(UartPort + iVar5 + 0xe) = 0;
        if (UartPort[iVar8 + 0x1e] == '\0') {
          cVar14 = UartPort[iVar8 + 0x1f];
          UartPort[iVar8 + 0x1f] = cVar14 + 1U;
          if ((byte)(cVar14 + 1U) < 6) {
            UartPort[iVar8 + 0x1e] = 1;
          }
          else {
            UartPort[uVar20 * 0xb0 + 0x14] = 0x11;
          }
        }
        iVar5 = uVar20 * 0xb0;
        if (UartPort[iVar5 + 0x1e] != '\0') {
          UartPort[iVar5 + 0x2e] = 1;
          UartPort[iVar5 + 0x70] = 2;
          UartPort[iVar5 + 0x2f] = 0;
          UartPort[iVar5 + 0x1e] = 0;
        }
      }
      if ((*(char *)((int)&WriteRequest + uVar20) != '\0') &&
         ((byte)UartPort[uVar20 * 0xb0 + 0x2e] <= (byte)UartPort[uVar20 * 0xb0 + 0x2f])) {
        local_31[0] = 0;
        uVar18 = 1;
        do {
          if ((int)*(char *)(pUart + uVar20 + 0xa6f4) <= (int)uVar18) break;
          local_31[0] = local_31[0] + 1;
          uVar18 = 1 << (uint)(local_31[0] & 7) & 0xff;
        } while (uVar18 < 0x20);
        bVar15 = (local_31[0] & 7) * '\b' + 0x44;
        bVar4 = ~bVar15;
        UartPort[uVar20 * 0xb0 + 0x70] = bVar15;
        puVar11 = UartPort + uVar20 * 0xb0;
        for (uVar7 = 0; (uVar7 & 0xff) < uVar18; uVar7 = uVar7 + 1) {
          if ((int)uVar7 < (int)*(char *)(pUart + uVar20 + 0xa6f4)) {
            uVar12 = *(undefined1 *)(pUart + uVar20 * 0x20 + uVar7 + 0xa674);
          }
          else {
            uVar12 = 0;
          }
          puVar11[0x71] = uVar12;
          bVar4 = bVar4 ^ puVar11[0x71];
          puVar11 = puVar11 + 1;
        }
        iVar5 = uVar20 * 0xb0;
        iVar8 = pUart + uVar20;
        UartPort[iVar5 + uVar18 + 0x71] = bVar4;
        UartPort[iVar5 + 0x2e] = (char)uVar18 + '\x02';
        UartPort[iVar5 + 0x2f] = 0;
        pbVar13 = (byte *)(iVar8 + 0xa670);
        *(undefined1 *)((int)&WriteRequest + uVar20) = 0;
        *pbVar13 = *pbVar13 & 0xef;
      }
      iVar5 = (uVar20 * 300 + (uint)*(ushort *)(pUart + (uVar20 + 0x5330) * 2) + 0x380) * 2;
      *(short *)(pUart + iVar5) = *(short *)(pUart + iVar5) + 1;
      break;
    case 0xc:
      iVar5 = uVar20 * 0xb0;
      sVar1 = *(short *)(UartPort + iVar5 + 0xc);
      *(ushort *)(UartPort + iVar5 + 0xc) = sVar1 + 1U;
      if (9 < (ushort)(sVar1 + 1U)) {
        pbVar13 = (byte *)(pUart + uVar20 + 0xa670);
        *pbVar13 = *pbVar13 | 1;
        UartPortSend(uVar20,4);
        UartPort[uVar20 * 0xb0 + 0x14] = 0xd;
        *(undefined2 *)(UartPort + iVar5 + 0xc) = 0;
      }
      break;
    case 0xd:
      iVar5 = (uVar20 * 0x16 + 1) * 8;
      sVar1 = *(short *)(UartPort + iVar5 + 4);
      *(ushort *)(UartPort + iVar5 + 4) = sVar1 + 1U;
      if (9 < (ushort)(sVar1 + 1U)) {
        iVar8 = uVar20 * 0xb0;
        uVar24 = *(undefined4 *)(UartPort + iVar5);
        UartPort[iVar8 + 0x1c] = 0;
        UartPort[iVar8 + 0x1e] = 1;
        *(undefined4 *)(UartPort + iVar8 + 4) = uVar24;
        UartPort[iVar8 + 0x1f] = 0;
        UartPortSetup(uVar20,uVar24);
        UartPort[uVar20 * 0xb0 + 0x14] = 10;
        *(undefined2 *)(UartPort + iVar5 + 6) = 100;
      }
      break;
    case 0x10:
    case 0x12:
      break;
    case 0x11:
      uVar12 = 0x12;
      puVar10 = &Uart1Base + uVar20 * 0x2c;
LAB_0001132c:
      *(undefined1 *)(puVar10 + 200) = uVar12;
      break;
    case 0x13:
      UartPortDisable(uVar20);
      memcpy(UartPort + uVar20 * 0xb0,UartPortDefault,0xb0);
      puVar19 = TypeData + uVar20 * 0x1c0;
      cVar14 = '\0';
      puVar11 = Changed + uVar20 * 8;
      do {
        cVar14 = cVar14 + '\x01';
        *puVar19 = 0;
        puVar19[0xc] = 0;
        *puVar11 = 0;
        puVar19 = puVar19 + 0x38;
        puVar11 = puVar11 + 1;
      } while (cVar14 != '\b');
      *(undefined1 *)(pUart + uVar20 + 0xa670) = 0;
      UartPort[uVar20 * 0xb0 + 0x14] = 0;
    }
    iVar5 = uVar20 * 0xb0;
    if (((uint)(byte)UartPort[iVar5 + 0x2f] < (uint)(byte)UartPort[iVar5 + 0x2e]) &&
       (iVar8 = UartPortSend(uVar20,UartPort[iVar5 + (uint)(byte)UartPort[iVar5 + 0x2f] + 0x70]),
       iVar8 != 0)) {
      UartPort[iVar5 + 0x2f] = UartPort[iVar5 + 0x2f] + '\x01';
    }
LAB_00012bb0:
    cVar16 = cVar16 + -1;
    uVar20 = uVar20 + 1 & 0xff;
    if (cVar16 == '\0') {
      return 1;
    }
  } while( true );
}



/* ---------------------------------------------------------------- */
/* Uart4Exit @ 00012bd8  (24 bytes) */

void Uart4Exit(void)

{
  lego_pru_uart_exit(0);
  return;
}



/* ---------------------------------------------------------------- */
/* Uart3Exit @ 00012bf0  (24 bytes) */

void Uart3Exit(void)

{
  lego_pru_uart_exit(1);
  return;
}



/* ---------------------------------------------------------------- */
/* Uart2Exit @ 00012c08  (84 bytes) */

void Uart2Exit(void)

{
  *(undefined4 *)(Uart2Base + 4) = 0;
  if (Uart2Base == 0) {
    return;
  }
  if (IntSuccess._1_1_ != '\0') {
    free_irq(UartIntr._4_4_,Uart2Name);
  }
  davinci_iounmap(Uart2Base);
  return;
}



/* ---------------------------------------------------------------- */
/* Uart1Exit @ 00012c68  (80 bytes) */

void Uart1Exit(void)

{
  hrtimer_cancel(Uart1ReceiveTimer);
  if (Uart1Base == 0) {
    return;
  }
  if ((char)IntSuccess != '\0') {
    free_irq(UartIntr._0_4_,Uart1Name);
  }
  davinci_iounmap(Uart1Base);
  return;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 00012cc0  (304 bytes) */

void cleanup_module(void)

{
  uint uVar1;
  int extraout_r1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  byte in_Q;
  uint in_cpsr;
  
  misc_deregister(Device2);
  hrtimer_cancel(Device1Timer);
  Uart4Exit();
  Uart3Exit();
  Uart2Exit();
  Uart1Exit();
  uVar3 = 0;
  iVar4 = 0;
  do {
    memcpy(UartPort + iVar4,UartPortDefault,0xb0);
    uVar1 = uVar3 & 0xff;
    uVar3 = uVar3 + 1;
    UartPortDisable(uVar1);
    iVar4 = iVar4 + 0xb0;
  } while (uVar3 != 4);
  UartPortEnable(0);
  uVar3 = (uint)pUart;
  pUart = UartDefault;
  uVar1 = uVar3;
  iVar4 = extraout_r1;
  while( true ) {
    iVar5 = (uVar1 >> 0xc) - 0xc0000;
    uVar2 = uVar3 + 0xb000;
    if (uVar1 == uVar2) break;
    iVar4 = (uint)(byte)(((int)(uVar1 - uVar2) < 0) << 4 | (uVar2 <= uVar1) << 2 |
                         SBORROW4(uVar1,uVar2) << 1 | in_Q) << 0x1b;
    *(uint *)(mem_map + iVar5 * 0x20) = *(uint *)(mem_map + iVar5 * 0x20) & 0xfffffbff;
    in_Q = (in_cpsr >> 0x1b & 1) != 0;
    uVar1 = uVar1 + 0x1000;
    in_cpsr = in_cpsr & 0xffffff00;
  }
  kfree(kmalloc_ptr,iVar4);
  misc_deregister(Device1);
  if (Base._0_4_ != 0) {
    davinci_iounmap();
  }
  if (Base._4_4_ != 0) {
    davinci_iounmap();
  }
  if (Base._8_4_ != 0) {
    davinci_iounmap();
  }
  if (Base._12_4_ != 0) {
    davinci_iounmap();
  }
  lego_pru_suart_exit();
  davinci_iounmap(GpioBase);
  return;
}



/* ---------------------------------------------------------------- */
/* InitGpio @ 00012e10  (348 bytes) */

void InitGpio(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *__s2;
  int *piVar4;
  int iVar5;
  
  memcpy(InputUartPin,*(void **)(pInputUartPin + Hw * 4),0xf0);
  iVar2 = memcmp(InputUartPin,*(void **)(pInputUartPin + Hw * 4),0xf0);
  if (iVar2 != 0) {
    printk("%s InputUartPin tabel broken!\n","uart_module");
  }
  iVar2 = 0;
  do {
    iVar5 = 0;
    piVar4 = (int *)(InputUartPin + iVar2 * 0x3c + 8);
    do {
      iVar1 = GpioBase;
      uVar3 = piVar4[-2];
      iVar5 = iVar5 + 1;
      if (-1 < (int)uVar3) {
        *piVar4 = 1 << (uVar3 & 0x1f);
        piVar4[-1] = iVar1 + ((int)uVar3 >> 5) * 0x28 + 0x10;
        SetGpio();
      }
      piVar4 = piVar4 + 3;
    } while (iVar5 != 5);
    iVar2 = iVar2 + 1;
  } while (iVar2 != 4);
  __s2 = *(undefined4 **)(pTestPin + Hw * 4);
  TestPin._0_4_ = *__s2;
  TestPin._4_4_ = __s2[1];
  TestPin._8_4_ = __s2[2];
  iVar2 = memcmp(TestPin,__s2,0xc);
  if (iVar2 != 0) {
    printk("%s TestPin tabel broken!\n","uart_module");
  }
  if ((int)TestPin._0_4_ < 0) {
    return;
  }
  TestPin._8_4_ = 1 << ((byte)TestPin[0] & 0x1f);
  TestPin._4_4_ = GpioBase + ((int)TestPin._0_4_ >> 5) * 0x28 + 0x10;
  SetGpio();
  return;
}



/* ---------------------------------------------------------------- */
/* init_module @ 00012f88  (888 bytes) */

undefined4 init_module(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  Hw = (uint)*HwId * 10 + (uint)HwId[1] + -0x210;
  if (Hw < 2) {
    Hw = 2;
  }
  if (4 < Hw) {
    Hw = 4;
  }
  __request_region(&iomem_resource,0x1e26000,0xd8,"uart_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase != 0) {
    InitGpio();
    lego_pru_suart_init();
    iVar1 = misc_register(Device1);
    if (iVar1 == 0) {
      kmalloc_ptr = __get_free_pages(0x40d0,4);
      if (kmalloc_ptr != 0) {
        pUart = kmalloc_ptr + 0xfffU & 0xfffff000;
        for (uVar3 = pUart; uVar3 != pUart + 0xb000; uVar3 = uVar3 + 0x1000) {
          iVar1 = (uVar3 >> 0xc) - 0xc0000;
          *(uint *)(mem_map + iVar1 * 0x20) = *(uint *)(mem_map + iVar1 * 0x20) | 0x400;
        }
        __memzero(pUart,0xa6f8);
        Uart1Base = 0;
        IntSuccess._0_1_ = 0;
        if (UartBaseAddr._0_4_ != 0) {
          snprintf(Uart1Name,0x14,"%s.port%d","lms_uart",1);
          __request_region(&iomem_resource,UartBaseAddr._0_4_,0x38,"uart_module",0);
          Uart1Base = davinci_ioremap(UartBaseAddr._0_4_,0x38,0);
          Base._0_4_ = Uart1Base;
          if (Uart1Base != 0) {
            Uart1ReceiveTime._0_4_ = 500000;
            Uart1ReceiveTime._4_4_ = 0;
            hrtimer_init(Uart1ReceiveTimer,1,1);
            Uart1ReceiveTimer._32_4_ = Uart1ReceiveInterruptFake;
            hrtimer_start(Uart1ReceiveTimer,Uart1ReceiveInterruptFake,(undefined4)Uart1ReceiveTime,
                          Uart1ReceiveTime._4_4_,1);
            iVar1 = request_threaded_irq(UartIntr._0_4_,0x10000,0,0x80,Uart1Name,Uart1Name);
            if (-1 < iVar1) {
              IntSuccess._0_1_ = 1;
            }
          }
        }
        Uart2Base = 0;
        IntSuccess._1_1_ = 0;
        if (UartBaseAddr._4_4_ != 0) {
          snprintf(Uart2Name,0x14,"%s.port%d","lms_uart",2);
          __request_region(&iomem_resource,UartBaseAddr._4_4_,0x38,"uart_module",0);
          Uart2Base = davinci_ioremap(UartBaseAddr._4_4_,0x38,0);
          Base._4_4_ = Uart2Base;
          if (Uart2Base != 0) {
            iVar1 = request_threaded_irq(UartIntr._4_4_,Uart2Interrupt,0,0x80,Uart2Name,Uart2Name);
            if (iVar1 < 0) {
              printk("  %s request interrupt failed for UART2\n","lms_uart");
            }
            else {
              IntSuccess._1_1_ = 1;
            }
          }
        }
        lego_pru_uart_init(1);
        lego_pru_uart_init(0);
        uVar3 = 0;
        iVar1 = 0;
        do {
          memcpy(UartPort + iVar1,UartPortDefault,0xb0);
          uVar2 = uVar3 & 0xff;
          *(undefined1 *)((int)&UartConfigured + uVar3) = 0;
          uVar3 = uVar3 + 1;
          UartPortDisable(uVar2);
          iVar1 = iVar1 + 0xb0;
        } while (uVar3 != 4);
        Device1Time._0_4_ = 1000000;
        Device1Time._4_4_ = 0;
        hrtimer_init(Device1Timer,1,1);
        Device1Timer._32_4_ = Device1TimerInterrupt1;
        hrtimer_start(Device1Timer,1,(undefined4)Device1Time,Device1Time._4_4_,1);
      }
    }
    else {
      printk("  %s device register failed\n","lms_uart");
    }
    iVar1 = misc_register(Device2);
    if (iVar1 != 0) {
      printk("  %s device register failed\n","lms_tst_uart");
    }
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_suart_get_mctrl @ 00013374  (20 bytes) */

undefined4 pru_suart_get_mctrl(void)

{
  return 0xfffffdf4;
}



/* ---------------------------------------------------------------- */
/* pru_suart_set_mctrl @ 0001338c  (16 bytes) */

void pru_suart_set_mctrl(void)

{
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_verify_port @ 0001339c  (152 bytes) */

uint pru_suart_verify_port(int param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = *(int *)(param_1 + 0x7c);
  iVar3 = *param_2;
  param_1 = param_1 + iVar1 * -0x90;
  iVar4 = param_1 + iVar1 * 0x90;
  uVar2 = (uint)(iVar3 != 0 && iVar3 != 0x5b);
  if (iVar3 != 0 && iVar3 != 0x5b) {
    uVar2 = 0xffffffea;
  }
  if (*(int *)(param_1 + (iVar1 * 9 + 1) * 0x10) != param_2[3]) {
    uVar2 = 0xffffffea;
  }
  if (*(char *)((int)param_2 + 0x22) != '\x02') {
    uVar2 = 0xffffffea;
  }
  if (param_2[7] != *(uint *)(iVar4 + 0x18) >> 4) {
    uVar2 = 0xffffffea;
  }
  if (param_2[0xb] != *(int *)(iVar4 + 0x80)) {
    uVar2 = 0xffffffea;
  }
  if (*(int *)(param_1 + iVar1 * 0x90) != param_2[2]) {
    uVar2 = 0xffffffea;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* lego_pru_uart_get_break_state @ 00013434  (48 bytes) */

bool lego_pru_uart_get_break_state(int param_1)

{
  bool bVar1;
  
  bVar1 = *(int *)(soft_uart + (param_1 + 0x66) * 4) != 0;
  if (bVar1) {
    *(undefined4 *)(soft_uart + (param_1 + 0x66) * 4) = 0;
  }
  return bVar1;
}



/* ---------------------------------------------------------------- */
/* lego_pru_read_bytes @ 00013468  (240 bytes) */

uint lego_pru_read_bytes(int param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = soft_uart;
  iVar3 = param_1 * 0xc + soft_uart;
  uVar4 = *(int *)(iVar3 + 0x1a4) - *(int *)(iVar3 + 0x1a8) & 0x3ff;
  while (*(char *)(soft_uart + param_1 + 0x11e4) != '\0' && uVar4 != 0) {
    iVar3 = param_1 * 0xc + iVar1;
    if (*(char *)(*(int *)(iVar3 + 0x1a0) + *(int *)(iVar3 + 0x1a8)) == '@') {
      *(undefined1 *)(soft_uart + param_1 + 0x11e4) = 0;
    }
    else {
      *(uint *)(iVar3 + 0x1a8) = *(int *)(iVar3 + 0x1a8) + 1U & 0x3ff;
      uVar4 = uVar4 - 1;
    }
  }
  iVar3 = 0;
  if ((int)uVar4 <= (int)param_3) {
    param_3 = uVar4;
  }
  for (; iVar3 < (int)param_3; iVar3 = iVar3 + 1) {
    iVar2 = param_1 * 0xc + iVar1;
    *(undefined1 *)(param_2 + iVar3) =
         *(undefined1 *)(*(int *)(iVar2 + 0x1a0) + *(int *)(iVar2 + 0x1a8));
    *(uint *)(iVar2 + 0x1a8) = *(int *)(iVar2 + 0x1a8) + 1U & 0x3ff;
  }
  return param_3;
}



/* ---------------------------------------------------------------- */
/* lego_pru_size_data_rx_buffer @ 0001355c  (52 bytes) */

uint lego_pru_size_data_rx_buffer(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0xc + soft_uart;
  return *(int *)(iVar1 + 0x1a4) - *(int *)(iVar1 + 0x1a8) & 0x3ff;
}



/* ---------------------------------------------------------------- */
/* omapl_pru_suart_exit @ 00013594  (36 bytes) */

void omapl_pru_suart_exit(void)

{
  platform_driver_unregister(&serial_omapl_pru_driver);
  davinci_iounmap(dma_vaddr_buff);
  return;
}



/* ---------------------------------------------------------------- */
/* lego_pru_suart_exit @ 000135c0  (20 bytes) */

void lego_pru_suart_exit(void)

{
  omapl_pru_suart_exit();
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_init @ 000135d4  (24 bytes) */

void pru_suart_init(void)

{
  platform_driver_register(&serial_omapl_pru_driver);
  return;
}



/* ---------------------------------------------------------------- */
/* lego_pru_suart_init @ 000135f0  (20 bytes) */

void lego_pru_suart_init(void)

{
  pru_suart_init();
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_enable_ms @ 00013604  (24 bytes) */

void pru_suart_enable_ms(void)

{
  printk("<3>suart_err: modem control timer not supported\n");
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_request_port @ 00013620  (432 bytes) */

undefined4 pru_suart_request_port(int param_1)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 local_34;
  undefined1 local_33;
  undefined2 local_32;
  undefined2 local_30;
  undefined1 local_2e;
  undefined1 local_2d;
  undefined1 local_2c;
  
  iVar4 = *(int *)(param_1 + 0x7c) * -0x90 + param_1;
  iVar3 = *(int *)(param_1 + 0x84);
  if (iVar4 == 0) {
    printk("<3>suart_err: soft_uart ptr failed\n");
    return 0xffffffed;
  }
  sVar1 = pru_softuart_open(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164);
  if (sVar1 != 0) {
    uVar2 = dev_driver_string(iVar3);
    printk("<3>%s %s: failed to open suart: %d\n",uVar2,*(undefined4 *)(iVar3 + 8),(int)sVar1);
    return 0xffffffed;
  }
  if (suart_timeout < 4) {
    printk("<3>suart_err: fifo timeout less than %d ms not supported\n",4);
    suart_timeout = 4;
  }
  else if (500 < suart_timeout) {
    printk("<3>suart_err: fifo timeout more than %d ms not supported\n",500);
    suart_timeout = 500;
  }
  __aeabi_idiv(suart_timeout * 0x1c200,1000);
  pru_set_fifo_timeout();
  sVar1 = *(short *)(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164);
  if (sVar1 == 1) {
    local_34 = 3;
  }
  else {
    if (sVar1 != 2) {
      if ((((sVar1 != 3) && (sVar1 != 4)) && (sVar1 != 5)) &&
         (((sVar1 != 6 && (sVar1 != 7)) && (sVar1 != 8)))) {
        return 0xfffffdf4;
      }
      local_33 = 0x10;
      local_34 = 0x10;
      goto LAB_00013774;
    }
    local_34 = 4;
  }
  local_33 = (undefined1)sVar1;
LAB_00013774:
  local_2c = 1;
  local_32 = 1;
  local_30 = 1;
  local_2e = 10;
  local_2d = 10;
  sVar1 = pru_softuart_setconfig(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164,&local_34);
  if (sVar1 != 0) {
    uVar2 = dev_driver_string(iVar3);
    printk("<3>%s %s: pru_softuart_setconfig: failed to set config: %X\n",uVar2,
           *(undefined4 *)(iVar3 + 8),0);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_suart_config_port @ 000137f0  (44 bytes) */

void pru_suart_config_port(int param_1,uint param_2)

{
  int iVar1;
  
  if ((param_2 & 1) == 0) {
    return;
  }
  iVar1 = pru_suart_request_port();
  if (iVar1 == 0) {
    *(undefined4 *)(param_1 + 0x70) = 0x5b;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_release_port @ 0001381c  (88 bytes) */

void pru_suart_release_port(int param_1)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 0x84);
  sVar1 = pru_softuart_close(*(int *)(param_1 + 0x7c) * -0x86 + param_1 + 0x164);
  if (sVar1 == 0) {
    return;
  }
  uVar2 = dev_driver_string(iVar3);
  printk("<3>%s %s: failed to close suart\n",uVar2,*(undefined4 *)(iVar3 + 8));
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_shutdown @ 00013878  (112 bytes) */

void pru_suart_shutdown(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x7c) * -0x90 + param_1;
  suart_intr_clrmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar1 + 0x164),1,2);
  suart_intr_clrmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar1 + 0x164),2,0xf002);
  if (param_2 == 0) {
    return;
  }
  free_irq(*(undefined4 *)(param_1 + 0x10),param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_startup @ 000138ec  (404 bytes) */

uint pru_suart_startup(int param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 0x7c) * -0x90 + param_1;
  suart_intr_clrmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164),1,2);
  suart_intr_clrmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164),2,0x7002);
  if ((param_2 == 0) ||
     (uVar2 = request_threaded_irq
                        (*(undefined4 *)(param_1 + 0x10),omapl_pru_suart_interrupt,0,
                         *(undefined4 *)(param_1 + 0x14),"suart_irq",param_1), uVar2 == 0)) {
    suart_intr_setmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164),2,0x200);
    suart_intr_setmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164),2,0x4002);
    suart_intr_setmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164),1,2);
    suart_intr_setmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164),2,0x8000);
    iVar3 = *(int *)(param_1 + 0x7c) * 10 + iVar4;
    if ((*(ushort *)(iVar3 + 0x166) & 1) != 0) {
      suart_pru_to_host_intr_enable(*(undefined2 *)(iVar3 + 0x164),1,1);
    }
    iVar3 = *(int *)(param_1 + 0x7c) * 10 + iVar4;
    uVar1 = *(ushort *)(iVar3 + 0x166);
    uVar2 = uVar1 & 2;
    if ((uVar1 & 2) != 0) {
      suart_pru_to_host_intr_enable(*(undefined2 *)(iVar3 + 0x164),2,1);
      pru_softuart_read(*(int *)(param_1 + 0x7c) * 10 + iVar4 + 0x164,
                        iVar4 + *(int *)(param_1 + 0x7c) * 0x10 + 0x184,0xf);
      uVar2 = 0;
    }
  }
  else {
    free_irq(*(undefined4 *)(param_1 + 0x10),param_1);
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* lego_pru_uart_init @ 00013a90  (80 bytes) */

void lego_pru_uart_init(int param_1)

{
  *(undefined4 *)(soft_uart + (param_1 + 0x474) * 4) = 1;
  pru_suart_config_port(soft_uart + param_1 * 0x90,1);
  pru_suart_startup(soft_uart + param_1 * 0x90,1);
  return;
}



/* ---------------------------------------------------------------- */
/* lego_pru_uart_activate @ 00013ae4  (168 bytes) */

undefined4 lego_pru_uart_activate(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = soft_uart;
  if (*(int *)(soft_uart + (param_1 + 0x474) * 4) == 0) {
    uVar2 = pru_suart_startup(param_1 * 0x90 + soft_uart,0);
    *(undefined4 *)(soft_uart + (param_1 + 0x474) * 4) = 1;
    *(undefined1 *)(soft_uart + param_1 + 0x11e4) = 1;
    *(undefined4 *)(soft_uart + (param_1 + 0x66) * 4) = 0;
    *(undefined1 *)(soft_uart + param_1 + 0x11f0) = 0;
    pru_softuart_clrRxFifo(soft_uart + 0x164);
    iVar1 = param_1 * 0xc + iVar1;
    *(undefined4 *)(iVar1 + 0x1a8) = 0;
    *(undefined4 *)(iVar1 + 0x1a4) = 0;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* pru_suart_break_ctl @ 00013b90  (180 bytes) */

void pru_suart_break_ctl(int param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  undefined1 auStack_98 [128];
  
  iVar2 = *(int *)(param_1 + 0x7c) * -0x90 + param_1;
  *(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 4) =
       *(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 4) + 1;
  if (param_2 == -1) {
    suart_intr_clrmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar2 + 0x164),2,0x2000);
  }
  else {
    suart_intr_setmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar2 + 0x164),2,0x2000);
  }
  puVar1 = (uint *)((uint)(auStack_98 + 0x80) & 0xffffe000);
  puVar1[1] = puVar1[1] - 1;
  if ((*puVar1 & 2) == 0) {
    return;
  }
  preempt_schedule();
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_tx_empty @ 00013c44  (60 bytes) */

uint pru_suart_tx_empty(int param_1)

{
  uint uVar1;
  
  uVar1 = pru_softuart_getTxStatus(*(int *)(param_1 + 0x7c) * -0x86 + param_1 + 0x164);
  return (uVar1 & 0xffff ^ 1) & 1;
}



/* ---------------------------------------------------------------- */
/* pru_suart_stop_tx @ 00013c80  (128 bytes) */

void pru_suart_stop_tx(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = *(int *)(param_1 + 0x7c);
  param_1 = iVar3 * -0x90 + param_1;
  uVar2 = 0;
  iVar4 = iVar3 * 10 + param_1 + 0x164;
  uVar1 = 1;
  while( true ) {
    if (9999 < uVar2) {
      uVar1 = 0;
    }
    uVar2 = uVar2 + 1;
    if (uVar1 == 0) break;
    uVar1 = pru_softuart_getTxStatus(iVar4);
    uVar1 = uVar1 & 1;
  }
  suart_intr_clrmask(*(undefined2 *)(iVar3 * 10 + param_1 + 0x164),1,2);
  pru_softuart_clrTxStatus(iVar4);
  return;
}



/* ---------------------------------------------------------------- */
/* omapl_pru_tx_chars @ 00013d04  (292 bytes) */

void omapl_pru_tx_chars(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  if ((*(ushort *)(param_2 * 10 + param_1 + 0x166) & 1) == 0) {
    return;
  }
  iVar3 = param_1 + param_2 * 0xc + 0x140;
  iVar2 = down_trylock(iVar3);
  if (iVar2 != 0) {
    return;
  }
  iVar2 = param_1 + param_2 * 0xc;
  if (*(int *)(iVar2 + 0x1bc) == *(int *)(iVar2 + 0x1c0)) {
    pru_suart_stop_tx(param_2 * 0x90 + param_1);
    up(iVar3);
    return;
  }
  for (uVar4 = 0; uVar4 <= *(uint *)(param_1 + 0x11e0); uVar4 = uVar4 + 1) {
    iVar2 = param_2 * 0xc + param_1;
    *(undefined1 *)(*(int *)(param_1 + param_2 * 0x10 + 0x178) + uVar4) =
         *(undefined1 *)(*(int *)(iVar2 + 0x1b8) + *(int *)(iVar2 + 0x1c0));
    iVar3 = param_2 * 0x90 + param_1;
    *(uint *)(iVar2 + 0x1c0) = *(int *)(iVar2 + 0x1c0) + 1U & 0x3ff;
    *(int *)(iVar3 + 0x44) = *(int *)(iVar3 + 0x44) + 1;
    if (*(int *)(iVar2 + 0x1bc) == *(int *)(iVar2 + 0x1c0)) break;
  }
  if (uVar4 == 0x10) {
    uVar4 = 0xf;
  }
  sVar1 = pru_softuart_write(param_2 * 10 + param_1 + 0x164,param_1 + (param_2 + 0x18) * 0x10,
                             uVar4 & 0xffff);
  if (sVar1 == 0) {
    return;
  }
  printk("<3>suart_err: failed to tx data\n");
  return;
}



/* ---------------------------------------------------------------- */
/* pru_suart_start_tx @ 00013e30  (72 bytes) */

void pru_suart_start_tx(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x7c) * -0x90 + param_1;
  suart_intr_setmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar1 + 0x164),1,2);
  omapl_pru_tx_chars(iVar1,*(undefined4 *)(param_1 + 0x7c));
  return;
}



/* ---------------------------------------------------------------- */
/* lego_pru_write_bytes @ 00013e78  (188 bytes) */

uint lego_pru_write_bytes(int param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = soft_uart;
  iVar2 = param_1 * 0xc + soft_uart;
  uVar4 = ~*(uint *)(iVar2 + 0x1bc) + *(int *)(iVar2 + 0x1c0) & 0x3ff;
  if ((int)param_3 < (int)uVar4) {
    uVar4 = param_3;
  }
  for (iVar2 = 0; iVar2 < (int)uVar4; iVar2 = iVar2 + 1) {
    iVar3 = param_1 * 0xc + iVar1;
    *(undefined1 *)(*(int *)(iVar3 + 0x1b8) + *(int *)(iVar3 + 0x1bc)) =
         *(undefined1 *)(param_2 + iVar2);
    *(uint *)(iVar3 + 0x1bc) = *(int *)(iVar3 + 0x1bc) + 1U & 0x3ff;
  }
  pru_suart_start_tx(param_1 * 0x90 + soft_uart);
  *(undefined1 *)(soft_uart + param_1 + 0x11f0) = 1;
  return uVar4;
}



/* ---------------------------------------------------------------- */
/* pru_suart_stop_rx @ 00013f38  (108 bytes) */

void pru_suart_stop_rx(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x7c) * -0x90 + param_1;
  pru_softuart_stopReceive(*(int *)(param_1 + 0x7c) * 10 + iVar1 + 0x164);
  suart_intr_clrmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar1 + 0x164),2,0x7002);
  pru_softuart_clrRxFifo(*(int *)(param_1 + 0x7c) * 10 + iVar1 + 0x164);
  pru_softuart_clrRxStatus(*(int *)(param_1 + 0x7c) * 10 + iVar1 + 0x164);
  return;
}



/* ---------------------------------------------------------------- */
/* lego_pru_uart_exit @ 00013fa8  (132 bytes) */

void lego_pru_uart_exit(int param_1)

{
  int iVar1;
  
  pru_suart_stop_tx(param_1 * 0x90 + soft_uart);
  do {
    iVar1 = pru_suart_tx_empty(soft_uart + param_1 * 0x90);
  } while (iVar1 == 0);
  pru_suart_stop_rx(soft_uart + param_1 * 0x90);
  do {
    iVar1 = pru_suart_tx_empty(soft_uart + param_1 * 0x90);
  } while (iVar1 == 0);
  pru_suart_shutdown(soft_uart + param_1 * 0x90,1);
  return;
}



/* ---------------------------------------------------------------- */
/* lego_pru_uart_deactivate @ 00014030  (140 bytes) */

void lego_pru_uart_deactivate(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (*(int *)(soft_uart + (param_1 + 0x474) * 4) == 0) {
    return;
  }
  pru_suart_stop_tx(param_1 * 0x90 + soft_uart);
  do {
    iVar2 = param_1 * 0x90;
    iVar1 = pru_suart_tx_empty(soft_uart + iVar2);
  } while (iVar1 == 0);
  pru_suart_stop_rx(soft_uart + iVar2);
  pru_suart_shutdown(soft_uart + iVar2,0);
  *(undefined4 *)(soft_uart + (param_1 + 0x474) * 4) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* omapl_pru_suart_interrupt @ 000140c0  (724 bytes) */

undefined4 omapl_pru_suart_interrupt(undefined4 param_1,int param_2)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined1 auStack_50 [4];
  uint local_4c;
  undefined1 local_48 [16];
  uint local_38;
  ushort local_32 [3];
  
  local_4c = *(int *)(param_2 + 0x7c) + 1U & 0xffff;
  iVar7 = *(int *)(param_2 + 0x7c) * -0x90 + param_2;
  *(int *)(((uint)auStack_50 & 0xffffe000) + 4) = *(int *)(((uint)auStack_50 & 0xffffe000) + 4) + 1;
  do {
    sVar1 = pru_softuart_get_isrstatus(local_4c,local_32);
    if (sVar1 != 0) {
      printk("<3>suart_err: suart%d: failed to get interrupt, ret: 0x%X txrx_flag 0x%X\n",
             *(undefined4 *)(param_2 + 0x7c));
      puVar5 = (uint *)((uint)auStack_50 & 0xffffe000);
      puVar5[1] = puVar5[1] - 1;
      if ((*puVar5 & 2) == 0) {
        return 0;
      }
      preempt_schedule();
      return 0;
    }
    if ((local_32[0] & 2) != 0) {
      pru_intr_clr_isrstatus(local_4c,2);
      iVar6 = *(int *)(param_2 + 0x7c);
      iVar8 = iVar6 * 0x90 + iVar7;
      uVar3 = *(uint *)(iVar8 + 0x28) & 1;
      if (uVar3 == 0) {
        local_38 = uVar3;
        if ((*(ushort *)(iVar7 + iVar6 * 10 + 0x166) & 2) == 0) goto LAB_00014304;
        iVar2 = iVar7 + iVar6 * 10 + 0x164;
        uVar3 = pru_softuart_getRxStatus(iVar2);
        pru_softuart_read_data(iVar2,local_48,0x10,&local_38);
        if ((uVar3 & 4) == 0) {
          iVar4 = iVar6 * 0xc + iVar7;
          uVar3 = ~*(uint *)(iVar4 + 0x1a4) + *(int *)(iVar4 + 0x1a8) & 0x3ff;
          if (uVar3 < local_38) {
            local_38 = uVar3;
            pru_suart_stop_rx(iVar8);
          }
          for (uVar3 = 0; uVar3 < local_38; uVar3 = uVar3 + 1) {
            iVar8 = iVar6 * 0xc + iVar7;
            *(undefined1 *)(*(int *)(iVar8 + 0x1a0) + *(int *)(iVar8 + 0x1a4)) = local_48[uVar3];
            *(uint *)(iVar8 + 0x1a4) = *(int *)(iVar8 + 0x1a4) + 1U & 0x3ff;
          }
        }
        else {
          if (*(char *)(iVar7 + iVar6 + 0x11f0) != '\0') {
            pru_suart_stop_rx(iVar8);
          }
          if ((uVar3 & 0x10) != 0) {
            iVar8 = iVar6 * 0x90 + iVar7;
            *(int *)(iVar8 + 0x48) = *(int *)(iVar8 + 0x48) + 1;
          }
          if ((uVar3 & 8) != 0) {
            iVar8 = iVar6 * 0x90 + iVar7;
            *(int *)(iVar8 + 0x4c) = *(int *)(iVar8 + 0x4c) + 1;
          }
          if ((uVar3 & 0x20) != 0) {
            iVar8 = iVar6 * 0x90 + iVar7;
            *(int *)(iVar8 + 0x54) = *(int *)(iVar8 + 0x54) + 1;
            *(undefined4 *)(iVar7 + (iVar6 + 0x66) * 4) = 1;
          }
        }
      }
      else {
        iVar2 = iVar6 * 10 + iVar7 + 0x164;
      }
      pru_softuart_clrRxStatus(iVar2);
    }
LAB_00014304:
    if ((local_32[0] & 1) != 0) {
      pru_intr_clr_isrstatus(local_4c,1);
      pru_softuart_clrTxStatus(*(int *)(param_2 + 0x7c) * 10 + iVar7 + 0x164);
      up(*(int *)(param_2 + 0x7c) * 0xc + iVar7 + 0x140);
      omapl_pru_tx_chars(iVar7,*(undefined4 *)(param_2 + 0x7c));
    }
    if ((local_32[0] & 3) == 0) {
      puVar5 = (uint *)((uint)auStack_50 & 0xffffe000);
      puVar5[1] = puVar5[1] - 1;
      if ((*puVar5 & 2) != 0) {
        preempt_schedule();
      }
      return 1;
    }
  } while( true );
}



/* ---------------------------------------------------------------- */
/* pru_suart_set_termios @ 00014398  (548 bytes) */

void pru_suart_set_termios(int param_1,uint *param_2,int param_3,uint param_4)

{
  short sVar1;
  undefined2 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  undefined4 uVar7;
  int iVar8;
  bool bVar9;
  undefined1 auStack_a8 [128];
  
  bVar9 = param_3 != 0;
  uVar4 = param_4;
  if (bVar9) {
    uVar4 = *(uint *)(param_3 + 8);
  }
  uVar3 = 0xffffff70;
  iVar8 = *(int *)(param_1 + 0x7c) * -0x90 + param_1;
  if (bVar9) {
    uVar3 = uVar4 & 0x30;
  }
  uVar5 = param_2[2];
  uVar4 = uVar5 & 0x30;
  if (!bVar9) {
    uVar3 = uVar3 + 0xc0;
  }
  param_2[2] = uVar5 & 0x3ffff8bf | 0x800;
  if (uVar4 == 0x10) {
    uVar7 = 8;
  }
  else if (uVar4 == 0x20) {
    uVar7 = 9;
  }
  else {
    if (uVar4 == 0) {
      param_2[2] = uVar3 | uVar5 & 0x3ffff88f | 0x800;
    }
    uVar7 = 10;
  }
  sVar1 = pru_softuart_setdatabits(*(int *)(param_1 + 0x7c) * 10 + iVar8 + 0x164,uVar7,uVar7);
  if (sVar1 != 0) {
    printk("<3>suart_err: failed to set data bits to: %d\n",uVar7);
  }
  *(int *)(((uint)(auStack_a8 + 0x80) & 0xffffe000) + 4) =
       *(int *)(((uint)(auStack_a8 + 0x80) & 0xffffe000) + 4) + 1;
  uVar2 = __aeabi_uidiv(0x1c200,param_4);
  sVar1 = pru_softuart_setbaud(*(int *)(param_1 + 0x7c) * 10 + iVar8 + 0x164,uVar2,uVar2);
  if (sVar1 != 0) {
    printk("<3>suart_err: failed to set baud to: %d\n",param_4);
  }
  *(undefined4 *)(param_1 + 0x24) = 0xc;
  if ((*param_2 & 0x10) != 0) {
    *(undefined4 *)(param_1 + 0x24) = 0x1c;
    suart_intr_setmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar8 + 0x164),2,0x1000);
  }
  if ((*param_2 & 10) != 0) {
    *(uint *)(param_1 + 0x24) = *(uint *)(param_1 + 0x24) | 0x20;
    suart_intr_setmask(*(undefined2 *)(*(int *)(param_1 + 0x7c) * 10 + iVar8 + 0x164),2,0x2000);
  }
  *(undefined4 *)(param_1 + 0x28) = 0;
  if ((*param_2 & 4) != 0) {
    *(undefined4 *)(param_1 + 0x28) = 0x10;
  }
  if ((*param_2 & 1) != 0) {
    uVar4 = *(uint *)(param_1 + 0x28);
    *(uint *)(param_1 + 0x28) = uVar4 | 0x20;
    if ((*param_2 & 4) != 0) {
      *(uint *)(param_1 + 0x28) = uVar4 | 0x28;
    }
  }
  if ((param_2[2] & 0x80) == 0) {
    *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) | 1;
    pru_suart_stop_rx(param_1);
  }
  uart_update_timeout(param_1,param_2[2],param_4);
  puVar6 = (uint *)((uint)(auStack_a8 + 0x80) & 0xffffe000);
  puVar6[1] = puVar6[1] - 1;
  if ((*puVar6 & 2) == 0) {
    return;
  }
  preempt_schedule();
  return;
}



/* ---------------------------------------------------------------- */
/* lego_pru_set_baudrate @ 000145c8  (112 bytes) */

void lego_pru_set_baudrate(int param_1,int param_2)

{
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  
  if (param_2 != *(int *)(soft_uart + (param_1 + 0x47a) * 4)) {
    *(int *)(soft_uart + (param_1 + 0x47a) * 4) = param_2;
    local_3c = 0xb0;
    local_44 = 0;
    local_40 = 0;
    local_38 = 0;
    pru_suart_set_termios(param_1 * 0x90 + soft_uart,&local_44,0,param_2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* pru_set_ram_data @ 0001463c  (892 bytes) */

void pru_set_ram_data(undefined4 *param_1)

{
  int iVar1;
  uint *puVar2;
  
  puVar2 = (uint *)*param_1;
  iVar1 = param_1[1];
  *puVar2 = *puVar2 & 0xfffffffd | 1;
  *puVar2 = *puVar2 & 0xfffff3ff | 0x300;
  *puVar2 = *puVar2 & 0xf7ffffff | 0x4000000;
  puVar2[1] = puVar2[1] & 0xfffffff8 | 8;
  puVar2[1] = puVar2[1] | 0x80000000;
  *(undefined4 *)(iVar1 + 0x18c) = 0xd;
  puVar2[3] = 1;
  puVar2[0x2d] = 0x1d0020c;
  *(undefined2 *)(puVar2 + 0x2e) = 0x90;
  puVar2[4] = puVar2[4] & 0xfffffffe | 2;
  puVar2[0x2c] = 0x1d0018c;
  puVar2[4] = puVar2[4] & 0xfffff1ff | 0x100;
  puVar2[4] = puVar2[4] & 0xf7ffffff | 0x4000000;
  puVar2[5] = puVar2[5] & 0xfffffff8 | 8;
  puVar2[5] = puVar2[5] | 0x80000000;
  *(undefined4 *)(iVar1 + 0x184) = 0xe;
  puVar2[6] = 0x1fc;
  puVar2[7] = 0;
  puVar2[0x30] = 0x1d00284;
  puVar2[0x31] = 0x1d00184;
  puVar2[8] = puVar2[8] & 0xfffffffd | 1;
  puVar2[8] = puVar2[8] & 0xfffff4ff | 0x400;
  puVar2[8] = puVar2[8] & 0xf7ffffff | 0x4000000;
  puVar2[9] = puVar2[9] & 0xfffffff8 | 8;
  puVar2[9] = puVar2[9] | 0x80000000;
  *(undefined4 *)(iVar1 + 400) = 0xd;
  puVar2[0xb] = 1;
  puVar2[0x41] = 0x1d00210;
  *(undefined2 *)(puVar2 + 0x42) = 0xe0;
  puVar2[0x40] = 0x1d00190;
  puVar2[0xc] = puVar2[0xc] & 0xfffffffe | 2;
  puVar2[0xc] = puVar2[0xc] & 0xfffff2ff | 0x200;
  puVar2[0xc] = puVar2[0xc] & 0xf7ffffff | 0x4000000;
  puVar2[0xd] = puVar2[0xd] & 0xfffffff8 | 8;
  puVar2[0xd] = puVar2[0xd] | 0x80000000;
  *(undefined4 *)(iVar1 + 0x188) = 0xe;
  puVar2[0xe] = 0x1fc;
  puVar2[0xf] = 0;
  puVar2[0x44] = 0x1d00288;
  puVar2[0x45] = 0x1d00188;
  puVar2[0x10] = puVar2[0x10] & 0xfffffffd | 1;
  puVar2[0x10] = puVar2[0x10] & 0xfffff0ff;
  puVar2[0x10] = puVar2[0x10] & 0xf7ffffff | 0x4000000;
  puVar2[0x11] = puVar2[0x11] & 0xfffffff8 | 8;
  puVar2[0x11] = puVar2[0x11] & 0x7fffffff;
  puVar2[0x13] = 1;
  *(undefined2 *)(puVar2 + 0x56) = 0x130;
  puVar2[0x55] = 0x1d00240;
  puVar2[0x54] = 0x1d001c0;
  puVar2[0x14] = puVar2[0x14] & 0xfffffffe | 2;
  puVar2[0x14] = puVar2[0x14] & 0xfffff0ff;
  puVar2[0x14] = puVar2[0x14] & 0xf7ffffff | 0x4000000;
  puVar2[0x15] = puVar2[0x15] & 0xfffffff8 | 8;
  puVar2[0x15] = puVar2[0x15] & 0x7fffffff;
  puVar2[0x16] = 0x1fc;
  puVar2[0x17] = 0;
  puVar2[0x58] = 0x1d002c0;
  puVar2[0x59] = 0x1d001c0;
  puVar2[0x18] = puVar2[0x18] & 0xfffffffd | 1;
  puVar2[0x18] = puVar2[0x18] & 0xfffff0ff;
  puVar2[0x18] = puVar2[0x18] & 0xf7ffffff | 0x4000000;
  puVar2[0x19] = puVar2[0x19] & 0xfffffff8 | 8;
  puVar2[0x19] = puVar2[0x19] & 0x7fffffff;
  puVar2[0x1b] = 1;
  puVar2[0x68] = 0x1d001c0;
  puVar2[0x69] = 0x1d00240;
  *(undefined2 *)(puVar2 + 0x6a) = 0x180;
  puVar2[0x1c] = puVar2[0x1c] & 0xfffffffe | 2;
  puVar2[0x1c] = puVar2[0x1c] & 0xfffff0ff;
  puVar2[0x1c] = puVar2[0x1c] & 0xf7ffffff | 0x4000000;
  puVar2[0x1d] = puVar2[0x1d] & 0xfffffff8 | 8;
  puVar2[0x1d] = puVar2[0x1d] & 0x7fffffff;
  puVar2[0x1e] = 0x1fc;
  puVar2[0x1f] = 0;
  puVar2[0x6d] = 0x1d001c0;
  puVar2[0x6c] = 0x1d002c0;
  return;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_open @ 000149dc  (492 bytes) */

undefined4 pru_softuart_open(undefined2 *param_1)

{
  switch(*param_1) {
  case 1:
    if (gUartStatuTable == '\x01') {
      return 0x11;
    }
    param_1[3] = 1;
    param_1[4] = 1;
    param_1[1] = 3;
    param_1[2] = 3;
    gUartStatuTable = '\x01';
    break;
  case 2:
    if (DAT_00025b35 == '\x01') {
      return 0x11;
    }
    param_1[3] = 2;
    param_1[1] = 3;
    param_1[4] = 1;
    param_1[2] = 4;
    DAT_00025b35 = '\x01';
    break;
  case 3:
    if (DAT_00025b36 == '\x01') {
      return 0x11;
    }
    param_1[3] = 0x10;
    param_1[1] = 0xc;
    param_1[4] = 1;
    param_1[2] = 0x10;
    DAT_00025b36 = '\x01';
    break;
  case 4:
    if (DAT_00025b37 == '\x01') {
      return 0x11;
    }
    param_1[3] = 0x10;
    param_1[1] = 0xc;
    param_1[4] = 1;
    param_1[2] = 0x10;
    DAT_00025b37 = '\x01';
    break;
  case 5:
    if (DAT_00025b38 == '\x01') {
      return 0x11;
    }
    param_1[3] = 0x10;
    param_1[1] = 0xc;
    param_1[4] = 1;
    param_1[2] = 0x10;
    DAT_00025b38 = '\x01';
    break;
  case 6:
    if (DAT_00025b39 == '\x01') {
      return 0x11;
    }
    param_1[3] = 0x10;
    param_1[1] = 0xc;
    param_1[4] = 1;
    param_1[2] = 0x10;
    DAT_00025b39 = '\x01';
    break;
  case 7:
    if (DAT_00025b3a == '\x01') {
      return 0x11;
    }
    param_1[3] = 0x10;
    param_1[1] = 0xc;
    param_1[4] = 1;
    param_1[2] = 0x10;
    DAT_00025b3a = '\x01';
    break;
  case 8:
    if (DAT_00025b3b == '\x01') {
      return 0x11;
    }
    param_1[3] = 0x10;
    param_1[1] = 0xc;
    param_1[4] = 1;
    param_1[2] = 0x10;
    DAT_00025b3b = '\x01';
    break;
  default:
    return 0x13;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_close @ 00014bec  (64 bytes) */

undefined4 pru_softuart_close(ushort *param_1)

{
  if (param_1 == (ushort *)0x0) {
    return 4;
  }
  *(undefined1 *)((int)&dma_phys_addr + *param_1 + 3) = 0;
  param_1[4] = 0;
  *param_1 = 9;
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_pending_tx_request @ 00014c30  (20 bytes) */

undefined4 pru_softuart_pending_tx_request(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* suart_intr_getmask @ 00014c44  (196 bytes) */

int suart_intr_getmask(int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  ushort local_1a;
  
  uVar4 = (param_1 - 1U & 0x7fff) * 2;
  if ((param_1 - 1U) * 0x10000 < 0x30001) {
    uVar3 = 0x80;
  }
  else {
    if (0x30000 < (uint)((param_1 + -5) * 0x10000)) {
      return 0x13;
    }
    uVar4 = uVar4 - 8 & 0xffff;
    uVar3 = 0x2080;
  }
  if (param_2 == 2) {
    uVar4 = uVar4 + 1;
  }
  uVar4 = (uint)(0x10000 << (uVar4 & 0xff)) >> 0x10;
  pru_ram_read_data(uVar3,&local_1a,2,pru_arm_iomap);
  uVar1 = uVar4 & local_1a;
  if (param_3 == 0) {
    iVar2 = 1 - uVar1;
    if (1 < uVar1) {
      iVar2 = 0;
    }
  }
  else if (param_3 == 1) {
    if (uVar1 == uVar4) {
      iVar2 = 1;
    }
    else {
      iVar2 = 0;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_getRxStatus @ 00014d0c  (128 bytes) */

int pru_softuart_getRxStatus(ushort *param_1)

{
  short sVar1;
  int iVar2;
  short local_12;
  
  if (param_1 == (ushort *)0x0) {
    local_12 = 4;
  }
  else {
    local_12 = 0;
    sVar1 = (*param_1 - 1) * 2;
    if (*param_1 < 5) {
      iVar2 = 0;
    }
    else {
      sVar1 = sVar1 + -8;
      iVar2 = 0x2000;
    }
    pru_ram_read_data(iVar2 + 6 + (uint)(ushort)(sVar1 + 1) * 0x10,&local_12,1,pru_arm_iomap);
  }
  return (int)local_12;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_getTxStatus @ 00014d90  (120 bytes) */

int pru_softuart_getTxStatus(ushort *param_1)

{
  int iVar1;
  uint uVar2;
  short local_12;
  
  if (param_1 == (ushort *)0x0) {
    local_12 = 4;
  }
  else {
    local_12 = 0;
    uVar2 = (*param_1 - 1 & 0x7fff) * 2;
    if (*param_1 < 5) {
      iVar1 = 0;
    }
    else {
      iVar1 = 0x2000;
      uVar2 = uVar2 - 8 & 0xffff;
    }
    pru_ram_read_data(iVar1 + 6 + uVar2 * 0x10,&local_12,1,pru_arm_iomap);
  }
  return (int)local_12;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_getconfig @ 00014e0c  (316 bytes) */

undefined4 pru_softuart_getconfig(ushort *param_1,byte *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  ushort local_2a [3];
  
  if (param_1 == (ushort *)0x0) {
    uVar2 = 4;
  }
  else {
    local_2a[0] = 0;
    uVar1 = (*param_1 - 1 & 0x7fff) * 2;
    if (*param_1 < 5) {
      iVar4 = 0;
    }
    else {
      uVar1 = uVar1 - 8 & 0xffff;
      iVar4 = 0x2000;
    }
    iVar3 = iVar4 + uVar1 * 0x10;
    pru_ram_read_data(iVar3,local_2a,2,pru_arm_iomap);
    *param_2 = (byte)(local_2a[0] >> 8) & 0xf;
    pru_ram_read_data(iVar3 + 2,local_2a,2,pru_arm_iomap);
    *(ushort *)(param_2 + 2) = local_2a[0] & 0x3ff;
    pru_ram_read_data(iVar3 + 4,local_2a,2,pru_arm_iomap);
    iVar4 = iVar4 + (uVar1 + 1) * 0x10;
    param_2[6] = (byte)local_2a[0];
    pru_ram_read_data(iVar4,local_2a,2,pru_arm_iomap);
    param_2[1] = (byte)(local_2a[0] >> 8) & 0xf;
    pru_ram_read_data(iVar4 + 2,local_2a,2,pru_arm_iomap);
    *(ushort *)(param_2 + 4) = local_2a[0] & 0x3ff;
    param_2[8] = (byte)((int)(local_2a[0] & 0xc00) >> 10);
    pru_ram_read_data(iVar4 + 4,local_2a,2,pru_arm_iomap);
    uVar2 = 0;
    param_2[7] = (byte)local_2a[0];
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_getRxDataLen @ 00014f4c  (128 bytes) */

ushort pru_softuart_getRxDataLen(ushort *param_1)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  ushort local_12;
  
  if (param_1 == (ushort *)0x0) {
    uVar1 = 4;
  }
  else {
    local_12 = 0;
    sVar2 = (*param_1 - 1) * 2;
    if (*param_1 < 5) {
      iVar3 = 0;
    }
    else {
      sVar2 = sVar2 + -8;
      iVar3 = 0x2000;
    }
    pru_ram_read_data(iVar3 + 4 + (uint)(ushort)(sVar2 + 1) * 0x10,&local_12,2,pru_arm_iomap);
    uVar1 = local_12 >> 8 & 3;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_getTxDataLen @ 00014fd0  (120 bytes) */

ushort pru_softuart_getTxDataLen(ushort *param_1)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  ushort local_12;
  
  if (param_1 == (ushort *)0x0) {
    uVar1 = 4;
  }
  else {
    local_12 = 0;
    uVar3 = (*param_1 - 1 & 0x7fff) * 2;
    if (*param_1 < 5) {
      iVar2 = 0;
    }
    else {
      iVar2 = 0x2000;
      uVar3 = uVar3 - 8 & 0xffff;
    }
    pru_ram_read_data(iVar2 + 4 + uVar3 * 0x10,&local_12,2,pru_arm_iomap);
    uVar1 = local_12 >> 8 & 3;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* suart_intr_clrmask @ 0001504c  (596 bytes) */

undefined4 suart_intr_clrmask(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  ushort local_2c;
  ushort local_2a [3];
  
  uVar1 = (param_1 - 1U & 0x7fff) * 2;
  if ((param_1 - 1U) * 0x10000 < 0x30001) {
    iVar4 = 0;
    uVar3 = 0x80;
  }
  else {
    if (0x30000 < (uint)((param_1 + -5) * 0x10000)) {
      return 0x13;
    }
    uVar1 = uVar1 - 8 & 0xffff;
    iVar4 = 0x2000;
    uVar3 = 0x2080;
  }
  if (param_2 == 2) {
    uVar1 = uVar1 + 1;
  }
  local_2c = (ushort)(1 << (uVar1 & 0xff));
  if ((param_3 & 2) != 0) {
    pru_ram_read_data(uVar3,local_2a,2,pru_arm_iomap);
    local_2a[0] = local_2a[0] & ~local_2c;
    pru_ram_write_data(uVar3,local_2a,2,pru_arm_iomap);
  }
  if ((param_3 & 0x200) != 0) {
    local_2c = 0;
    pru_ram_read_data(uVar3,&local_2c,2,pru_arm_iomap);
    local_2c = local_2c & 0xfdff;
    pru_ram_write_data(uVar3,&local_2c,2,pru_arm_iomap);
  }
  if ((param_3 & 0x1000) != 0) {
    local_2c = 0;
    iVar2 = iVar4 + 2 + uVar1 * 0x10;
    pru_ram_read_data(iVar2,&local_2c,2,pru_arm_iomap);
    local_2c = local_2c & 0xefff;
    pru_ram_write_data(iVar2,&local_2c,2,pru_arm_iomap);
  }
  if ((param_3 & 0x2000) != 0) {
    local_2c = 0;
    iVar2 = iVar4 + 2 + uVar1 * 0x10;
    pru_ram_read_data(iVar2,&local_2c,2,pru_arm_iomap);
    local_2c = local_2c & 0xdfff;
    pru_ram_write_data(iVar2,&local_2c,2,pru_arm_iomap);
  }
  if ((param_3 & 0x4000) != 0) {
    local_2c = 0;
    iVar2 = iVar4 + 2 + uVar1 * 0x10;
    pru_ram_read_data(iVar2,&local_2c,2,pru_arm_iomap);
    local_2c = local_2c & 0xbfff;
    pru_ram_write_data(iVar2,&local_2c,2,pru_arm_iomap);
  }
  if ((param_3 & 0x8000) != 0) {
    local_2c = 0;
    iVar4 = iVar4 + 2 + uVar1 * 0x10;
    pru_ram_read_data(iVar4,&local_2c,2,pru_arm_iomap);
    local_2c = local_2c & 0x7fff;
    pru_ram_write_data(iVar4,&local_2c,2,pru_arm_iomap);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* suart_intr_setmask @ 000152a4  (580 bytes) */

undefined4 suart_intr_setmask(int param_1,int param_2,uint param_3)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  uint local_30;
  uint local_2c [2];
  
  uVar3 = (param_1 + -1) * 2;
  if ((uint)((param_1 + -1) * 0x10000) < 0x30001) {
    uVar2 = 0x80;
    iVar4 = 0;
  }
  else {
    if (0x30000 < (uint)((param_1 + -5) * 0x10000)) {
      return 0x13;
    }
    uVar3 = uVar3 - 8;
    uVar2 = 0x2080;
    iVar4 = 0x2000;
  }
  if (param_2 == 2) {
    uVar3 = uVar3 + 1;
  }
  local_30 = 1 << (uVar3 & 0xff);
  if ((param_3 & 2) != 0) {
    pru_ram_read_data(uVar2,local_2c,2,pru_arm_iomap);
    local_2c[0] = local_2c[0] & ~local_30 | local_30;
    pru_ram_write_data(uVar2,local_2c,2,pru_arm_iomap);
  }
  if ((param_3 & 0x200) != 0) {
    local_30 = 0;
    pru_ram_read_data(uVar2,&local_30,2,pru_arm_iomap);
    local_30 = local_30 | 0x200;
    pru_ram_write_data(uVar2,&local_30,2,pru_arm_iomap);
  }
  if ((param_3 & 0x1000) != 0) {
    local_30 = 0;
    iVar1 = iVar4 + 2 + uVar3 * 0x10;
    pru_ram_read_data(iVar1,&local_30,2,pru_arm_iomap);
    local_30 = local_30 | 0x1000;
    pru_ram_write_data(iVar1,&local_30,2,pru_arm_iomap);
  }
  if ((param_3 & 0x2000) != 0) {
    local_30 = 0;
    iVar1 = iVar4 + 2 + uVar3 * 0x10;
    pru_ram_read_data(iVar1,&local_30,2,pru_arm_iomap);
    local_30 = local_30 | 0x2000;
    pru_ram_write_data(iVar1,&local_30,2,pru_arm_iomap);
  }
  if ((param_3 & 0x4000) != 0) {
    local_30 = 0;
    iVar1 = iVar4 + 2 + uVar3 * 0x10;
    pru_ram_read_data(iVar1,&local_30,2,pru_arm_iomap);
    local_30 = local_30 | 0x4000;
    pru_ram_write_data(iVar1,&local_30,2,pru_arm_iomap);
  }
  if ((param_3 & 0x8000) != 0) {
    local_30 = 0;
    iVar4 = iVar4 + 2 + uVar3 * 0x10;
    pru_ram_read_data(iVar4,&local_30,2,pru_arm_iomap);
    local_30 = local_30 | 0x8000;
    pru_ram_write_data(iVar4,&local_30,2,pru_arm_iomap);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_intr_clr_isrstatus @ 000154ec  (104 bytes) */

undefined4 pru_intr_clr_isrstatus(uint param_1)

{
  undefined4 uVar1;
  ushort local_1a;
  
  uVar1 = 0x2083;
  if (param_1 < 5) {
    uVar1 = 0x83;
  }
  local_1a = 0;
  pru_ram_read_data(uVar1,&local_1a,1,pru_arm_iomap);
  local_1a = local_1a & 0xfffd;
  pru_ram_write_data(uVar1,&local_1a,1,pru_arm_iomap);
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_clrRxStatus @ 0001555c  (168 bytes) */

int pru_softuart_clrRxStatus(ushort *param_1)

{
  short sVar1;
  int iVar2;
  ushort local_1a;
  
  if (param_1 == (ushort *)0x0) {
    local_1a = 4;
  }
  else {
    local_1a = 0;
    sVar1 = (*param_1 - 1) * 2;
    if (*param_1 < 5) {
      iVar2 = 0;
    }
    else {
      sVar1 = sVar1 + -8;
      iVar2 = 0x2000;
    }
    iVar2 = iVar2 + 6 + (uint)(ushort)(sVar1 + 1) * 0x10;
    pru_ram_read_data(iVar2,&local_1a,1,pru_arm_iomap);
    local_1a = local_1a & 0xffc3;
    pru_ram_write_data(iVar2,&local_1a,1,pru_arm_iomap);
  }
  return (int)(short)local_1a;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_clrTxStatus @ 00015608  (160 bytes) */

int pru_softuart_clrTxStatus(ushort *param_1)

{
  uint uVar1;
  int iVar2;
  ushort local_1a;
  
  if (param_1 == (ushort *)0x0) {
    local_1a = 4;
  }
  else {
    local_1a = 0;
    uVar1 = (*param_1 - 1 & 0x7fff) * 2;
    if (*param_1 < 5) {
      iVar2 = 0;
    }
    else {
      iVar2 = 0x2000;
      uVar1 = uVar1 - 8 & 0xffff;
    }
    iVar2 = iVar2 + 6 + uVar1 * 0x10;
    pru_ram_read_data(iVar2,&local_1a,1,pru_arm_iomap);
    local_1a = local_1a & 0xfffd;
    pru_ram_write_data(iVar2,&local_1a,1,pru_arm_iomap);
  }
  return (int)(short)local_1a;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_setconfig @ 000156ac  (564 bytes) */

undefined4 pru_softuart_setconfig(ushort *param_1,byte *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  ushort local_2a;
  
  if (param_1 == (ushort *)0x0) {
    uVar1 = 4;
  }
  else {
    local_2a = 0;
    if ((*(ushort *)(param_2 + 2) < 0x181) && (*(ushort *)(param_2 + 4) < 0x181)) {
      if ((param_2[6] - 8 < 7) && (param_2[7] - 8 < 7)) {
        uVar2 = (uint)*param_1;
        uVar4 = (uVar2 - 1 & 0x7fff) * 2;
        if (4 < uVar2) {
          uVar4 = uVar4 - 8 & 0xffff;
        }
        if (uVar2 < 5) {
          iVar5 = 0;
        }
        else {
          iVar5 = 0x2000;
        }
        if (*param_2 != 0x10) {
          iVar3 = iVar5 + uVar4 * 0x10;
          pru_ram_read_data(iVar3,&local_2a,2,pru_arm_iomap);
          local_2a = (ushort)*param_2 << 8;
          pru_ram_write_data(iVar3,&local_2a,2,pru_arm_iomap);
          pru_ram_read_data(iVar3 + 2,&local_2a,2,pru_arm_iomap);
          local_2a = *(ushort *)(param_2 + 2) | local_2a;
          pru_ram_write_data(iVar3 + 2,&local_2a,2,pru_arm_iomap);
          pru_ram_read_data(iVar3 + 4,&local_2a,2,pru_arm_iomap);
          local_2a = param_2[6] | local_2a;
          pru_ram_write_data(iVar3 + 4,&local_2a,2,pru_arm_iomap);
        }
        if (param_2[1] != 0x10) {
          iVar5 = iVar5 + (uVar4 + 1) * 0x10;
          pru_ram_read_data(iVar5,&local_2a,2,pru_arm_iomap);
          local_2a = (ushort)param_2[1] << 8;
          pru_ram_write_data(iVar5,&local_2a,2,pru_arm_iomap);
          pru_ram_read_data(iVar5 + 2,&local_2a,2,pru_arm_iomap);
          local_2a = *(ushort *)(param_2 + 4) | local_2a | (ushort)param_2[8] << 10;
          pru_ram_write_data(iVar5 + 2,&local_2a,2,pru_arm_iomap);
          pru_ram_read_data(iVar5 + 4,&local_2a,2,pru_arm_iomap);
          local_2a = param_2[7] | local_2a;
          pru_ram_write_data(iVar5 + 4,&local_2a,2,pru_arm_iomap);
        }
        uVar1 = 0;
      }
      else {
        uVar1 = 5;
      }
    }
    else {
      uVar1 = 0x12;
    }
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_setdatabits @ 000158e4  (304 bytes) */

undefined2 pru_softuart_setdatabits(ushort *param_1,uint param_2,ushort param_3)

{
  uint uVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  ushort local_32 [3];
  uint local_2c [2];
  
  if (param_1 == (ushort *)0x0) {
    uVar2 = 4;
  }
  else if (((param_2 - 8) * 0x10000 < 0x60001) && ((ushort)(param_3 - 8) < 7)) {
    uVar1 = (*param_1 - 1 & 0x7fff) * 2;
    if (*param_1 < 5) {
      iVar4 = 0;
    }
    else {
      uVar1 = uVar1 - 8 & 0xffff;
      iVar4 = 0x2000;
    }
    local_32[0] = param_3;
    if (param_2 != 0) {
      iVar3 = iVar4 + 4 + uVar1 * 0x10;
      pru_ram_read_data(iVar3,local_2c,1,pru_arm_iomap);
      local_2c[0] = param_2 | local_2c[0] & 0xfffffff0;
      pru_ram_write_data(iVar3,local_2c,1,pru_arm_iomap);
    }
    uVar2 = 0;
    if (local_32[0] != 0) {
      iVar4 = iVar4 + 4 + (uVar1 + 1) * 0x10;
      pru_ram_read_data(iVar4,local_2c,1,pru_arm_iomap);
      local_2c[0] = (uint)local_32[0] | local_2c[0] & 0xfffffff0;
      pru_ram_write_data(iVar4,local_32,1,pru_arm_iomap);
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 5;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_setbaud @ 00015a18  (316 bytes) */

undefined2 pru_softuart_setbaud(ushort *param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  ushort local_2a;
  
  if (param_1 == (ushort *)0x0) {
    uVar2 = 4;
  }
  else if (((uint)((param_2 + -1) * 0x10000) < 0x1800001) &&
          ((uint)((param_3 + -1) * 0x10000) < 0x1800001)) {
    local_2a = 0;
    uVar1 = (*param_1 - 1 & 0x7fff) * 2;
    if (*param_1 < 5) {
      iVar4 = 0;
    }
    else {
      uVar1 = uVar1 - 8 & 0xffff;
      iVar4 = 0x2000;
    }
    if (param_2 != 0) {
      iVar3 = iVar4 + 2 + uVar1 * 0x10;
      pru_ram_read_data(iVar3,&local_2a,2,pru_arm_iomap);
      local_2a = (ushort)param_2 | local_2a & 0xfc00;
      pru_ram_write_data(iVar3,&local_2a,2,pru_arm_iomap);
    }
    if (param_3 == 0) {
      uVar2 = 0;
    }
    else {
      iVar4 = iVar4 + 2 + (uVar1 + 1) * 0x10;
      local_2a = 0;
      pru_ram_read_data(iVar4,&local_2a,2,pru_arm_iomap);
      local_2a = (ushort)param_2 | local_2a & 0xfc00;
      pru_ram_write_data(iVar4,&local_2a,2,pru_arm_iomap);
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0x12;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* pru_set_fifo_timeout @ 00015b58  (48 bytes) */

void pru_set_fifo_timeout(undefined4 param_1)

{
  undefined4 local_14;
  
  local_14 = param_1;
  pru_ram_write_data(0x88,&local_14,2,pru_arm_iomap);
  return;
}



/* ---------------------------------------------------------------- */
/* suart_pru_to_host_intr_enable @ 00015b8c  (120 bytes) */

undefined4 suart_pru_to_host_intr_enable(uint param_1,int param_2,int param_3)

{
  short sVar1;
  undefined4 uVar2;
  uint uVar3;
  int local_14;
  
  if (param_1 < 9) {
    local_14 = (param_1 - 1) * 2;
    if (param_2 == 2) {
      local_14 = local_14 + 1;
    }
    local_14 = local_14 + 0x22;
    if (param_3 == 1) {
      uVar3 = pru_arm_iomap._0_4_ | 0x4028;
    }
    else {
      uVar3 = pru_arm_iomap._0_4_ | 0x402c;
    }
    sVar1 = pru_ram_write_data_4byte(uVar3,&local_14,1);
    if (sVar1 == -1) {
      uVar2 = 0xffffffff;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0x13;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* arm_to_pru_intr_init @ 00015c08  (948 bytes) */

int arm_to_pru_intr_init(void)

{
  short sVar1;
  int iVar2;
  int local_24 [2];
  
  iVar2 = 0;
  do {
    local_24[0] = iVar2;
    sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4038,local_24,1);
    iVar2 = iVar2 + 1;
    if (sVar1 == -1) goto LAB_00015fa8;
  } while (iVar2 != 10);
  local_24[0] = 1;
  sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4010,local_24,1);
  if (sVar1 != -1) {
    iVar2 = 0;
    do {
      local_24[0] = iVar2;
      sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4034,local_24,1);
      iVar2 = iVar2 + 1;
      if (sVar1 == -1) goto LAB_00015fa8;
    } while (iVar2 != 10);
    local_24[0] = 0x3020100;
    sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4800,local_24,1);
    if (sVar1 != -1) {
      local_24[0] = 0x7060504;
      sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4804,local_24,1);
      if (sVar1 != -1) {
        local_24[0] = 0x908;
        sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4808,local_24,1);
        if (sVar1 != -1) {
          local_24[0] = 0;
          sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x441c,local_24,1);
          if (sVar1 != -1) {
            local_24[0] = 0x2020100;
            sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4420,local_24,1);
            if (sVar1 != -1) {
              local_24[0] = 0x4040303;
              sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4424,local_24,1);
              if (sVar1 != -1) {
                local_24[0] = 0x6060505;
                sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4428,local_24,1);
                if (sVar1 != -1) {
                  local_24[0] = 0x8080707;
                  sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x442c,local_24,1);
                  if (sVar1 != -1) {
                    local_24[0] = 0x10909;
                    sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4430,local_24,1);
                    if (sVar1 != -1) {
                      iVar2 = 0x20;
                      do {
                        local_24[0] = iVar2;
                        sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4024,local_24,1);
                        iVar2 = iVar2 + 1;
                        if (sVar1 == -1) goto LAB_00015fa8;
                      } while (iVar2 != 0x32);
                      local_24[0] = 0x1f;
                      sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4028,local_24,1);
                      if (sVar1 != -1) {
                        local_24[0] = 0x20;
                        sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4028,local_24,1);
                        if (sVar1 != -1) {
                          local_24[0] = 0x21;
                          sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4028,local_24,1);
                          if (sVar1 != -1) {
                            local_24[0] = iVar2;
                            sVar1 = pru_ram_write_data_4byte
                                              (pru_arm_iomap._0_4_ | 0x4028,local_24,1);
                            if (sVar1 != -1) {
                              local_24[0] = 1;
                              sVar1 = pru_ram_write_data_4byte
                                                (pru_arm_iomap._0_4_ | 0x4010,local_24,1);
                              if (sVar1 != -1) {
                                iVar2 = 0;
                                do {
                                  local_24[0] = iVar2;
                                  sVar1 = pru_ram_write_data_4byte
                                                    (pru_arm_iomap._0_4_ | 0x4034,local_24,1);
                                  iVar2 = iVar2 + 1;
                                  if (sVar1 == -1) goto LAB_00015fa8;
                                } while (iVar2 != 10);
                                sVar1 = 0;
                                goto LAB_00015fac;
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
LAB_00015fa8:
  sVar1 = -1;
LAB_00015fac:
  return (int)sVar1;
}



/* ---------------------------------------------------------------- */
/* suart_arm_to_pru_intr @ 00015fe4  (128 bytes) */

int suart_arm_to_pru_intr(int param_1)

{
  short sVar1;
  undefined4 local_14;
  
  if ((uint)((param_1 + -1) * 0x10000) < 0x30001) {
    local_14 = 0x20;
  }
  else {
    if (0x30000 < (uint)((param_1 + -5) * 0x10000)) {
      sVar1 = 0x13;
      goto LAB_00016054;
    }
    local_14 = 0x21;
  }
  sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4020,&local_14,1);
  if (sVar1 == -1) {
    sVar1 = -1;
  }
  else {
    sVar1 = 0;
  }
LAB_00016054:
  return (int)sVar1;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_clrRxFifo @ 0001606c  (228 bytes) */

undefined4 pru_softuart_clrRxFifo(ushort *param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  short sVar4;
  ushort local_2a [3];
  
  if (param_1 == (ushort *)0x0) {
    uVar2 = 4;
  }
  else {
    uVar1 = *param_1;
    sVar4 = (uVar1 - 1) * 2;
    if (4 < uVar1) {
      sVar4 = sVar4 + -8;
    }
    if (uVar1 < 5) {
      iVar3 = 0;
    }
    else {
      iVar3 = 0x2000;
    }
    iVar3 = iVar3 + (uint)(ushort)(sVar4 + 1) * 0x10;
    pru_ram_read_data(iVar3 + 0xc,local_2a,1,pru_arm_iomap);
    local_2a[0] = 0;
    pru_ram_write_data(iVar3 + 0xc,local_2a,1,pru_arm_iomap);
    pru_ram_read_data(iVar3,local_2a,2,pru_arm_iomap);
    local_2a[0] = local_2a[0] & 0xfff8 | 6;
    pru_ram_write_data(iVar3,local_2a,2,pru_arm_iomap);
    suart_intr_setmask(*param_1,2,0x4000);
    suart_arm_to_pru_intr(uVar1);
    uVar2 = 0;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_read_data @ 00016154  (424 bytes) */

undefined4 pru_softuart_read_data(ushort *param_1,int param_2,uint param_3,uint *param_4)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  short sVar4;
  undefined1 *puVar5;
  uint uVar6;
  bool bVar7;
  uint local_38;
  uint local_34;
  undefined1 *local_30;
  ushort local_2a;
  
  if (param_1 == (ushort *)0x0) {
    uVar2 = 4;
  }
  else {
    local_30 = (undefined1 *)0x0;
    local_34 = 0;
    local_38 = 0;
    local_2a = 0;
    uVar1 = *param_1;
    sVar4 = (uVar1 - 1) * 2;
    if (4 < uVar1) {
      sVar4 = sVar4 + -8;
    }
    if (uVar1 < 5) {
      iVar3 = 0;
    }
    else {
      iVar3 = 0x2000;
    }
    iVar3 = iVar3 + (uint)(ushort)(sVar4 + 1) * 0x10;
    pru_ram_read_data(iVar3 + 8,&local_30,4,pru_arm_iomap);
    pru_ram_read_data(iVar3 + 4,&local_38,2,pru_arm_iomap);
    uVar6 = (local_38 & 0xf) - 2;
    local_38 = ((local_38 & 0xf00) >> 8) + 1;
    if (8 < uVar6) {
      local_38 = local_38 * 2;
    }
    pru_ram_read_data(iVar3 + 6,&local_2a,1,pru_arm_iomap);
    if ((local_2a & 0x40) == 0) {
      bVar7 = (local_2a & 2) != 0;
      puVar5 = (undefined1 *)(uint)local_2a;
      if (bVar7) {
        puVar5 = local_30;
      }
      local_34 = local_38;
      if (bVar7) {
        local_30 = puVar5 + local_38;
      }
    }
    else {
      pru_ram_read_data(iVar3 + 0xc,&local_34,1,pru_arm_iomap);
      if (8 < uVar6) {
        local_34 = local_34 << 1;
      }
      if (local_38 < local_34) {
        local_34 = local_34 - local_38;
        local_30 = local_30 + local_38;
      }
      pru_softuart_clrRxFifo(param_1);
    }
    if (param_3 < local_34) {
      local_34 = param_3;
    }
    local_30 = local_30 + (pru_arm_iomap._24_4_ - pru_arm_iomap._20_4_);
    for (uVar6 = 0; uVar6 < local_34; uVar6 = uVar6 + 1) {
      *(undefined1 *)(param_2 + uVar6) = *local_30;
      local_30 = local_30 + 1;
    }
    *param_4 = local_34;
    uVar2 = 0;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_read @ 00016304  (272 bytes) */

undefined4 pru_softuart_read(ushort *param_1,undefined4 param_2,short param_3)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  short sVar4;
  ushort local_32 [3];
  
  if (param_1 == (ushort *)0x0) {
    uVar2 = 4;
  }
  else {
    local_32[0] = 0;
    uVar1 = *param_1;
    sVar4 = (uVar1 - 1) * 2;
    if (4 < uVar1) {
      sVar4 = sVar4 + -8;
    }
    if (uVar1 < 5) {
      iVar3 = 0;
    }
    else {
      iVar3 = 0x2000;
    }
    iVar3 = iVar3 + (uint)(ushort)(sVar4 + 1) * 0x10;
    pru_ram_read_data(iVar3 + 4,local_32,2,pru_arm_iomap);
    local_32[0] = local_32[0] & 0xf0ff | param_3 << 8;
    pru_ram_write_data(iVar3 + 4,local_32,2,pru_arm_iomap);
    pru_ram_write_data(iVar3 + 8,param_2,4,pru_arm_iomap);
    pru_ram_read_data(iVar3,local_32,2,pru_arm_iomap);
    local_32[0] = local_32[0] & 0xfff8 | 6;
    pru_ram_write_data(iVar3,local_32,2,pru_arm_iomap);
    suart_intr_setmask(*param_1,2,0x4000);
    suart_arm_to_pru_intr(uVar1);
    uVar2 = 0;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_write @ 00016418  (248 bytes) */

undefined4 pru_softuart_write(ushort *param_1,undefined4 param_2,short param_3)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  ushort local_2a;
  
  if (param_1 == (ushort *)0x0) {
    uVar2 = 4;
  }
  else {
    local_2a = 0;
    uVar4 = (uint)*param_1;
    uVar1 = (uVar4 - 1 & 0x7fff) * 2;
    if (uVar4 < 5) {
      iVar3 = 0;
    }
    else {
      uVar1 = uVar1 - 8 & 0xffff;
      iVar3 = 0x2000;
    }
    iVar3 = iVar3 + uVar1 * 0x10;
    pru_ram_read_data(iVar3 + 4,&local_2a,2,pru_arm_iomap);
    local_2a = local_2a & 0xf0ff | param_3 << 8;
    pru_ram_write_data(iVar3 + 4,&local_2a,2,pru_arm_iomap);
    pru_ram_write_data(iVar3 + 8,param_2,4,pru_arm_iomap);
    pru_ram_read_data(iVar3,&local_2a,2,pru_arm_iomap);
    local_2a = local_2a & 0xfff8 | 5;
    pru_ram_write_data(iVar3,&local_2a,2,pru_arm_iomap);
    suart_arm_to_pru_intr(uVar4);
    uVar2 = 0;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_get_isrstatus @ 00016514  (220 bytes) */

undefined4 pru_softuart_get_isrstatus(int param_1,ushort *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  int local_28;
  uint local_24;
  
  *param_2 = 0;
  uVar2 = pru_arm_iomap._0_4_;
  uVar3 = pru_arm_iomap._0_4_ | 0x4284;
  local_24 = 0;
  local_28 = 0;
  pru_ram_read_data_4byte(uVar3,&local_24,1);
  uVar1 = (param_1 + -1) * 2;
  if ((local_24 & 4 << (uVar1 & 0xff)) != 0) {
    local_28 = uVar1 + 0x22;
    *param_2 = *param_2 | 1;
    pru_ram_write_data_4byte(uVar2 | 0x4024,&local_28,1);
  }
  pru_ram_read_data_4byte(uVar3,&local_24,1);
  if ((local_24 & 8 << (uVar1 & 0xff)) != 0) {
    local_28 = uVar1 + 0x23;
    *param_2 = *param_2 | 2;
    pru_ram_write_data_4byte(uVar2 | 0x4024,&local_28,1);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_stopReceive @ 000165f4  (212 bytes) */

int pru_softuart_stopReceive(ushort *param_1)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  ushort local_22 [3];
  
  if (param_1 == (ushort *)0x0) {
    sVar2 = 4;
  }
  else {
    uVar1 = *param_1;
    sVar2 = (uVar1 - 1) * 2;
    if (4 < uVar1) {
      sVar2 = sVar2 + -8;
    }
    if (uVar1 < 5) {
      iVar3 = 0;
    }
    else {
      iVar3 = 0x2000;
    }
    iVar3 = iVar3 + (uint)(ushort)(sVar2 + 1) * 0x10;
    iVar5 = iVar3 + 6;
    pru_ram_read_data(iVar5,local_22,1,pru_arm_iomap);
    local_22[0] = local_22[0] & 0xfffe;
    pru_ram_write_data(iVar5,local_22,1,pru_arm_iomap);
    pru_ram_read_data(iVar3,local_22,2,pru_arm_iomap);
    uVar4 = (uint)local_22[0];
    local_22[0] = (ushort)((uVar4 & 0xf00) >> 8);
    sVar2 = suart_asp_serializer_deactivate((uVar4 & 0xf00) >> 8,pru_arm_iomap);
  }
  return (int)sVar2;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_deinit @ 000166cc  (148 bytes) */

int pru_softuart_deinit(void)

{
  short sVar1;
  undefined4 local_24;
  
  local_24 = 0;
  pru_disable(pru_arm_iomap);
  local_24 = 0xffffffff;
  sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4284,&local_24,1);
  if (sVar1 != -1) {
    local_24 = 0xffffffff;
    sVar1 = pru_ram_write_data_4byte(pru_arm_iomap._0_4_ | 0x4280,&local_24,1);
    if (sVar1 != -1) {
      sVar1 = 0;
      goto LAB_00016750;
    }
  }
  sVar1 = -1;
LAB_00016750:
  return (int)sVar1;
}



/* ---------------------------------------------------------------- */
/* pru_mcasp_deinit @ 00016768  (24 bytes) */

void pru_mcasp_deinit(void)

{
  suart_mcasp_reset(pru_arm_iomap);
  return;
}



/* ---------------------------------------------------------------- */
/* pru_softuart_init @ 00016784  (412 bytes) */

undefined4
pru_softuart_init(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 uint param_5,uint *param_6)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  uint local_34 [2];
  
  pru_arm_iomap._12_4_ = param_6[3];
  pru_arm_iomap._4_4_ = param_6[1];
  pru_arm_iomap._8_4_ = param_6[2];
  pru_arm_iomap._16_4_ = param_6[4];
  pru_arm_iomap._20_4_ = param_6[5];
  pru_arm_iomap._24_4_ = param_6[6];
  pru_arm_iomap._28_4_ = param_6[7];
  pru_arm_iomap._0_4_ = *param_6;
  suart_mcasp_psc_enable(param_6[3]);
  suart_mcasp_config(param_6[1],param_1,param_2,param_3,param_6);
  pru_enable(0,param_6);
  uVar2 = *param_6;
  uVar4 = 0;
  do {
    puVar5 = (undefined4 *)(uVar4 | uVar2);
    uVar4 = uVar4 + 1;
    *puVar5 = 0;
  } while (uVar4 != 0x200);
  pru_load(0,param_4,param_5 >> 2,param_6);
  sVar1 = arm_to_pru_intr_init();
  if (sVar1 != -1) {
    if ((pru_arm_iomap._28_4_ == 0xe4) || (pru_arm_iomap._28_4_ == 0xba)) {
      local_34[0] = 5;
    }
    else {
      local_34[0] = 3;
    }
    pru_ram_write_data(0x86,local_34,1,pru_arm_iomap);
    local_34[0] = local_34[0] & 0xffff0000;
    pru_ram_read_data(0x84,local_34,1,pru_arm_iomap);
    local_34[0] = local_34[0] & 0xffff0000;
    pru_ram_write_data(0x84,local_34,1,pru_arm_iomap);
    local_34[0] = 3;
    pru_ram_write_data(0x85,local_34,1,pru_arm_iomap);
    pru_set_ram_data(param_6);
    pru_run(0,param_6);
    iVar3 = 0;
    do {
      (&gUartStatuTable)[iVar3] = 0;
      iVar3 = iVar3 + 1;
    } while (iVar3 != 8);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* suart_mcasp_reset @ 00016928  (48 bytes) */

void suart_mcasp_reset(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 4);
  *(undefined4 *)(iVar1 + 0x44) = 0;
  *(undefined4 *)(iVar1 + 0x60) = 0;
  *(undefined4 *)(iVar1 + 0xa0) = 0;
  *(undefined4 *)(iVar1 + 0xc0) = 0xffff;
  *(undefined4 *)(iVar1 + 0x80) = 0xffff;
  return;
}



/* ---------------------------------------------------------------- */
/* suart_mcasp_tx_serialzier_set @ 0001695c  (36 bytes) */

void suart_mcasp_tx_serialzier_set(uint param_1,int param_2)

{
  *(uint *)(*(int *)(param_2 + 4) + 0x10) =
       *(uint *)(*(int *)(param_2 + 4) + 0x10) | 1 << (param_1 & 0xff);
  return;
}



/* ---------------------------------------------------------------- */
/* suart_mcasp_tx_baud_set @ 00016980  (112 bytes) */

undefined4 suart_mcasp_tx_baud_set(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_2 + 4);
  iVar1 = 0;
  do {
    if (param_1 == (&lt_tx_baud_rate)[iVar1 * 4]) {
      *(uint *)(iVar2 + 0xb0) = *(uint *)(iVar2 + 0xb0) | *(uint *)(&DAT_0001a1b0 + iVar1 * 0x10);
      *(uint *)(iVar2 + 0xb4) = *(uint *)(iVar2 + 0xb4) | *(uint *)(&DAT_0001a1b4 + iVar1 * 0x10);
      return 0;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0xd);
  return 0xe;
}



/* ---------------------------------------------------------------- */
/* suart_mcasp_rx_baud_set @ 000169f4  (308 bytes) */

undefined4 suart_mcasp_rx_baud_set(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_3 + 4);
  if (param_2 == 1) {
    iVar1 = 0;
    do {
      if (param_1 == *(int *)(lt_rx_8x_baud_rate + iVar1 * 0x10)) {
        *(uint *)(iVar2 + 0x70) =
             *(uint *)(iVar2 + 0x70) | *(uint *)(lt_rx_8x_baud_rate + iVar1 * 0x10 + 8);
        iVar1 = *(int *)(lt_rx_8x_baud_rate + iVar1 * 0x10 + 0xc);
LAB_00016a9c:
        *(uint *)(iVar2 + 0x74) = iVar1 - 1U | *(uint *)(iVar2 + 0x74);
        return 0;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 != 0xd);
  }
  else if (param_2 == 2) {
    iVar1 = 0;
    do {
      if (param_1 == *(int *)(lt_rx_16x_baud_rate + iVar1 * 0x10)) {
        *(uint *)(iVar2 + 0x70) =
             *(uint *)(iVar2 + 0x70) | *(uint *)(lt_rx_16x_baud_rate + iVar1 * 0x10 + 8);
        iVar1 = *(int *)(lt_rx_16x_baud_rate + iVar1 * 0x10 + 0xc);
        goto LAB_00016a9c;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 != 0xd);
  }
  else {
    iVar1 = 0;
    if (param_2 != 0) {
      return 0xf;
    }
    do {
      if (param_1 == (&lt_tx_baud_rate)[iVar1 * 4]) {
        *(uint *)(iVar2 + 0x70) = *(uint *)(iVar2 + 0x70) | *(uint *)(&DAT_0001a1b0 + iVar1 * 0x10);
        *(uint *)(iVar2 + 0x74) = *(uint *)(iVar2 + 0x74) | *(uint *)(&DAT_0001a1b4 + iVar1 * 0x10);
        return 0;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 != 0xd);
  }
  return 0x10;
}



/* ---------------------------------------------------------------- */
/* suart_mcasp_config @ 00016b2c  (320 bytes) */

void suart_mcasp_config(int param_1,undefined4 param_2,undefined4 param_3,uint param_4,
                       undefined4 param_5)

{
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(undefined4 *)(param_1 + 0x60) = 0;
  *(undefined4 *)(param_1 + 0xa0) = 0;
  if (param_4 < 2) {
    *(undefined4 *)(param_1 + 100) = 0xff;
    *(undefined4 *)(param_1 + 0x68) = 0xa038;
  }
  if (param_4 == 2) {
    *(undefined4 *)(param_1 + 100) = 0xffff;
    *(undefined4 *)(param_1 + 0x68) = 0xa078;
  }
  *(undefined4 *)(param_1 + 0x6c) = 2;
  *(undefined4 *)(param_1 + 0x70) = 0xa0;
  *(undefined4 *)(param_1 + 0x74) = 0x8000;
  suart_mcasp_rx_baud_set(param_3,param_4,param_5,0xa0,param_4);
  *(undefined4 *)(param_1 + 0x78) = 1;
  *(undefined4 *)(param_1 + 0x7c) = 2;
  *(undefined4 *)(param_1 + 0x88) = 0xff0008;
  *(undefined4 *)(param_1 + 0xa4) = 0xffff;
  *(undefined4 *)(param_1 + 0xa8) = 0x2078;
  *(undefined4 *)(param_1 + 0xac) = 2;
  *(undefined4 *)(param_1 + 0xb0) = 0xe0;
  *(undefined4 *)(param_1 + 0xb4) = 0x8000;
  suart_mcasp_tx_baud_set(param_2,param_5);
  *(undefined4 *)(param_1 + 0xb8) = 1;
  *(undefined4 *)(param_1 + 0xbc) = 2;
  *(undefined4 *)(param_1 + 200) = 0xff0008;
  *(undefined4 *)(param_1 + 0x180) = 0xc;
  *(undefined4 *)(param_1 + 0x184) = 0xc;
  *(undefined4 *)(param_1 + 0x188) = 0xc;
  *(undefined4 *)(param_1 + 0x18c) = 0xc;
  *(undefined4 *)(param_1 + 400) = 0xc;
  *(undefined4 *)(param_1 + 0x194) = 0xc;
  *(undefined4 *)(param_1 + 0x198) = 0xc;
  *(undefined4 *)(param_1 + 0x19c) = 0xc;
  *(undefined4 *)(param_1 + 0x1a0) = 0xc;
  *(undefined4 *)(param_1 + 0x1a4) = 0xc;
  *(undefined4 *)(param_1 + 0x1a8) = 0xc;
  *(undefined4 *)(param_1 + 0x1ac) = 0xc;
  *(undefined4 *)(param_1 + 0x1b0) = 0xc;
  *(undefined4 *)(param_1 + 0x1b4) = 0xc;
  *(undefined4 *)(param_1 + 0x1b8) = 0xc;
  *(undefined4 *)(param_1 + 0x1bc) = 0xc;
  *(undefined4 *)(param_1 + 0x10) = 0x10018;
  *(undefined4 *)(param_1 + 0x18) = 0xffff;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0xfc010018;
  *(undefined4 *)(param_1 + 0x18) = 0xffff;
  *(undefined4 *)(param_1 + 0x50) = 0;
  *(undefined4 *)(param_1 + 0x4c) = 0;
  *(undefined4 *)(param_1 + 0x48) = 0;
  *(undefined4 *)(param_1 + 0xc0) = 0xffff;
  *(undefined4 *)(param_1 + 0x80) = 0xffff;
  return;
}



/* ---------------------------------------------------------------- */
/* suart_asp_baud_set @ 00016c84  (60 bytes) */

int suart_asp_baud_set(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  
  suart_mcasp_tx_baud_set(param_1,param_4);
  sVar1 = suart_mcasp_rx_baud_set(param_2,param_3,param_4);
  return (int)sVar1;
}



/* ---------------------------------------------------------------- */
/* suart_asp_serializer_deactivate @ 00016cc0  (44 bytes) */

undefined4 suart_asp_serializer_deactivate(uint param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_1 < 0x10) {
    *(undefined4 *)(*(int *)(param_2 + 4) + 0x180 + param_1 * 4) = 0xc;
    uVar1 = 0;
  }
  else {
    uVar1 = 0x14;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* suart_mcasp_psc_enable @ 00016cec  (100 bytes) */

void suart_mcasp_psc_enable(int param_1)

{
  do {
  } while ((*(uint *)(param_1 + 0x128) & 1) != 0);
  if ((*(uint *)(param_1 + 0x81c) & 0x3f) == 3) {
    return;
  }
  *(uint *)(param_1 + 0xa1c) = *(uint *)(param_1 + 0xa1c) & 0xffffffe0 | 3;
  *(uint *)(param_1 + 0x120) = *(uint *)(param_1 + 0x120) | 1;
  do {
  } while ((*(uint *)(param_1 + 0x128) & 1) != 0);
  do {
  } while ((*(uint *)(param_1 + 0x81c) & 0x3f) != 3);
  return;
}



/* ---------------------------------------------------------------- */
/* suart_mcasp_psc_disable @ 00016d50  (100 bytes) */

void suart_mcasp_psc_disable(int param_1)

{
  do {
  } while ((*(uint *)(param_1 + 0x128) & 1) != 0);
  if ((*(uint *)(param_1 + 0x81c) & 0x3f) == 1) {
    return;
  }
  *(uint *)(param_1 + 0xa1c) = *(uint *)(param_1 + 0xa1c) & 0xffffffe0 | 1;
  *(uint *)(param_1 + 0x120) = *(uint *)(param_1 + 0x120) | 1;
  do {
  } while ((*(uint *)(param_1 + 0x128) & 1) != 0);
  do {
  } while ((*(uint *)(param_1 + 0x81c) & 0x3f) != 1);
  return;
}



/* ---------------------------------------------------------------- */
/* pru_run @ 00016db4  (80 bytes) */

undefined4 pru_run(int param_1,int *param_2)

{
  uint *puVar1;
  
  if (param_1 == 0) {
    puVar1 = (uint *)(*param_2 + 0x7000);
  }
  else {
    if (param_1 != 1) {
      return 1;
    }
    puVar1 = (uint *)(*param_2 + 0x7800);
  }
  *puVar1 = *puVar1 | 8;
  *puVar1 = *puVar1 | 2;
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_waitForHalt @ 00016e04  (96 bytes) */

undefined4 pru_waitForHalt(int param_1,int param_2,int *param_3)

{
  uint *puVar1;
  
  if (param_1 == 0) {
    puVar1 = (uint *)(*param_3 + 0x7000);
  }
  else {
    if (param_1 != 1) {
      return 1;
    }
    puVar1 = (uint *)(*param_3 + 0x7800);
  }
  do {
    if ((*puVar1 & 0x8000) == 0) {
      return 0;
    }
    if (0 < param_2) {
      param_2 = param_2 + -1;
    }
  } while (param_2 != 0);
  return 2;
}



/* ---------------------------------------------------------------- */
/* pru_disable @ 00016e64  (144 bytes) */

void pru_disable(int *param_1)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = 0x10000;
  puVar1 = (uint *)(*param_1 + 0x7000);
  *puVar1 = *puVar1 & 0xfffffff7;
  do {
    iVar2 = iVar2 + -1;
    *puVar1 = *puVar1 & 0xfffffffd;
  } while (iVar2 != 0);
  iVar2 = 0x10000;
  do {
    iVar2 = iVar2 + -1;
    *puVar1 = 0;
  } while (iVar2 != 0);
  iVar2 = 0x10000;
  puVar1 = (uint *)(*param_1 + 0x7800);
  *puVar1 = *puVar1 & 0xfffffff7;
  do {
    iVar2 = iVar2 + -1;
    *puVar1 = *puVar1 & 0xfffffffd;
  } while (iVar2 != 0);
  iVar2 = 0x10000;
  do {
    iVar2 = iVar2 + -1;
    *puVar1 = 0;
  } while (iVar2 != 0);
  return;
}



/* ---------------------------------------------------------------- */
/* pru_enable @ 00016ef4  (148 bytes) */

undefined4 pru_enable(int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = param_2[2];
  do {
  } while ((*(uint *)(iVar1 + 0x128) & 1) != 0);
  if ((*(uint *)(iVar1 + 0x834) & 0x3f) != 3) {
    *(uint *)(iVar1 + 0xa34) = *(uint *)(iVar1 + 0xa34) & 0xffffffe0 | 3;
    *(uint *)(iVar1 + 0x120) = *(uint *)(iVar1 + 0x120) | 1;
    do {
    } while ((*(uint *)(iVar1 + 0x128) & 1) != 0);
    do {
    } while ((*(uint *)(iVar1 + 0x834) & 0x3f) != 3);
  }
  if (param_1 == 0) {
    *(undefined4 *)(*param_2 + 0x7000) = 0;
  }
  else if (param_1 == 1) {
    *(undefined4 *)(*param_2 + 0x7800) = 0;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_load @ 00016f88  (108 bytes) */

undefined4 pru_load(int param_1,int param_2,uint param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  if (param_1 == 0) {
    iVar3 = *param_4 + 0x8000;
  }
  else {
    if (param_1 != 1) {
      return 1;
    }
    iVar3 = *param_4 + 0xc000;
  }
  pru_enable(param_1);
  uVar1 = 0;
  iVar2 = 0;
  while (bVar4 = uVar1 < param_3, uVar1 = uVar1 + 1, bVar4) {
    *(undefined4 *)(iVar3 + iVar2) = *(undefined4 *)(param_2 + iVar2);
    iVar2 = iVar2 + 4;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_ram_write_data @ 00016ff4  (60 bytes) */

undefined4 pru_ram_write_data(int param_1,int param_2,uint param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = *param_4;
  for (uVar1 = 0; (uVar1 & 0xffff) < param_3; uVar1 = uVar1 + 1) {
    *(undefined1 *)(iVar2 + param_1 + uVar1) = *(undefined1 *)(param_2 + uVar1);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_ram_read_data @ 00017030  (60 bytes) */

undefined4 pru_ram_read_data(int param_1,int param_2,uint param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = *param_4;
  for (uVar1 = 0; (uVar1 & 0xffff) < param_3; uVar1 = uVar1 + 1) {
    *(undefined1 *)(param_2 + uVar1) = *(undefined1 *)(iVar2 + param_1 + uVar1);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_ram_write_data_4byte @ 0001706c  (80 bytes) */

undefined4 pru_ram_write_data_4byte(int param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  
  iVar2 = 0;
  sVar1 = 0;
  while (sVar1 < param_3) {
    *(undefined4 *)(iVar2 + param_1) = *(undefined4 *)(param_2 + iVar2);
    iVar2 = iVar2 + 4;
    sVar1 = sVar1 + 1;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* pru_ram_read_data_4byte @ 000170bc  (80 bytes) */

undefined4 pru_ram_read_data_4byte(int param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  
  iVar2 = 0;
  sVar1 = 0;
  while (sVar1 < param_3) {
    *(undefined4 *)(param_2 + iVar2) = *(undefined4 *)(iVar2 + param_1);
    iVar2 = iVar2 + 4;
    sVar1 = sVar1 + 1;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* omapl_pru_suart_remove @ 0001710c  (368 bytes) */

undefined4 omapl_pru_suart_remove(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *local_38 [5];
  
  iVar6 = param_1 + 8;
  iVar1 = dev_get_drvdata(iVar6);
  if (*(int *)(param_1 + 0x50) == 0) {
    uVar2 = dev_driver_string(iVar6);
    printk("<3>%s %s: no platform data provided for pru!\n",uVar2,*(undefined4 *)(param_1 + 0x10));
    uVar2 = 0xffffffed;
  }
  else {
    dev_set_drvdata(iVar6,0);
    iVar5 = 0;
    uVar2 = 0;
    do {
      piVar3 = (int *)platform_get_resource(param_1,0x200,iVar5);
      local_38[iVar5] = piVar3;
      iVar5 = iVar5 + 1;
      if (piVar3 == (int *)0x0) {
        uVar4 = dev_driver_string(iVar6);
        uVar2 = 0xffffffed;
        printk("<3>%s %s: unable to get pru memory resources!\n",uVar4,
               *(undefined4 *)(param_1 + 0x10));
      }
    } while (iVar5 != 4);
    release_firmware(*(undefined4 *)(iVar1 + 0x160));
    clk_put(*(undefined4 *)(iVar1 + 0x15c));
    clk_put(*(undefined4 *)(iVar1 + 0x158));
    pru_mcasp_deinit();
    clk_disable(*(undefined4 *)(iVar1 + 0x15c));
    pru_softuart_deinit();
    clk_disable(*(undefined4 *)(iVar1 + 0x158));
    davinci_iounmap(*(undefined4 *)(iVar1 + 0x124));
    davinci_iounmap(*(undefined4 *)(iVar1 + 0x120));
    davinci_iounmap(*(undefined4 *)(iVar1 + 0x128));
    davinci_iounmap(*(undefined4 *)(iVar1 + 300));
    __release_region(&iomem_resource,*local_38[0],(local_38[0][1] + 1) - *local_38[0]);
    __release_region(&iomem_resource,*local_38[1],(local_38[1][1] + 1) - *local_38[1]);
    __release_region(&iomem_resource,*local_38[2],(local_38[2][1] + 1) - *local_38[2]);
    __release_region(&iomem_resource,*local_38[3],(local_38[3][1] + 1) - *local_38[3]);
    kfree(iVar1);
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* omapl_pru_suart_probe @ 00017288  (2148 bytes) */

undefined4 omapl_pru_suart_probe(int param_1)

{
  short sVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  void *__dest;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_4c;
  int *local_44 [6];
  
  if (*(int *)(param_1 + 0x50) == 0) {
    uVar2 = dev_driver_string(param_1 + 8);
    printk("<3>%s %s: no platform data provided for pru!\n",uVar2,*(undefined4 *)(param_1 + 0x10));
    return 0xffffffed;
  }
  soft_uart = kmem_cache_alloc(0x26858,0x80d0);
  if (soft_uart == 0) {
    return 0xfffffff4;
  }
  iVar6 = 0;
  do {
    piVar3 = (int *)platform_get_resource(param_1,0x200,iVar6);
    if (piVar3 == (int *)0x0) {
      uVar2 = dev_driver_string(param_1 + 8);
      printk("<3>%s %s: unable to get pru memory resources!\n",uVar2,*(undefined4 *)(param_1 + 0x10)
            );
      uVar2 = 0xffffffed;
      goto LAB_00017ad4;
    }
    local_44[iVar6] = piVar3;
    iVar6 = iVar6 + 1;
  } while (iVar6 != 5);
  iVar6 = __request_region(&iomem_resource,*local_44[0],(local_44[0][1] + 1) - *local_44[0],
                           *(undefined4 *)(param_1 + 0x10),0);
  if (iVar6 == 0) {
    uVar2 = dev_driver_string(param_1 + 8);
    printk("<3>%s %s: pru memory region already claimed!\n",uVar2,*(undefined4 *)(param_1 + 0x10));
    uVar2 = 0xfffffff0;
    goto LAB_00017ad4;
  }
  iVar6 = __request_region(&iomem_resource,*local_44[1],(local_44[1][1] + 1) - *local_44[1],
                           *(undefined4 *)(param_1 + 0x10),0);
  if (iVar6 == 0) {
    uVar2 = dev_driver_string(param_1 + 8);
    printk("<3>%s %s: mcasp memory region already claimed!\n",uVar2,*(undefined4 *)(param_1 + 0x10))
    ;
    uVar2 = 0xfffffff0;
  }
  else {
    iVar6 = __request_region(&iomem_resource,*local_44[2],(local_44[2][1] + 1) - *local_44[2],
                             *(undefined4 *)(param_1 + 0x10),0);
    if (iVar6 == 0) {
      uVar2 = dev_driver_string(param_1 + 8);
      printk("<3>%s %s: psc0 memory region already claimed!\n",uVar2,*(undefined4 *)(param_1 + 0x10)
            );
      uVar2 = 0xfffffff0;
    }
    else {
      iVar4 = __request_region(&iomem_resource,*local_44[3],(local_44[3][1] + 1) - *local_44[3],
                               *(undefined4 *)(param_1 + 0x10),0);
      iVar6 = soft_uart;
      if (iVar4 == 0) {
        uVar2 = dev_driver_string(param_1 + 8);
        printk("<3>%s %s: psc1 memory region already claimed!\n",uVar2,
               *(undefined4 *)(param_1 + 0x10));
        uVar2 = 0xfffffff0;
      }
      else {
        uVar2 = davinci_ioremap(*local_44[0],(local_44[0][1] + 1) - *local_44[0],0);
        *(undefined4 *)(iVar6 + 0x120) = uVar2;
        iVar6 = soft_uart;
        if (*(int *)(soft_uart + 0x120) == 0) {
          uVar2 = dev_driver_string(param_1 + 8);
          printk("<3>%s %s: ioremap failed\n",uVar2,*(undefined4 *)(param_1 + 0x10));
          uVar2 = 0xfffffff4;
        }
        else {
          uVar2 = davinci_ioremap(*local_44[1],(local_44[1][1] + 1) - *local_44[1],0);
          *(undefined4 *)(iVar6 + 0x124) = uVar2;
          iVar6 = soft_uart;
          if (*(int *)(soft_uart + 0x124) == 0) {
            uVar2 = dev_driver_string(param_1 + 8);
            printk("<3>%s %s: ioremap failed\n",uVar2,*(undefined4 *)(param_1 + 0x10));
            uVar2 = 0xfffffff4;
          }
          else {
            uVar2 = davinci_ioremap(*local_44[2],(local_44[2][1] + 1) - *local_44[2],0);
            *(undefined4 *)(iVar6 + 0x128) = uVar2;
            iVar6 = soft_uart;
            if (*(int *)(soft_uart + 0x128) == 0) {
              uVar2 = dev_driver_string(param_1 + 8);
              printk("<3>%s %s: ioremap failed\n",uVar2,*(undefined4 *)(param_1 + 0x10));
              uVar2 = 0xfffffff4;
            }
            else {
              uVar2 = davinci_ioremap(*local_44[3],(local_44[3][1] + 1) - *local_44[3],0);
              *(undefined4 *)(iVar6 + 300) = uVar2;
              if (*(int *)(soft_uart + 300) == 0) {
                uVar2 = dev_driver_string(param_1 + 8);
                printk("<3>%s %s: ioremap failed\n",uVar2,*(undefined4 *)(param_1 + 0x10));
                uVar2 = 0xfffffff4;
              }
              else {
                *(undefined4 *)(soft_uart + 0x130) = 0xfec14000;
                iVar6 = soft_uart;
                iVar4 = param_1 + 8;
                if (*(int *)(soft_uart + 0x130) == 0) {
                  uVar2 = dev_driver_string();
                  printk("<3>%s %s: ioremap failed\n",uVar2,*(undefined4 *)(param_1 + 0x10));
                  uVar2 = 0xfffffff4;
                }
                else {
                  uVar2 = clk_get(iVar4,"pru_ck");
                  *(undefined4 *)(iVar6 + 0x158) = uVar2;
                  iVar6 = soft_uart;
                  if (0xfffff000 < *(uint *)(soft_uart + 0x158)) {
                    uVar2 = dev_driver_string(iVar4);
                    printk("<3>%s %s: no clock available: pru_ck\n",uVar2,
                           *(undefined4 *)(param_1 + 0x10));
                    uVar2 = *(undefined4 *)(soft_uart + 0x158);
                    *(undefined4 *)(soft_uart + 0x158) = 0;
                    goto LAB_00017a5c;
                  }
                  uVar2 = clk_get_rate();
                  *(undefined4 *)(iVar6 + 0x11d8) = uVar2;
                  iVar6 = soft_uart;
                  uVar2 = clk_get(0,"mcasp_pru");
                  *(undefined4 *)(iVar6 + 0x15c) = uVar2;
                  iVar6 = soft_uart;
                  if (*(uint *)(soft_uart + 0x15c) < 0xfffff001) {
                    uVar2 = clk_get_rate();
                    *(undefined4 *)(iVar6 + 0x11dc) = uVar2;
                    clk_enable(*(undefined4 *)(soft_uart + 0x15c));
                    clk_enable(*(undefined4 *)(soft_uart + 0x158));
                    iVar6 = request_firmware(soft_uart + 0x160,"PRU_SUART.bin",iVar4);
                    if (iVar6 == 0) {
                      __dest = (void *)__kmalloc(**(undefined4 **)(soft_uart + 0x160),0xd0);
                      memcpy(__dest,(void *)(*(size_t **)(soft_uart + 0x160))[1],
                             **(size_t **)(soft_uart + 0x160));
                      dma_phys_addr = *local_44[4];
                      dma_vaddr_buff =
                           davinci_ioremap(*local_44[4],(local_44[4][1] + 1) - *local_44[4],0);
                      if (dma_vaddr_buff == 0) {
                        printk("<3>suart_err: Failed to allocate shared ram.\n");
                        uVar2 = 0xfffffff2;
                      }
                      else {
                        *(int *)(soft_uart + 0x134) = dma_phys_addr;
                        *(int *)(soft_uart + 0x138) = dma_vaddr_buff;
                        iVar6 = soft_uart;
                        uVar2 = __aeabi_uidiv(*(undefined4 *)(soft_uart + 0x11d8),1000000);
                        *(undefined4 *)(iVar6 + 0x13c) = uVar2;
                        sVar1 = pru_softuart_init(0x1c200,0x1c200,1,__dest,
                                                  **(undefined4 **)(soft_uart + 0x160),
                                                  soft_uart + 0x120);
                        if (sVar1 == 0) {
                          kfree(__dest);
                          sVar1 = 1;
                          iVar6 = 0;
                          local_4c = 0;
                          do {
                            iVar7 = iVar6 * 0x90;
                            *(undefined1 *)(soft_uart + iVar7 + 0x22) = 2;
                            *(undefined4 *)(soft_uart + iVar7 + 100) = 0x90000000;
                            *(int *)(soft_uart + iVar7 + 0x80) = *local_44[1];
                            *(int *)(soft_uart + iVar7 + 4) = soft_uart + 0x120;
                            *(undefined4 *)(soft_uart + iVar7 + 0x70) = 0x5b;
                            iVar8 = soft_uart;
                            uVar2 = platform_get_irq(param_1,iVar6);
                            iVar5 = iVar6 * 9 + 1;
                            *(undefined4 *)(iVar8 + iVar5 * 0x10) = uVar2;
                            *(int *)(soft_uart + iVar7 + 0x84) = iVar4;
                            *(undefined4 *)(soft_uart + iVar5 * 0x10 + 4) = 0x80;
                            *(undefined4 *)(soft_uart + iVar7 + 0x18) =
                                 *(undefined4 *)(soft_uart + 0x11dc);
                            *(undefined4 *)(soft_uart + iVar7 + 0x1c) = 0xf;
                            *(undefined4 *)(soft_uart + 0x11e0) = 0xf;
                            *(undefined4 *)(soft_uart + iVar7 + 0x78) = 1;
                            *(int *)(soft_uart + iVar7 + 0x7c) = iVar6;
                            *(short *)(iVar6 * 10 + soft_uart + 0x164) = sVar1;
                            iVar8 = iVar6 * 0x12 + 1;
                            *(undefined4 *)(soft_uart + iVar8 * 8) = 0;
                            *(undefined4 *)(soft_uart + (iVar6 + 0x66) * 4) = 0;
                            *(undefined4 *)(soft_uart + (iVar6 + 0x47a) * 4) = 0;
                            iVar5 = iVar6 * 0xc;
                            *(int *)(soft_uart + iVar5 + 0x1a0) = soft_uart + 0x1d0 + local_4c;
                            *(int *)(soft_uart + iVar5 + 0x1b8) = soft_uart + 0x9d0 + local_4c;
                            *(int *)(soft_uart + iVar6 * 0x10 + 0x178) = dma_vaddr_buff + local_4c;
                            *(int *)(soft_uart + iVar6 * 0x10 + 0x17c) =
                                 dma_vaddr_buff + local_4c + 0x200;
                            *(int *)(soft_uart + (iVar6 + 0x18) * 0x10) = local_4c + dma_phys_addr;
                            *(int *)(soft_uart + (iVar6 + 0x18) * 0x10 + 4) =
                                 local_4c + 0x200 + dma_phys_addr;
                            *(undefined4 *)(soft_uart + iVar8 * 8 + 4) = 0;
                            iVar6 = iVar6 + 1;
                            iVar5 = soft_uart + iVar5;
                            memset((void *)(iVar5 + 0x140),0,0xc);
                            *(int *)(iVar5 + 0x148) = iVar5 + 0x144;
                            *(undefined4 *)(iVar5 + 0x140) = 1;
                            *(int *)(iVar5 + 0x144) = iVar5 + 0x144;
                            sVar1 = sVar1 + 1;
                            local_4c = local_4c + 0x400;
                          } while (iVar6 != 2);
                          dev_set_drvdata(iVar4,soft_uart);
                          return 0;
                        }
                        uVar2 = dev_driver_string(iVar4);
                        printk("<3>%s %s: pru init error\n",uVar2,*(undefined4 *)(param_1 + 0x10));
                        kfree(__dest);
                        uVar2 = 0xffffffed;
                        release_firmware(*(undefined4 *)(soft_uart + 0x160));
                      }
                    }
                    else {
                      uVar2 = dev_driver_string(iVar4);
                      printk("<3>%s %s: can\'t load firmware\n",uVar2,
                             *(undefined4 *)(param_1 + 0x10));
                      uVar2 = 0xffffffed;
                    }
                    clk_put(*(undefined4 *)(soft_uart + 0x15c));
                  }
                  else {
                    uVar2 = dev_driver_string(iVar4);
                    printk("<3>%s %s: no clock available: mcasp\n",uVar2,
                           *(undefined4 *)(param_1 + 0x10));
                    uVar2 = *(undefined4 *)(soft_uart + 0x15c);
                    *(undefined4 *)(soft_uart + 0x15c) = 0;
                  }
                  clk_put(*(undefined4 *)(soft_uart + 0x158));
                }
                davinci_iounmap(*(undefined4 *)(soft_uart + 300));
              }
              davinci_iounmap(*(undefined4 *)(soft_uart + 0x128));
            }
LAB_00017a5c:
            davinci_iounmap(*(undefined4 *)(soft_uart + 0x124));
          }
          davinci_iounmap(*(undefined4 *)(soft_uart + 0x120));
        }
        __release_region(&iomem_resource,*local_44[3],(local_44[3][1] + 1) - *local_44[3]);
      }
      __release_region(&iomem_resource,*local_44[2],(local_44[2][1] + 1) - *local_44[2]);
    }
    __release_region(&iomem_resource,*local_44[1],(local_44[1][1] + 1) - *local_44[1]);
  }
  __release_region(&iomem_resource,*local_44[0],(local_44[0][1] + 1) - *local_44[0]);
LAB_00017ad4:
  kfree(soft_uart);
  return uVar2;
}



