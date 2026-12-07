/* d_iic.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* IicPortDisable @ 00010000  (100 bytes) */

void IicPortDisable(uint param_1)

{
  DAT_0001e114 = DAT_0001e114 & ~(byte)(1 << (param_1 & 0xff));
  if (param_1 != 4) {
    *(undefined4 *)((&pgprot_user)[param_1 * 9] + 8) = *(undefined4 *)(memcmp + param_1 * 0x24);
  }
  **(uint **)(davinci_iounmap + param_1 * 0x24) =
       **(uint **)(davinci_iounmap + param_1 * 0x24) | *(uint *)(&param_get_charp + param_1 * 0x24);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 0001006c  (20 bytes) */

undefined4 Device1Write(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  return param_3;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 00010080  (132 bytes) */

void cleanup_module(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  hrtimer_cancel(&Device1Timer);
  iVar1 = (int)pIic;
  iVar3 = 0;
  pIic = IicDefault;
  do {
    iVar2 = ((uint)(iVar1 + iVar3) >> 0xc) - 0xc0000;
    *(uint *)(mem_map + iVar2 * 0x20) = *(uint *)(mem_map + iVar2 * 0x20) & 0xfffffbff;
    iVar3 = iVar3 + 0x1000;
  } while (iVar3 != 0xb000);
  kfree(kmalloc_ptr);
  misc_deregister(Device1);
  davinci_iounmap(GpioBase);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Mmap @ 0001011c  (80 bytes) */

undefined4 Device1Mmap(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = remap_pfn_range(param_2,*(int *)(param_2 + 4),pIic >> 0xc,
                          *(int *)(param_2 + 8) - *(int *)(param_2 + 4),pgprot_user | 0x180);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = 0xfffffff5;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* Device1Ioctl @ 00010174  (768 bytes) */

undefined4 Device1Ioctl(undefined4 param_1,undefined4 param_2,uint param_3,char *param_4)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  undefined1 uVar6;
  int iVar7;
  char *pcVar8;
  byte *pbVar9;
  byte *pbVar10;
  
  if (param_3 == 0xc02c6906) {
    cVar5 = *param_4;
    memcpy(IicStrings + cVar5 * 0x2c,param_4,0x2c);
    IicPort[cVar5 * 100 + 10] = 0xe;
  }
  else if (param_3 < 0xc02c6906) {
    if (param_3 == 0xc00c6902) {
      puVar2 = IicPort;
      pbVar9 = (byte *)(pIic + 0xa670);
      iVar4 = 0;
      pcVar8 = param_4;
      pbVar10 = pbVar9;
      do {
        if (param_4[iVar4] == 'x') {
          if (*(char *)((int)&IicConfigured + iVar4) == '\0') {
            *(undefined1 *)((int)&IicConfigured + iVar4) = 1;
            *(char *)((int)&IicPortType + iVar4) = param_4[iVar4 + 4];
            puVar2[10] = 1;
          }
          else if ((puVar2[8] != '\0') && ((uint)(byte)puVar2[0xf] != (int)pcVar8[8])) {
            puVar2[0xf] = pcVar8[8];
            puVar2[9] = 1;
            *pbVar10 = *pbVar10 & 0xf7;
            uVar6 = 0xe;
            goto LAB_00010280;
          }
        }
        else {
          *pbVar9 = *pbVar9 & 0xf7;
          if (*(char *)((int)&IicConfigured + iVar4) != '\0') {
            *(undefined1 *)((int)&IicConfigured + iVar4) = 0;
            uVar6 = 0x16;
LAB_00010280:
            puVar2[10] = uVar6;
          }
        }
        iVar4 = iVar4 + 1;
        puVar2 = puVar2 + 100;
        pbVar9 = pbVar9 + 1;
        pbVar10 = pbVar10 + 1;
        pcVar8 = pcVar8 + 1;
      } while (iVar4 != 4);
    }
  }
  else if (param_3 == 0xc03c6903) {
    cVar5 = *param_4;
    iVar4 = cVar5 * 0x2c;
    memcpy(param_4 + 6,IicStrings + iVar4 + 6,9);
    memcpy(param_4 + 0xf,IicStrings + iVar4 + 0xf,9);
    *(undefined1 *)(pIic + cVar5 + 0xa674) = 0;
  }
  else if (param_3 == 0xc04c6905) {
    iVar4 = (int)param_4[4];
    if (IicPort[iVar4 * 100 + 0xd] == -1) {
      *(undefined4 *)(IicPort + iVar4 * 100) = 4;
    }
    iVar3 = iVar4 * 100;
    iVar7 = *(int *)(IicPort + iVar3);
    if (iVar7 != 1 && iVar7 != 8) {
      if (iVar7 == 4) {
        IicPort[iVar3 + 0xd] = param_4[5];
        *(undefined2 *)(IicPort + iVar3 + 6) = *(undefined2 *)(param_4 + 6);
        IicPort[iVar3 + 0x21] = param_4[8];
        cVar1 = param_4[0x29];
        cVar5 = param_4[0x29];
        if (cVar1 < '\0') {
          cVar5 = -cVar5;
        }
        IicPort[iVar3 + 0x1f] = cVar5;
        *(bool *)(iVar3 + 0x1d7b2) = cVar1 < '\0';
        if (0x20 < (byte)IicPort[iVar4 * 100 + 0x21]) {
          IicPort[iVar4 * 100 + 0x21] = 0x20;
        }
        if (0x20 < (byte)IicPort[iVar4 * 100 + 0x1f]) {
          IicPort[iVar4 * 100 + 0x1f] = 0x20;
        }
        iVar4 = iVar4 * 100;
        memcpy(IicPort + iVar4 + 0x43,param_4 + 9,(uint)(byte)IicPort[iVar4 + 0x21]);
        __memzero(iVar4 + 0x1d7b7,0x20);
        *(undefined4 *)(IicPort + iVar4) = 8;
      }
      else {
        if (iVar7 == 0) {
          memcpy(param_4 + 0x2a,IicPort + iVar3 + 0x23,(uint)(byte)IicPort[iVar3 + 0x1f]);
          param_4[0] = '\0';
          param_4[1] = '\0';
          param_4[2] = '\0';
          param_4[3] = '\0';
        }
        else {
          param_4[0] = '\x02';
          param_4[1] = '\0';
          param_4[2] = '\0';
          param_4[3] = '\0';
        }
        *(undefined4 *)(IicPort + iVar4 * 100) = 4;
      }
    }
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* IicPortReceive @ 0001049c  (160 bytes) */

undefined4 IicPortReceive(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  char cVar3;
  
  if ((&DAT_0001e08b)[param_1 * 0x2c] != '\0') {
    return 1;
  }
  __memzero(param_2,0x20);
  cVar3 = '\0';
  while( true ) {
    iVar1 = (int)cVar3;
    cVar3 = cVar3 + '\x01';
    if ((int)(uint)(byte)IicPort[param_1 * 100 + 0x1f] <= iVar1) break;
    *(undefined *)(param_2 + iVar1) = (&DAT_0001e065)[param_1 * 0x2c + iVar1];
  }
  if (*(char *)(param_1 * 0x2c + 0x1e08d) == '\0') {
    uVar2 = 0;
  }
  else {
    uVar2 = 2;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 00010544  (140 bytes) */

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
  puVar5 = IicPort;
  uVar2 = 5;
  iVar3 = 0;
  while( true ) {
    __maxlen = 4;
    __format = "%2u ";
    if (3 < iVar3 || param_3 <= uVar2) break;
    if (iVar3 == 3) {
      __maxlen = 5;
      __format = "%2u\r";
      bVar1 = IicPort[0x136];
    }
    else {
      bVar1 = puVar5[10];
    }
    uVar2 = snprintf((char *)(param_2 + iVar4),__maxlen,__format,(uint)bVar1);
    iVar3 = iVar3 + 1;
    iVar4 = iVar4 + uVar2;
    param_3 = param_3 - uVar2;
    puVar5 = puVar5 + 100;
  }
  return iVar4;
}



/* ---------------------------------------------------------------- */
/* SetGpio @ 000105e0  (200 bytes) */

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
LAB_0001068c:
      *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
      *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
      return;
    }
    if (*(uint *)(MuxRegMap + iVar2 * 0x10) == param_1) {
      iVar3 = (uint)*(ushort *)(MuxRegMap + iVar2 * 0x10 + 4) * 4 + 0x120;
      uVar4 = *(uint *)(da8xx_syscfg0_base + iVar3) & *(uint *)(MuxRegMap + iVar2 * 0x10 + 8);
      *(uint *)(da8xx_syscfg0_base + iVar3) = uVar4;
      *(uint *)(iVar1 + iVar3) = uVar4 | *(uint *)(MuxRegMap + iVar2 * 0x10 + 0xc);
      goto LAB_0001068c;
    }
    iVar2 = iVar2 + 1;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* IicPortSend @ 000106bc  (196 bytes) */

undefined4 IicPortSend(int param_1)

{
  int iVar1;
  byte bVar2;
  undefined1 uVar3;
  char cVar4;
  
  bVar2 = IicPort[param_1 * 100 + 0x21];
  (&IicCtrl)[param_1 * 0x2c] = IicPort[param_1 * 100 + 0x43];
  cVar4 = '\x01';
  while( true ) {
    iVar1 = (int)cVar4;
    cVar4 = cVar4 + '\x01';
    if ((int)(uint)bVar2 <= iVar1) break;
    (&IicCtrl)[iVar1 + param_1 * 0x2c] = IicPort[param_1 * 100 + iVar1 + 0x43];
  }
  iVar1 = param_1 * 0x2c;
  uVar3 = IicPort[param_1 * 100 + 0x1f];
  *(byte *)(iVar1 + 0x1e086) = bVar2 - 1;
  *(undefined1 *)(iVar1 + 0x1e085) = uVar3;
  *(char *)(iVar1 + 0x1e08e) = (char)param_1;
  (&DAT_0001e08b)[iVar1] = 1;
  *(undefined1 *)(iVar1 + 0x1e08d) = 0;
  *(undefined1 *)(iVar1 + 0x1e087) = 1;
  iic_fiq_start_transfer(0x32,1);
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device1TimerInterrupt1 @ 00010788  (3004 bytes) */

undefined4 Device1TimerInterrupt1(int param_1)

{
  char cVar1;
  byte bVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 extraout_r1;
  short sVar7;
  byte *pbVar8;
  undefined1 uVar9;
  ushort uVar10;
  undefined4 uVar11;
  undefined1 *puVar12;
  uint uVar13;
  undefined1 *puVar14;
  int iVar15;
  bool bVar16;
  int local_68;
  undefined4 *local_64;
  int local_60;
  undefined *local_5c;
  undefined4 local_58;
  undefined4 uStack_54;
  char local_50 [36];
  
  uVar3 = Device1Time._4_4_;
  uVar11 = (undefined4)Device1Time;
  (**(code **)(*(int *)(param_1 + 0x24) + 0x18))(&local_58);
  hrtimer_forward(param_1,extraout_r1,local_58,uStack_54,uVar11,uVar3);
  uVar13 = 0;
  puVar12 = IicPort;
  puVar14 = IicStrings;
  local_64 = &IicPortPin;
  local_5c = &IicCtrl;
  iVar15 = 0;
  local_68 = 0;
  local_60 = 0;
  do {
    uVar4 = uVar13 & 0xff;
    switch(puVar12[10]) {
    case 0:
      *(undefined1 *)(pIic + uVar13 + 0xa670) = 0;
      break;
    case 1:
      __memzero(uVar13 * 0x2c + 0x1d932,9);
      __memzero(uVar13 * 0x2c + 0x1d93b,9);
      goto LAB_000108b4;
    case 2:
      IicPortDisable(uVar4);
LAB_000108b4:
      uVar9 = 3;
      goto LAB_000112dc;
    case 3:
      SetGpio(local_64[3]);
      *(undefined4 *)(*(int *)((int)&pgprot_user + local_68) + 0xc) = local_64[2];
      *(undefined4 *)(local_64[4] + 8) = local_64[5];
      *(undefined4 *)(local_64[7] + 8) = local_64[8];
      **(uint **)((int)&pgprot_user + local_68) =
           **(uint **)((int)&pgprot_user + local_68) & ~local_64[2];
      *(uint *)local_64[4] = *(uint *)local_64[4] & ~local_64[5];
      *(uint *)local_64[7] = *(uint *)local_64[7] & ~local_64[8];
      local_5c[0x23] = 1;
      DAT_0001e114 = DAT_0001e114 | (byte)(1 << (uVar13 & 0xff));
LAB_00010da4:
      memcpy(IicPort + iVar15,IicPortDefault,100);
      *(undefined2 *)(IicPort + iVar15 + 4) = 0;
      uVar9 = 4;
      goto LAB_000112dc;
    case 4:
      puVar12[0x43] = 0x4c;
      puVar12[0x45] = 0x60;
      puVar12[0x21] = 3;
      *(undefined2 *)(IicPort + iVar15 + 4) = 0;
      puVar12[0xd] = 1;
      puVar12[10] = 5;
      puVar12[0x44] = 1;
      puVar12[0x46] = 0;
      puVar12[0x1f] = 1;
      *(undefined2 *)(IicPort + iVar15 + 6) = 0;
      break;
    case 5:
      IicPortSend();
      *(undefined2 *)(IicPort + iVar15 + 4) = 0;
      uVar9 = 6;
      goto LAB_000112dc;
    case 6:
      iVar5 = IicPortReceive(uVar4,local_50);
      if (iVar5 != 1) {
        if (local_50[0] == '`') {
          memcpy(IicStrings + uVar13 * 0x2c + 6,&DAT_0001189e,8);
          puVar14[0xe] = 0;
          memcpy(IicStrings + uVar13 * 0x2c + 0xf,"Temp.",8);
          iVar5 = pIic + uVar13;
          puVar14[0x17] = 0;
          *(undefined1 *)(iVar5 + 0xa674) = 1;
          *(undefined2 *)(IicPort + iVar15 + 4) = 0;
          puVar12[8] = 1;
          uVar9 = 0xd;
        }
        else {
          *(undefined2 *)(IicPort + iVar15 + 4) = 0;
          uVar9 = 7;
        }
        puVar12[10] = uVar9;
      }
      sVar7 = *(short *)(IicPort + iVar15 + 4);
      *(ushort *)(IicPort + iVar15 + 4) = sVar7 + 1U;
      if (0x18 < (ushort)(sVar7 + 1U)) {
        *(undefined2 *)(IicPort + iVar15 + 4) = 0;
        uVar9 = 7;
        goto LAB_000112dc;
      }
      break;
    case 7:
      puVar12[0x43] = puVar12[0x10];
      puVar12[0x21] = 2;
      *(undefined2 *)(IicPort + iVar15 + 4) = 0;
      puVar12[0xd] = 1;
      puVar12[10] = 8;
      puVar12[0x44] = 8;
      puVar12[0x45] = 0;
      puVar12[0x46] = 0;
      puVar12[0x1f] = 8;
      *(undefined2 *)(IicPort + iVar15 + 6) = 0;
      break;
    case 8:
      IicPortSend();
      *(undefined2 *)(IicPort + iVar15 + 4) = 0;
      uVar9 = 9;
      goto LAB_000112dc;
    case 9:
      iVar5 = IicPortReceive(uVar4,local_50);
      if (iVar5 != 1) {
        memcpy(IicStrings + uVar13 * 0x2c + 6,local_50,8);
        puVar14[0xe] = 0;
        if (local_50[0] == '\b') {
          bVar2 = puVar12[0x10];
          if (bVar2 < 0x50) {
            *(undefined2 *)(IicPort + iVar15 + 4) = 0;
            puVar12[0x10] = bVar2 + 1;
            uVar9 = 7;
          }
          else {
            cVar1 = puVar12[0x11];
            puVar12[0x11] = cVar1 + -1;
            if ((char)(cVar1 + -1) == '\0') {
              puVar12[8] = 1;
              uVar9 = 0xe;
            }
            else {
              *(undefined2 *)(IicPort + iVar15 + 4) = 0;
              puVar12[0x10] = 1;
              uVar9 = 7;
            }
          }
        }
        else {
          if (local_50[0] == '\0') {
            memcpy(IicStrings + uVar13 * 0x2c + 6,&DAT_0001189e,8);
            puVar14[0xe] = 0;
          }
          puVar12[8] = 1;
          uVar9 = 10;
        }
        puVar12[10] = uVar9;
      }
      sVar7 = *(short *)(IicPort + iVar15 + 4);
      *(ushort *)(IicPort + iVar15 + 4) = sVar7 + 1U;
      if (0x18 < (ushort)(sVar7 + 1U)) {
        printk("IIC timeout\n");
        iVar5 = pIic;
        puVar12[0x10] = 1;
LAB_00010f5c:
        pbVar8 = (byte *)(iVar5 + uVar13 + 0xa670);
        *pbVar8 = *pbVar8 & 0xef;
LAB_00010f74:
        pbVar8 = (byte *)(pIic + uVar13 + 0xa670);
        *pbVar8 = *pbVar8 & 0xf7;
        uVar9 = 0x11;
        goto LAB_000112dc;
      }
      break;
    case 10:
      puVar12[0x43] = puVar12[0x10];
      puVar12[0x44] = 0x10;
      puVar12[0x21] = 2;
      puVar12[0x1f] = 8;
      puVar12[0xd] = 1;
      *(undefined2 *)(IicPort + iVar15 + 4) = 0;
      puVar12[10] = 0xb;
      puVar12[0x45] = 0;
      puVar12[0x46] = 0;
      *(undefined2 *)(IicPort + iVar15 + 6) = 0;
      break;
    case 0xb:
      IicPortSend();
      *(undefined2 *)(IicPort + iVar15 + 4) = 0;
      uVar9 = 0xc;
      goto LAB_000112dc;
    case 0xc:
      iVar5 = IicPortReceive(uVar4,local_50);
      if (iVar5 != 1) {
        memcpy(IicStrings + uVar13 * 0x2c + 0xf,local_50,8);
        puVar14[0x17] = 0;
        if (local_50[0] == '\0') {
          memcpy(IicStrings + uVar13 * 0x2c + 0xf,"Store",8);
          puVar14[0xe] = 0;
        }
        *(undefined1 *)(pIic + uVar13 + 0xa674) = 1;
        *(undefined2 *)(IicPort + iVar15 + 4) = 0;
        puVar12[8] = 1;
        puVar12[10] = 0xd;
      }
      sVar7 = *(short *)(IicPort + iVar15 + 4);
      *(ushort *)(IicPort + iVar15 + 4) = sVar7 + 1U;
      if (0x18 < (ushort)(sVar7 + 1U)) {
        pbVar8 = (byte *)(pIic + uVar13 + 0xa670);
        *pbVar8 = *pbVar8 & 0xef;
        goto LAB_00010f74;
      }
      break;
    case 0xd:
      sVar7 = *(short *)(IicPort + iVar15 + 4);
      *(ushort *)(IicPort + iVar15 + 4) = sVar7 + 1U;
      if (499 < (ushort)(sVar7 + 1U)) goto LAB_00010da4;
      break;
    case 0xe:
      *(undefined2 *)(pIic + (uVar13 + 0x5330) * 2) = 0;
      *(undefined2 *)(pIic + (uVar13 + 0x5334) * 2) = 0;
      cVar1 = puVar14[0x18];
      if (cVar1 == '\0') {
        puVar12[10] = 0x10;
      }
      else {
        uVar11 = *(undefined4 *)(puVar14 + 0x1c);
        *(undefined2 *)(IicPort + iVar15 + 6) = 0;
        puVar12[0xd] = 1;
        puVar12[0x43] = (char)((uint)uVar11 >> 0x18);
        puVar12[0x44] = (char)((uint)uVar11 >> 0x10);
        puVar12[0x45] = (char)((uint)uVar11 >> 8);
        puVar12[0x46] = (char)uVar11;
        puVar12[0x21] = cVar1;
        puVar12[10] = 0xf;
        puVar12[0x1f] = 0;
      }
      sVar7 = 0;
      goto LAB_00011008;
    case 0xf:
      IicPortSend();
      *(undefined2 *)(IicPort + iVar15 + 4) = 0;
      uVar9 = 0x10;
      goto LAB_000112dc;
    case 0x10:
      iVar5 = IicPortReceive(uVar4,local_50);
      if (iVar5 != 1) {
        puVar12[10] = 0x11;
        if (puVar14[0x20] != '\0') {
          uVar11 = *(undefined4 *)(puVar14 + 0x24);
          puVar12[0x21] = puVar14[0x20];
          puVar12[0x44] = (char)((uint)uVar11 >> 0x10);
          puVar12[0x45] = (char)((uint)uVar11 >> 8);
          puVar12[0x43] = (char)((uint)uVar11 >> 0x18);
          puVar12[0x46] = (char)uVar11;
          cVar1 = puVar14[0x28];
          bVar16 = (char)puVar14[0x28] < '\0';
          if (bVar16) {
            puVar12[0x1f] = -cVar1;
          }
          puVar12[0x1e] = bVar16;
          if (!bVar16) {
            puVar12[0x1f] = cVar1;
          }
          iVar5 = pIic;
          puVar12[0xd] = 0xff;
          *(undefined2 *)(IicPort + iVar15 + 6) = *(undefined2 *)(IicStrings + local_60 + 2);
          *(undefined2 *)(IicPort + iVar15 + 4) = 0;
          puVar12[10] = 0x12;
          *(undefined1 *)(iVar5 + uVar13 + 0xa670) = 0;
        }
        puVar12[8] = 1;
      }
      sVar7 = *(short *)(IicPort + iVar15 + 4);
      *(ushort *)(IicPort + iVar15 + 4) = sVar7 + 1U;
      iVar5 = pIic;
      if (0x18 < (ushort)(sVar7 + 1U)) {
        *(undefined4 *)(IicPort + iVar15) = 4;
        goto LAB_00010f5c;
      }
      break;
    case 0x11:
      sVar7 = *(short *)(IicPort + iVar15 + 4);
      *(ushort *)(IicPort + iVar15 + 4) = sVar7 + 1U;
      if (((4 < (ushort)(sVar7 + 1U)) && (*(int *)(IicPort + iVar15) == 8)) &&
         (DAT_0001e115 == '\0')) {
        *(undefined4 *)(IicPort + iVar15) = 1;
        *(undefined2 *)(IicPort + iVar15 + 4) = 0;
        uVar9 = 0x12;
        goto LAB_000112dc;
      }
      break;
    case 0x12:
      IicPortSend();
      sVar7 = *(short *)(IicPort + iVar15 + 4);
      puVar12[10] = 0x13;
      sVar7 = sVar7 + 1;
LAB_00011008:
      *(short *)(IicPort + iVar15 + 4) = sVar7;
      break;
    case 0x13:
      iVar6 = IicPortReceive(uVar4,local_50);
      iVar5 = pIic;
      if (iVar6 != 1) {
        if ((byte)puVar12[0x1f] < 2) {
          puVar12[0x23] = local_50[0];
          puVar12[0x24] = 0;
          iVar6 = (uVar13 + 0x5334) * 2;
          *(char *)(iVar5 + (uVar13 * 300 + (uint)*(ushort *)(iVar5 + iVar6) + 0x83) * 0x20) =
               local_50[0];
          *(undefined1 *)(pIic + (uVar13 * 300 + (uint)*(ushort *)(pIic + iVar6)) * 0x20 + 0x1061) =
               0;
        }
        else if (puVar12[0x1e] == '\0') {
          uVar4 = 0;
          while( true ) {
            iVar5 = pIic;
            if ((byte)puVar12[0x1f] <= uVar4) break;
            cVar1 = local_50[((byte)puVar12[0x1f] - uVar4) + -1];
            IicPort[uVar13 * 100 + uVar4 + 0x23] = cVar1;
            *(char *)(iVar5 + (uVar13 * 300 + (uint)*(ushort *)(iVar5 + (uVar13 + 0x5334) * 2)) *
                              0x20 + uVar4 + 0x1060) = cVar1;
            uVar4 = uVar4 + 1 & 0xff;
          }
        }
        else {
          uVar4 = 0;
          while( true ) {
            iVar5 = pIic;
            if ((byte)puVar12[0x1f] <= uVar4) break;
            cVar1 = local_50[uVar4];
            IicPort[uVar13 * 100 + uVar4 + 0x23] = cVar1;
            *(char *)(iVar5 + (uVar13 * 300 + (uint)*(ushort *)(iVar5 + (uVar13 + 0x5334) * 2)) *
                              0x20 + uVar4 + 0x1060) = cVar1;
            uVar4 = uVar4 + 1 & 0xff;
          }
        }
        iVar5 = (uVar13 + 0x5334) * 2;
        iVar6 = (uVar13 + 0x5330) * 2;
        *(undefined2 *)(pIic + iVar6) = *(undefined2 *)(pIic + iVar5);
        *(undefined2 *)(pIic + (uVar13 * 300 + (uint)*(ushort *)(pIic + iVar6) + 0x380) * 2) = 0;
        uVar10 = *(short *)(pIic + iVar5) + 1;
        *(ushort *)(pIic + iVar5) = uVar10;
        if (299 < uVar10) {
          *(undefined2 *)(pIic + iVar5) = 0;
        }
        pbVar8 = (byte *)(pIic + uVar13 + 0xa670);
        *pbVar8 = *pbVar8 | 8;
        *(undefined4 *)(IicPort + iVar15) = 0;
        puVar12[10] = 0x11;
      }
      sVar7 = *(short *)(IicPort + iVar15 + 4);
      *(ushort *)(IicPort + iVar15 + 4) = sVar7 + 1U;
      if (0xf9 < (ushort)(sVar7 + 1U)) {
        *(undefined4 *)(IicPort + iVar15) = 2;
        puVar12[10] = 0x11;
      }
      if ((puVar12[10] == '\x11') &&
         ((cVar1 = puVar12[0xd], cVar1 == -1 || (puVar12[0xd] = cVar1 + -1, cVar1 != '\x01')))) {
        uVar9 = 0x14;
        goto LAB_000112dc;
      }
      break;
    case 0x14:
      pbVar8 = (byte *)(pIic + uVar13 + 0xa670);
      bVar2 = *pbVar8;
      if ((bVar2 & 0x10) == 0) {
        sVar7 = *(short *)(IicPort + iVar15 + 4);
        *(ushort *)(IicPort + iVar15 + 4) = sVar7 + 1U;
        if ((ushort)(sVar7 + 1U) < *(ushort *)(IicPort + iVar15 + 6) >> 1) break;
        *(ushort *)(IicPort + iVar15 + 4) = bVar2 & 0x10;
        uVar9 = 0x12;
      }
      else {
        *pbVar8 = 0x10;
        uVar9 = 0x11;
      }
LAB_000112dc:
      puVar12[10] = uVar9;
      break;
    case 0x16:
      IicPortDisable(uVar4);
      memcpy(IicPort + iVar15,IicPortDefault,100);
      *(undefined1 *)(pIic + uVar13 + 0xa670) = 0;
      puVar12[10] = 0;
    }
    iVar5 = (uVar13 * 300 + (uint)*(ushort *)(pIic + (uVar13 + 0x5330) * 2) + 0x380) * 2;
    uVar13 = uVar13 + 1;
    *(short *)(pIic + iVar5) = *(short *)(pIic + iVar5) + 2;
    local_68 = local_68 + 0x24;
    local_64 = local_64 + 9;
    local_60 = local_60 + 0x2c;
    local_5c = local_5c + 0x2c;
    iVar15 = iVar15 + 100;
    puVar12 = puVar12 + 100;
    puVar14 = puVar14 + 0x2c;
    if (uVar13 == 4) {
      return 1;
    }
  } while( true );
}



/* ---------------------------------------------------------------- */
/* InitGpio @ 000113d0  (276 bytes) */

undefined4 InitGpio(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  code *pcVar5;
  int iVar6;
  
  memcpy(&IicPortPin,*(void **)(pIicPortPin + Hw * 4),0x90);
  iVar2 = memcmp(&IicPortPin,*(void **)(pIicPortPin + Hw * 4),0x90);
  if (iVar2 != 0) {
    printk("%s IicPortPin tabel broken!\n","iic_module");
  }
  iVar2 = 0;
  do {
    pcVar5 = memcmp + iVar2 * 0x24;
    iVar6 = 0;
    do {
      iVar1 = GpioBase;
      uVar3 = *(uint *)(pcVar5 + -8);
      iVar6 = iVar6 + 1;
      if (-1 < (int)uVar3) {
        *(int *)pcVar5 = 1 << (uVar3 & 0x1f);
        *(int *)(pcVar5 + -4) = iVar1 + ((int)uVar3 >> 5) * 0x28 + 0x10;
        SetGpio();
      }
      pcVar5 = pcVar5 + 0xc;
    } while (iVar6 != 3);
    iVar2 = iVar2 + 1;
  } while (iVar2 != 4);
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0x83e70b13;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0x95a4f1e0;
  uVar4 = *(undefined4 *)(da8xx_syscfg1_base + 0xc);
  *(undefined4 *)(da8xx_syscfg1_base + 0xc) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x38) = 0;
  *(undefined4 *)(da8xx_syscfg0_base + 0x3c) = 0;
  return uVar4;
}



/* ---------------------------------------------------------------- */
/* init_module @ 0001150c  (492 bytes) */

undefined4 init_module(void)

{
  int iVar1;
  char *pcVar2;
  undefined *puVar3;
  undefined1 *puVar4;
  int iVar5;
  uint uVar6;
  
  Hw = (uint)*HwId * 10 + (uint)HwId[1] + -0x210;
  if (Hw < 2) {
    Hw = 2;
  }
  if (4 < Hw) {
    Hw = 4;
  }
  __request_region(&iomem_resource,0x1e26000,0xd8,"iic_module",0);
  GpioBase = davinci_ioremap(0x1e26000,0xd8,0);
  if (GpioBase != 0) {
    InitGpio();
    iVar1 = misc_register(Device1);
    if (iVar1 == 0) {
      kmalloc_ptr = __get_free_pages(0x40d0,4);
      if (kmalloc_ptr != 0) {
        pIic = kmalloc_ptr + 0xfffU & 0xfffff000;
        for (uVar6 = pIic; uVar6 != pIic + 0xb000; uVar6 = uVar6 + 0x1000) {
          iVar1 = (uVar6 >> 0xc) - 0xc0000;
          *(uint *)(mem_map + iVar1 * 0x20) = *(uint *)(mem_map + iVar1 * 0x20) | 0x400;
        }
        __memzero(pIic,0xa6fc);
        puVar3 = &IicCtrl;
        puVar4 = IicStrings + 6;
        iVar1 = 0;
        DAT_0001e114 = 0;
        iVar5 = 0;
        do {
          memcpy(IicPort + iVar5,IicPortDefault,100);
          *(undefined1 *)((int)&IicConfigured + iVar1) = 0;
          iVar1 = iVar1 + 1;
          puVar3[0x27] = 0;
          iVar5 = iVar5 + 100;
          *puVar4 = 0;
          puVar4[9] = 0;
          puVar3 = puVar3 + 0x2c;
          puVar4 = puVar4 + 0x2c;
        } while (iVar1 != 4);
        Device1Time._0_4_ = 2000000;
        Device1Time._4_4_ = 0;
        hrtimer_init(&Device1Timer,1,1);
        DAT_00013080 = Device1TimerInterrupt1;
        hrtimer_start(&Device1Timer,1,(undefined4)Device1Time,Device1Time._4_4_,1);
        return 0;
      }
      pcVar2 = "  %s kmalloc failed !!\n";
      kmalloc_ptr = 0;
    }
    else {
      pcVar2 = "  %s device register failed\n";
    }
    printk(pcVar2,"lms_iic");
  }
  return 0;
}



