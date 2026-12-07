/* d_usbdev.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* usb_interface_id @ 00010000  (48 bytes) */

uint usb_interface_id(int param_1,undefined4 param_2)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = *(byte *)(param_1 + 0x30);
  uVar2 = (uint)bVar1;
  if (uVar2 < 0x10) {
    *(undefined4 *)(param_1 + uVar2 * 4 + 0x34) = param_2;
    *(byte *)(param_1 + 0x30) = bVar1 + 1;
  }
  else {
    uVar2 = 0xffffffed;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* count_configs @ 00010030  (116 bytes) */

int count_configs(int *param_1,int param_2)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  bool bVar5;
  
  bVar5 = *(int *)(*param_1 + 0x10) == 3;
  if (param_2 == 6) {
    bVar5 = !bVar5;
  }
  iVar3 = 0;
  piVar2 = (int *)param_1[9];
  while( true ) {
    piVar4 = (int *)*piVar2;
    HintPreloadData(piVar4);
    if (param_1 + 9 == piVar2) break;
    if (bVar5) {
      bVar1 = *(byte *)((int)piVar2 + 0x11) & 1;
    }
    else {
      bVar1 = *(byte *)((int)piVar2 + 0x11) & 2;
    }
    piVar2 = piVar4;
    if (bVar1 != 0) {
      iVar3 = iVar3 + 1;
    }
  }
  return iVar3;
}



/* ---------------------------------------------------------------- */
/* collect_langs @ 000100a4  (100 bytes) */

void collect_langs(int param_1,short *param_2)

