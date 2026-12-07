/* libc_com.so : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* _init @ 00017660  (12 bytes) */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  iVar1 = call_gmon_start();
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* call_gmon_start @ 000189d0  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x000189e4) */

void processEntry call_gmon_start(void)

{
  __gmon_start__();
  return;
}



/* ---------------------------------------------------------------- */
/* __do_global_dtors_aux @ 000189f4  (68 bytes) */

void __do_global_dtors_aux(void)

{
  if (completed_5904 == '\0') {
    __cxa_finalize(__dso_handle);
    completed_5904 = 1;
    return;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* frame_dummy @ 00018a48  (56 bytes) */

/* WARNING: Removing unreachable block (ram,0x00018a74) */

void frame_dummy(void)

{
  if (__JCR_END__ == 0) {
    return;
  }
  _Jv_RegisterClasses(&__JCR_END__);
  return;
}



/* ---------------------------------------------------------------- */
/* BtSetupHciSocket @ 00018a8c  (140 bytes) */

void BtSetupHciSocket(void)

{
  int iVar1;
  
  iVar1 = hci_get_route(0);
  BtInstance._0_4_ = hci_open_dev(iVar1);
  if ((iVar1 < 0) || ((int)BtInstance._0_4_ < 0)) {
    perror("Can\'t open socket");
  }
  return;
}



/* ---------------------------------------------------------------- */
/* BtSetupPinEvent @ 00018b24  (412 bytes) */

void BtSetupPinEvent(void)

{
  int iVar1;
  undefined1 auStack_18 [16];
  
  hci_filter_clear(auStack_18);
  hci_filter_set_ptype(4,auStack_18);
  hci_filter_set_event(3,auStack_18);
  hci_filter_set_event(5,auStack_18);
  hci_filter_set_event(0x18,auStack_18);
  hci_filter_set_event(8,auStack_18);
  hci_filter_set_event(0xe,auStack_18);
  hci_filter_set_event(0xf,auStack_18);
  hci_filter_set_event(2,auStack_18);
  hci_filter_set_event(0x22,auStack_18);
  hci_filter_set_event(1,auStack_18);
  hci_filter_set_event(7,auStack_18);
  hci_filter_set_event(0x16,auStack_18);
  hci_filter_set_event(4,auStack_18);
  hci_filter_set_event(0x18,auStack_18);
  iVar1 = setsockopt(BtInstance._0_4_,0,2,auStack_18,0x10);
  if (iVar1 < 0) {
    perror("Can\'t set HCI filter");
  }
  else {
    BtInstance._4_4_ = BtInstance._0_4_;
    BtInstance._8_2_ = 0x19;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* hci_filter_clear @ 00018ccc  (40 bytes) */

void hci_filter_clear(void *param_1)

{
  memset(param_1,0,0x10);
  return;
}



/* ---------------------------------------------------------------- */
/* hci_filter_set_ptype @ 00018cf4  (80 bytes) */

void hci_filter_set_ptype(uint param_1,undefined4 param_2)

{
  uint local_14;
  
  if (param_1 == 0xff) {
    local_14 = 0;
  }
  else {
    local_14 = param_1 & 0x1f;
  }
  hci_set_bit(local_14,param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* hci_set_bit @ 00018d44  (100 bytes) */

void hci_set_bit(uint param_1,int param_2)

{
  *(uint *)(param_2 + ((int)param_1 >> 5) * 4) =
       *(uint *)(param_2 + ((int)param_1 >> 5) * 4) | 1 << (param_1 & 0x1f);
  return;
}



/* ---------------------------------------------------------------- */
/* hci_filter_set_event @ 00018da8  (56 bytes) */

void hci_filter_set_event(uint param_1,int param_2)

{
  hci_set_bit(param_1 & 0x3f,param_2 + 4);
  return;
}



/* ---------------------------------------------------------------- */
/* SetupListeningSocket @ 00018de0  (440 bytes) */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void SetupListeningSocket(int *param_1)

{
  int iVar1;
  undefined4 local_30 [4];
  undefined4 local_20;
  undefined1 local_1b;
  undefined1 auStack_1a [6];
  uint local_14;
  
  memset(&local_1b,0,1);
  local_1b = 3;
  local_30[1] = 0;
  local_30[2] = 2;
  local_30[3] = 6;
  local_20 = 0x26;
  local_30[0] = 0x26;
  iVar1 = socket(0x1f,1,3);
  *param_1 = iVar1;
  BtInstance._20_2_ = 0x1f;
  memcpy(auStack_1a,&DAT_0003e831,6);
  memcpy(BtInstance + 0x16,auStack_1a,6);
  BtInstance[0x1c] = 1;
  bind(*param_1,(sockaddr *)(BtInstance + 0x14),10);
  setsockopt(*param_1,0x112,4,&local_1b,1);
  setsockopt(*param_1,0x12,3,local_30,4);
  local_14 = fcntl(*param_1,3,0);
  fcntl(*param_1,4,local_14 | 0x800);
  listen(*param_1,1);
  return;
}



/* ---------------------------------------------------------------- */
/* BtClearChBuf @ 00018fac  (820 bytes) */

void BtClearChBuf(byte param_1)

{
  BtInstance[(uint)param_1 * 0xcac + 0xcd4] = 1;
  *(undefined2 *)(BtInstance + (uint)param_1 * 0xcac + 0x834) = 0;
  *(undefined2 *)(BtInstance + (uint)param_1 * 0xcac + 0x830) = 0;
  *(undefined2 *)(BtInstance + (uint)param_1 * 0xcac + 0x832) = 0;
  if (param_1 == 0) {
    BtInstance._27024_2_ = 0;
    BtInstance._27020_2_ = 0;
    BtInstance._27022_2_ = 0;
  }
  *(undefined2 *)(BtInstance + (uint)param_1 * 0xcac + 0xc3c) = 0;
  *(undefined2 *)(BtInstance + (uint)param_1 * 0xcac + 0xc36) = 0;
  BtInstance[(uint)param_1 * 0xcac + 0xc3e] = 0;
  *(undefined2 *)(BtInstance + (uint)param_1 * 0xcac + 0xc38) = 0;
  *(undefined2 *)(BtInstance + (uint)param_1 * 0xcac + 0xc3a) = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* BtInit @ 000192fc  (1048 bytes) */

void BtInit(undefined4 param_1)

{
  ssize_t sVar1;
  undefined1 auStack_1a [6];
  int local_14;
  int local_10;
  FILE *local_c;
  
  BtInstance[0xace6] = 0;
  BtInstance[0x8d3d] = 0;
  local_c = fopen("./settings/BTser","r");
  if (local_c == (FILE *)0x0) {
    memcpy(BtInstance + 0x8d2b,"000000000000",0xd);
  }
  else {
    fgets(BtInstance + 0x8d2b,0xd,local_c);
    fclose(local_c);
  }
  local_14 = open("settings/nonvolbt",2,0x1b6);
  if (local_14 < 3) {
    BtInstance[0xacb5] = 1;
    BtInstance[0xacb6] = '\0';
    BtInstance[0xacb7] = 0;
    snprintf(BtInstance + 0xacb8,0x23,"%s","com.lego.education.ev3");
    snprintf(BtInstance + 0xacdb,0xb,"%s","9YZJD9MXPZ");
    for (local_10 = 0; local_10 < 0x1e; local_10 = local_10 + 1) {
      BtInstance[local_10 * 0x10c + 0x8e57] = 0;
    }
    BtInstance[0xacb4] = 0;
  }
  else {
    sVar1 = read(local_14,BtInstance + 0x8d4c,0x1f9a);
    if (sVar1 == 0x1f9a) {
      close(local_14);
    }
    else {
      close(local_14);
      local_14 = -1;
    }
  }
  BtInstance._0_4_ = 0xffffffff;
  if (BtInstance[0xacb6] == '\x01') {
    BtInstance._36160_4_ = 5;
    BtSetup(5);
  }
  else {
    BtInstance._36160_4_ = 6;
    BtSetup(6);
  }
  BtInstance[0xace8] = 0;
  BtInstance[0x8d2a] = 0;
  BtInstance[0xaceb] = 0;
  snprintf(BtInstance + 0xaceb,0x78,"%s",param_1);
  memcpy(auStack_1a,&C_16_8980,6);
  bacpy(0x55ea5,auStack_1a);
  I2cInit(0x4d5bc,0x53b1e,0x57e44,0x57e67);
  return;
}



/* ---------------------------------------------------------------- */
/* bacpy @ 00019788  (44 bytes) */

void bacpy(void *param_1,void *param_2)

{
  memcpy(param_1,param_2,6);
  return;
}



/* ---------------------------------------------------------------- */
/* BtExit @ 000197b4  (136 bytes) */

void BtExit(void)

{
  int __fd;
  
  BtClose();
  __fd = open("settings/nonvolbt",0x241,0x1b6);
  if (2 < __fd) {
    write(__fd,BtInstance + 0x8d4c,0x1f9a);
    close(__fd);
  }
  I2cExit();
  return;
}



/* ---------------------------------------------------------------- */
/* BtCloseBtSocket @ 00019858  (68 bytes) */

void BtCloseBtSocket(int *param_1)

{
  if (2 < *param_1) {
    close(*param_1);
    *param_1 = -1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* BtCloseCh @ 0001989c  (644 bytes) */

void BtCloseCh(byte param_1)

{
  if (BtInstance[(uint)param_1 * 0xcac + 0xcd4] == '\0') {
    if (BtInstance[0x8d3d] == '\0') {
      if (BtInstance._36160_4_ != 1) {
        if (BtInstance._36160_4_ != 2) goto LAB_00019a7c;
      }
      BtSetup(0);
    }
  }
  else if (BtInstance[(uint)param_1 * 0xcac + 0xcd4] == '\x02') {
    if (BtInstance[0x8d3d] == '\0') {
      if (BtInstance._36160_4_ != 1) {
        if (BtInstance._36160_4_ != 2) goto LAB_00019a7c;
      }
      BtSetup(0);
    }
    else {
      BtInstance[0x8d3d] = BtInstance[0x8d3d] + -1;
      if (BtInstance[0x8d3d] == '\0') {
        BtSetup(0);
      }
    }
  }
LAB_00019a7c:
  BtInstance[(uint)param_1 * 0xcac + 0xcd4] = 1;
  BtCloseBtSocket((uint)param_1 * 0xcac + 0x4ddcc);
  return;
}



/* ---------------------------------------------------------------- */
/* BtDisconnectAll @ 00019b30  (264 bytes) */

void BtDisconnectAll(void)

{
  byte local_9;
  
  for (local_9 = 0; local_9 < 0x1e; local_9 = local_9 + 1) {
    BtInstance[(uint)local_9 * 0x10c + 0x8e55] = 0;
  }
  for (local_9 = 0; local_9 < 8; local_9 = local_9 + 1) {
    if (BtInstance[(uint)local_9 * 0xcac + 0xcd4] != '\x01') {
      BtCloseCh(local_9);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* BtSetup @ 00019c44  (876 bytes) */

void BtSetup(byte param_1)

{
  int iVar1;
  undefined1 local_f;
  undefined1 local_e;
  undefined1 local_d;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  byte local_9;
  
  BtInstance._36164_4_ = BtInstance._36160_4_;
  BtInstance._36160_4_ = ZEXT14(param_1);
  switch(param_1) {
  case 0:
    I2cStop();
    SetupListeningSocket(0x4d19c);
    BtInstance[0x8d3b] = 2;
    BtIssueHciVisible(BtInstance[0xacb5],2);
    BtInstance[0xd] = BtInstance[0xd] | 2;
    break;
  case 1:
    BtCloseBtSocket(0x4d19c);
    break;
  case 2:
    BtCloseBtSocket(0x4d19c);
    BtClearChBuf(0);
    break;
  case 3:
    BtIssueHciVisible(BtInstance[0xacb5],0);
    BtCloseBtSocket(0x4d19c);
    local_f = 1;
    iVar1 = hci_send_cmd(BtInstance._0_4_,3,0x45,1,&local_f);
    if (-1 < iVar1) {
      memset(&local_e,0,5);
      local_c = 0x9e;
      local_d = 0x8b;
      local_e = 0x33;
      local_a = 0;
      local_b = 0xf;
      iVar1 = hci_send_cmd(BtInstance._0_4_,1,1,5,&local_e);
      if (-1 < iVar1) {
        for (local_9 = 0; local_9 < 0x1e; local_9 = local_9 + 1) {
          BtClearSearchListEntry(local_9);
        }
        BtInstance[0x8d3a] = 0;
        BtInstance[0x8d39] = 0;
        BtInstance[0x8d38] = 0;
        BtInstance._36160_4_ = 3;
        BtInstance[0x8d3c] = 1;
      }
    }
    break;
  case 4:
    break;
  case 5:
    BtInstance[0xace6] = 0;
    break;
  case 6:
    BtInstance[0xace6] = 0;
    break;
  case 7:
    BtInstance[0xace6] = 0;
    BtInstance[0xace7] = 0;
    break;
  case 8:
  }
  return;
}



/* ---------------------------------------------------------------- */
/* BtRequestName @ 00019fe0  (208 bytes) */

undefined2 BtRequestName(void)

{
  int iVar1;
  undefined1 auStack_1c [6];
  undefined1 local_16;
  undefined2 local_12;
  
  local_12 = 1;
  memset(auStack_1c,0,10);
  bacpy(auStack_1c,(uint)BtInstance[0x8d38] * 0x104 + 0x5401a);
  local_16 = 2;
  iVar1 = hci_send_cmd(BtInstance._0_4_,1,0x19,10,auStack_1c);
  if (iVar1 != 0) {
    local_12 = 0;
  }
  return local_12;
}



/* ---------------------------------------------------------------- */
/* BtStartScan @ 0001a0bc  (200 bytes) */

undefined1 BtStartScan(void)

{
  undefined1 local_9;
  
  if ((((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) && (BtInstance._36160_4_ != 8)) &&
     (BtInstance[0x8d3d] < 7)) {
    BtInstance[0xd] = '\b';
    BtSetup(3);
    local_9 = 0;
  }
  else {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* BtStopScan @ 0001a194  (380 bytes) */

undefined1 BtStopScan(void)

{
  undefined1 local_9;
  
  if (BtInstance[0xd] == '\b') {
    if (BtInstance[0x8d3c] == '\x01') {
      hci_send_cmd(BtInstance._0_4_,1,2,0,0);
    }
    else if (BtInstance[0x8d3c] == '\x02') {
      BtInstance[0x8d3c] = '\0';
    }
    else if (BtInstance[0x8d3c] == '\0') {
      BtInstance[0xd] = '\0';
      BtIssueHciVisible(BtInstance[0xacb5],BtInstance[0x8d3b]);
    }
    local_9 = 0;
  }
  else if ((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) {
    BtInstance[0xd] = '\0';
    local_9 = 0;
  }
  else {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtReadCh0 @ 0001a324  (156 bytes) */

undefined2 cBtReadCh0(void *param_1)

{
  undefined2 local_a;
  
  local_a = 0;
  if (BtInstance._3132_2_ == 3) {
    memcpy(param_1,BtInstance + 0x836,(uint)(ushort)BtInstance._3126_2_);
    local_a = BtInstance._3126_2_;
    BtInstance._3132_2_ = 0;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtReadCh1 @ 0001a3cc  (156 bytes) */

undefined2 cBtReadCh1(void *param_1)

{
  undefined2 local_a;
  
  local_a = 0;
  if (BtInstance._6376_2_ == 3) {
    memcpy(param_1,BtInstance + 0x14e2,(uint)(ushort)BtInstance._6370_2_);
    local_a = BtInstance._6370_2_;
    BtInstance._6376_2_ = 0;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtReadCh2 @ 0001a478  (156 bytes) */

undefined2 cBtReadCh2(void *param_1)

{
  undefined2 local_a;
  
  local_a = 0;
  if (BtInstance._9620_2_ == 3) {
    memcpy(param_1,BtInstance + 0x218e,(uint)(ushort)BtInstance._9614_2_);
    local_a = BtInstance._9614_2_;
    BtInstance._9620_2_ = 0;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtReadCh3 @ 0001a524  (156 bytes) */

undefined2 cBtReadCh3(void *param_1)

{
  undefined2 local_a;
  
  local_a = 0;
  if (BtInstance._12864_2_ == 3) {
    memcpy(param_1,BtInstance + 0x2e3a,(uint)(ushort)BtInstance._12858_2_);
    local_a = BtInstance._12858_2_;
    BtInstance._12864_2_ = 0;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtReadCh4 @ 0001a5d0  (156 bytes) */

undefined2 cBtReadCh4(void *param_1)

{
  undefined2 local_a;
  
  local_a = 0;
  if (BtInstance._16108_2_ == 3) {
    memcpy(param_1,BtInstance + 0x3ae6,(uint)(ushort)BtInstance._16102_2_);
    local_a = BtInstance._16102_2_;
    BtInstance._16108_2_ = 0;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtReadCh5 @ 0001a67c  (156 bytes) */

undefined2 cBtReadCh5(void *param_1)

{
  undefined2 local_a;
  
  local_a = 0;
  if (BtInstance._19352_2_ == 3) {
    memcpy(param_1,BtInstance + 0x4792,(uint)(ushort)BtInstance._19346_2_);
    local_a = BtInstance._19346_2_;
    BtInstance._19352_2_ = 0;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtReadCh6 @ 0001a728  (156 bytes) */

undefined2 cBtReadCh6(void *param_1)

{
  undefined2 local_a;
  
  local_a = 0;
  if (BtInstance._22596_2_ == 3) {
    memcpy(param_1,BtInstance + 0x543e,(uint)(ushort)BtInstance._22590_2_);
    local_a = BtInstance._22590_2_;
    BtInstance._22596_2_ = 0;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtReadCh7 @ 0001a7d4  (156 bytes) */

undefined2 cBtReadCh7(void *param_1)

{
  undefined2 local_a;
  
  local_a = 0;
  if (BtInstance._25840_2_ == 3) {
    memcpy(param_1,BtInstance + 0x60ea,(uint)(ushort)BtInstance._25834_2_);
    local_a = BtInstance._25834_2_;
    BtInstance._25840_2_ = 0;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* DecodeBtStream @ 0001a880  (80 bytes) */

void DecodeBtStream(undefined1 param_1)

{
  if (BtInstance[0xacb7] == '\0') {
    DecodeMode1(param_1);
  }
  else {
    DecodeMode2();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* DecodeMode2 @ 0001a8dc  (296 bytes) */

void DecodeMode2(void)

{
  ushort uVar1;
  uint uVar2;
  
  uVar2 = (uint)(ushort)BtInstance._27020_2_ - (uint)(ushort)BtInstance._27022_2_;
  if (uVar2 != 0) {
    uVar1 = DataToMode2Decoding(0x53718,uVar2 & 0xffff);
    if (uVar1 == uVar2) {
      BtInstance._27022_2_ = 0;
      BtInstance._27020_2_ = 0;
      BtInstance._27024_2_ = 0;
    }
    else {
      BtInstance._27022_2_ = BtInstance._27022_2_ + uVar1;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* DecodeMode1 @ 0001aa1c  (3200 bytes) */

void DecodeMode1(byte param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  ushort uVar4;
  int iVar5;
  byte *pbVar6;
  uint __n;
  size_t sVar7;
  uint __n_00;
  
  iVar1 = (uint)param_1 * 0xcac;
  iVar5 = iVar1 + 0x4d5bc;
  iVar2 = (uint)param_1 * 0xcac;
  pbVar6 = BtInstance + iVar2 + 0x836;
  __n = (uint)*(ushort *)(BtInstance + iVar1 + 0x830) -
        (uint)*(ushort *)(BtInstance + iVar1 + 0x832);
  sVar3 = *(short *)(BtInstance + iVar2 + 0xc3c);
  if (sVar3 == 1) {
    memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
           (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),1);
    *(short *)(BtInstance + iVar2 + 0xc36) = *(short *)(BtInstance + iVar2 + 0xc36) + 1;
    *(short *)(BtInstance + iVar1 + 0x832) = *(short *)(BtInstance + iVar1 + 0x832) + 1;
    sVar7 = __n - 1;
    *(undefined2 *)(BtInstance + iVar2 + 0xc3a) = *(undefined2 *)pbVar6;
    *(undefined2 *)(BtInstance + iVar2 + 0xc38) = *(undefined2 *)(BtInstance + iVar2 + 0xc3a);
    if (*(short *)(BtInstance + iVar2 + 0xc3a) == 0) {
      if (sVar7 == 0) {
        *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
        *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 0;
      }
    }
    else if ((int)sVar7 < (int)(uint)*(ushort *)(BtInstance + iVar2 + 0xc3a)) {
      memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
             (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),sVar7);
      *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 2;
      *(short *)(BtInstance + iVar2 + 0xc3a) = *(short *)(BtInstance + iVar2 + 0xc3a) - (short)sVar7
      ;
      *(short *)(BtInstance + iVar2 + 0xc36) = *(short *)(BtInstance + iVar2 + 0xc36) + (short)sVar7
      ;
      *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
      *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
      *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
    }
    else {
      memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
             (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),
             (uint)*(ushort *)(BtInstance + iVar2 + 0xc3a));
      uVar4 = *(ushort *)(BtInstance + iVar2 + 0xc3a);
      *(short *)(BtInstance + iVar1 + 0x832) =
           *(short *)(BtInstance + iVar1 + 0x832) + *(short *)(BtInstance + iVar2 + 0xc3a);
      *(short *)(BtInstance + iVar2 + 0xc36) =
           *(short *)(BtInstance + iVar2 + 0xc36) + *(short *)(BtInstance + iVar2 + 0xc3a);
      *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 3;
      if (sVar7 == uVar4) {
        *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
      }
    }
  }
  else if (sVar3 == 2) {
    __n_00 = 0x400 - *(ushort *)(BtInstance + iVar2 + 0xc36);
    sVar3 = (short)__n;
    if (__n_00 < *(ushort *)(BtInstance + iVar2 + 0xc3a)) {
      BtInstance[iVar2 + 0xc3e] = 1;
      if (__n_00 < __n) {
        memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
               (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),__n_00);
        sVar3 = (short)__n_00;
        *(short *)(BtInstance + iVar1 + 0x832) = *(short *)(BtInstance + iVar1 + 0x832) + sVar3;
        *(short *)(BtInstance + iVar2 + 0xc36) = *(short *)(BtInstance + iVar2 + 0xc36) + sVar3;
        *(short *)(BtInstance + iVar2 + 0xc3a) = *(short *)(BtInstance + iVar2 + 0xc3a) - sVar3;
        *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 3;
      }
      else {
        memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
               (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),__n);
        *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 2;
        *(short *)(BtInstance + iVar2 + 0xc3a) = *(short *)(BtInstance + iVar2 + 0xc3a) - sVar3;
        *(short *)(BtInstance + iVar2 + 0xc36) = *(short *)(BtInstance + iVar2 + 0xc36) + sVar3;
        *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
      }
    }
    else {
      BtInstance[iVar2 + 0xc3e] = 0;
      if ((int)__n < (int)(uint)*(ushort *)(BtInstance + iVar2 + 0xc3a)) {
        memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
               (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),__n);
        *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 2;
        *(short *)(BtInstance + iVar2 + 0xc3a) = *(short *)(BtInstance + iVar2 + 0xc3a) - sVar3;
        *(short *)(BtInstance + iVar2 + 0xc36) = *(short *)(BtInstance + iVar2 + 0xc36) + sVar3;
        *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
      }
      else {
        memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
               (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),
               (uint)*(ushort *)(BtInstance + iVar2 + 0xc3a));
        uVar4 = *(ushort *)(BtInstance + iVar2 + 0xc3a);
        *(short *)(BtInstance + iVar1 + 0x832) =
             *(short *)(BtInstance + iVar1 + 0x832) + *(short *)(BtInstance + iVar2 + 0xc3a);
        *(short *)(BtInstance + iVar2 + 0xc36) =
             *(short *)(BtInstance + iVar2 + 0xc36) + *(short *)(BtInstance + iVar2 + 0xc3a);
        *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 3;
        if (__n == uVar4) {
          *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
          *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
          *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
        }
      }
    }
  }
  else if (sVar3 == 0) {
    *(undefined2 *)(BtInstance + iVar2 + 0xc36) = 0;
    if (BtInstance[iVar2 + 0xc3e] == '\x01') {
      *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 2;
    }
    else if ((int)__n < 2) {
      memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
             (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),1);
      *(short *)(BtInstance + iVar1 + 0x832) = *(short *)(BtInstance + iVar1 + 0x832) + 1;
      *(short *)(BtInstance + iVar2 + 0xc36) = *(short *)(BtInstance + iVar2 + 0xc36) + 1;
      *(ushort *)(BtInstance + iVar2 + 0xc3a) = (ushort)*pbVar6;
      *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 1;
      *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
      *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
      *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
    }
    else {
      memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
             (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),2);
      *(short *)(BtInstance + iVar2 + 0xc36) = *(short *)(BtInstance + iVar2 + 0xc36) + 2;
      *(short *)(BtInstance + iVar1 + 0x832) = *(short *)(BtInstance + iVar1 + 0x832) + 2;
      sVar7 = __n - 2;
      *(undefined2 *)(BtInstance + iVar2 + 0xc3a) = *(undefined2 *)pbVar6;
      *(undefined2 *)(BtInstance + iVar2 + 0xc38) = *(undefined2 *)(BtInstance + iVar2 + 0xc3a);
      if (*(short *)(BtInstance + iVar2 + 0xc3a) == 0) {
        if (sVar7 == 0) {
          *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
          *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
          *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
        }
      }
      else if ((int)sVar7 < (int)(uint)*(ushort *)(BtInstance + iVar2 + 0xc3a)) {
        memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
               (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),sVar7);
        *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 2;
        *(short *)(BtInstance + iVar2 + 0xc3a) =
             *(short *)(BtInstance + iVar2 + 0xc3a) - (short)sVar7;
        *(short *)(BtInstance + iVar2 + 0xc36) =
             *(short *)(BtInstance + iVar2 + 0xc36) + (short)sVar7;
        *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
      }
      else {
        memcpy(pbVar6 + *(ushort *)(BtInstance + iVar2 + 0xc36),
               (void *)(iVar5 + (uint)*(ushort *)(BtInstance + iVar1 + 0x832)),
               (uint)*(ushort *)(BtInstance + iVar2 + 0xc3a));
        uVar4 = *(ushort *)(BtInstance + iVar2 + 0xc3a);
        *(short *)(BtInstance + iVar1 + 0x832) =
             *(short *)(BtInstance + iVar1 + 0x832) + *(short *)(BtInstance + iVar2 + 0xc3a);
        *(short *)(BtInstance + iVar2 + 0xc36) =
             *(short *)(BtInstance + iVar2 + 0xc36) + *(short *)(BtInstance + iVar2 + 0xc3a);
        *(undefined2 *)(BtInstance + iVar2 + 0xc3c) = 3;
        if (sVar7 == uVar4) {
          *(undefined2 *)(BtInstance + iVar1 + 0x832) = 0;
          *(undefined2 *)(BtInstance + iVar1 + 0x830) = 0;
          *(undefined2 *)(BtInstance + iVar1 + 0x834) = 0;
        }
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* BtTurnOnSeq @ 0001b6b0  (3800 bytes) */

void BtTurnOnSeq(void)

{
  int iVar1;
  char acStack_284 [248];
  _union_1051 local_18c [33];
  undefined4 local_108;
  undefined1 auStack_100 [20];
  undefined2 local_ec;
  undefined4 local_e8;
  undefined4 uStack_e4;
  undefined4 uStack_e0;
  undefined4 local_dc;
  undefined4 uStack_d8;
  undefined1 auStack_d4 [20];
  undefined1 auStack_c0 [20];
  undefined1 auStack_ac [23];
  undefined1 local_95;
  undefined4 local_94 [4];
  timespec tStack_84;
  timespec tStack_7c;
  undefined1 local_71;
  timespec tStack_70;
  timespec tStack_68;
  undefined1 auStack_5d [6];
  undefined1 auStack_57 [6];
  byte local_51;
  int local_50;
  int local_4c;
  char *local_48;
  char *local_44;
  undefined *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 *local_18;
  int local_14;
  undefined4 local_10;
  char *local_c;
  
  switch(BtInstance[0xace6]) {
  case '\0':
    memset(BtInstance + 0x2c,0,0x6560);
    for (local_51 = 0; local_51 < 8; local_51 = local_51 + 1) {
      BtClearChBuf(local_51);
      *(undefined4 *)(BtInstance + (uint)local_51 * 0xcac + 0xc40) = 0xffffffff;
    }
    for (local_51 = 0; local_51 < 0x1e; local_51 = local_51 + 1) {
      BtInstance[(uint)local_51 * 0x10c + 0x8e56] = 8;
    }
    BtInstance._28050_2_ = 0;
    BtInstance._28052_2_ = 0;
    BtInstance[0x8d3c] = 0;
    BtInstance[0x8d3b] = 1;
    BtInstance._16_4_ = 0xffffffff;
    BtInstance[0x8d3a] = 0;
    BtInstance[0x8d3d] = 0;
    BtInstance._0_4_ = hci_open_dev(0);
    ioctl(BtInstance._0_4_,0x400448ca,0);
    ioctl(BtInstance._0_4_,0x400448c9,0);
    clock_gettime(1,&tStack_68);
    BtInstance._36168_4_ = tStack_68.tv_nsec;
    BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    break;
  case '\x01':
    cBtHandleHCI();
    clock_gettime(1,&tStack_70);
    local_50 = tStack_70.tv_nsec;
    if (400000000 < (uint)(tStack_70.tv_nsec - BtInstance._36168_4_)) {
      BtSetupPinEvent();
      BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    }
    break;
  case '\x02':
    if (BtInstance[0xacb7] == '\x01') {
      hci_send_cmd(BtInstance._0_4_,0x3f,0xff26,3,&SimplePairingEnable);
    }
    else {
      hci_send_cmd(BtInstance._0_4_,0x3f,0xff26,3,&SimplePairingDisable);
    }
    BtInstance[0xc] = '\x01';
    BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    break;
  case '\x03':
    cBtHandleHCI();
    if (BtInstance[0xc] == '\0') {
      if (BtInstance[0xacb7] == '\x01') {
        hci_send_cmd(BtInstance._0_4_,0x3f,0xff26,3,&ExtendedFeaturesEnable);
      }
      else {
        hci_send_cmd(BtInstance._0_4_,0x3f,0xff26,3,&ExtendedFeaturesDisable);
      }
      BtInstance[0xc] = '\x01';
      BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    }
    break;
  case '\x04':
    cBtHandleHCI();
    if (BtInstance[0xc] == '\0') {
      local_71 = BtInstance[0xacb7] != '\x01';
      hci_send_cmd(BtInstance._0_4_,3,0x20,1,&local_71);
      BtInstance[0xc] = '\x01';
      BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    }
    break;
  case '\x05':
    cBtHandleHCI();
    if (BtInstance[0xc] == '\0') {
      ioctl(BtInstance._0_4_,0x400448ca,0);
      ioctl(BtInstance._0_4_,0x400448c9,0);
      clock_gettime(1,&tStack_7c);
      BtInstance._36168_4_ = tStack_7c.tv_nsec;
      BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    }
    break;
  case '\x06':
    cBtHandleHCI();
    clock_gettime(1,&tStack_84);
    local_4c = tStack_84.tv_nsec;
    if (400000000 < (uint)(tStack_84.tv_nsec - BtInstance._36168_4_)) {
      BtIssueHciVisible(BtInstance[0xacb5],BtInstance[0x8d3b]);
      BtInstance[0xc] = '\x01';
      BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    }
    break;
  case '\a':
    cBtHandleHCI();
    if (BtInstance[0xc] == '\0') {
      snprintf(acStack_284,0x78,"%s",0x57e77);
      hci_send_cmd(BtInstance._0_4_,3,0x13,0xf8,acStack_284);
      BtInstance[0xc] = '\x01';
      BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    }
    break;
  case '\b':
    cBtHandleHCI();
    if (BtInstance[0xc] == '\0') {
      if (BtInstance[0xacb7] == '\x01') {
        local_94[0] = 0;
        local_94[1] = 0xdefacade;
        local_94[2] = 0xafdecade;
        local_94[3] = 0xffcacade;
        local_95 = 1;
        local_48 = "Wireless EV3";
        local_44 = "MINDSTORMS EV3";
        local_40 = &DAT_0003e8f0;
        local_3c = 0;
        local_38 = 0;
        local_34 = 0;
        local_30 = 0;
        local_2c = 0;
        local_28 = 0;
        local_24 = 0;
        local_20 = 0;
        local_1c = 0;
        local_14 = sdp_record_alloc();
        sdp_uuid128_create(&local_e8,local_94);
        local_18 = &uStack_e4;
        sdp_set_service_id(local_14,local_e8,uStack_e4,uStack_e0,local_dc,uStack_d8);
        local_18 = (undefined4 *)(local_14 + 0x10);
        local_24 = sdp_list_append(0,&local_e8);
        sdp_set_service_classes(local_14,local_24);
        local_18 = (undefined4 *)(local_14 + 0x10);
        sdp_uuid16_create(auStack_100,0x1101);
        local_ec = 0x100;
        local_20 = sdp_list_append(0,auStack_100);
        sdp_set_profile_descs(local_14,local_20);
        sdp_uuid16_create(auStack_ac,0x1002);
        local_30 = sdp_list_append(0,auStack_ac);
        sdp_set_browse_groups(local_14,local_30);
        sdp_uuid16_create(auStack_c0,0x100);
        local_38 = sdp_list_append(0,auStack_c0);
        local_2c = sdp_list_append(0,local_38);
        sdp_uuid16_create(auStack_d4,3);
        local_1c = sdp_data_alloc(8,&local_95);
        local_34 = sdp_list_append(0,auStack_d4);
        sdp_list_append(local_34,local_1c);
        sdp_list_append(local_2c,local_34);
        local_28 = sdp_list_append(0,local_2c);
        sdp_set_access_protos(local_14,local_28);
        sdp_set_info_attr(local_14,local_48,local_40,local_44);
        memcpy(auStack_5d,&DAT_0003e8b9,6);
        memcpy(auStack_57,&DAT_0003e8b3,6);
        session = sdp_connect(auStack_5d,auStack_57,1);
        local_18 = (undefined4 *)(local_14 + 0x10);
        local_3c = sdp_record_register(session,local_14,0);
        sdp_data_free(local_1c);
        sdp_list_free(local_38,0);
        sdp_list_free(local_34,0);
        sdp_list_free(local_30,0);
        sdp_list_free(local_28,0);
        sdp_list_free(local_2c,0);
        sdp_list_free(local_24,0);
        sdp_list_free(local_20,0);
      }
      BtInstance[0xace6] = BtInstance[0xace6] + '\x01';
    }
    break;
  case '\t':
    local_10 = 0;
    local_c = "DisplayYesNo";
    cBtHandleHCI();
    if (BtInstance[0xc] == '\0') {
      BtInstance[0xace6] = '\0';
      BtInstance[0xacb6] = 1;
      BtInstance[0xd] = BtInstance[0xd] & 0xfe;
      BtSetup(0);
      conn = dbus_bus_get(1,0);
      adapter_path = get_adapter_path(conn,local_10);
      iVar1 = dbus_connection_register_object_path(conn,agent_path,&agent_table_9604,0);
      if (iVar1 == 0) {
        fwrite("Can\'t register object path for agent\n",1,0x25,stderr);
      }
      iVar1 = register_agent(conn,adapter_path,agent_path,local_c);
      if (iVar1 < 0) {
        dbus_connection_unref(conn);
                    /* WARNING: Subroutine does not return */
        exit(1);
      }
      iVar1 = dbus_connection_add_filter(conn,agent_filter,0,0);
      if (iVar1 == 0) {
        fwrite("Can\'t add signal filter",1,0x17,stderr);
      }
      snprintf(acStack_284,0x80,"interface=%s,member=NameOwnerChanged,arg0=%s",
               "org.freedesktop.DBus","org.bluez");
      dbus_bus_add_match(conn,acStack_284,0);
      memset(local_18c,0,0x8c);
      local_108 = 1;
      local_18c[0].sa_handler = sig_term;
      sigaction(0xf,(sigaction *)local_18c,(sigaction *)0x0);
      sigaction(2,(sigaction *)local_18c,(sigaction *)0x0);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* sdp_set_service_classes @ 0001c644  (52 bytes) */

undefined4 sdp_set_service_classes(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = sdp_set_uuidseq_attr(param_1,1,param_2);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* sdp_set_browse_groups @ 0001c678  (52 bytes) */

undefined4 sdp_set_browse_groups(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = sdp_set_uuidseq_attr(param_1,5,param_2);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* BtClose @ 0001c6ac  (356 bytes) */

void BtClose(void)

{
  BtDisconnectAll();
  if (BtInstance[0xacb6] == '\x01') {
    unregister_agent(conn,adapter_path,agent_path);
  }
  if ((BtInstance[0xacb7] == '\x01') && (session != 0)) {
    sdp_close(session);
    session = 0;
  }
  BtCloseBtSocket(0x4d19c);
  if (2 < (int)BtInstance._0_4_) {
    ioctl(BtInstance._0_4_,0x400448ca,0);
    hci_close_dev(BtInstance._0_4_);
    BtInstance._0_4_ = 0xffffffff;
  }
  I2cStop();
  return;
}



/* ---------------------------------------------------------------- */
/* BtTurnOffSeq @ 0001c834  (88 bytes) */

void BtTurnOffSeq(void)

{
  BtClose();
  BtSetup(8);
  BtInstance[0xacb6] = 0;
  BtInstance[0xd] = 0;
  BtInstance[0xace6] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* BtUpdate @ 0001c89c  (2448 bytes) */

void BtUpdate(void)

{
  int iVar1;
  byte local_3e;
  byte local_3d;
  int *local_3c;
  ssize_t local_38;
  undefined1 *local_34;
  int *local_30;
  uint local_2c;
  undefined4 local_28;
  byte local_21;
  ssize_t local_20;
  undefined1 *local_1c;
  uint *local_18;
  int local_14;
  uint local_10;
  int local_c;
  
  switch(BtInstance._36160_4_) {
  case (BADTYPE)0x0:
    cBtHandleHCI();
    dbus_connection_read_write_dispatch(conn,0);
    local_3c = (int *)(BtInstance + 0xc40);
    BtInstance._40_4_ = 10;
    iVar1 = accept(BtInstance._16_4_,(sockaddr *)(BtInstance + 0x1e),
                   (socklen_t *)(BtInstance + 0x28));
    *local_3c = iVar1;
    if (-1 < *local_3c) {
      bacpy(local_3c + 1,0x4d1ac);
      iVar1 = cBtFindDevAdr(local_3c + 1,&local_3d);
      if (iVar1 == 0) {
        cBtSetDevConnectedStatus(local_3d);
      }
      iVar1 = cBtFindSearchAdr((uint)local_3d * 0x10c + 0x55fd0,&local_3d);
      if (iVar1 == 0) {
        cBtSetSearchConnectedStatus(local_3d);
      }
      BtSetup(2);
      BtInstance[0xcd4] = 2;
      if (BtInstance[0xacb7] == '\x01') {
        I2cStart();
      }
    }
    break;
  case (BADTYPE)0x1:
    cBtHandleHCI();
    dbus_connection_read_write_dispatch(conn,0);
    for (local_21 = 1; local_21 < 8; local_21 = local_21 + 1) {
      local_1c = BtInstance + (uint)local_21 * 0xcac + 0x430;
      iVar1 = (uint)local_21 * 0xcac;
      local_18 = (uint *)(BtInstance + iVar1 + 0xc40);
      if ((BtInstance[(uint)local_21 * 0xcac + 0xcd4] != '\x01') && (*local_18 != 0xffffffff)) {
        if (*(short *)(BtInstance + (uint)local_21 * 0xcac + 0x834) == 0) {
          *(undefined4 *)(BtInstance + iVar1 + 0xc4c) = 0;
          *(undefined4 *)(BtInstance + iVar1 + 0xc50) = 0;
          local_c = iVar1 + 0x4dde0;
          for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
            *(undefined4 *)(local_c + local_10 * 4) = 0;
          }
          local_18[(*local_18 >> 5) + 5] = local_18[(*local_18 >> 5) + 5] | 1 << (*local_18 & 0x1f);
          if (BtInstance[(uint)local_21 * 0xcac + 0xcd4] == '\0') {
            local_14 = select(*local_18 + 1,(fd_set *)0x0,(fd_set *)(BtInstance + iVar1 + 0xc54),
                              (fd_set *)0x0,(timeval *)(BtInstance + iVar1 + 0xc4c));
            if (0 < local_14) {
              iVar1 = cBtFindDevChNo(local_21,&local_3e);
              if (iVar1 == 0) {
                cBtSetDevConnectedStatus(local_3e);
              }
              iVar1 = cBtFindSearchAdr((uint)local_3e * 0x10c + 0x55fd0,&local_3e);
              if (iVar1 == 0) {
                cBtSetSearchConnectedStatus(local_3e);
              }
              BtInstance[0xd] = BtInstance[0xd] & 0xef;
              BtInstance[(uint)local_21 * 0xcac + 0xcd4] = 2;
            }
          }
          else {
            iVar1 = select(*local_18 + 1,(fd_set *)(BtInstance + iVar1 + 0xc54),(fd_set *)0x0,
                           (fd_set *)0x0,(timeval *)(BtInstance + iVar1 + 0xc4c));
            if (0 < iVar1) {
              local_20 = read(*local_18,local_1c,0x400);
              if (local_20 < 0) {
                BtCloseBtSocket(local_18);
              }
              else if (0 < local_20) {
                *(undefined2 *)(local_1c + 0x402) = 0;
                *(short *)(local_1c + 0x400) = (short)local_20;
                *(undefined2 *)(local_1c + 0x404) = 1;
                DecodeBtStream(local_21);
              }
            }
          }
        }
        else {
          DecodeBtStream(local_21);
        }
      }
    }
    usleep(0x14);
    break;
  case (BADTYPE)0x2:
    cBtHandleHCI();
    if (BtInstance[0xacb7] == '\0') {
      local_34 = BtInstance + 0x430;
    }
    else {
      local_34 = BtInstance + 0x658c;
    }
    local_30 = (int *)(BtInstance + 0xc40);
    if (BtInstance._3136_4_ != -1) {
      if (*(short *)(local_34 + 0x404) == 0) {
        BtInstance._3148_4_ = 0;
        BtInstance._3152_4_ = 0;
        local_28 = 0x4dde0;
        for (local_2c = 0; local_2c < 0x20; local_2c = local_2c + 1) {
          *(undefined4 *)(BtInstance + local_2c * 4 + 0xc54) = 0;
        }
        *(uint *)(BtInstance + (((uint)BtInstance._3136_4_ >> 5) + 4) * 4 + 0xc44) =
             *(uint *)(BtInstance + (((uint)BtInstance._3136_4_ >> 5) + 4) * 4 + 0xc44) |
             1 << ((byte)BtInstance[0xc40] & 0x1f);
        iVar1 = select(BtInstance._3136_4_ + 1,(fd_set *)(BtInstance + 0xc54),(fd_set *)0x0,
                       (fd_set *)0x0,(timeval *)(BtInstance + 0xc4c));
        if (iVar1 != 0) {
          local_38 = read(*local_30,local_34,0x400);
          if (local_38 < 0) {
            BtCloseBtSocket(0x4ddcc);
          }
          else if (0 < local_38) {
            *(undefined2 *)(local_34 + 0x402) = 0;
            *(short *)(local_34 + 0x400) = (short)local_38;
            *(undefined2 *)(local_34 + 0x404) = 1;
            DecodeBtStream(0);
          }
        }
      }
      else {
        DecodeBtStream(0);
      }
    }
    usleep(0x14);
    break;
  case (BADTYPE)0x3:
    cBtHandleHCI();
    break;
  case (BADTYPE)0x4:
    break;
  case (BADTYPE)0x5:
    BtTurnOnSeq();
    break;
  case (BADTYPE)0x6:
    BtTurnOffSeq();
    break;
  case (BADTYPE)0x7:
    if (BtInstance[0xace7] == '\0') {
      BtTurnOffSeq();
      if ((BtInstance[0xd] & 1) == 0) {
        BtInstance[0xace7] = BtInstance[0xace7] + '\x01';
        BtInstance[0xd] = BtInstance[0xd] | 1;
        BtInstance._36160_4_ = 7;
      }
    }
    else {
      BtTurnOnSeq();
    }
  }
  BtTxMsgs();
  return;
}



/* ---------------------------------------------------------------- */
/* create_paired_device_reply @ 0001d250  (756 bytes) */

void create_paired_device_reply(undefined4 param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  char *local_40 [4];
  undefined1 local_2e [18];
  int local_1c;
  undefined4 local_18;
  short local_12;
  
  local_12 = 1;
  local_2e._10_4_ = param_2;
  local_18 = dbus_pending_call_steal_reply(param_1);
  dbus_error_init(local_40);
  iVar2 = dbus_set_error_from_message(local_40,local_18);
  if (iVar2 != 0) {
    iVar2 = strcmp("org.bluez.Error.AlreadyExists",local_40[0]);
    if (iVar2 != 0) {
      local_12 = 0;
    }
    dbus_error_free(local_40);
  }
  if (local_12 == 1) {
    bVar1 = *(byte *)(local_2e._10_4_ + 6);
    iVar2 = socket(0x1f,1,3);
    *(int *)(BtInstance + (uint)bVar1 * 0xcac + 0xc40) = iVar2;
    local_2e._0_2_ = 0x1f;
    local_2e[8] = '\x01';
    bacpy(local_2e + 2,local_2e._10_4_);
    local_2e._14_4_ =
         fcntl(*(int *)(BtInstance + (uint)*(byte *)(local_2e._10_4_ + 6) * 0xcac + 0xc40),3,0);
    fcntl(*(int *)(BtInstance + (uint)*(byte *)(local_2e._10_4_ + 6) * 0xcac + 0xc40),4,
          local_2e._14_4_ | 0x800);
    local_1c = connect(*(int *)(BtInstance + (uint)*(byte *)(local_2e._10_4_ + 6) * 0xcac + 0xc40),
                       (sockaddr *)local_2e,10);
    BtClearChBuf(*(undefined1 *)(local_2e._10_4_ + 6));
    BtInstance[(uint)*(byte *)(local_2e._10_4_ + 6) * 0xcac + 0xcd4] = 0;
    usleep(0x14);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* create_paired_device @ 0001d550  (496 bytes) */

undefined4
create_paired_device
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5,undefined1 param_6)

{
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_14;
  int local_10;
  int local_c;
  
  local_28 = param_4;
  local_24 = param_3;
  local_20 = param_2;
  local_1c = param_1;
  str2ba(param_5,&PairedDevInfo);
  PairedDevInfo._6_1_ = param_6;
  local_c = dbus_message_new_method_call
                      ("org.bluez",local_20,"org.bluez.Adapter","CreatePairedDevice");
  if (local_c == 0) {
    fwrite("Can\'t allocate new method call\n",1,0x1f,stderr);
    local_2c = 0;
  }
  else {
    dbus_message_append_args(local_c,0x73,&param_5,0x6f,&local_24,0x73,&local_28,0);
    local_10 = dbus_connection_send_with_reply(local_1c,local_c,&local_14,0xffffffff);
    if (local_14 != 0) {
      dbus_pending_call_set_notify(local_14,create_paired_device_reply,&PairedDevInfo,0);
    }
    dbus_message_unref(local_c);
    if (local_10 == 0) {
      fwrite("Not enough memory for message send\n",1,0x23,stderr);
      local_2c = 0;
    }
    else {
      dbus_connection_flush(local_1c);
      usleep(0x14);
      local_2c = 1;
    }
  }
  return local_2c;
}



/* ---------------------------------------------------------------- */
/* BtConnectTo @ 0001d764  (224 bytes) */

bool BtConnectTo(undefined1 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  __pid_t param3;
  undefined4 local_bc;
  undefined4 uStack_b8;
  undefined1 local_b1;
  char acStack_ac [128];
  undefined1 auStack_2c [20];
  char *local_18;
  
  local_18 = "DisplayYesNo";
  local_bc = param_2;
  uStack_b8 = param_3;
  local_b1 = param_1;
  param3 = getpid();
  snprintf(acStack_ac,0x80,"/org/bluez/agent_%d",param3);
  ba2str(&local_bc,auStack_2c);
  cVar1 = create_paired_device(conn,adapter_path,acStack_ac,local_18,auStack_2c,local_b1);
  return cVar1 != '\0';
}



/* ---------------------------------------------------------------- */
/* BtSetMode2 @ 0001d858  (404 bytes) */

undefined1 BtSetMode2(char param_1)

{
  undefined1 local_9;
  
  local_9 = 0;
  if ((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) {
    if (param_1 == '\0') {
      if (BtInstance[0xacb7] == '\0') {
        BtInstance[0xd] = '\0';
      }
      else {
        BtInstance[0xacb7] = '\0';
        if (BtInstance._36160_4_ != 8) {
          BtInstance[0xd] = '@';
          BtSetup(7);
        }
      }
    }
    else if (BtInstance[0xacb7] == '\0') {
      BtInstance[0xacb7] = '\x01';
      if (BtInstance._36160_4_ != 8) {
        BtInstance[0xd] = '@';
        BtSetup(7);
      }
    }
    else {
      BtInstance[0xd] = '\0';
    }
  }
  else {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* BtGetMode2 @ 0001d9fc  (76 bytes) */

undefined4 BtGetMode2(undefined1 *param_1)

{
  *param_1 = BtInstance[0xacb7];
  return 0;
}



/* ---------------------------------------------------------------- */
/* BtSetOnOff @ 0001da54  (300 bytes) */

undefined1 BtSetOnOff(char param_1)

{
  undefined1 local_9;
  
  local_9 = 0;
  if ((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) {
    if (param_1 == '\0') {
      if (BtInstance._36160_4_ == 8) {
        BtInstance[0xd] = '\0';
      }
      else {
        BtSetup(6);
        BtInstance[0xd] = '\x01';
      }
    }
    else if (BtInstance._36160_4_ == 8) {
      BtSetup(5);
      BtInstance[0xd] = '\x01';
    }
    else {
      BtInstance[0xd] = '\0';
    }
  }
  else {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* BtGetOnOff @ 0001db8c  (76 bytes) */

undefined4 BtGetOnOff(undefined1 *param_1)

{
  *param_1 = BtInstance[0xacb6];
  return 0;
}



/* ---------------------------------------------------------------- */
/* BtIssueHciVisible @ 0001dbe4  (184 bytes) */

undefined1 BtIssueHciVisible(char param_1,char param_2)

{
  undefined1 uVar1;
  byte local_a [2];
  
  local_a[0] = 0;
  if (param_2 != '\0') {
    local_a[0] = 2;
  }
  if (param_1 != '\0') {
    local_a[0] = local_a[0] | 1;
  }
  uVar1 = hci_send_cmd(BtInstance._0_4_,3,0x1a,1,local_a);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* BtSetVisibility @ 0001dca4  (324 bytes) */

undefined1 BtSetVisibility(undefined1 param_1)

{
  char cVar1;
  undefined1 local_9;
  
  local_9 = 0;
  if ((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) {
    if (BtInstance._36160_4_ == 8) {
      BtInstance[0xd] = '\0';
      BtInstance[0xacb5] = param_1;
    }
    else {
      cVar1 = BtIssueHciVisible(param_1,BtInstance[0x8d3b]);
      if (cVar1 == '\0') {
        BtInstance[0xd] = '\x02';
        BtInstance[0xacb5] = param_1;
      }
      else {
        BtInstance[0xd] = -0x80;
      }
    }
  }
  else {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* BtGetVisibility @ 0001ddfc  (48 bytes) */

undefined1 BtGetVisibility(void)

{
  return BtInstance[0xacb5];
}



/* ---------------------------------------------------------------- */
/* cBtFindDevName @ 0001de38  (328 bytes) */

bool cBtFindDevName(byte *param_1,char *param_2,byte param_3)

{
  int iVar1;
  byte local_9;
  
  local_9 = param_3;
  if (*param_2 == '\0') {
    for (; (BtInstance[(uint)local_9 * 0x10c + 0x8d4c] == '\0' && (local_9 < 0x1e));
        local_9 = local_9 + 1) {
    }
  }
  else {
    for (; (iVar1 = strcmp(param_2,BtInstance + (uint)local_9 * 0x10c + 0x8d4c), iVar1 != 0 &&
           (local_9 < 0x1e)); local_9 = local_9 + 1) {
    }
  }
  if (local_9 < 0x1e) {
    *param_1 = local_9;
  }
  return local_9 < 0x1e;
}



/* ---------------------------------------------------------------- */
/* BtClearSearchListEntry @ 0001df8c  (304 bytes) */

undefined1 BtClearSearchListEntry(byte param_1)

{
  undefined1 local_9;
  
  local_9 = 2;
  if (param_1 < 0x1e) {
    memset(BtInstance + (uint)param_1 * 0x104 + 0x6e8e,0,6);
    BtInstance[(uint)param_1 * 0x104 + 0x6d96] = 0;
    BtInstance[(uint)param_1 * 0x104 + 0x6e97] = 0;
    BtInstance[(uint)param_1 * 0x104 + 0x6e98] = 0;
    local_9 = 0;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtFindSearchName @ 0001e0cc  (204 bytes) */

bool cBtFindSearchName(byte *param_1,char *param_2)

{
  int iVar1;
  byte local_9;
  
  for (local_9 = 0;
      (iVar1 = strcmp(param_2,BtInstance + (uint)local_9 * 0x104 + 0x6d96), iVar1 != 0 &&
      (local_9 < 0x1e)); local_9 = local_9 + 1) {
  }
  if (local_9 < 0x1e) {
    *param_1 = local_9;
  }
  return local_9 < 0x1e;
}



/* ---------------------------------------------------------------- */
/* Connect @ 0001e1a0  (696 bytes) */

undefined1 Connect(undefined4 param_1,undefined2 param_2,undefined1 param_3)

{
  int iVar1;
  undefined1 local_a;
  byte local_9;
  
  local_a = 0;
  if (BtInstance._36160_4_ == 0) {
    BtSetup(1);
    iVar1 = BtConnectTo(param_3,param_1,param_2);
    if (iVar1 == 1) {
      local_a = 1;
    }
    else {
      BtSetup(0);
      local_a = 0;
    }
  }
  else if (BtInstance._36160_4_ == 1) {
    local_a = BtConnectTo(param_3,param_1,param_2);
  }
  else if (BtInstance._36160_4_ == 2) {
    for (local_9 = 0; local_9 < 0x1e; local_9 = local_9 + 1) {
      if (BtInstance[(uint)local_9 * 0x10c + 0x8e55] == '\x01') {
        if (BtInstance[(uint)local_9 * 0x10c + 0x8e56] == '\0') {
          cBtDisconnect((uint)local_9 * 0x10c + 0x55ed8);
          local_9 = 0x1e;
        }
      }
    }
    BtSetup(1);
    iVar1 = BtConnectTo(param_3,param_1,param_2);
    if (iVar1 == 1) {
      local_a = 1;
    }
    else {
      BtSetup(0);
      local_a = 0;
    }
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtConnect @ 0001e468  (1036 bytes) */

undefined1 cBtConnect(undefined4 param_1)

{
  int iVar1;
  byte local_13;
  undefined1 local_12;
  byte local_11;
  undefined4 *local_10;
  char local_9;
  
  local_12 = 0;
  local_9 = '\0';
  if (((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) && (BtInstance._36160_4_ != 8)) {
    if (BtInstance[0xacb7] == '\0') {
      iVar1 = cBtFindDevName(&local_13,param_1,0);
      if ((iVar1 == 1) && (BtInstance[(uint)local_13 * 0x10c + 0x8e55] == '\x01')) {
        local_9 = '\x01';
        BtInstance[0xd] = '\0';
      }
      if (local_9 == '\0') {
        local_11 = 1;
        while ((local_11 < 8 && (BtInstance[(uint)local_11 * 0xcac + 0xcd4] != '\x01'))) {
          local_11 = local_11 + 1;
        }
        if (local_11 < 8) {
          BtInstance[0x8d18] = local_11;
          iVar1 = cBtFindDevName(&local_13,param_1,0);
          if (iVar1 == 1) {
            local_10 = (undefined4 *)(BtInstance + (uint)local_13 * 0x10c + 0x8e44);
          }
          else {
            iVar1 = cBtFindSearchName(&local_13,param_1);
            if (iVar1 == 1) {
              local_10 = (undefined4 *)(BtInstance + (uint)local_13 * 0x104 + 0x6e8e);
            }
            else {
              local_12 = 2;
              BtInstance[0xd] = -0x80;
            }
          }
          if (-1 < BtInstance[0xd]) {
            snprintf(BtInstance + 0x8c16,0x78,"%s",param_1);
            iVar1 = Connect(*local_10,*(undefined2 *)(local_10 + 1),local_11);
            if (iVar1 == 0) {
              local_12 = 2;
              BtInstance[0xd] = -0x80;
            }
            else {
              BtInstance[0xd] = '\x10';
            }
          }
        }
        else {
          local_12 = 2;
          BtInstance[0xd] = -0x80;
        }
      }
    }
    else {
      local_12 = 2;
      BtInstance[0xd] = -0x80;
    }
  }
  else {
    local_12 = 2;
    BtInstance[0xd] = -0x80;
  }
  return local_12;
}



/* ---------------------------------------------------------------- */
/* cBtDiscDevIndex @ 0001e894  (292 bytes) */

bool cBtDiscDevIndex(byte param_1)

{
  char cVar1;
  
  cVar1 = BtInstance[(uint)param_1 * 0x10c + 0x8e55];
  if (cVar1 == '\x01') {
    BtInstance[0xd] = 0x20;
    BtCloseBtSocket((uint)(byte)BtInstance[(uint)param_1 * 0x10c + 0x8e56] * 0xcac + 0x4ddcc);
  }
  return cVar1 == '\x01';
}



/* ---------------------------------------------------------------- */
/* cBtDiscChNo @ 0001e9c4  (260 bytes) */

undefined1 cBtDiscChNo(char param_1)

{
  undefined1 local_a;
  byte local_9;
  
  local_a = 0;
  for (local_9 = 0; local_9 < 0x1e; local_9 = local_9 + 1) {
    if (BtInstance[(uint)local_9 * 0x10c + 0x8e55] == '\x01') {
      if (param_1 == BtInstance[(uint)local_9 * 0x10c + 0x8e56]) {
        cBtDiscDevIndex(local_9);
        local_9 = 0x1e;
        local_a = 1;
      }
    }
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtDisconnect @ 0001ead4  (312 bytes) */

undefined1 cBtDisconnect(undefined4 param_1)

{
  int iVar1;
  char local_b;
  undefined1 local_a;
  byte local_9;
  
  if (((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) && (BtInstance._36160_4_ != 8)) {
    for (local_9 = 0; local_9 < 0x1e; local_9 = local_9 + 1) {
      BtInstance[0xd] = '\0';
      iVar1 = cBtFindDevName(&local_b,param_1,local_9);
      if (iVar1 == 1) {
        iVar1 = cBtDiscDevIndex(local_b);
        if (iVar1 == 0) {
          local_9 = local_b;
        }
        else {
          local_9 = '\x1e';
        }
      }
      else {
        local_9 = '\x1e';
      }
    }
    local_a = 0;
  }
  else {
    BtInstance[0xd] = -0x80;
    local_a = 2;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* BtTxMsgs @ 0001ec18  (744 bytes) */

void BtTxMsgs(void)

{
  int iVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  ssize_t sVar5;
  uint *puVar6;
  byte local_21;
  uint local_10;
  
  for (local_21 = 0; local_21 < 8; local_21 = local_21 + 1) {
    iVar1 = (uint)local_21 * 0xcac;
    iVar4 = (uint)local_21 * 0xcac;
    puVar6 = (uint *)(BtInstance + iVar4 + 0xc40);
    sVar2 = *(short *)(BtInstance + iVar1 + 0x42c);
    sVar3 = *(short *)(BtInstance + iVar1 + 0x42e);
    if ((ushort)(sVar2 - sVar3) != 0) {
      if (*puVar6 == 0xffffffff) {
        *(undefined2 *)(BtInstance + iVar1 + 0x42c) = 0;
        *(undefined2 *)(BtInstance + iVar1 + 0x42e) = 0;
      }
      else {
        *(undefined4 *)(BtInstance + iVar4 + 0xc4c) = 0;
        *(undefined4 *)(BtInstance + iVar4 + 0xc50) = 0;
        for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
          *(undefined4 *)(iVar4 + 0x4dde0 + local_10 * 4) = 0;
        }
        puVar6[(*puVar6 >> 5) + 5] = puVar6[(*puVar6 >> 5) + 5] | 1 << (*puVar6 & 0x1f);
        iVar4 = select(*puVar6 + 1,(fd_set *)0x0,(fd_set *)(BtInstance + iVar4 + 0xc54),
                       (fd_set *)0x0,(timeval *)(BtInstance + iVar4 + 0xc4c));
        if (0 < iVar4) {
          sVar5 = send(*puVar6,(void *)(iVar1 + 0x4d1b8 +
                                       (uint)*(ushort *)(BtInstance + iVar1 + 0x42e)),
                       (uint)(ushort)(sVar2 - sVar3),0);
          if ((0 < (short)sVar5) &&
             (*(short *)(BtInstance + iVar1 + 0x42e) =
                   *(short *)(BtInstance + iVar1 + 0x42e) + (short)sVar5,
             *(short *)(BtInstance + iVar1 + 0x42e) == *(short *)(BtInstance + iVar1 + 0x42c))) {
            *(undefined2 *)(BtInstance + iVar1 + 0x42c) = 0;
            *(undefined2 *)(BtInstance + iVar1 + 0x42e) = 0;
          }
        }
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cBtI2cBufReady @ 0001ef0c  (80 bytes) */

bool cBtI2cBufReady(void)

{
  return BtInstance._1068_2_ == 0;
}



/* ---------------------------------------------------------------- */
/* cBtI2cToBtBuf @ 0001ef68  (140 bytes) */

ushort cBtI2cToBtBuf(void *param_1,ushort param_2)

{
  if (BtInstance._1068_2_ == 0) {
    memcpy(BtInstance + 0x2c,param_1,(uint)param_2);
    BtInstance._1068_2_ = param_2;
  }
  return param_2;
}



/* ---------------------------------------------------------------- */
/* cBtDevWriteBuf @ 0001f000  (284 bytes) */

ushort cBtDevWriteBuf(void *param_1,ushort param_2)

{
  ushort local_e;
  
  local_e = param_2;
  if (BtInstance[0xacb7] == '\x01') {
    if (BtInstance._28050_2_ == 0) {
      memcpy(BtInstance + 0x6992,param_1,(uint)param_2);
      BtInstance._28050_2_ = param_2;
    }
    else {
      local_e = 0;
    }
  }
  else if (BtInstance._1068_2_ == 0) {
    memcpy(BtInstance + 0x2c,param_1,(uint)param_2);
    BtInstance._1068_2_ = param_2;
  }
  else {
    local_e = 0;
  }
  return local_e;
}



/* ---------------------------------------------------------------- */
/* cBtDevWriteBuf1 @ 0001f134  (156 bytes) */

ushort cBtDevWriteBuf1(void *param_1,ushort param_2)

{
  ushort local_e;
  
  if (BtInstance._4312_2_ == 0) {
    memcpy(BtInstance + 0xcd8,param_1,(uint)param_2);
    local_e = param_2;
    BtInstance._4312_2_ = param_2;
  }
  else {
    local_e = 0;
  }
  return local_e;
}



/* ---------------------------------------------------------------- */
/* cBtDevWriteBuf2 @ 0001f1dc  (160 bytes) */

ushort cBtDevWriteBuf2(void *param_1,ushort param_2)

{
  ushort local_e;
  
  if (BtInstance._7556_2_ == 0) {
    memcpy(BtInstance + 0x1984,param_1,(uint)param_2);
    local_e = param_2;
    BtInstance._7556_2_ = param_2;
  }
  else {
    local_e = 0;
  }
  return local_e;
}



/* ---------------------------------------------------------------- */
/* cBtDevWriteBuf3 @ 0001f28c  (160 bytes) */

ushort cBtDevWriteBuf3(void *param_1,ushort param_2)

{
  ushort local_e;
  
  if (BtInstance._10800_2_ == 0) {
    memcpy(BtInstance + 0x2630,param_1,(uint)param_2);
    local_e = param_2;
    BtInstance._10800_2_ = param_2;
  }
  else {
    local_e = 0;
  }
  return local_e;
}



/* ---------------------------------------------------------------- */
/* cBtDevWriteBuf4 @ 0001f33c  (160 bytes) */

ushort cBtDevWriteBuf4(void *param_1,ushort param_2)

{
  ushort local_e;
  
  if (BtInstance._14044_2_ == 0) {
    memcpy(BtInstance + 0x32dc,param_1,(uint)param_2);
    local_e = param_2;
    BtInstance._14044_2_ = param_2;
  }
  else {
    local_e = 0;
  }
  return local_e;
}



/* ---------------------------------------------------------------- */
/* cBtDevWriteBuf5 @ 0001f3ec  (160 bytes) */

ushort cBtDevWriteBuf5(void *param_1,ushort param_2)

{
  ushort local_e;
  
  if (BtInstance._17288_2_ == 0) {
    memcpy(BtInstance + 0x3f88,param_1,(uint)param_2);
    local_e = param_2;
    BtInstance._17288_2_ = param_2;
  }
  else {
    local_e = 0;
  }
  return local_e;
}



/* ---------------------------------------------------------------- */
/* cBtDevWriteBuf6 @ 0001f49c  (160 bytes) */

ushort cBtDevWriteBuf6(void *param_1,ushort param_2)

{
  ushort local_e;
  
  if (BtInstance._20532_2_ == 0) {
    memcpy(BtInstance + 0x4c34,param_1,(uint)param_2);
    local_e = param_2;
    BtInstance._20532_2_ = param_2;
  }
  else {
    local_e = 0;
  }
  return local_e;
}



/* ---------------------------------------------------------------- */
/* cBtDevWriteBuf7 @ 0001f54c  (160 bytes) */

ushort cBtDevWriteBuf7(void *param_1,ushort param_2)

{
  ushort local_e;
  
  if (BtInstance._23776_2_ == 0) {
    memcpy(BtInstance + 0x58e0,param_1,(uint)param_2);
    local_e = param_2;
    BtInstance._23776_2_ = param_2;
  }
  else {
    local_e = 0;
  }
  return local_e;
}



/* ---------------------------------------------------------------- */
/* cBtFindSearchAdr @ 0001f5fc  (204 bytes) */

char cBtFindSearchAdr(undefined4 param_1,byte *param_2)

{
  int iVar1;
  byte local_a;
  char local_9;
  
  local_9 = '\x02';
  local_a = 0;
  while ((local_a < 0x1e && (local_9 == '\x02'))) {
    iVar1 = bacmp(param_1,(uint)local_a * 0x104 + 0x5401a);
    if (iVar1 == 0) {
      *param_2 = local_a;
      local_9 = '\0';
    }
    local_a = local_a + 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* bacmp @ 0001f6d0  (52 bytes) */

int bacmp(void *param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = memcmp(param_1,param_2,6);
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* cBtFindDevAdr @ 0001f704  (276 bytes) */

char cBtFindDevAdr(undefined4 param_1,byte *param_2)

{
  int iVar1;
  byte local_a;
  char local_9;
  
  local_9 = '\x02';
  local_a = 0;
  while ((local_a < 0x1e && (local_9 == '\x02'))) {
    if ((BtInstance[(uint)local_a * 0x10c + 0x8e57] != '\0') &&
       (iVar1 = bacmp(param_1,(uint)local_a * 0x10c + 0x55fd0), iVar1 == 0)) {
      *param_2 = local_a;
      local_9 = '\0';
    }
    local_a = local_a + 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtFindDevConnHandle @ 0001f824  (336 bytes) */

char cBtFindDevConnHandle(byte param_1,byte *param_2)

{
  byte local_a;
  char local_9;
  
  local_9 = '\x02';
  local_a = 0;
  while ((local_a < 0x1e && (local_9 == '\x02'))) {
    if ((BtInstance[(uint)local_a * 0x10c + 0x8e57] != '\0') &&
       (((ushort)param_1 == *(ushort *)(BtInstance + (uint)local_a * 0x10c + 0x8e4a) &&
        (BtInstance[(uint)local_a * 0x10c + 0x8e55] == '\x01')))) {
      *param_2 = local_a;
      local_9 = '\0';
    }
    local_a = local_a + 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtFindDevChNo @ 0001f984  (352 bytes) */

char cBtFindDevChNo(byte param_1,byte *param_2)

{
  byte local_a;
  char local_9;
  
  local_9 = '\x02';
  local_a = 0;
  while ((local_a < 0x1e && (local_9 == '\x02'))) {
    if ((BtInstance[(uint)local_a * 0x10c + 0x8e57] != '\0') &&
       ((param_1 == BtInstance[(uint)local_a * 0x10c + 0x8e56] &&
        (BtInstance[(uint)param_1 * 0xcac + 0xcd4] != '\x01')))) {
      *param_2 = local_a;
      local_9 = '\0';
    }
    local_a = local_a + 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtInsertInDeviceList @ 0001faf0  (688 bytes) */

undefined1 cBtInsertInDeviceList(undefined4 param_1,byte *param_2)

{
  bool bVar1;
  int iVar2;
  byte local_b;
  undefined1 local_9;
  
  local_9 = 0;
  bVar1 = false;
  local_b = 0;
  while ((local_b < 0x1e && (!bVar1))) {
    if ((BtInstance[(uint)local_b * 0x10c + 0x8e57] != '\0') &&
       (iVar2 = bacmp((uint)local_b * 0x10c + 0x55fd0,param_1), iVar2 == 0)) {
      *param_2 = local_b;
      bVar1 = true;
    }
    local_b = local_b + 1;
  }
  if (!bVar1) {
    local_b = 0;
    while ((local_b < 0x1e && (!bVar1))) {
      if (BtInstance[(uint)local_b * 0x10c + 0x8e57] == '\0') {
        BtInstance[0xacb4] = BtInstance[0xacb4] + '\x01';
        BtInstance[(uint)local_b * 0x10c + 0x8d4c] = 0;
        BtInstance[(uint)local_b * 0x10c + 0x8e57] = 1;
        bacpy((uint)local_b * 0x10c + 0x55fd0,param_1);
        *param_2 = local_b;
        bVar1 = true;
      }
      local_b = local_b + 1;
    }
  }
  if (!bVar1) {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtSetDevConnectedStatus @ 0001fdb4  (140 bytes) */

void cBtSetDevConnectedStatus(byte param_1)

{
  BtInstance[(uint)param_1 * 0x10c + 0x8e55] = 1;
  BtInstance[0x8d3d] = BtInstance[0x8d3d] + '\x01';
  return;
}



/* ---------------------------------------------------------------- */
/* cBtCloseDevConnection @ 0001fe50  (208 bytes) */

void cBtCloseDevConnection(byte param_1)

{
  BtInstance[(uint)param_1 * 0x10c + 0x8e55] = 0;
  BtCloseCh(BtInstance[(uint)param_1 * 0x10c + 0x8e56]);
  BtInstance[(uint)param_1 * 0x10c + 0x8e56] = 8;
  return;
}



/* ---------------------------------------------------------------- */
/* cBtSetSearchConnectedStatus @ 0001ff2c  (136 bytes) */

void cBtSetSearchConnectedStatus(byte param_1)

{
  BtInstance[(uint)param_1 * 0x104 + 0x6e97] = 1;
  BtInstance[(uint)param_1 * 0x104 + 0x6e98] = 1;
  return;
}



/* ---------------------------------------------------------------- */
/* cBtClearSearchConnectedStatus @ 0001ffc0  (88 bytes) */

void cBtClearSearchConnectedStatus(byte param_1)

{
  BtInstance[(uint)param_1 * 0x104 + 0x6e97] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cBtInsertDevConnHandle @ 00020024  (100 bytes) */

void cBtInsertDevConnHandle(byte param_1,undefined2 param_2)

{
  *(undefined2 *)(BtInstance + (uint)param_1 * 0x10c + 0x8e4a) = param_2;
  return;
}



/* ---------------------------------------------------------------- */
/* cBtHandleHCI @ 00020094  (7112 bytes) */

undefined2 cBtHandleHCI(void)

{
  byte bVar1;
  int iVar2;
  byte local_147;
  byte local_146;
  byte local_145;
  byte local_144;
  byte local_143;
  undefined1 auStack_142 [6];
  undefined1 local_13c;
  undefined1 uStack_138;
  undefined1 local_137 [2];
  byte local_135;
  undefined1 local_134 [2];
  undefined1 local_132 [4];
  char acStack_12e [15];
  char local_11f;
  undefined1 auStack_34 [6];
  undefined2 local_2e;
  ssize_t local_2c;
  uint local_28;
  byte *local_24;
  undefined1 *local_20;
  int local_1c;
  byte *local_18;
  char local_12;
  byte local_11;
  byte *local_10;
  byte local_c;
  char local_b;
  ushort local_a;
  
  local_2e = 1;
  BtInstance._10_2_ = 0;
  iVar2 = poll((pollfd *)(BtInstance + 4),1,0);
  if ((0 < iVar2) &&
     (local_2c = read(BtInstance._0_4_,&uStack_138,0x104), bVar1 = BtInstance[0x8d38], 0 < local_2c)
     ) {
    local_20 = local_137;
    local_24 = &local_135;
    local_28 = (uint)local_135;
    switch(local_137[0]) {
    case 1:
      BtInstance[0x8d39] = BtInstance[0x8d38];
      BtInstance[0x8d38] = 0;
      if (bVar1 == 0) {
        if (BtInstance[0x8d3c] == '\x01') {
          BtSetup((uint)(byte)BtInstance[0x8d44]);
          BtInstance[0x8d3c] = '\0';
          BtInstance[0xd] = BtInstance[0xd] & 0xf7;
          BtIssueHciVisible(BtInstance[0xacb5],BtInstance[0x8d3b]);
        }
      }
      else if (BtInstance[0x8d3c] == '\x01') {
        BtInstance[0x8d3c] = '\x02';
        BtRequestName();
      }
      else {
        BtSetup((uint)(byte)BtInstance[0x8d44]);
        BtInstance[0x8d3c] = '\0';
        BtInstance[0xd] = BtInstance[0xd] & 0xf7;
        BtIssueHciVisible(BtInstance[0xacb5],BtInstance[0x8d3b]);
      }
      break;
    case 2:
      break;
    case 3:
      if (local_135 == 0) {
        BtInstance[0x8d3b] = 0;
        BtIssueHciVisible(BtInstance[0xacb5],0);
        BtInstance[0xd] = BtInstance[0xd] | 2;
        iVar2 = cBtFindDevAdr(local_24 + 3,&local_143);
        if (iVar2 != 2) {
          cBtInsertDevConnHandle(local_143,*(undefined2 *)(local_24 + 1));
          if (BtInstance._36160_4_ == 1) {
            BtInstance[(uint)local_143 * 0x10c + 0x8e56] = BtInstance[0x8d18];
            iVar2 = cBtFindSearchAdr(local_24 + 3,&local_144);
            if (iVar2 == 0) {
              memcpy(BtInstance + (uint)local_143 * 0x10c + 0x8e4c,
                     BtInstance + (uint)local_144 * 0x104 + 0x6e94,3);
            }
          }
          else {
            BtInstance[(uint)local_143 * 0x10c + 0x8e56] = 0;
            memcpy(BtInstance + (uint)local_143 * 0x10c + 0x8e4c,BtInstance + 0x8d14,3);
          }
        }
        BtInstance._35860_2_ = *(undefined2 *)(local_24 + 1);
      }
      else {
        if ((BtInstance._36160_4_ == 1) && (iVar2 = cBtFindDevAdr(local_132,&local_143), iVar2 == 0)
           ) {
          BtInstance[(uint)local_143 * 0x10c + 0x8e56] = BtInstance[0x8d18];
          cBtCloseDevConnection(local_143);
        }
        BtInstance[0xd] = BtInstance[0xd] & 0xef;
      }
      break;
    case 4:
      if (BtInstance._36160_4_ == 0) {
        bacpy(0x55e9a,local_24);
        memcpy(BtInstance + 0x8d14,local_24 + 6,3);
        BtInstance[0x8c16] = 0;
      }
      break;
    case 5:
      if (local_135 == 0) {
        local_a = (ushort)local_134;
        iVar2 = cBtFindDevConnHandle((ushort)(byte)(char)_local_134,&local_145);
        if (iVar2 == 0) {
          cBtCloseDevConnection(local_145);
          iVar2 = cBtFindSearchAdr((uint)local_145 * 0x10c + 0x55fd0,&local_145);
          if (iVar2 == 0) {
            cBtClearSearchConnectedStatus(local_145);
          }
        }
        else if (BtInstance[0x8d3d] == '\0') {
          BtInstance[0x8d3b] = 2;
          BtIssueHciVisible(BtInstance[0xacb5],2);
          BtInstance[0xd] = BtInstance[0xd] | 2;
        }
        BtInstance[0xd] = BtInstance[0xd] & 0xdf;
      }
      break;
    case 6:
      break;
    case 7:
      local_10 = local_24;
      if (BtInstance._36160_4_ == 3) {
        if (local_135 == 0) {
          strcpy(BtInstance + (uint)BtInstance[0x8d38] * 0x104 + 0x6d96,acStack_12e);
          local_c = 0;
          local_b = '\0';
          while ((local_c < 0x1e && (local_b == '\0'))) {
            if ((BtInstance[(uint)local_c * 0x10c + 0x8e57] != '\0') &&
               (iVar2 = bacmp((uint)local_c * 0x10c + 0x55fd0,local_10 + 1), iVar2 == 0)) {
              strcpy(BtInstance + (uint)local_c * 0x10c + 0x8d4c,(char *)(local_10 + 7));
              local_b = '\x01';
            }
            local_c = local_c + 1;
          }
        }
        else {
          memcpy(BtInstance + (uint)BtInstance[0x8d38] * 0x104 + 0x6d96,&DAT_0003ea44,5);
        }
        if ((int)(uint)BtInstance[0x8d38] < (int)(BtInstance[0x8d39] - 1)) {
          if (BtInstance[0x8d3c] == '\x02') {
            BtInstance[0x8d38] = BtInstance[0x8d38] + 1;
            BtRequestName();
          }
          else {
            BtSetup((uint)(byte)BtInstance[0x8d44]);
            BtInstance[0x8d3c] = '\0';
            BtInstance[0xd] = BtInstance[0xd] & 0xf7;
            BtIssueHciVisible(BtInstance[0xacb5],BtInstance[0x8d3b]);
          }
        }
        else {
          BtSetup((uint)(byte)BtInstance[0x8d44]);
          BtInstance[0x8d3c] = '\0';
          BtInstance[0xd] = BtInstance[0xd] & 0xf7;
          BtIssueHciVisible(BtInstance[0xacb5],BtInstance[0x8d3b]);
        }
        BtInstance[0x8d3a] = BtInstance[0x8d3a] + '\x01';
      }
      else {
        if (local_135 == 0) {
          local_c = 0;
          local_b = '\0';
          while ((local_c < 0x1e && (local_b == '\0'))) {
            if ((BtInstance[(uint)local_c * 0x10c + 0x8e57] != '\0') &&
               (iVar2 = bacmp((uint)local_c * 0x10c + 0x55fd0,local_10 + 1), iVar2 == 0)) {
              strcpy(BtInstance + (uint)local_c * 0x10c + 0x8d4c,(char *)(local_10 + 7));
              local_b = '\x01';
            }
            local_c = local_c + 1;
          }
          iVar2 = bacmp(0x55e9a,local_10 + 1);
          if (iVar2 == 0) {
            strcpy(BtInstance + 0x8c16,(char *)(local_10 + 7));
          }
        }
        local_c = 0;
        local_b = '\0';
        while ((local_c < 0x1e && (local_b == '\0'))) {
          iVar2 = bacmp((uint)local_c * 0x104 + 0x5401a,local_10 + 1);
          if (iVar2 == 0) {
            strcpy(BtInstance + (uint)local_c * 0x104 + 0x6d96,(char *)(local_10 + 7));
            local_b = '\x01';
          }
          local_c = local_c + 1;
        }
        if (NameReqDueToPin == '\x01') {
          BtInstance[0xace8] = 1;
          NameReqDueToPin = '\0';
        }
      }
      break;
    case 8:
      break;
    case 9:
      break;
    case 10:
      break;
    case 0xb:
      break;
    case 0xc:
      break;
    case 0xd:
      break;
    case 0xe:
      if (local_134 == (undefined1  [2])0xc24) {
        BtInstance[0xc] = 0;
      }
      else if ((ushort)local_134 < 0xc25) {
        if (local_134 == (undefined1  [2])0xc12) {
          BtInstance[0xc] = 0;
        }
        else if ((ushort)local_134 < 0xc13) {
          if (local_134 == (undefined1  [2])0xc01) {
            BtInstance[0xc] = 0;
          }
          else if (local_134 == (undefined1  [2])0xc03) {
            BtInstance[0xc] = 0;
          }
          else if (local_134 == (undefined1  [2])0x402) {
            BtSetup((uint)(byte)BtInstance[0x8d44]);
            BtInstance[0x8d3c] = '\0';
            BtInstance[0xd] = BtInstance[0xd] & 0xf7;
            BtIssueHciVisible(BtInstance[0xacb5],BtInstance[0x8d3b]);
          }
        }
        else if (local_134 == (undefined1  [2])0xc1a) {
          BtInstance[0xc] = 0;
          BtInstance[0xd] = BtInstance[0xd] & 0xfd;
        }
        else if (local_134 == (undefined1  [2])0xc20) {
          BtInstance[0xc] = 0;
        }
        else if (local_134 == (undefined1  [2])0xc13) {
          BtInstance[0xc] = 0;
          BtInstance[0xd] = BtInstance[0xd] & 0xfb;
        }
      }
      else if (local_134 == (undefined1  [2])0xc6d) {
        BtInstance[0xc] = 0;
      }
      else if ((ushort)local_134 < 0xc6e) {
        if (local_134 == (undefined1  [2])0xc52) {
          BtInstance[0xc] = 0;
        }
        else if (local_134 == (undefined1  [2])0xc55) {
          BtInstance[0xc] = 0;
        }
        else if (local_134 == (undefined1  [2])0xc51) {
          BtInstance[0xc] = 0;
        }
      }
      else if (local_134 == (undefined1  [2])0x5801) {
        BtInstance[0xc] = 0;
      }
      else if (local_134 == (undefined1  [2])0xff26) {
        BtInstance[0xc] = 0;
      }
      else if (local_134 == (undefined1  [2])0x1009) {
        BtInstance[0xc] = 0;
      }
      break;
    case 0xf:
      if (((stack0xfffffecd == 0x419) && (local_135 != 0)) && (BtInstance._36160_4_ == 3)) {
        BtSetup((uint)(byte)BtInstance[0x8d44]);
        BtInstance[0x8d3c] = '\0';
        BtInstance[0xd] = BtInstance[0xd] & 0xf7;
        BtIssueHciVisible(BtInstance[0xacb5],BtInstance[0x8d3b]);
      }
      break;
    case 0x10:
      break;
    case 0x11:
      break;
    case 0x12:
      break;
    case 0x13:
      break;
    case 0x14:
      break;
    case 0x15:
      break;
    case 0x16:
      memset(auStack_142,0,10);
      bacpy(auStack_142,local_24);
      local_13c = 2;
      hci_send_cmd(BtInstance._0_4_,1,0x19,10,auStack_142);
      NameReqDueToPin = '\x01';
      iVar2 = bacmp(0x55ea5,local_24);
      if (iVar2 == 0) {
        BtInstance[0x8d2a] = 1;
        memcpy(auStack_34,&C_100_10768,6);
        bacpy(0x55ea5,auStack_34);
      }
      break;
    case 0x17:
      break;
    case 0x18:
      if (((local_11f == '\0') || (local_11f == '\x05')) &&
         (iVar2 = cBtInsertInDeviceList(local_24,&local_146), iVar2 == 0)) {
        if (BtInstance._36160_4_ == 1) {
          BtInstance[(uint)local_146 * 0x10c + 0x8e56] = BtInstance[0x8d18];
          iVar2 = cBtFindSearchAdr(local_24,&local_147);
          if (iVar2 == 0) {
            memcpy(BtInstance + (uint)local_146 * 0x10c + 0x8e4c,
                   BtInstance + (uint)local_147 * 0x104 + 0x6e94,3);
            strcpy(BtInstance + (uint)local_146 * 0x10c + 0x8d4c,
                   BtInstance + (uint)local_147 * 0x104 + 0x6d96);
          }
        }
        else {
          BtInstance[(uint)local_146 * 0x10c + 0x8e56] = 0;
          memcpy(BtInstance + (uint)local_146 * 0x10c + 0x8e4c,BtInstance + 0x8d14,3);
          strcpy(BtInstance + (uint)local_146 * 0x10c + 0x8d4c,BtInstance + 0x8c16);
        }
        *(undefined2 *)(BtInstance + (uint)local_146 * 0x10c + 0x8e4a) = BtInstance._35860_2_;
      }
      break;
    case 0x19:
      break;
    case 0x1a:
      break;
    case 0x1b:
      break;
    case 0x1c:
      break;
    case 0x1d:
      break;
    case 0x1e:
      break;
    case 0x1f:
      break;
    case 0x20:
      break;
    case 0x21:
      break;
    case 0x22:
      for (local_1c = 0; local_1c < (int)local_28; local_1c = local_1c + 1) {
        local_18 = local_24 + local_1c * 0xe + 1;
        bacpy((uint)BtInstance[0x8d38] * 0x104 + 0x5401a,local_18);
        memcpy(BtInstance + (uint)BtInstance[0x8d38] * 0x104 + 0x6e94,local_18 + 8,3);
        local_12 = '\0';
        local_11 = 0;
        while ((local_11 < 0x1e && (local_12 == '\0'))) {
          if ((BtInstance[(uint)local_11 * 0x10c + 0x8e57] != '\0') &&
             (iVar2 = bacmp((uint)local_11 * 0x10c + 0x55fd0,local_18), iVar2 == 0)) {
            BtInstance[(uint)BtInstance[0x8d38] * 0x104 + 0x6e98] = 1;
            BtInstance[(uint)BtInstance[0x8d38] * 0x104 + 0x6e97] =
                 BtInstance[(uint)local_11 * 0x10c + 0x8e55];
            memcpy(BtInstance + (uint)local_11 * 0x10c + 0x8e4c,local_18 + 8,3);
            local_12 = '\x01';
          }
          local_11 = local_11 + 1;
        }
        if (local_12 == '\0') {
          BtInstance[(uint)BtInstance[0x8d38] * 0x104 + 0x6e98] = 0;
          BtInstance[(uint)BtInstance[0x8d38] * 0x104 + 0x6e97] = 0;
        }
        BtInstance[0x8d38] = BtInstance[0x8d38] + 1;
      }
    }
  }
  return local_2e;
}



/* ---------------------------------------------------------------- */
/* cBtGetHciBusyFlag @ 00021d00  (140 bytes) */

undefined1 cBtGetHciBusyFlag(void)

{
  undefined1 local_9;
  
  if (BtInstance[0xd] == '\0') {
    local_9 = 0;
  }
  else if (BtInstance[0xd] < '\0') {
    local_9 = 2;
  }
  else {
    local_9 = 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtGetBtType @ 00021d94  (152 bytes) */

undefined1 cBtGetBtType(char *param_1)

{
  undefined1 local_9;
  
  local_9 = 6;
  if ((param_1[1] == '\b') && (*param_1 == '\x04')) {
    local_9 = 5;
  }
  else if (param_1[1] == '\x01') {
    local_9 = 3;
  }
  else if (param_1[1] == '\x02') {
    local_9 = 4;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtGetNoOfConnListEntries @ 00021e2c  (48 bytes) */

undefined1 cBtGetNoOfConnListEntries(void)

{
  return BtInstance[0x8d3d];
}



/* ---------------------------------------------------------------- */
/* cBtGetConnListEntry @ 00021e68  (392 bytes) */

undefined1 cBtGetConnListEntry(char param_1,char *param_2,char param_3,undefined1 *param_4)

{
  undefined1 uVar1;
  char local_b;
  byte local_a;
  
  local_b = '\0';
  for (local_a = 0; local_a < 0x1e; local_a = local_a + 1) {
    if (BtInstance[(uint)local_a * 0x10c + 0x8e55] == '\x01') {
      if (local_b == param_1) {
        snprintf(param_2,(int)param_3,"%s",(uint)local_a * 0x10c + 0x55ed8);
        uVar1 = cBtGetBtType((uint)local_a * 0x10c + 0x55fd8);
        *param_4 = uVar1;
        local_a = 0x1e;
      }
      else {
        local_b = local_b + '\x01';
      }
    }
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* cBtGetNoOfDevListEntries @ 00022000  (48 bytes) */

undefined1 cBtGetNoOfDevListEntries(void)

{
  return BtInstance[0xacb4];
}



/* ---------------------------------------------------------------- */
/* cBtGetDevListEntry @ 0002203c  (276 bytes) */

undefined4
cBtGetDevListEntry(byte param_1,undefined1 *param_2,undefined1 *param_3,char *param_4,char param_5)

{
  undefined1 uVar1;
  
  snprintf(param_4,(int)param_5,"%s",(uint)param_1 * 0x10c + 0x55ed8);
  *param_2 = BtInstance[(uint)param_1 * 0x10c + 0x8e55];
  uVar1 = cBtGetBtType((uint)param_1 * 0x10c + 0x55fd8);
  *param_3 = uVar1;
  return 1;
}



/* ---------------------------------------------------------------- */
/* cBtGetNoOfSearchListEntries @ 00022160  (48 bytes) */

undefined1 cBtGetNoOfSearchListEntries(void)

{
  return BtInstance[0x8d3a];
}



/* ---------------------------------------------------------------- */
/* cBtGetSearchListEntry @ 0002219c  (304 bytes) */

undefined4
cBtGetSearchListEntry
          (byte param_1,undefined1 *param_2,undefined1 *param_3,undefined1 *param_4,char *param_5,
          char param_6)

{
  undefined1 uVar1;
  
  snprintf(param_5,(int)param_6,"%s",(uint)param_1 * 0x104 + 0x53f22);
  *param_2 = BtInstance[(uint)param_1 * 0x104 + 0x6e97];
  *param_4 = BtInstance[(uint)param_1 * 0x104 + 0x6e98];
  uVar1 = cBtGetBtType((uint)param_1 * 0x104 + 0x54020);
  *param_3 = uVar1;
  return 1;
}



/* ---------------------------------------------------------------- */
/* cBtDeleteFavourItem @ 000222dc  (1352 bytes) */

undefined1 cBtDeleteFavourItem(undefined4 param_1)

{
  int iVar1;
  undefined1 auStack_1f [20];
  byte local_b;
  undefined1 local_a;
  byte local_9;
  
  local_a = 2;
  if (((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) && (BtInstance._36160_4_ != 8)) {
    iVar1 = cBtFindDevName(&local_b,param_1,0);
    if (iVar1 == 1) {
      if (BtInstance[(uint)local_b * 0x10c + 0x8e57] == '\0') {
        BtInstance[0xd] = -0x80;
      }
      else {
        if (BtInstance[(uint)local_b * 0x10c + 0x8e55] == '\x01') {
          BtInstance[(uint)local_b * 0x10c + 0x8e55] = 0;
          BtCloseCh(BtInstance[(uint)local_b * 0x10c + 0x8e56]);
        }
        ba2str((uint)local_b * 0x10c + 0x55fd0,auStack_1f);
        RemoveDevice(conn,auStack_1f);
        for (local_9 = local_b; local_9 < BtInstance[0xacb4]; local_9 = local_9 + 1) {
          memcpy(BtInstance + (uint)local_9 * 0x10c + 0x8d4c,
                 BtInstance + (local_9 + 1) * 0x10c + 0x8d4c,0x10c);
        }
        if (BtInstance[0xacb4] != 0) {
          BtInstance[0xacb4] = BtInstance[0xacb4] - 1;
        }
        BtInstance[(uint)local_9 * 0x10c + 0x8e57] = 0;
        BtInstance[(uint)local_9 * 0x10c + 0x8d4c] = 0;
        BtInstance[(uint)local_9 * 0x10c + 0x8e55] = 0;
        BtInstance[0xd] = '\0';
      }
      local_a = 0;
    }
    iVar1 = cBtFindSearchName(&local_b,param_1);
    if (iVar1 == 1) {
      for (local_9 = local_b; local_9 < BtInstance[0x8d3a]; local_9 = local_9 + 1) {
        memcpy(BtInstance + (uint)local_9 * 0x104 + 0x6d96,
               BtInstance + (local_9 + 1) * 0x104 + 0x6d96,0x104);
      }
      if (BtInstance[0x8d3a] != 0) {
        BtInstance[0x8d3a] = BtInstance[0x8d3a] - 1;
      }
      BtClearSearchListEntry(local_9);
      local_a = 0;
    }
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cBtGetStatus @ 00022844  (176 bytes) */

byte cBtGetStatus(void)

{
  byte local_9;
  
  local_9 = 0;
  if (BtInstance[0xacb6] != '\0') {
    local_9 = 1;
    if (BtInstance[0xacb5] != '\0') {
      local_9 = 3;
    }
    if (BtInstance[0x8d3d] != '\0') {
      local_9 = local_9 | 4;
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtGetId @ 00022908  (72 bytes) */

void cBtGetId(char *param_1,byte param_2)

{
  strncpy(param_1,BtInstance + 0x8d2b,(uint)param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* cBtSetName @ 0002295c  (380 bytes) */

undefined1 cBtSetName(undefined4 param_1,byte param_2)

{
  char acStack_101 [248];
  undefined1 local_9;
  
  local_9 = 0;
  if (BtInstance._36160_4_ == 8) {
    BtInstance[0xd] = '\0';
    snprintf(BtInstance + 0xaceb,(uint)param_2,"%s",param_1);
  }
  else if ((BtInstance[0xd] == '\0') || (BtInstance[0xd] == -0x80)) {
    snprintf(BtInstance + 0xaceb,(uint)param_2,"%s",param_1);
    snprintf(acStack_101,(uint)param_2,"%s",param_1);
    hci_send_cmd(BtInstance._0_4_,3,0x13,0xf8,acStack_101);
    BtInstance[0xd] = '\x04';
  }
  else {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtGetChNo @ 00022aec  (348 bytes) */

byte cBtGetChNo(undefined4 param_1,undefined1 *param_2)

{
  int iVar1;
  byte local_b;
  byte local_a;
  byte local_9;
  
  local_a = 0;
  *param_2 = 0;
  for (local_9 = 0; local_9 < 0x1e; local_9 = local_9 + 1) {
    iVar1 = cBtFindDevName(&local_b,param_1,local_9);
    if (iVar1 == 0) {
      local_9 = 0x1e;
    }
    else {
      if (BtInstance[(uint)local_b * 0x10c + 0x8e55] == '\x01') {
        param_2[local_a] = BtInstance[(uint)local_b * 0x10c + 0x8e56];
        local_a = local_a + 1;
        param_2[local_a] = 0;
      }
      local_9 = local_b;
    }
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* get_adapter_path @ 00022c54  (684 bytes) */

char * get_adapter_path(undefined4 param_1,char *param_2)

{
  int iVar1;
  char *local_34;
  char *local_30;
  undefined4 local_2c;
  char *local_28;
  undefined1 auStack_24 [4];
  undefined4 local_20;
  int local_14;
  int local_10;
  char *local_c;
  
  local_30 = param_2;
  local_2c = param_1;
  if (param_2 == (char *)0x0) {
    local_34 = (char *)get_default_adapter_path(param_1);
  }
  else {
    local_14 = dbus_message_new_method_call
                         ("org.bluez",&DAT_0003ea4c,"org.bluez.Manager","FindAdapter");
    if (local_14 == 0) {
      fwrite("Can\'t allocate new method call\n",1,0x1f,stderr);
      local_34 = (char *)0x0;
    }
    else {
      dbus_message_append_args(local_14,0x73,&local_30,0);
      dbus_error_init(auStack_24);
      local_10 = dbus_connection_send_with_reply_and_block(local_2c,local_14,0xffffffff,auStack_24);
      dbus_message_unref(local_14);
      if (local_10 == 0) {
        fprintf(stderr,"Can\'t find adapter %s\n",local_30);
        iVar1 = dbus_error_is_set(auStack_24);
        if (iVar1 != 0) {
          fprintf(stderr,"%s\n",local_20);
          dbus_error_free(auStack_24);
        }
        local_34 = (char *)0x0;
      }
      else {
        iVar1 = dbus_message_get_args(local_10,auStack_24,0x6f,&local_28,0);
        if (iVar1 == 0) {
          fwrite("Can\'t get reply arguments\n",1,0x1a,stderr);
          iVar1 = dbus_error_is_set(auStack_24);
          if (iVar1 != 0) {
            fprintf(stderr,"%s\n",local_20);
            dbus_error_free(auStack_24);
          }
          local_34 = (char *)0x0;
        }
        else {
          local_c = strdup(local_28);
          dbus_message_unref(local_10);
          dbus_connection_flush(local_2c);
          local_34 = local_c;
        }
      }
    }
  }
  return local_34;
}



/* ---------------------------------------------------------------- */
/* request_confirmation_message @ 00022f28  (420 bytes) */

undefined4 request_confirmation_message(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_20;
  undefined1 auStack_c [4];
  
  conn = param_1;
  iVar1 = dbus_message_get_args(param_2,0,0x6f,auStack_c,0x75,0x55d9c,0);
  if (iVar1 == 0) {
    fwrite("Invalid arguments for RequestPasskey method",1,0x2b,stderr);
    local_20 = 1;
  }
  else {
    RejectReply = dbus_message_new_error(param_2,"org.bluez.Error.Rejected",&DAT_0003eaf0);
    reply = dbus_message_new_method_return(param_2);
    if (reply == 0) {
      fwrite("Can\'t create reply message\n",1,0x1b,stderr);
      local_20 = 2;
    }
    else {
      BtInstance[0xace8] = 2;
      local_20 = 0;
    }
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* agent_message @ 000230fc  (436 bytes) */

undefined4 agent_message(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 local_18;
  
  iVar1 = dbus_message_is_method_call(param_2,"org.bluez.Agent","RequestPinCode");
  if (iVar1 == 0) {
    dbus_message_is_method_call(param_2,"org.bluez.Agent","RequestPasskey");
    iVar1 = dbus_message_is_method_call(param_2,"org.bluez.Agent","RequestConfirmation");
    if (iVar1 == 0) {
      dbus_message_is_method_call(param_2,"org.bluez.Agent","Authorize");
      dbus_message_is_method_call(param_2,"org.bluez.Agent","Cancel");
      dbus_message_is_method_call(param_2,"org.bluez.Agent","Release");
      local_18 = 1;
    }
    else {
      BtInstance[0xacea] = 1;
      local_18 = request_confirmation_message(param_1,param_2,param_3);
    }
  }
  else {
    BtInstance[0xacea] = 0;
    local_18 = request_pincode_message(param_1,param_2,param_3);
  }
  return local_18;
}



/* ---------------------------------------------------------------- */
/* register_agent @ 000232d8  (360 bytes) */

undefined4
register_agent(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined1 auStack_24 [4];
  undefined4 local_20;
  int local_14;
  int local_10;
  undefined4 local_c;
  
  local_c = 0;
  local_38 = param_4;
  local_34 = param_3;
  local_30 = param_2;
  local_2c = param_1;
  local_14 = dbus_message_new_method_call("org.bluez",param_2,"org.bluez.Adapter","RegisterAgent");
  if (local_14 == 0) {
    local_c = 0xffffffff;
  }
  else {
    dbus_message_append_args(local_14,0x6f,&local_34,0x73,&local_38,0);
    dbus_error_init(auStack_24);
    local_10 = dbus_connection_send_with_reply_and_block(local_2c,local_14,0xffffffff,auStack_24);
    dbus_message_unref(local_14);
    if (local_10 == 0) {
      iVar1 = dbus_error_is_set(auStack_24);
      if (iVar1 != 0) {
        fprintf(stderr,"%s\n",local_20);
        dbus_error_free(auStack_24);
      }
      local_c = 0xffffffff;
    }
    else {
      dbus_message_unref(local_10);
      dbus_connection_flush(local_2c);
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* agent_filter @ 00023458  (392 bytes) */

undefined4 agent_filter(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  char *local_14;
  undefined1 auStack_10 [4];
  char *local_c;
  
  iVar1 = dbus_message_is_signal(param_2,"org.freedesktop.DBus","NameOwnerChanged");
  if (iVar1 != 0) {
    iVar1 = dbus_message_get_args(param_2,0,0x73,&local_c,0x73,auStack_10,0x73,&local_14,0);
    if (iVar1 == 0) {
      fwrite("Invalid arguments for NameOwnerChanged signal",1,0x2d,stderr);
    }
    else {
      iVar1 = strcmp(local_c,"org.bluez");
      if ((iVar1 == 0) && (*local_14 == '\0')) {
        fwrite("Agent has been terminated\n",1,0x1a,stderr);
        __io_terminated = 1;
      }
    }
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* request_pincode_message @ 00023600  (424 bytes) */

undefined4 request_pincode_message(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_14;
  undefined1 auStack_10 [4];
  undefined4 local_c;
  
  iVar1 = dbus_message_get_args(param_2,0,0x6f,auStack_10,0);
  if (iVar1 == 0) {
    local_c = 1;
  }
  else {
    reply = dbus_message_new_method_return(param_2);
    RejectReply = dbus_message_new_error(param_2,"org.bluez.Error.Rejected",&DAT_0003eaf0);
    if (reply == 0) {
      local_c = 2;
    }
    else if (BtInstance[0x8d2a] == '\x01') {
      local_14 = 0x55eac;
      dbus_message_append_args(reply,0x73,&local_14,0);
      dbus_connection_send(param_1,reply,0);
      dbus_connection_flush(param_1);
      dbus_message_unref(reply);
      BtInstance[0x8d2a] = '\0';
    }
    else {
      local_c = 0;
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* get_default_adapter_path @ 000237c8  (628 bytes) */

char * get_default_adapter_path(undefined4 param_1)

{
  int iVar1;
  char *local_30;
  char *local_28;
  undefined1 auStack_24 [4];
  undefined4 local_20;
  int local_14;
  int local_10;
  char *local_c;
  
  local_14 = dbus_message_new_method_call
                       ("org.bluez",&DAT_0003ea4c,"org.bluez.Manager","DefaultAdapter");
  if (local_14 == 0) {
    fwrite("Can\'t allocate new method call\n",1,0x1f,stderr);
    local_30 = (char *)0x0;
  }
  else {
    dbus_error_init(auStack_24);
    local_10 = dbus_connection_send_with_reply_and_block(param_1,local_14,0xffffffff,auStack_24);
    dbus_message_unref(local_14);
    if (local_10 == 0) {
      fwrite("Can\'t get default adapter\n",1,0x1a,stderr);
      iVar1 = dbus_error_is_set(auStack_24);
      if (iVar1 != 0) {
        fprintf(stderr,"%s\n",local_20);
        dbus_error_free(auStack_24);
      }
      local_30 = (char *)0x0;
    }
    else {
      iVar1 = dbus_message_get_args(local_10,auStack_24,0x6f,&local_28,0);
      if (iVar1 == 0) {
        fwrite("Can\'t get reply arguments\n",1,0x1a,stderr);
        iVar1 = dbus_error_is_set(auStack_24);
        if (iVar1 != 0) {
          fprintf(stderr,"%s\n",local_20);
          dbus_error_free(auStack_24);
        }
        local_30 = (char *)0x0;
      }
      else {
        local_c = strdup(local_28);
        dbus_message_unref(local_10);
        dbus_connection_flush(param_1);
        local_30 = local_c;
      }
    }
  }
  return local_30;
}



/* ---------------------------------------------------------------- */
/* RemoveDevice @ 00023a64  (736 bytes) */

undefined4 RemoveDevice(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_38;
  undefined4 local_34;
  char *local_2c;
  char *local_28;
  undefined1 auStack_24 [16];
  int local_14;
  int local_10;
  undefined4 local_c;
  
  local_c = 0;
  local_38 = param_2;
  local_34 = param_1;
  local_14 = dbus_message_new_method_call("org.bluez",adapter_path,"org.bluez.Adapter","FindDevice")
  ;
  if (local_14 == 0) {
    fwrite("Can\'t allocate new method call\n",1,0x1f,stderr);
    local_c = 0xffffffff;
  }
  else {
    dbus_message_append_args(local_14,0x73,&local_38,0);
    dbus_error_init(auStack_24);
    local_10 = dbus_connection_send_with_reply_and_block(local_34,local_14,0xffffffff,auStack_24);
    dbus_message_unref(local_14);
    if (local_10 == 0) {
      iVar1 = dbus_error_is_set(auStack_24);
      if (iVar1 != 0) {
        dbus_error_free(auStack_24);
      }
      local_c = 0xffffffff;
    }
    else {
      iVar1 = dbus_message_get_args(local_10,auStack_24,0x6f,&local_2c,0);
      if (iVar1 == 0) {
        iVar1 = dbus_error_is_set(auStack_24);
        if (iVar1 != 0) {
          dbus_error_free(auStack_24);
        }
        local_c = 0xffffffff;
      }
      else {
        dbus_connection_flush(local_34);
        local_28 = strdup(local_2c);
        dbus_message_unref(local_10);
        local_14 = dbus_message_new_method_call
                             ("org.bluez",adapter_path,"org.bluez.Adapter","RemoveDevice");
        if (local_14 == 0) {
          local_c = 0xffffffff;
        }
        else {
          dbus_message_append_args(local_14,0x6f,&local_28,0);
          dbus_error_init(auStack_24);
          local_10 = dbus_connection_send_with_reply_and_block
                               (local_34,local_14,0xffffffff,auStack_24);
          dbus_message_unref(local_14);
          if (local_10 == 0) {
            iVar1 = dbus_error_is_set(auStack_24);
            if (iVar1 != 0) {
              dbus_error_free(auStack_24);
            }
            local_c = 0xffffffff;
          }
          else {
            dbus_message_unref(local_10);
            dbus_connection_flush(local_34);
          }
        }
        free(local_28);
      }
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* sig_term @ 00023d64  (52 bytes) */

void sig_term(void)

{
  __io_canceled = 1;
  return;
}



/* ---------------------------------------------------------------- */
/* unregister_agent @ 00023da0  (360 bytes) */

undefined4 unregister_agent(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 auStack_20 [4];
  undefined4 local_1c;
  int local_10;
  int local_c;
  
  local_2c = param_3;
  local_28 = param_2;
  local_24 = param_1;
  local_10 = dbus_message_new_method_call("org.bluez",param_2,"org.bluez.Adapter","UnregisterAgent")
  ;
  if (local_10 == 0) {
    local_30 = 0xffffffff;
  }
  else {
    dbus_message_append_args(local_10,0x6f,&local_2c,0);
    dbus_error_init(auStack_20);
    local_c = dbus_connection_send_with_reply_and_block(local_24,local_10,0xffffffff,auStack_20);
    dbus_message_unref(local_10);
    if (local_c == 0) {
      iVar1 = dbus_error_is_set(auStack_20);
      if (iVar1 != 0) {
        fprintf(stderr,"%s\n",local_1c);
        dbus_error_free(auStack_20);
      }
      local_30 = 0xffffffff;
    }
    else {
      dbus_message_unref(local_c);
      dbus_connection_flush(local_24);
      dbus_connection_unregister_object_path(local_24,local_2c);
      local_30 = 0;
    }
  }
  return local_30;
}



/* ---------------------------------------------------------------- */
/* cBtGetEvent @ 00023f20  (80 bytes) */

undefined1 cBtGetEvent(void)

{
  undefined1 uVar1;
  
  uVar1 = BtInstance[0xace8];
  BtInstance[0xace8] = 0;
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cBtGetIncoming @ 00023f7c  (120 bytes) */

void cBtGetIncoming(char *param_1,undefined1 *param_2,byte param_3)

{
  undefined1 uVar1;
  
  snprintf(param_1,(uint)param_3,"%s",0x55da2);
  uVar1 = cBtGetBtType(0x55ea0);
  *param_2 = uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* cBtSetPin @ 00024008  (420 bytes) */

undefined1 cBtSetPin(char *param_1)

{
  char *local_14 [2];
  undefined1 local_9;
  
  local_9 = 0;
  if ((((BtInstance[0xd] == '\x10') || (BtInstance[0xd] == '\0')) || (BtInstance[0xd] == -0x80)) &&
     (BtInstance._36160_4_ != 8)) {
    local_14[0] = param_1;
    if (*param_1 == '\0') {
      dbus_connection_send(conn,RejectReply,0);
      dbus_connection_flush(conn);
      dbus_message_unref(RejectReply);
    }
    else {
      dbus_message_append_args(reply,0x73,local_14,0);
      dbus_connection_send(conn,reply,0);
      dbus_connection_flush(conn);
      dbus_message_unref(reply);
    }
  }
  else {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtSetPasskey @ 000241c4  (384 bytes) */

undefined1 cBtSetPasskey(char param_1)

{
  undefined1 local_9;
  
  local_9 = 0;
  if ((((BtInstance[0xd] == '\x10') || (BtInstance[0xd] == '\0')) || (BtInstance[0xd] == -0x80)) &&
     (BtInstance._36160_4_ != 8)) {
    if (param_1 == '\0') {
      dbus_connection_send(conn,RejectReply,0);
      dbus_connection_flush(conn);
      dbus_message_unref(RejectReply);
    }
    else {
      dbus_connection_send(conn,reply,0);
      dbus_connection_flush(conn);
      dbus_message_unref(reply);
    }
  }
  else {
    local_9 = 2;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cBtSetTrustedDev @ 0002435c  (128 bytes) */

void cBtSetTrustedDev(undefined4 param_1,undefined4 param_2,undefined1 param_3)

{
  BtInstance[0x8d1f] = param_3;
  snprintf(BtInstance + 0x8d20,7,"%s",param_2);
  cBtStrNoColonToBa(param_1,0x55ea5);
  return;
}



/* ---------------------------------------------------------------- */
/* cBtStrNoColonToBa @ 000243f4  (220 bytes) */

void cBtStrNoColonToBa(char *param_1,undefined1 *param_2)

{
  undefined1 local_20 [4];
  undefined1 local_1c [4];
  undefined1 local_18 [4];
  undefined1 local_14 [4];
  undefined1 local_10 [4];
  undefined1 local_c [4];
  
  sscanf(param_1,"%2X%2X%2X%2X%2X%2X",(uint *)local_c,(uint *)local_10,(uint *)local_14,
         (uint *)local_18,(uint *)local_1c,(uint *)local_20);
  param_2[5] = local_c[0];
  param_2[4] = local_10[0];
  param_2[3] = local_14[0];
  param_2[2] = local_18[0];
  param_2[1] = local_1c[0];
  *param_2 = local_20[0];
  return;
}



/* ---------------------------------------------------------------- */
/* cBtSetBundleId @ 000244d8  (136 bytes) */

bool cBtSetBundleId(char *param_1)

{
  size_t sVar1;
  
  sVar1 = strlen(param_1);
  if (sVar1 < 0x23) {
    snprintf(BtInstance + 0xacb8,0x23,"%s",param_1);
  }
  return sVar1 < 0x23;
}



/* ---------------------------------------------------------------- */
/* cBtSetBundleSeedId @ 00024570  (136 bytes) */

bool cBtSetBundleSeedId(char *param_1)

{
  size_t sVar1;
  
  sVar1 = strlen(param_1);
  if (sVar1 < 0xb) {
    snprintf(BtInstance + 0xacdb,0xb,"%s",param_1);
  }
  return sVar1 < 0xb;
}



/* ---------------------------------------------------------------- */
/* cComInit @ 00024608  (1884 bytes) */

undefined4 cComInit(void)

{
  FILE *__stream;
  undefined4 local_14;
  ushort local_10;
  byte local_d;
  
  local_14 = 2;
  ComInstance[0x81d] = 0;
  ComInstance._45164_4_ = open("/dev/lms_usbdev",2,0x1b6);
  if (-1 < (int)ComInstance._45164_4_) {
    memset(ComInstance + 0x2c78,0,0x400);
    local_14 = 0;
  }
  for (local_10 = 0; local_10 < 0x40; local_10 = local_10 + 1) {
    *(undefined2 *)(ComInstance + (uint)local_10 * 0x90 + 0x904) = 0;
    ComInstance[(uint)local_10 * 0x90 + 0x878] = 0;
    *(undefined4 *)(ComInstance + (uint)local_10 * 0x90 + 0x8f8) = 0xffffffff;
  }
  for (local_d = 0; local_d < 0xb; local_d = local_d + 1) {
    *(undefined4 *)(ComInstance + (uint)local_d * 0x498 + 0x3084) = 0x400;
    ComInstance[(uint)local_d * 0x498 + 0x3090] = 0;
    *(undefined4 *)(ComInstance + (uint)local_d * 0x414 + 0x6308) = 0x400;
    ComInstance[(uint)local_d * 0x414 + 0x6311] = 6;
  }
  ComInstance._2080_4_ = cComReadBuffer;
  ComInstance._2084_4_ = 0;
  ComInstance._2088_4_ = cBtReadCh0;
  ComInstance._2092_4_ = cBtReadCh1;
  ComInstance._2096_4_ = cBtReadCh2;
  ComInstance._2100_4_ = cBtReadCh3;
  ComInstance._2104_4_ = cBtReadCh4;
  ComInstance._2108_4_ = cBtReadCh5;
  ComInstance._2112_4_ = cBtReadCh6;
  ComInstance._2116_4_ = cBtReadCh7;
  ComInstance._2120_4_ = cWiFiReadTcp;
  ComInstance._2124_4_ = cComWriteBuffer;
  ComInstance._2128_4_ = 0;
  ComInstance._2132_4_ = cBtDevWriteBuf;
  ComInstance._2136_4_ = cBtDevWriteBuf1;
  ComInstance._2140_4_ = cBtDevWriteBuf2;
  ComInstance._2144_4_ = cBtDevWriteBuf3;
  ComInstance._2148_4_ = cBtDevWriteBuf4;
  ComInstance._2152_4_ = cBtDevWriteBuf5;
  ComInstance._2156_4_ = cBtDevWriteBuf6;
  ComInstance._2160_4_ = cBtDevWriteBuf7;
  ComInstance._2164_4_ = cWiFiWriteTcp;
  for (local_d = 0; local_d < 0x1e; local_d = local_d + 1) {
    ComInstance[(uint)local_d * 0x138 + 0x8c0e] = 2;
    *(undefined2 *)(ComInstance + (uint)local_d * 0x138 + 0x8c12) = 0;
    *(undefined2 *)(ComInstance + (uint)local_d * 0x138 + 0x8c14) = 0;
    *(undefined2 *)(ComInstance + (uint)local_d * 0x138 + 0x8c16) = 0;
    ComInstance[(uint)local_d * 0x138 + 0x8bdc] = 0;
  }
  ComInstance[0xb071] = 0;
  ComInstance[0xb074] = 0;
  __stream = fopen("./settings/BrickName","r");
  if (__stream != (FILE *)0x0) {
    fgets(ComInstance + 0xb074,0x78,__stream);
    fclose(__stream);
  }
  UsbConUpdate = 0;
  cComUsbDeviceConnected = 0;
  cComSetMusbHdrcMode();
  BtInit(0x62f84);
  cDaisyInit();
  cWiFiInit();
  ComInstance[0xb070] = 1;
  ComInstance[0xb073] = 0;
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cComOpen @ 00024e10  (48 bytes) */

undefined4 cComOpen(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cComClose @ 00024e40  (404 bytes) */

undefined4 cComClose(void)

{
  byte local_9;
  
  for (local_9 = 0; local_9 < 0x1e; local_9 = local_9 + 1) {
    ComInstance[(uint)local_9 * 0x138 + 0x8c0e] = 2;
    *(undefined2 *)(ComInstance + (uint)local_9 * 0x138 + 0x8c12) = 0;
    *(undefined2 *)(ComInstance + (uint)local_9 * 0x138 + 0x8c14) = 0;
    *(undefined2 *)(ComInstance + (uint)local_9 * 0x138 + 0x8c16) = 0;
    ComInstance[(uint)local_9 * 0x138 + 0x8bdc] = 0;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cComExit @ 00024fe8  (84 bytes) */

undefined4 cComExit(void)

{
  close(ComInstance._45164_4_);
  cWiFiExit();
  BtExit();
  return 0;
}



/* ---------------------------------------------------------------- */
/* cComSetDeviceInfo @ 00025048  (56 bytes) */

undefined4 cComSetDeviceInfo(char param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = cDaisySetDeviceInfo((int)param_1,param_2);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cComGetDeviceInfo @ 00025080  (56 bytes) */

undefined4 cComGetDeviceInfo(char param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = cDaisyGetDeviceInfo((int)param_1,param_2);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cComSetDeviceType @ 000250b8  (100 bytes) */

undefined4 cComSetDeviceType(char param_1,char param_2,char param_3,char param_4)

{
  undefined4 uVar1;
  
  uVar1 = cDaisySetDeviceType((int)param_1,(int)param_2,(int)param_3,(int)param_4);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cComGetDeviceData @ 0002511c  (100 bytes) */

undefined4
cComGetDeviceData(char param_1,char param_2,char param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  undefined4 uVar1;
  
  uVar1 = cDaisyGetDownstreamData((int)param_1,(int)param_2,(int)param_3,param_4,param_5,param_6);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cComSetMusbHdrcMode @ 00025180  (68 bytes) */

void cComSetMusbHdrcMode(void)

{
  char acStack_48 [64];
  
  memcpy(acStack_48,"echo otg > /sys/devices/platform/musb_hdrc/mode",0x30);
  system(acStack_48);
  return;
}



/* ---------------------------------------------------------------- */
/* cComCheckUsbCable @ 000251cc  (192 bytes) */

undefined1 cComCheckUsbCable(void)

{
  char *pcVar1;
  char acStack_22 [21];
  undefined1 local_d;
  FILE *local_c;
  
  local_d = 0;
  local_c = fopen("/sys/devices/platform/musb_hdrc/mode","r");
  if (local_c != (FILE *)0x0) {
    fread(acStack_22,0x14,1,local_c);
    fclose(local_c);
  }
  pcVar1 = strstr(acStack_22,"b_peripheral");
  if (pcVar1 != (char *)0x0) {
    local_d = 1;
  }
  return local_d;
}



/* ---------------------------------------------------------------- */
/* cComReadBuffer @ 0002529c  (364 bytes) */

undefined2 cComReadBuffer(void *param_1,ushort param_2)

{
  int iVar1;
  ssize_t sVar2;
  fd_set fStack_9c;
  timeval local_1c;
  undefined2 local_12;
  uint local_10;
  fd_set *local_c;
  
  local_12 = 0;
  local_1c.tv_sec = 0;
  local_1c.tv_usec = 0;
  local_c = &fStack_9c;
  for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
    fStack_9c.fds_bits[local_10] = 0;
  }
  fStack_9c.fds_bits[(uint)ComInstance._45164_4_ >> 5] =
       fStack_9c.fds_bits[(uint)ComInstance._45164_4_ >> 5] |
       1 << ((byte)ComInstance[0xb06c] & 0x1f);
  iVar1 = select(ComInstance._45164_4_ + 1,&fStack_9c,(fd_set *)0x0,(fd_set *)0x0,&local_1c);
  if (iVar1 != 0) {
    sVar2 = read(ComInstance._45164_4_,param_1,(uint)param_2);
    local_12 = (undefined2)sVar2;
  }
  return local_12;
}



/* ---------------------------------------------------------------- */
/* cComWriteBuffer @ 00025414  (180 bytes) */

undefined2 cComWriteBuffer(void *param_1)

{
  char cVar1;
  ssize_t sVar2;
  undefined2 local_a;
  
  cVar1 = cDaisyGetUsbUpStreamSpeed();
  if (cVar1 == '\0') {
    sVar2 = write(ComInstance._45164_4_,param_1,0x40);
    local_a = (undefined2)sVar2;
  }
  else {
    sVar2 = write(ComInstance._45164_4_,param_1,0x400);
    local_a = (undefined2)sVar2;
  }
  return local_a;
}



/* ---------------------------------------------------------------- */
/* cComDirectCommand @ 000254d4  (668 bytes) */

undefined1 cComDirectCommand(ushort *param_1,undefined2 *param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 local_2d;
  
  local_2d = 0;
  ComInstance[0xb070] = 0;
  uVar4 = *param_1;
  uVar2 = (short)(ushort *)((int)param_1 + 5) - (short)param_1;
  *param_2 = 3;
  param_2[1] = param_1[1];
  *(undefined1 *)(param_2 + 2) = 4;
  if ((uVar2 < uVar4) && ((uint)uVar4 - (uint)uVar2 < 0x3fe)) {
    uVar3 = *(ushort *)((int)param_1 + 5);
    uVar1 = uVar3 & 0x3ff;
    uVar3 = uVar3 >> 10;
    if ((uVar3 < 0x41) && (uVar1 < 0x3fe)) {
      ComInstance[0] = 0x6c;
      ComInstance[1] = 0x65;
      ComInstance[2] = 0x67;
      ComInstance[3] = 0x6f;
      ComInstance._8_2_ = 0x6e;
      ComInstance._10_2_ = 1;
      ComInstance._12_4_ = ZEXT24(uVar1);
      ComInstance._16_4_ = 0x1c;
      ComInstance._20_2_ = 0;
      ComInstance._22_2_ = 0;
      ComInstance._24_4_ = ZEXT24(uVar3);
      memcpy(ComInstance + 0x1c,(void *)((int)param_1 + 7),(uint)(ushort)(uVar4 - uVar2));
      uVar4 = (uVar4 - uVar2) + 0x1c;
      ComInstance[uVar4] = 10;
      ComInstance._4_4_ = ZEXT24(uVar4);
      local_2d = 1;
    }
    else {
      *(undefined1 *)(param_2 + 2) = 4;
    }
  }
  else {
    *(undefined1 *)(param_2 + 2) = 4;
  }
  return local_2d;
}



/* ---------------------------------------------------------------- */
/* cComCloseFileHandle @ 00025780  (68 bytes) */

void cComCloseFileHandle(int *param_1)

{
  if (2 < *param_1) {
    close(*param_1);
    *param_1 = -1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComFreeHandle @ 000257c4  (208 bytes) */

undefined1 cComFreeHandle(char param_1)

{
  undefined1 local_9;
  
  local_9 = 0;
  if (((ComInstance[param_1 * 0x90 + 0x878] != '\0') && (-1 < param_1)) && (param_1 < '@')) {
    ComInstance[param_1 * 0x90 + 0x878] = 0;
    local_9 = 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cComGetHandle @ 000258a0  (276 bytes) */

int cComGetHandle(char *param_1)

{
  int iVar1;
  char local_9;
  
  for (local_9 = '\0'; (ComInstance[local_9 * 0x90 + 0x878] != '\0' && (local_9 < '@'));
      local_9 = local_9 + '\x01') {
  }
  if (local_9 < '@') {
    iVar1 = cMemoryCheckFilename(param_1,0,0,0);
    if (iVar1 == 0) {
      strcpy(ComInstance + local_9 * 0x90 + 0x878,param_1);
    }
    else {
      local_9 = -1;
    }
  }
  else {
    local_9 = -1;
  }
  return (int)local_9;
}



/* ---------------------------------------------------------------- */
/* cComGetNxtFile @ 000259c0  (200 bytes) */

bool cComGetNxtFile(DIR *param_1,char *param_2)

{
  bool local_d;
  dirent *local_c;
  
  local_c = readdir(param_1);
  while ((local_c != (dirent *)0x0 && (local_c->d_type != '\b'))) {
    local_c = readdir(param_1);
  }
  if (local_c == (dirent *)0x0) {
    closedir(param_1);
  }
  else {
    snprintf(param_2,0x34,"%s",local_c->d_name);
  }
  local_d = local_c != (dirent *)0x0;
  return local_d;
}



/* ---------------------------------------------------------------- */
/* cComCreateBeginDl @ 00025a90  (1284 bytes) */

void cComCreateBeginDl(ushort *param_1,char *param_2)

{
  size_t sVar1;
  size_t sVar2;
  int iVar3;
  __off_t _Var4;
  uint uVar5;
  ssize_t sVar6;
  int iVar7;
  char acStack_94 [120];
  ushort local_1c;
  ushort local_1a;
  ushort *local_18;
  char local_11;
  
  local_11 = -1;
  local_18 = param_1;
  sVar1 = strlen((char *)(param_1 + 0x210));
  sVar2 = strlen(param_2);
  if (sVar1 + sVar2 + 1 < 0x79) {
    strcpy(acStack_94,(char *)(param_1 + 0x210));
    strcat(acStack_94,param_2);
    local_11 = cComGetHandle(acStack_94);
  }
  if (local_11 != -1) {
    *(int *)(param_1 + 0x208) = local_11 * 0x90 + 0x58788;
    iVar7 = *(int *)(param_1 + 0x208);
    iVar3 = open(*(char **)(param_1 + 0x208),0,0x444);
    *(int *)(iVar7 + 0x80) = iVar3;
    *(char *)(param_1 + 0x20a) = local_11;
    iVar3 = *(int *)(param_1 + 0x208);
    _Var4 = lseek(*(int *)(*(int *)(param_1 + 0x208) + 0x80),0,2);
    *(__off_t *)(iVar3 + 0x7c) = _Var4;
    lseek(*(int *)(*(int *)(param_1 + 0x208) + 0x80),0,0);
    *local_18 = 0;
    local_18[1] = 0;
    *(undefined1 *)(local_18 + 2) = 1;
    *(undefined1 *)((int)local_18 + 5) = 0x92;
    *(char *)(local_18 + 3) = (char)*(undefined4 *)(*(int *)(param_1 + 0x208) + 0x7c);
    *(char *)((int)local_18 + 7) =
         (char)((uint)*(undefined4 *)(*(int *)(param_1 + 0x208) + 0x7c) >> 8);
    *(char *)(local_18 + 4) =
         (char)((uint)*(undefined4 *)(*(int *)(param_1 + 0x208) + 0x7c) >> 0x10);
    *(char *)((int)local_18 + 9) =
         (char)((uint)*(undefined4 *)(*(int *)(param_1 + 0x208) + 0x7c) >> 0x18);
    sVar1 = strlen(*(char **)(param_1 + 0x208));
    local_1c = (short)sVar1 + 1;
    snprintf((char *)(param_1 + 5),(uint)local_1c,"%s",*(undefined4 *)(param_1 + 0x208));
    local_1c = local_1c + 10;
    if (0x400 - local_1c < *(uint *)(*(int *)(param_1 + 0x208) + 0x7c)) {
      *(undefined1 *)param_1 = 0xfe;
      *(undefined1 *)((int)param_1 + 1) = 3;
      uVar5 = read(*(int *)(*(int *)(param_1 + 0x208) + 0x80),
                   (void *)((int)param_1 + (uint)local_1c),
                   *(int *)(param_1 + 0x206) - (uint)local_1c);
      *(undefined4 *)(param_1 + 0x202) = *(undefined4 *)(param_1 + 0x206);
      *(undefined1 *)((int)param_1 + 0x417) = 1;
      *(uint *)(param_1 + 0x204) = uVar5 & 0xffff;
      *(uint *)(*(int *)(param_1 + 0x208) + 0x88) = uVar5 & 0xffff;
      *(uint *)(param_1 + 0x200) = ((uint)*local_18 - (uint)local_1c) + 2;
      *(undefined1 *)(param_1 + 0x20c) = 1;
    }
    else {
      *(char *)param_1 =
           (char)*(undefined4 *)(*(int *)(param_1 + 0x208) + 0x7c) + (char)local_1c + -2;
      *(char *)((int)param_1 + 1) =
           (char)(*(int *)(*(int *)(param_1 + 0x208) + 0x7c) + (uint)local_1c + -2 >> 8);
      if (*(int *)(param_1 + 0x206) - (uint)local_1c < *(uint *)(*(int *)(param_1 + 0x208) + 0x7c))
      {
        sVar6 = read(*(int *)(*(int *)(param_1 + 0x208) + 0x80),
                     (void *)((int)param_1 + (uint)local_1c),
                     *(int *)(param_1 + 0x206) - (uint)local_1c);
        local_1a = (ushort)sVar6;
        *(undefined4 *)(param_1 + 0x202) = *(undefined4 *)(param_1 + 0x206);
      }
      else {
        sVar6 = read(*(int *)(*(int *)(param_1 + 0x208) + 0x80),
                     (void *)((int)param_1 + (uint)local_1c),
                     *(size_t *)(*(int *)(param_1 + 0x208) + 0x7c));
        local_1a = (ushort)sVar6;
        *(uint *)(param_1 + 0x202) = *(int *)(*(int *)(param_1 + 0x208) + 0x7c) + (uint)local_1c;
        cComCloseFileHandle(*(int *)(param_1 + 0x208) + 0x80);
        cComFreeHandle((int)(char)param_1[0x20a]);
      }
      *(undefined1 *)((int)param_1 + 0x417) = 2;
      *(uint *)(param_1 + 0x204) = (uint)local_1a;
      *(uint *)(*(int *)(param_1 + 0x208) + 0x88) = (uint)local_1a;
      *(uint *)(param_1 + 0x200) = ((uint)*local_18 - (uint)local_1c) + 2;
      *(undefined1 *)(param_1 + 0x20c) = 1;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComCreateContinueDl @ 00025fa4  (740 bytes) */

void cComCreateContinueDl(int param_1,ushort *param_2)

{
  ushort uVar1;
  uint uVar2;
  ssize_t sVar3;
  ushort local_12;
  
  *param_2 = 5;
  uVar1 = *(ushort *)(param_1 + 2);
  param_2[1] = uVar1;
  *(ushort *)(param_1 + 2) = uVar1 + 1;
  *(undefined1 *)(param_2 + 2) = 1;
  *(undefined1 *)((int)param_2 + 5) = 0x93;
  *(undefined1 *)(param_2 + 3) = *(undefined1 *)((int)param_2 + 0x415);
  if ((uint)(*(int *)(*(int *)(param_2 + 0x208) + 0x7c) - *(int *)(*(int *)(param_2 + 0x208) + 0x88)
            ) < 0x3fa) {
    if (*(int *)(param_2 + 0x206) - 7U <
        (uint)(*(int *)(*(int *)(param_2 + 0x208) + 0x7c) -
              *(int *)(*(int *)(param_2 + 0x208) + 0x88))) {
      sVar3 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),(void *)((int)param_2 + 7),
                   *(int *)(param_2 + 0x206) - 7);
      local_12 = (ushort)sVar3;
    }
    else {
      sVar3 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),(void *)((int)param_2 + 7),
                   *(int *)(*(int *)(param_2 + 0x208) + 0x7c) -
                   *(int *)(*(int *)(param_2 + 0x208) + 0x88));
      local_12 = (ushort)sVar3;
      cComCloseFileHandle(*(int *)(param_2 + 0x208) + 0x80);
      cComFreeHandle((int)(char)param_2[0x20a]);
    }
    *(uint *)(param_2 + 0x202) = local_12 + 7;
    *param_2 = *param_2 + local_12;
    *(undefined1 *)((int)param_2 + 0x417) = 2;
    *(uint *)(param_2 + 0x204) = (uint)local_12;
    *(uint *)(*(int *)(param_2 + 0x208) + 0x88) =
         *(int *)(*(int *)(param_2 + 0x208) + 0x88) + (uint)local_12;
    *(uint *)(param_2 + 0x200) = *param_2 - 5;
    *(undefined1 *)(param_2 + 0x20c) = 1;
  }
  else {
    uVar2 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),(void *)((int)param_2 + 7),
                 *(int *)(param_2 + 0x206) - 7);
    *(undefined4 *)(param_2 + 0x202) = *(undefined4 *)(param_2 + 0x206);
    *param_2 = *param_2 + (short)uVar2;
    *(undefined1 *)((int)param_2 + 0x417) = 1;
    *(uint *)(param_2 + 0x204) = uVar2 & 0xffff;
    *(uint *)(*(int *)(param_2 + 0x208) + 0x88) =
         *(int *)(*(int *)(param_2 + 0x208) + 0x88) + (uVar2 & 0xffff);
    *(uint *)(param_2 + 0x200) = *param_2 - 5;
    *(undefined1 *)(param_2 + 0x20c) = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComSystemReply @ 0002628c  (660 bytes) */

void cComSystemReply(undefined2 *param_1,int param_2)

{
  int iVar1;
  undefined1 auStack_93 [119];
  undefined2 *local_1c;
  char *local_18;
  undefined2 local_12;
  undefined2 *local_10;
  undefined2 *local_c;
  
  local_18 = (char *)((int)param_1 + 5);
  local_12 = *param_1;
  local_1c = param_1;
  if (*local_18 == -0x6e) {
    if ((*(char *)(param_1 + 3) == '\0') || (*(char *)(param_1 + 3) == '\b')) {
      *(undefined1 *)(param_2 + 0x415) = *(undefined1 *)((int)param_1 + 7);
      local_10 = param_1;
      if (*(char *)(param_2 + 0x417) == '\x01') {
        cComCreateContinueDl(param_1,param_2);
      }
      else if (*(char *)(param_2 + 0x417) == '\x02') {
        if (*(char *)(param_2 + 0x416) == '\x04') {
          iVar1 = cComGetNxtFile(*(undefined4 *)(param_2 + 0x41c),auStack_93);
          if (iVar1 == 0) {
            *(undefined1 *)(param_2 + 0x416) = 0;
            *(undefined1 *)(param_2 + 0x417) = 0;
            ComInstance[0xb071] = 0;
          }
          else {
            cComCreateBeginDl(param_2,auStack_93);
          }
        }
        else {
          *(undefined1 *)(param_2 + 0x416) = 0;
          *(undefined1 *)(param_2 + 0x417) = 0;
          ComInstance[0xb071] = 0;
        }
      }
    }
  }
  else if ((*local_18 == -0x6d) &&
          ((*(char *)(param_1 + 3) == '\0' || (*(char *)(param_1 + 3) == '\b')))) {
    local_c = param_1;
    if (*(char *)(param_2 + 0x417) == '\x01') {
      cComCreateContinueDl(param_1,param_2);
    }
    else if (*(char *)(param_2 + 0x417) == '\x02') {
      if (*(char *)(param_2 + 0x416) == '\x04') {
        iVar1 = cComGetNxtFile(*(undefined4 *)(param_2 + 0x41c),auStack_93);
        if (iVar1 == 0) {
          *(undefined1 *)(param_2 + 0x416) = 0;
          *(undefined1 *)(param_2 + 0x417) = 0;
          ComInstance[0xb071] = 0;
        }
        else {
          cComCreateBeginDl(param_2,auStack_93);
        }
      }
      else {
        *(undefined1 *)(param_2 + 0x416) = 0;
        *(undefined1 *)(param_2 + 0x417) = 0;
        ComInstance[0xb071] = 0;
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComSystemReplyError @ 0002652c  (204 bytes) */

void cComSystemReplyError(int param_1,int param_2)

{
  if (*(char *)(param_1 + 5) == -0x6e) {
    if (*(char *)(param_2 + 0x417) == '\x01') {
      cComCloseFileHandle(*(int *)(param_2 + 0x410) + 0x80);
      cComFreeHandle((int)*(char *)(param_2 + 0x414));
    }
    *(undefined1 *)(param_2 + 0x416) = 0;
    *(undefined1 *)(param_2 + 0x417) = 0;
    ComInstance[0xb071] = 2;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComGetNameFromScandirList @ 00026604  (904 bytes) */

void cComGetNameFromScandirList(int param_1,char *param_2,size_t *param_3,char *param_4)

{
  size_t sVar1;
  int iVar2;
  size_t sVar3;
  byte local_130;
  byte local_12f;
  byte local_12e;
  byte local_12d;
  byte local_12c;
  byte local_12b;
  byte local_12a;
  byte local_129;
  byte local_128;
  byte local_127;
  byte local_126;
  byte local_125;
  byte local_124;
  byte local_123;
  byte local_122;
  byte local_121;
  stat sStack_120;
  char acStack_c1 [157];
  
  *param_3 = 0;
  if ((*(char *)(param_1 + 10) == '\n') || (*(char *)(param_1 + 10) == '\x04')) {
    strncpy(param_2,(char *)(param_1 + 0xb),0x78);
    sVar1 = strlen((char *)(param_1 + 0xb));
    *param_3 = sVar1;
    strcat(param_2,"/");
    *param_3 = *param_3 + 1;
    strcat(param_2,"\n");
    *param_3 = *param_3 + 1;
  }
  else if (*(char *)(param_1 + 10) == '\b') {
    strcpy(acStack_c1,param_4);
    strcat(acStack_c1,"/");
    strcat(acStack_c1,(char *)(param_1 + 0xb));
    md5_file(acStack_c1,0,&local_130);
    sVar1 = sprintf(param_2,"%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X ",
                    (uint)local_130,(uint)local_12f,(uint)local_12e,(uint)local_12d,(uint)local_12c,
                    (uint)local_12b,(uint)local_12a,(uint)local_129,(uint)local_128,(uint)local_127,
                    (uint)local_126,(uint)local_125,(uint)local_124,(uint)local_123,(uint)local_122,
                    (uint)local_121);
    *param_3 = sVar1;
    stat(acStack_c1,&sStack_120);
    sVar1 = *param_3;
    iVar2 = sprintf(param_2 + 0x21,"%08X ",sStack_120.st_size);
    *param_3 = sVar1 + iVar2;
    strcat(param_2,(char *)(param_1 + 0xb));
    sVar3 = *param_3;
    sVar1 = strlen((char *)(param_1 + 0xb));
    *param_3 = sVar3 + sVar1;
    strcat(param_2,"\n");
    *param_3 = *param_3 + 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComCheckForSpace @ 000269a0  (408 bytes) */

undefined1 cComCheckForSpace(char *param_1,uint param_2)

{
  char cVar1;
  char *pcVar2;
  uint local_20;
  undefined1 uStack_15;
  uint local_14;
  undefined1 auStack_10 [7];
  undefined1 local_9;
  
  local_9 = 2;
  if ((param_2 & 0x3ff) == 0) {
    local_20 = param_2 >> 10;
  }
  else {
    local_20 = (param_2 >> 10) + 1;
  }
  pcVar2 = strstr(param_1,"../prjs/SD_Card");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strstr(param_1,"../prjs/USB_Stick");
    if (pcVar2 == (char *)0x0) {
      cMemoryGetUsage(auStack_10,&local_14,1);
      if (local_20 <= local_14) {
        local_9 = 0;
      }
    }
    else {
      cVar1 = CheckUsbstick(&uStack_15,auStack_10,&local_14,1);
      if ((cVar1 != '\0') && (local_20 <= local_14)) {
        local_9 = 0;
      }
    }
  }
  else {
    cVar1 = CheckSdcard(&uStack_15,auStack_10,&local_14,1);
    if ((cVar1 != '\0') && (local_20 <= local_14)) {
      local_9 = 0;
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cComSystemCommand @ 00026b44  (12276 bytes) */

void cComSystemCommand(ushort *param_1,ushort *param_2)

{
  __off_t _Var1;
  size_t sVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  char local_210 [162];
  undefined1 uStack_16e;
  char acStack_16d [7];
  char acStack_166 [13];
  byte local_159;
  size_t local_158;
  int local_154;
  char acStack_150 [60];
  ushort *local_114;
  undefined1 *local_110;
  ushort local_10a;
  int local_108;
  uint local_104;
  char local_fd;
  ushort *local_fc;
  ushort *local_f8;
  int local_f4;
  ushort *local_f0;
  ushort *local_ec;
  size_t local_e8;
  uint local_e4;
  ssize_t local_e0;
  ushort *local_dc;
  ushort *local_d8;
  size_t local_d4;
  int local_d0;
  ushort *local_cc;
  ushort *local_c8;
  uint local_c4;
  ssize_t local_c0;
  ushort *local_bc;
  ushort *local_b8;
  uint local_b4;
  int local_b0;
  ushort *local_ac;
  ushort *local_a8;
  uint local_a4;
  uint local_a0;
  ushort *local_9c;
  ushort *local_98;
  int local_94;
  uint local_90;
  char local_89;
  ushort *local_88;
  char *local_84;
  int local_80;
  uint local_7c;
  uint local_78;
  uint local_74;
  uint local_70;
  char local_69;
  ushort *local_68;
  ushort *local_64;
  ushort *local_60;
  ushort *local_5c;
  ushort *local_58;
  ushort *local_54;
  ushort *local_50;
  ushort *local_4c;
  byte local_46;
  byte local_45;
  ushort local_3a;
  ushort *local_38;
  ushort *local_34;
  byte local_2d;
  ushort *local_2c;
  ushort *local_28;
  int local_24;
  ushort *local_20;
  ushort *local_1c;
  ushort *local_18;
  ushort *local_14;
  
  local_110 = (undefined1 *)((int)param_1 + 5);
  local_10a = *param_1;
  local_114 = param_1;
  switch(*local_110) {
  case 0x92:
    local_fc = param_1;
    local_f8 = param_2;
    local_fd = cComGetHandle(param_1 + 5);
    *(int *)(param_1 + 0x206) = local_fd * 0x90 + 0x58788;
    *local_f8 = 6;
    local_f8[1] = local_fc[1];
    *(undefined1 *)(local_f8 + 2) = 3;
    *(undefined1 *)((int)local_f8 + 5) = 0x92;
    *(undefined1 *)(local_f8 + 3) = 0;
    *(char *)((int)local_f8 + 7) = local_fd;
    if (local_fd < '\0') {
      *(undefined1 *)(local_f8 + 2) = 5;
      *(undefined1 *)(local_f8 + 3) = 4;
      *(undefined1 *)((int)local_f8 + 7) = 0xff;
      param_2[0x202] = 8;
      param_2[0x203] = 0;
    }
    else {
      *(uint *)(*(int *)(param_1 + 0x206) + 0x7c) = (uint)(byte)local_fc[3];
      *(uint *)(*(int *)(param_1 + 0x206) + 0x7c) =
           *(int *)(*(int *)(param_1 + 0x206) + 0x7c) + (uint)*(byte *)((int)local_fc + 7) * 0x100;
      *(uint *)(*(int *)(param_1 + 0x206) + 0x7c) =
           *(int *)(*(int *)(param_1 + 0x206) + 0x7c) + (uint)(byte)local_fc[4] * 0x10000;
      *(uint *)(*(int *)(param_1 + 0x206) + 0x7c) =
           *(int *)(*(int *)(param_1 + 0x206) + 0x7c) +
           (uint)*(byte *)((int)local_fc + 9) * 0x1000000;
      iVar3 = cComCheckForSpace(local_fd * 0x90 + 0x58788,
                                *(undefined4 *)(*(int *)(param_1 + 0x206) + 0x7c));
      if (iVar3 == 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x206) + 0x84) = 0;
        *(undefined4 *)(*(int *)(param_1 + 0x206) + 0x88) = 0;
        for (local_108 = 0;
            (ComInstance[local_fd * 0x90 + local_108 + 0x878] != '\0' && (local_108 < 0x76));
            local_108 = local_108 + 1) {
          acStack_150[local_108] = ComInstance[local_fd * 0x90 + local_108 + 0x878];
          if (acStack_150[local_108] == '/') {
            acStack_150[local_108 + 1] = '\0';
            iVar3 = strcmp("~/",acStack_150);
            if (((iVar3 != 0) && (iVar3 = strcmp("../",acStack_150), iVar3 != 0)) &&
               (iVar3 = mkdir(acStack_150,0x1ff), iVar3 == 0)) {
              chmod(acStack_150,0x1ff);
            }
          }
        }
        iVar4 = *(int *)(param_1 + 0x206);
        iVar3 = open(*(char **)(param_1 + 0x206),0x1241,0x666);
        *(int *)(iVar4 + 0x80) = iVar3;
        if (*(int *)(*(int *)(param_1 + 0x206) + 0x80) < 0) {
          cComFreeHandle((int)local_fd);
          *(undefined1 *)(local_f8 + 2) = 5;
          *(undefined1 *)(local_f8 + 3) = 1;
          *(undefined1 *)((int)local_f8 + 7) = 0xff;
          param_2[0x202] = 8;
          param_2[0x203] = 0;
        }
        else {
          sVar2 = strlen((char *)(local_fc + 5));
          local_f4 = sVar2 + 0xb;
          *(uint *)(param_1 + 0x200) = ((uint)local_10a - local_f4) + 2;
          if (*(int *)(param_1 + 0x204) - 2U < (uint)local_10a) {
            local_104 = *(int *)(param_1 + 0x204) - local_f4;
            *(undefined1 *)((int)param_1 + 0x411) = 7;
          }
          else {
            local_104 = *(uint *)(param_1 + 0x200);
            *(undefined1 *)((int)param_1 + 0x411) = 6;
          }
          param_2[0x202] = 8;
          param_2[0x203] = 0;
          if (*(uint *)(ComInstance + local_fd * 0x90 + 0x8f4) < local_104) {
            *(undefined1 *)(local_f8 + 3) = 9;
            local_104 = *(uint *)(ComInstance + local_fd * 0x90 + 0x8f4);
          }
          write(*(int *)(*(int *)(param_1 + 0x206) + 0x80),(void *)((int)param_1 + local_f4),
                local_104);
          *(uint *)(ComInstance + local_fd * 0x90 + 0x8fc) =
               *(int *)(ComInstance + local_fd * 0x90 + 0x8fc) + local_104;
          *(uint *)(param_1 + 0x202) = local_104;
          *(uint *)(*(int *)(param_1 + 0x206) + 0x88) = local_104;
          if (*(uint *)(*(int *)(param_1 + 0x206) + 0x7c) <=
              *(uint *)(*(int *)(param_1 + 0x206) + 0x88)) {
            cComCloseFileHandle(*(int *)(param_1 + 0x206) + 0x80);
            chmod(ComInstance + local_fd * 0x90 + 0x878,0x1ff);
            cComFreeHandle((int)local_fd);
            *(undefined1 *)(local_f8 + 3) = 8;
            *(undefined1 *)((int)param_1 + 0x411) = 6;
          }
        }
      }
      else {
        cComFreeHandle((int)local_fd);
        *(undefined1 *)(local_f8 + 2) = 5;
        *(undefined1 *)(local_f8 + 3) = 9;
        *(undefined1 *)((int)local_f8 + 7) = 0xff;
        param_2[0x202] = 8;
        param_2[0x203] = 0;
      }
    }
    break;
  case 0x93:
    local_fd = (char)param_1[3];
    *param_2 = 6;
    param_2[1] = param_1[1];
    *(undefined1 *)(param_2 + 2) = 3;
    *(undefined1 *)((int)param_2 + 5) = 0x93;
    *(undefined1 *)(param_2 + 3) = 0;
    *(char *)((int)param_2 + 7) = local_fd;
    if ((local_fd < '\0') || (ComInstance[local_fd * 0x90 + 0x878] == '\0')) {
      *(undefined1 *)(param_2 + 2) = 5;
      *(undefined1 *)(param_2 + 3) = 1;
      *(undefined1 *)((int)param_2 + 7) = 0xff;
      param_2[0x202] = 8;
      param_2[0x203] = 0;
    }
    else {
      *(char *)(param_1 + 0x208) = local_fd;
      *(int *)(param_1 + 0x206) = local_fd * 0x90 + 0x58788;
      local_f0 = param_1;
      local_ec = param_2;
      if (*(int *)(*(int *)(param_1 + 0x206) + 0x80) < 0) {
        *(undefined1 *)(param_2 + 2) = 5;
        *(undefined1 *)(param_2 + 3) = 10;
        *(undefined1 *)((int)param_2 + 7) = 0xff;
        param_2[0x202] = 8;
        param_2[0x203] = 0;
        cComFreeHandle((int)local_fd);
      }
      else {
        *(uint *)(param_1 + 0x200) = *param_1 - 5;
        param_1[0x202] = 0;
        param_1[0x203] = 0;
        if (*(int *)(param_1 + 0x204) - 2U < (uint)*param_1) {
          local_e8 = *(int *)(param_1 + 0x204) - 7;
          *(undefined1 *)((int)param_1 + 0x411) = 7;
        }
        else {
          local_e8 = *(size_t *)(param_1 + 0x200);
          *(undefined1 *)((int)param_1 + 0x411) = 6;
        }
        param_2[0x202] = 8;
        param_2[0x203] = 0;
        if (*(uint *)(*(int *)(param_1 + 0x206) + 0x7c) <
            (uint)(*(int *)(*(int *)(param_1 + 0x206) + 0x88) + *(int *)(param_1 + 0x200))) {
          local_e8 = *(int *)(*(int *)(param_1 + 0x206) + 0x7c) -
                     *(int *)(*(int *)(param_1 + 0x206) + 0x88);
        }
        write(*(int *)(ComInstance + local_fd * 0x90 + 0x8f8),(void *)((int)param_1 + 7),local_e8);
        *(size_t *)(*(int *)(param_1 + 0x206) + 0x88) =
             *(int *)(*(int *)(param_1 + 0x206) + 0x88) + local_e8;
        *(size_t *)(param_1 + 0x202) = local_e8;
        if (*(uint *)(ComInstance + local_fd * 0x90 + 0x8f4) <=
            *(uint *)(*(int *)(param_1 + 0x206) + 0x88)) {
          cComCloseFileHandle(local_fd * 0x90 + 0x58808);
          chmod(ComInstance + local_fd * 0x90 + 0x878,0x1ff);
          cComFreeHandle((int)local_fd);
          *(undefined1 *)(local_ec + 3) = 8;
        }
      }
    }
    break;
  case 0x94:
    local_dc = param_1;
    local_d8 = param_2;
    local_fd = cComGetHandle(param_1 + 4);
    *(int *)(param_2 + 0x208) = local_fd * 0x90 + 0x58788;
    *(char *)(param_2 + 0x20a) = local_fd;
    *local_d8 = 10;
    local_d8[1] = local_dc[1];
    *(undefined1 *)(local_d8 + 2) = 3;
    *(undefined1 *)((int)local_d8 + 5) = 0x94;
    *(undefined1 *)(local_d8 + 3) = 0;
    *(char *)((int)local_d8 + 0xb) = local_fd;
    if (local_fd < '\0') {
      *(undefined1 *)(local_d8 + 2) = 5;
      *(undefined1 *)(local_d8 + 3) = 4;
      *(undefined1 *)((int)local_d8 + 0xb) = 0xff;
      param_2[0x202] = 0xc;
      param_2[0x203] = 0;
    }
    else {
      local_e4 = (uint)local_dc[3];
      iVar4 = *(int *)(param_2 + 0x208);
      iVar3 = open(*(char **)(param_2 + 0x208),0,0x444);
      *(int *)(iVar4 + 0x80) = iVar3;
      if (*(int *)(*(int *)(param_2 + 0x208) + 0x80) < 0) {
        *(undefined1 *)(local_d8 + 2) = 5;
        *(undefined1 *)(local_d8 + 3) = 1;
        *(undefined1 *)((int)local_d8 + 0xb) = 0xff;
        param_2[0x202] = 0xc;
        param_2[0x203] = 0;
        cComFreeHandle((int)local_fd);
      }
      else {
        iVar3 = *(int *)(param_2 + 0x208);
        _Var1 = lseek(*(int *)(*(int *)(param_2 + 0x208) + 0x80),0,2);
        *(__off_t *)(iVar3 + 0x7c) = _Var1;
        lseek(*(int *)(*(int *)(param_2 + 0x208) + 0x80),0,0);
        *(uint *)(param_2 + 0x200) = local_e4;
        if (*(uint *)(*(int *)(param_2 + 0x208) + 0x7c) < local_e4) {
          *(undefined4 *)(param_2 + 0x200) = *(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c);
        }
        if (*(uint *)(param_2 + 0x206) < *(int *)(param_2 + 0x200) + 0xcU) {
          local_e0 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),local_d8 + 6,
                          *(int *)(param_2 + 0x206) - 0xc);
          *(int *)(param_2 + 0x202) = *(int *)(param_2 + 0x206) + -0xc;
          *(undefined1 *)(param_2 + 0x20b) = 1;
        }
        else {
          local_e0 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),local_d8 + 6,
                          *(size_t *)(param_2 + 0x200));
          *(int *)(param_2 + 0x202) = *(int *)(param_2 + 0x200) + 0xc;
          *(undefined1 *)(param_2 + 0x20b) = 0;
        }
        *(ssize_t *)(param_2 + 0x204) = local_e0;
        *(ssize_t *)(*(int *)(param_2 + 0x208) + 0x88) = local_e0;
        *local_d8 = *local_d8 + (short)*(undefined4 *)(param_2 + 0x200);
        *(char *)((int)local_d8 + 7) = (char)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c);
        *(char *)(local_d8 + 4) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 8);
        *(char *)((int)local_d8 + 9) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 0x10);
        *(char *)(local_d8 + 5) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 0x18);
        if (*(uint *)(*(int *)(param_2 + 0x208) + 0x7c) <=
            *(uint *)(*(int *)(param_2 + 0x208) + 0x88)) {
          *(undefined1 *)(local_d8 + 3) = 8;
          cComCloseFileHandle(*(int *)(param_2 + 0x208) + 0x80);
          cComFreeHandle((int)local_fd);
        }
      }
    }
    break;
  case 0x95:
    local_fd = (char)param_1[3];
    *param_2 = 6;
    param_2[1] = param_1[1];
    *(undefined1 *)(param_2 + 2) = 3;
    *(undefined1 *)((int)param_2 + 5) = 0x95;
    *(undefined1 *)(param_2 + 3) = 0;
    *(char *)((int)param_2 + 7) = local_fd;
    if ((local_fd < '\0') || (**(char **)(param_2 + 0x208) == '\0')) {
      *(undefined1 *)(param_2 + 2) = 5;
      *(undefined1 *)(param_2 + 3) = 1;
      *(undefined1 *)((int)param_2 + 7) = 0xff;
      param_2[0x202] = 8;
      param_2[0x203] = 0;
    }
    else {
      local_cc = param_1;
      local_c8 = param_2;
      if (*(int *)(*(int *)(param_2 + 0x208) + 0x80) < 0) {
        *(undefined1 *)(param_2 + 2) = 5;
        *(undefined1 *)(param_2 + 3) = 2;
        *(undefined1 *)((int)param_2 + 7) = 0xff;
        param_2[0x202] = 8;
        param_2[0x203] = 0;
        cComFreeHandle((int)local_fd);
      }
      else {
        local_d4 = (size_t)*(ushort *)((int)param_1 + 7);
        if (local_d4 <
            (uint)(*(int *)(*(int *)(param_2 + 0x208) + 0x7c) -
                  *(int *)(*(int *)(param_2 + 0x208) + 0x88))) {
          *(size_t *)(param_2 + 0x200) = local_d4;
        }
        else {
          *(int *)(param_2 + 0x200) =
               *(int *)(*(int *)(param_2 + 0x208) + 0x7c) -
               *(int *)(*(int *)(param_2 + 0x208) + 0x88);
          local_d4 = *(size_t *)(param_2 + 0x200);
        }
        if (*(uint *)(param_2 + 0x206) < local_d4 + 8) {
          local_d0 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),param_2 + 4,
                          *(int *)(param_2 + 0x206) - 8);
          *(int *)(param_2 + 0x202) = *(int *)(param_2 + 0x206) + -8;
          *(undefined1 *)(param_2 + 0x20b) = 1;
        }
        else {
          local_d0 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),param_2 + 4,local_d4);
          *(size_t *)(param_2 + 0x202) = local_d4 + 8;
          *(undefined1 *)(param_2 + 0x20b) = 0;
        }
        *(int *)(param_2 + 0x204) = local_d0;
        *(int *)(*(int *)(param_2 + 0x208) + 0x88) =
             *(int *)(*(int *)(param_2 + 0x208) + 0x88) + local_d0;
        *local_c8 = *local_c8 + (short)*(undefined4 *)(param_2 + 0x200);
        if (*(uint *)(ComInstance + local_fd * 0x90 + 0x8f4) <=
            *(uint *)(ComInstance + local_fd * 0x90 + 0x900)) {
          *(undefined1 *)(local_c8 + 3) = 8;
          cComCloseFileHandle(*(int *)(param_2 + 0x208) + 0x80);
          cComFreeHandle((int)local_fd);
        }
      }
    }
    break;
  case 0x96:
    local_bc = param_1;
    local_b8 = param_2;
    local_fd = cComGetHandle(param_1 + 4);
    *(int *)(param_2 + 0x208) = local_fd * 0x90 + 0x58788;
    *(char *)(param_2 + 0x20a) = local_fd;
    *local_b8 = 10;
    local_b8[1] = local_bc[1];
    *(undefined1 *)(local_b8 + 2) = 3;
    *(undefined1 *)((int)local_b8 + 5) = 0x96;
    *(char *)((int)local_b8 + 0xb) = local_fd;
    *(undefined1 *)(local_b8 + 3) = 0;
    if (local_fd < '\0') {
      *(undefined1 *)(local_b8 + 2) = 5;
      *(undefined1 *)(local_b8 + 3) = 1;
      *(undefined1 *)((int)local_b8 + 0xb) = 0xff;
      param_2[0x202] = 0xc;
      param_2[0x203] = 0;
    }
    else {
      local_c4 = (uint)local_bc[3];
      iVar4 = *(int *)(param_2 + 0x208);
      iVar3 = open(*(char **)(param_2 + 0x208),0,0x444);
      *(int *)(iVar4 + 0x80) = iVar3;
      if (*(int *)(*(int *)(param_2 + 0x208) + 0x80) < 0) {
        *(undefined1 *)(local_b8 + 2) = 5;
        *(undefined1 *)(local_b8 + 3) = 2;
        *(undefined1 *)((int)local_b8 + 0xb) = 0xff;
        param_2[0x202] = 0xc;
        param_2[0x203] = 0;
        cComFreeHandle((int)local_fd);
      }
      else {
        iVar3 = *(int *)(param_2 + 0x208);
        _Var1 = lseek(*(int *)(*(int *)(param_2 + 0x208) + 0x80),0,2);
        *(__off_t *)(iVar3 + 0x7c) = _Var1;
        lseek(*(int *)(*(int *)(param_2 + 0x208) + 0x80),0,0);
        *(uint *)(param_2 + 0x200) = local_c4;
        if (*(uint *)(*(int *)(param_2 + 0x208) + 0x7c) < local_c4) {
          *(undefined4 *)(param_2 + 0x200) = *(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c);
        }
        if (*(uint *)(param_2 + 0x206) < *(int *)(param_2 + 0x200) + 0xcU) {
          local_c0 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),local_b8 + 6,
                          *(int *)(param_2 + 0x206) - 0xc);
          *(int *)(param_2 + 0x202) = *(int *)(param_2 + 0x206) + -0xc;
          *(undefined1 *)(param_2 + 0x20b) = 2;
        }
        else {
          local_c0 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),local_b8 + 6,
                          *(size_t *)(param_2 + 0x200));
          *(ssize_t *)(param_2 + 0x202) = local_c0 + 0xc;
          *(undefined1 *)(param_2 + 0x20b) = 0;
        }
        *(ssize_t *)(param_2 + 0x204) = local_c0;
        *(ssize_t *)(*(int *)(param_2 + 0x208) + 0x88) = local_c0;
        *local_b8 = *local_b8 + (short)*(undefined4 *)(param_2 + 0x200);
        *(char *)((int)local_b8 + 7) = (char)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c);
        *(char *)(local_b8 + 4) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 8);
        *(char *)((int)local_b8 + 9) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 0x10);
        *(char *)(local_b8 + 5) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 0x18);
        if ((*(uint *)(*(int *)(param_2 + 0x208) + 0x7c) <=
             *(uint *)(*(int *)(param_2 + 0x208) + 0x88)) &&
           (iVar3 = cMemoryCheckOpenWrite(*(undefined4 *)(param_2 + 0x208)), iVar3 == 2)) {
          *(undefined1 *)(local_b8 + 3) = 8;
          cComCloseFileHandle(*(int *)(param_2 + 0x208) + 0x80);
          cComFreeHandle((int)local_fd);
        }
      }
    }
    break;
  case 0x97:
    local_fd = (char)param_1[3];
    *param_2 = 10;
    param_2[1] = param_1[1];
    *(undefined1 *)(param_2 + 2) = 3;
    *(undefined1 *)((int)param_2 + 5) = 0x97;
    *(undefined1 *)(param_2 + 3) = 0;
    *(char *)((int)param_2 + 0xb) = local_fd;
    if ((local_fd < '\0') || (**(char **)(param_2 + 0x208) == '\0')) {
      *(undefined1 *)(param_2 + 2) = 5;
      *(undefined1 *)(param_2 + 3) = 1;
      *(undefined1 *)((int)param_2 + 0xb) = 0xff;
      param_2[0x202] = 0xc;
      param_2[0x203] = 0;
    }
    else {
      local_ac = param_1;
      local_a8 = param_2;
      if (*(int *)(*(int *)(param_2 + 0x208) + 0x80) < 0) {
        *(undefined1 *)(param_2 + 2) = 5;
        *(undefined1 *)(param_2 + 3) = 2;
        *(undefined1 *)((int)param_2 + 0xb) = 0xff;
        param_2[0x202] = 0xc;
        param_2[0x203] = 0;
        cComFreeHandle((int)local_fd);
      }
      else {
        local_b4 = (uint)*(ushort *)((int)param_1 + 7);
        lseek(*(int *)(*(int *)(param_2 + 0x208) + 0x80),0,0);
        iVar3 = *(int *)(param_2 + 0x208);
        _Var1 = lseek(*(int *)(*(int *)(param_2 + 0x208) + 0x80),0,2);
        *(__off_t *)(iVar3 + 0x7c) = _Var1;
        lseek(*(int *)(*(int *)(param_2 + 0x208) + 0x80),
              *(__off_t *)(*(int *)(param_2 + 0x208) + 0x88),0);
        if (local_b4 <
            (uint)(*(int *)(*(int *)(param_2 + 0x208) + 0x7c) -
                  *(int *)(*(int *)(param_2 + 0x208) + 0x88))) {
          *(uint *)(param_2 + 0x200) = local_b4;
        }
        else {
          *(int *)(param_2 + 0x200) =
               *(int *)(*(int *)(param_2 + 0x208) + 0x7c) -
               *(int *)(*(int *)(param_2 + 0x208) + 0x88);
          local_b4 = *(uint *)(param_2 + 0x200);
        }
        if (*(uint *)(param_2 + 0x206) < local_b4 + 0xc) {
          local_b0 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),local_a8 + 6,
                          *(int *)(param_2 + 0x206) - 0xc);
          *(int *)(param_2 + 0x202) = local_b0 + 0xc;
          *(undefined1 *)(param_2 + 0x20b) = 2;
        }
        else {
          local_b0 = read(*(int *)(*(int *)(param_2 + 0x208) + 0x80),local_a8 + 6,local_b4);
          *(int *)(param_2 + 0x202) = local_b0 + 0xc;
          *(undefined1 *)(param_2 + 0x20b) = 0;
        }
        *(int *)(param_2 + 0x204) = local_b0;
        *(int *)(*(int *)(param_2 + 0x208) + 0x88) =
             *(int *)(*(int *)(param_2 + 0x208) + 0x88) + local_b0;
        *local_a8 = *local_a8 + (short)*(undefined4 *)(param_2 + 0x200);
        *(char *)((int)local_a8 + 7) = (char)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c);
        *(char *)(local_a8 + 4) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 8);
        *(char *)((int)local_a8 + 9) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 0x10);
        *(char *)(local_a8 + 5) =
             (char)((uint)*(undefined4 *)(*(int *)(param_2 + 0x208) + 0x7c) >> 0x18);
        if ((*(uint *)(*(int *)(param_2 + 0x208) + 0x7c) <=
             *(uint *)(*(int *)(param_2 + 0x208) + 0x88)) &&
           (iVar3 = cMemoryCheckOpenWrite(*(undefined4 *)(param_2 + 0x208)), iVar3 == 2)) {
          *(undefined1 *)(local_a8 + 3) = 8;
          cComCloseFileHandle(*(int *)(param_2 + 0x208) + 0x80);
          cComFreeHandle((int)local_fd);
        }
      }
    }
    break;
  case 0x98:
    local_fd = (char)param_1[3];
    *param_2 = 6;
    param_2[1] = param_1[1];
    *(undefined1 *)(param_2 + 2) = 3;
    *(undefined1 *)((int)param_2 + 5) = 0x98;
    *(char *)((int)param_2 + 7) = (char)param_1[3];
    *(undefined1 *)(param_2 + 3) = 0;
    local_60 = param_1;
    local_5c = param_2;
    iVar3 = cComFreeHandle((int)local_fd);
    if (iVar3 == 1) {
      cComCloseFileHandle(local_fd * 0x90 + 0x58808);
    }
    else {
      *(undefined1 *)(local_5c + 2) = 5;
      *(undefined1 *)(local_5c + 3) = 1;
    }
    param_2[0x202] = 8;
    param_2[0x203] = 0;
    break;
  case 0x99:
    local_9c = param_1;
    local_98 = param_2;
    local_fd = cComGetHandle("ListFileHandle");
    *(int *)(param_2 + 0x208) = local_fd * 0x90 + 0x58788;
    *(char *)(param_2 + 0x20a) = local_fd;
    *local_98 = 10;
    local_98[1] = local_9c[1];
    *(undefined1 *)(local_98 + 2) = 3;
    *(undefined1 *)((int)local_98 + 5) = 0x99;
    *(undefined1 *)(local_98 + 3) = 0;
    *(char *)((int)local_98 + 0xb) = local_fd;
    param_2[0x200] = 0;
    param_2[0x201] = 0;
    if (local_fd < '\0') {
      *(undefined1 *)(local_98 + 2) = 5;
      *(undefined1 *)(local_98 + 3) = 10;
      *(undefined1 *)((int)local_98 + 7) = 0;
      *(undefined1 *)(local_98 + 4) = 0;
      *(undefined1 *)((int)local_98 + 9) = 0;
      *(undefined1 *)(local_98 + 5) = 0;
      *(undefined1 *)((int)local_98 + 0xb) = 0xff;
      param_2[0x202] = 0xc;
      param_2[0x203] = 0;
    }
    else {
      local_a4 = (uint)local_9c[3];
      snprintf((char *)(param_2 + 0x210),0x78,"%s",local_9c + 4);
      iVar4 = *(int *)(param_2 + 0x208);
      iVar3 = scandir((char *)(param_2 + 0x210),(dirent ***)(*(int *)(param_2 + 0x208) + 0x78),
                      (__selector *)0x0,(__cmp *)0x0);
      *(int *)(iVar4 + 0x80) = iVar3;
      if (*(int *)(*(int *)(param_2 + 0x208) + 0x80) < 1) {
        if (*(int *)(*(int *)(param_2 + 0x208) + 0x80) == 0) {
          *(undefined1 *)((int)local_98 + 7) = 0;
          *(undefined1 *)(local_98 + 4) = 0;
          *(undefined1 *)((int)local_98 + 9) = 0;
          *(undefined1 *)(local_98 + 5) = 0;
          *(undefined1 *)((int)local_98 + 0xb) = 0xff;
          param_2[0x202] = 0xc;
          param_2[0x203] = 0;
          cComFreeHandle((int)local_fd);
        }
        else {
          *(undefined1 *)(local_98 + 2) = 5;
          *(undefined1 *)(local_98 + 3) = 10;
          *(undefined1 *)((int)local_98 + 7) = 0;
          *(undefined1 *)(local_98 + 4) = 0;
          *(undefined1 *)((int)local_98 + 9) = 0;
          *(undefined1 *)(local_98 + 5) = 0;
          *(undefined1 *)((int)local_98 + 0xb) = 0xff;
          param_2[0x202] = 0xc;
          param_2[0x203] = 0;
          cComFreeHandle((int)local_fd);
        }
      }
      else {
        local_94 = *(int *)(*(int *)(param_2 + 0x208) + 0x80);
        local_a0 = 0;
        while (bVar5 = local_94 != 0, local_94 = local_94 + -1, bVar5) {
          if (((*(char *)(*(int *)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_94 * 4) + 10)
                == '\b') ||
              (*(char *)(*(int *)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_94 * 4) + 10)
               == '\x04')) ||
             (*(char *)(*(int *)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_94 * 4) + 10) ==
              '\n')) {
            sVar2 = strlen((char *)(*(int *)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) +
                                            local_94 * 4) + 0xb));
            if (*(char *)(*(int *)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_94 * 4) + 10)
                == '\b') {
              local_a0 = local_a0 + sVar2 + 0x2a;
            }
            else {
              local_a0 = local_a0 + sVar2 + 1;
            }
            local_a0 = local_a0 + 1;
          }
        }
        *(uint *)(*(int *)(param_2 + 0x208) + 0x7c) = local_a0;
        *(char *)((int)local_98 + 7) = (char)local_a0;
        *(char *)(local_98 + 4) = (char)(local_a0 >> 8);
        *(char *)((int)local_98 + 9) = (char)(local_a0 >> 0x10);
        *(char *)(local_98 + 5) = (char)(local_a0 >> 0x18);
        *(uint *)(param_2 + 0x200) = local_a4;
        param_2[0x204] = 0;
        param_2[0x205] = 0;
        *(undefined4 *)(*(int *)(param_2 + 0x208) + 0x88) = 0;
        *(undefined4 *)(*(int *)(param_2 + 0x208) + 0x84) = 0;
        if (local_a0 < local_a4) {
          *(uint *)(param_2 + 0x200) = local_a0;
          *(undefined1 *)(local_98 + 3) = 8;
        }
        local_94 = *(int *)(*(int *)(param_2 + 0x208) + 0x80);
        if (*(uint *)(param_2 + 0x206) < *(int *)(param_2 + 0x200) + 0xcU) {
          local_90 = *(int *)(param_2 + 0x206) - 0xc;
          *(undefined4 *)(param_2 + 0x202) = *(undefined4 *)(param_2 + 0x206);
          *(undefined1 *)(param_2 + 0x20b) = 3;
        }
        else {
          local_90 = *(uint *)(param_2 + 0x200);
          *(int *)(param_2 + 0x202) = *(int *)(param_2 + 0x200) + 0xc;
          *(undefined1 *)(param_2 + 0x20b) = 0;
        }
        local_89 = '\x01';
        local_a0 = 0;
        local_88 = local_98 + 6;
        while (local_89 != '\0') {
          local_94 = local_94 + -1;
          cComGetNameFromScandirList
                    (*(undefined4 *)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_94 * 4),
                     local_210,&local_154,param_2 + 0x210);
          if (local_154 != 0) {
            if (local_90 < local_154 + local_a0) {
              *(uint *)(*(int *)(param_2 + 0x208) + 0x84) = local_90 - local_a0;
              memcpy(local_88,local_210,*(size_t *)(*(int *)(param_2 + 0x208) + 0x84));
              local_a0 = local_a0 + *(int *)(*(int *)(param_2 + 0x208) + 0x84);
              *(int *)(*(int *)(param_2 + 0x208) + 0x80) = local_94;
              local_89 = '\0';
            }
            else {
              for (local_84 = local_210; *local_84 != '\0'; local_84 = local_84 + 1) {
                *(char *)local_88 = *local_84;
                local_88 = (ushort *)((int)local_88 + 1);
              }
              local_a0 = local_a0 + local_154;
              free(*(void **)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_94 * 4));
              if (local_90 == local_a0) {
                *(undefined4 *)(*(int *)(param_2 + 0x208) + 0x84) = 0;
                *(int *)(*(int *)(param_2 + 0x208) + 0x80) = local_94;
                local_89 = '\0';
              }
            }
          }
        }
        *(uint *)(param_2 + 0x204) = local_a0;
        *(uint *)(*(int *)(param_2 + 0x208) + 0x88) = local_a0;
        if (*(uint *)(*(int *)(param_2 + 0x208) + 0x7c) <=
            *(uint *)(*(int *)(param_2 + 0x208) + 0x88)) {
          *(undefined1 *)(local_98 + 3) = 8;
          cComFreeHandle((int)local_fd);
        }
      }
    }
    *local_98 = *local_98 + (short)*(undefined4 *)(param_2 + 0x200);
    break;
  case 0x9a:
    *param_2 = 6;
    param_2[1] = param_1[1];
    *(undefined1 *)(param_2 + 2) = 3;
    *(undefined1 *)((int)param_2 + 5) = 0x9a;
    *(char *)((int)param_2 + 7) = (char)param_1[3];
    *(undefined1 *)(param_2 + 3) = 0;
    local_7c = (uint)*(ushort *)((int)param_1 + 7);
    local_68 = param_1;
    local_64 = param_2;
    if (*(int *)(*(int *)(param_2 + 0x208) + 0x80) < 0) {
      *(undefined1 *)(param_2 + 2) = 5;
      *(undefined1 *)(param_2 + 3) = 10;
      *(undefined1 *)((int)param_2 + 7) = 0xff;
      param_2[0x200] = 0;
      param_2[0x201] = 0;
      param_2[0x202] = 8;
      param_2[0x203] = 0;
      cComFreeHandle((int)local_fd);
    }
    else {
      local_80 = *(int *)(*(int *)(param_2 + 0x208) + 0x80);
      *(uint *)(param_2 + 0x200) = local_7c;
      param_2[0x204] = 0;
      param_2[0x205] = 0;
      if ((uint)(*(int *)(*(int *)(param_2 + 0x208) + 0x7c) -
                *(int *)(*(int *)(param_2 + 0x208) + 0x88)) <= local_7c) {
        *(int *)(param_2 + 0x200) =
             *(int *)(*(int *)(param_2 + 0x208) + 0x7c) - *(int *)(*(int *)(param_2 + 0x208) + 0x88)
        ;
        *(undefined1 *)(param_2 + 3) = 8;
      }
      if (*(uint *)(param_2 + 0x206) < *(int *)(param_2 + 0x200) + 8U) {
        local_74 = *(int *)(param_2 + 0x206) - 8;
        *(undefined4 *)(param_2 + 0x202) = *(undefined4 *)(param_2 + 0x206);
        *(undefined1 *)(param_2 + 0x20b) = 3;
      }
      else {
        local_74 = *(uint *)(param_2 + 0x200);
        *(int *)(param_2 + 0x202) = *(int *)(param_2 + 0x200) + 8;
        *(undefined1 *)(param_2 + 0x20b) = 0;
      }
      local_78 = 0;
      local_69 = '\x01';
      if ((*(int *)(*(int *)(param_2 + 0x208) + 0x84) != 0) &&
         (cComGetNameFromScandirList
                    (*(undefined4 *)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_80 * 4),
                     local_210,&local_158,param_2 + 0x210), local_158 != 0)) {
        local_70 = local_158 - *(int *)(*(int *)(param_2 + 0x208) + 0x84);
        if (local_74 < local_70) {
          memcpy((void *)((int)local_64 + local_78 + 8),
                 local_210 + *(int *)(*(int *)(param_2 + 0x208) + 0x84),local_74);
          local_78 = local_78 + local_74;
          *(int *)(*(int *)(param_2 + 0x208) + 0x80) = local_80;
          *(uint *)(*(int *)(param_2 + 0x208) + 0x84) =
               *(int *)(*(int *)(param_2 + 0x208) + 0x84) + local_78;
          local_69 = '\0';
        }
        else {
          memcpy((void *)((int)local_64 + local_78 + 8),
                 local_210 + *(int *)(*(int *)(param_2 + 0x208) + 0x84),local_70);
          local_78 = local_78 + local_70;
          free(*(void **)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_80 * 4));
          if (local_70 == local_74) {
            local_69 = '\0';
            *(undefined4 *)(*(int *)(param_2 + 0x208) + 0x84) = 0;
          }
          else {
            local_69 = '\x01';
          }
        }
      }
      if (local_80 != 0) {
        while (local_69 != '\0') {
          local_80 = local_80 + -1;
          cComGetNameFromScandirList
                    (*(undefined4 *)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_80 * 4),
                     local_210,&local_158,param_2 + 0x210);
          if (local_74 < local_158 + local_78) {
            *(uint *)(*(int *)(param_2 + 0x208) + 0x84) = local_74 - local_78;
            memcpy((void *)((int)local_64 + local_78 + 8),local_210,
                   *(size_t *)(*(int *)(param_2 + 0x208) + 0x84));
            local_78 = local_78 + *(int *)(*(int *)(param_2 + 0x208) + 0x84);
            *(int *)(*(int *)(param_2 + 0x208) + 0x80) = local_80;
            local_69 = '\0';
          }
          else {
            memcpy((void *)((int)local_64 + local_78 + 8),local_210,local_158);
            local_78 = local_78 + local_158;
            free(*(void **)(*(int *)(*(int *)(param_2 + 0x208) + 0x78) + local_80 * 4));
            if (local_74 == local_78) {
              *(undefined4 *)(*(int *)(param_2 + 0x208) + 0x84) = 0;
              *(int *)(*(int *)(param_2 + 0x208) + 0x80) = local_80;
              local_69 = '\0';
            }
          }
        }
      }
    }
    *(uint *)(param_2 + 0x204) = local_78;
    *(uint *)(*(int *)(param_2 + 0x208) + 0x88) =
         *(int *)(*(int *)(param_2 + 0x208) + 0x88) + local_78;
    if (*(uint *)(*(int *)(param_2 + 0x208) + 0x7c) <= *(uint *)(*(int *)(param_2 + 0x208) + 0x88))
    {
      *(undefined1 *)(local_64 + 3) = 8;
      cComFreeHandle((int)(char)local_68[3]);
    }
    *local_64 = *local_64 + (short)*(undefined4 *)(param_2 + 0x200);
    break;
  case 0x9b:
    *param_2 = 5;
    param_2[1] = param_1[1];
    *(undefined1 *)(param_2 + 2) = 3;
    *(undefined1 *)((int)param_2 + 5) = 0x9b;
    *(undefined1 *)(param_2 + 3) = 0;
    local_58 = param_1;
    local_54 = param_2;
    snprintf(local_210,0x78,"%s",param_1 + 3);
    iVar3 = mkdir(local_210,0x1ff);
    if (iVar3 == 0) {
      chmod(local_210,0x1ff);
      SetUiUpdate();
    }
    else {
      *(undefined1 *)(local_54 + 2) = 5;
      *(undefined1 *)(local_54 + 3) = 5;
    }
    param_2[0x202] = 7;
    param_2[0x203] = 0;
    break;
  case 0x9c:
    *param_2 = 5;
    param_2[1] = param_1[1];
    *(undefined1 *)(param_2 + 2) = 3;
    *(undefined1 *)((int)param_2 + 5) = 0x9c;
    *(undefined1 *)(param_2 + 3) = 0;
    local_50 = param_1;
    local_4c = param_2;
    snprintf(local_210,0x3c,"%s",param_1 + 3);
    iVar3 = remove(local_210);
    if (iVar3 == 0) {
      SetUiUpdate();
    }
    else {
      *(undefined1 *)(local_4c + 2) = 5;
      *(undefined1 *)(local_4c + 3) = 5;
    }
    param_2[0x202] = 7;
    param_2[0x203] = 0;
    break;
  case 0x9d:
    *param_2 = 5;
    param_2[1] = param_1[1];
    *(undefined1 *)(param_2 + 2) = 3;
    *(undefined1 *)((int)param_2 + 5) = 0x9d;
    *(undefined1 *)(param_2 + 3) = 0;
    for (local_46 = 0; local_46 < 9; local_46 = local_46 + 1) {
      *(undefined1 *)((int)param_2 + local_46 + 9) = 0;
      for (local_45 = 0; local_45 < 8; local_45 = local_45 + 1) {
        if (*(short *)(ComInstance + (uint)local_46 * (uint)local_45 * 0x90 + 0x904) != 0) {
          *(byte *)((int)param_2 + local_46 + 9) =
               *(byte *)((int)param_2 + local_46 + 9) | (byte)(1 << local_45);
        }
      }
    }
    *param_2 = *param_2 + (ushort)local_46;
    *(uint *)(param_2 + 0x202) = local_46 + 7;
    break;
  case 0x9e:
    local_38 = param_1;
    iVar3 = cComFindMailbox((int)param_1 + 7,&local_159);
    if (iVar3 == 1) {
      local_34 = (ushort *)((int)local_38 + (byte)local_38[3] + 7);
      local_3a = *local_34;
      memcpy(ComInstance + (uint)local_159 * 0x138 + 0x8c18,local_34 + 1,(uint)local_3a);
      *(ushort *)(ComInstance + (uint)local_159 * 0x138 + 0x8c12) = local_3a;
      *(short *)(ComInstance + (uint)local_159 * 0x138 + 0x8c16) =
           *(short *)(ComInstance + (uint)local_159 * 0x138 + 0x8c16) + 1;
    }
    break;
  case 0x9f:
    local_2c = param_1;
    local_28 = param_2;
    snprintf(acStack_166,(uint)(byte)param_1[3],"%s",(int)param_1 + 7);
    local_2d = (byte)local_2c[10];
    snprintf(acStack_16d,(uint)local_2d,"%s",(int)local_2c + 0x15);
    if (ComInstance[0xb072] == '\0') {
      cBtSetTrustedDev(acStack_166,acStack_16d,local_2d);
      *(undefined1 *)(local_28 + 3) = 0;
    }
    else {
      *(undefined1 *)(local_28 + 3) = 0xc;
    }
    *local_28 = 0;
    local_28[1] = local_2c[1];
    *(undefined1 *)(local_28 + 2) = 3;
    *(undefined1 *)((int)local_28 + 5) = 0x9f;
    *(undefined1 *)((int)local_28 + 7) = 0xd;
    cBtGetId(local_28 + 4,0xd);
    *(byte *)((int)local_28 + 0x15) = local_2d;
    memcpy(local_28 + 0xb,(void *)((int)local_2c + 0x15),(uint)local_2d);
    *local_28 = (ushort)*(byte *)((int)local_28 + 7) + (ushort)*(byte *)((int)local_28 + 0x15) + 7;
    *(uint *)(param_2 + 0x202) = *local_28 + 2;
    break;
  case 0xa0:
    if (ComInstance[0xb072] == '\0') {
      local_24 = open("/dev/lms_update",2);
      write(local_24,&uStack_16e,1);
      close(local_24);
      system("reboot -d -f -i");
    }
    break;
  case 0xa1:
    *param_2 = 5;
    param_2[1] = param_1[1];
    *(undefined1 *)((int)param_2 + 5) = 0xa1;
    local_20 = param_1;
    local_1c = param_2;
    iVar3 = cBtSetBundleId(param_1 + 3);
    if (iVar3 == 1) {
      *(undefined1 *)(local_1c + 2) = 3;
      *(undefined1 *)(local_1c + 3) = 0;
    }
    else {
      *(undefined1 *)(local_1c + 2) = 5;
      *(undefined1 *)(local_1c + 3) = 9;
    }
    param_2[0x202] = 7;
    param_2[0x203] = 0;
    break;
  case 0xa2:
    *param_2 = 5;
    param_2[1] = param_1[1];
    *(undefined1 *)((int)param_2 + 5) = 0xa2;
    local_18 = param_1;
    local_14 = param_2;
    iVar3 = cBtSetBundleSeedId(param_1 + 3);
    if (iVar3 == 1) {
      *(undefined1 *)(local_14 + 2) = 3;
      *(undefined1 *)(local_14 + 3) = 0;
    }
    else {
      *(undefined1 *)(local_14 + 2) = 5;
      *(undefined1 *)(local_14 + 3) = 9;
    }
    param_2[0x202] = 7;
    param_2[0x203] = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComUpdate @ 00029b94  (2496 bytes) */

void cComUpdate(void)

{
  int iVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  short *__s;
  ushort *__buf;
  byte local_25;
  short local_24;
  byte local_21;
  uint local_20;
  byte local_1a;
  byte local_19;
  size_t local_c;
  
  cDaisyControl();
  for (local_25 = 0; local_25 < 0xb; local_25 = local_25 + 1) {
    iVar4 = (uint)local_25 * 0x498;
    __s = (short *)(ComInstance + iVar4 + 0x2c78);
    iVar1 = (uint)local_25 * 0x414;
    __buf = (ushort *)(ComInstance + iVar1 + 0x5f00);
    local_24 = 0;
    if (ComInstance[iVar4 + 0x3090] == '\0') {
      if ((*(int *)(ComInstance + (local_25 + 0x208) * 4) != 0) && (ComInstance[0xb070] == '\x01'))
      {
        local_24 = (**(code **)(ComInstance + (local_25 + 0x208) * 4))
                             (__buf,*(uint *)(ComInstance + iVar1 + 0x6308) & 0xffff);
      }
      if (local_24 != 0) {
        ComInstance[0xb072] = local_25;
        if (ComInstance[iVar1 + 0x6311] == '\x06') {
          memset(__s,0,0x400);
          if (*__buf == 0) {
            *__s = ComInstance._12_2_ + 1;
            ComInstance[iVar4 + 0x2c7c] = 2;
            memcpy(ComInstance + iVar4 + 0x2c7d,ComInstance + 0x420,ComInstance._12_4_);
            ComInstance[iVar4 + 0x3090] = 1;
          }
          else {
            bVar2 = ComInstance[iVar1 + 0x5f04];
            if (bVar2 == 10) {
              if (local_25 == 0) {
                cDaisyCmd(0x5de10,0x5ab88);
              }
            }
            else if (bVar2 < 0xb) {
              if (bVar2 == 1) {
                if (ComInstance[0xb073] == 0) {
                  ComInstance[0xb073] = 4;
                  cComSystemCommand(__buf,__s);
                  if (ComInstance[iVar1 + 0x6311] != '\a') {
                    ComInstance[iVar4 + 0x3090] = 1;
                    ComInstance[0xb073] = 0;
                  }
                }
              }
              else if (bVar2 < 2) {
                if (bVar2 == 0) {
                  if (ComInstance[0xb073] == 0) {
                    ComInstance[0xb073] = 1;
                    ComInstance[0x81d] = cComDirectCommand(__buf,__s);
                    if (ComInstance[0x81d] == '\0') {
                      ComInstance[iVar4 + 0x3090] = 1;
                      ComInstance[0xb073] = 0;
                    }
                  }
                  else if ((ComInstance[0xb073] & 2) != 0) {
                    *__s = 3;
                    *(undefined2 *)(ComInstance + iVar4 + 0x2c7a) =
                         *(undefined2 *)(ComInstance + iVar1 + 0x5f02);
                    ComInstance[iVar4 + 0x2c7c] = 4;
                    ComInstance[iVar4 + 0x3090] = 1;
                  }
                }
              }
              else if (bVar2 == 3) {
                cComSystemReply(__buf,__s);
              }
              else if (bVar2 == 5) {
                cComSystemReplyError(__buf,__s);
              }
            }
            else if (bVar2 == 0x81) {
              if (ComInstance[0xb073] == 0) {
                ComInstance[0xb073] = 8;
                cComSystemCommand(__buf,__s);
                if (ComInstance[iVar1 + 0x6311] != '\a') {
                  ComInstance[0xb073] = 0;
                }
              }
            }
            else if (bVar2 < 0x82) {
              if ((bVar2 == 0x80) && (ComInstance[0xb073] == 0)) {
                ComInstance[0xb073] = 2;
                ComInstance[0x81d] = cComDirectCommand(__buf,__s);
              }
            }
            else if (bVar2 == 0x8a) {
              if (local_25 == 0) {
                cDaisyCmd(0x5de10,0x5ab88);
              }
            }
            else if (bVar2 == 0x8f) {
              local_21 = 0;
              for (local_20 = *__buf - 7; local_20 < *__buf - 3; local_20 = local_20 + 1) {
                local_21 = *(byte *)((int)__buf + local_20 + 5) & 3 | local_21;
              }
              cDaisySetOwnLayer(local_21);
              local_21 = '\0';
              local_1a = 0;
              local_19 = 1;
              for (local_20 = *__buf - 7; local_20 < *__buf - 3; local_20 = local_20 + 1) {
                cVar3 = *(char *)((int)__buf + local_20 + 5);
                if (cVar3 < '\0') {
                  local_1a = local_1a | local_19;
                }
                local_19 = local_19 << 1;
                uVar5 = cDaisyGetOwnLayer();
                cDaisySetBusyFlags(uVar5,local_21,cVar3);
                local_21 = local_21 + '\x01';
              }
              ResetDelayCounter(local_1a);
              cMotorSetBusyFlags(local_1a);
              *__buf = *__buf - 4;
              ComInstance[0x81d] = cComDirectCommand(__buf,__s);
            }
          }
        }
        else {
          local_c = *(int *)(ComInstance + iVar1 + 0x6300) - *(int *)(ComInstance + iVar1 + 0x6304);
          if (*(uint *)(ComInstance + iVar1 + 0x6308) < local_c) {
            local_c = *(size_t *)(ComInstance + iVar1 + 0x6308);
          }
          else {
            if ((ComInstance[0xb073] & 4) != 0) {
              ComInstance[iVar4 + 0x3090] = 1;
            }
            ComInstance[iVar1 + 0x6311] = 6;
            ComInstance[0xb073] = 0;
          }
          write(*(int *)(*(int *)(ComInstance + iVar1 + 0x630c) + 0x80),__buf,local_c);
          *(size_t *)(*(int *)(ComInstance + iVar1 + 0x630c) + 0x88) =
               *(int *)(*(int *)(ComInstance + iVar1 + 0x630c) + 0x88) + local_c;
          *(size_t *)(ComInstance + iVar1 + 0x6304) =
               *(int *)(ComInstance + iVar1 + 0x6304) + local_c;
          if (*(uint *)(*(int *)(ComInstance + iVar1 + 0x630c) + 0x7c) <=
              *(uint *)(*(int *)(ComInstance + iVar1 + 0x630c) + 0x88)) {
            cComCloseFileHandle(*(int *)(ComInstance + iVar1 + 0x630c) + 0x80);
            chmod(*(char **)(ComInstance + iVar1 + 0x630c),0x1ff);
            cComFreeHandle((int)(char)ComInstance[iVar1 + 0x6310]);
          }
        }
      }
    }
    cComTxUpdate(local_25);
    UsbConUpdate = UsbConUpdate + 1;
    if (14999 < UsbConUpdate) {
      UsbConUpdate = 0;
      cComUsbDeviceConnected = cComCheckUsbCable();
    }
  }
  BtUpdate();
  cWiFiControl();
  return;
}



/* ---------------------------------------------------------------- */
/* cComGetUsbStatus @ 0002a57c  (52 bytes) */

int cComGetUsbStatus(void)

{
  return (int)cComUsbDeviceConnected;
}



/* ---------------------------------------------------------------- */
/* cComTxUpdate @ 0002a5b8  (2632 bytes) */

void cComTxUpdate(byte param_1)

{
  char cVar1;
  int iVar2;
  undefined1 auStack_b4 [120];
  size_t local_3c;
  undefined4 local_38;
  undefined1 *local_34;
  ssize_t local_30;
  short local_2a;
  uint local_28;
  uint local_24;
  int local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  char local_d;
  size_t local_c;
  
  local_34 = ComInstance + (uint)param_1 * 0x498 + 0x2c78;
  iVar2 = cDaisyChained();
  if ((iVar2 == 0) && (param_1 == 0)) {
    iVar2 = GetDaisyPushCounter();
    if (iVar2 == 0x55) {
      if (((local_34[0x418] != '\0') && (ComInstance._2124_4_ != 0)) &&
         (iVar2 = (*(code *)ComInstance._2124_4_)(local_34,*(uint *)(local_34 + 0x404) & 0xffff),
         iVar2 != 0)) {
        local_34[0x418] = 0;
        ResetDaisyPushCounter();
      }
    }
    else {
      iVar2 = GetDaisyPushCounter();
      if (iVar2 == 0) {
        if (local_34[0x418] == '\0') {
          ResetDaisyPushCounter();
        }
        else if ((ComInstance._2124_4_ != 0) &&
                (iVar2 = (*(code *)ComInstance._2124_4_)
                                   (local_34,*(uint *)(local_34 + 0x404) & 0xffff), iVar2 != 0)) {
          local_34[0x418] = 0;
          ResetDaisyPushCounter();
        }
      }
      else if (ComInstance._2124_4_ != 0) {
        local_2a = 0;
        local_2a = cDaisyData(&local_38);
        if ((local_2a != 0) &&
           (iVar2 = (*(code *)ComInstance._2124_4_)(local_38,local_2a), iVar2 != 0)) {
          DecrementDaisyPushCounter();
          cDaisyPushUpStream();
          cDaisyPrepareNext();
        }
      }
    }
  }
  else if ((local_34[0x418] != '\0') &&
          ((*(int *)(ComInstance + (param_1 + 0x212) * 4 + 4) != 0 &&
           (iVar2 = (**(code **)(ComInstance + (param_1 + 0x212) * 4 + 4))
                              (local_34,*(uint *)(local_34 + 0x404) & 0xffff), iVar2 != 0)))) {
    local_34[0x418] = 0;
  }
  if (local_34[0x418] == '\0') {
    cVar1 = local_34[0x416];
    if (cVar1 == '\x02') {
      local_24 = *(int *)(local_34 + 0x400) - *(int *)(local_34 + 0x408);
      if (*(uint *)(local_34 + 0x40c) < local_24) {
        local_30 = read(*(int *)(*(int *)(local_34 + 0x410) + 0x80),local_34,
                        *(size_t *)(local_34 + 0x40c));
        *(int *)(*(int *)(local_34 + 0x410) + 0x88) =
             *(int *)(*(int *)(local_34 + 0x410) + 0x88) + local_30;
        *(int *)(local_34 + 0x408) = *(int *)(local_34 + 0x408) + local_30;
        local_34[0x416] = 2;
      }
      else {
        local_30 = read(*(int *)(*(int *)(local_34 + 0x410) + 0x80),local_34,local_24);
        *(int *)(*(int *)(local_34 + 0x410) + 0x88) =
             *(int *)(*(int *)(local_34 + 0x410) + 0x88) + local_30;
        *(int *)(local_34 + 0x408) = *(int *)(local_34 + 0x408) + local_30;
        if (*(int *)(local_34 + 0x400) == *(int *)(local_34 + 0x408)) {
          local_34[0x416] = 0;
        }
      }
      if (local_30 != 0) {
        local_34[0x418] = 1;
      }
    }
    else if (cVar1 == '\x03') {
      local_20 = *(int *)(*(int *)(local_34 + 0x410) + 0x80);
      local_1c = 0;
      local_d = '\x01';
      if (*(uint *)(local_34 + 0x40c) <
          (uint)(*(int *)(local_34 + 0x400) - *(int *)(local_34 + 0x408))) {
        local_14 = *(uint *)(local_34 + 0x40c);
        local_34[0x416] = 3;
      }
      else {
        local_14 = *(int *)(local_34 + 0x400) - *(int *)(local_34 + 0x408);
        local_34[0x416] = 0;
      }
      *(uint *)(local_34 + 0x404) = local_14;
      if (*(int *)(*(int *)(local_34 + 0x410) + 0x84) != 0) {
        cComGetNameFromScandirList
                  (*(undefined4 *)(*(int *)(*(int *)(local_34 + 0x410) + 0x78) + local_20 * 4),
                   auStack_b4,&local_3c,local_34 + 0x420);
        local_18 = local_3c - *(int *)(*(int *)(local_34 + 0x410) + 0x84);
        if (local_14 < local_18) {
          memcpy(local_34 + local_1c,auStack_b4 + *(int *)(*(int *)(local_34 + 0x410) + 0x84),
                 local_14);
          local_1c = local_1c + local_14;
          *(int *)(*(int *)(local_34 + 0x410) + 0x80) = local_20;
          *(uint *)(*(int *)(local_34 + 0x410) + 0x84) =
               *(int *)(*(int *)(local_34 + 0x410) + 0x84) + local_1c;
          local_d = '\0';
        }
        else {
          memcpy(local_34 + local_1c,auStack_b4 + *(int *)(*(int *)(local_34 + 0x410) + 0x84),
                 local_18);
          local_1c = local_1c + local_18;
          free(*(void **)(*(int *)(*(int *)(local_34 + 0x410) + 0x78) + local_20 * 4));
          if (local_18 == local_14) {
            local_d = '\0';
            *(undefined4 *)(*(int *)(local_34 + 0x410) + 0x84) = 0;
          }
          else {
            local_d = '\x01';
          }
        }
      }
      while (local_d != '\0') {
        local_20 = local_20 + -1;
        cComGetNameFromScandirList
                  (*(undefined4 *)(*(int *)(*(int *)(local_34 + 0x410) + 0x78) + local_20 * 4),
                   auStack_b4,&local_3c,local_34 + 0x420);
        if (local_14 < local_3c + local_1c) {
          local_c = local_14 - local_1c;
          memcpy(local_34 + local_1c,auStack_b4,local_c);
          local_1c = local_1c + local_c;
          *(size_t *)(*(int *)(local_34 + 0x410) + 0x84) = local_c;
          *(int *)(*(int *)(local_34 + 0x410) + 0x80) = local_20;
          local_d = '\0';
        }
        else {
          memcpy(local_34 + local_1c,auStack_b4,local_3c);
          local_1c = local_1c + local_3c;
          free(*(void **)(*(int *)(*(int *)(local_34 + 0x410) + 0x78) + local_20 * 4));
          if (local_14 == local_1c) {
            *(undefined4 *)(*(int *)(local_34 + 0x410) + 0x84) = 0;
            *(int *)(*(int *)(local_34 + 0x410) + 0x80) = local_20;
            local_d = '\0';
          }
        }
      }
      *(uint *)(*(int *)(local_34 + 0x410) + 0x88) =
           *(int *)(*(int *)(local_34 + 0x410) + 0x88) + local_1c;
      *(uint *)(local_34 + 0x408) = *(int *)(local_34 + 0x408) + local_1c;
      if (*(int *)(*(int *)(local_34 + 0x410) + 0x88) == *(int *)(*(int *)(local_34 + 0x410) + 0x7c)
         ) {
        free(*(void **)(*(int *)(local_34 + 0x410) + 0x78));
        cComFreeHandle((int)(char)local_34[0x414]);
      }
      local_34[0x418] = 1;
    }
    else if (cVar1 == '\x01') {
      local_28 = *(int *)(local_34 + 0x400) - *(int *)(local_34 + 0x408);
      if (*(uint *)(local_34 + 0x40c) < local_28) {
        local_30 = read(*(int *)(*(int *)(local_34 + 0x410) + 0x80),local_34,
                        *(size_t *)(local_34 + 0x40c));
        *(int *)(*(int *)(local_34 + 0x410) + 0x88) =
             *(int *)(*(int *)(local_34 + 0x410) + 0x88) + local_30;
        *(int *)(local_34 + 0x408) = *(int *)(local_34 + 0x408) + local_30;
        local_34[0x416] = 1;
      }
      else {
        local_30 = read(*(int *)(*(int *)(local_34 + 0x410) + 0x80),local_34,local_28);
        *(int *)(*(int *)(local_34 + 0x410) + 0x88) =
             *(int *)(*(int *)(local_34 + 0x410) + 0x88) + local_30;
        *(int *)(local_34 + 0x408) = *(int *)(local_34 + 0x408) + local_30;
        if (*(int *)(local_34 + 0x400) == *(int *)(local_34 + 0x408)) {
          local_34[0x416] = 0;
          if (*(uint *)(*(int *)(local_34 + 0x410) + 0x7c) <=
              *(uint *)(*(int *)(local_34 + 0x410) + 0x88)) {
            cComCloseFileHandle(*(int *)(local_34 + 0x410) + 0x80);
            cComFreeHandle((int)(char)local_34[0x414]);
          }
        }
      }
      if (local_30 != 0) {
        local_34[0x418] = 1;
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComFindMailbox @ 0002b00c  (212 bytes) */

bool cComFindMailbox(char *param_1,byte *param_2)

{
  int iVar1;
  byte local_9;
  
  for (local_9 = 0;
      (iVar1 = strcmp(param_1,ComInstance + (uint)local_9 * 0x138 + 0x8bdc), iVar1 != 0 &&
      (local_9 < 0x1e)); local_9 = local_9 + 1) {
  }
  if (local_9 < 0x1e) {
    *param_2 = local_9;
  }
  return local_9 < 0x1e;
}



/* ---------------------------------------------------------------- */
/* cComReady @ 0002b0e8  (380 bytes) */

void cComReady(void)

{
  undefined1 *puVar1;
  byte abStack_25 [9];
  int local_1c;
  undefined1 local_15;
  char *local_14;
  int local_10;
  char local_a;
  byte local_9;
  
  local_1c = 0x100;
  local_10 = GetObjectIp();
  puVar1 = (undefined1 *)PrimParPointer();
  local_15 = *puVar1;
  local_14 = (char *)PrimParPointer();
  if (*local_14 == '\0') {
    if (ComInstance[0xb071] == '\0') {
      local_a = cBtGetHciBusyFlag();
    }
    else {
      local_a = ComInstance[0xb071];
    }
    if (local_a == '\x01') {
      local_1c = 0x1000;
    }
  }
  else {
    local_9 = cBtGetChNo(local_14,abStack_25 + 1);
    if ((local_9 != 0) && (ComInstance[(abStack_25[local_9] + 2) * 0x498 + 0x3090] == '\x01')) {
      local_1c = 0x1000;
    }
  }
  if (local_1c == 0x1000) {
    SetObjectIp(local_10 + -1);
  }
  SetDispatchStatus(local_1c);
  return;
}



/* ---------------------------------------------------------------- */
/* cComTest @ 0002b274  (376 bytes) */

void cComTest(void)

{
  undefined1 *puVar1;
  undefined4 local_24;
  byte abStack_20 [8];
  undefined4 local_18;
  undefined1 local_12;
  undefined1 local_11;
  char *local_10;
  char local_a;
  byte local_9;
  
  local_24 = &__DT_PLTGOT;
  local_18 = 0x8000;
  local_12 = 0;
  puVar1 = (undefined1 *)PrimParPointer();
  local_11 = *puVar1;
  local_10 = (char *)PrimParPointer();
  if (*local_10 == '\0') {
    if (local_24[0x1fb][0xb071] == '\0') {
      local_a = cBtGetHciBusyFlag();
    }
    else {
      local_a = local_24[0x1fb][0xb071];
    }
    if (local_a == '\x01') {
      local_12 = 1;
    }
  }
  else {
    local_9 = cBtGetChNo(local_10,abStack_20);
    if (local_9 != 0) {
      if (local_24[0x1fb][(abStack_20[local_9 - 1] + 2) * 0x498 + 0x3090] == '\x01') {
        local_12 = 1;
      }
    }
  }
  puVar1 = (undefined1 *)PrimParPointer();
  *puVar1 = local_12;
  local_18 = 0x100;
  SetDispatchStatus(0x100);
  return;
}



/* ---------------------------------------------------------------- */
/* cComRead @ 0002b3fc  (220 bytes) */

void cComRead(void)

{
  undefined1 uVar1;
  char *pcVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  
  pcVar2 = (char *)PrimParPointer();
  if (*pcVar2 == '\x0e') {
    PrimParPointer();
    uVar1 = ComInstance[0x81d];
    ComInstance[0x81d] = 0;
    puVar3 = (undefined4 *)PrimParPointer();
    *puVar3 = ComInstance;
    puVar3 = (undefined4 *)PrimParPointer();
    *puVar3 = 0x58330;
    puVar4 = (undefined1 *)PrimParPointer();
    *puVar4 = uVar1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComWrite @ 0002b4e0  (592 bytes) */

void cComWrite(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  void *__src;
  ushort *puVar7;
  
  pcVar3 = (char *)PrimParPointer();
  if (*pcVar3 == '\x0e') {
    ComInstance[0xb070] = 1;
    piVar4 = (int *)PrimParPointer();
    iVar6 = *piVar4;
    puVar5 = (undefined4 *)PrimParPointer();
    __src = (void *)*puVar5;
    pcVar3 = (char *)PrimParPointer();
    cVar1 = *pcVar3;
    if ((ComInstance[0xb073] & 1) != 0) {
      iVar2 = (uint)ComInstance[0xb072] * 0x498;
      puVar7 = (ushort *)(ComInstance + iVar2 + 0x2c78);
      *puVar7 = *puVar7 + (short)*(undefined4 *)(iVar6 + 0xc);
      if (cVar1 == '\0') {
        ComInstance[iVar2 + 0x2c7c] = 2;
      }
      else {
        ComInstance[iVar2 + 0x2c7c] = 4;
      }
      memcpy(ComInstance + iVar2 + 0x2c7d,__src,*(size_t *)(iVar6 + 0xc));
      ComInstance[(uint)ComInstance[0xb072] * 0x498 + 0x3090] = 1;
      *(uint *)(ComInstance + (uint)ComInstance[0xb072] * 0x498 + 0x307c) = *puVar7 + 2;
    }
    ComInstance[0xb073] = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComReadData @ 0002b74c  (76 bytes) */

void cComReadData(void)

{
  PrimParPointer();
  PrimParPointer();
  PrimParPointer();
  PrimParPointer();
  return;
}



/* ---------------------------------------------------------------- */
/* cComWriteData @ 0002b798  (76 bytes) */

void cComWriteData(void)

{
  PrimParPointer();
  PrimParPointer();
  PrimParPointer();
  PrimParPointer();
  return;
}



/* ---------------------------------------------------------------- */
/* cComOpenMailBox @ 0002b7e4  (612 bytes) */

void cComOpenMailBox(void)

{
  char cVar1;
  undefined1 uVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined4 local_18;
  
  local_18 = 0x8000;
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  uVar4 = PrimParPointer();
  puVar5 = (undefined1 *)PrimParPointer();
  uVar2 = *puVar5;
  PrimParPointer();
  PrimParPointer();
  if (ComInstance[cVar1 * 0x138 + 0x8c0e] != '\0') {
    snprintf(ComInstance + cVar1 * 0x138 + 0x8bdc,0x32,"%s",uVar4);
    memset(ComInstance + cVar1 * 0x138 + 0x8c18,0,0xfa);
    ComInstance[cVar1 * 0x138 + 0x8c10] = uVar2;
    ComInstance[cVar1 * 0x138 + 0x8c0e] = 0;
    *(undefined2 *)(ComInstance + cVar1 * 0x138 + 0x8c14) = 0;
    *(undefined2 *)(ComInstance + cVar1 * 0x138 + 0x8c16) = 0;
    local_18 = 0x100;
  }
  SetDispatchStatus(local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* cComWriteMailBox @ 0002ba5c  (1476 bytes) */

void cComWriteMailBox(void)

{
  undefined1 *puVar1;
  char *pcVar2;
  undefined2 *puVar3;
  undefined4 *puVar4;
  short *psVar5;
  int iVar6;
  size_t sVar7;
  uint uVar8;
  size_t *local_14c;
  char acStack_148 [8];
  char acStack_140 [252];
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_39;
  char *local_38;
  undefined1 local_33;
  char local_32;
  byte local_31;
  byte local_30;
  byte local_2f;
  ushort local_2e;
  ushort *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  size_t *local_20;
  undefined2 local_1a;
  size_t local_18;
  short local_12;
  
  local_44 = 0x8000;
  local_2e = 0;
  local_40 = PrimParPointer();
  puVar1 = (undefined1 *)PrimParPointer();
  local_39 = *puVar1;
  local_38 = (char *)PrimParPointer();
  puVar1 = (undefined1 *)PrimParPointer();
  local_33 = *puVar1;
  pcVar2 = (char *)PrimParPointer();
  local_32 = *pcVar2;
  for (local_2f = 0; (int)(uint)local_2f < (int)local_32; local_2f = local_2f + 1) {
    switch(local_33) {
    case 0:
      uVar8 = (uint)local_2f;
      pcVar2 = (char *)PrimParPointer();
      acStack_140[uVar8] = *pcVar2;
      local_2e = local_2e + 1;
      break;
    case 1:
      uVar8 = (uint)local_2f;
      puVar3 = (undefined2 *)PrimParPointer();
      *(undefined2 *)(acStack_140 + uVar8 * 2) = *puVar3;
      local_2e = local_2e + 2;
      break;
    case 2:
      uVar8 = (uint)local_2f;
      puVar4 = (undefined4 *)PrimParPointer();
      *(undefined4 *)(acStack_140 + uVar8 * 4) = *puVar4;
      local_2e = local_2e + 4;
      break;
    case 3:
      uVar8 = (uint)local_2f;
      puVar4 = (undefined4 *)PrimParPointer();
      *(undefined4 *)(acStack_140 + uVar8 * 4) = *puVar4;
      local_2e = local_2e + 4;
      break;
    case 4:
      local_24 = PrimParPointer();
      iVar6 = snprintf(acStack_140,0xfa,"%s",local_24);
      local_2e = (short)iVar6 + 1;
      break;
    case 5:
      local_1a = CurrentProgramId();
      psVar5 = (short *)PrimParPointer();
      local_12 = *psVar5;
      iVar6 = cMemoryGetPointer(local_1a,(int)local_12,&local_14c);
      if (iVar6 == 0) {
        local_20 = local_14c;
        local_18 = *local_14c;
      }
      else {
        local_18 = 0;
      }
      if (0xfa < (int)local_18) {
        local_18 = 0xfa;
      }
      memcpy(acStack_140,local_20 + 3,local_18);
      local_2e = (ushort)local_18;
    }
  }
  local_31 = cBtGetChNo(local_40,acStack_148);
  for (local_2f = 0; local_2f < local_31; local_2f = local_2f + 1) {
    local_30 = acStack_148[local_2f] + 2;
    if ((ComInstance[(uint)local_30 * 0x498 + 0x3090] == '\0') &&
       (ComInstance[(uint)local_30 * 0x498 + 0x308e] == '\0')) {
      iVar6 = (uint)local_30 * 0x498;
      local_2c = (ushort *)(ComInstance + iVar6 + 0x2c78);
      *local_2c = 5;
      *(undefined2 *)(ComInstance + iVar6 + 0x2c7a) = 1;
      ComInstance[iVar6 + 0x2c7c] = 0x81;
      ComInstance[iVar6 + 0x2c7d] = 0x9e;
      sVar7 = strlen(local_38);
      *(char *)(local_2c + 3) = (char)sVar7 + '\x01';
      snprintf((char *)((int)local_2c + 7),(uint)(byte)local_2c[3],"%s",local_38);
      *local_2c = *local_2c + (ushort)(byte)local_2c[3];
      local_28 = (undefined1 *)((uint)local_30 * 0x498 + *local_2c + 0x5ab8a);
      *local_28 = (char)local_2e;
      local_28[1] = (char)(local_2e >> 8);
      memcpy(local_28 + 2,acStack_140,(uint)local_2e);
      *local_2c = *local_2c + local_2e + 2;
      *(uint *)(ComInstance + (uint)local_30 * 0x498 + 0x307c) = *local_2c + 2;
      ComInstance[(uint)local_30 * 0x498 + 0x3090] = 1;
    }
  }
  local_44 = 0x100;
  SetDispatchStatus(0x100);
  return;
}



/* ---------------------------------------------------------------- */
/* cComReadMailBox @ 0002c03c  (1472 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cComReadMailBox(void)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  undefined1 *puVar4;
  undefined2 *puVar5;
  undefined4 *puVar6;
  short *psVar7;
  uint __n;
  byte local_1d;
  char *local_1c;
  void *local_10;
  
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  PrimParPointer();
  pcVar3 = (char *)PrimParPointer();
  cVar2 = *pcVar3;
  if (ComInstance[cVar1 * 0x138 + 0x8c0e] == '\0') {
    for (local_1d = 0; (int)(uint)local_1d < (int)cVar2; local_1d = local_1d + 1) {
      switch(ComInstance[cVar1 * 0x138 + 0x8c10]) {
      case 0:
        puVar4 = (undefined1 *)PrimParPointer();
        *puVar4 = *(undefined1 *)(cVar1 * 0x138 + 0x60b28 + (uint)local_1d);
        break;
      case 1:
        puVar5 = (undefined2 *)PrimParPointer();
        *puVar5 = *(undefined2 *)(cVar1 * 0x138 + 0x60b28 + (uint)local_1d * 2);
        break;
      case 2:
        puVar6 = (undefined4 *)PrimParPointer();
        *puVar6 = *(undefined4 *)(cVar1 * 0x138 + 0x60b28 + (uint)local_1d * 4);
        break;
      case 3:
        puVar6 = (undefined4 *)PrimParPointer();
        *puVar6 = *(undefined4 *)(cVar1 * 0x138 + 0x60b28 + (uint)local_1d * 4);
        break;
      case 4:
        local_1c = (char *)PrimParPointer();
        if ((-1 < _DAT_00065924) && (*(short *)(ComInstance + cVar1 * 0x138 + 0x8c12) != 0)) {
          local_1c = (char *)VmMemoryResize((int)_DAT_00065924,
                                            *(short *)(ComInstance + cVar1 * 0x138 + 0x8c12));
        }
        if (local_1c != (char *)0x0) {
          snprintf(local_1c,0xfa,"%s",cVar1 * 0x138 + 0x60b28);
        }
        break;
      case 5:
        psVar7 = (short *)PrimParPointer();
        __n = (uint)*(ushort *)(ComInstance + cVar1 * 0x138 + 0x8c12);
        if (__n != 0) {
          local_10 = (void *)VmMemoryResize((int)*psVar7,__n);
        }
        if (local_10 != (void *)0x0) {
          memcpy(local_10,(void *)(cVar1 * 0x138 + 0x60b28 + (uint)local_1d),__n);
        }
        *(undefined2 *)(ComInstance + cVar1 * 0x138 + 0x8c12) = 0;
      }
    }
    if (*(short *)(ComInstance + cVar1 * 0x138 + 0x8c16) !=
        *(short *)(ComInstance + cVar1 * 0x138 + 0x8c14)) {
      *(short *)(ComInstance + cVar1 * 0x138 + 0x8c14) =
           *(short *)(ComInstance + cVar1 * 0x138 + 0x8c14) + 1;
    }
  }
  SetDispatchStatus(0x100);
  return;
}



/* ---------------------------------------------------------------- */
/* cComTestMailBox @ 0002c618  (216 bytes) */

void cComTestMailBox(void)

{
  short sVar1;
  short sVar2;
  char *pcVar3;
  undefined4 uVar4;
  
  pcVar3 = (char *)PrimParPointer();
  sVar1 = *(short *)(ComInstance + *pcVar3 * 0x138 + 0x8c16);
  sVar2 = *(short *)(ComInstance + *pcVar3 * 0x138 + 0x8c14);
  uVar4 = PrimParPointer();
  *(bool *)uVar4 = sVar1 == sVar2;
  SetDispatchStatus(0x100);
  return;
}



/* ---------------------------------------------------------------- */
/* cComReadyMailBox @ 0002c6fc  (220 bytes) */

void cComReadyMailBox(void)

{
  int iVar1;
  char *pcVar2;
  int local_1c;
  
  local_1c = 0x100;
  iVar1 = GetObjectIp();
  pcVar2 = (char *)PrimParPointer();
  if (*(short *)(ComInstance + *pcVar2 * 0x138 + 0x8c16) ==
      *(short *)(ComInstance + *pcVar2 * 0x138 + 0x8c14)) {
    local_1c = 0x1000;
  }
  if (local_1c == 0x1000) {
    SetObjectIp(iVar1 + -1);
  }
  SetDispatchStatus(local_1c);
  return;
}



/* ---------------------------------------------------------------- */
/* cComCloseMailBox @ 0002c7e4  (116 bytes) */

void cComCloseMailBox(void)

{
  char *pcVar1;
  
  pcVar1 = (char *)PrimParPointer();
  ComInstance[*pcVar1 * 0x138 + 0x8c0e] = 2;
  SetDispatchStatus(0x100);
  return;
}



/* ---------------------------------------------------------------- */
/* cComWriteFile @ 0002c864  (572 bytes) */

void cComWriteFile(void)

{
  char *pcVar1;
  byte *pbVar2;
  DIR *pDVar3;
  int iVar4;
  undefined1 auStack_a3 [119];
  byte local_2c [8];
  int local_24;
  undefined4 local_20;
  char local_19;
  undefined4 local_18;
  char *local_14;
  byte local_d;
  int local_c;
  
  local_20 = 0x8000;
  pcVar1 = (char *)PrimParPointer();
  local_19 = *pcVar1;
  local_18 = PrimParPointer();
  local_14 = (char *)PrimParPointer();
  pbVar2 = (byte *)PrimParPointer();
  local_d = *pbVar2;
  if ((local_19 != '\x01') && (local_19 == '\x02')) {
    cBtGetChNo(local_18,local_2c);
    local_2c[0] = local_2c[0] + 2;
    iVar4 = (uint)local_2c[0] * 0x498;
    local_24 = iVar4 + 0x5ab88;
    local_c = local_24;
    if ((local_d & 0xf) == 1) {
      ComInstance[iVar4 + 0x308e] = 4;
      snprintf(ComInstance + iVar4 + 0x3098,0x77,"%s",local_14);
      strcat((char *)(local_24 + 0x420),"/");
      pDVar3 = opendir(local_14);
      *(DIR **)(local_24 + 0x41c) = pDVar3;
      iVar4 = cComGetNxtFile(*(undefined4 *)(local_24 + 0x41c),auStack_a3);
      if (iVar4 == 0) {
        ComInstance[0xb071] = 0;
      }
      else {
        ComInstance[0xb071] = 1;
        cComCreateBeginDl(local_24,auStack_a3);
      }
      local_20 = 0x100;
    }
    else {
      ComInstance[iVar4 + 0x308e] = 5;
      ComInstance[iVar4 + 0x3098] = 0;
      ComInstance[0xb071] = 1;
      cComCreateBeginDl(local_24,local_14);
      local_20 = 0x100;
    }
  }
  SetDispatchStatus(local_20);
  return;
}



/* ---------------------------------------------------------------- */
/* cComGet @ 0002cab8  (4428 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cComGet(void)

{
  ulonglong uVar1;
  undefined1 *puVar2;
  char *pcVar3;
  int iVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  undefined1 local_35;
  undefined1 local_34;
  undefined1 local_33;
  undefined1 local_32;
  undefined1 local_31;
  undefined4 local_30;
  undefined1 local_2c;
  char local_2b;
  char local_2a;
  char local_29;
  char *local_28;
  char local_21;
  char *local_20;
  undefined1 local_1a;
  undefined1 local_19;
  char *local_18;
  char *local_14;
  undefined1 local_d;
  byte local_c;
  undefined1 local_b;
  byte local_a;
  char local_9;
  
  local_30 = 0x8000;
  puVar2 = (undefined1 *)PrimParPointer();
  local_2c = *puVar2;
  switch(local_2c) {
  case 1:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    local_31 = 0;
    if (local_2b == '\x02') {
      iVar4 = BtGetOnOff(&local_31);
      if (iVar4 != 2) {
        local_30 = 0x100;
      }
    }
    else if (local_2b == '\x03') {
      iVar4 = cWiFiGetOnStatus();
      if (iVar4 == 0) {
        local_31 = 1;
      }
      local_30 = 0x100;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_31;
    break;
  case 2:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    if (local_2b < '\x04') {
      local_d = BtGetVisibility();
      local_30 = 0x100;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_d;
    break;
  case 3:
    break;
  case 4:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_2a = *pcVar3;
    local_29 = '\0';
    if (local_2b == '\x02') {
      if (ComInstance[0xb071] == '\0') {
        local_29 = cBtGetHciBusyFlag();
      }
      else {
        local_29 = ComInstance[0xb071];
      }
      local_30 = 0x100;
    }
    else if (local_2b == '\x03') {
      local_29 = cWiFiGetStatus();
      local_30 = 0x100;
    }
    pcVar3 = (char *)PrimParPointer();
    *pcVar3 = local_29;
    break;
  case 5:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    local_28 = (char *)PrimParPointer();
    pcVar3 = (char *)PrimParPointer();
    local_21 = *pcVar3;
    local_20 = (char *)PrimParPointer();
    snprintf(local_20,(int)local_21,"%s",&DAT_0003ed94);
    local_30 = 0x100;
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    local_1a = 0;
    if (local_2b == '\x02') {
      local_1a = cBtGetNoOfSearchListEntries();
      local_30 = 0x100;
    }
    else if (local_2b == '\x03') {
      local_1a = cWiFiGetApListSize();
      local_30 = 0x100;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_1a;
    break;
  case 9:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_2a = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_21 = *pcVar3;
    local_28 = (char *)PrimParPointer();
    if (-1 < _DAT_00065924) {
      if (local_21 == -1) {
        local_21 = 'x';
      }
      local_28 = (char *)VmMemoryResize((int)_DAT_00065924,(int)local_21);
    }
    if (local_2b == '\x02') {
      local_33 = 0;
      local_34 = 0;
      local_35 = 6;
      local_19 = 1;
      if (local_28 != (char *)0x0) {
        cBtGetSearchListEntry(local_2a,&local_34,&local_35,&local_33,local_28,(int)local_21);
      }
      local_30 = 0x100;
    }
    else if (local_2b == '\x03') {
      local_33 = 0;
      local_34 = 0;
      local_35 = 0;
      local_19 = 0;
      if (local_28 != (char *)0x0) {
        cWiFiGetName(local_28,(int)local_2a,local_21);
        local_c = cWiFiGetFlags((int)local_2a);
        if ((local_c & 1) != 0) {
          local_19 = 1;
        }
        if ((local_c & 2) != 0) {
          local_34 = 1;
        }
        if ((local_c & 8) != 0) {
          local_33 = 1;
        }
        if ((local_c & 4) != 0) {
          local_35 = 1;
        }
      }
      local_30 = 0x100;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_33;
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_34;
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_35;
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_19;
    break;
  case 10:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    local_1a = 0;
    if ((local_2b != '\x01') && (local_2b == '\x02')) {
      local_1a = cBtGetNoOfDevListEntries();
      local_30 = 0x100;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_1a;
    break;
  case 0xb:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_2a = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_21 = *pcVar3;
    uVar5 = PrimParPointer();
    local_28 = (char *)uVar5;
    if (-1 < _DAT_00065924) {
      if (local_21 == -1) {
        local_21 = 'x';
      }
      uVar5 = VmMemoryResize((int)_DAT_00065924,(int)local_21);
    }
    local_28 = (char *)uVar5;
    iVar4 = (int)local_2b;
    uVar1 = CONCAT44(iVar4,local_28);
    if (iVar4 == 2) {
      local_33 = 1;
      local_34 = 0;
      local_35 = 6;
      if (local_28 != (char *)0x0) {
        uVar6 = cBtGetDevListEntry(local_2a,&local_34,&local_35,local_28,(int)local_21);
        uVar5 = CONCAT44((int)((ulonglong)uVar6 >> 0x20),local_28);
        local_28 = (char *)uVar6;
      }
      local_30 = 0x100;
      pcVar3 = local_28;
      uVar1 = uVar5;
    }
    else {
      pcVar3 = local_28;
      if (iVar4 == 3) {
        local_33 = 0;
        local_34 = 0;
        local_35 = 0;
        if (local_28 != (char *)0x0) {
          cWiFiGetName(local_28,(int)local_2a,local_21);
          uVar5 = cWiFiGetFlags((int)local_2a);
          local_b = (undefined1)uVar5;
          if ((uVar5 & 2) != 0) {
            local_34 = 1;
          }
          if ((uVar5 & 8) != 0) {
            local_33 = 1;
          }
          if ((uVar5 & 4) != 0) {
            local_35 = 1;
          }
        }
        local_30 = 0x100;
        pcVar3 = (char *)(int)uVar5;
        uVar1 = CONCAT44((int)(uVar5 >> 0x20),local_28);
      }
    }
    local_28 = (char *)uVar1;
    puVar2 = (undefined1 *)PrimParPointer(pcVar3,(int)(uVar1 >> 0x20));
    *puVar2 = local_33;
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_34;
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_35;
    break;
  case 0xc:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_21 = *pcVar3;
    local_28 = (char *)PrimParPointer();
    if ((local_2b != '\x01') && (local_2b == '\x02')) {
      if (-1 < _DAT_00065924) {
        if (local_21 == -1) {
          local_21 = '\r';
        }
        local_28 = (char *)VmMemoryResize((int)_DAT_00065924,(int)local_21);
      }
      if (local_28 != (char *)0x0) {
        cBtGetId(local_28,local_21);
      }
      local_30 = 0x100;
    }
    break;
  case 0xd:
    pcVar3 = (char *)PrimParPointer();
    local_21 = *pcVar3;
    local_28 = (char *)PrimParPointer();
    if (-1 < _DAT_00065924) {
      if (local_21 == -1) {
        local_21 = 'x';
      }
      local_28 = (char *)VmMemoryResize((int)_DAT_00065924,(int)local_21);
    }
    if (local_28 != (char *)0x0) {
      snprintf(local_28,(int)local_21,"%s",0x62f84);
    }
    local_30 = 0x100;
    break;
  case 0xe:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_21 = *pcVar3;
    local_9 = 'x';
    local_28 = (char *)PrimParPointer();
    if (-1 < _DAT_00065924) {
      if (local_21 == -1) {
        local_21 = local_9;
      }
      local_28 = (char *)VmMemoryResize((int)_DAT_00065924,(int)local_21);
    }
    local_18 = (char *)PrimParPointer();
    if (-1 < _DAT_00065924) {
      if (local_21 == -1) {
        local_21 = local_9;
      }
      local_18 = (char *)VmMemoryResize((int)_DAT_00065924,(int)local_21);
    }
    local_14 = (char *)PrimParPointer();
    if (-1 < _DAT_00065924) {
      if (local_21 == -1) {
        local_21 = local_9;
      }
      local_14 = (char *)VmMemoryResize((int)_DAT_00065924,(int)local_21);
    }
    if ((((local_2b != '\x02') && (local_2b == '\x03')) && (local_28 != (char *)0x0)) &&
       ((local_18 != (char *)0x0 && (local_14 != (char *)0x0)))) {
      iVar4 = cWiFiGetOnStatus();
      if (iVar4 == 0) {
        local_a = cWiFiGetFlags(0);
        if ((local_a & 2) == 0) {
          cWiFiGetMyMacAddr(local_18);
          snprintf(local_28,(int)local_21,"%s",&DAT_0003ed9c);
          snprintf(local_14,3,"%s",&DAT_0003eda4);
        }
        else {
          cWiFiGetIpAddr(local_14);
          cWiFiGetMyMacAddr(local_18);
          cWiFiGetName(local_28,0,local_21);
        }
      }
      else {
        snprintf(local_18,3,"%s",&DAT_0003eda4);
        snprintf(local_28,(int)local_21,"%s",&DAT_0003ed9c);
        snprintf(local_14,3,"%s",&DAT_0003eda4);
      }
    }
    local_30 = 0x100;
    break;
  case 0xf:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    local_29 = '\0';
    if (local_2b == '\x02') {
      local_29 = '\x01';
    }
    else if (local_2b == '\x03') {
      iVar4 = cWiFiKnownDongleAttached();
      if (iVar4 == 0) {
        local_29 = '\x01';
      }
    }
    else if (local_2b == '\x01') {
      local_29 = '\x01';
    }
    pcVar3 = (char *)PrimParPointer();
    *pcVar3 = local_29;
    local_30 = 0x100;
    break;
  case 0x10:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_2a = *pcVar3;
    local_35 = 0;
    if ((local_2b != '\x02') && (local_2b == '\x03')) {
      local_30 = 0x100;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_35;
    break;
  case 0x11:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    local_1a = 0;
    if (local_2b == '\x02') {
      local_1a = cBtGetNoOfConnListEntries();
      local_30 = 0x100;
    }
    else if (local_2b == '\x03') {
      local_30 = 0x100;
    }
    else if (local_2b == '\x01') {
      local_30 = 0x100;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_1a;
    break;
  case 0x12:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_2a = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_21 = *pcVar3;
    local_28 = (char *)PrimParPointer();
    if (-1 < _DAT_00065924) {
      if (local_21 == -1) {
        local_21 = 'x';
      }
      local_28 = (char *)VmMemoryResize((int)_DAT_00065924,(int)local_21);
    }
    if (local_2b == '\x02') {
      if (local_28 != (char *)0x0) {
        cBtGetConnListEntry(local_2a,local_28,(int)local_21,&local_35);
        puVar2 = (undefined1 *)PrimParPointer();
        *puVar2 = local_35;
      }
      local_30 = 0x100;
    }
    else if (local_2b == '\x03') {
      local_30 = 0x100;
    }
    else if (local_2b == '\x01') {
      local_30 = 0x100;
    }
    break;
  case 0x13:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_21 = *pcVar3;
    local_28 = (char *)PrimParPointer();
    if (-1 < _DAT_00065924) {
      if (local_21 == -1) {
        local_21 = 'x';
      }
      local_28 = (char *)VmMemoryResize((int)_DAT_00065924,(int)local_21);
    }
    if ((local_2b != '\x01') && (local_2b == '\x02')) {
      if (local_28 != (char *)0x0) {
        cBtGetIncoming(local_28,&local_35,local_21);
      }
      puVar2 = (undefined1 *)PrimParPointer();
      *puVar2 = local_35;
      local_30 = 0x100;
    }
    break;
  case 0x14:
    pcVar3 = (char *)PrimParPointer();
    local_2b = *pcVar3;
    local_32 = 0;
    if ((local_2b == '\x02') && (iVar4 = BtGetMode2(&local_32), iVar4 != 2)) {
      local_30 = 0x100;
    }
    puVar2 = (undefined1 *)PrimParPointer();
    *puVar2 = local_32;
  }
  SetDispatchStatus(local_30);
  return;
}



/* ---------------------------------------------------------------- */
/* cComSet @ 0002dc2c  (2056 bytes) */

void cComSet(void)

{
  undefined1 *puVar1;
  char *pcVar2;
  int iVar3;
  size_t sVar4;
  undefined4 uVar5;
  undefined4 local_30;
  undefined1 local_2a;
  char local_29;
  undefined4 local_28;
  undefined1 local_22;
  char local_21;
  char local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  char local_1d;
  char *local_1c;
  undefined4 local_18;
  char local_14;
  char local_13;
  undefined1 local_12;
  byte local_11;
  FILE *local_10;
  undefined1 local_9;
  
  local_28 = 0x8000;
  puVar1 = (undefined1 *)PrimParPointer();
  local_22 = *puVar1;
  switch(local_22) {
  case 1:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    pcVar2 = (char *)PrimParPointer();
    local_20 = *pcVar2;
    if (local_21 == '\x02') {
      iVar3 = BtSetOnOff(local_20);
      if (iVar3 != 2) {
        local_28 = 0x100;
      }
    }
    else if (local_21 == '\x03') {
      if (local_20 == '\0') {
        iVar3 = cWiFiTurnOff();
        if (iVar3 != 2) {
          local_28 = 0x100;
        }
      }
      else {
        iVar3 = cWiFiTurnOn();
        if (iVar3 != 2) {
          local_28 = 0x100;
        }
      }
    }
    break;
  case 2:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    puVar1 = (undefined1 *)PrimParPointer();
    local_1e = *puVar1;
    local_28 = 0x100;
    if (((local_21 != '\x01') && (local_21 == '\x02')) &&
       (iVar3 = BtSetVisibility(local_1e), iVar3 != 2)) {
      local_28 = 0x100;
    }
    break;
  case 3:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    pcVar2 = (char *)PrimParPointer();
    local_1d = *pcVar2;
    if (local_21 == '\x02') {
      if (local_1d == '\0') {
        iVar3 = BtStopScan();
        if (iVar3 != 2) {
          local_28 = 0x100;
        }
      }
      else {
        iVar3 = BtStartScan();
        if (iVar3 != 2) {
          local_28 = 0x100;
        }
      }
    }
    else if (((local_21 == '\x03') && (local_1d != '\0')) && (iVar3 = cWiFiScanForAPs(), iVar3 != 2)
            ) {
      local_28 = 0x100;
    }
    break;
  case 4:
    break;
  case 5:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    local_1c = (char *)PrimParPointer();
    local_18 = PrimParPointer();
    if (local_21 == '\x02') {
      iVar3 = cBtSetPin(local_18);
      if (iVar3 != 2) {
        local_28 = 0x100;
      }
    }
    else if ((local_21 == '\x03') && (iVar3 = cWiFiGetIndexFromName(local_1c,&local_29), iVar3 == 0)
            ) {
      cWiFiMakePsk(local_1c,local_18,(int)local_29);
      local_28 = 0x100;
    }
    break;
  case 6:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    puVar1 = (undefined1 *)PrimParPointer();
    local_12 = *puVar1;
    if ((local_21 == '\x02') && (iVar3 = cBtSetPasskey(local_12), iVar3 != 2)) {
      local_28 = 0x100;
    }
    break;
  case 7:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    local_1c = (char *)PrimParPointer();
    pcVar2 = (char *)PrimParPointer();
    local_14 = *pcVar2;
    if (local_21 == '\x02') {
      if (local_14 == '\0') {
        iVar3 = cBtDisconnect(local_1c);
        if (iVar3 != 2) {
          local_28 = 0x100;
        }
      }
      else {
        iVar3 = cBtConnect(local_1c);
        if (iVar3 != 2) {
          local_28 = 0x100;
        }
      }
    }
    else if (((local_21 == '\x03') && (local_14 != '\0')) &&
            (iVar3 = cWiFiGetIndexFromName(local_1c,&local_29), iVar3 == 0)) {
      cWiFiConnectToAp((int)local_29);
      local_28 = 0x100;
    }
    break;
  case 8:
    local_2a = 10;
    local_1c = (char *)PrimParPointer();
    sVar4 = strlen(local_1c);
    local_11 = (byte)sVar4;
    iVar3 = ValidateString(local_1c,1);
    if (((iVar3 == 0) && (sVar4 = strlen(local_1c), sVar4 < 0x77)) &&
       (iVar3 = cBtSetName(local_1c,local_11 + 1), iVar3 != 2)) {
      local_10 = fopen("./settings/BrickName","w");
      if (local_10 != (FILE *)0x0) {
        fwrite(local_1c,1,local_11 + 1,local_10);
        fwrite(&local_2a,1,1,local_10);
        fclose(local_10);
      }
      snprintf(ComInstance + 0xb074,0x78,"%s",local_1c);
      sethostname(local_1c,local_11 + 1);
      local_28 = 0x100;
    }
    break;
  case 9:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    pcVar2 = (char *)PrimParPointer();
    local_29 = *pcVar2;
    if ((local_21 != '\x02') && (local_21 == '\x03')) {
      cWiFiMoveUpInList((int)local_29);
      local_28 = 0x100;
    }
    break;
  case 10:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    pcVar2 = (char *)PrimParPointer();
    local_29 = *pcVar2;
    if ((local_21 != '\x02') && (local_21 == '\x03')) {
      cWiFiMoveDownInList((int)local_29);
      local_28 = 0x100;
    }
    break;
  case 0xb:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    local_1c = (char *)PrimParPointer();
    pcVar2 = (char *)PrimParPointer();
    local_13 = *pcVar2;
    if ((local_21 != '\x02') && (local_21 == '\x03')) {
      if (local_13 == '\0') {
        uVar5 = cWiFiGetApListSize();
        cWiFiSetEncryptToNone(uVar5);
      }
      else {
        local_30 = 0;
        cWiFiGetIndexFromName(local_1c,&local_30);
        cWiFiSetEncryptToWpa2(local_30);
      }
      local_28 = 0x100;
    }
    break;
  case 0xc:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    local_1c = (char *)PrimParPointer();
    if ((local_21 != '\x02') && (local_21 == '\x03')) {
      local_9 = cWiFiGetApListSize();
      cWiFiSetName(local_1c,local_9);
      cWiFiIncApListSize();
      local_28 = 0x100;
    }
    break;
  case 0xd:
    pcVar2 = (char *)PrimParPointer();
    local_21 = *pcVar2;
    puVar1 = (undefined1 *)PrimParPointer();
    local_1f = *puVar1;
    if ((local_21 == '\x02') && (iVar3 = BtSetMode2(local_1f), iVar3 != 2)) {
      local_28 = 0x100;
    }
  }
  SetDispatchStatus(local_28);
  return;
}



/* ---------------------------------------------------------------- */
/* cComRemove @ 0002e44c  (176 bytes) */

void cComRemove(void)

{
  char *pcVar1;
  undefined1 local_15;
  undefined4 local_14;
  char local_d;
  undefined4 local_c;
  
  local_14 = 0x8000;
  pcVar1 = (char *)PrimParPointer();
  local_d = *pcVar1;
  local_c = PrimParPointer();
  if (local_d == '\x02') {
    cBtDeleteFavourItem(local_c);
  }
  else if (local_d == '\x03') {
    cWiFiGetIndexFromName(local_c,&local_15);
    cWiFiDeleteAsKnown(local_15);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cComGetBtStatus @ 0002e4fc  (24 bytes) */

undefined4 cComGetBtStatus(void)

{
  undefined4 uVar1;
  
  uVar1 = cBtGetStatus();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cComGetWifiStatus @ 0002e514  (132 bytes) */

byte cComGetWifiStatus(void)

{
  int iVar1;
  undefined1 auStack_1a [16];
  byte local_a;
  byte local_9;
  
  local_9 = 0;
  iVar1 = cWiFiGetOnStatus();
  if (iVar1 == 0) {
    local_9 = local_9 | 3;
    local_a = cWiFiGetFlags(0);
    if (((local_a & 2) != 0) && (iVar1 = cWiFiGetIpAddr(auStack_1a), iVar1 == 0)) {
      local_9 = local_9 | 4;
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cComGetBrickName @ 0002e598  (88 bytes) */

void cComGetBrickName(char param_1,char *param_2)

{
  snprintf(param_2,(int)param_1,"%s",0x62f84);
  return;
}



/* ---------------------------------------------------------------- */
/* cComGetEvent @ 0002e600  (32 bytes) */

int cComGetEvent(void)

{
  char cVar1;
  
  cVar1 = cBtGetEvent();
  return (int)cVar1;
}



/* ---------------------------------------------------------------- */
/* SetUnlocked @ 0002e620  (52 bytes) */

void SetUnlocked(undefined4 param_1)

{
  Unlocked = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetUnlocked @ 0002e65c  (44 bytes) */

undefined4 GetUnlocked(void)

{
  return Unlocked;
}



/* ---------------------------------------------------------------- */
/* SetSlaveUnlocked @ 0002e690  (52 bytes) */

void SetSlaveUnlocked(undefined4 param_1)

{
  SlaveUnlocked = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* GetSlaveUnlocked @ 0002e6cc  (44 bytes) */

undefined4 GetSlaveUnlocked(void)

{
  return SlaveUnlocked;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetLastWriteState @ 0002e700  (44 bytes) */

undefined4 cDaisyGetLastWriteState(void)

{
  return WriteState;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetLastWriteResult @ 0002e734  (44 bytes) */

undefined4 cDaisyGetLastWriteResult(void)

{
  return LastWriteResult;
}



/* ---------------------------------------------------------------- */
/* cDaisyFlagFail @ 0002e768  (80 bytes) */

void cDaisyFlagFail(char param_1,char param_2)

{
  DaisyBuffers[(param_1 * 8 + (int)param_2) * 0x40] = 2;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyFlagBusy @ 0002e7c0  (80 bytes) */

void cDaisyFlagBusy(char param_1,char param_2)

{
  DaisyBuffers[(param_1 * 8 + (int)param_2) * 0x40] = 1;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyFlagDisconnected @ 0002e818  (144 bytes) */

void cDaisyFlagDisconnected(char param_1)

{
  int local_10;
  int local_c;
  
  for (local_10 = (int)param_1; local_10 < 4; local_10 = local_10 + 1) {
    for (local_c = 0; local_c < 8; local_c = local_c + 1) {
      cDaisyFlagFail((int)(char)local_10,(int)(char)local_c);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisySetOwnLayer @ 0002e8a8  (56 bytes) */

void cDaisySetOwnLayer(undefined1 param_1)

{
  cDaisyOwnLayer = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetOwnLayer @ 0002e8e8  (44 bytes) */

undefined1 cDaisyGetOwnLayer(void)

{
  return cDaisyOwnLayer;
}



/* ---------------------------------------------------------------- */
/* cDaisyResetBusyTiming @ 0002e91c  (76 bytes) */

void cDaisyResetBusyTiming(void)

{
  BusyTimer = 25000;
  PushPriorityCounter = 2;
  DaisyReadyState = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyTxDownStream @ 0002e97c  (328 bytes) */

undefined4 cDaisyTxDownStream(void)

{
  int iVar1;
  undefined4 local_14;
  undefined4 local_c;
  
  if (DownConnectionState == 0) {
    local_14 = 0;
  }
  else {
    iVar1 = cDaisyWrite();
    if (iVar1 == -6) {
      DownConnectionState = 6;
      local_c = 0;
      DaisyReadyState = 0;
    }
    else if (iVar1 == -4) {
      DownConnectionState = 0;
      cDaisyFlagDisconnected((int)DaisyTempDownLayer);
      local_c = 2;
      DaisyReadyState = 2;
    }
    else {
      DownConnectionState = 4;
      DaisyReadyState = 2;
      local_c = 2;
    }
    local_14 = local_c;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cDaisySetMasterCookie @ 0002ead4  (64 bytes) */

void cDaisySetMasterCookie(int param_1,undefined1 param_2)

{
  cDaisyMasterCookieArray[param_1] = param_2;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyClearMasterCookie @ 0002eb1c  (56 bytes) */

void cDaisyClearMasterCookie(int param_1)

{
  cDaisyMasterCookieArray[param_1] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyIncrementMasterCookie @ 0002eb5c  (152 bytes) */

void cDaisyIncrementMasterCookie(int param_1)

{
  if ((byte)cDaisyMasterCookieArray[param_1] < 0x1f) {
    cDaisyMasterCookieArray[param_1] = cDaisyMasterCookieArray[param_1] + '\x01';
  }
  else {
    cDaisyMasterCookieArray[param_1] = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetPosFromLayerAndPort @ 0002ebfc  (64 bytes) */

int cDaisyGetPosFromLayerAndPort(byte param_1,byte param_2)

{
  return (uint)param_2 + (uint)param_1 * 4;
}



/* ---------------------------------------------------------------- */
/* cDaisySetupMagicCookies @ 0002ec3c  (344 bytes) */

void cDaisySetupMagicCookies(int param_1,byte param_2,byte param_3)

{
  byte bVar1;
  int iVar2;
  byte local_15;
  uint local_14;
  int local_c;
  
  local_15 = 1;
  local_c = param_1;
  for (local_14 = 0; local_14 < 4; local_14 = local_14 + 1) {
    if ((param_3 & local_15) == 0) {
      DataOut[local_c] = 0;
    }
    else {
      iVar2 = (uint)param_2 * 4 + local_14;
      cDaisyIncrementMasterCookie(iVar2);
      bVar1 = ~((byte)~(byte)(((uint)(byte)((cDaisyMasterCookieArray[iVar2] & 0x1f) << 2) << 0x19)
                             >> 0x18) >> 1) | param_2;
      DataOut[local_c] = bVar1;
      DaisyBusyFlags[iVar2] = bVar1;
    }
    local_c = local_c + 1;
    local_15 = local_15 << 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyCheckBusyIndex @ 0002eda4  (124 bytes) */

bool cDaisyCheckBusyIndex(undefined1 param_1,undefined1 param_2)

{
  int iVar1;
  
  iVar1 = cDaisyGetPosFromLayerAndPort(param_1,param_2);
  return (char)DaisyBusyFlags[iVar1] < '\0';
}



/* ---------------------------------------------------------------- */
/* cDaisyCheckBusyBit @ 0002ee28  (232 bytes) */

byte cDaisyCheckBusyBit(byte param_1,byte param_2)

{
  byte local_12;
  byte local_11;
  byte local_9;
  
  local_11 = 0;
  local_9 = 1;
  for (local_12 = (byte)((uint)param_1 * 4); (uint)local_12 < (uint)param_1 * 4 + 4;
      local_12 = local_12 + 1) {
    if (((char)DaisyBusyFlags[local_12] < '\0') && ((param_2 & local_9) != 0)) {
      local_11 = local_11 | local_9;
    }
    local_9 = local_9 << 1;
  }
  return local_11;
}



/* ---------------------------------------------------------------- */
/* cDaisyUpdateLocalBusyFlags @ 0002ef18  (32 bytes) */

void cDaisyUpdateLocalBusyFlags(void)

{
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisySetBusyFlags @ 0002ef38  (96 bytes) */

void cDaisySetBusyFlags(byte param_1,byte param_2,undefined1 param_3)

{
  DaisyBusyFlags[(uint)param_1 * 4 + (uint)param_2] = param_3;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyMotorDownStream @ 0002efa0  (652 bytes) */

undefined4 cDaisyMotorDownStream(void *param_1,char param_2,char param_3,undefined1 param_4)

{
  undefined4 local_1c;
  
  if (DownConnectionState == 0) {
    local_1c = 0;
  }
  else {
    DaisyTempDownLayer = param_3 + -1;
    cDaisyResetBusyTiming();
    if (param_3 < '\x02') {
      DataOut[0] = param_2 + '\a';
      DataOut[1] = 0;
      DataOut[2] = 0;
      DataOut[3] = 0;
      DataOut[4] = 0x8f;
      memcpy(DataOut + 5,param_1,(int)param_2);
      cDaisySetupMagicCookies(param_2 + 5,param_3,param_4);
    }
    else {
      DataOut[0] = param_2 + '\t';
      DataOut[1] = 0;
      DataOut[2] = 0;
      DataOut[3] = 0;
      DataOut[4] = 0x8a;
      DataOut[5] = 0xa5;
      DataOut[6] = DaisyTempDownLayer;
      memcpy(DataOut + 7,param_1,(int)param_2);
      cDaisySetupMagicCookies(param_2 + 7,param_3,param_4);
    }
    local_1c = cDaisyTxDownStream();
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cDaisyStuffRefill @ 0002f23c  (44 bytes) */

void cDaisyStuffRefill(void)

{
  DaisyStuffRefill = 1;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyData @ 0002f270  (76 bytes) */

undefined4 cDaisyData(undefined4 *param_1)

{
  *param_1 = DaisyUpstreamDataBuffer;
  return 0x40;
}



/* ---------------------------------------------------------------- */
/* GetDaisyPushCounter @ 0002f2c4  (44 bytes) */

undefined4 GetDaisyPushCounter(void)

{
  return DaisyPushCounter;
}



/* ---------------------------------------------------------------- */
/* SetDaisyPushCounter @ 0002f2f8  (52 bytes) */

void SetDaisyPushCounter(undefined4 param_1)

{
  DaisyPushCounter = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* ResetDaisyPushCounter @ 0002f334  (20 bytes) */

void ResetDaisyPushCounter(void)

{
  SetDaisyPushCounter(3);
  return;
}



/* ---------------------------------------------------------------- */
/* DecrementDaisyPushCounter @ 0002f348  (104 bytes) */

void DecrementDaisyPushCounter(void)

{
  if (DaisyPushCounter != 0) {
    DaisyPushCounter = DaisyPushCounter + -1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyReady @ 0002f3b8  (140 bytes) */

undefined4 cDaisyReady(void)

{
  undefined4 local_c;
  
  if ((BusyTimer == 0) || (PushPriorityCounter == 0)) {
    local_c = DaisyReadyState;
  }
  else {
    local_c = 1;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* DaisyAsyncReadCallBack @ 0002f454  (232 bytes) */

void DaisyAsyncReadCallBack(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 == 2) {
    ReadState = 4;
  }
  else if (iVar1 == 5) {
    ReadState = 3;
    DownConnectionState = 0;
  }
  else if (iVar1 == 0) {
    ReadLength = *(undefined4 *)(param_1 + 0x14);
    ReadState = 2;
  }
  else {
    ReadState = 5;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyStartReadUnlockAnswer @ 0002f54c  (360 bytes) */

void cDaisyStartReadUnlockAnswer(void)

{
  int iVar1;
  
  libusb_fill_interrupt_transfer
            (ReadTransfer,DeviceHandle,0x81,DataIn,0x40,DaisyAsyncReadCallBack,0,TimeOutMs);
  iVar1 = libusb_submit_transfer(ReadTransfer);
  if (iVar1 == -4) {
    ReadState = 0;
    DownConnectionState = 0;
  }
  else if (iVar1 == 0) {
    ReadState = 1;
    ReadLength = 0;
  }
  else {
    ReadState = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* libusb_fill_interrupt_transfer @ 0002f6d8  (140 bytes) */

void libusb_fill_interrupt_transfer
               (undefined4 *param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4,
               undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  *param_1 = param_2;
  *(undefined1 *)((int)param_1 + 5) = param_3;
  *(undefined1 *)((int)param_1 + 6) = 3;
  param_1[2] = param_8;
  param_1[8] = param_4;
  param_1[4] = param_5;
  param_1[7] = param_7;
  param_1[6] = param_6;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyDownStreamCmd @ 0002f764  (576 bytes) */

undefined4 cDaisyDownStreamCmd(void *param_1,char param_2,char param_3)

{
  undefined4 local_1c;
  
  if (DownConnectionState == 0) {
    local_1c = 0;
  }
  else {
    DaisyTempDownLayer = param_3 + -1;
    cDaisyResetBusyTiming();
    if (param_3 < '\x02') {
      DataOut[0] = param_2 + '\x03';
      DataOut[1] = 0;
      DataOut[2] = 0;
      DataOut[3] = 0;
      DataOut[4] = 0x80;
      memcpy(DataOut + 5,param_1,(int)param_2);
    }
    else {
      DataOut[0] = param_2 + '\x05';
      DataOut[1] = 0;
      DataOut[2] = 0;
      DataOut[3] = 0;
      DataOut[4] = 0x8a;
      DataOut[5] = 0xa0;
      DataOut[6] = DaisyTempDownLayer;
      memcpy(DataOut + 7,param_1,(int)param_2);
    }
    local_1c = cDaisyTxDownStream();
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cDaisyCmd @ 0002f9b4  (1160 bytes) */

void cDaisyCmd(void)

{
  byte bVar1;
  char cVar2;
  int local_10;
  byte local_9;
  
  switch(ComInstance[0x5f05]) {
  case 0xa0:
    if (ComInstance[0x5f06] == '\x01') {
      ComInstance[0x5f04] = 0x80;
      ComInstance._24320_2_ = ComInstance._24320_2_ + -2;
      memcpy(DataOut,ComInstance + 0x5f00,5);
      memcpy(DataOut + 5,ComInstance + 0x5f07,(ushort)ComInstance._24320_2_ - 3);
    }
    else {
      ComInstance[0x5f06] = ComInstance[0x5f06] + -1;
      memcpy(DataOut,ComInstance + 0x5f00,(ushort)ComInstance._24320_2_ + 2);
    }
    cDaisyTxDownStream();
    break;
  case 0xa1:
    break;
  case 0xa2:
    break;
  case 0xa3:
    ComInstance._11384_2_ = 5;
    ComInstance._11386_2_ = ComInstance._24322_2_;
    ComInstance[0x2c7c] = 8;
    ComInstance[0x2c7d] = 0xa3;
    ComInstance[0x2c7e] = 0;
    ComInstance._12412_4_ = 0x3e;
    ComInstance._12420_4_ = 0x40;
    ComInstance[0x3090] = 1;
    SetDaisyPushCounter(0x55);
    PushState = 1;
    SetUnlocked(1);
    cInputStartTypeDataUpload();
    usleep(0x5dc);
    cDaisyPushUpStream();
    cDaisyPrepareNext();
    usleep(0x5dc);
    break;
  case 0xa4:
    if (ComInstance[0x5f06] == '\0') {
      cInputSetChainedDeviceType
                (0,(int)ComInstance[0x5f07],(int)ComInstance[0x5f08],(int)ComInstance[0x5f09]);
    }
    else {
      ComInstance[0x5f06] = ComInstance[0x5f06] + -1;
      memcpy(DataOut,ComInstance + 0x5f00,(ushort)ComInstance._24320_2_ + 2);
      cDaisyTxDownStream();
    }
    break;
  case 0xa5:
    local_9 = 0;
    cVar2 = '\0';
    for (local_10 = 3; -1 < local_10; local_10 = local_10 + -1) {
      bVar1 = ComInstance[((uint)(ushort)ComInstance._24320_2_ - local_10) + 0x5f01];
      local_9 = bVar1 & 3 | local_9;
      cDaisySetBusyFlags(bVar1 & 3,cVar2,bVar1);
      cVar2 = cVar2 + '\x01';
    }
    cDaisySetOwnLayer(local_9 - ComInstance[0x5f06]);
    if (ComInstance[0x5f06] == '\x01') {
      ComInstance[0x5f04] = 0x8f;
      ComInstance._24320_2_ = ComInstance._24320_2_ + -2;
      memcpy(DataOut,ComInstance + 0x5f00,5);
      memcpy(DataOut + 5,ComInstance + 0x5f07,(ushort)ComInstance._24320_2_ - 3);
    }
    else {
      ComInstance[0x5f06] = ComInstance[0x5f06] + -1;
      memcpy(DataOut,ComInstance + 0x5f00,(ushort)ComInstance._24320_2_ + 2);
    }
    cDaisyTxDownStream();
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetMaxPacketSize @ 0002fe60  (128 bytes) */

int cDaisyGetMaxPacketSize(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = libusb_get_device(param_1);
  iVar2 = libusb_get_max_packet_size(uVar1,0x81);
  uVar1 = libusb_get_device(param_1);
  iVar3 = libusb_get_max_packet_size(uVar1,1);
  if (iVar3 <= iVar2) {
    iVar2 = iVar3;
  }
  return iVar2;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetUsbUpStreamSpeed @ 0002fee0  (148 bytes) */

bool cDaisyGetUsbUpStreamSpeed(void)

{
  if (*pUsbSpeed != '\0') {
    IsDaisyChained = 2;
  }
  else {
    IsDaisyChained = 0;
  }
  return *pUsbSpeed != '\0';
}



/* ---------------------------------------------------------------- */
/* GetLayerPointer @ 0002ff80  (52 bytes) */

int GetLayerPointer(void)

{
  return (int)ReadLayerPointer;
}



/* ---------------------------------------------------------------- */
/* GetSensorPointer @ 0002ffbc  (52 bytes) */

int GetSensorPointer(void)

{
  return (int)ReadSensorPointer;
}



/* ---------------------------------------------------------------- */
/* cDaisyChained @ 0002fff8  (44 bytes) */

undefined4 cDaisyChained(void)

{
  return IsDaisyChained;
}



/* ---------------------------------------------------------------- */
/* cDaisySetTimeout @ 0003002c  (52 bytes) */

void cDaisySetTimeout(undefined4 param_1)

{
  TimeOutMs = param_1;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetInterruptPacketSize @ 00030068  (44 bytes) */

undefined4 cDaisyGetInterruptPacketSize(void)

{
  return MaxInterruptPacketSize;
}



/* ---------------------------------------------------------------- */
/* cDaisyCreateSpeedInfo @ 0003009c  (204 bytes) */

undefined4 cDaisyCreateSpeedInfo(void)

{
  int __fd;
  void *pvVar1;
  undefined4 local_14;
  
  local_14 = 2;
  __fd = open("/dev/lms_usbdev",0x1002);
  if (-1 < __fd) {
    pvVar1 = mmap((void *)0x0,2,3,1,__fd,0);
    if (pvVar1 == (void *)0xffffffff) {
      LogErrorNumber(0x20);
    }
    else {
      local_14 = 0;
      pUsbSpeed = pvVar1;
    }
    close(__fd);
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cDaisyWriteTypeDownstream @ 00030178  (668 bytes) */

undefined4
cDaisyWriteTypeDownstream
          (undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  cDaisyResetBusyTiming();
  DataOut[0] = 8;
  DataOut[1] = 0;
  DataOut[2] = 1;
  DataOut[3] = 0;
  DataOut[4] = 0x8a;
  DataOut[5] = 0xa4;
  DataOut[6] = param_1;
  DataOut[7] = param_2;
  DataOut[8] = param_3;
  DataOut[9] = param_4;
  iVar1 = cDaisyWrite();
  if (iVar1 == -6) {
    DownConnectionState = 5;
    cDaisyFlagBusy((int)DaisyTempTypeLayer,(int)DaisyTempTypeSensor);
    local_10 = 0;
    DaisyReadyState = 0;
  }
  else if (iVar1 == -4) {
    DownConnectionState = 0;
    cDaisyFlagDisconnected((int)DaisyTempTypeLayer);
    local_10 = 2;
    DaisyReadyState = 2;
  }
  else {
    DownConnectionState = 4;
    cDaisyFlagBusy((int)DaisyTempTypeLayer,(int)DaisyTempTypeSensor);
    local_10 = 2;
    DaisyReadyState = 2;
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cDaisySetDeviceType @ 0003042c  (324 bytes) */

undefined4 cDaisySetDeviceType(char param_1,char param_2,char param_3,char param_4)

{
  char local_15;
  undefined4 local_14;
  
  local_14 = 2;
  if ('\0' < param_1) {
    DaisyTempTypeLayer = param_1 + -1;
    if (param_2 < '\x04') {
      local_15 = param_2;
    }
    else {
      local_15 = param_2 + -0xc;
    }
    DaisyTempTypeSensor = local_15;
    cDaisyFlagBusy((int)DaisyTempTypeLayer,(int)local_15);
    local_14 = cDaisyWriteTypeDownstream
                         ((int)DaisyTempTypeLayer,(int)param_2,(int)param_3,(int)param_4);
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* DaisyResetTheBuffers @ 0003057c  (208 bytes) */

void DaisyResetTheBuffers(int param_1)

{
  int local_10;
  int local_c;
  
  for (local_10 = param_1; local_10 < 4; local_10 = local_10 + 1) {
    for (local_c = 0; local_c < 8; local_c = local_c + 1) {
      memset(DaisyBuffers + (local_10 * 8 + local_c) * 0x40,0,0x40);
      DaisyBuffers[(local_10 * 8 + local_c) * 0x40] = 2;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* DaisyZeroTheBuffers @ 00030654  (20 bytes) */

void DaisyZeroTheBuffers(void)

{
  DaisyResetTheBuffers(0);
  return;
}



/* ---------------------------------------------------------------- */
/* DaisyZeroAllExceptMySelf @ 00030668  (20 bytes) */

void DaisyZeroAllExceptMySelf(void)

{
  DaisyResetTheBuffers(1);
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyInit @ 0003067c  (780 bytes) */

int cDaisyInit(void)

{
  int iVar1;
  int local_10;
  
  DownConnectionState = 0;
  WriteState = 0xfffffffc;
  ReadState = 3;
  DaisyMsgCounter = 0;
  ReadLayerPointer = 0;
  ReadSensorPointer = 0;
  MaxLowerLayer = 0;
  DaisyInfo = 0;
  DaisyUpstreamDataReady = 0;
  DaisyPushCounter = 0x55;
  OldDaisyCounter = 0;
  DaisyZeroTheBuffers();
  local_10 = cDaisyCreateSpeedInfo();
  if (local_10 == 0) {
    UpStreamConnection = *pUsbSpeed == '\x01';
    iVar1 = libusb_init(0);
    if (iVar1 < 0) {
      local_10 = 2;
    }
    else {
      DeviceHandle = libusb_open_device_with_vid_pid(0,0x694,5);
      if (DeviceHandle != 0) {
        libusb_detach_kernel_driver(DeviceHandle,0);
        iVar1 = libusb_claim_interface(DeviceHandle,0);
        if (iVar1 < 0) {
          local_10 = 2;
        }
        else {
          local_10 = 0;
          MaxInterruptPacketSize = cDaisyGetMaxPacketSize(DeviceHandle);
          cDaisySetTimeout(1000);
          DownConnectionState = 1;
          WriteState = 2;
          ReadState = 0;
          ReadTransfer = libusb_alloc_transfer(0);
          WriteTransfer = libusb_alloc_transfer(0);
          BytesWritten = 0;
          ReadLength = 0;
        }
      }
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cDaisyWriteUnlockToSlave @ 000309dc  (128 bytes) */

undefined4 cDaisyWriteUnlockToSlave(void)

{
  undefined4 uVar1;
  
  DataOut[0] = 4;
  DataOut[1] = 0;
  DataOut[2] = 1;
  DataOut[3] = 0;
  DataOut[4] = 10;
  DataOut[5] = 0xa3;
  uVar1 = cDaisyWrite();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* GetLayerStorePointer @ 00030a64  (44 bytes) */

undefined1 GetLayerStorePointer(void)

{
  return DataIn[6];
}



/* ---------------------------------------------------------------- */
/* GetSensorStorePointer @ 00030a98  (44 bytes) */

undefined1 GetSensorStorePointer(void)

{
  return DataIn[7];
}



/* ---------------------------------------------------------------- */
/* cDaisyReplyNumber @ 00030acc  (160 bytes) */

short cDaisyReplyNumber(void)

{
  if (ReplyNumber < 10000) {
    ReplyNumber = ReplyNumber + 1;
  }
  else {
    ReplyNumber = 0;
  }
  return ReplyNumber;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetDeviceInfo @ 00030b78  (192 bytes) */

undefined4 cDaisyGetDeviceInfo(char param_1,void *param_2)

{
  char local_11;
  undefined4 local_c;
  
  local_c = 2;
  if ((PushState != 1) && (DaisyInfo != '\0')) {
    local_11 = param_1;
    if ('6' < param_1) {
      local_11 = '6';
    }
    memcpy(param_2,DaisyInfoBuffer,(int)local_11);
    DaisyInfo = '\0';
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cDaisySetDeviceInfo @ 00030c48  (208 bytes) */

undefined4 cDaisySetDeviceInfo(char param_1,void *param_2)

{
  char local_11;
  undefined4 local_c;
  
  local_c = 1;
  if (PushState == 1) {
    if (DaisyInfo == '\0') {
      local_11 = param_1;
      if ('6' < param_1) {
        local_11 = '6';
      }
      memcpy(DaisyInfoBuffer,param_2,(int)local_11);
      cDaisyResetBusyTiming();
      DaisyInfo = '\x01';
      local_c = 0;
    }
  }
  else {
    local_c = 2;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cDaisyPushUpStream @ 00030d28  (920 bytes) */

void cDaisyPushUpStream(void)

{
  byte bVar1;
  int iVar2;
  char local_1d;
  uint local_14;
  byte local_d;
  
  DaisyUpstreamDataBuffer[4] = 8;
  DaisyUpstreamDataBuffer._2_2_ = cDaisyReplyNumber();
  if ((DaisyInfo == '\x01') && (PushState == 1)) {
    DaisyUpstreamDataBuffer._0_2_ = 0x3e;
    DaisyUpstreamDataBuffer[5] = 0xa2;
    memcpy(DaisyUpstreamDataBuffer + 6,DaisyInfoBuffer,0x3a);
    DaisyInfo = '\0';
  }
  else {
    DaisyUpstreamDataBuffer._0_2_ = 0x3a;
    DaisyUpstreamDataBuffer[5] = 0xa1;
    DaisyUpstreamDataBuffer[6] = ReadLayerPointer;
    if (ReadSensorPointer < '\x04') {
      local_1d = ReadSensorPointer;
    }
    else {
      local_1d = ReadSensorPointer + '\f';
    }
    DaisyUpstreamDataBuffer[7] = local_1d;
    if (ReadLayerPointer == '\0') {
      DaisyUpstreamDataBuffer[8] = cInputGetDeviceData(0,(int)local_1d,0x20,0x6300d,0x6300e,0x6300f)
      ;
    }
    else {
      memcpy(DaisyUpstreamDataBuffer + 8,
             DaisyBuffers + ((1 - ReadLayerPointer) * -8 + (int)ReadSensorPointer) * 0x40,0x24);
    }
    bVar1 = cMotorGetBusyFlags();
    local_d = 1;
    iVar2 = cDaisyGetOwnLayer();
    for (local_14 = iVar2 * 4; local_14 < iVar2 * 4 + 4U; local_14 = local_14 + 1) {
      if ((local_d & bVar1) == 0) {
        DaisyBusyFlags[local_14] = DaisyBusyFlags[local_14] & 0x7f;
      }
      else {
        DaisyBusyFlags[local_14] =
             ~((byte)~(byte)(((uint)(byte)DaisyBusyFlags[local_14] << 0x19) >> 0x18) >> 1);
      }
      local_d = local_d << 1;
    }
    memcpy(DaisyUpstreamDataBuffer + 0x2c,DaisyBusyFlags,0x10);
  }
  DaisyUpstreamDataReady = 1;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyPrepareNext @ 000310e8  (236 bytes) */

void cDaisyPrepareNext(void)

{
  ReadSensorPointer = ReadSensorPointer + '\x01';
  if ('\a' < ReadSensorPointer) {
    ReadSensorPointer = '\0';
    ReadLayerPointer = ReadLayerPointer + '\x01';
    if ('\x03' < ReadLayerPointer) {
      ReadLayerPointer = '\0';
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyGetDownstreamData @ 000311e0  (376 bytes) */

int cDaisyGetDownstreamData
              (char param_1,char param_2,char param_3,undefined1 *param_4,undefined1 *param_5,
              void *param_6)

{
  char local_13;
  char local_d;
  int local_c;
  
  local_c = 2;
  if ('\0' < param_1) {
    param_1 = param_1 + -1;
    if (param_2 < '\x10') {
      local_d = param_2;
    }
    else {
      local_d = param_2 + -0xc;
    }
    local_c = (int)(char)DaisyBuffers[(param_1 * 8 + (int)local_d) * 0x40];
    *param_5 = DaisyBuffers[((param_1 * 8 + (int)local_d) * 0x20 + 1) * 2];
    *param_4 = DaisyBuffers[(param_1 * 8 + (int)local_d) * 0x40 + 1];
    local_13 = param_3;
    if (' ' < param_3) {
      local_13 = ' ';
    }
    memcpy(param_6,DaisyBuffers + (param_1 * 8 + (int)local_d) * 0x40 + 3,(int)local_13);
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* DaisyAsyncWriteCallBack @ 00031360  (360 bytes) */

void DaisyAsyncWriteCallBack(int param_1)

{
  BytesWritten = 0;
  if (*(int *)(param_1 + 0xc) == 0) {
    LastWriteResult = 4;
    BytesWritten = *(undefined4 *)(param_1 + 0x14);
    DaisyReadyState = 0;
  }
  else if (*(int *)(param_1 + 0xc) == 2) {
    LastWriteResult = 0xfffffff9;
    DaisyReadyState = 2;
  }
  else if (*(int *)(param_1 + 0xc) == 5) {
    DownConnectionState = 0;
    LastWriteResult = 0xfffffffc;
    DaisyReadyState = 2;
  }
  else {
    LastWriteResult = 0xffffff9d;
    DaisyReadyState = 2;
  }
  WriteState = 2;
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyWriteDone @ 000314e0  (412 bytes) */

undefined4 cDaisyWriteDone(void)

{
  libusb_handle_events_timeout(0,&TV);
  switch(LastWriteResult) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    DaisyReadyState = 0;
    return 2;
  case 3:
    break;
  case 4:
    DaisyReadyState = 0;
    LastWriteResult = 2;
    WriteState = 2;
    return BytesWritten;
  case 0xfffffffa:
    DaisyReadyState = 0;
    return 0xfffffffa;
  case 0xfffffffb:
    break;
  case 0xfffffffc:
    DaisyReadyState = 2;
    WriteState = 2;
    return 0xfffffffc;
  case 0xfffffffd:
    break;
  case 0xfffffffe:
    break;
  case 0xffffffff:
  }
  WriteState = 2;
  DaisyReadyState = 2;
  return 0xffffff9d;
}



/* ---------------------------------------------------------------- */
/* cDaisyPollFromDownStream @ 00031694  (1412 bytes) */

void cDaisyPollFromDownStream(void)

{
  int iVar1;
  size_t local_20;
  int local_1c;
  int local_18;
  int local_14;
  
  libusb_handle_events_timeout(0,&TV);
  if (ReadState == 0) {
    if (DeviceHandle == 0) {
      return;
    }
    if (ReadTransfer == 0) {
      return;
    }
    libusb_fill_interrupt_transfer
              (ReadTransfer,DeviceHandle,0x81,DataIn,0x40,DaisyAsyncReadCallBack,0,TimeOutMs);
    iVar1 = libusb_submit_transfer(ReadTransfer);
    if (iVar1 == -4) {
      ReadState = 0;
      DownConnectionState = 0;
      DaisyZeroTheBuffers();
      return;
    }
    if (iVar1 == 0) {
      ReadLength = 0;
      ReadState = 1;
      return;
    }
    ReadState = 0;
    return;
  }
  switch(ReadState) {
  case 1:
    break;
  case 2:
    if (DataIn[5] == -0x5f) {
      if ((int)ReadLength < 0x40) {
        memset(DataIn + ReadLength,0,0x40 - ReadLength);
      }
      local_14 = 0;
      for (local_18 = 0x2c; local_18 < 0x3c; local_18 = local_18 + 1) {
        if (((DaisyBusyFlags[local_14] & 0x7c) <= (DataIn[local_18] & 0x7c)) &&
           (-1 < (char)DataIn[local_18])) {
          DataIn[local_18] = DataIn[local_18] & 0x7f;
          DaisyBusyFlags[local_14] = DaisyBusyFlags[local_14] & 0x7f;
        }
        local_14 = local_14 + 1;
      }
      local_1c = GetSensorStorePointer();
      if (0xf < local_1c) {
        local_1c = local_1c + -0xc;
      }
      iVar1 = GetLayerStorePointer();
      memcpy(DaisyBuffers + (iVar1 * 8 + local_1c) * 0x40,DataIn + 8,0x24);
      if (PushPriorityCounter != 0) {
        PushPriorityCounter = PushPriorityCounter + -1;
      }
      ReadState = 0;
    }
    else if (DataIn[5] == -0x5e) {
      if (DaisyInfo == '\0') {
        if ((int)ReadLength < 0x37) {
          local_20 = ReadLength;
        }
        else {
          local_20 = 0x36;
        }
        memcpy(DaisyInfoBuffer,DataIn + 6,local_20);
        DaisyInfo = '\x01';
        ReadState = 0;
      }
      if (PushPriorityCounter != 0) {
        PushPriorityCounter = PushPriorityCounter + -1;
      }
    }
    else {
      ReadState = 0;
    }
    break;
  case 3:
    DaisyZeroTheBuffers();
    goto LAB_00031a84;
  case 4:
LAB_00031a84:
    ReadState = 0;
    break;
  default:
    ReadState = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyWrite @ 00031c54  (448 bytes) */

undefined4 cDaisyWrite(void)

{
  int iVar1;
  undefined4 local_c;
  
  local_c = 0xffffff9d;
  if (WriteState == 2) {
    libusb_fill_interrupt_transfer
              (WriteTransfer,DeviceHandle,1,DataOut,0x40,DaisyAsyncWriteCallBack,0,TimeOutMs);
    iVar1 = libusb_submit_transfer(WriteTransfer);
    if (iVar1 == -4) {
      local_c = 0xfffffffc;
      LastWriteResult = 0xfffffffc;
      DownConnectionState = 0;
      WriteState = 2;
    }
    else if (iVar1 == 0) {
      local_c = 0xfffffffa;
      LastWriteResult = 0xfffffffa;
      WriteState = 3;
    }
    else if (iVar1 == -6) {
      local_c = 0xfffffffa;
      LastWriteResult = 0xfffffffa;
      WriteState = 3;
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cDaisyUnlockOk @ 00031e38  (172 bytes) */

undefined4 cDaisyUnlockOk(void)

{
  undefined4 local_c;
  
  local_c = 2;
  if (ReadState == 1) {
    local_c = 1;
  }
  else if (((ReadState == 2) && (DataIn[5] == -0x5d)) && (DataIn[6] == '\0')) {
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cDaisyCheckForAttachedSlave @ 00031ef0  (376 bytes) */

undefined4 cDaisyCheckForAttachedSlave(void)

{
  char *pcVar1;
  char acStack_94 [64];
  char acStack_54 [64];
  FILE *local_14;
  FILE *local_10;
  undefined4 local_c;
  
  local_14 = (FILE *)0x0;
  local_10 = (FILE *)0x0;
  local_c = 2;
  local_14 = fopen("/sys/bus/usb/devices/1-1/idVendor","r");
  local_10 = fopen("/sys/bus/usb/devices/1-1/idProduct","r");
  if ((((local_14 != (FILE *)0x0) && (local_10 != (FILE *)0x0)) &&
      (pcVar1 = fgets(acStack_54,0x40,local_14), pcVar1 != (char *)0x0)) &&
     (((pcVar1 = fgets(acStack_94,0x40,local_10), pcVar1 != (char *)0x0 &&
       (pcVar1 = strstr(acStack_94,"0005"), pcVar1 != (char *)0x0)) &&
      (pcVar1 = strstr(acStack_54,"0694"), pcVar1 != (char *)0x0)))) {
    local_c = 0;
  }
  if (local_14 != (FILE *)0x0) {
    fclose(local_14);
  }
  if (local_10 != (FILE *)0x0) {
    fclose(local_10);
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cDaisyControl @ 00032080  (1112 bytes) */

void cDaisyControl(void)

{
  int iVar1;
  
  iVar1 = GetTimeUS();
  if (TimeOld_6778 == 0) {
    TimeOld_6778 = iVar1;
  }
  if ((uint)(iVar1 - TimeOld_6778) < BusyTimer) {
    BusyTimer = BusyTimer - (iVar1 - TimeOld_6778);
  }
  else {
    BusyTimer = 0;
  }
  TimeOld_6778 = iVar1;
  libusb_handle_events_timeout(0,&TV);
  switch(DownConnectionState) {
  case 0:
    PlugAndPlay = PlugAndPlay + -1;
    if (PlugAndPlay < 1) {
      iVar1 = cDaisyCheckForAttachedSlave();
      if (iVar1 == 0) {
        cDaisyOpen();
      }
      else {
        PlugAndPlay = 2000;
        DaisyZeroTheBuffers();
      }
    }
    break;
  case 1:
    iVar1 = cDaisyWriteUnlockToSlave();
    if (iVar1 == -6) {
      DownConnectionState = 2;
    }
    break;
  case 2:
    iVar1 = cDaisyWriteDone();
    if (iVar1 == -99) {
      DownConnectionState = 1;
    }
    else {
      cDaisyStartReadUnlockAnswer();
      DownConnectionState = 3;
    }
    break;
  case 3:
    if (ReadState == 2) {
      iVar1 = cDaisyUnlockOk();
      if (iVar1 == 0) {
        SetSlaveUnlocked(1);
        DownConnectionState = 4;
      }
      else {
        DownConnectionState = 1;
      }
    }
    else if (ReadState == 5) {
      DownConnectionState = 1;
    }
    break;
  case 4:
    cDaisyPollFromDownStream();
    break;
  case 5:
    iVar1 = cDaisyWriteDone();
    if (iVar1 != -6) {
      if (iVar1 < -5) {
        if (iVar1 == -99) {
          cDaisyFlagFail((int)DaisyTempTypeLayer,(int)DaisyTempTypeSensor);
        }
      }
      else if (iVar1 == -4) {
        DownConnectionState = 0;
        cDaisyFlagDisconnected((int)DaisyTempTypeLayer);
      }
      else if (iVar1 == 2) {
        DownConnectionState = 4;
        iVar1 = GetUnlocked();
        if (iVar1 == 1) {
          cDaisyPollFromDownStream();
        }
      }
    }
    break;
  case 6:
    iVar1 = cDaisyWriteDone();
    if (iVar1 == -4) {
      DownConnectionState = 0;
      cDaisyFlagDisconnected((int)DaisyTempDownLayer);
    }
    else if (iVar1 == 2) {
      DownConnectionState = 4;
      iVar1 = GetUnlocked();
      if (iVar1 == 1) {
        cDaisyPollFromDownStream();
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cDaisyOpen @ 00032500  (120 bytes) */

undefined4 cDaisyOpen(void)

{
  undefined4 uVar1;
  
  if (DeviceHandle != 0) {
    libusb_close(DeviceHandle);
    DeviceHandle = 0;
  }
  uVar1 = cDaisyInit();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cDaisyClose @ 00032580  (24 bytes) */

undefined4 cDaisyClose(void)

{
  undefined4 uVar1;
  
  uVar1 = cDaisyExit();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cDaisyExit @ 00032598  (232 bytes) */

undefined4 cDaisyExit(void)

{
  if (ReadTransfer != 0) {
    libusb_free_transfer(ReadTransfer);
  }
  if (WriteTransfer != 0) {
    libusb_free_transfer(WriteTransfer);
  }
  libusb_release_interface(DeviceHandle,0);
  libusb_close(DeviceHandle);
  libusb_exit(0);
  DeviceHandle = 0;
  return 0;
}



/* ---------------------------------------------------------------- */
/* I2cInit @ 00032690  (228 bytes) */

undefined4 I2cInit(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_c;
  
  local_c = 2;
  BtFile = open("/dev/lms_bt",2);
  if (-1 < BtFile) {
    local_c = 0;
  }
  pReadBuf = param_1;
  pMode2WriteBuf = param_2;
  pBundleIdString = param_3;
  pBundleSeedIdString = param_4;
  return local_c;
}



/* ---------------------------------------------------------------- */
/* I2cExit @ 00032790  (92 bytes) */

void I2cExit(void)

{
  I2cStop();
  if (2 < BtFile) {
    close(BtFile);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* I2cStart @ 000327f4  (152 bytes) */

void I2cStart(void)

{
  pthread_t apStack_14 [2];
  char *local_c;
  
  local_c = "I2c Func thread";
  Mode2InBuf._1024_2_ = 0;
  Mode2InBuf._1026_2_ = 0;
  Status = 1;
  ThreadRunState = 1;
  pthread_create(apStack_14,(pthread_attr_t *)0x0,I2cCtrl,"I2c Func thread");
  return;
}



/* ---------------------------------------------------------------- */
/* I2cStop @ 000328a8  (44 bytes) */

void I2cStop(void)

{
  ThreadRunState = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* I2cCtrl @ 000328dc  (2816 bytes) */

/* WARNING: Removing unreachable block (ram,0x0003292c) */

void I2cCtrl(void)

{
  bool bVar1;
  int iVar2;
  size_t sVar3;
  ushort uVar4;
  undefined1 local_10c;
  char acStack_10b [45];
  undefined1 local_de;
  byte local_dd;
  char local_dc;
  ushort local_16;
  ushort local_14;
  ushort local_12;
  ushort local_10;
  ushort local_e;
  ushort local_c;
  ushort local_a;
  
  I2cFile = 0xffffffff;
  I2cClearPIC_EN();
  I2cSetPIC_RST();
  usleep(1000);
  I2cClearPIC_RST();
  usleep(1000);
  I2cSetPIC_EN();
  Mode2InBuf._1024_2_ = 0;
  Mode2InBuf._1026_2_ = 0;
  I2cFile = open("/dev/i2c-1",2);
  if (-1 < I2cFile) {
    ioctl(I2cFile,0x703,0);
  }
  local_14 = 1;
  while (local_14 != 0) {
    iVar2 = I2cReadCts();
    if (iVar2 == 0) {
      if (local_14 < 500) {
        usleep(1000);
        local_14 = local_14 + 1;
      }
      else {
        local_14 = 0;
        Status = '\x02';
      }
    }
    else {
      local_14 = 0;
    }
  }
  local_14 = 0;
  do {
    if (ThreadRunState == 0) {
      if (2 < I2cFile) {
        close(I2cFile);
        I2cFile = -1;
      }
      I2cClearPIC_EN();
                    /* WARNING: Subroutine does not return */
      pthread_exit(RtnMsg);
    }
    bVar1 = 1000 < local_14;
    uVar4 = local_14 + 1;
    local_14 = local_14 + 1;
    if (bVar1) {
      local_14 = uVar4;
      cBtDiscChNo(0);
      ThreadRunState = 0;
      goto LAB_0003335c;
    }
    iVar2 = I2cReadCts();
    if (iVar2 == 0) goto LAB_0003335c;
    local_14 = 0;
    I2cReadStatus(&local_de);
    switch(local_de) {
    case 0x41:
      iVar2 = cBtI2cBufReady();
      if ((iVar2 != 0) && (local_16 = (ushort)local_dd, local_16 != 0)) {
        I2cRead(I2cFile,0x2b,&local_de,local_16);
        cBtI2cToBtBuf(&local_de,local_16);
      }
      goto LAB_0003335c;
    case 0x42:
      strcpy(acStack_10b,pBundleSeedIdString);
      strcat(acStack_10b,pBundleIdString);
      sVar3 = strlen(acStack_10b);
      local_10c = (undefined1)sVar3;
      iVar2 = I2cWrite(I2cFile,0x2a,&local_10c,(sVar3 & 0xff) + 1 & 0xff);
      if ((-1 < iVar2) && (Status == '\x01')) {
        Status = '\0';
      }
      goto LAB_0003335c;
    case 0x43:
      break;
    case 0x44:
      break;
    case 0x45:
      switch(local_dd) {
      case 1:
        break;
      case 2:
        break;
      case 3:
        break;
      case 4:
        break;
      case 5:
      }
      Status = '\x02';
      cBtDiscChNo(0);
      ThreadRunState = 0;
      goto LAB_0003335c;
    case 0x46:
      break;
    case 0x47:
      break;
    case 0x48:
      break;
    case 0x49:
      local_c = Mode2InBuf._1024_2_ - Mode2InBuf._1026_2_ & 0x3ff;
      if (local_c < 6) {
        local_a = *(short *)(pMode2WriteBuf + 0x400) - *(short *)(pMode2WriteBuf + 0x402);
        if (local_a != 0) {
          if (0x95 < local_a) {
            local_a = 0x95;
          }
          TmpBuf[0] = (undefined1)local_a;
          memcpy(TmpBuf + 1,(void *)(pMode2WriteBuf + (uint)*(ushort *)(pMode2WriteBuf + 0x402)),
                 (uint)local_a);
          *(ushort *)(pMode2WriteBuf + 0x402) = *(short *)(pMode2WriteBuf + 0x402) + local_a;
          if (*(short *)(pMode2WriteBuf + 0x402) == *(short *)(pMode2WriteBuf + 0x400)) {
            *(undefined2 *)(pMode2WriteBuf + 0x400) = 0;
            *(undefined2 *)(pMode2WriteBuf + 0x402) = 0;
          }
          iVar2 = I2cWrite(I2cFile,0x2b,TmpBuf,(local_a & 0xff) + 1 & 0xff);
          if (iVar2 < 0) {
            cBtDiscChNo(0);
            ThreadRunState = 0;
          }
        }
      }
      else {
        TmpBuf[0] = 0xff;
        for (local_e = 0; local_e < 6; local_e = local_e + 1) {
          TmpBuf[local_e + 1] = Mode2InBuf[(ushort)Mode2InBuf._1026_2_];
          Mode2InBuf._1026_2_ = Mode2InBuf._1026_2_ + 1 & 0x3ff;
        }
        iVar2 = I2cWrite(I2cFile,0x2a,TmpBuf,7);
        if (iVar2 < 0) {
          cBtDiscChNo(0);
          ThreadRunState = 0;
        }
      }
      goto LAB_0003335c;
    case 0x4a:
      break;
    case 0x4b:
      break;
    case 0x4c:
      break;
    case 0x4d:
      break;
    case 0x4e:
      break;
    case 0x4f:
      break;
    case 0x50:
      break;
    case 0x51:
      break;
    case 0x52:
      if (*(short *)(pReadBuf + 0x404) == 0) {
        local_16 = (ushort)local_dd;
        iVar2 = I2cRead(I2cFile,0x2b,pReadBuf,local_16);
        if (-1 < iVar2) {
          *(undefined2 *)(pReadBuf + 0x402) = 0;
          *(ushort *)(pReadBuf + 0x400) = local_16;
          *(undefined2 *)(pReadBuf + 0x404) = 1;
          DecodeMode1(0);
        }
      }
      else {
        DecodeMode1(0);
      }
      goto LAB_0003335c;
    case 0x53:
      if (local_dc == '\0') {
        Status = '\x02';
        cBtDiscChNo(0);
        ThreadRunState = 0;
      }
      goto LAB_0003335c;
    case 0x54:
      break;
    case 0x55:
      break;
    case 0x56:
      break;
    case 0x57:
      local_12 = Mode2InBuf._1024_2_ - Mode2InBuf._1026_2_ & 0x3ff;
      if (local_12 != 0) {
        if (local_dd < local_12) {
          local_12 = (ushort)local_dd;
        }
        for (local_10 = 0; local_10 < local_12; local_10 = local_10 + 1) {
          TmpBuf[local_10] = Mode2InBuf[(ushort)Mode2InBuf._1026_2_];
          Mode2InBuf._1026_2_ = Mode2InBuf._1026_2_ + 1 & 0x3ff;
        }
        I2cWrite(I2cFile,0x2a,TmpBuf,local_12 & 0xff);
      }
      goto LAB_0003335c;
    }
    Status = '\x02';
LAB_0003335c:
    usleep(1000);
  } while( true );
}



/* ---------------------------------------------------------------- */
/* I2cReadCts @ 0003341c  (136 bytes) */

undefined1 I2cReadCts(void)

{
  char local_13 [10];
  undefined1 local_9;
  
  local_9 = 0;
  if ((-1 < BtFile) && (read(BtFile,local_13,1), local_13[0] != '\0')) {
    local_9 = 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* I2cSetPIC_RST @ 000334ac  (116 bytes) */

void I2cSetPIC_RST(void)

{
  undefined1 local_a;
  undefined1 local_9;
  
  local_a = 0;
  local_9 = 1;
  if (-1 < BtFile) {
    write(BtFile,&local_a,2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* I2cClearPIC_RST @ 00033528  (116 bytes) */

void I2cClearPIC_RST(void)

{
  undefined1 local_a;
  undefined1 local_9;
  
  local_a = 1;
  local_9 = 1;
  if (-1 < BtFile) {
    write(BtFile,&local_a,2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* I2cSetPIC_EN @ 000335a4  (116 bytes) */

void I2cSetPIC_EN(void)

{
  undefined1 local_a;
  undefined1 local_9;
  
  local_a = 0;
  local_9 = 2;
  if (-1 < BtFile) {
    write(BtFile,&local_a,2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* I2cClearPIC_EN @ 00033620  (116 bytes) */

void I2cClearPIC_EN(void)

{
  undefined1 local_a;
  undefined1 local_9;
  
  local_a = 1;
  local_9 = 2;
  if (-1 < BtFile) {
    write(BtFile,&local_a,2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* I2cHiImpPIC_EN @ 0003369c  (116 bytes) */

void I2cHiImpPIC_EN(void)

{
  undefined1 local_a;
  undefined1 local_9;
  
  local_a = 2;
  local_9 = 2;
  if (-1 < BtFile) {
    write(BtFile,&local_a,2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* I2cReadStatus @ 00033718  (76 bytes) */

undefined1 I2cReadStatus(undefined4 param_1)

{
  undefined1 uVar1;
  
  uVar1 = I2cRead(I2cFile,0x2a,param_1,3);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* I2cRead @ 0003376c  (332 bytes) */

undefined4 I2cRead(int param_1,undefined2 param_2,undefined4 param_3,byte param_4)

{
  int iVar1;
  undefined4 local_24;
  
  if (param_4 < 0x97) {
    msg_rdwr._0_4_ = i2cmsg;
    msg_rdwr._4_4_ = 1;
    i2cmsg._2_2_ = 1;
    i2cmsg._4_2_ = ZEXT12(param_4);
    i2cmsg._0_2_ = param_2;
    i2cmsg._8_4_ = param_3;
    iVar1 = ioctl(param_1,0x707,&msg_rdwr);
    if (iVar1 < 0) {
      Status = 2;
      local_24 = 0xffffffff;
    }
    else {
      local_24 = 0;
    }
  }
  else {
    Status = 2;
    local_24 = 0xffffffff;
  }
  return local_24;
}



/* ---------------------------------------------------------------- */
/* I2cWrite @ 000338cc  (288 bytes) */

uint I2cWrite(int param_1,undefined2 param_2,undefined4 param_3,byte param_4)

{
  int iVar1;
  uint local_24;
  
  msg_rdwr._0_4_ = i2cmsg;
  msg_rdwr._4_4_ = 1;
  i2cmsg._2_2_ = 0;
  i2cmsg._4_2_ = ZEXT12(param_4);
  i2cmsg._0_2_ = param_2;
  i2cmsg._8_4_ = param_3;
  iVar1 = ioctl(param_1,0x707,&msg_rdwr);
  if (iVar1 < 0) {
    Status = 2;
    local_24 = 0xffffffff;
  }
  else {
    local_24 = (uint)param_4;
  }
  return local_24;
}



/* ---------------------------------------------------------------- */
/* DataToMode2Decoding @ 00033a00  (380 bytes) */

ushort DataToMode2Decoding(int param_1,ushort param_2)

{
  ushort local_10;
  ushort local_c;
  ushort local_a;
  
  local_10 = 0;
  local_c = (Mode2InBuf._1026_2_ - Mode2InBuf._1024_2_) - 1 & 0x3ff;
  if (local_c != 0) {
    if (param_2 <= local_c) {
      local_c = param_2;
    }
    for (local_a = 0; local_a < local_c; local_a = local_a + 1) {
      Mode2InBuf[(ushort)Mode2InBuf._1024_2_] = *(undefined1 *)(param_1 + (uint)local_a);
      Mode2InBuf._1024_2_ = Mode2InBuf._1024_2_ + 1 & 0x3ff;
    }
    local_10 = local_c;
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* I2cGetBootStatus @ 00033b88  (44 bytes) */

undefined1 I2cGetBootStatus(void)

{
  return Status;
}



/* ---------------------------------------------------------------- */
/* md5_process_block @ 00033bbc  (6252 bytes) */

/* WARNING: Heritage AFTER dead removal. Example location: s0xffffff8c : 0x00033d48 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void md5_process_block(int *param_1,uint param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  int *local_38;
  int local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  
  local_2c = *param_3;
  local_28 = param_3[1];
  local_24 = param_3[2];
  local_20 = param_3[3];
  param_3[4] = param_3[4] + param_2;
  local_38 = param_1;
  if ((uint)param_3[4] < param_2) {
    param_3[5] = param_3[5] + 1;
  }
  for (; local_38 < (int *)((int)param_1 + (param_2 & 0xfffffffc)); local_38 = local_38 + 0x10) {
    iVar1 = *local_38;
    uVar17 = ((local_24 ^ local_20) & local_28 ^ local_20) + iVar1 + local_2c + 0xd76aa478;
    uVar17 = (uVar17 >> 0x19 | uVar17 * 0x80) + local_28;
    iVar2 = local_38[1];
    uVar18 = ((local_28 ^ local_24) & uVar17 ^ local_24) + iVar2 + local_20 + 0xe8c7b756;
    uVar18 = (uVar18 >> 0x14 | uVar18 * 0x1000) + uVar17;
    iVar3 = local_38[2];
    uVar19 = ((uVar17 ^ local_28) & uVar18 ^ local_28) + iVar3 + local_24 + 0x242070db;
    uVar19 = (uVar19 >> 0xf | uVar19 * 0x20000) + uVar18;
    iVar4 = local_38[3];
    uVar20 = ((uVar18 ^ uVar17) & uVar19 ^ uVar17) + iVar4 + local_28 + 0xc1bdceee;
    uVar20 = (uVar20 >> 10 | uVar20 * 0x400000) + uVar19;
    iVar5 = local_38[4];
    uVar17 = ((uVar19 ^ uVar18) & uVar20 ^ uVar18) + iVar5 + uVar17 + 0xf57c0faf;
    uVar17 = (uVar17 >> 0x19 | uVar17 * 0x80) + uVar20;
    iVar6 = local_38[5];
    uVar18 = ((uVar20 ^ uVar19) & uVar17 ^ uVar19) + iVar6 + uVar18 + 0x4787c62a;
    uVar18 = (uVar18 >> 0x14 | uVar18 * 0x1000) + uVar17;
    iVar7 = local_38[6];
    uVar19 = ((uVar17 ^ uVar20) & uVar18 ^ uVar20) + iVar7 + uVar19 + 0xa8304613;
    uVar19 = (uVar19 >> 0xf | uVar19 * 0x20000) + uVar18;
    iVar8 = local_38[7];
    uVar20 = ((uVar18 ^ uVar17) & uVar19 ^ uVar17) + iVar8 + uVar20 + 0xfd469501;
    uVar20 = (uVar20 >> 10 | uVar20 * 0x400000) + uVar19;
    iVar9 = local_38[8];
    uVar17 = ((uVar19 ^ uVar18) & uVar20 ^ uVar18) + iVar9 + uVar17 + 0x698098d8;
    uVar17 = (uVar17 >> 0x19 | uVar17 * 0x80) + uVar20;
    iVar10 = local_38[9];
    uVar18 = ((uVar20 ^ uVar19) & uVar17 ^ uVar19) + iVar10 + uVar18 + 0x8b44f7af;
    uVar18 = (uVar18 >> 0x14 | uVar18 * 0x1000) + uVar17;
    iVar11 = local_38[10];
    uVar19 = (((uVar17 ^ uVar20) & uVar18 ^ uVar20) + iVar11 + uVar19) - 0xa44f;
    uVar19 = (uVar19 >> 0xf | uVar19 * 0x20000) + uVar18;
    iVar12 = local_38[0xb];
    uVar20 = ((uVar18 ^ uVar17) & uVar19 ^ uVar17) + iVar12 + uVar20 + 0x895cd7be;
    uVar20 = (uVar20 >> 10 | uVar20 * 0x400000) + uVar19;
    iVar13 = local_38[0xc];
    uVar17 = ((uVar19 ^ uVar18) & uVar20 ^ uVar18) + iVar13 + uVar17 + 0x6b901122;
    uVar17 = (uVar17 >> 0x19 | uVar17 * 0x80) + uVar20;
    iVar14 = local_38[0xd];
    uVar18 = ((uVar20 ^ uVar19) & uVar17 ^ uVar19) + iVar14 + uVar18 + 0xfd987193;
    uVar18 = (uVar18 >> 0x14 | uVar18 * 0x1000) + uVar17;
    iVar15 = local_38[0xe];
    uVar19 = ((uVar17 ^ uVar20) & uVar18 ^ uVar20) + iVar15 + uVar19 + 0xa679438e;
    uVar19 = (uVar19 >> 0xf | uVar19 * 0x20000) + uVar18;
    iVar16 = local_38[0xf];
    uVar20 = ((uVar18 ^ uVar17) & uVar19 ^ uVar17) + iVar16 + uVar20 + 0x49b40821;
    uVar20 = (uVar20 >> 10 | uVar20 * 0x400000) + uVar19;
    uVar17 = ((uVar20 ^ uVar19) & uVar18 ^ uVar19) + iVar2 + uVar17 + 0xf61e2562;
    uVar17 = (uVar17 >> 0x1b | uVar17 * 0x20) + uVar20;
    uVar18 = ((uVar17 ^ uVar20) & uVar19 ^ uVar20) + iVar7 + uVar18 + 0xc040b340;
    uVar18 = (uVar18 >> 0x17 | uVar18 * 0x200) + uVar17;
    uVar19 = ((uVar18 ^ uVar17) & uVar20 ^ uVar17) + iVar12 + uVar19 + 0x265e5a51;
    uVar19 = (uVar19 >> 0x12 | uVar19 * 0x4000) + uVar18;
    uVar20 = ((uVar19 ^ uVar18) & uVar17 ^ uVar18) + iVar1 + uVar20 + 0xe9b6c7aa;
    uVar20 = (uVar20 >> 0xc | uVar20 * 0x100000) + uVar19;
    uVar17 = ((uVar20 ^ uVar19) & uVar18 ^ uVar19) + iVar6 + uVar17 + 0xd62f105d;
    uVar17 = (uVar17 >> 0x1b | uVar17 * 0x20) + uVar20;
    uVar18 = ((uVar17 ^ uVar20) & uVar19 ^ uVar20) + iVar11 + uVar18 + 0x2441453;
    uVar18 = (uVar18 >> 0x17 | uVar18 * 0x200) + uVar17;
    uVar19 = ((uVar18 ^ uVar17) & uVar20 ^ uVar17) + iVar16 + uVar19 + 0xd8a1e681;
    uVar19 = (uVar19 >> 0x12 | uVar19 * 0x4000) + uVar18;
    uVar20 = ((uVar19 ^ uVar18) & uVar17 ^ uVar18) + iVar5 + uVar20 + 0xe7d3fbc8;
    uVar20 = (uVar20 >> 0xc | uVar20 * 0x100000) + uVar19;
    uVar17 = ((uVar20 ^ uVar19) & uVar18 ^ uVar19) + iVar10 + uVar17 + 0x21e1cde6;
    uVar17 = (uVar17 >> 0x1b | uVar17 * 0x20) + uVar20;
    uVar18 = ((uVar17 ^ uVar20) & uVar19 ^ uVar20) + iVar15 + uVar18 + 0xc33707d6;
    uVar18 = (uVar18 >> 0x17 | uVar18 * 0x200) + uVar17;
    uVar19 = ((uVar18 ^ uVar17) & uVar20 ^ uVar17) + iVar4 + uVar19 + 0xf4d50d87;
    uVar19 = (uVar19 >> 0x12 | uVar19 * 0x4000) + uVar18;
    uVar20 = ((uVar19 ^ uVar18) & uVar17 ^ uVar18) + iVar9 + uVar20 + 0x455a14ed;
    uVar20 = (uVar20 >> 0xc | uVar20 * 0x100000) + uVar19;
    uVar17 = ((uVar20 ^ uVar19) & uVar18 ^ uVar19) + iVar14 + uVar17 + 0xa9e3e905;
    uVar17 = (uVar17 >> 0x1b | uVar17 * 0x20) + uVar20;
    uVar18 = ((uVar17 ^ uVar20) & uVar19 ^ uVar20) + iVar3 + uVar18 + 0xfcefa3f8;
    uVar18 = (uVar18 >> 0x17 | uVar18 * 0x200) + uVar17;
    uVar19 = ((uVar18 ^ uVar17) & uVar20 ^ uVar17) + iVar8 + uVar19 + 0x676f02d9;
    uVar19 = (uVar19 >> 0x12 | uVar19 * 0x4000) + uVar18;
    uVar20 = ((uVar19 ^ uVar18) & uVar17 ^ uVar18) + iVar13 + uVar20 + 0x8d2a4c8a;
    uVar20 = (uVar20 >> 0xc | uVar20 * 0x100000) + uVar19;
    uVar17 = ((uVar20 ^ uVar19 ^ uVar18) + iVar6 + uVar17) - 0x5c6be;
    uVar17 = (uVar17 >> 0x1c | uVar17 * 0x10) + uVar20;
    uVar18 = (uVar17 ^ uVar20 ^ uVar19) + iVar9 + uVar18 + 0x8771f681;
    uVar18 = (uVar18 >> 0x15 | uVar18 * 0x800) + uVar17;
    uVar19 = (uVar18 ^ uVar17 ^ uVar20) + iVar12 + uVar19 + 0x6d9d6122;
    uVar19 = (uVar19 >> 0x10 | uVar19 * 0x10000) + uVar18;
    uVar20 = (uVar19 ^ uVar18 ^ uVar17) + iVar15 + uVar20 + 0xfde5380c;
    uVar20 = (uVar20 >> 9 | uVar20 * 0x800000) + uVar19;
    uVar17 = (uVar20 ^ uVar19 ^ uVar18) + iVar2 + uVar17 + 0xa4beea44;
    uVar17 = (uVar17 >> 0x1c | uVar17 * 0x10) + uVar20;
    uVar18 = (uVar17 ^ uVar20 ^ uVar19) + iVar5 + uVar18 + 0x4bdecfa9;
    uVar18 = (uVar18 >> 0x15 | uVar18 * 0x800) + uVar17;
    uVar19 = (uVar18 ^ uVar17 ^ uVar20) + iVar8 + uVar19 + 0xf6bb4b60;
    uVar19 = (uVar19 >> 0x10 | uVar19 * 0x10000) + uVar18;
    uVar20 = (uVar19 ^ uVar18 ^ uVar17) + iVar11 + uVar20 + 0xbebfbc70;
    uVar20 = (uVar20 >> 9 | uVar20 * 0x800000) + uVar19;
    uVar17 = (uVar20 ^ uVar19 ^ uVar18) + iVar14 + uVar17 + 0x289b7ec6;
    uVar17 = (uVar17 >> 0x1c | uVar17 * 0x10) + uVar20;
    uVar18 = (uVar17 ^ uVar20 ^ uVar19) + iVar1 + uVar18 + 0xeaa127fa;
    uVar18 = (uVar18 >> 0x15 | uVar18 * 0x800) + uVar17;
    uVar19 = (uVar18 ^ uVar17 ^ uVar20) + iVar4 + uVar19 + 0xd4ef3085;
    uVar19 = (uVar19 >> 0x10 | uVar19 * 0x10000) + uVar18;
    uVar20 = (uVar19 ^ uVar18 ^ uVar17) + iVar7 + uVar20 + 0x4881d05;
    uVar20 = (uVar20 >> 9 | uVar20 * 0x800000) + uVar19;
    uVar17 = (uVar20 ^ uVar19 ^ uVar18) + iVar10 + uVar17 + 0xd9d4d039;
    uVar17 = (uVar17 >> 0x1c | uVar17 * 0x10) + uVar20;
    uVar18 = (uVar17 ^ uVar20 ^ uVar19) + iVar13 + uVar18 + 0xe6db99e5;
    uVar18 = (uVar18 >> 0x15 | uVar18 * 0x800) + uVar17;
    uVar19 = (uVar18 ^ uVar17 ^ uVar20) + iVar16 + uVar19 + 0x1fa27cf8;
    uVar19 = (uVar19 >> 0x10 | uVar19 * 0x10000) + uVar18;
    uVar20 = (uVar19 ^ uVar18 ^ uVar17) + iVar3 + uVar20 + 0xc4ac5665;
    uVar20 = (uVar20 >> 9 | uVar20 * 0x800000) + uVar19;
    uVar17 = ((~uVar18 | uVar20) ^ uVar19) + iVar1 + uVar17 + 0xf4292244;
    uVar17 = (uVar17 >> 0x1a | uVar17 * 0x40) + uVar20;
    uVar18 = ((~uVar19 | uVar17) ^ uVar20) + iVar8 + uVar18 + 0x432aff97;
    uVar18 = (uVar18 >> 0x16 | uVar18 * 0x400) + uVar17;
    uVar19 = ((~uVar20 | uVar18) ^ uVar17) + iVar15 + uVar19 + 0xab9423a7;
    uVar19 = (uVar19 >> 0x11 | uVar19 * 0x8000) + uVar18;
    uVar20 = ((~uVar17 | uVar19) ^ uVar18) + iVar6 + uVar20 + 0xfc93a039;
    uVar20 = (uVar20 >> 0xb | uVar20 * 0x200000) + uVar19;
    uVar17 = ((~uVar18 | uVar20) ^ uVar19) + iVar13 + uVar17 + 0x655b59c3;
    uVar17 = (uVar17 >> 0x1a | uVar17 * 0x40) + uVar20;
    uVar18 = ((~uVar19 | uVar17) ^ uVar20) + iVar4 + uVar18 + 0x8f0ccc92;
    uVar18 = (uVar18 >> 0x16 | uVar18 * 0x400) + uVar17;
    uVar19 = (((~uVar20 | uVar18) ^ uVar17) + iVar11 + uVar19) - 0x100b83;
    uVar19 = (uVar19 >> 0x11 | uVar19 * 0x8000) + uVar18;
    uVar20 = ((~uVar17 | uVar19) ^ uVar18) + iVar2 + uVar20 + 0x85845dd1;
    uVar20 = (uVar20 >> 0xb | uVar20 * 0x200000) + uVar19;
    uVar17 = ((~uVar18 | uVar20) ^ uVar19) + iVar9 + uVar17 + 0x6fa87e4f;
    uVar17 = (uVar17 >> 0x1a | uVar17 * 0x40) + uVar20;
    uVar18 = ((~uVar19 | uVar17) ^ uVar20) + iVar16 + uVar18 + 0xfe2ce6e0;
    uVar18 = (uVar18 >> 0x16 | uVar18 * 0x400) + uVar17;
    uVar19 = ((~uVar20 | uVar18) ^ uVar17) + iVar7 + uVar19 + 0xa3014314;
    uVar19 = (uVar19 >> 0x11 | uVar19 * 0x8000) + uVar18;
    uVar20 = ((~uVar17 | uVar19) ^ uVar18) + iVar14 + uVar20 + 0x4e0811a1;
    uVar20 = (uVar20 >> 0xb | uVar20 * 0x200000) + uVar19;
    uVar17 = ((~uVar18 | uVar20) ^ uVar19) + iVar5 + uVar17 + 0xf7537e82;
    uVar17 = (uVar17 >> 0x1a | uVar17 * 0x40) + uVar20;
    uVar18 = ((~uVar19 | uVar17) ^ uVar20) + iVar12 + uVar18 + 0xbd3af235;
    uVar18 = (uVar18 >> 0x16 | uVar18 * 0x400) + uVar17;
    uVar19 = ((~uVar20 | uVar18) ^ uVar17) + iVar3 + uVar19 + 0x2ad7d2bb;
    uVar19 = (uVar19 >> 0x11 | uVar19 * 0x8000) + uVar18;
    uVar20 = ((~uVar17 | uVar19) ^ uVar18) + iVar10 + uVar20 + 0xeb86d391;
    local_2c = uVar17 + local_2c;
    local_28 = (uVar20 >> 0xb | uVar20 * 0x200000) + uVar19 + local_28;
    local_24 = uVar19 + local_24;
    local_20 = uVar18 + local_20;
  }
  *param_3 = local_2c;
  param_3[1] = local_28;
  param_3[2] = local_24;
  param_3[3] = local_20;
  return;
}



/* ---------------------------------------------------------------- */
/* md5_process_bytes @ 00035524  (432 bytes) */

void md5_process_bytes(void *param_1,uint param_2,int param_3)

{
  int iVar1;
  uint local_18;
  void *local_14;
  
  local_18 = param_2;
  local_14 = param_1;
  if (*(int *)(param_3 + 0x18) != 0) {
    iVar1 = *(int *)(param_3 + 0x18);
    if (0x80U - iVar1 < param_2) {
      local_18 = 0x80U - iVar1;
    }
    memcpy((void *)(param_3 + 0x1c + iVar1),param_1,local_18);
    *(uint *)(param_3 + 0x18) = *(int *)(param_3 + 0x18) + local_18;
    if (0x40 < iVar1 + local_18) {
      md5_process_block(param_3 + 0x1c,iVar1 + local_18 & 0xffffffc0,param_3);
      memcpy((void *)(param_3 + 0x1c),(void *)(param_3 + 0x1c + (iVar1 + local_18 & 0xffffffc0)),
             iVar1 + local_18 & 0x3f);
      *(uint *)(param_3 + 0x18) = iVar1 + local_18 & 0x3f;
    }
    local_14 = (void *)((int)param_1 + local_18);
    local_18 = param_2 - local_18;
  }
  if (0x40 < local_18) {
    md5_process_block(local_14,local_18 & 0xffffffc0,param_3);
    local_14 = (void *)((int)local_14 + (local_18 & 0xffffffc0));
    local_18 = local_18 & 0x3f;
  }
  if (local_18 != 0) {
    memcpy((void *)(param_3 + 0x1c),local_14,local_18);
    *(uint *)(param_3 + 0x18) = local_18;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* md5_init_ctx @ 000356d4  (116 bytes) */

void md5_init_ctx(undefined4 *param_1)

{
  *param_1 = 0x67452301;
  param_1[1] = 0xefcdab89;
  param_1[2] = 0x98badcfe;
  param_1[3] = 0x10325476;
  param_1[5] = 0;
  param_1[4] = param_1[5];
  param_1[6] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* md5_read_ctx @ 00035758  (116 bytes) */

undefined4 * md5_read_ctx(undefined4 *param_1,undefined4 *param_2)

{
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  param_2[2] = param_1[2];
  param_2[3] = param_1[3];
  return param_2;
}



/* ---------------------------------------------------------------- */
/* md5_finish_ctx @ 000357cc  (384 bytes) */

undefined4 md5_finish_ctx(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  uint uVar2;
  size_t local_1c;
  
  uVar2 = *(uint *)(param_1 + 0x18);
  *(uint *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + uVar2;
  if (*(uint *)(param_1 + 0x10) < uVar2) {
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  }
  if (uVar2 < 0x38) {
    local_1c = 0x38 - uVar2;
  }
  else {
    local_1c = 0x78 - uVar2;
  }
  memcpy((void *)(param_1 + 0x1c + uVar2),&fillbuf,local_1c);
  *(int *)(param_1 + 0x1c + uVar2 + local_1c) = *(int *)(param_1 + 0x10) << 3;
  *(uint *)(param_1 + uVar2 + local_1c + 0x20) =
       *(int *)(param_1 + 0x14) << 3 | *(uint *)(param_1 + 0x10) >> 0x1d;
  md5_process_block(param_1 + 0x1c,uVar2 + local_1c + 8,param_1);
  uVar1 = md5_read_ctx(param_1,param_2);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* md5_stream @ 00035954  (360 bytes) */

undefined4 md5_stream(FILE *param_1,undefined4 param_2)

{
  int iVar1;
  undefined1 auStack_10f4 [4168];
  undefined1 auStack_ac [156];
  uint local_10;
  size_t local_c;
  
  md5_init_ctx(auStack_ac);
  do {
    local_10 = 0;
    do {
      local_c = fread(auStack_10f4 + local_10,1,0x1000 - local_10,param_1);
      local_10 = local_10 + local_c;
      if (0xfff < local_10) break;
    } while (local_c != 0);
    if ((local_c == 0) && (iVar1 = ferror(param_1), iVar1 != 0)) {
      return 1;
    }
    if (local_c == 0) {
      if (local_10 != 0) {
        md5_process_bytes(auStack_10f4,local_10,auStack_ac);
      }
      md5_finish_ctx(auStack_ac,param_2);
      return 0;
    }
    md5_process_block(auStack_10f4,0x1000,auStack_ac);
  } while( true );
}



/* ---------------------------------------------------------------- */
/* md5_file @ 00035ac8  (400 bytes) */

undefined4 md5_file(char *param_1,undefined4 param_2,undefined4 param_3)

{
  FILE *__stream;
  int *piVar1;
  char *pcVar2;
  int iVar3;
  undefined4 local_20;
  
  __stream = fopen(param_1,"r");
  if (__stream == (FILE *)0x0) {
    piVar1 = __errno_location();
    pcVar2 = strerror(*piVar1);
    printf("md5sum: %s: %s\n",param_1,pcVar2);
    local_20 = 0;
  }
  else {
    iVar3 = md5_stream(__stream,param_3);
    if (iVar3 == 0) {
      if ((__stream == stdin) || (iVar3 = fclose(__stream), iVar3 != -1)) {
        local_20 = 1;
      }
      else {
        piVar1 = __errno_location();
        pcVar2 = strerror(*piVar1);
        printf("md5sum: %s: %s\n",param_1,pcVar2);
        local_20 = 0;
      }
    }
    else {
      piVar1 = __errno_location();
      pcVar2 = strerror(*piVar1);
      printf("md5sum: %s: %s\n",param_1,pcVar2);
      if (__stream != stdin) {
        fclose(__stream);
      }
      local_20 = 0;
    }
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* cWiFiStartTimer @ 00035c68  (40 bytes) */

void cWiFiStartTimer(void)

{
  gettimeofday((timeval *)&TimerStartVal,(__timezone_ptr_t)0x0);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiKillUdHcPc @ 00035c98  (104 bytes) */

undefined4 cWiFiKillUdHcPc(void)

{
  int iVar1;
  char acStack_3c [48];
  undefined4 local_c;
  
  local_c = 2;
  memcpy(acStack_3c,"killall udhcpc &> /dev/null",0x1c);
  iVar1 = system(acStack_3c);
  if (iVar1 == 0) {
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiStartDongleCheckTimer @ 00035d08  (40 bytes) */

void cWiFiStartDongleCheckTimer(void)

{
  gettimeofday((timeval *)&DongleCheckStartVal,(__timezone_ptr_t)0x0);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiTimeFromLastDongleCheck @ 00035d38  (72 bytes) */

int cWiFiTimeFromLastDongleCheck(void)

{
  gettimeofday((timeval *)&DongleCheckCurrentVal,(__timezone_ptr_t)0x0);
  return (int)DongleCheckCurrentVal - (int)DongleCheckStartVal;
}



/* ---------------------------------------------------------------- */
/* cWiFiCheckTimer @ 00035d8c  (72 bytes) */

int cWiFiCheckTimer(void)

{
  gettimeofday((timeval *)&TimerCurrentVal,(__timezone_ptr_t)0x0);
  return (int)TimerCurrentVal - (int)TimerStartVal;
}



/* ---------------------------------------------------------------- */
/* wpa_control_message_callback @ 00035de0  (32 bytes) */

void wpa_control_message_callback(void)

{
  return;
}



/* ---------------------------------------------------------------- */
/* do_wpa_command @ 00035e00  (204 bytes) */

undefined4 do_wpa_command(int param_1,char *param_2)

{
  size_t sVar1;
  int local_1c;
  undefined1 auStack_16 [10];
  undefined4 local_c;
  
  local_1c = 9;
  memset(auStack_16,0,9);
  if (param_1 == 0) {
    local_c = 0xffffffff;
  }
  else {
    sVar1 = strlen(param_2);
    local_c = wpa_ctrl_request(param_1,param_2,sVar1,auStack_16,&local_1c,
                               wpa_control_message_callback);
    auStack_16[local_1c] = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiStartWpaSupplicant @ 00035ed4  (188 bytes) */

int cWiFiStartWpaSupplicant(char *param_1,char *param_2)

{
  int iVar1;
  char acStack_90 [132];
  
  memcpy(acStack_90,"./wpa_supplicant -Dwext -i",0x1b);
  strcat(acStack_90,param_2);
  strcat(acStack_90," -c");
  strcat(acStack_90,param_1);
  strcat(acStack_90," -B");
  strcat(acStack_90,"&> /dev/null");
  iVar1 = system(acStack_90);
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* cWiFiOpenCtrlInterFace @ 00035fa4  (80 bytes) */

undefined4 cWiFiOpenCtrlInterFace(char *param_1,char *param_2)

{
  undefined4 uVar1;
  char acStack_48 [64];
  
  strcpy(acStack_48,param_1);
  strcat(acStack_48,param_2);
  uVar1 = wpa_ctrl_open(acStack_48);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cWiFiPopulateKnownApList @ 00035ff4  (388 bytes) */

undefined4 cWiFiPopulateKnownApList(void)

{
  int iVar1;
  size_t sVar2;
  undefined1 auStack_217 [387];
  char acStack_94 [128];
  undefined4 local_14;
  FILE *local_10;
  int local_c;
  
  local_14 = 0;
  local_10 = (FILE *)0x0;
  local_c = 0;
  memcpy(acStack_94,"../sys/settings",0x10);
  strcat(acStack_94,"/");
  strcat(acStack_94,"WiFiConnections.dat");
  ApStoreTableSize = 0;
  local_10 = fopen(acStack_94,"rb");
  if (local_10 == (FILE *)0x0) {
    local_14 = 0xffffffff;
  }
  else {
    while (sVar2 = fread(auStack_217,0x183,1,local_10), sVar2 == 1) {
      iVar1 = local_c * 0x183;
      local_c = local_c + 1;
      memcpy(ApStoreTable + iVar1,auStack_217,0x183);
    }
    fclose(local_10);
    ApStoreTableSize = local_c;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cWiFiStoreKnownApList @ 00036198  (468 bytes) */

int cWiFiStoreKnownApList(void)

{
  undefined1 auStack_217 [386];
  byte local_95;
  char acStack_94 [128];
  int local_14;
  FILE *local_10;
  int local_c;
  
  local_14 = 0;
  local_10 = (FILE *)0x0;
  local_c = 0;
  memcpy(acStack_94,"../sys/settings",0x10);
  strcat(acStack_94,"/");
  strcat(acStack_94,"WiFiConnections.dat");
  local_10 = fopen(acStack_94,"wb");
  if (local_10 == (FILE *)0x0) {
    local_14 = -1;
  }
  else {
    for (local_c = 0; local_c < ApTableSize; local_c = local_c + 1) {
      if ((ApTable[local_c * 0x183 + 0x182] & 8) != 0) {
        memcpy(auStack_217,ApTable + local_c * 0x183,0x183);
        local_95 = local_95 & 0x7c;
        fwrite(auStack_217,0x183,1,local_10);
      }
    }
    local_14 = ApTableSize;
    fclose(local_10);
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cWiFiRestoreActualApRecord @ 00036390  (92 bytes) */

void cWiFiRestoreActualApRecord(int param_1)

{
  memcpy(ApTable + param_1 * 0x183,TempApStorage,0x183);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiPreserveActualApRecord @ 000363fc  (92 bytes) */

void cWiFiPreserveActualApRecord(int param_1)

{
  memcpy(TempApStorage,ApTable + param_1 * 0x183,0x183);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMoveUpInStoreList @ 00036468  (160 bytes) */

void cWiFiMoveUpInStoreList(int param_1)

{
  if (0 < param_1) {
    memcpy(ApTable + param_1 * 0x183 + 0x16ad,ApStoreTable + param_1 * 0x183,0x183);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMoveDownInStoreList @ 00036514  (156 bytes) */

void cWiFiMoveDownInStoreList(int param_1)

{
  if (param_1 < 0xe) {
    memcpy(ApStoreTable + (param_1 + 1) * 0x183,ApStoreTable + param_1 * 0x183,0x183);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMoveUpInActualList @ 000365bc  (160 bytes) */

void cWiFiMoveUpInActualList(int param_1)

{
  if (0 < param_1) {
    memcpy(Mode2InBuf + param_1 * 0x183 + 0x379,ApTable + param_1 * 0x183,0x183);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMoveDownInActualList @ 00036668  (156 bytes) */

void cWiFiMoveDownInActualList(int param_1)

{
  if (param_1 < 0xe) {
    memcpy(ApTable + (param_1 + 1) * 0x183,ApTable + param_1 * 0x183,0x183);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMoveUpInList @ 00036710  (184 bytes) */

void cWiFiMoveUpInList(int param_1)

{
  if (0 < param_1) {
    cWiFiPreserveActualApRecord(param_1 + -1);
    memcpy(Mode2InBuf + param_1 * 0x183 + 0x379,ApTable + param_1 * 0x183,0x183);
    cWiFiRestoreActualApRecord(param_1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiRemoveNetwork @ 000367d4  (268 bytes) */

undefined4 cWiFiRemoveNetwork(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"REMOVE_NETWORK all",0x12,acStack_1a,&local_20,0);
    sleep(3);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiTcpClose @ 000368f0  (316 bytes) */

undefined4 cWiFiTcpClose(void)

{
  int iVar1;
  undefined4 local_9c;
  undefined4 local_98;
  undefined1 auStack_94 [128];
  ssize_t local_14;
  undefined4 local_10;
  int local_c;
  
  local_10 = 0;
  WiFiStatus = 1;
  local_9c = 1;
  local_98 = 0;
  local_c = setsockopt(TcpConnectionSocket,1,0xd,&local_9c,8);
  iVar1 = shutdown(TcpConnectionSocket,2);
  if (iVar1 < 0) {
    do {
      local_14 = read(TcpConnectionSocket,auStack_94,100);
      if (local_14 < 0) {
        WiFiConnectionState = 0xc;
        WiFiStatus = 0;
        TcpConnectionSocket = 0;
        return local_10;
      }
    } while (local_14 != 0);
  }
  TcpConnectionSocket = 0;
  WiFiStatus = 0;
  WiFiConnectionState = 0xc;
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiUdpClientClose @ 00036a3c  (156 bytes) */

void cWiFiUdpClientClose(void)

{
  int iVar1;
  
  WiFiStatus = 2;
  WiFiConnectionState = 2;
  BeaconTx = 0;
  iVar1 = close(UdpSocketDescriptor);
  if (iVar1 == 0) {
    WiFiStatus = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMoveDownInList @ 00036aec  (180 bytes) */

void cWiFiMoveDownInList(int param_1)

{
  if (param_1 < 0xe) {
    cWiFiPreserveActualApRecord(param_1 + 1);
    memcpy(ApTable + (param_1 + 1) * 0x183,ApTable + param_1 * 0x183,0x183);
    cWiFiRestoreActualApRecord(param_1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiDeleteInList @ 00036bac  (340 bytes) */

void cWiFiDeleteInList(int param_1)

{
  int local_c;
  
  WiFiStatus = 2;
  if ((param_1 < ApTableSize) && (local_c = param_1, (ApTable[0x182] & 2) == 0)) {
    while (local_c = local_c + 1, local_c < ApTableSize + 1) {
      memcpy(Mode2InBuf + local_c * 0x183 + 0x379,ApTable + local_c * 0x183,0x183);
    }
    ApTableSize = ApTableSize + -1;
    WiFiStatus = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiDeleteInStoreList @ 00036d14  (264 bytes) */

void cWiFiDeleteInStoreList(int param_1)

{
  int local_c;
  
  if (param_1 < ApStoreTableSize) {
    for (local_c = param_1; local_c < ApStoreTableSize + -1; local_c = local_c + 1) {
      memcpy(ApStoreTable + local_c * 0x183,ApStoreTable + (local_c + 1) * 0x183,0x183);
    }
    ApStoreTableSize = ApStoreTableSize + -1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWifiMoveAllActualDown @ 00036e2c  (72 bytes) */

void cWifiMoveAllActualDown(int param_1)

{
  int iVar1;
  int local_c;
  
  local_c = param_1 + -1;
  do {
    iVar1 = local_c + -1;
    cWiFiMoveDownInActualList(local_c);
    local_c = iVar1;
  } while (-1 < iVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMoveAllStoreDown @ 00036e74  (72 bytes) */

void cWiFiMoveAllStoreDown(int param_1)

{
  int iVar1;
  int local_c;
  
  local_c = param_1 + -1;
  do {
    iVar1 = local_c + -1;
    cWiFiMoveDownInStoreList(local_c);
    local_c = iVar1;
  } while (-1 < iVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiCopyStoreToActual @ 00036ebc  (124 bytes) */

void cWiFiCopyStoreToActual(int param_1,int param_2)

{
  memcpy(ApTable + param_1 * 0x183,ApStoreTable + param_2 * 0x183,0x183);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiCopyActualToStore @ 00036f48  (124 bytes) */

void cWiFiCopyActualToStore(int param_1,int param_2)

{
  memcpy(ApStoreTable + param_2 * 0x183,ApTable + param_1 * 0x183,0x183);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiCheckAndDelete @ 00036fd4  (288 bytes) */

int cWiFiCheckAndDelete(int param_1)

{
  int iVar1;
  int local_14;
  int local_10;
  int local_c;
  
  local_10 = 2;
  local_c = 0;
  while( true ) {
    if (ApStoreTableSize <= local_c) break;
    iVar1 = strcmp(ApTable + param_1 * 0x183,ApStoreTable + local_c * 0x183);
    if (iVar1 == 0) {
      local_14 = local_c;
      local_10 = 0;
    }
    local_c = local_c + 1;
  }
  if (local_10 == 0) {
    cWiFiDeleteInStoreList(local_14);
    ApStoreTableSize = ApStoreTableSize + -1;
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiAddToKnownApList @ 00037104  (216 bytes) */

void cWiFiAddToKnownApList(undefined4 param_1)

{
  int local_c;
  
  if (ApStoreTableSize < 0xf) {
    local_c = ApStoreTableSize;
  }
  else {
    local_c = ApStoreTableSize + -1;
  }
  cWiFiMoveAllStoreDown(local_c);
  cWiFiCopyActualToStore(param_1,0);
  ApStoreTableSize = ApStoreTableSize + 1;
  if (0xf < ApStoreTableSize) {
    ApStoreTableSize = 0xf;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiPreserveStorageApRecord @ 000371e4  (92 bytes) */

void cWiFiPreserveStorageApRecord(int param_1)

{
  memcpy(TempApStorage,ApStoreTable + param_1 * 0x183,0x183);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiRestoreStorageApRecord @ 00037250  (92 bytes) */

void cWiFiRestoreStorageApRecord(int param_1)

{
  memcpy(ApStoreTable + param_1 * 0x183,TempApStorage,0x183);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMergeActualAndKnownTable @ 000372bc  (980 bytes) */

undefined4 cWiFiMergeActualAndKnownTable(void)

{
  bool bVar1;
  int iVar2;
  int local_24;
  int local_20;
  int local_18;
  int local_14;
  
  local_18 = 0;
  for (local_24 = 0; local_24 < ApStoreTableSize; local_24 = local_24 + 1) {
    local_20 = 0;
    bVar1 = true;
    do {
      iVar2 = strcmp(ApTable + local_20 * 0x183,ApStoreTable + local_24 * 0x183);
      if (iVar2 == 0) {
        local_14 = local_20;
        while( true ) {
          if (local_14 <= local_18) break;
          cWiFiMoveDownInActualList(local_14 + -1);
          local_14 = local_14 + -1;
        }
        cWiFiCopyStoreToActual(local_24,local_18);
        ApTable[local_18 * 0x183 + 0x182] = ApTable[local_18 * 0x183 + 0x182] | 9;
        bVar1 = false;
        local_18 = local_18 + 1;
      }
      if ((bVar1) && (local_20 = local_20 + 1, 0xf < local_20)) {
        bVar1 = false;
        cWiFiCopyStoreToActual(ApTableSize,local_24);
        ApTable[ApTableSize * 0x183 + 0x182] = ApTable[ApTableSize * 0x183 + 0x182] | 8;
        ApTable[ApTableSize * 0x183 + 0x182] = ApTable[ApTableSize * 0x183 + 0x182] & 0xfd;
        ApTable[ApTableSize * 0x183 + 0x182] = ApTable[ApTableSize * 0x183 + 0x182] & 0xfe;
        ApTableSize = ApTableSize + 1;
      }
    } while (bVar1);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cWiFiTerminate @ 000376a8  (260 bytes) */

undefined4 cWiFiTerminate(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"TERMINATE",9,acStack_1a,&local_20,0);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiAddNetwork @ 000377bc  (252 bytes) */

undefined4 cWiFiAddNetwork(void)

{
  int local_94;
  char local_90 [128];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_94 = 0x7f;
  memset(local_90,0,0x7f);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"ADD_NETWORK",0xb,local_90,&local_94,0);
    sleep(3);
    local_90[local_94] = '\0';
    if ((local_90[0] == '0') && (local_90[1] == '\n')) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetScanSsidToOne @ 000378c4  (356 bytes) */

undefined4 cWiFiSetScanSsidToOne(void)

{
  int iVar1;
  size_t sVar2;
  char *pcVar3;
  int local_a8;
  char acStack_a2 [128];
  char acStack_22 [10];
  undefined4 local_18;
  undefined4 local_14;
  
  local_18 = 2;
  local_a8 = 9;
  WiFiStatus = 1;
  memset(acStack_22,0,9);
  if (ctrl_conn != 0) {
    memcpy(acStack_a2,"SET_NETWORK 0 scan_ssid 1",0x1a);
    iVar1 = ctrl_conn;
    sVar2 = strlen(acStack_a2);
    local_14 = wpa_ctrl_request(iVar1,acStack_a2,sVar2,acStack_22,&local_a8,0);
    acStack_22[local_a8] = '\0';
    pcVar3 = strstr(acStack_22,"OK");
    if (pcVar3 == (char *)0x0) {
      WiFiStatus = 2;
    }
    else {
      local_18 = 0;
      WiFiStatus = 0;
    }
  }
  return local_18;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetSsid @ 00037a3c  (404 bytes) */

undefined4 cWiFiSetSsid(char *param_1)

{
  int iVar1;
  size_t sVar2;
  char *pcVar3;
  int local_a8;
  char acStack_a2 [128];
  char acStack_22 [10];
  undefined4 local_18;
  undefined4 local_14;
  
  local_18 = 2;
  local_a8 = 9;
  WiFiStatus = 1;
  memset(acStack_22,0,9);
  if (ctrl_conn != 0) {
    memcpy(acStack_a2,"SET_NETWORK 0 ssid \"",0x15);
    strcat(acStack_a2,param_1);
    strcat(acStack_a2,"\"");
    iVar1 = ctrl_conn;
    sVar2 = strlen(acStack_a2);
    local_14 = wpa_ctrl_request(iVar1,acStack_a2,sVar2,acStack_22,&local_a8,0);
    acStack_22[local_a8] = '\0';
    pcVar3 = strstr(acStack_22,"OK");
    if (pcVar3 == (char *)0x0) {
      WiFiStatus = 2;
    }
    else {
      local_18 = 0;
      WiFiStatus = 0;
    }
  }
  return local_18;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetKeyManagToWpa2 @ 00037be8  (260 bytes) */

undefined4 cWiFiSetKeyManagToWpa2(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"SET_NETWORK 0 key_mgmt WPA-PSK",0x1e,acStack_1a,&local_20,
                               0);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetKeyManagToNone @ 00037cfc  (260 bytes) */

undefined4 cWiFiSetKeyManagToNone(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"SET_NETWORK 0 key_mgmt NONE",0x1b,acStack_1a,&local_20,0);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetPsk @ 00037e10  (312 bytes) */

undefined4 cWiFiSetPsk(char *param_1)

{
  int iVar1;
  size_t sVar2;
  char *pcVar3;
  int local_a8;
  char acStack_a2 [128];
  char acStack_22 [10];
  undefined4 local_18;
  undefined4 local_14;
  
  local_18 = 2;
  local_a8 = 9;
  memset(acStack_22,0,9);
  if (ctrl_conn != 0) {
    memcpy(acStack_a2,"SET_NETWORK 0 psk ",0x13);
    strcat(acStack_a2,param_1);
    iVar1 = ctrl_conn;
    sVar2 = strlen(acStack_a2);
    local_14 = wpa_ctrl_request(iVar1,acStack_a2,sVar2,acStack_22,&local_a8,0);
    acStack_22[local_a8] = '\0';
    pcVar3 = strstr(acStack_22,"OK");
    if (pcVar3 != (char *)0x0) {
      local_18 = 0;
    }
  }
  return local_18;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetApMacAddr @ 00037f58  (156 bytes) */

undefined4 cWiFiGetApMacAddr(char *param_1,int param_2)

{
  undefined4 local_c;
  
  local_c = 2;
  if (param_2 <= ApTableSize + -1) {
    strcpy(param_1,ApTable + param_2 * 0x183);
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetEncryptToWpa2 @ 00038000  (240 bytes) */

void cWiFiSetEncryptToWpa2(int param_1)

{
  WiFiStatus = 1;
  ApTable[param_1 * 0x183 + 0x182] = ApTable[param_1 * 0x183 + 0x182] | 4;
  memcpy(ApTable + param_1 * 0x183 + 0x1b,&DAT_0003efe0,5);
  WiFiStatus = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetEncryptToNone @ 00038104  (240 bytes) */

void cWiFiSetEncryptToNone(int param_1)

{
  WiFiStatus = 1;
  ApTable[param_1 * 0x183 + 0x182] = ApTable[param_1 * 0x183 + 0x182] & 0xfb;
  memcpy(ApTable + param_1 * 0x183 + 0x1b,&DAT_0003efe8,5);
  WiFiStatus = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetKnown @ 00038208  (144 bytes) */

void cWiFiSetKnown(int param_1)

{
  ApTable[param_1 * 0x183 + 0x182] = ApTable[param_1 * 0x183 + 0x182] | 8;
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiDeleteAsKnown @ 000382a4  (160 bytes) */

void cWiFiDeleteAsKnown(int param_1)

{
  WiFiStatus = 0;
  ApTable[param_1 * 0x183 + 0x182] = ApTable[param_1 * 0x183 + 0x182] & 0xf7;
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiAddHidden @ 00038354  (724 bytes) */

undefined4 cWiFiAddHidden(char *param_1,char *param_2,undefined4 param_3)

{
  char *pcVar1;
  int iVar2;
  undefined4 local_10;
  int local_c;
  
  local_10 = 2;
  if (ApTableSize < 0x10) {
    local_c = ApTableSize;
    ApTableSize = ApTableSize + 1;
    if (0xf < ApTableSize) {
      ApTableSize = 0x10;
    }
  }
  else {
    ApTableSize = 0x10;
    local_c = 0xf;
  }
  ApTable[local_c * 0x183 + 0x182] = 0;
  strcpy(ApTable + local_c * 0x183 + 0x9c,param_1);
  pcVar1 = strstr(param_2,"WPA2");
  if (pcVar1 != (char *)0x0) {
    ApTable[local_c * 0x183 + 0x182] = ApTable[local_c * 0x183 + 0x182] | 4;
    memcpy(ApTable + local_c * 0x183 + 0x1b,&DAT_0003efe0,5);
  }
  ApTable[local_c * 0x183 + 0x182] = ApTable[local_c * 0x183 + 0x182] | 8;
  iVar2 = cWiFiMakePsk(param_1,param_3,local_c);
  if (iVar2 == 0) {
    local_10 = 0;
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetHiddenMacAddr @ 0003863c  (472 bytes) */

undefined4 cWiFiGetHiddenMacAddr(char *param_1,int param_2)

{
  char *pcVar1;
  __ssize_t _Var2;
  size_t sStack_3c;
  char *local_38;
  char acStack_34 [32];
  undefined4 local_14;
  FILE *local_10;
  char *local_c;
  
  local_14 = 2;
  if (param_2 <= ApTableSize + -1) {
    memcpy(acStack_34,"iwconfig",9);
    strcat(acStack_34," ");
    strcat(acStack_34,(char *)&LogicalIfName);
    local_10 = popen(acStack_34,"r");
    if (local_10 != (FILE *)0x0) {
      local_38 = (char *)0x0;
      do {
        _Var2 = getline(&local_38,&sStack_3c,local_10);
        if ((_Var2 < 1) || (local_38 == (char *)0x0)) goto LAB_000387c0;
        pcVar1 = strstr(local_38,"Access Point:");
        local_38 = pcVar1;
      } while (pcVar1 == (char *)0x0);
      local_38 = pcVar1 + 0xe;
      local_c = pcVar1 + 0x1f;
      *local_c = '\0';
      strcpy(param_1,local_38);
      local_14 = 0;
    }
LAB_000387c0:
    pclose(local_10);
    strcpy(ApTable + param_2 * 0x183,param_1);
    local_14 = 0;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetIpAddr @ 00038834  (140 bytes) */

undefined4 cWiFiGetIpAddr(char *param_1)

{
  char *pcVar1;
  undefined4 local_c;
  
  local_c = 2;
  pcVar1 = strstr(MyIp4Address,"???");
  if (pcVar1 == (char *)0x0) {
    strcpy(param_1,MyIp4Address);
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetMyMacAddr @ 000388cc  (140 bytes) */

undefined4 cWiFiGetMyMacAddr(char *param_1)

{
  char *pcVar1;
  undefined4 local_c;
  
  local_c = 2;
  pcVar1 = strstr(MyHwMacAddress,"??");
  if (pcVar1 == (char *)0x0) {
    strcpy(param_1,MyHwMacAddress);
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiFindMacAddr @ 00038964  (504 bytes) */

undefined4 cWiFiFindMacAddr(void)

{
  char cVar1;
  char *pcVar2;
  __ssize_t _Var3;
  char *pcVar4;
  size_t sStack_44;
  char *local_40;
  char acStack_3c [32];
  undefined4 local_1c;
  FILE *local_18;
  char *local_14;
  char *local_10;
  char *local_c;
  
  local_1c = 2;
  memcpy(acStack_3c,"ifconfig",9);
  strcat(acStack_3c," ");
  strcat(acStack_3c,(char *)&LogicalIfName);
  local_18 = popen(acStack_3c,"r");
  if (local_18 != (FILE *)0x0) {
    local_40 = (char *)0x0;
    do {
      _Var3 = getline(&local_40,&sStack_44,local_18);
      if ((_Var3 < 1) || (local_40 == (char *)0x0)) goto LAB_00038b44;
      pcVar2 = strstr(local_40,"HWaddr");
      local_40 = pcVar2;
    } while (pcVar2 == (char *)0x0);
    local_40 = pcVar2 + 7;
    local_c = pcVar2 + 0x18;
    *local_c = '\0';
    pcVar2 = local_40;
    pcVar4 = local_40;
    do {
      while (local_10 = pcVar4, local_14 = pcVar2, *local_14 == ':') {
        pcVar4 = local_10;
        pcVar2 = local_14 + 1;
      }
      *local_10 = *local_14;
      cVar1 = *local_10;
      pcVar2 = local_14 + 1;
      local_14 = local_14 + 1;
      pcVar4 = local_10 + 1;
      local_10 = local_10 + 1;
    } while (cVar1 != '\0');
    strcpy(MyHwMacAddress,local_40);
    local_1c = 0;
  }
LAB_00038b44:
  pclose(local_18);
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cWiFiDeepDongleSearch @ 00038b78  (40 bytes) */

undefined4 cWiFiDeepDongleSearch(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cWiFiKnownDongleAttached @ 00038ba0  (40 bytes) */

undefined4 cWiFiKnownDongleAttached(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cWiFiFindIpAddr @ 00038bc8  (732 bytes) */

undefined4 cWiFiFindIpAddr(void)

{
  char *pcVar1;
  __ssize_t _Var2;
  int local_4c;
  int local_48;
  int local_44;
  int iStack_40;
  size_t sStack_3c;
  char *local_38;
  char acStack_34 [32];
  undefined4 local_14;
  FILE *local_10;
  char *local_c;
  
  local_14 = 2;
  memcpy(acStack_34,"ifconfig",9);
  strcat(acStack_34," ");
  strcat(acStack_34,(char *)&LogicalIfName);
  local_10 = popen(acStack_34,"r");
  if (local_10 != (FILE *)0x0) {
    local_38 = (char *)0x0;
    do {
      do {
        do {
          do {
            _Var2 = getline(&local_38,&sStack_3c,local_10);
            if ((_Var2 < 1) || (local_38 == (char *)0x0)) goto LAB_00038e8c;
            local_38 = strstr(local_38,"inet addr:");
          } while (local_38 == (char *)0x0);
          local_38 = local_38 + 10;
          local_c = strchr(local_38,0x20);
        } while (local_c == (char *)0x0);
        *local_c = '\0';
        strcpy(MyIp4Address,local_38);
        local_38 = local_c + 1;
        local_38 = strstr(local_38,"Bcast:");
      } while (local_38 == (char *)0x0);
      local_38 = local_38 + 6;
      local_c = strchr(local_38,0x20);
    } while (local_c == (char *)0x0);
    *local_c = '\0';
    strcpy(MyBroadCastAdr,local_38);
    pcVar1 = strstr(MyBroadCastAdr,"0.0.0.0");
    if (pcVar1 != (char *)0x0) {
      sscanf(MyIp4Address,"%d.%d.%d.%d",&local_4c,&local_48,&local_44,&iStack_40);
      sprintf(MyBroadCastAdr,"%d.%d.%d.%d",local_4c,local_48,local_44,0xff);
    }
    local_14 = 0;
LAB_00038e8c:
    pclose(local_10);
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cWiFiRequestIpAdr @ 00038ed0  (152 bytes) */

undefined4 cWiFiRequestIpAdr(char *param_1)

{
  int iVar1;
  char acStack_44 [48];
  undefined4 local_14;
  
  local_14 = 2;
  memcpy(acStack_44,"udhcpc -t5 -A2 -nq -i",0x16);
  strcat(acStack_44,param_1);
  strcat(acStack_44," &> /dev/null");
  iVar1 = system(acStack_44);
  if (iVar1 == 0) {
    cWiFiFindIpAddr();
    local_14 = 0;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetPairWiseCcmp @ 00038f74  (260 bytes) */

undefined4 cWiFiSetPairWiseCcmp(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"SET_NETWORK 0 pairwise CCMP TKIP",0x20,acStack_1a,
                               &local_20,0);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetGroupCcmp @ 00039088  (260 bytes) */

undefined4 cWiFiSetGroupCcmp(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"SET_NETWORK 0 group CCMP TKIP",0x1d,acStack_1a,&local_20,0
                              );
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetProtoRsn @ 0003919c  (260 bytes) */

undefined4 cWiFiSetProtoRsn(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"SET_NETWORK 0 proto RSN",0x17,acStack_1a,&local_20,0);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetEnableNetwork @ 000392b0  (260 bytes) */

undefined4 cWiFiSetEnableNetwork(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"ENABLE_NETWORK 0",0x10,acStack_1a,&local_20,0);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiWpaStatus @ 000393c4  (260 bytes) */

undefined4 cWiFiWpaStatus(void)

{
  char *pcVar1;
  int local_114;
  char acStack_110 [256];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_114 = 0xff;
  memset(acStack_110,0,0xff);
  do {
    if (ctrl_conn != 0) {
      local_c = wpa_ctrl_request(ctrl_conn,"STATUS",6,acStack_110,&local_114,0);
      acStack_110[local_114] = '\0';
    }
    pcVar1 = strstr(acStack_110,"bssid");
  } while (pcVar1 == (char *)0x0);
  return 0;
}



/* ---------------------------------------------------------------- */
/* cWiFiDisconnect @ 000394dc  (268 bytes) */

undefined4 cWiFiDisconnect(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"DISCONNECT",10,acStack_1a,&local_20,0);
    sleep(2);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiReconnect @ 000395f8  (260 bytes) */

undefined4 cWiFiReconnect(void)

{
  char *pcVar1;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_20 = 9;
  memset(acStack_1a,0,9);
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,"RECONNECT",9,acStack_1a,&local_20,0);
    acStack_1a[local_20] = '\0';
    pcVar1 = strstr(acStack_1a,"OK");
    if (pcVar1 != (char *)0x0) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetName @ 0003970c  (212 bytes) */

undefined4 cWiFiGetName(char *param_1,int param_2,byte param_3)

{
  undefined4 local_c;
  
  local_c = 2;
  if (ApTable[param_2 * 0x183 + 0x9c] != '\0') {
    strncpy(param_1,ApTable + param_2 * 0x183 + 0x9c,param_3 - 1);
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetName @ 000397e8  (124 bytes) */

undefined4 cWiFiSetName(char *param_1,int param_2)

{
  strcpy(ApTable + param_2 * 0x183 + 0x9c,param_1);
  WiFiStatus = 0;
  return 0;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetFlags @ 00039870  (88 bytes) */

undefined1 cWiFiGetFlags(int param_1)

{
  return ApTable[param_1 * 0x183 + 0x182];
}



/* ---------------------------------------------------------------- */
/* cWiFiClearAll @ 000398d4  (236 bytes) */

void cWiFiClearAll(void)

{
  int local_c;
  
  if (1 < ApTableSize) {
    for (local_c = 0; local_c < ApTableSize; local_c = local_c + 1) {
      ApTable[local_c * 0x183 + 0x182] = ApTable[local_c * 0x183 + 0x182] & 0xfd;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiTcpShutDown @ 000399d0  (96 bytes) */

void cWiFiTcpShutDown(int param_1)

{
  undefined1 auStack_8c [128];
  ssize_t local_c;
  
  shutdown(param_1,2);
  do {
    local_c = read(param_1,auStack_8c,100);
    if (local_c < 0) break;
  } while (local_c != 0);
  close(param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiCleanUpOldStuff @ 00039a30  (40 bytes) */

void cWiFiCleanUpOldStuff(void)

{
  cWiFiTcpClose();
  cWiFiUdpClientClose();
  cWiFiDisconnect();
  cWiFiKillUdHcPc();
  cWiFiRemoveNetwork();
  sleep(3);
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiMakeConnectionToAp @ 00039a58  (816 bytes) */

undefined4 cWiFiMakeConnectionToAp(int param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  undefined4 local_20;
  undefined4 local_14;
  int local_c;
  
  local_14 = 2;
  bVar1 = true;
  local_c = 0;
  do {
    iVar2 = cWiFiAddNetwork();
    if (iVar2 == 0) {
      bVar1 = false;
      break;
    }
    sleep(3);
    cWiFiRemoveNetwork();
    local_c = local_c + 1;
  } while (local_c < 3);
  if (bVar1) {
    local_20 = 2;
  }
  else {
    iVar2 = cWiFiSetSsid(param_1 * 0x183 + 0x49fe4);
    if (iVar2 == 0) {
      iVar2 = cWiFiSetScanSsidToOne();
      if (iVar2 == 0) {
        if ((ApTable[param_1 * 0x183 + 0x182] & 4) == 0) {
          iVar2 = cWiFiSetKeyManagToNone();
          if (iVar2 != 0) {
            return 2;
          }
        }
        else {
          iVar2 = cWiFiSetKeyManagToWpa2();
          if (iVar2 != 0) {
            return 2;
          }
          if (ApTable[param_1 * 0x183 + 0xde] == '\0') {
            return 2;
          }
          iVar2 = cWiFiSetPsk(param_1 * 0x183 + 0x4a026);
          if (iVar2 != 0) {
            return 2;
          }
          iVar2 = cWiFiSetPairWiseCcmp();
          if (iVar2 != 0) {
            return 2;
          }
          iVar2 = cWiFiSetGroupCcmp();
          if (iVar2 != 0) {
            return 2;
          }
          iVar2 = cWiFiSetProtoRsn();
          if (iVar2 != 0) {
            return 2;
          }
        }
        iVar2 = cWiFiSetEnableNetwork();
        if (iVar2 == 0) {
          sleep(1);
          cWiFiReconnect();
          memcpy(MyIp4Address,&DAT_0003f014,4);
          cWiFiKillUdHcPc();
          sleep(1);
          cWiFiRequestIpAdr(&LogicalIfName);
          pcVar3 = strstr(MyIp4Address,"???");
          if (pcVar3 == (char *)0x0) {
            local_14 = 0;
          }
          local_20 = local_14;
        }
        else {
          local_20 = 2;
        }
      }
      else {
        local_20 = 2;
      }
    }
    else {
      local_20 = 2;
    }
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* cWiFiClearConnectFlags @ 00039da0  (236 bytes) */

void cWiFiClearConnectFlags(void)

{
  int local_c;
  
  if (1 < ApTableSize) {
    for (local_c = 0; local_c < ApTableSize; local_c = local_c + 1) {
      ApTable[local_c * 0x183 + 0x182] = ApTable[local_c * 0x183 + 0x182] & 0xfd;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiConnectToAp @ 00039e9c  (324 bytes) */

undefined4 cWiFiConnectToAp(undefined4 param_1)

{
  int iVar1;
  undefined4 local_c;
  
  local_c = 2;
  WiFiStatus = 1;
  cWiFiClearConnectFlags();
  iVar1 = cWiFiMakeConnectionToAp(param_1);
  if (iVar1 == 0) {
    local_c = 0;
    cWiFiPreserveActualApRecord(param_1);
    cWifiMoveAllActualDown(param_1);
    cWiFiRestoreActualApRecord(0);
    cWiFiCheckAndDelete(0);
    ApTable[0x182] = ApTable[0x182] | 10;
    cWiFiAddToKnownApList(0);
    WiFiConnectionState = 9;
    WiFiStatus = 0;
  }
  else {
    WiFiConnectionState = 3;
    WiFiStatus = 2;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiMakePsk @ 00039ff0  (588 bytes) */

int cWiFiMakePsk(char *param_1,char *param_2,int param_3)

{
  __ssize_t _Var1;
  size_t sVar2;
  size_t sStack_64;
  char *local_60;
  char acStack_5c [64];
  int local_1c;
  FILE *local_18;
  int local_14;
  
  local_1c = 0;
  WiFiStatus = 1;
  memcpy(acStack_5c,&DAT_0003f118,1);
  strcat(acStack_5c,"./wpa_passphrase \"");
  strcat(acStack_5c,param_1);
  strcat(acStack_5c,"\" ");
  strcat(acStack_5c,param_2);
  local_18 = popen(acStack_5c,"r");
  if (local_18 != (FILE *)0x0) {
    local_60 = (char *)0x0;
    for (local_14 = 0; local_14 < 4; local_14 = local_14 + 1) {
      _Var1 = getline(&local_60,&sStack_64,local_18);
      if ((0 < _Var1) && (local_60 != (char *)0x0)) {
        local_1c = 0;
      }
    }
    if (local_1c == 0) {
      strcpy(ApTable + param_3 * 0x183 + 0xde,local_60 + 5);
      sVar2 = strlen(ApTable + param_3 * 0x183 + 0xde);
      ApTable[param_3 * 0x183 + sVar2 + 0xdd] = 0;
      WiFiStatus = 0;
    }
    pclose(local_18);
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetIndexFromName @ 0003a258  (228 bytes) */

undefined4 cWiFiGetIndexFromName(char *param_1,undefined1 *param_2)

{
  int iVar1;
  int iVar2;
  int local_14;
  
  local_14 = 0;
  iVar1 = cWiFiGetApListSize();
  while( true ) {
    if (iVar1 + 1 <= local_14) {
      return 2;
    }
    iVar2 = strcmp(ApTable + local_14 * 0x183 + 0x9c,param_1);
    if (iVar2 == 0) break;
    local_14 = local_14 + 1;
  }
  *param_2 = (char)local_14;
  return 0;
}



/* ---------------------------------------------------------------- */
/* cWiFiIsItAFriend @ 0003a344  (188 bytes) */

undefined4 cWiFiIsItAFriend(char *param_1)

{
  int iVar1;
  int local_10;
  
  local_10 = 0;
  while( true ) {
    if (ApStoreTableSize <= local_10) {
      return 0x80;
    }
    iVar1 = strcmp(param_1,ApStoreTable + local_10 * 0x183);
    if (iVar1 == 0) break;
    local_10 = local_10 + 1;
  }
  return 8;
}



/* ---------------------------------------------------------------- */
/* cWiFiSortBySignalLevel @ 0003a40c  (536 bytes) */

void cWiFiSortBySignalLevel(void)

{
  int iVar1;
  undefined1 auStack_19b [387];
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  
  local_14 = 0;
  for (local_c = 0; local_18 = -0x78, local_c < ApTableSize; local_c = local_c + 1) {
    for (local_10 = local_c; local_10 < ApTableSize; local_10 = local_10 + 1) {
      iVar1 = atoi(ApTable + local_10 * 0x183 + 0x17);
      if (local_18 < iVar1) {
        local_14 = local_10;
        local_18 = atoi(ApTable + local_10 * 0x183 + 0x17);
      }
    }
    memcpy(auStack_19b,ApTable + local_c * 0x183,0x183);
    memcpy(ApTable + local_c * 0x183,ApTable + local_14 * 0x183,0x183);
    memcpy(ApTable + local_14 * 0x183,auStack_19b,0x183);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiStoreActualApList @ 0003a634  (1916 bytes) */

undefined4 cWiFiStoreActualApList(void)

{
  size_t sVar1;
  size_t sVar2;
  char *pcVar3;
  int iVar4;
  uint local_8ac;
  char acStack_8a5 [2048];
  char cStack_a5;
  undefined1 auStack_a4 [128];
  int local_24;
  char *local_20;
  int local_1c;
  int local_18;
  undefined4 local_14;
  
  local_24 = 0xffffffff;
  local_1c = 0;
  local_18 = 0;
  local_14 = 2;
  local_8ac = 0x7ff;
  WiFiStatus = 1;
  if (ctrl_conn != 0) {
    local_24 = wpa_ctrl_request(ctrl_conn,"SCAN_RESULTS",0xc,acStack_8a5,&local_8ac,0);
    if ((0x20 < local_8ac) && (local_24 == 0)) {
      acStack_8a5[local_8ac] = '\n';
      local_20 = strtok(acStack_8a5,"\n");
      do {
        local_20 = strtok((char *)0x0,"\t");
        if ((local_20 == (char *)0x0) || (local_20[2] != ':')) {
          local_1c = 1;
        }
        else {
          strcpy(ApTable + local_18 * 0x183,local_20);
          local_20 = strtok((char *)0x0,"\t");
          strcpy(ApTable + local_18 * 0x183 + 0x12,local_20);
          local_20 = strtok((char *)0x0,"\t");
          strcpy(ApTable + local_18 * 0x183 + 0x17,local_20);
          local_20 = strtok((char *)0x0,"\n");
          sVar1 = strlen(local_20);
          if (local_20[sVar1 - 1] == '\t') {
            sVar1 = strlen(local_20);
            local_20[sVar1 - 1] = '\0';
            strcpy(ApTable + local_18 * 0x183 + 0x1b,local_20);
            memcpy(ApTable + local_18 * 0x183 + 0x9c,"??????",7);
          }
          else {
            sscanf(local_20,"%s",local_18 * 0x183 + 0x49f63);
            sVar1 = strlen(ApTable + local_18 * 0x183 + 0x1b);
            pcVar3 = local_20 + sVar1 + 1;
            sVar1 = strlen(local_20);
            sVar2 = strlen(ApTable + local_18 * 0x183 + 0x1b);
            strncpy(&cStack_a5,pcVar3,sVar1 - sVar2);
            sVar1 = strlen(local_20);
            auStack_a4[sVar1] = 0;
            strcpy(ApTable + local_18 * 0x183 + 0x9c,&cStack_a5);
          }
          ApTable[local_18 * 0x183 + 0x182] = 0;
          ApTable[local_18 * 0x183 + 0x182] = ApTable[local_18 * 0x183 + 0x182] | 1;
          pcVar3 = strstr(ApTable + local_18 * 0x183 + 0x1b,"WPA2");
          if (pcVar3 != (char *)0x0) {
            ApTable[local_18 * 0x183 + 0x182] = ApTable[local_18 * 0x183 + 0x182] | 4;
          }
          iVar4 = cWiFiIsItAFriend(ApTable + local_18 * 0x183);
          if (iVar4 == 8) {
            ApTable[local_18 * 0x183 + 0x182] = ApTable[local_18 * 0x183 + 0x182] | 8;
          }
          local_18 = local_18 + 1;
          if (0x10 < local_18) {
            local_1c = 1;
            local_18 = 0x10;
          }
        }
      } while (local_1c < 1);
      ApTableSize = local_18;
      if (0 < local_18) {
        cWiFiSortBySignalLevel();
      }
      if (0 < local_18) {
        cWiFiMergeActualAndKnownTable();
        cWiFiClearAll();
      }
    }
  }
  WiFiStatus = 0;
  WiFiConnectionState = 6;
  return 0;
}



/* ---------------------------------------------------------------- */
/* cWiFiScanForAPs @ 0003adec  (400 bytes) */

undefined4 cWiFiScanForAPs(void)

{
  int iVar1;
  char *pcVar2;
  int local_20;
  char acStack_1a [10];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 2;
  local_c = 0;
  local_20 = 9;
  WiFiConnectionState = 4;
  WiFiStatus = 2;
  BeaconTx = 0;
  cWiFiStartTimer();
  cWiFiClearAll();
  cWiFiCleanUpOldStuff();
  iVar1 = cWiFiGetOnStatus();
  if ((iVar1 == 0) && (ctrl_conn != 0)) {
    local_c = wpa_ctrl_request(ctrl_conn,&DAT_0003f158,4,acStack_1a,&local_20,0);
    acStack_1a[local_20] = '\0';
    pcVar2 = strstr(acStack_1a,"OK");
    if (pcVar2 == (char *)0x0) {
      WiFiConnectionState = 2;
    }
    else {
      WiFiConnectionState = 5;
      WiFiStatus = 1;
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiIncApListSize @ 0003af98  (104 bytes) */

void cWiFiIncApListSize(void)

{
  if (ApTableSize < 0x10) {
    ApTableSize = ApTableSize + 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetApListSize @ 0003b008  (44 bytes) */

undefined4 cWiFiGetApListSize(void)

{
  return ApTableSize;
}



/* ---------------------------------------------------------------- */
/* cWiFiWpaPing @ 0003b03c  (260 bytes) */

undefined4 cWiFiWpaPing(void)

{
  int iVar1;
  int local_34;
  char acStack_30 [32];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 0xffffffff;
  local_c = 0;
  local_34 = 0x1f;
  if (ctrl_conn != 0) {
    local_c = wpa_ctrl_request(ctrl_conn,&DAT_0003f160,4,acStack_30,&local_34,0);
    acStack_30[local_34] = '\0';
    iVar1 = strcmp(acStack_30,"PONG");
    if (iVar1 == 0) {
      local_10 = 0;
    }
    else {
      local_10 = local_c;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetLogicalName @ 0003b150  (268 bytes) */

undefined4 cWiFiGetLogicalName(void)

{
  __ssize_t _Var1;
  size_t sStack_38;
  char *local_34;
  char acStack_30 [32];
  undefined4 local_10;
  FILE *local_c;
  
  local_10 = 2;
  memcpy(acStack_30,"./iwconfig",0xb);
  local_c = popen(acStack_30,"r");
  if (local_c != (FILE *)0x0) {
    local_34 = (char *)0x0;
    while ((_Var1 = getline(&local_34,&sStack_38,local_c), 0 < _Var1 && (local_34 != (char *)0x0)))
    {
      local_34[5] = '\0';
      memcpy(&LogicalIfName,"wlan0",6);
      local_10 = 0;
    }
    pclose(local_c);
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetStatus @ 0003b270  (44 bytes) */

undefined4 cWiFiGetStatus(void)

{
  return WiFiStatus;
}



/* ---------------------------------------------------------------- */
/* cWiFiTxingBeacons @ 0003b2a4  (76 bytes) */

undefined4 cWiFiTxingBeacons(void)

{
  undefined4 local_c;
  
  local_c = 2;
  if (BeaconTx == 1) {
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiTcpConnected @ 0003b2f8  (76 bytes) */

undefined4 cWiFiTcpConnected(void)

{
  undefined4 local_c;
  
  local_c = 2;
  if (TcpState == 1) {
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiInitTcpServer @ 0003b34c  (580 bytes) */

undefined4 cWiFiInitTcpServer(void)

{
  int iVar1;
  undefined4 local_1c;
  undefined4 local_14;
  undefined4 local_10;
  uint local_c;
  
  local_10 = 0;
  WiFiStatus = 2;
  if (TCPListenServer == 0) {
    TCPListenServer = socket(2,1,0);
    if (TCPListenServer < 0) {
      return local_10;
    }
    memset(servaddr,0,0x10);
    servaddr._0_2_ = 2;
    servaddr._4_4_ = htonl(0);
    servaddr._2_2_ = htons(0x15b3);
    local_c = fcntl(TCPListenServer,3,0);
    fcntl(TCPListenServer,4,local_c | 0x800);
    local_14 = 1;
    local_c = setsockopt(TCPListenServer,1,2,&local_14,4);
    iVar1 = bind(TCPListenServer,(sockaddr *)servaddr,0x10);
    if (iVar1 < 0) {
      return local_10;
    }
  }
  iVar1 = listen(TCPListenServer,1);
  if (iVar1 < 0) {
    local_1c = local_10;
  }
  else {
    WiFiStatus = 0;
    local_1c = 0;
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cWiFiWaitForTcpConnection @ 0003b5a4  (240 bytes) */

undefined4 cWiFiWaitForTcpConnection(void)

{
  socklen_t local_10;
  undefined4 local_c;
  
  local_10 = 0x10;
  local_c = 1;
  WiFiStatus = 0;
  usleep(1000);
  TcpConnectionSocket = accept(TCPListenServer,(sockaddr *)servaddr,&local_10);
  if (-1 < TcpConnectionSocket) {
    local_c = 0;
    WiFiStatus = 0;
    TcpReadState = 1;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiWriteTcp @ 0003b6ac  (468 bytes) */

uint cWiFiWriteTcp(void *param_1,ushort param_2)

{
  fd_set fStack_9c;
  timeval local_1c;
  uint local_14;
  uint local_10;
  fd_set *local_c;
  
  local_14 = 0;
  if ((param_2 != 0) && (WiFiConnectionState == 0xf)) {
    local_1c.tv_sec = 0;
    local_1c.tv_usec = 0;
    local_c = &fStack_9c;
    for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
      fStack_9c.fds_bits[local_10] = 0;
    }
    fStack_9c.fds_bits[TcpConnectionSocket >> 5] =
         fStack_9c.fds_bits[TcpConnectionSocket >> 5] | 1 << (TcpConnectionSocket & 0x1f);
    select(TcpConnectionSocket + 1,(fd_set *)0x0,&fStack_9c,(fd_set *)0x0,&local_1c);
    if ((fStack_9c.fds_bits[TcpConnectionSocket >> 5] >> (TcpConnectionSocket & 0x1f) & 1U) != 0) {
      local_14 = write(TcpConnectionSocket,param_1,(uint)param_2);
    }
  }
  return local_14 & 0xffff;
}



/* ---------------------------------------------------------------- */
/* cWiFiResetTcp @ 0003b88c  (48 bytes) */

undefined4 cWiFiResetTcp(void)

{
  undefined4 uVar1;
  
  uVar1 = cWiFiTcpClose();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cWiFiReadTcp @ 0003b8bc  (1780 bytes) */

uint cWiFiReadTcp(ushort *param_1,ushort param_2)

{
  char *pcVar1;
  fd_set fStack_9c;
  timeval local_1c;
  uint local_14;
  uint local_10;
  fd_set *local_c;
  
  local_14 = 0;
  if (WiFiConnectionState != 0xf) goto LAB_0003bf98;
  local_1c.tv_sec = 0;
  local_1c.tv_usec = 0;
  local_c = &fStack_9c;
  for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
    fStack_9c.fds_bits[local_10] = 0;
  }
  fStack_9c.fds_bits[TcpConnectionSocket >> 5] =
       fStack_9c.fds_bits[TcpConnectionSocket >> 5] | 1 << (TcpConnectionSocket & 0x1f);
  select(TcpConnectionSocket + 1,&fStack_9c,(fd_set *)0x0,(fd_set *)0x0,&local_1c);
  if ((fStack_9c.fds_bits[TcpConnectionSocket >> 5] >> (TcpConnectionSocket & 0x1f) & 1U) == 0)
  goto LAB_0003bf98;
  switch(TcpReadState) {
  case 0:
    goto LAB_0003bf98;
  case 1:
    local_14 = read(TcpConnectionSocket,param_1,100);
    if (local_14 == 0) {
      cWiFiResetTcp();
    }
    else {
      pcVar1 = strstr((char *)param_1,"ET /target?sn=");
      if (pcVar1 != (char *)0x0) {
        cWiFiWriteTcp("Accept:EV340\r\n\r\n",0x10);
        TcpReadState = 2;
      }
      local_14 = 0;
    }
    goto LAB_0003bf98;
  case 2:
    TcpReadBufPointer = 0;
    local_14 = read(TcpConnectionSocket,param_1,2);
    if (local_14 == 0) {
      cWiFiResetTcp();
    }
    else {
      TcpRestLen = *param_1;
      TcpTotalLength = TcpRestLen + 2;
      if (param_2 < TcpTotalLength) {
        TcpReadState = 4;
      }
      else {
        TcpReadState = 8;
      }
      TcpReadBufPointer = TcpReadBufPointer + local_14;
      local_14 = 0;
    }
    goto LAB_0003bf98;
  case 3:
    break;
  case 4:
    local_14 = read(TcpConnectionSocket,(void *)((int)param_1 + TcpReadBufPointer),param_2 - 2);
    if (local_14 == 0) {
      cWiFiResetTcp();
    }
    else {
      TcpRestLen = TcpRestLen - (short)local_14;
      TcpReadState = 0x10;
      local_14 = local_14 + 2;
    }
    goto LAB_0003bf98;
  case 5:
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
    local_14 = read(TcpConnectionSocket,(void *)((int)param_1 + TcpReadBufPointer),(uint)TcpRestLen)
    ;
    if (local_14 == 0) {
      cWiFiResetTcp();
    }
    else {
      TcpReadBufPointer = TcpReadBufPointer + local_14;
      if (TcpRestLen == local_14) {
        local_14 = (uint)TcpTotalLength;
        TcpReadState = 2;
      }
      else {
        TcpRestLen = TcpRestLen - (short)local_14;
        local_14 = 0;
      }
    }
    goto LAB_0003bf98;
  case 9:
    break;
  case 10:
    break;
  case 0xb:
    break;
  case 0xc:
    break;
  case 0xd:
    break;
  case 0xe:
    break;
  case 0xf:
    break;
  case 0x10:
    TcpReadBufPointer = 0;
    if (TcpRestLen < param_2) {
      local_14 = read(TcpConnectionSocket,param_1,(uint)TcpRestLen);
    }
    else {
      local_14 = read(TcpConnectionSocket,param_1,(uint)param_2);
    }
    if (local_14 == 0) {
      cWiFiResetTcp();
    }
    else {
      TcpRestLen = TcpRestLen - (short)local_14;
      if (TcpRestLen == 0) {
        TcpReadState = 2;
      }
    }
    goto LAB_0003bf98;
  }
  TcpReadState = 0;
LAB_0003bf98:
  return local_14 & 0xffff;
}



/* ---------------------------------------------------------------- */
/* cWiFiBeaconAnswer @ 0003bfd4  (560 bytes) */

undefined4 cWiFiBeaconAnswer(void)

{
  fd_set fStack_9c;
  timeval local_1c;
  undefined4 local_14;
  uint local_10;
  fd_set *local_c;
  
  local_14 = 2;
  local_1c.tv_sec = 0;
  local_1c.tv_usec = 0;
  ServerAddr._4_4_ = htonl(0);
  local_c = &fStack_9c;
  for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
    fStack_9c.fds_bits[local_10] = 0;
  }
  fStack_9c.fds_bits[UdpSocketDescriptor >> 5] =
       fStack_9c.fds_bits[UdpSocketDescriptor >> 5] | 1 << (UdpSocketDescriptor & 0x1f);
  select(UdpSocketDescriptor + 1,&fStack_9c,(fd_set *)0x0,(fd_set *)0x0,&local_1c);
  if ((fStack_9c.fds_bits[UdpSocketDescriptor >> 5] >> (UdpSocketDescriptor & 0x1f) & 1U) != 0) {
    UdpRxCount = recvfrom(UdpSocketDescriptor,BufPtr,BufLen,0,(sockaddr *)ServerAddr,&ServerAddrLen)
    ;
    if (-1 < UdpRxCount) {
      local_14 = 0;
    }
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cWiFiTransmitBeacon @ 0003c220  (308 bytes) */

undefined4 cWiFiTransmitBeacon(void)

{
  int __fd;
  size_t __n;
  undefined4 local_14;
  
  local_14 = 2;
  ServerAddr._2_2_ = htons(0xbc7);
  ServerAddr._4_4_ = inet_addr(MyBroadCastAdr);
  cWiFiSetBtSerialNo();
  cWiFiSetBrickName();
  sprintf(Buffer,"Serial-Number: %s\r\nPort: %d\r\nName: %s\r\nProtocol: EV3\r\n",BtSerialNo,0x15b3,
          BrickName);
  __fd = UdpSocketDescriptor;
  __n = strlen(Buffer);
  UdpTxCount = sendto(__fd,Buffer,__n,0,(sockaddr *)ServerAddr,0x10);
  if (UdpTxCount < 0) {
    cWiFiUdpClientClose();
  }
  else {
    local_14 = 0;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cWiFiInitUdpConnection @ 0003c380  (404 bytes) */

undefined4 cWiFiInitUdpConnection(void)

{
  int iVar1;
  uint uVar2;
  undefined4 local_10;
  
  local_10 = 2;
  WiFiConnectionState = 10;
  UdpSocketDescriptor = socket(2,2,0);
  if (-1 < UdpSocketDescriptor) {
    ServerAddr._0_2_ = 2;
    ServerAddr._2_2_ = htons(0xbc7);
    ServerAddr._4_4_ = inet_addr(MyBroadCastAdr);
    if (ServerAddr._4_4_ != 0xffffffff) {
      iVar1 = setsockopt(UdpSocketDescriptor,1,6,&BroadCast,4);
      if (-1 < iVar1) {
        uVar2 = fcntl(UdpSocketDescriptor,3,0);
        fcntl(UdpSocketDescriptor,4,uVar2 | 0x800);
        local_10 = 0;
      }
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetBtSerialNo @ 0003c530  (132 bytes) */

void cWiFiSetBtSerialNo(void)

{
  FILE *__stream;
  
  __stream = fopen("./settings/BTser","r");
  if (__stream != (FILE *)0x0) {
    fgets(BtSerialNo,0xd,__stream);
    fclose(__stream);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiSetBrickName @ 0003c5c4  (132 bytes) */

void cWiFiSetBrickName(void)

{
  FILE *__stream;
  
  __stream = fopen("./settings/BrickName","r");
  if (__stream != (FILE *)0x0) {
    fgets(BrickName,0xd,__stream);
    fclose(__stream);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiCheckForLoadedModule @ 0003c658  (224 bytes) */

undefined4 cWiFiCheckForLoadedModule(char *param_1)

{
  int iVar1;
  char *pcVar2;
  char acStack_63 [7];
  char acStack_5c [64];
  FILE *local_1c;
  char *local_18;
  undefined4 local_14;
  
  memcpy(acStack_63," ,-;:.",7);
  local_14 = 0;
  local_1c = fopen("/proc/modules","r");
  do {
    pcVar2 = fgets(acStack_5c,0x40,local_1c);
    if (pcVar2 == (char *)0x0) goto LAB_0003c720;
    local_18 = strtok(acStack_5c,acStack_63);
    iVar1 = strcmp(local_18,param_1);
  } while (iVar1 != 0);
  local_14 = 1;
LAB_0003c720:
  fclose(local_1c);
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cWiFiLoadAthHwModules @ 0003c748  (508 bytes) */

void cWiFiLoadAthHwModules(void)

{
  int iVar1;
  
  iVar1 = cWiFiCheckForLoadedModule("compat");
  if (iVar1 == 0) {
    system("/sbin/insmod /lib/modules/2.6.33-rc4/kernel/compat/compat.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("cfg80211");
  if (iVar1 == 0) {
    system("/sbin/insmod /lib/modules/2.6.33-rc4/kernel/net/wireless/cfg80211.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("mac80211");
  if (iVar1 == 0) {
    system("/sbin/insmod /lib/modules/2.6.33-rc4/kernel/net/mac80211/mac80211.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule(&DAT_0003f338);
  if (iVar1 == 0) {
    system(
          "/sbin/insmod /lib/modules/2.6.33-rc4/kernel/drivers/net/wireless/ath/ath.ko &> /dev/null"
          );
  }
  iVar1 = cWiFiCheckForLoadedModule("ath9k_hw");
  if (iVar1 == 0) {
    system(
          "/sbin/insmod /lib/modules/2.6.33-rc4/kernel/drivers/net/wireless/ath/ath9k/ath9k_hw.ko &> /dev/null"
          );
  }
  iVar1 = cWiFiCheckForLoadedModule("ath9k_common");
  if (iVar1 == 0) {
    system(
          "/sbin/insmod /lib/modules/2.6.33-rc4/kernel/drivers/net/wireless/ath/ath9k/ath9k_common.ko &> /dev/null"
          );
  }
  iVar1 = cWiFiCheckForLoadedModule("ath9k");
  if (iVar1 == 0) {
    system(
          "/sbin/insmod /lib/modules/2.6.33-rc4/kernel/drivers/net/wireless/ath/ath9k/ath9k.ko &> /dev/null"
          );
  }
  iVar1 = cWiFiCheckForLoadedModule("ath9k_htc");
  if (iVar1 == 0) {
    system(
          "/sbin/insmod /lib/modules/2.6.33-rc4/kernel/drivers/net/wireless/ath/ath9k/ath9k_htc.ko &> /dev/null"
          );
  }
  iVar1 = cWiFiCheckForLoadedModule("edimax01");
  if (iVar1 == 0) {
    system(
          "/sbin/insmod /lib/modules/2.6.33-rc4/kernel/drivers/net/wireless/edimax01.ko &> /dev/null"
          );
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiUnLoadAthHwModules @ 0003c990  (508 bytes) */

void cWiFiUnLoadAthHwModules(void)

{
  int iVar1;
  
  iVar1 = cWiFiCheckForLoadedModule("edimax01");
  if (iVar1 != 0) {
    system("/sbin/rmmod edimax01.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("ath9k_htc");
  if (iVar1 != 0) {
    system("/sbin/rmmod ath9k_htc.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("ath9k");
  if (iVar1 != 0) {
    system("/sbin/rmmod ath9k.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("ath9k_common");
  if (iVar1 != 0) {
    system("/sbin/rmmod ath9k_common.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("ath9k_hw");
  if (iVar1 != 0) {
    system("/sbin/rmmod ath9k_hw.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule(&DAT_0003f338);
  if (iVar1 != 0) {
    system("/sbin/rmmod ath.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("mac80211");
  if (iVar1 != 0) {
    system("/sbin/rmmod mac80211.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("cfg80211");
  if (iVar1 != 0) {
    system("/sbin/rmmod cfg80211.ko &> /dev/null");
  }
  iVar1 = cWiFiCheckForLoadedModule("compat");
  if (iVar1 != 0) {
    system("/sbin/rmmod compat.ko &> /dev/null");
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiControl @ 0003cbd8  (1508 bytes) */

void cWiFiControl(void)

{
  int iVar1;
  char acStack_e0 [128];
  stat sStack_60;
  
  if (((BeaconTx == 1) && (iVar1 = cWiFiCheckTimer(), 4 < iVar1)) &&
     (iVar1 = cWiFiTransmitBeacon(), iVar1 == 0)) {
    cWiFiStartTimer();
  }
  switch(WiFiConnectionState) {
  case 0:
    break;
  case 1:
    if (InitState == 1) {
      TimeOut = cWiFiCheckTimer();
      if (TimeOut < 10) {
        memcpy(acStack_e0,"/var/run/wpa_supplicant/",0x19);
        strcat(acStack_e0,(char *)&LogicalIfName);
        iVar1 = stat(acStack_e0,&sStack_60);
        if (iVar1 == 0) {
          memcpy(acStack_e0,"ifconfig ",10);
          strcat(acStack_e0,(char *)&LogicalIfName);
          strcat(acStack_e0," down > /dev/null");
          system(acStack_e0);
          memcpy(acStack_e0,"ifconfig ",10);
          strcat(acStack_e0,(char *)&LogicalIfName);
          strcat(acStack_e0," up > /dev/null");
          system(acStack_e0);
          InitState = 2;
        }
      }
      else {
        WiFiStatus = 2;
        WiFiConnectionState = 0;
        InitState = 0;
      }
    }
    else if (InitState == 2) {
      memcpy(acStack_e0,"/var/run/wpa_supplicant/",0x19);
      strcat(acStack_e0,(char *)&LogicalIfName);
      ctrl_conn = wpa_ctrl_open(acStack_e0);
      if (ctrl_conn != 0) {
        iVar1 = cWiFiWpaPing();
        if (iVar1 == 0) {
          cWiFiPopulateKnownApList();
          WiFiStatus = 0;
          WiFiConnectionState = 2;
          InitState = 0x80;
        }
        else {
          WiFiStatus = 2;
          cWiFiExit();
        }
      }
    }
    else if (InitState == 0) {
      cWiFiFindMacAddr();
      cWiFiStartTimer();
      cWiFiStartWpaSupplicant("/etc/wpa_supplicant.conf",&LogicalIfName);
      InitState = 1;
    }
    break;
  case 2:
    WiFiOnStatus = 0;
    cWiFiStartDongleCheckTimer();
    WiFiConnectionState = 3;
    break;
  case 3:
    break;
  case 4:
    break;
  case 5:
    iVar1 = cWiFiCheckTimer();
    if (0x13 < iVar1) {
      cWiFiStoreActualApList();
    }
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
    break;
  case 9:
    WiFiConnectionState = 10;
    break;
  case 10:
    WiFiStatus = 1;
    memset(Buffer,0,0x400);
    iVar1 = cWiFiInitUdpConnection();
    if (iVar1 == 0) {
      iVar1 = cWiFiTransmitBeacon();
      if (iVar1 == 0) {
        WiFiConnectionState = 0xb;
        BeaconTx = 1;
        cWiFiStartTimer();
        WiFiStatus = 0;
      }
    }
    else {
      WiFiStatus = 2;
      WiFiConnectionState = 0;
    }
    break;
  case 0xb:
    iVar1 = cWiFiCheckTimer();
    if (1 < iVar1) {
      WiFiConnectionState = 0xc;
    }
    break;
  case 0xc:
    WiFiConnectionState = 0xd;
    break;
  case 0xd:
    iVar1 = cWiFiInitTcpServer();
    if (iVar1 == 0) {
      WiFiConnectionState = 0xe;
    }
    break;
  case 0xe:
    iVar1 = cWiFiWaitForTcpConnection();
    if (iVar1 == 0) {
      TcpState = 1;
      WiFiConnectionState = 0xf;
      WiFiStatus = 0;
    }
  }
  if ((WiFiOnStatus == 0) && (iVar1 = cWiFiTimeFromLastDongleCheck(), 9 < iVar1)) {
    iVar1 = cWiFiKnownDongleAttached();
    if (iVar1 == 0) {
      cWiFiStartDongleCheckTimer();
    }
    else {
      cWiFiTurnOff();
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cWiFiGetOnStatus @ 0003d1fc  (44 bytes) */

undefined4 cWiFiGetOnStatus(void)

{
  return WiFiOnStatus;
}



/* ---------------------------------------------------------------- */
/* cWiFiTurnOn @ 0003d230  (280 bytes) */

undefined4 cWiFiTurnOn(void)

{
  char acStack_4c [64];
  undefined4 local_c;
  
  local_c = 2;
  WiFiStatus = 1;
  if (WiFiConnectionState == 0) {
    cWiFiInit();
    cWiFiLoadAthHwModules();
    cWiFiGetLogicalName();
    memcpy(acStack_4c,"rm /var/run/wpa_supplicant/",0x1c);
    strcat(acStack_4c,(char *)&LogicalIfName);
    strcat(acStack_4c," &> /dev/null");
    system(acStack_4c);
    local_c = 0;
    WiFiConnectionState = 1;
    WiFiOnStatus = 0;
  }
  WiFiStatus = 0;
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cWiFiTurnOff @ 0003d364  (348 bytes) */

undefined4 cWiFiTurnOff(void)

{
  WiFiOnStatus = 2;
  if (ctrl_conn != 0) {
    cWiFiKillUdHcPc();
    BeaconTx = 0;
    cWiFiStoreKnownApList();
    cWiFiTcpClose();
    cWiFiUdpClientClose();
    cWiFiTerminate();
    WiFiConnectionState = 0;
    InitState = 0;
    wpa_ctrl_close(ctrl_conn);
    ctrl_conn = 0;
    cWiFiUnLoadAthHwModules();
    KnownWiFiDongle = 0;
  }
  WiFiStatus = 0;
  ApTable[0x182] = ApTable[0x182] & 0xfd;
  return 0;
}



/* ---------------------------------------------------------------- */
/* cWiFiExit @ 0003d4e4  (48 bytes) */

undefined4 cWiFiExit(void)

{
  undefined4 uVar1;
  
  uVar1 = cWiFiTurnOff();
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cWiFiInit @ 0003d514  (220 bytes) */

undefined4 cWiFiInit(void)

{
  WiFiOnStatus = 2;
  BeaconTx = 0;
  WiFiConnectionState = 0;
  InitState = 0;
  TcpReadState = 0;
  memcpy(MyIp4Address,&DAT_0003f014,4);
  memcpy(MyHwMacAddress,"??:??:??:??:??:??",0x12);
  cWiFiSetBtSerialNo();
  cWiFiSetBrickName();
  WiFiStatus = 0;
  return 0;
}



/* ---------------------------------------------------------------- */
/* os_sleep @ 0003d61c  (76 bytes) */

void os_sleep(uint param_1,__useconds_t param_2)

{
  if (param_1 != 0) {
    sleep(param_1);
  }
  if (param_2 != 0) {
    usleep(param_2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* os_get_time @ 0003d668  (80 bytes) */

int os_get_time(__time_t *param_1)

{
  int iVar1;
  timeval local_14;
  
  iVar1 = gettimeofday(&local_14,(__timezone_ptr_t)0x0);
  *param_1 = local_14.tv_sec;
  param_1[1] = local_14.tv_usec;
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* os_mktime @ 0003d6b8  (456 bytes) */

undefined4
os_mktime(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int *param_7)

{
  time_t tVar1;
  undefined4 local_5c;
  time_t local_48;
  tm local_44;
  tm *local_18;
  time_t local_14;
  int local_c;
  
  if ((((((param_1 < 0x7b2) || (param_2 < 1)) || (0xc < param_2)) ||
       ((param_3 < 1 || (0x1f < param_3)))) ||
      ((param_4 < 0 || ((0x17 < param_4 || (param_5 < 0)))))) ||
     ((0x3b < param_5 || ((param_6 < 0 || (0x3c < param_6)))))) {
    local_5c = 0xffffffff;
  }
  else {
    memset(&local_44,0,0x2c);
    local_44.tm_year = param_1 + -0x76c;
    local_44.tm_mon = param_2 + -1;
    local_44.tm_min = param_5;
    local_44.tm_sec = param_6;
    local_44.tm_hour = param_4;
    local_44.tm_mday = param_3;
    local_48 = mktime(&local_44);
    local_18 = localtime(&local_48);
    if (local_18 == (tm *)0x0) {
      local_c = 0;
    }
    else {
      local_14 = mktime(local_18);
      local_18 = gmtime(&local_48);
      if (local_18 == (tm *)0x0) {
        local_c = 0;
      }
      else {
        tVar1 = mktime(local_18);
        local_c = tVar1 - local_14;
      }
    }
    *param_7 = local_48 - local_c;
    local_5c = 0;
  }
  return local_5c;
}



/* ---------------------------------------------------------------- */
/* os_daemonize @ 0003d884  (216 bytes) */

undefined4 os_daemonize(char *param_1)

{
  int iVar1;
  FILE *__stream;
  __pid_t _Var2;
  undefined4 local_18;
  
  iVar1 = daemon(0,0);
  if (iVar1 == 0) {
    if (param_1 != (char *)0x0) {
      __stream = fopen(param_1,"w");
      if (__stream != (FILE *)0x0) {
        _Var2 = getpid();
        fprintf(__stream,"%u\n",_Var2);
        fclose(__stream);
      }
    }
    local_18 = 0;
  }
  else {
    perror("daemon");
    local_18 = 0xffffffff;
  }
  return local_18;
}



/* ---------------------------------------------------------------- */
/* os_daemonize_terminate @ 0003d96c  (44 bytes) */

void os_daemonize_terminate(char *param_1)

{
  if (param_1 != (char *)0x0) {
    unlink(param_1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* os_get_random @ 0003d998  (224 bytes) */

undefined4 os_get_random(void *param_1,size_t param_2)

{
  FILE *__stream;
  size_t sVar1;
  undefined4 local_20;
  undefined4 local_1c;
  
  __stream = fopen("/dev/urandom","rb");
  if (__stream == (FILE *)0x0) {
    puts("Could not open /dev/urandom.");
    local_20 = 0xffffffff;
  }
  else {
    sVar1 = fread(param_1,1,param_2,__stream);
    fclose(__stream);
    if (sVar1 == param_2) {
      local_1c = 0;
    }
    else {
      local_1c = 0xffffffff;
    }
    local_20 = local_1c;
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* os_random @ 0003da88  (24 bytes) */

long os_random(void)

{
  long lVar1;
  
  lVar1 = random();
  return lVar1;
}



/* ---------------------------------------------------------------- */
/* os_rel2abs_path @ 0003daa0  (452 bytes) */

char * os_rel2abs_path(char *param_1)

{
  char *__buf;
  char *__s;
  int *piVar1;
  size_t __n;
  size_t __n_00;
  char *__dest;
  int iVar2;
  char *local_30;
  size_t local_1c;
  
  local_1c = 0x80;
  if (*param_1 == '/') {
    local_30 = strdup(param_1);
  }
  else {
    do {
      __buf = malloc(local_1c);
      if (__buf == (char *)0x0) {
        return (char *)0x0;
      }
      __s = getcwd(__buf,local_1c);
      if (__s != (char *)0x0) {
        __buf[local_1c - 1] = '\0';
        __n = strlen(__s);
        __n_00 = strlen(param_1);
        __dest = malloc(__n + __n_00 + 2);
        if (__dest != (char *)0x0) {
          memcpy(__dest,__s,__n);
          __dest[__n] = '/';
          memcpy(__dest + __n + 1,param_1,__n_00);
          __dest[__n + __n_00 + 1] = '\0';
        }
        free(__buf);
        return __dest;
      }
      piVar1 = __errno_location();
      iVar2 = *piVar1;
      free(__buf);
      if (iVar2 != 0x22) {
        return (char *)0x0;
      }
      local_1c = local_1c << 1;
    } while (local_1c < 0x7d1);
    local_30 = (char *)0x0;
  }
  return local_30;
}



/* ---------------------------------------------------------------- */
/* os_program_init @ 0003dc64  (28 bytes) */

undefined4 os_program_init(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* os_program_deinit @ 0003dc80  (20 bytes) */

void os_program_deinit(void)

{
  return;
}



/* ---------------------------------------------------------------- */
/* os_setenv @ 0003dc94  (56 bytes) */

int os_setenv(char *param_1,char *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = setenv(param_1,param_2,param_3);
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* os_unsetenv @ 0003dccc  (40 bytes) */

int os_unsetenv(char *param_1)

{
  int iVar1;
  
  iVar1 = unsetenv(param_1);
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* os_readfile @ 0003dcf4  (300 bytes) */

void * os_readfile(char *param_1,size_t *param_2)

{
  FILE *__stream;
  size_t sVar1;
  void *local_1c;
  
  __stream = fopen(param_1,"rb");
  if (__stream == (FILE *)0x0) {
    local_1c = (void *)0x0;
  }
  else {
    fseek(__stream,0,2);
    sVar1 = ftell(__stream);
    *param_2 = sVar1;
    fseek(__stream,0,0);
    local_1c = malloc(*param_2);
    if (local_1c == (void *)0x0) {
      fclose(__stream);
      local_1c = (void *)0x0;
    }
    else {
      sVar1 = fread(local_1c,1,*param_2,__stream);
      if (sVar1 == *param_2) {
        fclose(__stream);
      }
      else {
        fclose(__stream);
        free(local_1c);
        local_1c = (void *)0x0;
      }
    }
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* os_zalloc @ 0003de28  (44 bytes) */

void * os_zalloc(size_t param_1)

{
  void *pvVar1;
  
  pvVar1 = calloc(1,param_1);
  return pvVar1;
}



/* ---------------------------------------------------------------- */
/* os_strlcpy @ 0003de54  (264 bytes) */

char * os_strlcpy(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *local_14;
  char *local_10;
  int local_c;
  
  local_14 = param_1;
  pcVar2 = param_1;
  local_10 = param_2;
  pcVar3 = param_2;
  local_c = param_3;
  if (param_3 != 0) {
    do {
      local_10 = pcVar3;
      local_14 = pcVar2;
      local_c = local_c + -1;
      if (local_c == 0) break;
      *local_14 = *local_10;
      cVar1 = *local_14;
      pcVar3 = local_10 + 1;
      pcVar2 = local_14 + 1;
      local_14 = local_14 + 1;
      local_10 = local_10 + 1;
    } while (cVar1 != '\0');
  }
  if (local_c == 0) {
    pcVar2 = local_10;
    if (param_3 != 0) {
      *local_14 = '\0';
    }
    do {
      local_10 = pcVar2;
      cVar1 = *local_10;
      pcVar2 = local_10 + 1;
      local_10 = local_10 + 1;
    } while (cVar1 != '\0');
  }
  return local_10 + (-1 - (int)param_2);
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_open @ 0003df5c  (644 bytes) */

int * wpa_ctrl_open(char *param_1)

{
  int *__s;
  int iVar1;
  __pid_t param3;
  uint uVar2;
  int *piVar3;
  int local_14;
  
  local_14 = 0;
  __s = malloc(0xe0);
  if (__s != (int *)0x0) {
    memset(__s,0,0xe0);
    iVar1 = socket(1,2,0);
    *__s = iVar1;
    if (*__s < 0) {
      free(__s);
    }
    else {
      *(undefined2 *)(__s + 1) = 1;
      counter_3962 = counter_3962 + 1;
      while( true ) {
        param3 = getpid();
        uVar2 = snprintf((char *)((int)__s + 6),0x6c,"/tmp/wpa_ctrl_%d-%d",param3,counter_3962);
        if (((int)uVar2 < 0) || (0x6b < uVar2)) break;
        local_14 = local_14 + 1;
        iVar1 = bind(*__s,(sockaddr *)(__s + 1),0x6e);
        if (-1 < iVar1) {
          *(undefined2 *)((int)__s + 0x72) = 1;
          strcpy((char *)(__s + 0x1d),param_1);
          iVar1 = connect(*__s,(sockaddr *)((int)__s + 0x72),0x6e);
          if (iVar1 < 0) {
            close(*__s);
            unlink((char *)((int)__s + 6));
            free(__s);
            return (int *)0x0;
          }
          return __s;
        }
        piVar3 = __errno_location();
        if ((*piVar3 != 0x62) || (1 < local_14)) {
          close(*__s);
          free(__s);
          return (int *)0x0;
        }
        unlink((char *)((int)__s + 6));
      }
      close(*__s);
      free(__s);
    }
  }
  return (int *)0x0;
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_close @ 0003e1ec  (64 bytes) */

void wpa_ctrl_close(int *param_1)

{
  unlink((char *)((int)param_1 + 6));
  close(*param_1);
  free(param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_request @ 0003e22c  (636 bytes) */

size_t wpa_ctrl_request(uint *param_1,void *param_2,size_t param_3,char *param_4,size_t *param_5,
                       code *param_6)

{
  ssize_t sVar1;
  size_t local_bc;
  fd_set fStack_a8;
  timeval local_28;
  size_t local_20;
  void *local_1c;
  void *local_18;
  size_t local_14;
  uint local_10;
  fd_set *local_c;
  
  local_18 = (void *)0x0;
  local_1c = param_2;
  local_14 = param_3;
  sVar1 = send(*param_1,param_2,param_3,0);
  if (sVar1 < 0) {
    free(local_18);
    local_bc = 0xffffffff;
  }
  else {
    free(local_18);
    while( true ) {
      local_28.tv_sec = 2;
      local_28.tv_usec = 0;
      local_c = &fStack_a8;
      for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
        fStack_a8.fds_bits[local_10] = 0;
      }
      fStack_a8.fds_bits[*param_1 >> 5] = fStack_a8.fds_bits[*param_1 >> 5] | 1 << (*param_1 & 0x1f)
      ;
      local_20 = select(*param_1 + 1,&fStack_a8,(fd_set *)0x0,(fd_set *)0x0,&local_28);
      if ((fStack_a8.fds_bits[*param_1 >> 5] >> (*param_1 & 0x1f) & 1U) == 0) {
        return 0xfffffffe;
      }
      local_20 = recv(*param_1,param_4,*param_5,0);
      if ((int)local_20 < 0) {
        return local_20;
      }
      if (((int)local_20 < 1) || (*param_4 != '<')) break;
      if (param_6 != (code *)0x0) {
        if (local_20 == *param_5) {
          local_20 = *param_5 - 1;
        }
        param_4[local_20] = '\0';
        (*param_6)(param_4,local_20);
      }
    }
    *param_5 = local_20;
    local_bc = 0;
  }
  return local_bc;
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_attach_helper @ 0003e4a8  (260 bytes) */

int wpa_ctrl_attach_helper(undefined4 param_1,int param_2)

{
  int iVar1;
  char *local_30;
  int local_2c;
  int local_1c;
  undefined1 auStack_16 [10];
  int local_c;
  
  local_1c = 10;
  if (param_2 == 0) {
    local_30 = "DETACH";
  }
  else {
    local_30 = "ATTACH";
  }
  local_2c = wpa_ctrl_request(param_1,local_30,6,auStack_16,&local_1c,0);
  if (-1 < local_2c) {
    if (local_1c == 3) {
      local_c = local_2c;
      iVar1 = memcmp(auStack_16,&DAT_0003f824,3);
      if (iVar1 == 0) {
        local_2c = 0;
        goto LAB_0003e59c;
      }
    }
    local_2c = -1;
  }
LAB_0003e59c:
  return local_2c;
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_attach @ 0003e5bc  (44 bytes) */

undefined4 wpa_ctrl_attach(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = wpa_ctrl_attach_helper(param_1,1);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_detach @ 0003e5e8  (44 bytes) */

undefined4 wpa_ctrl_detach(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = wpa_ctrl_attach_helper(param_1,0);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_recv @ 0003e614  (128 bytes) */

size_t wpa_ctrl_recv(int *param_1,void *param_2,size_t *param_3)

{
  size_t local_20;
  
  local_20 = recv(*param_1,param_2,*param_3,0);
  if (-1 < (int)local_20) {
    *param_3 = local_20;
    local_20 = 0;
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_pending @ 0003e694  (288 bytes) */

uint wpa_ctrl_pending(uint *param_1)

{
  fd_set fStack_98;
  timeval local_18;
  uint local_10;
  fd_set *local_c;
  
  local_18.tv_sec = 0;
  local_18.tv_usec = 0;
  local_c = &fStack_98;
  for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
    fStack_98.fds_bits[local_10] = 0;
  }
  fStack_98.fds_bits[*param_1 >> 5] = fStack_98.fds_bits[*param_1 >> 5] | 1 << (*param_1 & 0x1f);
  select(*param_1 + 1,&fStack_98,(fd_set *)0x0,(fd_set *)0x0,&local_18);
  return fStack_98.fds_bits[*param_1 >> 5] >> (*param_1 & 0x1f) & 1;
}



/* ---------------------------------------------------------------- */
/* wpa_ctrl_get_fd @ 0003e7b4  (40 bytes) */

undefined4 wpa_ctrl_get_fd(undefined4 *param_1)

{
  return *param_1;
}



/* ---------------------------------------------------------------- */
/* stat @ 0003e7dc  (28 bytes) */

int stat(char *__file,stat *__buf)

{
  int iVar1;
  
  iVar1 = __xstat(3,__file,__buf);
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* _fini @ 0003e7ec  (8 bytes) */

void _fini(void)

{
  return;
}