{
  short sVar1;
  int iVar2;
  short *psVar3;
  
  iVar2 = 0;
  do {
    if (*(short **)(param_1 + iVar2) == (short *)0x0) {
      return;
    }
    sVar1 = **(short **)(param_1 + iVar2);
    psVar3 = param_2;
    while( true ) {
      if ((*psVar3 == 0) || (psVar3 == param_2 + 0x7e)) break;
      if (*psVar3 == sVar1) goto LAB_000100f4;
      psVar3 = psVar3 + 1;
    }
    *psVar3 = sVar1;
LAB_000100f4:
    iVar2 = iVar2 + 4;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* usb_string_id @ 00010108  (44 bytes) */

uint usb_string_id(int param_1)

{
  byte bVar1;
  uint uVar2;
  
  if (*(byte *)(param_1 + 0x30) < 0xfe) {
    bVar1 = *(byte *)(param_1 + 0x30) + 1;
    uVar2 = (uint)bVar1;
    *(byte *)(param_1 + 0x30) = bVar1;
  }
  else {
    uVar2 = 0xffffffed;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* string_override @ 00010134  (92 bytes) */

void string_override(int param_1,uint param_2,undefined4 param_3)

{
  int iVar1;
  byte *pbVar2;
  
  iVar1 = 0;
  do {
    if (*(int *)(param_1 + iVar1) == 0) {
      return;
    }
    for (pbVar2 = *(byte **)(*(int *)(param_1 + iVar1) + 4); *(int *)(pbVar2 + 4) != 0;
        pbVar2 = pbVar2 + 8) {
      if (*pbVar2 == param_2) {
        *(undefined4 *)(pbVar2 + 4) = param_3;
        break;
      }
    }
    iVar1 = iVar1 + 4;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* fsg_lun_from_dev @ 00010190  (20 bytes) */

int fsg_lun_from_dev(int param_1)

{
  return param_1 + -0x28;
}



/* ---------------------------------------------------------------- */
/* fsg_ep_desc @ 000101a4  (32 bytes) */

undefined4 fsg_ep_desc(int param_1,undefined4 param_2,undefined4 param_3)

{
  if (*(int *)(param_1 + 0x10) == 3) {
    param_2 = param_3;
  }
  return param_2;
}



/* ---------------------------------------------------------------- */
/* store_cdrom_address @ 000101c4  (156 bytes) */

void store_cdrom_address(undefined1 *param_1,int param_2,uint param_3)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined1 extraout_r1;
  undefined1 extraout_r1_00;
  int iVar3;
  
  if (param_2 == 0) {
    param_1[3] = (char)param_3;
    *param_1 = (char)(param_3 >> 0x18);
    param_1[1] = (char)(param_3 >> 0x10);
    param_1[2] = (char)(param_3 >> 8);
    return;
  }
  iVar3 = (param_3 >> 2) + 0x96;
  __aeabi_uidivmod(iVar3,0x4b);
  param_1[3] = extraout_r1;
  uVar2 = __aeabi_uidiv(iVar3,0x4b);
  __aeabi_uidivmod(uVar2,0x3c);
  param_1[2] = extraout_r1_00;
  uVar1 = __aeabi_uidiv(uVar2,0x3c);
  *param_1 = 0;
  param_1[1] = uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* exception_in_progress @ 00010260  (36 bytes) */

bool exception_in_progress(int param_1)

{
  return 0 < *(int *)(param_1 + 0x8090);
}



/* ---------------------------------------------------------------- */
/* do_mode_select @ 00010288  (40 bytes) */

undefined4 do_mode_select(int param_1)

{
  if (*(int *)(param_1 + 0x8088) != 0) {
    *(undefined4 *)(*(int *)(param_1 + 0x8088) + 0x1c) = 0x52000;
  }
  return 0xffffffea;
}



/* ---------------------------------------------------------------- */
/* isActive @ 000102b4  (44 bytes) */

int isActive(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = *(uint *)(*(int *)(*(int *)(_fsg + 0x10) + 0x1c) + 0x34);
  iVar2 = 1 - uVar1;
  if (1 < uVar1) {
    iVar2 = 0;
  }
  return iVar2;
}



/* ---------------------------------------------------------------- */
/* fsg_lun_release @ 000102e4  (16 bytes) */

void fsg_lun_release(void)

{
  return;
}



/* ---------------------------------------------------------------- */
/* usb_req_arm @ 000102f4  (92 bytes) */

void usb_req_arm(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (UsbSpeed == '\0') {
    uVar2 = 0x40;
  }
  else {
    uVar2 = 0x400;
  }
  *(undefined4 *)(param_2 + 0x24) = uVar2;
  *(undefined4 *)(param_2 + 4) = uVar2;
  iVar1 = (**(code **)(*(int *)(param_1 + 8) + 0x10))(param_1,param_2,0x20);
  if (iVar1 == 0) {
    return;
  }
  (**(code **)(*(int *)(param_1 + 8) + 0x18))(param_1,1);
  return;
}



/* ---------------------------------------------------------------- */
/* read_data_from_host @ 00010354  (60 bytes) */

void read_data_from_host(int *param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = *param_1;
  for (uVar1 = 0; uVar1 < (uint)param_1[9]; uVar1 = uVar1 + 1) {
    usb_char_buffer_out[uVar1] = *(undefined1 *)(iVar2 + uVar1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* write_data_to_the_host @ 00010394  (68 bytes) */

void write_data_to_the_host(undefined4 param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *param_2;
  for (uVar2 = 0; uVar2 < (uint)param_2[1]; uVar2 = uVar2 + 1) {
    *(undefined1 *)(iVar1 + uVar2) = usb_char_buffer_in[uVar2];
  }
  usb_char_in_length = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* free_ep_req @ 000103e0  (52 bytes) */

void free_ep_req(int param_1,undefined4 *param_2)

{
  kfree(*param_2);
  (**(code **)(*(int *)(param_1 + 8) + 0xc))(param_1,param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* rudolf_complete @ 00010414  (212 bytes) */

void rudolf_complete(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_2 + 0x20);
  if (iVar1 < -0x66) {
    if ((iVar1 < -0x68) && (iVar1 != -0x6c)) {
      return;
    }
    if (param_1 == *(int **)(*param_1 + 0x44)) {
      read_data_from_host(param_2);
    }
    free_ep_req(param_1,param_2);
    return;
  }
  if (iVar1 != 0) {
    return;
  }
  if (param_1 == *(int **)(*param_1 + 0x44)) {
    usb_char_out_length = read_data_from_host(param_2);
    usb_req_arm(param_1,param_2);
    return;
  }
  if (input_state == 1) {
    input_state = 3;
  }
  else if (input_state == 2) {
    input_state = 1;
    write_data_to_the_host();
    usb_req_arm(param_1,param_2);
  }
  usb_char_in_length = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* f_rudolf_unbind @ 000104ec  (24 bytes) */

void f_rudolf_unbind(undefined4 param_1,undefined4 param_2)

{
  kfree(param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Mmap @ 00010504  (80 bytes) */

undefined4 Device1Mmap(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = remap_pfn_range(param_2,*(int *)(param_2 + 4),pUsbSpeed >> 0xc,
                          *(int *)(param_2 + 8) - *(int *)(param_2 + 4),pgprot_user | 0x180);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = 0xfffffff5;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* Device1Ioctl @ 0001055c  (116 bytes) */

undefined4 Device1Ioctl(undefined4 param_1,undefined4 param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined1 auStack_90 [128];
  
  if (param_3 != 0x4400746c) {
    return 0xffffffea;
  }
  uVar3 = *(uint *)(((uint)(auStack_90 + 0x80) & 0xffffe000) + 8);
  uVar1 = param_4 + 0x400;
  uVar2 = uVar1;
  if (param_4 < 0xfffffc00) {
    uVar2 = uVar1 - (uVar3 + 1);
  }
  if (param_4 < 0xfffffc00 && uVar1 <= uVar3) {
    uVar3 = 0;
  }
  if (uVar3 == 0) {
    __copy_from_user(usb_char_buffer_out,param_4,0x400);
  }
  else {
    __memzero(usb_char_buffer_out,0x400,uVar2);
  }
  usb_char_out_length = 0x400;
  return 0;
}



/* ---------------------------------------------------------------- */
/* Device1Write @ 000105dc  (196 bytes) */

uint Device1Write(undefined4 param_1,uint param_2,uint param_3)

{
  uint uVar1;
  undefined1 auStack_98 [128];
  
  if (usb_char_in_length == 0) {
    uVar1 = *(uint *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 8);
    if (!CARRY4(param_2,param_3) && param_2 + param_3 <= uVar1) {
      uVar1 = 0;
    }
    if (uVar1 == 0) {
      __copy_from_user(usb_char_buffer_in);
    }
    else if (param_3 != 0) {
      __memzero(usb_char_buffer_in,param_3);
    }
    if (input_state == 2) {
      input_state = 3;
    }
    usb_char_in_length = param_3;
    if (input_state == 3) {
      input_state = 1;
      write_data_to_the_host(save_in_ep,save_in_req);
      usb_req_arm(save_in_ep,save_in_req);
    }
    else {
      input_state = 2;
    }
  }
  else {
    param_3 = 0;
  }
  return param_3;
}



/* ---------------------------------------------------------------- */
/* do_mode_sense @ 000106a8  (324 bytes) */

int do_mode_sense(int param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  int iVar5;
  byte bVar6;
  byte bVar7;
  undefined4 uVar8;
  char *pcVar9;
  int iVar10;
  int iVar11;
  
  iVar10 = *(int *)(param_1 + 0x8088);
  cVar1 = *(char *)(param_1 + 0x806c);
  if ((*(byte *)(param_1 + 0x806d) & 0xf7) == 0) {
    bVar7 = *(byte *)(param_1 + 0x806e);
    bVar3 = bVar7 >> 6;
    if (bVar3 == 3) {
      uVar8 = 0x53900;
      goto LAB_000107bc;
    }
    __memzero(param_2,8,param_3,0x806e,param_4);
    bVar2 = *(byte *)(iVar10 + 0x18);
    if (cVar1 == '\x1a') {
      bVar6 = bVar2 & 2;
      if ((bVar2 & 2) != 0) {
        bVar6 = 0x80;
      }
      param_2[2] = bVar6;
      pcVar9 = param_2 + 4;
      iVar11 = 0xff;
    }
    else {
      bVar6 = bVar2 & 2;
      if ((bVar2 & 2) != 0) {
        bVar6 = 0x80;
      }
      iVar11 = 0xffff;
      param_2[3] = bVar6;
      pcVar9 = param_2 + 8;
    }
    bVar7 = bVar7 & 0x3f;
    if (bVar7 == 0x3f || bVar7 == 8) {
      *pcVar9 = '\b';
      pcVar9[1] = '\n';
      __memzero(pcVar9 + 2);
      if (bVar3 != 1) {
        pcVar9[2] = '\x04';
        pcVar9[0xb] = -1;
        pcVar9[4] = -1;
        pcVar9[5] = -1;
        pcVar9[8] = -1;
        pcVar9[9] = -1;
        pcVar9[10] = -1;
      }
      pcVar9 = pcVar9 + 0xc;
      bVar7 = 1;
    }
    else {
      bVar7 = 0;
    }
    iVar5 = (int)pcVar9 - (int)param_2;
    bVar4 = (bool)(bVar7 ^ 1);
    if (iVar11 < iVar5) {
      bVar4 = true;
    }
    if (!bVar4) {
      if (cVar1 == '\x1a') {
        *param_2 = (char)iVar5 + -1;
      }
      else {
        param_2[1] = (char)(iVar5 + -2);
        *param_2 = (char)((uint)((iVar5 + -2) * 0x10000) >> 0x18);
      }
      return iVar5;
    }
  }
  uVar8 = 0x52400;
LAB_000107bc:
  *(undefined4 *)(iVar10 + 0x1c) = uVar8;
  return -0x16;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 00010804  (100 bytes) */

int Device1Read(undefined4 param_1,uint param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  undefined1 auStack_98 [128];
  
  if (usb_char_out_length < 1) {
    return 0;
  }
  uVar2 = *(uint *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 8);
  if (!CARRY4(param_2,param_3) && param_2 + param_3 <= uVar2) {
    uVar2 = 0;
  }
  if (uVar2 == 0) {
    __copy_to_user(param_2,usb_char_buffer_out);
  }
  iVar1 = usb_char_out_length;
  usb_char_out_length = 0;
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* fsg_set_halt @ 0001086c  (80 bytes) */

void fsg_set_halt(int param_1,int param_2)

{
  char *pcVar1;
  
  if (param_2 == *(int *)(param_1 + 0x50)) {
    pcVar1 = "bulk-in";
  }
  else if (param_2 == *(int *)(param_1 + 0x54)) {
    pcVar1 = "bulk-out";
  }
  else {
    pcVar1 = *(char **)(param_2 + 4);
  }
  printk("%s set halt\n",pcVar1);
  (**(code **)(*(int *)(param_2 + 8) + 0x18))(param_2,1);
  return;
}



/* ---------------------------------------------------------------- */
/* disable_ep @ 000108c8  (80 bytes) */

void disable_ep(undefined4 param_1,int *param_2)

{
  int iVar1;
  
  if (*param_2 == 0) {
    return;
  }
  iVar1 = (**(code **)(param_2[2] + 4))(param_2);
  if (iVar1 < 0) {
    printk("disable %s --> %d\n",param_2[1],iVar1);
  }
  *param_2 = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* disable_endpoints @ 0001091c  (40 bytes) */

void disable_endpoints(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  disable_ep();
  disable_ep(param_1,param_3);
  return;
}



/* ---------------------------------------------------------------- */
/* disable_rudolf @ 00010944  (52 bytes) */

void disable_rudolf(undefined4 *param_1)

{
  disable_endpoints(*(undefined4 *)(param_1[4] + 0x1c),param_1[0x10],param_1[0x11]);
  printk("%s disabled\n",*param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* f_rudolf_disable @ 0001097c  (20 bytes) */

void f_rudolf_disable(void)

{
  disable_rudolf();
  return;
}



/* ---------------------------------------------------------------- */
/* composite_setup_complete @ 00010990  (64 bytes) */

void composite_setup_complete(undefined4 param_1,int param_2)

{
  if ((*(int *)(param_2 + 0x20) == 0) && (*(int *)(param_2 + 0x24) == *(int *)(param_2 + 4))) {
    return;
  }
  printk("setup complete --> %d, %d/%d\n",*(int *)(param_2 + 0x20),*(undefined4 *)(param_2 + 0x24),
         *(undefined4 *)(param_2 + 4));
  return;
}



/* ---------------------------------------------------------------- */
/* usb_add_config @ 000109d4  (396 bytes) */

int usb_add_config(undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  char *pcVar6;
  int iVar7;
  char *pcVar8;
  
  printk("adding config #%u \'%s\'/%p\n",*(undefined1 *)(param_2 + 6),*param_2,param_2);
  if ((*(char *)(param_2 + 6) == '\0') || (param_2[3] == 0)) {
    iVar2 = -0x16;
  }
  else {
    piVar1 = param_1 + 9;
    piVar3 = (int *)*piVar1;
    do {
      HintPreloadData((int *)*piVar3);
      if (piVar1 == piVar3) {
        param_2[7] = param_1;
        puVar5 = (undefined4 *)param_1[10];
        iVar7 = 0;
        param_1[10] = param_2 + 8;
        param_2[8] = piVar1;
        param_2[0xb] = param_2 + 10;
        *puVar5 = param_2 + 8;
        param_2[9] = puVar5;
        param_2[10] = param_2 + 10;
        *(undefined1 *)(param_2 + 0xc) = 0;
        iVar2 = (*(code *)param_2[3])(param_2);
        if (iVar2 < 0) {
          piVar3 = (int *)param_2[9];
          iVar7 = param_2[8];
          *piVar3 = iVar7;
          param_2[8] = 0x100100;
          *(int **)(iVar7 + 4) = piVar3;
          param_2[9] = 0x200200;
          param_2[7] = 0;
        }
        else {
          pcVar6 = " high";
          if ((*(byte *)((int)param_2 + 0x31) & 1) == 0) {
            pcVar6 = "";
          }
          pcVar8 = " full";
          if ((*(byte *)((int)param_2 + 0x31) & 2) == 0) {
            pcVar8 = "";
          }
          printk("cfg %d/%p speeds:%s%s\n",*(undefined1 *)(param_2 + 6),param_2,pcVar6,pcVar8);
          puVar5 = param_2;
          do {
            puVar4 = (undefined4 *)puVar5[0xd];
            puVar5 = puVar5 + 1;
            if (puVar4 != (undefined4 *)0x0) {
              printk("  interface %d = %s/%p\n",iVar7,*puVar4,puVar4,pcVar8);
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 != 0x10);
        }
        usb_ep_autoconfig_reset(*param_1);
        if (iVar2 == 0) {
          return 0;
        }
        goto LAB_00010b30;
      }
      pcVar6 = (char *)(piVar3 + -2);
      piVar3 = (int *)*piVar3;
    } while (*pcVar6 != *(char *)(param_2 + 6));
    iVar2 = -0x10;
  }
LAB_00010b30:
  printk("added config \'%s\'/%u --> %d\n",*param_2,*(undefined1 *)(param_2 + 6),iVar2);
  return iVar2;
}



/* ---------------------------------------------------------------- */
/* rudolf_add @ 00010b84  (88 bytes) */

void rudolf_add(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = usb_string_id();
  if (iVar1 < 0) {
    return;
  }
  DAT_0001a249 = 1;
  strings_rudolf[0] = (undefined1)iVar1;
  if (param_2 != 0) {
    DAT_0001a24a = DAT_0001a24a | 0x20;
  }
  rudolf_intf[8] = strings_rudolf[0];
  usb_add_config(param_1,&rudolf_driver);
  return;
}



/* ---------------------------------------------------------------- */
/* usb_add_function @ 00010be4  (284 bytes) */

int usb_add_function(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  
  puVar5 = param_1;
  printk("adding \'%s\'/%p to config \'%s\'/%p\n",*param_2,param_2,*param_1,param_1);
  if ((param_2[7] == 0) || (param_2[9] == 0)) {
    iVar1 = -0x16;
  }
  else {
    param_2[4] = param_1;
    puVar2 = (undefined4 *)param_1[0xb];
    param_2[0xd] = param_1 + 10;
    param_1[0xb] = param_2 + 0xd;
    *puVar2 = param_2 + 0xd;
    param_2[0xe] = puVar2;
    if ((code *)param_2[5] == (code *)0x0) {
      iVar1 = 0;
    }
    else {
      iVar1 = (*(code *)param_2[5])(param_1,param_2);
      if (iVar1 < 0) {
        piVar3 = (int *)param_2[0xe];
        iVar4 = param_2[0xd];
        *piVar3 = iVar4;
        param_2[0xd] = 0x100100;
        *(int **)(iVar4 + 4) = piVar3;
        param_2[0xe] = 0x200200;
        param_2[4] = 0;
      }
    }
    if (((*(byte *)((int)param_1 + 0x31) & 2) == 0) && (param_2[2] != 0)) {
      *(byte *)((int)param_1 + 0x31) = *(byte *)((int)param_1 + 0x31) | 2;
    }
    if (((*(byte *)((int)param_1 + 0x31) & 1) == 0) && (param_2[3] != 0)) {
      *(byte *)((int)param_1 + 0x31) = *(byte *)((int)param_1 + 0x31) | 1;
    }
    if (iVar1 == 0) {
      return 0;
    }
  }
  printk("adding \'%s\'/%p --> %d\n",*param_2,param_2,iVar1,puVar5);
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* reset_config @ 00010d10  (116 bytes) */

void reset_config(int param_1)

{
  int *piVar1;
  
  printk("reset config\n");
  piVar1 = (int *)*(int *)(*(int *)(param_1 + 0xc) + 0x28);
  while( true ) {
    HintPreloadData(*piVar1);
    if (piVar1 == (int *)(*(int *)(param_1 + 0xc) + 0x28)) break;
    if ((code *)piVar1[-4] != (code *)0x0) {
      (*(code *)piVar1[-4])(piVar1 + -0xd);
    }
    piVar1[2] = 0;
    piVar1 = (int *)*piVar1;
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* zero_resume @ 00010d88  (36 bytes) */

void zero_resume(void)

{
  printk(&DAT_00017ff8,"zero_resume");
  del_timer(autoresume_timer);
  return;
}



/* ---------------------------------------------------------------- */
/* zero_unbind @ 00010db8  (28 bytes) */

undefined4 zero_unbind(void)

{
  del_timer(autoresume_timer);
  return 0;
}



/* ---------------------------------------------------------------- */
/* zero_suspend @ 00010dd8  (96 bytes) */

void zero_suspend(int *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (*(int *)(*param_1 + 0x10) == 0) {
    return;
  }
  if (autoresume == (char *)0x0) {
    pcVar1 = "%s\n";
    pcVar2 = "zero_suspend";
  }
  else {
    mod_timer(autoresume_timer,(int)autoresume * 100 + jiffies);
    pcVar1 = "suspend, wakeup in %d seconds\n";
    pcVar2 = autoresume;
  }
  printk(pcVar1,pcVar2);
  return;
}



/* ---------------------------------------------------------------- */
/* ep0_queue @ 00010e50  (128 bytes) */

int ep0_queue(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (**(code **)(*(int *)(param_1[6] + 8) + 0x10))(param_1[6],param_1[7],0x20);
  *(int **)param_1[6] = param_1;
  if (iVar1 != 0 && iVar1 != -0x6c) {
    uVar2 = dev_driver_string(*param_1 + 0x20);
    printk("<4>%s %s: error in submission: %s --> %d\n",uVar2,*(undefined4 *)(*param_1 + 0x28),
           *(undefined4 *)(param_1[6] + 4),iVar1);
  }
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* enable_endpoint @ 00010ed4  (108 bytes) */

int enable_endpoint(int *param_1,undefined4 *param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  *param_2 = param_1;
  iVar1 = (**(code **)param_2[2])(param_2,param_3);
  if (iVar1 != 0) {
    uVar2 = dev_driver_string(*param_1 + 0x20);
    printk("<3>%s %s: can\'t enable %s, result %d\n",uVar2,*(undefined4 *)(*param_1 + 0x28),
           param_2[1],iVar1);
  }
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* alloc_request @ 00010f44  (104 bytes) */

undefined4 alloc_request(int *param_1,int param_2,int *param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (**(code **)(*(int *)(param_2 + 8) + 8))(param_2,0x20);
  *param_3 = iVar1;
  if (iVar1 == 0) {
    uVar2 = dev_driver_string(*param_1 + 0x20);
    printk("<3>%s %s: can\'t allocate request for %s\n",uVar2,*(undefined4 *)(*param_1 + 0x28),
           *(undefined4 *)(param_2 + 4));
    return 0xfffffff4;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* zero_autoresume @ 00010fb0  (124 bytes) */

void zero_autoresume(int *param_1)

{
  undefined4 uVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  if ((param_1[3] != 0) && (((int *)*param_1)[4] != 0)) {
    pcVar2 = *(code **)(*(int *)*param_1 + 4);
    if (pcVar2 == (code *)0x0) {
      uVar3 = 0xffffffa1;
    }
    else {
      uVar3 = (*pcVar2)();
    }
    uVar1 = dev_driver_string(*param_1 + 0x20);
    printk("<6>%s %s: %s --> %d\n",uVar1,*(undefined4 *)(*param_1 + 0x28),"zero_autoresume",uVar3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* do_set_interface @ 00011034  (856 bytes) */

int do_set_interface(int *param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  bool bVar9;
  
  if ((*(byte *)(param_1 + 0x202d) & 0x20) != 0) {
    printk("reset interface\n");
  }
  iVar8 = 0;
  while( true ) {
    iVar6 = param_1[2];
    if (iVar6 != 0) {
      if (param_1[0x100f] != 0) {
        (**(code **)(*(int *)(*(int *)(iVar6 + 0x50) + 8) + 0xc))(*(int *)(iVar6 + 0x50));
        param_1[0x100f] = 0;
      }
      if (param_1[0x1011] != 0) {
        (**(code **)(*(int *)(*(int *)(iVar6 + 0x54) + 8) + 0xc))(*(int *)(iVar6 + 0x54));
        param_1[0x1011] = 0;
      }
      if (param_1[0x2016] != 0) {
        (**(code **)(*(int *)(*(int *)(iVar6 + 0x50) + 8) + 0xc))(*(int *)(iVar6 + 0x50));
        param_1[0x2016] = 0;
      }
      if (param_1[0x2018] != 0) {
        (**(code **)(*(int *)(*(int *)(iVar6 + 0x54) + 8) + 0xc))(*(int *)(iVar6 + 0x54));
        param_1[0x2018] = 0;
      }
      if ((*(byte *)(iVar6 + 0x4a) & 1) != 0) {
        (**(code **)(*(int *)(*(int *)(iVar6 + 0x50) + 8) + 4))(*(int *)(iVar6 + 0x50));
        *(byte *)(iVar6 + 0x4a) = *(byte *)(iVar6 + 0x4a) & 0xfe;
      }
      if ((*(byte *)(iVar6 + 0x4a) & 2) != 0) {
        (**(code **)(*(int *)(*(int *)(iVar6 + 0x54) + 8) + 4))(*(int *)(iVar6 + 0x54));
        *(byte *)(iVar6 + 0x4a) = *(byte *)(iVar6 + 0x4a) & 0xfd;
      }
      param_1[2] = 0;
    }
    *(byte *)(param_1 + 0x202d) = *(byte *)(param_1 + 0x202d) & 0xdf;
    if (iVar8 != 0 || param_2 < 0) break;
    printk("set interface %d\n",param_2);
    iVar6 = param_1[1];
    if (iVar6 == 0) {
      uVar1 = dev_driver_string(*param_1 + 0x20);
      printk("<3>%s %s: common->fsg is NULL in %s at %u\n",uVar1,*(undefined4 *)(*param_1 + 0x28),
             "do_set_interface",0x90b);
      return -5;
    }
    param_1[2] = iVar6;
    uVar1 = fsg_ep_desc(*param_1,fsg_fs_bulk_in_desc,fsg_hs_bulk_in_desc);
    iVar8 = enable_endpoint(param_1,*(undefined4 *)(iVar6 + 0x50),uVar1);
    if (iVar8 == 0) {
      *(byte *)(iVar6 + 0x4a) = *(byte *)(iVar6 + 0x4a) | 1;
      iVar2 = fsg_ep_desc(*param_1,fsg_fs_bulk_out_desc,fsg_hs_bulk_out_desc);
      iVar8 = enable_endpoint(param_1,*(undefined4 *)(iVar6 + 0x54),iVar2);
      if (iVar8 == 0) {
        *(byte *)(iVar6 + 0x4a) = *(byte *)(iVar6 + 0x4a) | 2;
        param_1[0x2023] = (uint)*(ushort *)(iVar2 + 4);
        *(uint *)(iVar6 + 0x4c) = *(uint *)(iVar6 + 0x4c) & 0xfffffffe;
        piVar7 = param_1 + 0x100f;
        iVar2 = 0;
        while ((iVar8 = alloc_request(param_1,*(undefined4 *)(iVar6 + 0x50),
                                      param_1 + iVar2 * 0x1007 + 0x100f), iVar8 == 0 &&
               (iVar8 = alloc_request(param_1,*(undefined4 *)(iVar6 + 0x54),
                                      param_1 + iVar2 * 0x1007 + 0x1011), iVar8 == 0))) {
          puVar4 = (undefined4 *)*piVar7;
          piVar5 = param_1 + iVar2 * 0x1007 + 0xc;
          *(int **)piVar7[2] = piVar5;
          *puVar4 = piVar5;
          iVar8 = *piVar7;
          *(int **)(piVar7[2] + 0x14) = piVar5;
          *(int **)(iVar8 + 0x14) = piVar5;
          iVar2 = iVar2 + 1;
          *(code **)(*piVar7 + 0x10) = bulk_in_complete;
          *(code **)(piVar7[2] + 0x10) = bulk_out_complete;
          piVar7 = piVar7 + 0x1007;
          if (iVar2 == 2) {
            *(byte *)(param_1 + 0x202d) = *(byte *)(param_1 + 0x202d) | 0x20;
            uVar3 = 0;
            iVar8 = 0;
            while (bVar9 = uVar3 < (uint)param_1[0x201f], uVar3 = uVar3 + 1, bVar9) {
              *(undefined4 *)(param_1[0x2021] + iVar8 + 0x24) = 0x62900;
              iVar8 = iVar8 + 200;
            }
            return 0;
          }
        }
      }
    }
  }
  return iVar8;
}



/* ---------------------------------------------------------------- */
/* do_set_config @ 000113d8  (108 bytes) */

void do_set_config(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x8098) != '\0') {
    printk("reset config\n");
    *(undefined1 *)(param_1 + 0x8098) = 0;
    do_set_interface(param_1,0xffffffff);
  }
  if (param_2 == 0) {
    return;
  }
  *(char *)(param_1 + 0x8098) = (char)param_2;
  iVar1 = do_set_interface(param_1,0);
  if (iVar1 != 0) {
    *(undefined1 *)(param_1 + 0x8098) = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* wakeup_thread @ 0001144c  (52 bytes) */

void wakeup_thread(int param_1)

{
  *(undefined4 *)(param_1 + 0x80b8) = 1;
  if (*(int *)(param_1 + 0x80c8) == 0) {
    return;
  }
  wake_up_process(*(int *)(param_1 + 0x80c8));
  return;
}



/* ---------------------------------------------------------------- */
/* fsg_show_active @ 00011484  (40 bytes) */

void fsg_show_active(undefined4 param_1,undefined4 param_2,char *param_3)

{
  undefined4 uVar1;
  
  uVar1 = isActive();
  sprintf(param_3,"%d\n",uVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* fsg_show_ro @ 000114b0  (60 bytes) */

void fsg_show_ro(undefined4 param_1,undefined4 param_2,char *param_3)

{
  byte bVar1;
  int *piVar2;
  
  piVar2 = (int *)fsg_lun_from_dev();
  bVar1 = *(byte *)(piVar2 + 6);
  if (*piVar2 != 0) {
    bVar1 = bVar1 >> 1;
  }
  sprintf(param_3,"%d\n",bVar1 & 1);
  return;
}



/* ---------------------------------------------------------------- */
/* check_command @ 000114f0  (748 bytes) */

undefined4
check_command(int param_1,int param_2,int param_3,uint param_4,int param_5,undefined4 param_6)

{
  char cVar1;
  uint *puVar2;
  byte bVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 uVar7;
  char *pcVar8;
  char local_44 [24];
  
  local_44[0] = '\0';
  bVar3 = *(byte *)(param_1 + 0x806d);
  if (*(int *)(param_1 + 0x809c) != 0) {
    sprintf(local_44,", H%c=%u","uoinbulk_out_complete"[*(int *)(param_1 + 0x809c)],
            *(uint *)(param_1 + 0x80a0));
  }
  uVar5 = *(undefined4 *)(param_1 + 0x80a4);
  uVar7 = *(undefined4 *)(param_1 + 0x8068);
  pcVar8 = local_44;
  printk("SCSI command: %s;  Dc=%d, D%c=%u;  Hc=%d%s\n",param_6,param_2,
         "uoinbulk_out_complete"[param_3],uVar5,uVar7,pcVar8);
  if (*(uint *)(param_1 + 0x80a4) == 0) {
    param_3 = 3;
  }
  if (*(uint *)(param_1 + 0x80a0) < *(uint *)(param_1 + 0x80a4)) {
    *(uint *)(param_1 + 0x80a4) = *(uint *)(param_1 + 0x80a0);
    *(byte *)(param_1 + 0x80b4) = *(byte *)(param_1 + 0x80b4) | 4;
  }
  *(undefined4 *)(param_1 + 0x80b0) = *(undefined4 *)(param_1 + 0x80a0);
  *(undefined4 *)(param_1 + 0x80ac) = *(undefined4 *)(param_1 + 0x80a0);
  if ((*(int *)(param_1 + 0x809c) != param_3) && (*(int *)(param_1 + 0x80a4) != 0)) {
LAB_00011620:
    *(byte *)(param_1 + 0x80b4) = *(byte *)(param_1 + 0x80b4) | 4;
    return 0xffffffea;
  }
  iVar4 = *(int *)(param_1 + 0x8068);
  if (param_2 != iVar4) {
    if (iVar4 <= param_2) goto LAB_00011620;
    printk("%s is buggy! Expected length %d but we got %d\n",param_6,param_2,iVar4,uVar5,uVar7,
           pcVar8);
    param_2 = *(int *)(param_1 + 0x8068);
  }
  if (*(uint *)(param_1 + 0x8080) != (uint)(bVar3 >> 5)) {
    printk("using LUN %d from CBW, not LUN %d from CDB\n");
  }
  uVar6 = *(uint *)(param_1 + 0x8080);
  if (uVar6 < *(uint *)(param_1 + 0x807c)) {
    puVar2 = (uint *)(uVar6 * 200 + *(int *)(param_1 + 0x8084));
    *(uint **)(param_1 + 0x8088) = puVar2;
    if (*(char *)(param_1 + 0x806c) != '\x03') {
      puVar2[8] = 0;
      *(byte *)(puVar2 + 6) = (byte)puVar2[6] & 0xbf;
      puVar2[7] = 0;
    }
    if ((((puVar2 == (uint *)0x0) || (uVar6 = puVar2[9], uVar6 == 0)) ||
        (*(char *)(param_1 + 0x806c) == '\x12')) || (*(char *)(param_1 + 0x806c) == '\x03')) {
LAB_0001173c:
      *(byte *)(param_1 + 0x806d) = *(byte *)(param_1 + 0x806d) & 0x1f;
      for (uVar6 = 1; (int)uVar6 < param_2; uVar6 = uVar6 + 1) {
        if ((*(char *)(param_1 + uVar6 + 0x806c) != '\0') && ((param_4 & 1 << (uVar6 & 0xff)) == 0))
        {
          if (puVar2 == (uint *)0x0) {
            return 0xffffffea;
          }
          uVar6 = 0x52400;
          goto LAB_000117c8;
        }
      }
      if (puVar2 != (uint *)0x0) {
        iVar4 = 1 - *puVar2;
        if (1 < *puVar2) {
          iVar4 = 0;
        }
        if (param_5 == 0) {
          iVar4 = 0;
        }
        if (iVar4 != 0) {
          uVar6 = 0x23a00;
LAB_000117c8:
          puVar2[7] = uVar6;
          return 0xffffffea;
        }
      }
      return 0;
    }
    puVar2[9] = 0;
    puVar2[7] = uVar6;
  }
  else {
    cVar1 = *(char *)(param_1 + 0x806c);
    bVar3 = *(byte *)(param_1 + 0x80b4) & 0xef;
    puVar2 = (uint *)(uint)(cVar1 != '\x12' && cVar1 != '\x03');
    *(undefined4 *)(param_1 + 0x8088) = 0;
    *(byte *)(param_1 + 0x80b4) = bVar3;
    if (cVar1 == '\x12' || cVar1 == '\x03') goto LAB_0001173c;
    printk("unsupported LUN %d\n",uVar6,bVar3,0x8088,uVar5,uVar7,pcVar8);
  }
  return 0xffffffea;
}



/* ---------------------------------------------------------------- */
/* composite_resume @ 00011824  (140 bytes) */

void composite_resume(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = dev_get_drvdata(param_1 + 0x20);
  printk("resume\n");
  if (*(code **)(composite + 0x18) != (code *)0x0) {
    (**(code **)(composite + 0x18))(iVar1);
  }
  if (*(int *)(iVar1 + 0xc) == 0) {
    return;
  }
  puVar2 = *(undefined4 **)(*(int *)(iVar1 + 0xc) + 0x28);
  while( true ) {
    HintPreloadData(*puVar2);
    if (puVar2 == (undefined4 *)(*(int *)(iVar1 + 0xc) + 0x28)) break;
    if ((code *)puVar2[-1] != (code *)0x0) {
      (*(code *)puVar2[-1])(puVar2 + -0xd);
    }
    puVar2 = (undefined4 *)*puVar2;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* composite_suspend @ 000118b8  (140 bytes) */

void composite_suspend(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = dev_get_drvdata(param_1 + 0x20);
  printk("suspend\n");
  if (*(int *)(iVar1 + 0xc) != 0) {
    puVar2 = *(undefined4 **)(*(int *)(iVar1 + 0xc) + 0x28);
    while( true ) {
      HintPreloadData(*puVar2);
      if (puVar2 == (undefined4 *)(*(int *)(iVar1 + 0xc) + 0x28)) break;
      if ((code *)puVar2[-2] != (code *)0x0) {
        (*(code *)puVar2[-2])(puVar2 + -0xd);
      }
      puVar2 = (undefined4 *)*puVar2;
    }
  }
  if (*(code **)(composite + 0x14) == (code *)0x0) {
    return;
  }
  (**(code **)(composite + 0x14))(iVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* fsg_lun_close @ 0001194c  (56 bytes) */

void fsg_lun_close(int *param_1)

{
  if (*param_1 == 0) {
    return;
  }
  printk("close backing file\n");
  fput(*param_1);
  *param_1 = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* usb_gadget_get_string @ 00011988  (416 bytes) */

uint usb_gadget_get_string(undefined2 *param_1,uint param_2,byte *param_3)

{
  uint uVar1;
  byte bVar2;
  size_t sVar3;
  byte *pbVar4;
  uint uVar5;
  ushort uVar6;
  uint uVar7;
  byte *pbVar8;
  byte *pbVar9;
  uint uVar10;
  
  if (param_2 == 0) {
    param_3[1] = 3;
    *param_3 = 4;
    param_3[2] = (byte)*param_1;
    param_3[3] = (byte)((ushort)*param_1 >> 8);
    return 4;
  }
  pbVar8 = *(byte **)(param_1 + 2);
  while( true ) {
    if (pbVar8 == (byte *)0x0) {
      return 0xffffffea;
    }
    if ((*(int *)(pbVar8 + 4) == 0) || (*pbVar8 == param_2)) break;
    pbVar8 = pbVar8 + 8;
  }
  if (*(char **)(pbVar8 + 4) == (char *)0x0) {
    return 0xffffffea;
  }
  sVar3 = strlen(*(char **)(pbVar8 + 4));
  if (0x7d < sVar3) {
    sVar3 = 0x7e;
  }
  if ((sVar3 & 0x7fffffff) != 0) {
    __memzero(param_3 + 2);
  }
  pbVar8 = *(byte **)(pbVar8 + 4);
  pbVar9 = param_3;
  for (uVar10 = 0; sVar3 != uVar10; uVar10 = uVar10 + 1) {
    bVar2 = *pbVar8;
    uVar5 = (uint)bVar2;
    uVar6 = (ushort)bVar2;
    if (uVar5 == 0) break;
    pbVar4 = pbVar8 + 1;
    if ((bVar2 & 0x80) != 0) {
      if ((uVar5 & 0xe0) == 0xc0) {
        if ((*pbVar4 & 0xc0) != 0x80) {
          return 0xffffffea;
        }
        uVar6 = *pbVar4 & 0x3f | (ushort)((uVar5 & 0x1f) << 6);
      }
      else {
        if ((uVar5 & 0xf0) != 0xe0) {
          return 0xffffffea;
        }
        bVar2 = *pbVar4;
        if ((bVar2 & 0xc0) != 0x80) {
          return 0xffffffea;
        }
        pbVar4 = pbVar8 + 2;
        if ((pbVar8[2] & 0xc0) != 0x80) {
          return 0xffffffea;
        }
        uVar1 = (bVar2 & 0x3f) << 6;
        uVar7 = pbVar8[2] & 0x3f;
        uVar6 = (ushort)(uVar5 << 0xc) | (ushort)uVar1 | (ushort)uVar7;
        if ((uVar5 << 0xc | uVar1 | uVar7) * 0x10000 + 0x28000000 >> 0x10 < 0x800) {
          return 0xffffffea;
        }
      }
      pbVar4 = pbVar4 + 1;
    }
    pbVar9[3] = (byte)(uVar6 >> 8);
    pbVar9[2] = (byte)uVar6;
    pbVar9 = pbVar9 + 2;
    pbVar8 = pbVar4;
  }
  if (uVar10 == 0xffffffff) {
    return 0xffffffea;
  }
  *param_3 = ((char)uVar10 + '\x01') * '\x02';
  param_3[1] = 3;
  return (uint)*param_3;
}



/* ---------------------------------------------------------------- */
/* lookup_string @ 00011b2c  (92 bytes) */

int lookup_string(int param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  ushort *puVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    puVar2 = *(ushort **)(param_1 + iVar3);
    iVar3 = iVar3 + 4;
    if (puVar2 == (ushort *)0x0) {
      return -0x16;
    }
  } while ((*puVar2 != param_3) ||
          (iVar1 = usb_gadget_get_string(puVar2,param_4,param_2), iVar1 < 1));
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* fsg_store_ro @ 00011b88  (212 bytes) */

undefined4 fsg_store_ro(undefined4 param_1,undefined4 param_2,char *param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  byte bVar4;
  int local_24;
  
  uVar1 = dev_get_drvdata();
  iVar2 = sscanf(param_3,"%d",&local_24);
  if (iVar2 == 1) {
    piVar3 = (int *)fsg_lun_from_dev(param_1);
    down_read(uVar1);
    if (*piVar3 == 0) {
      if (local_24 == 0) {
        bVar4 = 0;
      }
      else {
        bVar4 = 2;
      }
      *(byte *)(piVar3 + 6) = bVar4 | *(byte *)(piVar3 + 6) & 0xfd;
      bVar4 = *(byte *)(piVar3 + 6) & 0xfe;
      if (local_24 != 0) {
        bVar4 = bVar4 | 1;
      }
      *(byte *)(piVar3 + 6) = bVar4;
      printk("read-only status set to %d\n",*(byte *)(piVar3 + 6) >> 1 & 1);
    }
    else {
      printk("read-only status change prevented\n");
      param_4 = 0xfffffff0;
    }
    up_read(uVar1);
  }
  else {
    param_4 = 0xffffffea;
  }
  return param_4;
}



/* ---------------------------------------------------------------- */
/* fsg_show_file @ 00011c68  (152 bytes) */

char * fsg_show_file(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  char *__s;
  size_t __n;
  
  piVar1 = (int *)fsg_lun_from_dev();
  uVar2 = dev_get_drvdata(param_1);
  down_read();
  if (*piVar1 == 0) {
    *param_3 = 0;
    __s = (char *)0x0;
  }
  else {
    __s = (char *)d_path(*piVar1 + 8,param_3,0xfff);
    if (__s < (char *)0xfffff001) {
      __n = strlen(__s);
      memmove(param_3,__s,__n);
      param_3[__n] = 10;
      __s = (char *)(__n + 1);
      param_3[(int)__s] = 0;
    }
  }
  up_read(uVar2);
  return __s;
}



/* ---------------------------------------------------------------- */
/* fsg_lun_open @ 00011d04  (772 bytes) */

uint fsg_lun_open(uint *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  uint uVar9;
  ushort uVar10;
  int iVar11;
  byte bVar12;
  uint uVar13;
  undefined4 uStack_30;
  
  bVar12 = (byte)param_1[6] & 1;
  uStack_30 = param_4;
  if (((byte)param_1[6] & 1) == 0) {
    uVar1 = filp_open(param_2,0x20002,bVar12);
    if (uVar1 == 0xffffffe2) {
      bVar12 = 1;
      goto LAB_00011d44;
    }
  }
  else {
LAB_00011d44:
    uVar1 = filp_open(param_2,0x20000,0);
  }
  if (0xfffff000 < uVar1) {
    uVar2 = dev_driver_string(param_1 + 10);
    printk("<6>%s %s: unable to open backing file: %s\n",uVar2,param_1[0xc],param_2);
    return uVar1;
  }
  if ((*(uint *)(uVar1 + 0x1c) & 2) == 0) {
    bVar12 = 1;
  }
  if ((*(int *)(uVar1 + 0xc) == 0) || (iVar11 = *(int *)(*(int *)(uVar1 + 0xc) + 0xc), iVar11 == 0))
  {
LAB_00011dd4:
    uVar2 = dev_driver_string(param_1 + 10);
    uVar7 = param_1[0xc];
    pcVar4 = "<6>%s %s: invalid file type: %s\n";
  }
  else {
    uVar10 = *(ushort *)(iVar11 + 0x6e) & 0xf000;
    if (uVar10 == 0x6000) {
      iVar3 = bdev_read_only(*(undefined4 *)(iVar11 + 0xec));
      if (iVar3 != 0) {
        bVar12 = 1;
      }
    }
    else if (uVar10 != 0x8000) goto LAB_00011dd4;
    iVar3 = *(int *)(uVar1 + 0x10);
    if ((iVar3 != 0) && ((*(int *)(iVar3 + 8) != 0 || (*(int *)(iVar3 + 0x10) != 0)))) {
      if ((*(int *)(iVar3 + 0xc) == 0) && (*(int *)(iVar3 + 0x14) == 0)) {
        bVar12 = 1;
      }
      puVar8 = (uint *)((uint)&uStack_30 & 0xffffe000);
      iVar11 = **(int **)(iVar11 + 0x98);
      puVar8[1] = puVar8[1] + 1;
      uVar13 = *(uint *)(iVar11 + 0x44);
      uVar7 = *(uint *)(iVar11 + 0x40);
      puVar8[1] = puVar8[1] - 1;
      if ((*puVar8 & 2) != 0) {
        preempt_schedule();
      }
      if ((int)uVar13 < 0) {
        uVar2 = dev_driver_string(param_1 + 10);
        printk("<6>%s %s: unable to find file size: %s\n",uVar2,param_1[0xc],param_2);
        goto LAB_00011fe4;
      }
      uVar5 = uVar7 >> 9 | uVar13 << 0x17;
      uVar6 = (int)uVar13 >> 9;
      if ((param_1[6] & 8) == 0) {
        uVar9 = 1;
LAB_00011f58:
        if ((0x7fffffff < uVar6) || ((uVar6 == 0 && (uVar5 < uVar9)))) {
          uVar2 = dev_driver_string(param_1 + 10);
          printk("<6>%s %s: file too small: %s\n",uVar2,param_1[0xc],param_2);
          uVar7 = 0xfffffdf3;
          goto LAB_00011fe4;
        }
      }
      else {
        uVar5 = uVar7 >> 9 & 0xfffffffc | uVar13 << 0x17;
        if (((int)uVar6 < 1) && ((uVar6 != 0 || (uVar5 < 0x465000)))) {
          uVar9 = 0x4b0;
          goto LAB_00011f58;
        }
        uVar2 = dev_driver_string(param_1 + 10);
        printk("<6>%s %s: file too big: %s\n",uVar2,param_1[0xc],param_2);
        uVar2 = dev_driver_string(param_1 + 10);
        printk("<6>%s %s: using only first %d blocks\n",uVar2,param_1[0xc],0x464ffc);
        uVar5 = 0x464ffc;
        uVar6 = 0;
      }
      *(int *)(uVar1 + 0x14) = *(int *)(uVar1 + 0x14) + 1;
      param_1[4] = uVar5;
      param_1[5] = uVar6;
      *(byte *)(param_1 + 6) = (byte)param_1[6] & 0xfd | bVar12 << 1;
      param_1[2] = uVar7;
      param_1[3] = uVar13;
      *param_1 = uVar1;
      printk("open backing file: %s\n",param_2);
      uVar7 = 0;
      goto LAB_00011fe4;
    }
    uVar2 = dev_driver_string(param_1 + 10);
    uVar7 = param_1[0xc];
    pcVar4 = "<6>%s %s: file not readable: %s\n";
  }
  printk(pcVar4,uVar2,uVar7,param_2);
  uVar7 = 0xffffffea;
LAB_00011fe4:
  filp_close(uVar1,*(undefined4 *)(*(int *)(((uint)&uStack_30 & 0xffffe000) + 0xc) + 0x238));
  return uVar7;
}



/* ---------------------------------------------------------------- */
/* fsg_store_file @ 00012034  (224 bytes) */

int fsg_store_file(undefined4 param_1,undefined4 param_2,char *param_3,int param_4)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = (int *)fsg_lun_from_dev();
  uVar2 = dev_get_drvdata(param_1);
  if (((*(byte *)(piVar1 + 6) & 0x10) == 0) || (*piVar1 == 0)) {
    if ((param_4 != 0) && (param_3[param_4 + -1] == '\n')) {
      param_3[param_4 + -1] = '\0';
    }
    down_write(uVar2);
    if (*piVar1 != 0) {
      fsg_lun_close(piVar1);
      piVar1[9] = 0x23a00;
    }
    if ((param_4 == 0) || (*param_3 == '\0')) {
      iVar3 = 0;
    }
    else {
      iVar3 = fsg_lun_open(piVar1,param_3);
      if (iVar3 == 0) {
        piVar1[9] = 0x62800;
      }
    }
    up_write(uVar2);
    if (-1 < iVar3) {
      iVar3 = param_4;
    }
  }
  else {
    printk("eject attempt prevented\n");
    iVar3 = -0x10;
  }
  return iVar3;
}



/* ---------------------------------------------------------------- */
/* usb_function_deactivate @ 00012120  (172 bytes) */

int usb_function_deactivate(int param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined1 auStack_a0 [128];
  
  puVar2 = *(undefined4 **)(*(int *)(param_1 + 0x10) + 0x1c);
  *(int *)(((uint)(auStack_a0 + 0x80) & 0xffffe000) + 4) =
       *(int *)(((uint)(auStack_a0 + 0x80) & 0xffffe000) + 4) + 1;
  if (puVar2[0xd] == 0) {
    if (*(code **)(*(int *)*puVar2 + 0x14) == (code *)0x0) {
      iVar3 = -0x5f;
      goto LAB_00012198;
    }
    iVar3 = (**(code **)(*(int *)*puVar2 + 0x14))();
    if (iVar3 != 0) goto LAB_00012198;
  }
  iVar3 = 0;
  puVar2[0xd] = puVar2[0xd] + 1;
LAB_00012198:
  puVar1 = (uint *)((uint)(auStack_a0 + 0x80) & 0xffffe000);
  puVar1[1] = puVar1[1] - 1;
  if ((*puVar1 & 2) != 0) {
    preempt_schedule();
  }
  return iVar3;
}



/* ---------------------------------------------------------------- */
/* bulk_out_complete @ 000121cc  (224 bytes) */

void bulk_out_complete(undefined4 *param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_28 [2];
  
  uVar3 = *param_1;
  iVar2 = *(int *)(param_2 + 0x14);
  if ((*(int *)(param_2 + 0x20) != 0) || (*(int *)(param_2 + 0x24) != *(int *)(iVar2 + 0x4008))) {
    local_28[0] = *(undefined4 *)(iVar2 + 0x4008);
    printk("%s --> %d, %u/%u\n","bulk_out_complete",*(int *)(param_2 + 0x20),
           *(undefined4 *)(param_2 + 0x24));
  }
  if ((*(int *)(param_2 + 0x20) == -0x68) && (*(code **)(param_1[2] + 0x24) != (code *)0x0)) {
    (**(code **)(param_1[2] + 0x24))(param_1);
  }
  puVar1 = (uint *)((uint)local_28 & 0xffffe000);
  puVar1[1] = puVar1[1] + 1;
  *(undefined4 *)(iVar2 + 0x4000) = 1;
  *(undefined4 *)(iVar2 + 0x4018) = 0;
  wakeup_thread(uVar3);
  puVar1[1] = puVar1[1] - 1;
  if ((*puVar1 & 2) != 0) {
    preempt_schedule();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* bulk_in_complete @ 000122b8  (212 bytes) */

void bulk_in_complete(undefined4 *param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_28 [2];
  
  uVar3 = *param_1;
  iVar2 = *(int *)(param_2 + 0x14);
  if ((*(int *)(param_2 + 0x20) != 0) || (*(int *)(param_2 + 0x24) != *(int *)(param_2 + 4))) {
    local_28[0] = *(undefined4 *)(param_2 + 4);
    printk("%s --> %d, %u/%u\n","bulk_in_complete",*(int *)(param_2 + 0x20),
           *(undefined4 *)(param_2 + 0x24));
  }
  if ((*(int *)(param_2 + 0x20) == -0x68) && (*(code **)(param_1[2] + 0x24) != (code *)0x0)) {
    (**(code **)(param_1[2] + 0x24))(param_1);
  }
  puVar1 = (uint *)((uint)local_28 & 0xffffe000);
  puVar1[1] = puVar1[1] + 1;
  *(undefined4 *)(iVar2 + 0x4000) = 0;
  *(undefined4 *)(iVar2 + 0x4010) = 0;
  wakeup_thread(uVar3);
  puVar1[1] = puVar1[1] - 1;
  if ((*puVar1 & 2) != 0) {
    preempt_schedule();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* start_transfer @ 00012394  (248 bytes) */

void start_transfer(int param_1,int param_2,int param_3,undefined4 *param_4,undefined4 *param_5)

{
  undefined4 uVar1;
  uint *puVar2;
  int local_30 [2];
  
  puVar2 = (uint *)((uint)local_30 & 0xffffe000);
  puVar2[1] = puVar2[1] + 1;
  *param_4 = 1;
  *param_5 = 2;
  puVar2[1] = puVar2[1] - 1;
  if ((*puVar2 & 2) != 0) {
    preempt_schedule();
  }
  local_30[0] = (**(code **)(*(int *)(param_2 + 8) + 0x10))(param_2,param_3,0xd0);
  if (local_30[0] != 0) {
    *param_4 = 0;
    *param_5 = 0;
    if ((local_30[0] != -0x6c) && ((local_30[0] != -0x5f || (*(int *)(param_3 + 4) != 0)))) {
      uVar1 = dev_driver_string(*(int *)(param_1 + 0x40) + 0x20);
      printk("<4>%s %s: error in submission: %s --> %d\n",uVar1,
             *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x28),*(undefined4 *)(param_2 + 4));
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* composite_disconnect @ 00012490  (120 bytes) */

void composite_disconnect(int param_1)

{
  int iVar1;
  uint *puVar2;
  undefined1 auStack_98 [128];
  
  iVar1 = dev_get_drvdata(param_1 + 0x20);
  *(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 4) =
       *(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 4) + 1;
  if (*(int *)(iVar1 + 0xc) != 0) {
    reset_config();
  }
  puVar2 = (uint *)((uint)(auStack_98 + 0x80) & 0xffffe000);
  puVar2[1] = puVar2[1] - 1;
  if ((*puVar2 & 2) == 0) {
    return;
  }
  preempt_schedule();
  return;
}



/* ---------------------------------------------------------------- */
/* alloc_ep_req @ 00012508  (112 bytes) */

int * alloc_ep_req(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)(**(code **)(*(int *)(param_1 + 8) + 8))(param_1,0x20);
  if (piVar1 != (int *)0x0) {
    piVar1[1] = buflen;
    iVar2 = __kmalloc(buflen,0x20);
    *piVar1 = iVar2;
    if (iVar2 == 0) {
      (**(code **)(*(int *)(param_1 + 8) + 0xc))(param_1,piVar1);
      piVar1 = (int *)0x0;
    }
  }
  return piVar1;
}



/* ---------------------------------------------------------------- */
/* rudolf_start_ep @ 0001257c  (260 bytes) */

int rudolf_start_ep(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined *puVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  
  if (param_2 == 0) {
    iVar6 = *(int *)(param_1 + 0x44);
  }
  else {
    iVar6 = *(int *)(param_1 + 0x40);
  }
  iVar1 = alloc_ep_req(iVar6);
  if (iVar1 == 0) {
    iVar7 = -0xc;
  }
  else {
    *(code **)(iVar1 + 0x10) = rudolf_complete;
    puVar3 = pUsbSpeed;
    if (UsbSpeed == '\0') {
      *(undefined1 *)pUsbSpeed = 0;
      uVar2 = 0x40;
    }
    else {
      puVar3 = (undefined4 *)0x1;
      *(undefined1 *)pUsbSpeed = 1;
      uVar2 = 0x400;
    }
    if (param_2 != 0) {
      puVar3 = &_fsg;
    }
    *(undefined4 *)(iVar1 + 0x24) = uVar2;
    *(undefined4 *)(iVar1 + 4) = uVar2;
    if (param_2 != 0) {
      puVar3[0x204] = 1;
      puVar3[0x205] = iVar6;
      puVar3[0x206] = iVar1;
    }
    iVar7 = (**(code **)(*(int *)(iVar6 + 8) + 0x10))(iVar6,iVar1,0x20);
    if (iVar7 != 0) {
      piVar5 = *(int **)(*(int *)(param_1 + 0x10) + 0x1c);
      uVar2 = dev_driver_string(*piVar5 + 0x20);
      puVar4 = &DAT_00018341;
      if (param_2 == 0) {
        puVar4 = &DAT_0001833d;
      }
      printk("<3>%s %s: start %s %s --> %d\n",uVar2,*(undefined4 *)(*piVar5 + 0x28),puVar4,
             *(undefined4 *)(iVar6 + 4),iVar7);
      free_ep_req(iVar6,iVar1);
    }
  }
  return iVar7;
}



/* ---------------------------------------------------------------- */
/* f_rudolf_set_alt @ 00012698  (256 bytes) */

int f_rudolf_set_alt(undefined4 *param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined1 *puVar5;
  
  piVar2 = *(int **)(param_1[4] + 0x1c);
  if (*(int *)param_1[0x10] != 0) {
    disable_rudolf();
  }
  piVar3 = (int *)param_1[0x10];
  if (*(int *)(*piVar2 + 0x10) == 3) {
    puVar5 = rudolf_out_hs_desc;
  }
  else {
    puVar5 = rudolf_out_fs_desc;
  }
  iVar1 = (**(code **)piVar3[2])(piVar3,puVar5 + 9);
  if (-1 < iVar1) {
    *piVar3 = (int)param_1;
    iVar1 = rudolf_start_ep(param_1,1);
    if (-1 < iVar1) {
      piVar2 = (int *)param_1[0x11];
      iVar1 = (**(code **)piVar2[2])(piVar2,puVar5);
      if (-1 < iVar1) {
        *piVar2 = (int)param_1;
        iVar1 = rudolf_start_ep(param_1,0);
        if (-1 < iVar1) {
          printk("%s enabled\n",*param_1);
          return iVar1;
        }
        (**(code **)(piVar2[2] + 4))(piVar2);
        *piVar2 = 0;
      }
    }
    puVar4 = (undefined4 *)param_1[0x10];
    (**(code **)(puVar4[2] + 4))(puVar4);
    *puVar4 = 0;
  }
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* raise_exception @ 000127a4  (160 bytes) */

void raise_exception(int param_1,int param_2)

{
  uint *puVar1;
  undefined1 auStack_98 [128];
  
  *(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 4) =
       *(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 4) + 1;
  if (*(int *)(param_1 + 0x8090) <= param_2) {
    *(undefined4 *)(param_1 + 0x8094) = *(undefined4 *)(param_1 + 0x20);
    *(int *)(param_1 + 0x8090) = param_2;
    if (*(int *)(param_1 + 0x80c8) != 0) {
      send_sig_info(10,2,*(int *)(param_1 + 0x80c8));
    }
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
/* fsg_common_release @ 0001284c  (176 bytes) */

void fsg_common_release(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar3 = *(int *)(param_1 + -0x78);
  iVar2 = *(int *)(param_1 + -0x70);
  if (*(int *)(param_1 + -100) != 8) {
    raise_exception(param_1 + -0x80f4,7);
    wait_for_completion(param_1 + -0x38);
    complete(param_1 + -0x38);
  }
  while( true ) {
    iVar1 = iVar2 + 0x28;
    bVar4 = iVar3 == 0;
    iVar3 = iVar3 + -1;
    if (bVar4) break;
    device_remove_file(iVar1,dev_attr_ro);
    device_remove_file(iVar1,dev_attr_file);
    fsg_lun_close(iVar2);
    device_unregister(iVar1);
    iVar2 = iVar2 + 200;
  }
  kfree(*(undefined4 *)(param_1 + -0x70));
  if ((*(byte *)(param_1 + -0x40) & 2) == 0) {
    return;
  }
  kfree(param_1 + -0x80f4);
  return;
}



/* ---------------------------------------------------------------- */
/* fsg_disable @ 0001290c  (92 bytes) */

void fsg_disable(int param_1)

{
  *(undefined4 *)(*(int *)(param_1 + 0x44) + 8) = *(undefined4 *)(*(int *)(param_1 + 0x44) + 4);
  *(int *)(*(int *)(param_1 + 0x44) + 4) = param_1;
  *(undefined1 *)(*(int *)(param_1 + 0x44) + 0x8099) = 0;
  printk("fsg_disable filp=%p\n",**(undefined4 **)(*(int *)(param_1 + 0x44) + 0x8084));
  raise_exception(*(undefined4 *)(param_1 + 0x44),4);
  return;
}



/* ---------------------------------------------------------------- */
/* fsg_set_alt @ 00012970  (68 bytes) */

undefined4 fsg_set_alt(int param_1)

{
  *(undefined4 *)(*(int *)(param_1 + 0x44) + 8) = *(undefined4 *)(*(int *)(param_1 + 0x44) + 4);
  *(int *)(*(int *)(param_1 + 0x44) + 4) = param_1;
  *(undefined1 *)(*(int *)(param_1 + 0x44) + 0x8099) = 1;
  raise_exception(*(undefined4 *)(param_1 + 0x44),5);
  return 0;
}



/* ---------------------------------------------------------------- */
/* fsg_setup @ 000129b8  (268 bytes) */

undefined4 fsg_setup(int param_1,char *param_2)

{
  char cVar1;
  short sVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  
  sVar3 = *(short *)(param_2 + 2);
  sVar2 = *(short *)(param_2 + 4);
  puVar5 = *(undefined4 **)(*(int *)(param_1 + 0x44) + 0x1c);
  if (*(char *)(*(int *)(param_1 + 0x44) + 0x8098) == '\0') {
LAB_00012ab0:
    uVar4 = 0xffffffa1;
  }
  else {
    cVar1 = param_2[1];
    if (cVar1 == -2) {
      if (*param_2 != -0x5f) goto LAB_00012a9c;
      if (sVar3 == 0 && *(short *)(param_1 + 0x48) == sVar2) {
        printk("get max LUN\n");
        *(char *)*puVar5 = (char)*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x807c) + -1;
        return 1;
      }
    }
    else {
      if ((cVar1 != -1) || (*param_2 != '!')) {
LAB_00012a9c:
        printk("unknown class-specific control req %02x.%02x v%04x i%04x l%u\n",*param_2,cVar1,sVar3
               ,sVar2,*(undefined2 *)(param_2 + 6));
        goto LAB_00012ab0;
      }
      if (sVar3 == 0 && *(short *)(param_1 + 0x48) == sVar2) {
        printk("bulk reset request\n");
        raise_exception(*(undefined4 *)(param_1 + 0x44),2);
        return 0x4e7;
      }
    }
    uVar4 = 0xffffffdf;
  }
  return uVar4;
}



/* ---------------------------------------------------------------- */
/* sleep_thread @ 00012adc  (124 bytes) */

undefined4 sleep_thread(int param_1)

{
  undefined4 uVar1;
  undefined1 auStack_98 [128];
  
  while( true ) {
    **(undefined4 **)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 0xc) = 1;
    if ((**(uint **)(*(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 0xc) + 4) & 1) != 0) break;
    uVar1 = 0;
    if (*(int *)(param_1 + 0x80b8) != 0) goto LAB_00012b34;
    schedule();
  }
  uVar1 = 0xfffffffc;
LAB_00012b34:
  **(undefined4 **)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x80b8) = 0;
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* do_write @ 00012b5c  (1360 bytes) */

int do_write(int *param_1)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int *piVar10;
  bool bVar11;
  uint local_68;
  uint uStack_64;
  int local_60;
  int iStack_5c;
  int *local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  uint local_40;
  int local_3c;
  uint local_38;
  uint uStack_34;
  
  piVar10 = (int *)param_1[0x2022];
  if ((*(byte *)(piVar10 + 6) & 2) == 0) {
    puVar4 = (uint *)((uint)&local_68 & 0xffffe000);
    puVar4[1] = puVar4[1] + 1;
    *(uint *)(*piVar10 + 0x18) = *(uint *)(*piVar10 + 0x18) | 0x101000;
    puVar4[1] = puVar4[1] - 1;
    if ((*puVar4 & 2) != 0) {
      preempt_schedule();
    }
    if ((char)param_1[0x201b] == '\n') {
      uVar6 = (uint)*(byte *)((int)param_1 + 0x806f) |
              (uint)*(byte *)((int)param_1 + 0x806d) << 0x10 |
              (uint)*(byte *)((int)param_1 + 0x806e) << 8;
    }
    else {
      bVar1 = *(byte *)((int)param_1 + 0x806e);
      uVar6 = (uint)*(byte *)((int)param_1 + 0x8071) | (uint)bVar1 << 0x18 |
              (uint)*(byte *)((int)param_1 + 0x806f) << 0x10 |
              (uint)*(byte *)(param_1 + 0x201c) << 8;
      if ((*(byte *)((int)param_1 + 0x806d) & 0xe7) != 0) {
        iVar5 = 0x52400;
        goto LAB_00012cc8;
      }
      if ((*(byte *)((int)param_1 + 0x806d) & 8) != 0) {
        puVar4 = (uint *)((uint)&local_68 & 0xffffe000);
        puVar4[1] = puVar4[1] + 1;
        *(uint *)(*piVar10 + 0x18) = *(uint *)(*piVar10 + 0x18) | 0x101000;
        puVar4[1] = puVar4[1] - 1;
        if ((*puVar4 & 2) != 0) {
          preempt_schedule(bVar1);
        }
      }
    }
    if ((0 < piVar10[5]) || ((piVar10[5] == 0 && (uVar6 < (uint)piVar10[4])))) {
      local_50 = param_1[0x2029];
      local_40 = (uint)&local_68 & 0xffffe03f;
      uVar9 = uVar6 >> 0x17;
      uVar8 = uVar6 << 9;
      printk("Uwrite off=%d cnt=%d\n",uVar6,local_50);
      local_40 = local_40 & 0xffffffc0;
      local_58 = piVar10 + 10;
      local_4c = local_50;
      local_54 = 1;
      local_48 = uVar8;
      local_44 = uVar9;
      do {
        while( true ) {
          while( true ) {
            if (local_4c == 0) {
              return -5;
            }
            iVar7 = param_1[10];
            iVar5 = 1 - *(uint *)(iVar7 + 0x4000);
            if (1 < *(uint *)(iVar7 + 0x4000)) {
              iVar5 = 0;
            }
            if (local_54 == 0) {
              iVar5 = 0;
            }
            if (iVar5 == 0) break;
            uVar2 = piVar10[2] - uVar8;
            iVar5 = uVar9 + ((uint)piVar10[2] < uVar8);
            uVar6 = local_50;
            if (0x3fff < local_50) {
              uVar6 = 0x4000;
            }
            if ((0x7fffffff < (uint)(piVar10[3] - iVar5)) ||
               ((piVar10[3] == iVar5 && (uVar2 < uVar6)))) {
              uVar6 = uVar2;
            }
            if ((uVar8 & 0xfff) != 0) {
              uVar2 = 0x1000 - (uVar8 & 0xfff);
              if (uVar2 <= uVar6) {
                uVar6 = uVar2;
              }
            }
            if (uVar6 == 0) {
              piVar10[7] = 0x52100;
              piVar10[8] = uVar8 >> 9 | uVar9 << 0x17;
              *(byte *)(piVar10 + 6) = *(byte *)(piVar10 + 6) | 0x40;
              local_54 = 0;
            }
            else {
              uVar6 = uVar6 & 0xfffffe00;
              if (uVar6 == 0) {
                local_54 = 0;
              }
              else {
                param_1[0x202c] = param_1[0x202c] - uVar6;
                *(uint *)(*(int *)(iVar7 + 0x4014) + 4) = uVar6;
                *(uint *)(iVar7 + 0x4008) = uVar6;
                *(byte *)(*(int *)(iVar7 + 0x4014) + 0xc) =
                     *(byte *)(*(int *)(iVar7 + 0x4014) + 0xc) | 4;
                iVar5 = param_1[1];
                if (iVar5 == 0) {
                  uVar3 = dev_driver_string(*param_1 + 0x20);
                  local_68 = 0x3ac;
                  printk("<3>%s %s: common->fsg is NULL in %s at %u\n",uVar3,
                         *(undefined4 *)(*param_1 + 0x28),"do_write");
                  return -5;
                }
                bVar11 = CARRY4(uVar8,uVar6);
                uVar8 = uVar8 + uVar6;
                local_68 = iVar7 + 0x4000;
                uVar9 = uVar9 + bVar11;
                local_50 = local_50 - uVar6;
                local_54 = (uint)(local_50 != 0);
                start_transfer(iVar5,*(undefined4 *)(iVar5 + 0x54),*(undefined4 *)(iVar7 + 0x4014),
                               iVar7 + 0x4018);
                param_1[10] = *(int *)(iVar7 + 0x4004);
              }
            }
          }
          local_3c = param_1[0xb];
          if (*(int *)(local_3c + 0x4000) == 0 && local_54 == 0) {
            return -5;
          }
          if (*(int *)(local_3c + 0x4000) == 1) break;
          iVar5 = sleep_thread(param_1);
          if (iVar5 != 0) {
            return iVar5;
          }
        }
        param_1[0xb] = *(int *)(local_3c + 0x4004);
        *(undefined4 *)(local_3c + 0x4000) = 0;
        if (*(int *)(*(int *)(local_3c + 0x4014) + 0x20) != 0) {
          *(byte *)(piVar10 + 6) = *(byte *)(piVar10 + 6) | 0x40;
          uVar6 = local_48 >> 9 | local_44 << 0x17;
          iVar5 = 0x40800;
LAB_00013038:
          piVar10[7] = iVar5;
          piVar10[8] = uVar6;
          return -5;
        }
        iVar5 = local_44 + ((uint)piVar10[2] < local_48);
        uVar6 = *(uint *)(*(int *)(local_3c + 0x4014) + 0x24);
        if ((piVar10[3] - iVar5 < 0) || ((piVar10[3] == iVar5 && (piVar10[2] - local_48 < uVar6))))
        {
          uVar3 = dev_driver_string(local_58);
          local_68 = local_48;
          uStack_64 = local_44;
          local_60 = piVar10[2];
          iStack_5c = piVar10[3];
          printk("<3>%s %s: write %u @ %llu beyond end %llu\n",uVar3,piVar10[0xc],uVar6);
          uVar6 = piVar10[2] - local_48;
        }
        local_38 = local_48;
        uStack_34 = local_44;
        uVar2 = vfs_write(*piVar10,local_3c,uVar6);
        if ((**(uint **)(*(int *)(local_40 + 0xc) + 4) & 1) != 0) {
          return -4;
        }
        if ((int)uVar2 < 0) {
          printk("error in file write: %d\n",uVar2);
          uVar2 = 0;
        }
        else if (uVar2 < uVar6) {
          printk("partial file write: %d/%u\n",uVar2,uVar6);
          uVar2 = uVar2 & 0xfffffe00;
        }
        bVar11 = CARRY4(local_48,uVar2);
        local_48 = local_48 + uVar2;
        local_44 = local_44 + ((int)uVar2 >> 0x1f) + (uint)bVar11;
        param_1[0x202b] = param_1[0x202b] - uVar2;
        if (uVar2 < uVar6) {
          *(byte *)(piVar10 + 6) = *(byte *)(piVar10 + 6) | 0x40;
          iVar5 = 0x30c02;
          uVar6 = local_48 >> 9 | local_44 * 0x800000;
          goto LAB_00013038;
        }
        if (*(int *)(*(int *)(local_3c + 0x4014) + 0x24) !=
            *(int *)(*(int *)(local_3c + 0x4014) + 4)) {
          *(byte *)(param_1 + 0x202d) = *(byte *)(param_1 + 0x202d) | 8;
          return -5;
        }
        local_4c = local_4c - uVar2;
      } while( true );
    }
    iVar5 = 0x52100;
  }
  else {
    iVar5 = 0x72700;
  }
LAB_00012cc8:
  piVar10[7] = iVar5;
  return -0x16;
}



/* ---------------------------------------------------------------- */
/* send_status @ 00013100  (376 bytes) */

int send_status(int *param_1)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  
  iVar3 = param_1[0x2022];
  puVar5 = (undefined4 *)param_1[10];
  while (puVar5[0x1000] != 0) {
    iVar1 = sleep_thread(param_1);
    if (iVar1 != 0) {
      return iVar1;
    }
  }
  if (iVar3 == 0) {
    uVar6 = 0;
    if ((*(byte *)(param_1 + 0x202d) & 0x10) == 0) {
      uVar4 = 0x52500;
    }
    else {
      uVar4 = 0;
    }
  }
  else {
    uVar6 = *(undefined4 *)(iVar3 + 0x20);
    uVar4 = *(uint *)(iVar3 + 0x1c);
  }
  if ((*(byte *)(param_1 + 0x202d) & 4) == 0) {
    if (uVar4 == 0) {
      uVar2 = 0;
    }
    else {
      printk("sending command-failure status\n");
      printk("  sense data: SK x%02x, ASC x%02x, ASCQ x%02x;  info x%x\n",uVar4 >> 0x10 & 0xff,
             uVar4 >> 8 & 0xff,uVar4 & 0xff,uVar6);
      uVar2 = 1;
    }
  }
  else {
    printk("sending phase-error status\n");
    uVar2 = 2;
  }
  *puVar5 = 0x53425355;
  puVar5[1] = param_1[0x202a];
  iVar3 = param_1[0x202b];
  *(undefined1 *)(puVar5 + 3) = uVar2;
  puVar5[2] = iVar3;
  *(undefined4 *)(puVar5[0x1003] + 4) = 0xd;
  *(byte *)(puVar5[0x1003] + 0xc) = *(byte *)(puVar5[0x1003] + 0xc) & 0xfd;
  iVar3 = param_1[1];
  if (iVar3 == 0) {
    uVar6 = dev_driver_string(*param_1 + 0x20);
    printk("<3>%s %s: common->fsg is NULL in %s at %u\n",uVar6,*(undefined4 *)(*param_1 + 0x28),
           "send_status",0x6c1);
    return -5;
  }
  start_transfer(iVar3,*(undefined4 *)(iVar3 + 0x50),puVar5[0x1003],puVar5 + 0x1004,puVar5 + 0x1000)
  ;
  param_1[10] = puVar5[0x1001];
  return 0;
}



/* ---------------------------------------------------------------- */
/* handle_exception @ 000132b0  (1472 bytes) */

void handle_exception(int *param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int extraout_r1;
  code *pcVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  bool bVar10;
  byte bVar11;
  uint in_cpsr;
  undefined8 uVar12;
  undefined4 local_2c0 [2];
  undefined4 local_2b8;
  undefined4 local_2b4;
  undefined1 auStack_b8 [128];
  undefined4 local_38;
  undefined4 uStack_34;
  
  puVar7 = (uint *)((uint)local_2c0 & 0xffffe000);
  while( true ) {
    uVar4 = in_cpsr & 0xffffff00;
    puVar7[1] = puVar7[1] + 1;
    iVar2 = dequeue_signal(puVar7[3],puVar7[3] + 0x248,auStack_b8);
    in_cpsr = uVar4 & 0xffffff00;
    puVar7[1] = puVar7[1] - 1;
    if ((*puVar7 & 2) != 0) {
      preempt_schedule();
    }
    if (iVar2 == 0) break;
    if (iVar2 != 10) {
      if (param_1[0x2024] < 7) {
        printk("Main thread exiting on signal\n");
      }
      raise_exception(param_1,7);
    }
  }
  if (param_1[1] != 0) {
    if (param_1[0x1010] != 0) {
      iVar2 = *(int *)(param_1[1] + 0x50);
      (**(code **)(*(int *)(iVar2 + 8) + 0x14))(iVar2,param_1[0x100f]);
    }
    if (param_1[0x1012] != 0) {
      (**(code **)(*(int *)(*(int *)(param_1[1] + 0x54) + 8) + 0x14))
                (*(int *)(param_1[1] + 0x54),param_1[0x1011]);
    }
    if (param_1[0x2017] != 0) {
      (**(code **)(*(int *)(*(int *)(param_1[1] + 0x50) + 8) + 0x14))
                (*(int *)(param_1[1] + 0x50),param_1[0x2016]);
    }
    if (param_1[0x2019] != 0) {
      (**(code **)(*(int *)(*(int *)(param_1[1] + 0x54) + 8) + 0x14))
                (*(int *)(param_1[1] + 0x54),param_1[0x2018]);
    }
    iVar2 = 0;
    iVar8 = 0;
    do {
      if (1 < iVar2) {
        if (iVar8 == 0) {
          if (((*(byte *)(param_1[1] + 0x4a) & 1) != 0) &&
             (pcVar5 = *(code **)(*(int *)(*(int *)(param_1[1] + 0x50) + 8) + 0x24),
             pcVar5 != (code *)0x0)) {
            (*pcVar5)();
          }
          if (((*(byte *)(param_1[1] + 0x4a) & 2) != 0) &&
             (pcVar5 = *(code **)(*(int *)(*(int *)(param_1[1] + 0x54) + 8) + 0x24),
             pcVar5 != (code *)0x0)) {
            (*pcVar5)();
          }
          goto LAB_000134fc;
        }
        iVar2 = sleep_thread(param_1);
        if (iVar2 != 0) {
          return;
        }
        iVar2 = 0;
        iVar8 = 0;
      }
      iVar9 = iVar2 * 0x1007;
      iVar6 = iVar2 * 0x1007;
      iVar2 = iVar2 + 1;
      iVar8 = iVar8 + param_1[iVar9 + 0x1012] + param_1[iVar6 + 0x1010];
    } while( true );
  }
  uVar3 = dev_driver_string(*param_1 + 0x20);
  local_2c0[0] = 0x9a3;
  printk("<3>%s %s: common->fsg is NULL in %s at %u\n",uVar3,*(undefined4 *)(*param_1 + 0x28),
         "handle_exception");
LAB_000134fc:
  *(int *)(((uint)local_2c0 & 0xffffe000) + 4) = *(int *)(((uint)local_2c0 & 0xffffe000) + 4) + 1;
  uVar4 = 0;
  iVar8 = param_1[0x2024];
  param_1[0x100c] = 0;
  param_1[0x2013] = 0;
  iVar9 = param_1[0x2025];
  iVar2 = 0x8099;
  uVar1 = *(undefined1 *)((int)param_1 + 0x8099);
  if (iVar8 == 1) {
    iVar2 = -8;
  }
  param_1[0xb] = (int)(param_1 + 0xc);
  param_1[10] = (int)(param_1 + 0xc);
  if (iVar8 == 1) {
    param_1[0x2024] = iVar2;
  }
  else {
    iVar2 = 0;
    while (bVar10 = uVar4 < (uint)param_1[0x201f], uVar4 = uVar4 + 1, bVar10) {
      iVar6 = param_1[0x2021] + iVar2;
      *(undefined4 *)(iVar6 + 0x20) = 0;
      *(byte *)(iVar6 + 0x18) = *(byte *)(iVar6 + 0x18) & 0xef;
      *(undefined4 *)(iVar6 + 0x1c) = 0;
      *(byte *)(iVar6 + 0x18) = *(byte *)(iVar6 + 0x18) & 0xbf;
      *(undefined4 *)(iVar6 + 0x24) = 0;
      iVar2 = iVar2 + 200;
    }
    param_1[0x2024] = 0;
  }
  bVar11 = (in_cpsr >> 0x1b & 1) != 0;
  puVar7 = (uint *)((uint)local_2c0 & 0xffffe000);
  puVar7[1] = puVar7[1] - 1;
  if ((*puVar7 & 2) != 0) {
    preempt_schedule();
  }
  switch(iVar8) {
  case 1:
    send_status(param_1);
    *(int *)(((uint)local_2c0 & 0xffffe000) + 4) = *(int *)(((uint)local_2c0 & 0xffffe000) + 4) + 1;
    if (param_1[0x2024] == -8) {
      param_1[0x2024] = 0;
    }
    puVar7 = (uint *)((uint)local_2c0 & 0xffffe000);
    puVar7[1] = puVar7[1] - 1;
    uVar4 = *puVar7;
    break;
  case 2:
    iVar8 = param_1[1];
    if (iVar8 == 0) {
      uVar3 = dev_driver_string(*param_1 + 0x20);
      local_2c0[0] = 0x9ec;
      printk("<3>%s %s: common->fsg is NULL in %s at %u\n",uVar3,*(undefined4 *)(*param_1 + 0x28),
             "handle_exception");
      return;
    }
    iVar2 = (uint)(byte)((iVar8 < 0) << 4 | 4U | bVar11) << 0x1b;
    uVar4 = *(uint *)(iVar8 + 0x4c);
    *(uint *)(iVar8 + 0x4c) = uVar4 & 0xfffffffe;
    if ((uVar4 & 1) != 0) {
      (**(code **)(*(int *)(*(int *)(param_1[1] + 0x50) + 8) + 0x18))(*(int *)(param_1[1] + 0x50),0)
      ;
      iVar2 = extraout_r1;
    }
    if (param_1[8] != iVar9) {
      return;
    }
    goto LAB_00013818;
  default:
    goto switchD_00013600_caseD_3;
  case 4:
    printk("shutdown_server filp=%p\n",**(undefined4 **)(fsg_common + 0x8084));
    if (**(int **)(fsg_common + 0x8084) != 0) {
      local_38 = 25600000;
      uStack_34 = 0;
      __memzero(&local_2b8,0x200);
      local_2b8 = 0x20da6d81;
      local_2b4 = 0x747e09d4;
      *(uint *)(**(int **)(fsg_common + 0x8084) + 0x18) =
           *(uint *)(**(int **)(fsg_common + 0x8084) + 0x18) | 0x101000;
      vfs_write(**(undefined4 **)(fsg_common + 0x8084),&local_2b8,0x200,&local_38);
      vfs_write(**(undefined4 **)(fsg_common + 0x8084),&local_2b8,0x200,&local_38);
    }
  case 5:
    uVar12 = do_set_config(param_1,uVar1);
    iVar2 = (int)((ulonglong)uVar12 >> 0x20);
    if (param_1[8] != iVar9) {
      return;
    }
    if ((int)uVar12 != 0) {
      printk("ep0 set halt\n");
      (**(code **)(*(int *)(param_1[6] + 8) + 0x18))(param_1[6],1);
      return;
    }
LAB_00013818:
    ep0_queue(param_1,iVar2);
    return;
  case 7:
  case 8:
    do_set_config(param_1,0);
    puVar7 = (uint *)((uint)local_2c0 & 0xffffe000);
    puVar7[1] = puVar7[1] + 1;
    param_1[0x2024] = 8;
    puVar7[1] = puVar7[1] - 1;
    uVar4 = *puVar7;
  }
  if ((uVar4 & 2) != 0) {
    preempt_schedule();
  }
switchD_00013600_caseD_3:
  return;
}



/* ---------------------------------------------------------------- */
/* rudolf_setup @ 000138f4  (372 bytes) */

int rudolf_setup(int param_1,char *param_2)

{
  char cVar1;
  ushort uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  size_t __n;
  undefined4 *puVar6;
  uint uVar7;
  bool bVar8;
  
  cVar1 = param_2[1];
  uVar2 = *(ushort *)(param_2 + 2);
  uVar3 = (uint)*(ushort *)(param_2 + 4);
  uVar7 = (uint)*(ushort *)(param_2 + 6);
  puVar6 = *(undefined4 **)(*(int *)(param_1 + 0x1c) + 4);
  if (cVar1 == '[') {
    bVar8 = *param_2 == '@';
LAB_00013968:
    if (bVar8) goto LAB_0001398c;
  }
  else if (cVar1 == '\\') {
    bVar8 = *param_2 == -0x40;
    goto LAB_00013968;
  }
  printk("unknown control req%02x.%02x v%04x i%04x l%d\n",*param_2,cVar1,uVar2,uVar3,uVar7);
LAB_0001398c:
  if ((CONCAT11(*param_2,param_2[1]) == -0x7efa) && (uVar2 >> 8 == 0x22)) {
    __n = uVar7;
    if (0x1c < uVar7) {
      __n = 0x1d;
    }
    memcpy((void *)*puVar6,hs_hid_report_descriptor,__n);
    printk("source/sink req%02x.%02x v%04x i%04x l%d\n",*param_2,param_2[1],uVar2,uVar3,uVar7);
    puVar6[1] = __n;
    *(byte *)(puVar6 + 3) = *(byte *)(puVar6 + 3) & 0xfd;
    iVar5 = *(int *)(**(int **)(param_1 + 0x1c) + 4);
    iVar5 = (**(code **)(*(int *)(iVar5 + 8) + 0x10))(iVar5,puVar6,0x20);
    if (iVar5 < 0) {
      uVar4 = dev_driver_string(**(int **)(param_1 + 0x1c) + 0x20);
      printk("<3>%s %s: source/sinkc response, err %d\n",uVar4,
             *(undefined4 *)(**(int **)(param_1 + 0x1c) + 0x28),iVar5,uVar3,uVar7);
    }
  }
  else {
    iVar5 = -0x5f;
  }
  return iVar5;
}



/* ---------------------------------------------------------------- */
/* usb_descriptor_fillbuf @ 00013a7c  (104 bytes) */

int usb_descriptor_fillbuf(void *param_1,uint param_2,int param_3)

{
  uint __n;
  byte *__src;
  void *__dest;
  int iVar1;
  
  if (param_3 != 0) {
    iVar1 = 0;
    __dest = param_1;
    while( true ) {
      __src = *(byte **)(param_3 + iVar1);
      iVar1 = iVar1 + 4;
      if (__src == (byte *)0x0) {
        return (int)__dest - (int)param_1;
      }
      __n = (uint)*__src;
      if (param_2 < __n) break;
      memcpy(__dest,__src,__n);
      __dest = (void *)((int)__dest + __n);
      param_2 = param_2 - __n;
    }
  }
  return -0x16;
}



/* ---------------------------------------------------------------- */
/* usb_gadget_config_buf @ 00013ae4  (144 bytes) */

int usb_gadget_config_buf(void *param_1,undefined1 *param_2,uint param_3,int param_4)

{
  int iVar1;
  
  if (param_4 != 0 && 8 < param_3) {
    memcpy(param_2,param_1,9);
    iVar1 = usb_descriptor_fillbuf(param_2 + 9,param_3 - 9,param_4);
    if (iVar1 < 0) {
      return iVar1;
    }
    iVar1 = iVar1 + 9;
    if (iVar1 < 0x10000) {
      param_2[7] = ~((byte)~(byte)(((uint)(byte)param_2[7] << 0x19) >> 0x18) >> 1);
      *param_2 = 9;
      param_2[1] = 2;
      param_2[3] = (char)((uint)iVar1 >> 8);
      param_2[2] = (char)iVar1;
      return iVar1;
    }
  }
  return -0x16;
}



/* ---------------------------------------------------------------- */
/* halt_bulk_in_endpoint @ 00013b74  (164 bytes) */

undefined4 halt_bulk_in_endpoint(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = fsg_set_halt(param_1,*(undefined4 *)(param_1 + 0x50));
  if (iVar1 == -0xb) {
    printk("delayed bulk-in endpoint halt\n");
  }
  while( true ) {
    if (iVar1 == 0) {
      return 0;
    }
    if (iVar1 != -0xb) break;
    iVar1 = msleep_interruptible(100);
    if (iVar1 != 0) {
      return 0xfffffffc;
    }
    iVar1 = (**(code **)(*(int *)(*(int *)(param_1 + 0x50) + 8) + 0x18))(*(int *)(param_1 + 0x50),1)
    ;
  }
  uVar2 = dev_driver_string(*(int *)(param_1 + 0x40) + 0x20);
  printk("<4>%s %s: usb_ep_set_halt -> %d\n",uVar2,*(undefined4 *)(*(int *)(param_1 + 0x40) + 0x28),
         iVar1);
  return 0;
}



/* ---------------------------------------------------------------- */
/* fsg_lun_fsync_sub @ 00013c20  (60 bytes) */

void fsg_lun_fsync_sub(int *param_1)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = *param_1;
  bVar2 = *(byte *)(param_1 + 6) >> 1;
  if (iVar1 == 0) {
    bVar2 = bVar2 | 1;
  }
  if ((bVar2 & 1) == 0) {
    vfs_fsync(iVar1,*(undefined4 *)(iVar1 + 0xc),1);
    return;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* do_read @ 00013c5c  (808 bytes) */

int do_read(int *param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined4 *puVar8;
  bool bVar9;
  int local_50 [3];
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint uStack_34;
  
  puVar8 = (undefined4 *)param_1[0x2022];
  if ((char)param_1[0x201b] == '\b') {
    uVar5 = (uint)*(byte *)((int)param_1 + 0x806f) | (uint)*(byte *)((int)param_1 + 0x806d) << 0x10
            | (uint)*(byte *)((int)param_1 + 0x806e) << 8;
  }
  else {
    if ((*(byte *)((int)param_1 + 0x806d) & 0xe7) != 0) {
      uVar4 = 0x52400;
      goto LAB_00013d1c;
    }
    uVar5 = (uint)*(byte *)((int)param_1 + 0x8071) | (uint)*(byte *)((int)param_1 + 0x806e) << 0x18
            | (uint)*(byte *)((int)param_1 + 0x806f) << 0x10 |
            (uint)*(byte *)(param_1 + 0x201c) << 8;
  }
  if ((0 < (int)puVar8[5]) || ((puVar8[5] == 0 && (uVar5 < (uint)puVar8[4])))) {
    local_40 = param_1[0x2029];
    printk("Uread off=%d cnt=%d\n",uVar5,local_40);
    if (local_40 != 0) {
      local_3c = (uint)local_50 & 0xffffe000;
      uVar6 = uVar5 >> 0x17;
      uVar5 = uVar5 << 9;
      while( true ) {
        uVar1 = puVar8[2] - uVar5;
        iVar7 = uVar6 + ((uint)puVar8[2] < uVar5);
        uVar3 = local_40;
        if (0x3fff < local_40) {
          uVar3 = 0x4000;
        }
        if ((0x7fffffff < (uint)(puVar8[3] - iVar7)) || ((puVar8[3] == iVar7 && (uVar1 < uVar3)))) {
          uVar3 = uVar1;
        }
        if (((uVar5 & 0xfff) != 0) && (uVar1 = 0x1000 - (uVar5 & 0xfff), uVar1 <= uVar3)) {
          uVar3 = uVar1;
        }
        iVar7 = param_1[10];
        while (*(int *)(iVar7 + 0x4000) != 0) {
          iVar2 = sleep_thread(param_1);
          if (iVar2 != 0) {
            return iVar2;
          }
        }
        if (uVar3 == 0) {
          *(byte *)(puVar8 + 6) = *(byte *)(puVar8 + 6) | 0x40;
          puVar8[7] = 0x52100;
          puVar8[8] = uVar5 >> 9 | uVar6 << 0x17;
          *(undefined4 *)(*(int *)(iVar7 + 0x400c) + 4) = 0;
          *(undefined4 *)(iVar7 + 0x4000) = 1;
          return -5;
        }
        local_38 = uVar5;
        uStack_34 = uVar6;
        uVar1 = vfs_read(*puVar8,iVar7,uVar3);
        local_44 = **(uint **)(*(int *)(local_3c + 0xc) + 4) & 1;
        if (local_44 != 0) {
          return -4;
        }
        if ((int)uVar1 < 0) {
          printk("error in file read: %d\n",uVar1);
          uVar1 = local_44;
        }
        else if (uVar1 < uVar3) {
          printk("partial file read: %d/%u\n",uVar1,uVar3);
          uVar1 = uVar1 & 0xfffffe00;
        }
        bVar9 = CARRY4(uVar5,uVar1);
        uVar5 = uVar5 + uVar1;
        param_1[0x202b] = param_1[0x202b] - uVar1;
        uVar6 = uVar6 + ((int)uVar1 >> 0x1f) + (uint)bVar9;
        *(uint *)(*(int *)(iVar7 + 0x400c) + 4) = uVar1;
        *(undefined4 *)(iVar7 + 0x4000) = 1;
        if (uVar1 < uVar3) {
          *(byte *)(puVar8 + 6) = *(byte *)(puVar8 + 6) | 0x40;
          puVar8[7] = 0x31100;
          puVar8[8] = uVar5 >> 9 | uVar6 * 0x800000;
          return -5;
        }
        local_40 = local_40 - uVar1;
        if (local_40 == 0) {
          return -5;
        }
        *(byte *)(*(int *)(iVar7 + 0x400c) + 0xc) = *(byte *)(*(int *)(iVar7 + 0x400c) + 0xc) & 0xfd
        ;
        iVar2 = param_1[1];
        if (iVar2 == 0) break;
        local_50[0] = iVar7 + 0x4000;
        start_transfer(iVar2,*(undefined4 *)(iVar2 + 0x50),*(undefined4 *)(iVar7 + 0x400c),
                       iVar7 + 0x4010);
        param_1[10] = *(int *)(iVar7 + 0x4004);
      }
      uVar4 = dev_driver_string(*param_1 + 0x20);
      local_50[0] = 0x331;
      printk("<3>%s %s: common->fsg is NULL in %s at %u\n",uVar4,*(undefined4 *)(*param_1 + 0x28),
             "do_read");
    }
    return -5;
  }
  uVar4 = 0x52100;
LAB_00013d1c:
  puVar8[7] = uVar4;
  return -0x16;
}



/* ---------------------------------------------------------------- */
/* fsg_main_thread @ 00013fc8  (6128 bytes) */

void fsg_main_thread(int *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  int extraout_r1;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  uint *puVar8;
  byte bVar9;
  uint uVar10;
  code *pcVar11;
  uint uVar12;
  char *pcVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  int *piVar18;
  bool bVar19;
  int local_78;
  char *local_74;
  uint *local_6c;
  byte *local_68;
  byte *local_64;
  byte *local_60;
  int *local_5c;
  byte *local_58;
  int *local_54;
  int *local_50;
  byte *local_4c;
  byte *local_48;
  byte *local_44;
  uint local_40;
  int local_3c;
  uint local_38;
  uint uStack_34;
  
  allow_signal(2);
  allow_signal(0xf);
  allow_signal(9);
  allow_signal(10);
  uVar10 = (uint)&local_78 & 0xffffe000;
  uVar5 = *(uint *)(uVar10 + 0x18) | 3;
  *(undefined4 *)(uVar10 + 8) = 0;
  *(uint *)(uVar10 + 0x18) = uVar5;
  coproc_moveto_Domain_Access_Control(uVar5);
  local_6c = (uint *)((uint)&local_78 & 0xffffe000);
  local_50 = param_1 + 0x2035;
  local_68 = (byte *)((int)param_1 + 0x8075);
  local_4c = (byte *)((int)param_1 + 0x8071);
  local_60 = (byte *)((int)param_1 + 0x8073);
  local_44 = (byte *)((int)param_1 + 0x806f);
  local_5c = param_1 + 0x201d;
  local_54 = param_1 + 3;
  local_64 = (byte *)(param_1 + 0x201d);
  local_48 = (byte *)(param_1 + 0x201c);
LAB_00015838:
  if (param_1[0x2024] != 8) goto LAB_00014090;
  puVar8 = (uint *)((uint)&local_78 & 0xffffe000);
  puVar8[1] = puVar8[1] + 1;
  param_1[0x2032] = 0;
  puVar8[1] = puVar8[1] - 1;
  if ((*puVar8 & 2) != 0) {
    preempt_schedule();
  }
  if ((code *)param_1[0x2033] != (code *)0x0) {
    (*(code *)param_1[0x2033])(param_1);
  }
  complete_and_exit(param_1 + 0x202f,0);
  goto LAB_000158c8;
LAB_00014090:
  iVar4 = exception_in_progress(param_1);
  if ((iVar4 == 0) && ((**(uint **)(local_6c[3] + 4) & 1) == 0)) {
    if ((*(byte *)(param_1 + 0x202d) & 0x20) == 0) {
      sleep_thread(param_1);
    }
    else {
      iVar4 = param_1[10];
      do {
        if (*(int *)(iVar4 + 0x4000) == 0) {
          *(undefined4 *)(iVar4 + 0x4008) = 0x1f;
          iVar16 = param_1[0x2023];
          __aeabi_uidivmod(0x1f,iVar16);
          if (extraout_r1 == 0) {
            iVar16 = 0x1f;
          }
          else {
            iVar16 = (iVar16 + 0x1f) - extraout_r1;
          }
          *(int *)(*(int *)(iVar4 + 0x4014) + 4) = iVar16;
          *(byte *)(*(int *)(iVar4 + 0x4014) + 0xc) = *(byte *)(*(int *)(iVar4 + 0x4014) + 0xc) | 4;
          iVar16 = param_1[1];
          if (iVar16 != 0) {
            local_78 = iVar4 + 0x4000;
            start_transfer(iVar16,*(undefined4 *)(iVar16 + 0x54),*(undefined4 *)(iVar4 + 0x4014),
                           iVar4 + 0x4018);
            goto LAB_000141b0;
          }
          uVar2 = dev_driver_string(*param_1 + 0x20);
          local_78 = 0x8aa;
          uVar6 = *(undefined4 *)(*param_1 + 0x28);
          pcVar13 = "get_next_command";
          goto LAB_0001543c;
        }
        iVar16 = sleep_thread(param_1);
      } while (iVar16 == 0);
    }
  }
  else {
    handle_exception(param_1);
  }
  goto LAB_00015838;
  while (iVar16 = sleep_thread(param_1), iVar16 == 0) {
LAB_000141b0:
    if (*(int *)(iVar4 + 0x4000) == 1) {
      iVar16 = param_1[1];
      if (iVar16 == 0) {
        uVar2 = dev_driver_string(*param_1 + 0x20);
        local_78 = 0x8b9;
        printk("<3>%s %s: common->fsg is NULL in %s at %u\n",uVar2,*(undefined4 *)(*param_1 + 0x28),
               "get_next_command");
        iVar16 = -5;
        goto LAB_00014400;
      }
      iVar7 = *(int *)(iVar16 + 0x44);
      puVar3 = *(undefined4 **)(iVar4 + 0x4014);
      piVar18 = (int *)*puVar3;
      if ((puVar3[8] != 0) || ((*(uint *)(iVar16 + 0x4c) & 1) != 0)) goto LAB_000143fc;
      if ((puVar3[9] != 0x1f) || (*piVar18 != 0x43425355)) {
        printk("invalid CBW: len %u sig 0x%x\n",puVar3[9],*piVar18);
        printk("bulk-in set wedge\n");
        iVar7 = *(int *)(*(int *)(iVar16 + 0x50) + 8);
        pcVar11 = *(code **)(iVar7 + 0x1c);
        if (pcVar11 == (code *)0x0) {
          iVar7 = (**(code **)(iVar7 + 0x18))(*(int *)(iVar16 + 0x50),1);
        }
        else {
          iVar7 = (*pcVar11)();
        }
        if (iVar7 == -0xb) {
          printk("delayed bulk-in endpoint wedge\n");
        }
        goto LAB_00014304;
      }
      if ((((7 < *(byte *)((int)piVar18 + 0xd)) || ((*(byte *)(piVar18 + 3) & 0x7f) != 0)) ||
          (uVar5 = (uint)*(byte *)((int)piVar18 + 0xe), uVar5 == 0)) || (0x10 < uVar5)) {
        printk("non-meaningful CBW: lun = %u, flags = 0x%x, cmdlen %u\n",
               *(byte *)((int)piVar18 + 0xd),(char)piVar18[3],*(undefined1 *)((int)piVar18 + 0xe));
        if ((*(byte *)(iVar7 + 0x80b4) & 1) != 0) {
          fsg_set_halt(iVar16,*(undefined4 *)(iVar16 + 0x54));
          halt_bulk_in_endpoint(iVar16);
        }
        goto LAB_000143fc;
      }
      *(uint *)(iVar7 + 0x8068) = uVar5;
      memcpy((void *)(iVar7 + 0x806c),(void *)((int)piVar18 + 0xf),uVar5);
      iVar16 = 0;
      if ((char)piVar18[3] < '\0') {
        uVar2 = 2;
      }
      else {
        uVar2 = 1;
      }
      *(undefined4 *)(iVar7 + 0x809c) = uVar2;
      iVar14 = piVar18[2];
      *(int *)(iVar7 + 0x80a0) = iVar14;
      if (iVar14 == 0) {
        *(undefined4 *)(iVar7 + 0x809c) = 3;
      }
      *(uint *)(iVar7 + 0x8080) = (uint)*(byte *)((int)piVar18 + 0xd);
      *(int *)(iVar7 + 0x80a8) = piVar18[1];
      goto LAB_00014400;
    }
  }
  goto LAB_00015838;
LAB_00014304:
  if (iVar7 != 0) {
    if (iVar7 != -0xb) {
      uVar2 = dev_driver_string(*(int *)(iVar16 + 0x40) + 0x20);
      printk("<4>%s %s: usb_ep_set_wedge -> %d\n",uVar2,
             *(undefined4 *)(*(int *)(iVar16 + 0x40) + 0x28),iVar7);
      goto LAB_0001430c;
    }
    iVar7 = msleep_interruptible(100);
    if (iVar7 != 0) goto LAB_0001430c;
    iVar7 = *(int *)(*(int *)(iVar16 + 0x50) + 8);
    pcVar11 = *(code **)(iVar7 + 0x1c);
    if (pcVar11 == (code *)0x0) {
      iVar7 = (**(code **)(iVar7 + 0x18))(*(int *)(iVar16 + 0x50),1);
    }
    else {
      iVar7 = (*pcVar11)();
    }
    goto LAB_00014304;
  }
LAB_0001430c:
  *(uint *)(iVar16 + 0x4c) = *(uint *)(iVar16 + 0x4c) | 1;
LAB_000143fc:
  iVar16 = -0x16;
LAB_00014400:
  *(undefined4 *)(iVar4 + 0x4000) = 0;
  if (iVar16 != 0) goto LAB_00015838;
  local_6c[1] = local_6c[1] + 1;
  iVar4 = exception_in_progress(param_1);
  if (iVar4 == 0) {
    param_1[0x2024] = -9;
  }
  local_6c[1] = local_6c[1] - 1;
  if ((*local_6c & 2) != 0) {
    preempt_schedule();
  }
  local_58 = (byte *)param_1[10];
  param_1[0xb] = (int)local_58;
  while (iVar4 = *(int *)(local_58 + 0x4000), iVar4 != 0) {
    iVar4 = sleep_thread(param_1);
    if (iVar4 != 0) goto LAB_00015838;
  }
  *(byte *)(param_1 + 0x202d) = *(byte *)(param_1 + 0x202d) & 0xfb;
  *(byte *)(param_1 + 0x202d) = *(byte *)(param_1 + 0x202d) & 0xf7;
  down_read(local_54);
  bVar9 = *(byte *)(param_1 + 0x201b);
  if (bVar9 == 0x25) {
    param_1[0x2029] = 8;
    local_78 = 1;
    local_74 = "READ CAPACITY";
    uVar5 = check_command(param_1,10,2,0x13c);
    if (uVar5 == 0) {
      if ((*(byte *)(param_1 + 0x201d) < 2) &&
         (*(byte *)(param_1 + 0x201d) != 0 ||
          ((*local_4c == 0 && *(char *)((int)param_1 + 0x806e) == '\0') && *local_44 == 0) &&
          *local_48 == 0)) {
        iVar4 = *(int *)(param_1[0x2022] + 0x10) + -1;
        local_58[3] = (byte)iVar4;
        local_58[7] = 0;
        local_58[4] = 0;
        local_58[5] = 0;
        *local_58 = (byte)((uint)iVar4 >> 0x18);
        local_58[1] = (byte)((uint)iVar4 >> 0x10);
        local_58[2] = (byte)((uint)iVar4 >> 8);
        local_58[6] = 2;
        uVar5 = 8;
      }
      else {
        uVar5 = 0xffffffea;
        *(undefined4 *)(param_1[0x2022] + 0x1c) = 0x52400;
      }
    }
    goto LAB_00015370;
  }
  if (bVar9 < 0x26) {
    if (bVar9 == 0x12) {
      param_1[0x2029] = (uint)*(byte *)(param_1 + 0x201c);
      local_74 = "INQUIRY";
      local_78 = iVar4;
      uVar5 = check_command(param_1,6,2,0x10);
      if (uVar5 == 0) {
        iVar4 = param_1[0x2022];
        if (iVar4 == 0) {
          *(byte *)(param_1 + 0x202d) = *(byte *)(param_1 + 0x202d) | 0x10;
          __memzero(local_58,0x24);
          *local_58 = 0x7f;
          local_58[4] = 0x1f;
        }
        else {
          bVar9 = *(byte *)(iVar4 + 0x18) & 8;
          if ((*(byte *)(iVar4 + 0x18) & 8) != 0) {
            bVar9 = 5;
          }
          *local_58 = bVar9;
          bVar9 = *(byte *)(iVar4 + 0x18) & 4;
          if ((*(byte *)(iVar4 + 0x18) & 4) != 0) {
            bVar9 = 0x80;
          }
          local_58[1] = bVar9;
          local_58[3] = 2;
          local_58[2] = 2;
          local_58[7] = 0;
          local_58[4] = 0x1f;
          local_58[5] = 0;
          local_58[6] = 0;
          memcpy(local_58 + 8,local_50,0x1d);
        }
        uVar5 = 0x24;
      }
      goto LAB_00015370;
    }
    if (bVar9 < 0x13) {
      if (bVar9 == 3) {
        param_1[0x2029] = (uint)*(byte *)(param_1 + 0x201c);
        local_74 = "REQUEST SENSE";
        local_78 = iVar4;
        uVar5 = check_command(param_1,6,2,0x10);
        if (uVar5 == 0) {
          iVar4 = param_1[0x2022];
          if (iVar4 == 0) {
            *(byte *)(param_1 + 0x202d) = *(byte *)(param_1 + 0x202d) | 0x10;
            uVar6 = 0x52500;
            uVar2 = 0;
            bVar9 = 0;
          }
          else {
            bVar9 = *(byte *)(iVar4 + 0x18);
            uVar6 = *(undefined4 *)(iVar4 + 0x1c);
            uVar2 = *(undefined4 *)(iVar4 + 0x20);
            *(byte *)(iVar4 + 0x18) = bVar9 & 0xbf;
            bVar9 = (bVar9 & 0x40) << 1;
            *(undefined4 *)(iVar4 + 0x1c) = 0;
            *(undefined4 *)(iVar4 + 0x20) = 0;
          }
          __memzero(local_58,0x12);
          local_58[4] = (byte)((uint)uVar2 >> 0x10);
          *local_58 = bVar9 | 0x70;
          local_58[2] = (byte)((uint)uVar6 >> 0x10);
          local_58[3] = (byte)((uint)uVar2 >> 0x18);
          local_58[5] = (byte)((uint)uVar2 >> 8);
          local_58[6] = (byte)uVar2;
          local_58[7] = 10;
          local_58[0xc] = (byte)((uint)uVar6 >> 8);
          local_58[0xd] = (byte)uVar6;
          uVar5 = 0x12;
        }
        goto LAB_00015370;
      }
      if (bVar9 < 4) {
        if (bVar9 == 0) {
          param_1[0x2029] = 0;
          local_78 = 1;
          local_74 = "TEST UNIT READY";
          uVar5 = check_command(param_1,6,3,0);
          goto LAB_00015370;
        }
      }
      else {
        if (bVar9 == 8) {
          if (*(byte *)(param_1 + 0x201c) == 0) {
            iVar4 = 0x20000;
          }
          else {
            iVar4 = (uint)*(byte *)(param_1 + 0x201c) << 9;
          }
          param_1[0x2029] = iVar4;
          uVar2 = 6;
          uVar6 = 0x1e;
          local_74 = "READ(6)";
          goto LAB_000148f0;
        }
        if (bVar9 == 10) {
          if (*(byte *)(param_1 + 0x201c) == 0) {
            iVar4 = 0x20000;
          }
          else {
            iVar4 = (uint)*(byte *)(param_1 + 0x201c) << 9;
          }
          param_1[0x2029] = iVar4;
          uVar2 = 6;
          uVar6 = 0x1e;
          local_74 = "WRITE(6)";
          goto LAB_000152fc;
        }
      }
    }
    else {
      if (bVar9 == 0x1b) {
        param_1[0x2029] = 0;
        local_74 = "START-STOP UNIT";
        local_78 = iVar4;
        uVar5 = check_command(param_1,6,3,0x12);
        if (uVar5 != 0) goto LAB_00015370;
        iVar4 = param_1[0x2022];
        if (iVar4 != 0) {
          if ((*(byte *)(iVar4 + 0x18) & 4) != 0) goto LAB_00015370;
          *(undefined4 *)(iVar4 + 0x1c) = 0x52000;
        }
LAB_00014e0c:
        uVar5 = 0xffffffea;
        goto LAB_00015370;
      }
      if (bVar9 < 0x1c) {
        if (bVar9 == 0x15) {
          param_1[0x2029] = (uint)*(byte *)(param_1 + 0x201c);
          uVar2 = 6;
          uVar6 = 0x12;
          local_74 = "MODE SELECT(6)";
LAB_000146e8:
          local_78 = iVar4;
          uVar5 = check_command(param_1,uVar2,1,uVar6);
          if (uVar5 == 0) {
            uVar5 = do_mode_select(param_1,local_58);
          }
          goto LAB_00015370;
        }
        if (bVar9 == 0x1a) {
          param_1[0x2029] = (uint)*(byte *)(param_1 + 0x201c);
          uVar2 = 6;
          uVar6 = 0x16;
          local_74 = "MODE SENSE(6)";
          goto LAB_00014768;
        }
      }
      else {
        if (bVar9 == 0x1e) {
          param_1[0x2029] = 0;
          local_74 = "PREVENT-ALLOW MEDIUM REMOVAL";
          local_78 = iVar4;
          uVar5 = check_command(param_1,6,3,0x10);
          if (uVar5 != 0) goto LAB_00015370;
          iVar16 = param_1[0x2022];
          if (iVar16 == 0) goto LAB_00014e0c;
          if ((*(byte *)(iVar16 + 0x18) & 4) != 0) {
            bVar9 = *(byte *)(param_1 + 0x201c);
            if ((bVar9 & 0xfe) != 0) {
              uVar5 = 0xffffffea;
              uVar2 = 0x52400;
              goto LAB_00014e64;
            }
            if (((bVar9 & 1) == 0 & *(byte *)(iVar16 + 0x18) >> 4) != 0) {
              fsg_lun_fsync_sub(iVar16);
            }
            *(byte *)(iVar16 + 0x18) = *(byte *)(iVar16 + 0x18) & 0xef | (bVar9 & 1) << 4;
            goto LAB_00015370;
          }
          *(undefined4 *)(iVar16 + 0x1c) = 0x52000;
          goto LAB_00014e0c;
        }
        if (bVar9 == 0x23) {
          param_1[0x2029] = (uint)CONCAT11(*(undefined1 *)((int)param_1 + 0x8073),(char)*local_5c);
          local_78 = 1;
          local_74 = "READ FORMAT CAPACITIES";
          uVar5 = check_command(param_1,10,2,0x180);
          if (uVar5 == 0) {
            iVar4 = param_1[0x2022];
            local_58[3] = 8;
            local_58[2] = 0;
            local_58[1] = 0;
            *local_58 = 0;
            uVar2 = *(undefined4 *)(iVar4 + 0x10);
            local_58[4] = (byte)((uint)uVar2 >> 0x18);
            local_58[5] = (byte)((uint)uVar2 >> 0x10);
            local_58[6] = (byte)((uint)uVar2 >> 8);
            local_58[7] = (byte)uVar2;
            local_58[9] = 0;
            local_58[10] = 2;
            local_58[0xb] = 0;
            uVar5 = 0xc;
            local_58[8] = 2;
          }
          goto LAB_00015370;
        }
      }
    }
  }
  else if (bVar9 == 0x43) {
    if ((param_1[0x2022] != 0) && ((*(byte *)(param_1[0x2022] + 0x18) & 8) != 0)) {
      param_1[0x2029] = (uint)CONCAT11(*(undefined1 *)((int)param_1 + 0x8073),(char)*local_5c);
      local_78 = 1;
      local_74 = "READ TOC";
      uVar5 = check_command(param_1,10,2,0x1c2);
      if (uVar5 == 0) {
        piVar18 = (int *)param_1[0x2022];
        bVar9 = *(byte *)((int)param_1 + 0x806d);
        if (*(byte *)((int)param_1 + 0x8072) < 2 && (bVar9 & 0xfd) == 0) {
          __memzero(local_58,0x14);
          bVar9 = bVar9 & 2;
          local_58[1] = 0x12;
          local_58[6] = 1;
          local_58[2] = 1;
          local_58[3] = 1;
          local_58[5] = 0x16;
          store_cdrom_address(local_58 + 8,bVar9,0);
          local_58[0xd] = 0x16;
          local_58[0xe] = 0xaa;
          store_cdrom_address(local_58 + 0x10,bVar9,piVar18[4]);
          uVar5 = 0x14;
        }
        else {
LAB_00014f4c:
          iVar4 = 0x52400;
LAB_00014f54:
          uVar5 = 0xffffffea;
          piVar18[7] = iVar4;
        }
      }
      goto LAB_00015370;
    }
  }
  else if (bVar9 < 0x44) {
    if (bVar9 == 0x2a) {
      param_1[0x2029] = (uint)CONCAT11(*(undefined1 *)((int)param_1 + 0x8073),(char)*local_5c) << 9;
      uVar2 = 10;
      uVar6 = 0x1be;
      local_74 = "WRITE(10)";
LAB_000152fc:
      local_78 = 1;
      uVar5 = check_command(param_1,uVar2,1,uVar6);
      if (uVar5 == 0) {
        uVar5 = do_write(param_1);
      }
      goto LAB_00015370;
    }
    if (bVar9 < 0x2b) {
      if (bVar9 == 0x28) {
        param_1[0x2029] =
             (uint)CONCAT11(*(undefined1 *)((int)param_1 + 0x8073),(char)*local_5c) << 9;
        uVar2 = 10;
        uVar6 = 0x1be;
        local_74 = "READ(10)";
        goto LAB_000148f0;
      }
    }
    else {
      if (bVar9 == 0x2f) {
        param_1[0x2029] = 0;
        local_78 = 1;
        local_74 = "VERIFY";
        uVar5 = check_command(param_1,10,3,0x1be);
        if (uVar5 != 0) goto LAB_00015370;
        piVar18 = (int *)param_1[0x2022];
        local_3c = param_1[10];
        uVar12 = (uint)*local_4c | (uint)*(byte *)((int)param_1 + 0x806e) << 0x18 |
                 (uint)*local_44 << 0x10;
        uVar10 = uVar12 | (uint)*local_48 << 8;
        if ((piVar18[5] < 1) && ((piVar18[5] != 0 || ((uint)piVar18[4] <= uVar10)))) {
          iVar4 = 0x52100;
          goto LAB_00014f54;
        }
        if ((*(byte *)((int)param_1 + 0x806d) & 0xef) != 0) goto LAB_00014f4c;
        uVar17 = (uint)CONCAT11(*(undefined1 *)((int)param_1 + 0x8073),(char)*local_5c);
        if (uVar17 == 0) {
          uVar5 = 0xfffffffb;
          goto LAB_00015370;
        }
        fsg_lun_fsync_sub(piVar18);
        if (((**(uint **)(local_6c[3] + 4) & 1) != 0) ||
           (invalidate_mapping_pages
                      (*(undefined4 *)(*(int *)(*(int *)(*piVar18 + 0xc) + 0xc) + 0x98),0,0xffffffff
                      ), (**(uint **)(local_6c[3] + 4) & 1) != 0)) goto LAB_00015224;
        local_40 = uVar17 << 9;
        uVar12 = uVar12 >> 0x17;
        uVar10 = uVar10 << 9;
        goto LAB_00015214;
      }
      if (bVar9 == 0x35) {
        param_1[0x2029] = 0;
        local_78 = 1;
        local_74 = "SYNCHRONIZE CACHE";
        uVar5 = check_command(param_1,10,3,0x1bc);
        if (uVar5 == 0) {
          iVar16 = param_1[0x2022];
          iVar4 = fsg_lun_fsync_sub(iVar16);
          if (iVar4 != 0) {
            uVar2 = 0x30c02;
LAB_00014e64:
            *(undefined4 *)(iVar16 + 0x1c) = uVar2;
          }
        }
        goto LAB_00015370;
      }
    }
  }
  else {
    if (bVar9 == 0x5a) {
      local_74 = "MODE SENSE(10)";
      param_1[0x2029] = (uint)CONCAT11(*(undefined1 *)((int)param_1 + 0x8073),(char)*local_5c);
      uVar6 = 0x186;
      uVar2 = 10;
LAB_00014768:
      local_78 = iVar4;
      uVar5 = check_command(param_1,uVar2,2,uVar6);
      if (uVar5 == 0) {
        uVar5 = do_mode_sense(param_1,local_58);
      }
      goto LAB_00015370;
    }
    if (bVar9 < 0x5b) {
      if (bVar9 == 0x44) {
        if ((param_1[0x2022] != 0) && ((*(byte *)(param_1[0x2022] + 0x18) & 8) != 0)) {
          param_1[0x2029] = (uint)CONCAT11(*(undefined1 *)((int)param_1 + 0x8073),(char)*local_5c);
          local_78 = 1;
          local_74 = "READ HEADER";
          uVar5 = check_command(param_1,10,2,0x1be);
          if (uVar5 != 0) goto LAB_00015370;
          bVar9 = *(byte *)((int)param_1 + 0x806d);
          iVar4 = param_1[0x2022];
          if ((bVar9 & 0xfd) == 0) {
            uVar5 = (uint)*local_4c | (uint)*(byte *)((int)param_1 + 0x806e) << 0x18 |
                    (uint)*local_44 << 0x10 | (uint)*local_48 << 8;
            if ((0 < *(int *)(iVar4 + 0x14)) ||
               ((*(int *)(iVar4 + 0x14) == 0 && (uVar5 < *(uint *)(iVar4 + 0x10))))) {
              __memzero(local_58,8);
              *local_58 = 1;
              store_cdrom_address(local_58 + 4,bVar9 & 2,uVar5);
              uVar5 = 8;
              goto LAB_00015370;
            }
            uVar2 = 0x52100;
          }
          else {
            uVar2 = 0x52400;
          }
          uVar5 = 0xffffffea;
          *(undefined4 *)(iVar4 + 0x1c) = uVar2;
          goto LAB_00015370;
        }
      }
      else if (bVar9 == 0x55) {
        local_74 = "MODE SELECT(10)";
        param_1[0x2029] = (uint)CONCAT11(*(undefined1 *)((int)param_1 + 0x8073),(char)*local_5c);
        uVar6 = 0x182;
        uVar2 = 10;
        goto LAB_000146e8;
      }
    }
    else {
      if (bVar9 == 0xa8) {
        param_1[0x2029] = ((uint)*local_68 | (uint)*local_60 << 0x10 | (uint)*local_64 << 8) << 9;
        uVar6 = 0x3fe;
        local_74 = "READ(12)";
        uVar2 = 0xc;
LAB_000148f0:
        local_78 = 1;
        uVar5 = check_command(param_1,uVar2,2,uVar6);
        if (uVar5 == 0) {
          uVar5 = do_read(param_1);
        }
        goto LAB_00015370;
      }
      if (bVar9 == 0xaa) {
        param_1[0x2029] = ((uint)*local_68 | (uint)*local_60 << 0x10 | (uint)*local_64 << 8) << 9;
        uVar6 = 0x3fe;
        local_74 = "WRITE(12)";
        uVar2 = 0xc;
        goto LAB_000152fc;
      }
    }
  }
  param_1[0x2029] = 0;
  sprintf(unknown_33896,"Unknown x%02x",(uint)*(byte *)(param_1 + 0x201b));
  local_78 = 0;
  local_74 = unknown_33896;
  uVar5 = check_command(param_1,param_1[0x201a],0,0xff);
  if (uVar5 == 0) {
    uVar5 = 0xffffffea;
    *(undefined4 *)(param_1[0x2022] + 0x1c) = 0x52000;
  }
  goto LAB_00015370;
LAB_00015214:
  if (local_40 == 0) goto LAB_00015370;
  uVar1 = piVar18[2] - uVar10;
  iVar4 = uVar12 + ((uint)piVar18[2] < uVar10);
  uVar17 = local_40;
  if (0x3fff < local_40) {
    uVar17 = 0x4000;
  }
  if ((0x7fffffff < (uint)(piVar18[3] - iVar4)) || ((piVar18[3] == iVar4 && (uVar1 < uVar17)))) {
    uVar17 = uVar1;
  }
  if (uVar17 == 0) {
    *(byte *)(piVar18 + 6) = *(byte *)(piVar18 + 6) | 0x40;
    uVar10 = uVar10 >> 9 | uVar12 << 0x17;
    iVar4 = 0x52100;
LAB_000151f4:
    piVar18[7] = iVar4;
    piVar18[8] = uVar10;
    goto LAB_00015370;
  }
  local_38 = uVar10;
  uStack_34 = uVar12;
  uVar1 = vfs_read(*piVar18,local_3c,uVar17);
  if ((**(uint **)(local_6c[3] + 4) & 1) != 0) goto LAB_00015224;
  if ((int)uVar1 < 0) {
    printk("error in file verify: %d\n",uVar1);
LAB_000151dc:
    *(byte *)(piVar18 + 6) = *(byte *)(piVar18 + 6) | 0x40;
    iVar4 = 0x31100;
    uVar10 = uVar10 >> 9 | uVar12 << 0x17;
    goto LAB_000151f4;
  }
  if (uVar1 < uVar17) {
    printk("partial file verify: %d/%u\n",uVar1,uVar17);
    uVar1 = uVar1 & 0xfffffe00;
  }
  if (uVar1 == 0) goto LAB_000151dc;
  bVar19 = CARRY4(uVar10,uVar1);
  uVar10 = uVar10 + uVar1;
  local_40 = local_40 - uVar1;
  uVar12 = uVar12 + ((int)uVar1 >> 0x1f) + (uint)bVar19;
  goto LAB_00015214;
LAB_00015224:
  uVar5 = 0xfffffffc;
LAB_00015370:
  up_read(local_54);
  if ((uVar5 == 0xfffffffc) || ((**(uint **)(local_6c[3] + 4) & 1) != 0)) goto LAB_00015838;
  if (uVar5 == 0xffffffea) {
    uVar5 = 0;
LAB_000153ac:
    if (param_1[0x2027] == 2) {
      uVar10 = param_1[0x2029];
      if (uVar5 < (uint)param_1[0x2029]) {
        uVar10 = uVar5;
      }
      *(uint *)(*(int *)(local_58 + 0x400c) + 4) = uVar10;
      local_58[0x4000] = 1;
      local_58[0x4001] = 0;
      local_58[0x4002] = 0;
      local_58[0x4003] = 0;
      param_1[0x202b] = param_1[0x202b] - uVar10;
    }
  }
  else if (-1 < (int)uVar5) goto LAB_000153ac;
LAB_000158c8:
  iVar16 = param_1[10];
  iVar4 = param_1[0x2027];
  if (iVar4 == 1) {
    if (param_1[0x202b] != 0) {
      if ((*(byte *)(param_1 + 0x202d) & 8) == 0) {
        do {
          while( true ) {
            iVar4 = param_1[0xb];
            if (*(int *)(iVar4 + 0x4000) != 0) break;
            if (param_1[0x202c] == 0) goto LAB_0001576c;
LAB_0001567c:
            iVar4 = param_1[10];
            if ((*(int *)(iVar4 + 0x4000) == 0) && (uVar5 = param_1[0x202c], uVar5 != 0)) {
              if (0x3fff < uVar5) {
                uVar5 = 0x4000;
              }
              *(uint *)(*(int *)(iVar4 + 0x4014) + 4) = uVar5;
              *(uint *)(iVar4 + 0x4008) = uVar5;
              *(byte *)(*(int *)(iVar4 + 0x4014) + 0xc) =
                   *(byte *)(*(int *)(iVar4 + 0x4014) + 0xc) | 4;
              iVar16 = param_1[1];
              if (iVar16 == 0) {
                uVar2 = dev_driver_string(*param_1 + 0x20);
                local_78 = 0x61d;
                uVar6 = *(undefined4 *)(*param_1 + 0x28);
                pcVar13 = "throw_away_data";
                goto LAB_0001543c;
              }
              local_78 = iVar4 + 0x4000;
              start_transfer(iVar16,*(undefined4 *)(iVar16 + 0x54),*(undefined4 *)(iVar4 + 0x4014),
                             iVar4 + 0x4018);
              iVar4 = *(int *)(iVar4 + 0x4004);
              param_1[0x202c] = param_1[0x202c] - uVar5;
              param_1[10] = iVar4;
            }
            else {
              iVar4 = sleep_thread(param_1);
              if (iVar4 != 0) goto LAB_00015838;
            }
          }
          if (*(int *)(iVar4 + 0x4000) != 1) goto LAB_0001567c;
          *(undefined4 *)(iVar4 + 0x4000) = 0;
          param_1[0xb] = *(int *)(iVar4 + 0x4004);
          iVar4 = *(int *)(iVar4 + 0x4014);
        } while ((*(int *)(iVar4 + 0x24) == *(int *)(iVar4 + 4)) && (*(int *)(iVar4 + 0x20) == 0));
      }
      raise_exception(param_1,1);
      goto LAB_00015838;
    }
  }
  else if (iVar4 == 0) {
    if ((*(byte *)(param_1 + 0x202d) & 1) != 0) {
      iVar4 = param_1[1];
      if (iVar4 == 0) {
        uVar2 = dev_driver_string(*param_1 + 0x20);
        iVar4 = *param_1;
        local_78 = 0x63f;
        goto LAB_00015430;
      }
      fsg_set_halt(iVar4,*(undefined4 *)(iVar4 + 0x54));
      iVar4 = halt_bulk_in_endpoint(param_1[1]);
      if (iVar4 != 0) goto LAB_00015838;
    }
  }
  else if ((iVar4 == 2) && (param_1[0x2028] != 0)) {
    if (param_1[0x202b] == 0) {
      *(byte *)(*(int *)(iVar16 + 0x400c) + 0xc) = *(byte *)(*(int *)(iVar16 + 0x400c) + 0xc) & 0xfd
      ;
      iVar4 = param_1[1];
      if (iVar4 == 0) {
        uVar2 = dev_driver_string(*param_1 + 0x20);
        iVar4 = *param_1;
        local_78 = 0x651;
        goto LAB_00015430;
      }
      local_78 = iVar16 + 0x4000;
      start_transfer(iVar4,*(undefined4 *)(iVar4 + 0x50),*(undefined4 *)(iVar16 + 0x400c),
                     iVar16 + 0x4010);
      param_1[10] = *(int *)(iVar16 + 0x4004);
    }
    else {
      iVar4 = param_1[1];
      if (iVar4 == 0) {
        uVar2 = dev_driver_string(*param_1 + 0x20);
        iVar4 = *param_1;
        local_78 = 0x664;
LAB_00015430:
        uVar6 = *(undefined4 *)(iVar4 + 0x28);
        pcVar13 = "finish_reply";
LAB_0001543c:
        printk("<3>%s %s: common->fsg is NULL in %s at %u\n",uVar2,uVar6,pcVar13);
        goto LAB_00015838;
      }
      iVar15 = *(int *)(*(int *)(iVar4 + 0x44) + 0x28);
      uVar5 = *(uint *)(*(int *)(iVar15 + 0x400c) + 4);
      *(undefined4 *)(iVar15 + 0x4000) = 0;
      iVar16 = *(int *)(iVar4 + 0x44);
      iVar7 = 0x80b0;
      iVar14 = *(int *)(iVar16 + 0x80ac) + uVar5;
      while (*(int *)(iVar7 + iVar16) = iVar14, *(int *)(*(int *)(iVar4 + 0x44) + 0x80b0) != 0) {
        while (*(int *)(iVar15 + 0x4000) != 0) {
          iVar16 = sleep_thread(*(undefined4 *)(iVar4 + 0x44));
          if (iVar16 != 0) goto LAB_00015838;
        }
        uVar10 = *(uint *)(*(int *)(iVar4 + 0x44) + 0x80b0);
        if (0x3fff < uVar10) {
          uVar10 = 0x4000;
        }
        if (uVar10 != uVar5) {
          __memzero(iVar15 + uVar5);
        }
        local_78 = iVar15 + 0x4000;
        *(uint *)(*(int *)(iVar15 + 0x400c) + 4) = uVar10;
        uVar5 = 0;
        *(byte *)(*(int *)(iVar15 + 0x400c) + 0xc) =
             *(byte *)(*(int *)(iVar15 + 0x400c) + 0xc) & 0xfd;
        start_transfer(iVar4,*(undefined4 *)(iVar4 + 0x50),*(undefined4 *)(iVar15 + 0x400c),
                       iVar15 + 0x4010);
        iVar15 = *(int *)(iVar15 + 0x4004);
        iVar16 = 0x80b0;
        *(int *)(*(int *)(iVar4 + 0x44) + 0x28) = iVar15;
        iVar7 = *(int *)(iVar4 + 0x44);
        iVar14 = *(int *)(iVar7 + 0x80b0) - uVar10;
      }
    }
  }
LAB_0001576c:
  local_6c[1] = local_6c[1] + 1;
  iVar4 = exception_in_progress(param_1);
  if (iVar4 == 0) {
    param_1[0x2024] = -8;
  }
  local_6c[1] = local_6c[1] - 1;
  if ((*local_6c & 2) != 0) {
    preempt_schedule();
  }
  iVar4 = send_status(param_1);
  if (iVar4 == 0) {
    local_6c[1] = local_6c[1] + 1;
    iVar4 = exception_in_progress(param_1);
    if (iVar4 == 0) {
      param_1[0x2024] = 0;
    }
    local_6c[1] = local_6c[1] - 1;
    if ((*local_6c & 2) != 0) {
      preempt_schedule();
    }
  }
  goto LAB_00015838;
}



/* ---------------------------------------------------------------- */
/* zero_bind @ 000158ec  (1928 bytes) */

int * zero_bind(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  char *pcVar8;
  undefined1 uVar9;
  int *piVar10;
  char *pcVar11;
  int iVar12;
  char *pcVar13;
  char *pcVar14;
  int iVar15;
  int *piVar16;
  undefined1 *puVar17;
  char *pcVar18;
  uint uVar19;
  int local_8c;
  undefined4 local_88;
  char *local_4c;
  char *local_48;
  int local_44;
  int local_40;
  char *local_3c;
  char *local_38;
  ushort local_34;
  char local_32;
  
  iVar5 = *param_1;
  piVar1 = (int *)usb_string_id();
  if ((int)piVar1 < 0) {
    return piVar1;
  }
  strings_dev[0] = SUB41(piVar1,0);
  device_desc[0xe] = strings_dev[0];
  piVar1 = (int *)usb_string_id(param_1);
  if ((int)piVar1 < 0) {
    return piVar1;
  }
  strings_dev[8] = SUB41(piVar1,0);
  device_desc[0xf] = strings_dev[8];
  piVar1 = (int *)usb_string_id(param_1);
  if ((int)piVar1 < 0) {
    return piVar1;
  }
  strings_dev[0x10] = SUB41(piVar1,0);
  uVar7 = fsg_mod_data._144_4_;
  if ((fsg_mod_data._144_4_ == 0) && (uVar7 = fsg_mod_data._128_4_, fsg_mod_data._128_4_ == 0)) {
    uVar7 = 1;
  }
  if (7 < uVar7) {
    uVar7 = 8;
  }
  puVar17 = fsg_mod_data;
  iVar12 = 0;
  device_desc[0x10] = strings_dev[0x10];
  for (uVar19 = 0; uVar2 = fsg_mod_data._136_4_, uVar19 < uVar7; uVar19 = uVar19 + 1) {
    iVar4 = *(int *)((int)puVar17 + 0x60);
    *(bool *)((int)&local_88 + iVar12) = *(int *)((int)puVar17 + 0x20) != 0;
    *(bool *)((int)&local_88 + iVar12 + 2) = iVar4 != 0;
    if (uVar19 < (uint)uVar2) {
      uVar9 = 0;
      if (*(int *)((int)puVar17 + 0x40) != 0) {
        uVar9 = 1;
      }
    }
    else {
      uVar9 = 1;
    }
    *(undefined1 *)((int)&local_88 + iVar12 + 1) = uVar9;
    if (((uint)fsg_mod_data._128_4_ <= uVar19) || (pcVar14 = *(char **)puVar17, *pcVar14 == '\0')) {
      pcVar14 = (char *)0x0;
    }
    *(char **)((int)&local_8c + iVar12) = pcVar14;
    iVar12 = iVar12 + 8;
    puVar17 = (undefined1 *)((int)puVar17 + 4);
  }
  local_32 = fsg_mod_data[0x94];
  local_40 = 0;
  local_4c = (char *)0x0;
  local_48 = (char *)0x0;
  local_3c = (char *)0x0;
  local_38 = (char *)0x0;
  local_34 = 0xffff;
  local_44 = 0;
  iVar12 = *param_1;
  if (7 < uVar7 - 1) {
    uVar2 = dev_driver_string(iVar12 + 0x20);
    printk("<3>%s %s: invalid number of LUNs: %u\n",uVar2,*(undefined4 *)(iVar12 + 0x28),uVar7);
    piVar1 = (int *)0xffffffea;
    goto LAB_00015f88;
  }
  piVar1 = (int *)__get_free_pages(0xc0d0,4);
  if (piVar1 == (int *)0x0) {
LAB_00015b2c:
    piVar1 = (int *)0xfffffff4;
  }
  else {
    *(byte *)(piVar1 + 0x202d) = *(byte *)(piVar1 + 0x202d) | 2;
    *piVar1 = iVar12;
    piVar1[0x2034] = local_40;
    piVar1[6] = *(int *)(iVar12 + 4);
    piVar1[7] = param_1[1];
    if (fsg_strings[0] == '\0') {
      piVar3 = (int *)usb_string_id(param_1);
      if (-1 < (int)piVar3) {
        fsg_strings[0] = (char)piVar3;
        fsg_intf_desc[8] = fsg_strings[0];
        goto LAB_00015b08;
      }
      kfree(piVar1);
    }
    else {
LAB_00015b08:
      iVar4 = __kmalloc(uVar7 * 200,0x80d0);
      if (iVar4 == 0) {
        kfree(piVar1);
        goto LAB_00015b2c;
      }
      piVar1[0x2021] = iVar4;
      __init_rwsem(piVar1 + 3,"&common->filesem",&UsbSpeedDefault);
      piVar16 = &local_8c;
      for (iVar15 = 0; iVar15 < (int)uVar7; iVar15 = iVar15 + 1) {
        if (*(char *)((int)piVar16 + 6) == '\0') {
          bVar6 = 0;
        }
        else {
          bVar6 = 8;
        }
        *(byte *)(iVar4 + 0x18) = bVar6 | *(byte *)(iVar4 + 0x18) & 0xf7;
        if ((piVar16[1] & 0xff00ffU) == 0) {
          bVar6 = 0;
        }
        else {
          bVar6 = 2;
        }
        *(byte *)(iVar4 + 0x18) = bVar6 | *(byte *)(iVar4 + 0x18) & 0xfd;
        *(byte *)(iVar4 + 0x18) =
             *(byte *)(iVar4 + 0x18) & 0xfb | (*(byte *)((int)piVar16 + 5) & 1) << 2;
        piVar10 = (int *)(iVar4 + 0x28);
        *piVar10 = iVar12 + 0x20;
        *(code **)(iVar4 + 0xc4) = fsg_lun_release;
        dev_set_drvdata(piVar10,piVar1 + 3);
        pcVar14 = "lun%d";
        if (local_4c != (char *)0x0) {
          pcVar14 = local_4c;
        }
        dev_set_name(piVar10,pcVar14,iVar15);
        piVar3 = (int *)device_register(piVar10);
        if (piVar3 != (int *)0x0) {
          uVar2 = dev_driver_string(*piVar1 + 0x20);
          printk("<6>%s %s: failed to register LUN%d: %d\n",uVar2,*(undefined4 *)(*piVar1 + 0x28),
                 iVar15,piVar3);
          piVar1[0x201f] = iVar15;
          goto LAB_00015f60;
        }
        piVar3 = (int *)device_create_file(piVar10,dev_attr_ro);
        if (((piVar3 != (int *)0x0) ||
            (piVar3 = (int *)device_create_file(piVar10,dev_attr_file), piVar3 != (int *)0x0)) ||
           (piVar3 = (int *)device_create_file(piVar10,dev_attr_active), piVar3 != (int *)0x0)) {
LAB_00015f54:
          piVar1[0x201f] = iVar15 + 1;
          goto LAB_00015f60;
        }
        if (*piVar16 == 0) {
          if ((*(byte *)(iVar4 + 0x18) & 4) == 0) {
            piVar3 = (int *)0xffffffea;
            uVar2 = dev_driver_string(*piVar1 + 0x20);
            printk("<3>%s %s: no file given for LUN%d\n",uVar2,*(undefined4 *)(*piVar1 + 0x28),
                   iVar15);
            goto LAB_00015f54;
          }
        }
        else {
          piVar3 = (int *)fsg_lun_open(iVar4);
          if (piVar3 != (int *)0x0) goto LAB_00015f54;
        }
        iVar4 = iVar4 + 200;
        piVar16 = piVar16 + 2;
      }
      piVar1[0x201f] = uVar7;
      piVar1[0x100d] = (int)(piVar1 + 0x1013);
      piVar1[0x2014] = (int)(piVar1 + 0xc);
      uVar7 = (uint)local_34;
      if (uVar7 == 0xffff) {
        iVar4 = strcmp("musb_hdrc",*(char **)(iVar12 + 0x18));
        if (iVar4 == 0) {
          uVar7 = 0x316;
        }
        else {
          uVar2 = dev_driver_string(*piVar1 + 0x20);
          printk("<4>%s %s: controller \'%s\' not recognized\n",uVar2,
                 *(undefined4 *)(*piVar1 + 0x28),*(undefined4 *)(iVar12 + 0x18));
          uVar7 = 0x399;
        }
      }
      pcVar14 = local_3c;
      if (local_3c == (char *)0x0) {
        pcVar14 = "Linux   ";
      }
      pcVar8 = local_38;
      if (local_38 == (char *)0x0) {
        pcVar8 = "File-CD Gadget  ";
        if ((*(byte *)(piVar1[0x2021] + 0x18) & 8) != 0) {
          pcVar8 = "File-Stor Gadget";
        }
      }
      snprintf((char *)(piVar1 + 0x2035),0x1d,"%-8s%-16s%04x",pcVar14,pcVar8,uVar7);
      bVar6 = *(byte *)(piVar1 + 0x202d) & 0xfe;
      if (local_32 != '\0') {
        bVar6 = bVar6 | 1;
      }
      *(byte *)(piVar1 + 0x202d) = bVar6;
      kref_init(piVar1 + 0x203d);
      piVar1[0x2033] = local_44;
      pcVar14 = "file-storage";
      if (local_48 != (char *)0x0) {
        pcVar14 = local_48;
      }
      piVar3 = (int *)kthread_create(fsg_main_thread,piVar1,pcVar14);
      piVar1[0x2032] = (int)piVar3;
      if (piVar3 < (int *)0xfffff001) {
        piVar1[0x202f] = 0;
        __init_waitqueue_head(piVar1 + 0x2030,&UsbSpeedDefault);
        uVar2 = dev_driver_string(*piVar1 + 0x20);
        printk("<6>%s %s: Mass Storage Function, version: 2009/09/11\n",uVar2,
               *(undefined4 *)(*piVar1 + 0x28));
        uVar2 = dev_driver_string(*piVar1 + 0x20);
        printk("<6>%s %s: Number of LUNs=%d\n",uVar2,*(undefined4 *)(*piVar1 + 0x28),piVar1[0x201f])
        ;
        iVar12 = kmem_cache_alloc(0x1c82c,0xd0);
        iVar4 = piVar1[0x201f];
        piVar3 = (int *)piVar1[0x2021];
        for (iVar15 = 0; iVar15 < iVar4; iVar15 = iVar15 + 1) {
          if (*piVar3 == 0) {
            pcVar14 = "(no medium)";
          }
          else if (iVar12 == 0) {
            pcVar14 = "(error)";
          }
          else {
            pcVar8 = (char *)d_path(*piVar3 + 8,iVar12,0x1000);
            pcVar14 = "(error)";
            if (pcVar8 < (char *)0xfffff001) {
              pcVar14 = pcVar8;
            }
          }
          uVar2 = dev_driver_string(piVar3 + 10);
          bVar6 = *(byte *)(piVar3 + 6);
          pcVar13 = "";
          pcVar8 = "removable ";
          if ((bVar6 & 4) == 0) {
            pcVar8 = pcVar13;
          }
          pcVar11 = "read only ";
          if ((bVar6 & 2) == 0) {
            pcVar11 = pcVar13;
          }
          pcVar18 = "CD-ROM ";
          if ((bVar6 & 8) == 0) {
            pcVar18 = pcVar13;
          }
          printk("<6>%s %s: LUN: %s%s%sfile: %s\n",uVar2,piVar3[0xc],pcVar8,pcVar11,pcVar18,pcVar14)
          ;
          piVar3 = piVar3 + 0x32;
        }
        kfree(iVar12);
        printk("I/O thread pid: %d\n",*(undefined4 *)(piVar1[0x2032] + 0x108));
        wake_up_process(piVar1[0x2032]);
        goto LAB_00015f88;
      }
LAB_00015f60:
      piVar1[0x2024] = 8;
      fsg_common_release(piVar1 + 0x203d);
      complete(piVar1 + 0x202f);
    }
    piVar1 = piVar3;
  }
LAB_00015f88:
  fsg_common = piVar1;
  if ((piVar1 < (int *)0xfffff001) || (-1 < (int)piVar1)) {
    autoresume_timer._12_4_ = zero_autoresume;
    autoresume_timer._16_4_ = param_1;
    init_timer_key(autoresume_timer,0,0);
    rudolf_add(param_1,autoresume != 0);
    pcVar14 = *(char **)(iVar5 + 0x18);
    iVar5 = strcmp("musb_hdrc",pcVar14);
    if (iVar5 == 0) {
      device_desc[0xd] = 2;
      device_desc[0xc] = 0x16;
    }
    else {
      printk("<4>%s: controller \'%s\' not recognized\n",longname,pcVar14);
      device_desc[0xc] = 0x99;
      device_desc[0xd] = 0x99;
    }
    kref_put(fsg_common + 0x203d,fsg_common_release);
    piVar1 = (int *)0x0;
  }
  return piVar1;
}



/* ---------------------------------------------------------------- */
/* fsg_unbind @ 0001613c  (56 bytes) */

void fsg_unbind(undefined4 param_1,int param_2)

{
  printk("unbind\n");
  kref_put(*(int *)(param_2 + 0x44) + 0x80f4,fsg_common_release);
  kfree(param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* rudolf_bind_config @ 0001617c  (280 bytes) */

int rudolf_bind_config(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  puVar2 = (undefined4 *)kmem_cache_alloc(0x1c1d0,0x80d0);
  if (puVar2 == (undefined4 *)0x0) {
    iVar4 = -0xc;
  }
  else {
    *puVar2 = "rudolf xfer";
    puVar2[2] = &hs_rudolf_descs;
    puVar2[5] = f_rudolf_bind;
    puVar2[6] = f_rudolf_unbind;
    puVar2[7] = f_rudolf_set_alt;
    puVar2[9] = f_rudolf_disable;
    iVar4 = usb_add_function(param_1,puVar2);
    uVar1 = fsg_common;
    if (iVar4 == 0) {
      puVar3 = (undefined4 *)kmem_cache_alloc(0x1c1d0,0x80d0);
      _fsg = puVar3;
      if (puVar3 == (undefined4 *)0x0) {
        iVar4 = -0xc;
      }
      else {
        *puVar3 = "Mass Storage Function";
        puVar3[5] = fsg_bind;
        puVar3[2] = &fsg_fs_function;
        puVar3[6] = fsg_unbind;
        puVar3[1] = &fsg_strings_array;
        puVar3[10] = fsg_setup;
        puVar3[0x11] = uVar1;
        puVar3[7] = fsg_set_alt;
        puVar3[9] = fsg_disable;
        iVar4 = usb_add_function(param_1,puVar3);
        if (iVar4 == 0) {
          kref_get(puVar3[0x11] + 0x80f4);
          return 0;
        }
        kfree(puVar3);
      }
    }
    kfree(puVar2);
  }
  return iVar4;
}



/* ---------------------------------------------------------------- */
/* fsg_bind @ 000162d0  (208 bytes) */

int fsg_bind(int param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  uVar3 = **(undefined4 **)(param_1 + 0x1c);
  *(undefined4 *)(param_2 + 0x40) = uVar3;
  iVar1 = usb_interface_id();
  if (-1 < iVar1) {
    fsg_intf_desc[2] = (undefined1)iVar1;
    *(short *)(param_2 + 0x48) = (short)iVar1;
    puVar2 = (undefined4 *)usb_ep_autoconfig(uVar3,fsg_fs_bulk_in_desc);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = *(undefined4 *)(param_2 + 0x44);
      *(undefined4 **)(param_2 + 0x50) = puVar2;
      puVar2 = (undefined4 *)usb_ep_autoconfig(uVar3,fsg_fs_bulk_out_desc);
      if (puVar2 != (undefined4 *)0x0) {
        *puVar2 = *(undefined4 *)(param_2 + 0x44);
        *(undefined4 **)(param_2 + 0x54) = puVar2;
        fsg_hs_bulk_in_desc[2] = fsg_fs_bulk_in_desc[2];
        fsg_hs_bulk_out_desc[2] = fsg_fs_bulk_out_desc[2];
        *(undefined ***)(param_2 + 0xc) = &fsg_hs_function;
        return 0;
      }
    }
    uVar3 = dev_driver_string(*(int *)(param_2 + 0x40) + 0x20);
    printk("<3>%s %s: unable to autoconfigure all endpoints\n",uVar3,
           *(undefined4 *)(*(int *)(param_2 + 0x40) + 0x28));
    fsg_unbind(param_1,param_2);
    iVar1 = -0x20c;
  }
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* f_rudolf_bind @ 000163ac  (232 bytes) */

int f_rudolf_bind(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  
  piVar4 = *(int **)(param_1 + 0x1c);
  iVar1 = usb_interface_id();
  if (-1 < iVar1) {
    rudolf_intf[2] = (undefined1)iVar1;
    puVar2 = (undefined4 *)usb_ep_autoconfig(*piVar4,rudolf_in_fs_desc);
    param_2[0x10] = puVar2;
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = piVar4;
      puVar2 = (undefined4 *)usb_ep_autoconfig(*piVar4,rudolf_out_fs_desc);
      param_2[0x11] = puVar2;
      if (puVar2 != (undefined4 *)0x0) {
        *puVar2 = piVar4;
        rudolf_in_hs_desc[2] = rudolf_in_fs_desc[2];
        rudolf_out_hs_desc[2] = rudolf_out_fs_desc[2];
        param_2[2] = &fs_rudolf_descs;
        param_2[3] = &hs_rudolf_descs;
        printk("%s speed %s: IN/%s, OUT/%s\n",&DAT_00018aa3,*param_2,
               *(undefined4 *)(param_2[0x10] + 4),*(undefined4 *)(param_2[0x11] + 4));
        return 0;
      }
    }
    uVar3 = dev_driver_string(*piVar4 + 0x20);
    printk("<3>%s %s: %s: can\'t autoconfigure on %s\n",uVar3,*(undefined4 *)(*piVar4 + 0x28),
           *param_2,*(undefined4 *)(*piVar4 + 0x18));
    iVar1 = -0x13;
  }
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* usb_composite_unregister @ 000164a4  (40 bytes) */

void usb_composite_unregister(int param_1)

{
  if (composite == param_1) {
    usb_gadget_unregister_driver(composite_driver);
    return;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 000164d4  (104 bytes) */

void cleanup_module(void)

{
  uint uVar1;
  int iVar2;
  char in_NG;
  char in_ZR;
  char in_CY;
  char in_OV;
  byte in_Q;
  
  uVar1 = (uint)pUsbSpeed;
  usb_composite_unregister(&zero_driver);
  pUsbSpeed = &UsbSpeedDefault;
  iVar2 = (uVar1 >> 0xc) - 0xc0000;
  *(uint *)(mem_map + iVar2 * 0x20) = *(uint *)(mem_map + iVar2 * 0x20) & 0xfffffbff;
  kfree(kmalloc_ptr,(uint)(byte)(in_NG << 4 | in_ZR << 3 | in_CY << 2 | in_OV << 1 | in_Q) << 0x1b);
  misc_deregister(Device1);
  return;
}



/* ---------------------------------------------------------------- */
/* composite_setup @ 00016548  (2456 bytes) */

uint composite_setup(int param_1,byte *param_2)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  bool bVar5;
  undefined1 uVar6;
  int *piVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  char cVar11;
  int *piVar12;
  uint *puVar13;
  code *pcVar14;
  uint uVar15;
  undefined4 *puVar16;
  int iVar17;
  undefined1 *puVar18;
  undefined1 *puVar19;
  uint uVar20;
  int iVar21;
  int iVar22;
  uint uVar23;
  uint local_50;
  uint uStack_4c;
  int local_44;
  undefined4 *local_40;
  uint local_3c;
  int *local_38;
  undefined4 *local_34;
  
  local_44 = param_1;
  piVar7 = (int *)dev_get_drvdata(param_1 + 0x20);
  local_40 = (undefined4 *)piVar7[1];
  uVar3 = *(ushort *)(param_2 + 2);
  uVar4 = *(ushort *)(param_2 + 4);
  uVar2 = *(ushort *)(param_2 + 6);
  *(byte *)(local_40 + 3) = *(byte *)(local_40 + 3) & 0xfd;
  uStack_4c = (uint)uVar2;
  local_40[4] = composite_setup_complete;
  local_40[1] = 0x400;
  uVar20 = (uint)uVar3;
  uVar23 = (uint)uVar4;
  **(int **)(local_44 + 4) = (int)piVar7;
  local_50 = uVar23;
  local_3c = uStack_4c;
  printk("setup req %02x.%02x v%04x i%04x l%d\n",*param_2,param_2[1],uVar20);
  uVar15 = uVar23 & 0xff;
  bVar1 = *param_2;
  switch(param_2[1]) {
  case 6:
    if ((byte)(bVar1 + 0x80) < 2) {
      uVar2 = uVar3 >> 8;
      uVar6 = (undefined1)(uVar3 >> 8);
      if (uVar2 == 3) {
        uVar20 = uVar20 & 0xff;
        puVar18 = (undefined1 *)*local_40;
        if ((uVar3 & 0xff) == 0) {
          __memzero(puVar18,0x100);
          puVar18[1] = uVar6;
          if (*(int *)(composite + 8) != 0) {
            collect_langs(*(int *)(composite + 8),puVar18 + 2);
          }
          piVar8 = (int *)piVar7[9];
          while( true ) {
            HintPreloadData(*piVar8);
            if (piVar7 + 9 == piVar8) break;
            if (piVar8[-7] != 0) {
              collect_langs(piVar8[-7],puVar18 + 2,*piVar8);
            }
            piVar12 = (int *)piVar8[2];
            while( true ) {
              HintPreloadData(*piVar12);
              if (piVar8 + 2 == piVar12) break;
              if (piVar12[-0xc] != 0) {
                collect_langs(piVar12[-0xc],puVar18 + 2,*piVar12);
              }
              piVar12 = (int *)*piVar12;
            }
            piVar8 = (int *)*piVar8;
          }
          iVar9 = 0;
          do {
            if (*(short *)(puVar18 + iVar9 * 2 + 2) == 0) {
              if (iVar9 == 0) {
                return 0xffffffea;
              }
              break;
            }
            iVar9 = iVar9 + 1;
          } while (iVar9 != 0x7f);
          uVar20 = (iVar9 + 1) * 2;
          uVar15 = uVar20 & 0xff;
          *puVar18 = (char)uVar20;
        }
        else if ((*(int *)(composite + 8) == 0) ||
                (uVar15 = lookup_string(*(int *)(composite + 8),puVar18,uVar23,uVar20),
                (int)uVar15 < 1)) {
          piVar8 = (int *)piVar7[9];
          while( true ) {
            HintPreloadData(*piVar8);
            if (piVar7 + 9 == piVar8) {
              return 0xffffffea;
            }
            if ((piVar8[-7] != 0) &&
               (uVar15 = lookup_string(piVar8[-7],puVar18,uVar23,uVar20), 0 < (int)uVar15)) break;
            for (piVar12 = (int *)piVar8[2]; HintPreloadData(*piVar12), piVar8 + 2 != piVar12;
                piVar12 = (int *)*piVar12) {
              if ((piVar12[-0xc] != 0) &&
                 (uVar15 = lookup_string(piVar12[-0xc],puVar18,uVar23,uVar20), 0 < (int)uVar15))
              goto LAB_00016a68;
            }
            piVar8 = (int *)*piVar8;
          }
        }
LAB_00016a68:
        uVar15 = uVar15 & 0xffff;
        if (uVar15 <= local_3c) goto LAB_00016e54;
      }
      else {
        if (uVar2 < 4) {
          if (uVar2 == 1) {
            uVar6 = count_configs(piVar7,1);
            *(undefined1 *)((int)piVar7 + 0x21) = uVar6;
            uVar15 = local_3c;
            if (0x11 < local_3c) {
              uVar15 = 0x12;
            }
            memcpy((void *)*local_40,piVar7 + 4,uVar15);
            goto LAB_00016e54;
          }
          if (uVar2 != 2) {
            return 0xffffffa1;
          }
        }
        else if (uVar2 != 7) {
          if (uVar2 == 0x22) {
            uVar15 = 0x1d;
            if (UsbSpeed == '\x01') {
              puVar18 = hs_hid_report_descriptor;
            }
            else {
              puVar18 = fs_hid_report_descriptor;
            }
            memcpy((void *)*local_40,puVar18,0x1d);
          }
          else {
            if (uVar2 != 6) {
              return 0xffffffa1;
            }
            puVar18 = *(undefined1 **)piVar7[1];
            *puVar18 = 10;
            puVar18[1] = uVar6;
            puVar18[2] = *(undefined1 *)((int)piVar7 + 0x12);
            puVar18[3] = *(undefined1 *)((int)piVar7 + 0x13);
            puVar18[4] = (char)piVar7[5];
            uVar15 = local_3c;
            if (9 < (int)local_3c) {
              uVar15 = 10;
            }
            puVar18[5] = *(undefined1 *)((int)piVar7 + 0x15);
            puVar18[6] = *(undefined1 *)((int)piVar7 + 0x16);
            puVar18[7] = *(undefined1 *)((int)piVar7 + 0x17);
            uVar6 = count_configs(piVar7,6);
            puVar18[9] = 0;
            puVar18[8] = uVar6;
          }
          goto LAB_00016e54;
        }
        UsbSpeed = *(int *)(*piVar7 + 0x10) == 3;
        bVar5 = (bool)UsbSpeed;
        if (uVar3 >> 8 == 7) {
          bVar5 = !(bool)UsbSpeed;
        }
        if (bVar5) {
          iVar9 = 3;
        }
        else {
          iVar9 = 0;
        }
        uVar20 = uVar20 & 0xff;
        piVar8 = (int *)piVar7[9];
        while( true ) {
          do {
            piVar12 = piVar8;
            piVar8 = (int *)*piVar12;
            HintPreloadData(piVar8);
            if (piVar7 + 9 == piVar12) {
              return 0xffffffea;
            }
            if (iVar9 == 3) {
              bVar1 = *(byte *)((int)piVar12 + 0x11) & 1;
            }
            else {
              bVar1 = *(byte *)((int)piVar12 + 0x11) & 2;
            }
          } while (bVar1 == 0);
          if (uVar20 == 0) break;
          uVar20 = uVar20 - 1;
        }
        puVar18 = *(undefined1 **)piVar7[1];
        *puVar18 = 9;
        puVar18[1] = uVar6;
        puVar19 = puVar18 + 9;
        puVar18[4] = *(undefined1 *)(piVar12 + 4);
        puVar18[5] = *(undefined1 *)(piVar12 + -2);
        puVar18[6] = *(undefined1 *)((int)piVar12 + -7);
        puVar18[7] = ~((byte)~(byte)(((uint)*(byte *)((int)piVar12 + -6) << 0x19) >> 0x18) >> 1);
        cVar11 = *(char *)((int)piVar12 + -5);
        if (cVar11 == '\0') {
          cVar11 = '\x01';
        }
        puVar18[8] = cVar11;
        if (piVar12[-6] == 0) {
          iVar21 = 0x3f7;
        }
        else {
          uVar20 = usb_descriptor_fillbuf(puVar19,0x3f7);
          if ((int)uVar20 < 0) {
            return uVar20;
          }
          puVar19 = puVar19 + uVar20;
          iVar21 = 0x3f7 - uVar20;
        }
        for (puVar16 = (undefined4 *)piVar12[2]; HintPreloadData(*puVar16), piVar12 + 2 != puVar16;
            puVar16 = (undefined4 *)*puVar16) {
          if (iVar9 == 3) {
            iVar17 = puVar16[-10];
          }
          else {
            iVar17 = puVar16[-0xb];
          }
          if (iVar17 != 0) {
            uVar20 = usb_descriptor_fillbuf(puVar19,iVar21,iVar17);
            puVar19 = puVar19 + uVar20;
            iVar21 = iVar21 - uVar20;
            if ((int)uVar20 < 0) {
              return uVar20;
            }
          }
        }
        uVar20 = (int)puVar19 - (int)puVar18;
        uVar15 = uVar20 & 0xffff;
        puVar18[3] = (char)(uVar20 >> 8);
        puVar18[2] = (char)uVar15;
        if ((int)uVar20 < 0) {
          return uVar20;
        }
        if (uVar15 <= local_3c) goto LAB_00016e54;
      }
LAB_00016ee0:
      uVar15 = local_3c;
      goto LAB_00016e54;
    }
    break;
  case 8:
    if (bVar1 == 0x80) {
      if (piVar7[3] == 0) {
        *(undefined1 *)*local_40 = 0;
      }
      else {
        *(undefined1 *)*local_40 = *(undefined1 *)(piVar7[3] + 0x18);
      }
LAB_00016d70:
      if (local_3c != 0) {
        uVar15 = 1;
        goto LAB_00016e54;
      }
      goto LAB_00016ee0;
    }
    break;
  case 9:
    if (bVar1 == 0) {
      *(int *)(((uint)&local_50 & 0xffffe000) + 4) =
           *(int *)(((uint)&local_50 & 0xffffe000) + 4) + 1;
      local_38 = (int *)*piVar7;
      if (piVar7[3] != 0) {
        reset_config(piVar7);
      }
      if (uVar20 == 0) {
LAB_00016c1c:
        iVar9 = 100;
        uVar15 = 0;
      }
      else {
        piVar8 = (int *)piVar7[9];
        do {
          piVar12 = piVar8;
          iVar9 = (int)(piVar12 + -8);
          HintPreloadData((int *)*piVar12);
          if (piVar7 + 9 == piVar12) {
            iVar9 = 100;
            uVar15 = 0xffffffea;
            goto LAB_00016c24;
          }
          piVar8 = (int *)*piVar12;
        } while (*(byte *)(piVar12 + -2) != uVar20);
        if (iVar9 == 0) goto LAB_00016c1c;
        iVar21 = 0;
        piVar7[3] = iVar9;
        uVar15 = 0;
        do {
          puVar16 = *(undefined4 **)(iVar9 + 0x34);
          if (puVar16 == (undefined4 *)0x0) break;
          local_34 = puVar16 + 0xf;
          iVar17 = 0;
          if (local_38[4] == 3) {
            iVar22 = puVar16[3];
          }
          else {
            iVar22 = puVar16[2];
          }
          while( true ) {
            iVar10 = *(int *)(iVar22 + iVar17);
            iVar17 = iVar17 + 4;
            if (iVar10 == 0) break;
            if (*(char *)(iVar10 + 1) == '\x05') {
              _set_bit_le(*(byte *)(iVar10 + 2) & 0xf | (*(byte *)(iVar10 + 2) & 0x80) >> 3,local_34
                         );
            }
          }
          uVar15 = (*(code *)puVar16[7])(puVar16,iVar21);
          if ((int)uVar15 < 0) {
            local_50 = uVar15;
            printk("interface %d (%s/%p) alt 0 --> %d\n",iVar21,*puVar16,puVar16);
            reset_config(piVar7);
            iVar9 = 100;
            goto LAB_00016c24;
          }
          iVar21 = iVar21 + 1;
          iVar9 = iVar9 + 4;
        } while (iVar21 != 0x10);
        if (*(byte *)((int)piVar12 + -5) == 0) {
          iVar9 = 2;
        }
        else {
          iVar9 = (uint)*(byte *)((int)piVar12 + -5) << 1;
        }
      }
LAB_00016c24:
      if (*(code **)(*local_38 + 0x10) != (code *)0x0) {
        (**(code **)(*local_38 + 0x10))(local_38,iVar9);
      }
      puVar13 = (uint *)((uint)&local_50 & 0xffffe000);
      puVar13[1] = puVar13[1] - 1;
      if ((*puVar13 & 2) != 0) {
        preempt_schedule();
      }
LAB_00016e4c:
      if ((int)uVar15 < 0) {
        return uVar15;
      }
LAB_00016e54:
      local_40[1] = uVar15;
      *(byte *)(local_40 + 3) = *(byte *)(local_40 + 3) & 0xfd | ((int)uVar15 < (int)local_3c) << 1;
      uVar20 = (**(code **)(*(int *)(*(int *)(local_44 + 4) + 8) + 0x10))
                         (*(int *)(local_44 + 4),local_40,0x20);
      if ((int)uVar20 < 0) {
        printk("ep_queue --> %d\n",uVar20);
        local_40[8] = 0;
        composite_setup_complete(*(undefined4 *)(local_44 + 4),local_40);
        return uVar20;
      }
      return uVar20;
    }
    break;
  case 10:
    if (bVar1 == 0x81) {
      if (piVar7[3] == 0 || 0xf < uVar23) {
        return 0xffffffa1;
      }
      iVar9 = *(int *)(piVar7[3] + uVar15 * 4 + 0x34);
      if (iVar9 == 0) {
        return 0xffffffa1;
      }
      if (*(code **)(iVar9 + 0x20) == (code *)0x0) {
        uVar20 = 0;
      }
      else {
        uVar20 = (**(code **)(iVar9 + 0x20))(iVar9,uVar23);
        if ((int)uVar20 < 0) {
          return uVar20;
        }
      }
      *(char *)*local_40 = (char)uVar20;
      goto LAB_00016d70;
    }
    break;
  case 0xb:
    if (bVar1 == 1) {
      if (piVar7[3] == 0 || 0xf < uVar23) {
        return 0xffffffa1;
      }
      iVar9 = *(int *)(piVar7[3] + uVar15 * 4 + 0x34);
      if (iVar9 == 0) {
        return 0xffffffa1;
      }
      if ((uVar20 != 0) && (*(int *)(iVar9 + 0x1c) == 0)) {
        return 0xffffffa1;
      }
      uVar15 = (**(code **)(iVar9 + 0x1c))(iVar9,uVar23,uVar20);
      goto LAB_00016e4c;
    }
  }
  uStack_4c = local_3c;
  local_50 = uVar23;
  printk("non-core control req%02x.%02x v%04x i%04x l%d\n",*param_2,param_2[1],uVar20);
  if ((*param_2 & 0x1f) == 1) {
    iVar9 = *(int *)(piVar7[3] + uVar15 * 4 + 0x34);
LAB_00016e10:
    if ((iVar9 != 0) && (pcVar14 = *(code **)(iVar9 + 0x28), pcVar14 != (code *)0x0))
    goto LAB_00016e3c;
  }
  else if ((*param_2 & 0x1f) == 2) {
    piVar8 = (int *)*(int *)(piVar7[3] + 0x28);
    do {
      iVar9 = (int)(piVar8 + -0xd);
      HintPreloadData((int *)*piVar8);
      puVar13 = (uint *)(piVar8 + 2);
      if ((int *)(piVar7[3] + 0x28) == piVar8) goto LAB_00016e24;
      piVar8 = (int *)*piVar8;
    } while ((*puVar13 & 1 << (uVar23 & 0xf | (uVar23 & 0x80) >> 3)) == 0);
    goto LAB_00016e10;
  }
LAB_00016e24:
  iVar9 = piVar7[3];
  if ((iVar9 == 0) || (pcVar14 = *(code **)(iVar9 + 0x14), pcVar14 == (code *)0x0)) {
    return 0xffffffa1;
  }
LAB_00016e3c:
  uVar20 = (*pcVar14)(iVar9,param_2);
  return uVar20;
}



/* ---------------------------------------------------------------- */
/* composite_unbind @ 00016f1c  (376 bytes) */

void composite_unbind(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  iVar1 = dev_get_drvdata(param_1 + 0x20);
  if (*(int *)(iVar1 + 0xc) != 0) {
    warn_slowpath_null("/home/vagrant/projects/lms2012/d_usbdev/Linuxmod_AM1808/computil.c",0x46c);
  }
  while (piVar6 = *(int **)(iVar1 + 0x24), piVar6 != (int *)(iVar1 + 0x24)) {
    piVar4 = piVar6 + -8;
    while( true ) {
      piVar5 = (int *)piVar6[2];
      if (piVar5 == piVar6 + 2) break;
      piVar2 = (int *)piVar5[1];
      iVar3 = *piVar5;
      *piVar2 = iVar3;
      *(int **)(iVar3 + 4) = piVar2;
      *piVar5 = 0x100100;
      piVar5[1] = 0x200200;
      if (piVar5[-7] != 0) {
        printk("unbind function \'%s\'/%p\n",piVar5[-0xd],piVar5 + -0xd);
        (*(code *)piVar5[-7])(piVar4,piVar5 + -0xd);
      }
    }
    iVar3 = *piVar6;
    piVar5 = (int *)piVar6[1];
    *piVar5 = iVar3;
    *(int **)(iVar3 + 4) = piVar5;
    *piVar6 = 0x100100;
    piVar6[1] = 0x200200;
    if (piVar6[-4] != 0) {
      printk("unbind config \'%s\'/%p\n",piVar6[-8],piVar4);
      (*(code *)piVar6[-4])(piVar4);
    }
  }
  if (*(code **)(composite + 0x10) != (code *)0x0) {
    (**(code **)(composite + 0x10))(iVar1);
  }
  if (*(undefined4 **)(iVar1 + 4) != (undefined4 *)0x0) {
    kfree(**(undefined4 **)(iVar1 + 4));
    (**(code **)(*(int *)(*(int *)(param_1 + 4) + 8) + 0xc))
              (*(int *)(param_1 + 4),*(undefined4 *)(iVar1 + 4));
  }
  kfree(iVar1);
  dev_set_drvdata(param_1 + 0x20,0);
  composite = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* composite_bind @ 000170b0  (468 bytes) */

int composite_bind(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  
  piVar2 = (int *)kmem_cache_alloc(0x1c4b4,0x80d0);
  if (piVar2 == (int *)0x0) {
    return -0xc;
  }
  *piVar2 = (int)param_1;
  dev_set_drvdata(param_1 + 8,piVar2);
  piVar2[10] = (int)(piVar2 + 9);
  piVar2[9] = (int)(piVar2 + 9);
  puVar3 = (undefined4 *)(**(code **)(*(int *)(param_1[1] + 8) + 8))(param_1[1],0xd0);
  piVar2[1] = (int)puVar3;
  if (puVar3 != (undefined4 *)0x0) {
    uVar4 = kmem_cache_alloc(0x1c704,0xd0);
    *puVar3 = uVar4;
    if (*(int *)piVar2[1] != 0) {
      ((int *)piVar2[1])[4] = (int)composite_setup_complete;
      *(int **)param_1[1] = piVar2;
      piVar2[2] = 0x400;
      piVar2[0xb] = composite;
      if (*(code **)(*param_1 + 8) != (code *)0x0) {
        (**(code **)(*param_1 + 8))(param_1,1);
      }
      usb_ep_autoconfig_reset(*piVar2);
      iVar5 = (**(code **)(composite + 0xc))(piVar2);
      iVar1 = composite;
      if (-1 < iVar5) {
        memcpy(piVar2 + 4,*(void **)(composite + 4),0x12);
        *(char *)((int)piVar2 + 0x17) = (char)*(undefined2 *)(param_1[1] + 0x14);
        if (idVendor != 0) {
          *(short *)(piVar2 + 6) = idVendor;
        }
        if (idProduct != 0) {
          *(short *)((int)piVar2 + 0x1a) = idProduct;
        }
        if (bcdDevice != 0) {
          *(short *)(piVar2 + 7) = bcdDevice;
        }
        if ((*(char *)((int)piVar2 + 0x1e) != '\0') && (iManufacturer != 0)) {
          string_override(*(undefined4 *)(iVar1 + 8));
        }
        if ((*(char *)((int)piVar2 + 0x1f) != '\0') && (iProduct != 0)) {
          string_override(*(undefined4 *)(iVar1 + 8));
        }
        if (((char)piVar2[8] != '\0') && (iSerialNumber != 0)) {
          string_override(*(undefined4 *)(iVar1 + 8));
        }
        return 0;
      }
      goto LAB_0001726c;
    }
  }
  iVar5 = -0xc;
LAB_0001726c:
  composite_unbind(param_1);
  return iVar5;
}



/* ---------------------------------------------------------------- */
/* usb_function_activate @ 000172a4  (184 bytes) */

undefined4 usb_function_activate(int param_1)

{
  undefined4 *puVar1;
  code *pcVar2;
  uint *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined1 auStack_98 [128];
  
  puVar1 = *(undefined4 **)(*(int *)(param_1 + 0x10) + 0x1c);
  *(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 4) =
       *(int *)(((uint)(auStack_98 + 0x80) & 0xffffe000) + 4) + 1;
  if (puVar1[0xd] == 0) {
    warn_slowpath_null("/home/vagrant/projects/lms2012/d_usbdev/Linuxmod_AM1808/computil.c",0x102);
    uVar5 = 0xffffffea;
  }
  else {
    iVar4 = puVar1[0xd] + -1;
    puVar1[0xd] = iVar4;
    if (iVar4 == 0) {
      pcVar2 = *(code **)(*(int *)*puVar1 + 0x14);
      if (pcVar2 == (code *)0x0) {
        uVar5 = 0xffffffa1;
      }
      else {
        uVar5 = (*pcVar2)((int *)*puVar1,1);
      }
    }
    else {
      uVar5 = 0;
    }
  }
  puVar3 = (uint *)((uint)(auStack_98 + 0x80) & 0xffffe000);
  puVar3[1] = puVar3[1] - 1;
  if ((*puVar3 & 2) != 0) {
    preempt_schedule();
  }
  return uVar5;
}



/* ---------------------------------------------------------------- */
/* fsg_store_active @ 00017364  (124 bytes) */

undefined4 fsg_store_active(undefined4 param_1,undefined4 param_2,char *param_3,undefined4 param_4)

{
  int iVar1;
  int local_1c [2];
  
  iVar1 = sscanf(param_3,"%d",local_1c);
  if (iVar1 == 1) {
    iVar1 = isActive();
    if (iVar1 == local_1c[0]) goto LAB_000173d8;
    if (local_1c[0] == 0) {
      usb_function_deactivate(_fsg);
      goto LAB_000173d8;
    }
    if (local_1c[0] == 1) {
      usb_function_activate(_fsg);
      goto LAB_000173d8;
    }
  }
  param_4 = 0xffffffea;
LAB_000173d8:
  return param_4;
}



/* ---------------------------------------------------------------- */
/* usb_composite_register @ 000173e8  (124 bytes) */

undefined4 usb_composite_register(int *param_1)

{
  undefined4 uVar1;
  
  if ((((param_1 == (int *)0x0) || (param_1[1] == 0)) || (param_1[3] == 0)) ||
     (composite != (int *)0x0)) {
    return 0xffffffea;
  }
  if (*param_1 == 0) {
    *param_1 = (int)"composite";
  }
  composite_driver._0_4_ = *param_1;
  composite_driver._32_4_ = *param_1;
  composite = param_1;
  uVar1 = usb_gadget_register_driver(composite_driver);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* init_module @ 00017470  (184 bytes) */

undefined4 init_module(void)

{
  int iVar1;
  
  strcpy(longname,HostStr);
  strcpy(serial,SerialStr);
  iVar1 = misc_register(Device1);
  if (iVar1 == 0) {
    kmalloc_ptr = __get_free_pages(0x40d0,2);
    if (kmalloc_ptr != 0) {
      pUsbSpeed = (undefined1 *)(kmalloc_ptr + 0xfffU & 0xfffff000);
      iVar1 = (kmalloc_ptr + 0xfffU >> 0xc) - 0xc0000;
      *(uint *)(mem_map + iVar1 * 0x20) = *(uint *)(mem_map + iVar1 * 0x20) | 0x400;
    }
    UsbSpeed = 0;
    *pUsbSpeed = 0;
    usb_composite_register(&zero_driver);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* usb_find_endpoint @ 0001753c  (64 bytes) */

undefined4 usb_find_endpoint(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  
  iVar2 = 0;
  do {
    piVar1 = (int *)(param_1 + iVar2);
    puVar3 = (undefined4 *)(param_2 + iVar2);
    iVar2 = iVar2 + 4;
    if (*piVar1 == 0) {
      return 0;
    }
  } while (*piVar1 != param_3);
  return *puVar3;
}



/* ---------------------------------------------------------------- */
/* usb_ep_autoconfig_reset @ 0001757c  (72 bytes) */

void usb_ep_autoconfig_reset(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)*(int *)(param_1 + 8);
  while( true ) {
    HintPreloadData((int *)*piVar1);
    if ((int *)(param_1 + 8) == piVar1) break;
    piVar1[-3] = 0;
    piVar1 = (int *)*piVar1;
  }
  epnum = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* usb_copy_descriptors @ 000175c8  (152 bytes) */

int usb_copy_descriptors(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  void *__dest;
  
  iVar2 = 0;
  iVar3 = 0;
  while( true ) {
    pbVar4 = *(byte **)(param_1 + iVar3 * 4);
    iVar3 = iVar3 + 1;
    if (pbVar4 == (byte *)0x0) break;
    iVar2 = iVar2 + (uint)*pbVar4;
  }
  iVar2 = __kmalloc(iVar3 * 4 + iVar2,0xd0);
  if (iVar2 == 0) {
    return 0;
  }
  __dest = (void *)(iVar2 + iVar3 * 4);
  iVar3 = 0;
  while( true ) {
    pbVar4 = *(byte **)(param_1 + iVar3);
    if (pbVar4 == (byte *)0x0) break;
    memcpy(__dest,pbVar4,(uint)*pbVar4);
    *(void **)(iVar2 + iVar3) = __dest;
    puVar1 = (undefined4 *)(param_1 + iVar3);
    iVar3 = iVar3 + 4;
    __dest = (void *)((int)__dest + (uint)*(byte *)*puVar1);
  }
  *(undefined4 *)(iVar2 + iVar3) = 0;
  return iVar2;
}



/* ---------------------------------------------------------------- */
/* usb_ep_autoconfig @ 00017660  (536 bytes) */

int * usb_ep_autoconfig(int param_1,int param_2)

{
  byte bVar1;
  char *pcVar2;
  size_t sVar3;
  uint uVar4;
  byte bVar5;
  ushort uVar6;
  undefined4 *puVar7;
  char *__s;
  int *piVar8;
  byte bVar9;
  bool bVar10;
  
  puVar7 = *(undefined4 **)(param_1 + 8);
  do {
    piVar8 = puVar7 + -3;
    HintPreloadData(*puVar7);
    if ((undefined4 *)(param_1 + 8) == puVar7) {
      return (int *)0x0;
    }
    if (((*piVar8 == 0) && (bVar9 = *(byte *)(param_2 + 3) & 3, (*(byte *)(param_2 + 3) & 3) != 0))
       && (__s = (char *)puVar7[-2], *__s == 'e')) {
      if (__s[2] != '-') {
        pcVar2 = strrchr(__s,0x2d);
        if (pcVar2 == (char *)0x0) {
          sVar3 = strlen(__s);
          pcVar2 = __s + sVar3;
        }
        else if (bVar9 == 2) {
          bVar10 = pcVar2[1] == 'b';
LAB_00017708:
          if (!bVar10) goto LAB_00017850;
        }
        else if (bVar9 == 3) {
          if (pcVar2[2] == 's') goto LAB_00017850;
        }
        else if (bVar9 == 1) {
          bVar10 = pcVar2[2] == 's';
          goto LAB_00017708;
        }
        uVar4 = (uint)(byte)pcVar2[-1];
        if (((&_ctype)[uVar4] & 4) == 0) {
          if (*(char *)(param_2 + 2) < '\0') {
            bVar10 = uVar4 == 0x6e;
          }
          else {
            bVar10 = uVar4 == 0x74;
          }
          if (!bVar10) goto LAB_00017850;
        }
      }
      uVar6 = *(ushort *)(param_2 + 4) & 0x7ff;
      if (bVar9 == 1) {
LAB_0001778c:
        if (uVar6 <= *(ushort *)(puVar7 + 2)) {
          bVar5 = (*(byte *)(param_1 + 0x14) ^ 1) & 1;
          bVar1 = bVar5;
          if (uVar6 < 0x400) {
            bVar1 = 0;
          }
          if ((bVar1 == 0) && (((*(ushort *)(param_2 + 4) & 0x1800) == 0 || (bVar5 == 0))))
          goto LAB_000177c8;
        }
      }
      else {
        if (bVar9 == 3) {
          if (uVar6 < 0x41) {
            bVar1 = 0;
          }
          else {
            bVar1 = (*(byte *)(param_1 + 0x14) ^ 1) & 1;
          }
          if (bVar1 != 0) goto LAB_00017850;
          goto LAB_0001778c;
        }
LAB_000177c8:
        bVar1 = *(byte *)(param_2 + 2) & 0x80;
        *(byte *)(param_2 + 2) = bVar1;
        if (((&_ctype)[*(byte *)(puVar7[-2] + 2)] & 4) != 0) {
          bVar1 = simple_strtoul(puVar7[-2] + 2,0,10);
          *(byte *)(param_2 + 2) = bVar1 | *(byte *)(param_2 + 2);
LAB_0001782c:
          if (bVar9 != 2) {
            return piVar8;
          }
          uVar6 = *(ushort *)(puVar7 + 2);
          if (0x3f < uVar6) {
            uVar6 = 0x40;
          }
          *(char *)(param_2 + 5) = (char)(uVar6 >> 8);
          *(char *)(param_2 + 4) = (char)uVar6;
          return piVar8;
        }
        epnum = epnum + 1;
        if (epnum < 0x10) {
          *(byte *)(param_2 + 2) = bVar1 | (byte)epnum;
          goto LAB_0001782c;
        }
      }
    }
LAB_00017850:
    puVar7 = (undefined4 *)*puVar7;
  } while( true );
}



