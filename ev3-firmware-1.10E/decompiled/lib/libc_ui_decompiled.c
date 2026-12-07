/* libc_ui.so : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* _init @ 00012708  (12 bytes) */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  iVar1 = call_gmon_start();
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* call_gmon_start @ 00012e18  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x00012e2c) */

void processEntry call_gmon_start(void)

{
  __gmon_start__();
  return;
}



/* ---------------------------------------------------------------- */
/* __do_global_dtors_aux @ 00012e3c  (68 bytes) */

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
/* frame_dummy @ 00012e90  (56 bytes) */

/* WARNING: Removing unreachable block (ram,0x00012ebc) */

void frame_dummy(void)

{
  if (__JCR_END__ == 0) {
    return;
  }
  _Jv_RegisterClasses(&__JCR_END__);
  return;
}



/* ---------------------------------------------------------------- */
/* new_bat_temp @ 00012ed8  (3332 bytes) */

undefined4 new_bat_temp(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_2c;
  undefined4 local_28;
  
  uVar7 = __gnu_mcount_nc();
  uVar6 = (undefined4)((ulonglong)uVar7 >> 0x20);
  uVar5 = (undefined4)uVar7;
  if (index_6552 < 1) {
    I_bat_mean_6553 = uVar6;
  }
  else {
    uVar1 = __aeabi_i2f(index_6552);
    uVar1 = __mulsf3(uVar1,I_bat_mean_6553);
    uVar1 = __addsf3(uVar1,uVar6);
    uVar2 = __aeabi_i2f(index_6552 + 1);
    I_bat_mean_6553 = __divsf3(uVar1,uVar2);
  }
  index_6552 = index_6552 + 1;
  uVar1 = __mulsf3(uVar5,uVar5);
  uVar1 = __mulsf3(uVar1,uVar5);
  uVar1 = __mulsf3(uVar1,uVar5);
  uVar7 = __extendsfdf2(uVar1);
  uVar7 = __aeabi_dmul((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0xa6937d20,0x3f8cd141);
  uVar1 = __mulsf3(uVar5,uVar5);
  uVar1 = __mulsf3(uVar1,uVar5);
  uVar8 = __extendsfdf2(uVar1);
  uVar8 = __aeabi_dmul((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0xcb641701,0xbfd575f2);
  uVar7 = __aeabi_dadd((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar8,
                       (int)((ulonglong)uVar8 >> 0x20));
  uVar1 = __mulsf3(uVar5,uVar5);
  uVar8 = __extendsfdf2(uVar1);
  uVar8 = __aeabi_dmul((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x842fa509,0x4007779c);
  uVar7 = __aeabi_dadd((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar8,
                       (int)((ulonglong)uVar8 >> 0x20));
  uVar8 = __extendsfdf2(uVar5);
  uVar8 = __aeabi_dmul((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0xa808c826,0xc0267c70);
  uVar7 = __aeabi_dadd((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar8,
                       (int)((ulonglong)uVar8 >> 0x20));
  uVar7 = __aeabi_dadd((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0x10c6f7a,0x4030e5c0);
  uVar1 = __truncdfsf2((int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
  uVar2 = __mulsf3(uVar5,uVar5);
  uVar2 = __mulsf3(uVar2,uVar5);
  uVar2 = __mulsf3(uVar2,uVar5);
  uVar7 = __extendsfdf2(uVar2);
  uVar7 = __aeabi_dmul((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0xa3443d47,0x3f8d883b);
  uVar2 = __mulsf3(uVar5,uVar5);
  uVar2 = __mulsf3(uVar2,uVar5);
  uVar8 = __extendsfdf2(uVar2);
  uVar8 = __aeabi_dmul((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x846e8f2a,0xbfd44545);
  uVar7 = __aeabi_dadd((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar8,
                       (int)((ulonglong)uVar8 >> 0x20));
  uVar2 = __mulsf3(uVar5,uVar5);
  uVar8 = __extendsfdf2(uVar2);
  uVar8 = __aeabi_dmul((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0xeb80ecfa,0x4004798a);
  uVar7 = __aeabi_dadd((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar8,
                       (int)((ulonglong)uVar8 >> 0x20));
  uVar8 = __extendsfdf2(uVar5);
  uVar8 = __aeabi_dmul((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x26cc1ca,0xc0222b0c);
  uVar7 = __aeabi_dadd((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar8,
                       (int)((ulonglong)uVar8 >> 0x20));
  uVar7 = __aeabi_dadd((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0x3c968944,0x4029969e);
  uVar2 = __truncdfsf2((int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
  uVar2 = __aeabi_fsub(uVar1,uVar2);
  uVar3 = __aeabi_fsub(0x3d4ccccd,0x40000000);
  uVar2 = __divsf3(uVar2,uVar3);
  uVar3 = __mulsf3(uVar2,uVar1);
  uVar1 = __aeabi_fsub(uVar1,uVar3);
  uVar2 = __mulsf3(I_bat_mean_6553,uVar2);
  uVar1 = __addsf3(uVar2,uVar1);
  iVar4 = __aeabi_fcmpgt(uVar5,0x40f00000);
  if ((iVar4 == 0) || (has_passed_7v5_flag_6566 != 'N')) {
    uVar5 = __aeabi_fsub(uVar1,R_bat_model_old_6557);
    iVar4 = __aeabi_fcmpgt(uVar5,0);
    if (iVar4 == 0) {
      uVar5 = __aeabi_fsub(uVar1,R_bat_model_old_6557);
      uVar5 = __mulsf3(uVar5,R_bat_neg_gain);
      R_bat_6559 = __addsf3(uVar5,R_bat_6559);
    }
    else {
      uVar5 = __addsf3(R_bat_6559,uVar1);
      R_bat_6559 = __aeabi_fsub(uVar5,R_bat_model_old_6557);
    }
    has_passed_7v5_flag_6566 = 'Y';
  }
  else {
    R_bat_6559 = R_bat_init;
  }
  R_bat_model_old_6557 = uVar1;
  uVar5 = __mulsf3(R_bat_6559,uVar6);
  uVar5 = __mulsf3(uVar5,uVar6);
  uVar5 = __mulsf3(uVar5,0x3ecccccd);
  uVar5 = __mulsf3(uVar5,battery_power_boost);
  uVar5 = __divsf3(uVar5,heat_cap_bat);
  iVar4 = __aeabi_fcmpgt(T_bat_6555,T_elec_6556);
  if (iVar4 == 0) {
    local_3c = 0;
  }
  else {
    uVar6 = __aeabi_fsub(T_bat_6555,T_elec_6556);
    uVar6 = __mulsf3(uVar6,K_bat_loss_to_elec);
    local_3c = __mulsf3(uVar6,0x3ecccccd);
  }
  iVar4 = __aeabi_fcmplt(T_bat_6555,T_elec_6556);
  if (iVar4 == 0) {
    local_38 = 0;
  }
  else {
    uVar6 = __aeabi_fsub(T_elec_6556,T_bat_6555);
    uVar6 = __mulsf3(uVar6,K_bat_gain_from_elec);
    local_38 = __mulsf3(uVar6,0x3ecccccd);
  }
  uVar6 = __mulsf3(K_bat_to_room,T_bat_6555);
  uVar6 = __mulsf3(uVar6,0x3ecccccd);
  uVar1 = __mulsf3(K_elec_heat_slope,0x3ecccccd);
  iVar4 = __aeabi_fcmpgt(T_elec_6556,T_bat_6555);
  if (iVar4 == 0) {
    local_2c = 0;
  }
  else {
    uVar2 = __aeabi_fsub(T_elec_6556,T_bat_6555);
    uVar2 = __mulsf3(uVar2,K_elec_loss_to_bat);
    local_2c = __mulsf3(uVar2,0x3ecccccd);
  }
  iVar4 = __aeabi_fcmplt(T_elec_6556,T_bat_6555);
  if (iVar4 == 0) {
    local_28 = 0;
  }
  else {
    uVar2 = __aeabi_fsub(T_bat_6555,T_elec_6556);
    uVar2 = __mulsf3(uVar2,K_elec_gain_from_bat);
    local_28 = __mulsf3(uVar2,0x3ecccccd);
  }
  uVar2 = __mulsf3(K_elec_to_room,T_elec_6556);
  uVar2 = __mulsf3(uVar2,0x3ecccccd);
  uVar5 = __addsf3(T_bat_6555,uVar5);
  uVar5 = __addsf3(uVar5,local_3c);
  uVar5 = __addsf3(uVar5,local_38);
  T_bat_6555 = __addsf3(uVar5,uVar6);
  uVar5 = __addsf3(T_elec_6556,uVar1);
  uVar5 = __addsf3(uVar5,local_2c);
  uVar5 = __addsf3(uVar5,local_28);
  T_elec_6556 = __addsf3(uVar5,uVar2);
  return T_bat_6555;
}



/* ---------------------------------------------------------------- */
/* cUiDownloadSuccesSound @ 00013c94  (64 bytes) */

void cUiDownloadSuccesSound(void)

{
  undefined1 uStack_9;
  
  __gnu_mcount_nc();
  ExecuteByteCode(&DownloadSuccesSound,0,&uStack_9);
  return;
}



/* ---------------------------------------------------------------- */
/* cUiButtonClr @ 00013cdc  (164 bytes) */

void cUiButtonClr(void)

{
  int *piVar1;
  undefined1 auStack_18 [20];
  
  piVar1 = (int *)(auStack_18 + 0x14);
  __gnu_mcount_nc();
  do {
    piVar1[-4] = 0x2351c;
    piVar1[-4] = piVar1[-4] + 0x13d04;
    *(undefined1 *)((int)piVar1 + -5) = 0;
    while (*(char *)((int)piVar1 + -5) < '\x06') {
      *(byte *)(*(int *)(piVar1[-4] + 0x290) + (int)*(char *)((int)piVar1 + -5) + 0x7449) =
           *(byte *)(*(int *)(piVar1[-4] + 0x290) + (int)*(char *)((int)piVar1 + -5) + 0x7449) &
           0xc3;
      *(char *)((int)piVar1 + -5) = *(char *)((int)piVar1 + -5) + '\x01';
    }
    piVar1 = (int *)*piVar1;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiButtonFlush @ 00013d8c  (164 bytes) */

void cUiButtonFlush(void)

{
  int *piVar1;
  undefined1 auStack_18 [20];
  
  piVar1 = (int *)(auStack_18 + 0x14);
  __gnu_mcount_nc();
  do {
    piVar1[-4] = 0x2346c;
    piVar1[-4] = piVar1[-4] + 0x13db4;
    *(undefined1 *)((int)piVar1 + -5) = 0;
    while (*(char *)((int)piVar1 + -5) < '\x06') {
      *(byte *)(*(int *)(piVar1[-4] + 0x290) + (int)*(char *)((int)piVar1 + -5) + 0x7449) =
           *(byte *)(*(int *)(piVar1[-4] + 0x290) + (int)*(char *)((int)piVar1 + -5) + 0x7449) &
           0xc3;
      *(char *)((int)piVar1 + -5) = *(char *)((int)piVar1 + -5) + '\x01';
    }
    piVar1 = (int *)*piVar1;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiSetLed @ 00013e3c  (328 bytes) */

void cUiSetLed(void)

{
  char local_a [2];
  
  UiInstance[0x7448] = __gnu_mcount_nc();
  if (2 < (int)UiInstance._29676_4_) {
    if (UiInstance[0x7482] == '\0') {
      local_a[0] = UiInstance[0x7448] + '0';
    }
    else if (((UiInstance[0x7448] == '\x04') || (UiInstance[0x7448] == '\x05')) ||
            (UiInstance[0x7448] == '\x06')) {
      local_a[0] = '6';
    }
    else if (((UiInstance[0x7448] == '\a') || (UiInstance[0x7448] == '\b')) ||
            (UiInstance[0x7448] == '\t')) {
      local_a[0] = '9';
    }
    else {
      local_a[0] = '3';
    }
    local_a[1] = 0;
    write(UiInstance._29676_4_,local_a,2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiAlive @ 00013f98  (56 bytes) */

void cUiAlive(void)

{
  __gnu_mcount_nc();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiInit @ 00013fdc  (3036 bytes) */

undefined4 cUiInit(void)

{
  size_t sVar1;
  int iVar2;
  char *pcVar3;
  tm tStack_870;
  char acStack_844 [16];
  undefined2 uStack_834;
  in_addr local_830;
  utsname auStack_824 [5];
  char local_54 [32];
  undefined4 local_34;
  undefined4 local_30;
  void *local_2c;
  void *local_28;
  char local_21;
  size_t local_20;
  int local_1c;
  int local_18;
  utsname *local_14;
  
  __gnu_mcount_nc();
  local_30 = 0;
  cUiAlive();
  UiInstance[0x7440] = 0;
  UiInstance[0x7439] = 0;
  UiInstance[0x7443] = 0;
  UiInstance[0x7442] = 0;
  UiInstance[0x7441] = 0;
  UiInstance[0x7444] = 0;
  UiInstance[0x7447] = 0;
  UiInstance[0x78f0] = 0;
  UiInstance[0x78f1] = 0;
  UiInstance._31218_2_ = 0;
  UiInstance[0x7475] = 0;
  UiInstance[0x7476] = 0;
  UiInstance._29816_2_ = 0xffff;
  UiInstance._29818_2_ = 0xffff;
  UiInstance[0x7438] = 0;
  UiInstance[0x747c] = 0;
  UiInstance[0x747e] = 0;
  UiInstance[0x747f] = 0;
  UiInstance[0x7480] = 0;
  UiInstance[0x7482] = 0;
  UiInstance[0x7483] = 0;
  UiInstance[0x7484] = 0;
  UiInstance[0x7485] = 0;
  UiInstance[0x7481] = 0;
  UiInstance._17664_4_ = UiInstance;
  UiInstance._17676_4_ = 0x3fddc;
  UiInstance._22852_4_ = 0x3fde8;
  UiInstance._23292_2_ = 0;
  UiInstance._23294_2_ = 0;
  UiInstance._29732_4_ = 0;
  UiInstance._29736_4_ = 0x41100000;
  UiInstance._29740_4_ = 0;
  UiInstance._29744_4_ = 0;
  UiInstance._29748_4_ = 0;
  local_30 = dTerminalInit();
  UiInstance._29672_4_ = open("/dev/lms_power",2);
  UiInstance._29676_4_ = open("/dev/lms_ui",0x1002);
  UiInstance._29680_4_ = open("/dev/lms_analog",0x1002);
  dLcdInit(UiInstance._17664_4_);
  local_34 = 0;
  if ((int)UiInstance._29676_4_ < 3) {
    LogErrorNumber(0xb);
    local_30 = 2;
  }
  else {
    local_2c = mmap((void *)0x0,6,3,1,UiInstance._29676_4_,0);
    if (local_2c == (void *)0xffffffff) {
      LogErrorNumber(10);
      local_30 = 2;
    }
    else {
      UiInstance._17676_4_ = local_2c;
    }
    read(UiInstance._29676_4_,UiInstance + 0x79fc,6);
    sscanf(UiInstance + 0x79fd,"%f",&local_34);
  }
  local_34 = __mulsf3(local_34,0x41200000);
  UiInstance[0x7a40] = __aeabi_f2iz(local_34);
  if ((int)UiInstance._29680_4_ < 3) {
    LogErrorNumber(3);
    local_30 = 2;
  }
  else {
    local_28 = mmap((void *)0x0,0x1434,3,1,UiInstance._29680_4_,0);
    if (local_28 == (void *)0xffffffff) {
      LogErrorNumber(4);
      local_30 = 2;
    }
    else {
      UiInstance._22852_4_ = local_28;
    }
  }
  snprintf(UiInstance + 0x7a02,7,"V%4.2f%c",1.1,'E');
  snprintf(local_54,0x20,"%s %s","Mar  5 2018","12:58:25");
  strptime(local_54,"%B %d %Y %H:%M:%S",&tStack_870);
  strftime(UiInstance + 0x7a09,0xb,"%y%m%d%H%M",&tStack_870);
  local_14 = auStack_824;
  uname(local_14);
  snprintf(UiInstance + 0x7a14,0x11,"%s %s",local_14->sysname,local_14->release);
  memcpy(UiInstance + 0x7a25,&DAT_0002e8b4,2);
  sVar1 = strlen(local_14->version);
  local_20 = sVar1 - 9;
  if (0 < (int)local_20) {
    builtin_strncpy(local_14->release + sVar1 + 0x38,"    ",4);
    local_20 = sVar1 - 5;
    local_20 = strlen(local_14->version);
    local_21 = '\0';
    local_1c = 0;
    while ((local_1c < (int)local_20 && (local_21 == '\0'))) {
      pcVar3 = strptime(local_14->version + local_1c,"%B %d %H:%M:%S %Y",&tStack_870);
      if (pcVar3 != (char *)0x0) {
        local_21 = '\x01';
      }
      local_1c = local_1c + 1;
    }
    if (local_21 != '\0') {
      strftime(UiInstance + 0x7a25,0xb,"%y%m%d%H%M",&tStack_870);
    }
  }
  UiInstance[0x7a30] = 0;
  local_18 = socket(2,2,0);
  uStack_834 = 2;
  strncpy(acStack_844,"eth0",0xf);
  iVar2 = ioctl(local_18,0x8915,acStack_844);
  if (-1 < iVar2) {
    pcVar3 = inet_ntoa(local_830);
    snprintf(UiInstance + 0x7a30,0x10,"%s",pcVar3);
  }
  close(local_18);
  cUiButtonClr();
  UiInstance._29834_2_ = 0x1d4c;
  UiInstance._29836_2_ = 0x1838;
  UiInstance._29840_4_ = 0x40c66666;
  UiInstance._29844_4_ = 0x40b00000;
  UiInstance._29848_4_ = 0x40b00000;
  UiInstance._29852_4_ = 0x40900000;
  UiInstance[0x747d] = 0;
  if ((2 < (int)UiInstance._29672_4_) && (read(UiInstance._29672_4_,local_54,2), local_54[0] == '1')
     ) {
    UiInstance[0x747d] = 1;
    UiInstance._29834_2_ = 0x1d4c;
    UiInstance._29836_2_ = 0x1bbc;
    UiInstance._29840_4_ = 0x40e33333;
    UiInstance._29844_4_ = 0x40d00000;
    UiInstance._29848_4_ = 0x40d00000;
    UiInstance._29852_4_ = 0x40c00000;
  }
  return local_30;
}



/* ---------------------------------------------------------------- */
/* cUiOpen @ 00014d14  (168 bytes) */

undefined4 cUiOpen(void)

{
  __gnu_mcount_nc();
  memcpy(UiInstance + 0x1700,UiInstance,0xb80);
  cUiButtonClr();
  cUiSetLed(7);
  UiInstance[0x7442] = 3;
  UiInstance[0x7443] = 1;
  UiInstance[0x7441] = 0;
  return 0;
}



/* ---------------------------------------------------------------- */
/* cUiClose @ 00014dd0  (216 bytes) */

undefined4 cUiClose(void)

{
  __gnu_mcount_nc();
  UiInstance[0x7483] = UiInstance[0x7483] & 0x7f;
  UiInstance[0x7443] = 0;
  UiInstance[0x7442] = 0;
  UiInstance[0x7441] = 1;
  UiInstance[0x7444] = 0;
  UiInstance[0x5b0c] = 1;
  cUiSetLed(1);
  cUiButtonClr();
  return 0;
}



/* ---------------------------------------------------------------- */
/* cUiExit @ 00014ec8  (316 bytes) */

undefined4 cUiExit(void)

{
  __gnu_mcount_nc();
  dTerminalExit();
  if (2 < (int)UiInstance._29680_4_) {
    munmap((void *)UiInstance._22852_4_,0x1434);
    close(UiInstance._29680_4_);
  }
  if (2 < (int)UiInstance._29676_4_) {
    munmap((void *)UiInstance._17676_4_,6);
    close(UiInstance._29676_4_);
  }
  if (2 < (int)UiInstance._29672_4_) {
    close(UiInstance._29672_4_);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cUiUpdateButtons @ 00015024  (2116 bytes) */

void cUiUpdateButtons(void)

{
  uint uVar1;
  int *piVar2;
  undefined1 local_18 [20];
  
  piVar2 = (int *)(local_18 + 0x14);
  uVar1 = __gnu_mcount_nc();
  do {
    piVar2[-5] = 0x221d4;
    piVar2[-5] = piVar2[-5] + 0x1504c;
    *(short *)((int)piVar2 + -0xe) = (short)uVar1;
    *(undefined1 *)((int)piVar2 + -5) = 0;
    while (*(char *)((int)piVar2 + -5) < '\x06') {
      if (*(char *)(*(int *)(*(int *)(piVar2[-5] + 0x290) + 0x450c) +
                   (int)*(char *)((int)piVar2 + -5)) == '\0') {
        if ((0 < *(short *)(*(int *)(piVar2[-5] + 0x290) +
                            (*(char *)((int)piVar2 + -5) + 0x3a2c) * 2 + 4)) &&
           (*(short *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a2c) * 2 + 4
                      ) = *(short *)(*(int *)(piVar2[-5] + 0x290) +
                                     (*(char *)((int)piVar2 + -5) + 0x3a2c) * 2 + 4) -
                          *(short *)((int)piVar2 + -0xe),
           *(short *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a2c) * 2 + 4)
           < 1)) {
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) &
               0xfe;
          *(undefined2 *)
           (*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a2c) * 2 + 4) = 0;
        }
      }
      else {
        if (*(short *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a2c) * 2 + 4
                      ) == 0) {
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) |
               1;
        }
        *(undefined2 *)
         (*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a2c) * 2 + 4) = 0x1e;
      }
      if ((*(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) & 1)
          == 0) {
        if ((*(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) & 2
            ) != 0) {
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) &
               0xfd;
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) &
               0xdf;
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) |
               0x10;
        }
      }
      else {
        if ((*(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) & 2
            ) == 0) {
          *(undefined1 *)(*(int *)(piVar2[-5] + 0x290) + 0x7474) = 3;
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) |
               2;
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) |
               4;
          *(undefined2 *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a28) * 2)
               = 0;
          *(undefined2 *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a34) * 2)
               = 400;
        }
        if (*(short *)((int)piVar2 + -0xe) <
            *(short *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a34) * 2)) {
          *(short *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a34) * 2) =
               *(short *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a34) * 2)
               - *(short *)((int)piVar2 + -0xe);
        }
        else if ((*(char *)((int)piVar2 + -5) != '\x01') && (*(char *)((int)piVar2 + -5) != '\x05'))
        {
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + 0x7474) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + 0x7474) | 3;
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) |
               4;
          *(undefined2 *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a34) * 2)
               = 200;
        }
        *(short *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a28) * 2) =
             *(short *)(*(int *)(piVar2[-5] + 0x290) + (*(char *)((int)piVar2 + -5) + 0x3a28) * 2) +
             *(short *)((int)piVar2 + -0xe);
        if (2999 < *(short *)(*(int *)(piVar2[-5] + 0x290) +
                             (*(char *)((int)piVar2 + -5) + 0x3a28) * 2)) {
          if ((*(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) &
              0x20) == 0) {
            *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
                 *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449)
                 | 0x20;
          }
          *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) =
               *(byte *)(*(int *)(piVar2[-5] + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) |
               8;
        }
      }
      uVar1 = piVar2[-5];
      if ((*(byte *)(*(int *)(uVar1 + 0x290) + (int)*(char *)((int)piVar2 + -5) + 0x7449) & 0xc) !=
          0) {
        uVar1 = *(byte *)(*(int *)(piVar2[-5] + 700) + 0x26e5) | 4;
        *(char *)(*(int *)(piVar2[-5] + 700) + 0x26e5) = (char)uVar1;
      }
      *(char *)((int)piVar2 + -5) = *(char *)((int)piVar2 + -5) + '\x01';
    }
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiUpdateInput @ 00015888  (620 bytes) */

undefined4 cUiUpdateInput(void)

{
  char cVar1;
  int iVar2;
  byte local_9;
  
  __gnu_mcount_nc();
  cVar1 = GetTerminalEnable();
  if ((cVar1 == '\0') || (iVar2 = dTerminalRead(&local_9), iVar2 != 0)) goto LAB_00015ae0;
  if (local_9 == 0xd) {
LAB_00015970:
    if (UiInstance[0x78f0] != '\0') {
      UiInstance[0x78f1] = UiInstance[0x78f0];
      UiInstance[0x78f0] = '\0';
    }
  }
  else {
    if (local_9 < 0xe) {
      if (local_9 == 10) goto LAB_00015970;
    }
    else {
      if (local_9 == 0x20) {
        UiInstance[0x7447] = local_9;
        goto LAB_00015ae0;
      }
      if (local_9 == 0x3c) {
        UiInstance[0x7447] = local_9;
        goto LAB_00015ae0;
      }
    }
    UiInstance[UiInstance[0x78f0] + 0x788b] = local_9;
    cVar1 = UiInstance[0x78f0] + '\x01';
    if ('c' < (char)(UiInstance[0x78f0] + '\x01')) {
      cVar1 = UiInstance[0x78f0];
    }
    UiInstance[0x78f0] = cVar1;
    UiInstance[UiInstance[0x78f0] + 0x788b] = 0;
  }
LAB_00015ae0:
  dLcdRead();
  return 0;
}



/* ---------------------------------------------------------------- */
/* cUiEscape @ 00015b0c  (96 bytes) */

void cUiEscape(void)

{
  int *piVar1;
  undefined1 auStack_10 [12];
  
  piVar1 = (int *)(auStack_10 + 0xc);
  __gnu_mcount_nc();
  do {
    *(undefined1 *)((int)piVar1 + -5) = UiInstance[0x7447];
    UiInstance[0x7447] = 0;
    piVar1 = (int *)*piVar1;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiTestpin @ 00015b78  (132 bytes) */

void cUiTestpin(void)

{
  undefined1 local_9;
  
  local_9 = __gnu_mcount_nc();
  if (2 < (int)UiInstance._29672_4_) {
    write(UiInstance._29672_4_,&local_9,1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* AtoN @ 00015c08  (144 bytes) */

void AtoN(void)

{
  undefined1 uVar1;
  int *piVar2;
  undefined1 auStack_18 [20];
  
  piVar2 = (int *)(auStack_18 + 0x14);
  uVar1 = __gnu_mcount_nc();
  do {
    *(undefined1 *)((int)piVar2 + -0xd) = uVar1;
    *(undefined1 *)((int)piVar2 + -5) = 0;
    if ((*(char *)((int)piVar2 + -0xd) < '0') || ('9' < *(char *)((int)piVar2 + -0xd))) {
      *(byte *)((int)piVar2 + -0xd) = *(byte *)((int)piVar2 + -0xd) | 0x20;
      if (('`' < *(char *)((int)piVar2 + -0xd)) && (*(char *)((int)piVar2 + -0xd) < 'g')) {
        *(char *)((int)piVar2 + -5) = *(char *)((int)piVar2 + -0xd) + -0x57;
      }
    }
    else {
      *(char *)((int)piVar2 + -5) = *(char *)((int)piVar2 + -0xd) + -0x30;
    }
    uVar1 = *(undefined1 *)((int)piVar2 + -5);
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiFlushBuffer @ 00015c98  (180 bytes) */

void cUiFlushBuffer(void)

{
  char cVar1;
  
  __gnu_mcount_nc();
  if (UiInstance._31218_2_ != 0) {
    cVar1 = GetTerminalEnable();
    if (cVar1 != '\0') {
      dTerminalWrite(0x431ca,UiInstance._31218_2_);
    }
    UiInstance._31218_2_ = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiWriteString @ 00015d5c  (244 bytes) */

void cUiWriteString(void)

{
  char *local_c;
  
  for (local_c = (char *)__gnu_mcount_nc(); *local_c != '\0'; local_c = local_c + 1) {
    UiInstance[(short)UiInstance._31218_2_ + 0x78f2] = *local_c;
    UiInstance._31218_2_ = UiInstance._31218_2_ + 1;
    if (0xfe < (short)UiInstance._31218_2_) {
      cUiFlushBuffer();
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiButtonRemap @ 00015e60  (136 bytes) */

void cUiButtonRemap(void)

{
  undefined1 uVar1;
  int *piVar2;
  undefined1 local_18 [20];
  
  piVar2 = (int *)(local_18 + 0x14);
  uVar1 = __gnu_mcount_nc();
  do {
    piVar2[-5] = 0x21398;
    piVar2[-5] = piVar2[-5] + 0x15e88;
    *(undefined1 *)((int)piVar2 + -0xd) = uVar1;
    if ((*(char *)((int)piVar2 + -0xd) < '\0') || ('\a' < *(char *)((int)piVar2 + -0xd))) {
      *(undefined1 *)((int)piVar2 + -5) = 6;
    }
    else {
      *(undefined1 *)((int)piVar2 + -5) =
           *(undefined1 *)(*(int *)(piVar2[-5] + 0x2a8) + (int)*(char *)((int)piVar2 + -0xd));
    }
    uVar1 = *(undefined1 *)((int)piVar2 + -5);
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiSetPress @ 00015ef0  (528 bytes) */

void cUiSetPress(void)

{
  char cVar1;
  char extraout_r1;
  char local_9;
  
  cVar1 = __gnu_mcount_nc();
  cVar1 = cUiButtonRemap((int)cVar1);
  if (cVar1 < '\x06') {
    if (extraout_r1 == '\0') {
      UiInstance[cVar1 + 0x7449] = UiInstance[cVar1 + 0x7449] & 0xfe;
    }
    else {
      UiInstance[cVar1 + 0x7449] = UiInstance[cVar1 + 0x7449] | 1;
    }
  }
  else if (cVar1 == '\x06') {
    if (extraout_r1 == '\0') {
      for (local_9 = '\0'; local_9 < '\x06'; local_9 = local_9 + '\x01') {
        UiInstance[local_9 + 0x7449] = UiInstance[local_9 + 0x7449] & 0xfe;
      }
    }
    else {
      for (local_9 = '\0'; local_9 < '\x06'; local_9 = local_9 + '\x01') {
        UiInstance[local_9 + 0x7449] = UiInstance[local_9 + 0x7449] | 1;
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiGetPress @ 0001610c  (280 bytes) */

undefined1 cUiGetPress(void)

{
  char cVar1;
  char local_11;
  undefined1 local_9;
  
  cVar1 = __gnu_mcount_nc();
  local_9 = 0;
  cVar1 = cUiButtonRemap((int)cVar1);
  if (cVar1 < '\x06') {
    if ((UiInstance[cVar1 + 0x7449] & 2) != 0) {
      local_9 = 1;
    }
  }
  else if (cVar1 == '\x06') {
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 2) != 0) {
        local_9 = 1;
      }
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cUiTestShortPress @ 00016230  (396 bytes) */

undefined1 cUiTestShortPress(void)

{
  char cVar1;
  char local_11;
  undefined1 local_9;
  
  cVar1 = __gnu_mcount_nc();
  local_9 = 0;
  cVar1 = cUiButtonRemap((int)cVar1);
  if (cVar1 < '\x06') {
    if ((UiInstance[cVar1 + 0x7449] & 4) != 0) {
      local_9 = 1;
    }
  }
  else if (cVar1 == '\x06') {
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 4) != 0) {
        local_9 = 1;
      }
    }
  }
  else if (cVar1 == '\a') {
    local_9 = 1;
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 4) != 0) {
        local_9 = 0;
      }
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cUiGetShortPress @ 000163c8  (660 bytes) */

char cUiGetShortPress(void)

{
  char cVar1;
  char local_11;
  char local_9;
  
  cVar1 = __gnu_mcount_nc();
  local_9 = '\0';
  cVar1 = cUiButtonRemap((int)cVar1);
  if (cVar1 < '\x06') {
    if ((UiInstance[cVar1 + 0x7449] & 4) != 0) {
      UiInstance[cVar1 + 0x7449] = UiInstance[cVar1 + 0x7449] & 0xfb;
      local_9 = '\x01';
    }
  }
  else if (cVar1 == '\x06') {
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 4) != 0) {
        UiInstance[local_11 + 0x7449] = UiInstance[local_11 + 0x7449] & 0xfb;
        local_9 = '\x01';
      }
    }
  }
  else if (cVar1 == '\a') {
    local_9 = '\x01';
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 4) != 0) {
        UiInstance[local_11 + 0x7449] = UiInstance[local_11 + 0x7449] & 0xfb;
        local_9 = '\0';
      }
    }
  }
  if (local_9 != '\0') {
    UiInstance[0x74a1] = 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cUiGetBumbed @ 0001666c  (624 bytes) */

undefined1 cUiGetBumbed(void)

{
  char cVar1;
  char local_11;
  undefined1 local_9;
  
  cVar1 = __gnu_mcount_nc();
  local_9 = 0;
  cVar1 = cUiButtonRemap((int)cVar1);
  if (cVar1 < '\x06') {
    if ((UiInstance[cVar1 + 0x7449] & 0x10) != 0) {
      UiInstance[cVar1 + 0x7449] = UiInstance[cVar1 + 0x7449] & 0xef;
      local_9 = 1;
    }
  }
  else if (cVar1 == '\x06') {
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 0x10) != 0) {
        UiInstance[local_11 + 0x7449] = UiInstance[local_11 + 0x7449] & 0xef;
        local_9 = 1;
      }
    }
  }
  else if (cVar1 == '\a') {
    local_9 = 1;
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 0x10) != 0) {
        UiInstance[local_11 + 0x7449] = UiInstance[local_11 + 0x7449] & 0xef;
        local_9 = 0;
      }
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cUiTestLongPress @ 000168e8  (396 bytes) */

undefined1 cUiTestLongPress(void)

{
  char cVar1;
  char local_11;
  undefined1 local_9;
  
  cVar1 = __gnu_mcount_nc();
  local_9 = 0;
  cVar1 = cUiButtonRemap((int)cVar1);
  if (cVar1 < '\x06') {
    if ((UiInstance[cVar1 + 0x7449] & 8) != 0) {
      local_9 = 1;
    }
  }
  else if (cVar1 == '\x06') {
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 8) != 0) {
        local_9 = 1;
      }
    }
  }
  else if (cVar1 == '\a') {
    local_9 = 1;
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 8) != 0) {
        local_9 = 0;
      }
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cUiGetLongPress @ 00016a80  (660 bytes) */

char cUiGetLongPress(void)

{
  char cVar1;
  char local_11;
  char local_9;
  
  cVar1 = __gnu_mcount_nc();
  local_9 = '\0';
  cVar1 = cUiButtonRemap((int)cVar1);
  if (cVar1 < '\x06') {
    if ((UiInstance[cVar1 + 0x7449] & 8) != 0) {
      UiInstance[cVar1 + 0x7449] = UiInstance[cVar1 + 0x7449] & 0xf7;
      local_9 = '\x01';
    }
  }
  else if (cVar1 == '\x06') {
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 8) != 0) {
        UiInstance[local_11 + 0x7449] = UiInstance[local_11 + 0x7449] & 0xf7;
        local_9 = '\x01';
      }
    }
  }
  else if (cVar1 == '\a') {
    local_9 = '\x01';
    for (local_11 = '\0'; local_11 < '\x06'; local_11 = local_11 + '\x01') {
      if ((UiInstance[local_11 + 0x7449] & 8) != 0) {
        UiInstance[local_11 + 0x7449] = UiInstance[local_11 + 0x7449] & 0xf7;
        local_9 = '\0';
      }
    }
  }
  if (local_9 != '\0') {
    UiInstance[0x74a1] = 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cUiTestHorz @ 00016d24  (116 bytes) */

int cUiTestHorz(void)

{
  char cVar1;
  short local_a;
  
  __gnu_mcount_nc();
  local_a = 0;
  cVar1 = cUiTestShortPress(5);
  if (cVar1 != '\0') {
    local_a = -1;
  }
  cVar1 = cUiTestShortPress(4);
  if (cVar1 != '\0') {
    local_a = 1;
  }
  return (int)local_a;
}



/* ---------------------------------------------------------------- */
/* cUiGetHorz @ 00016d98  (116 bytes) */

int cUiGetHorz(void)

{
  char cVar1;
  short local_a;
  
  __gnu_mcount_nc();
  local_a = 0;
  cVar1 = cUiGetShortPress(5);
  if (cVar1 != '\0') {
    local_a = -1;
  }
  cVar1 = cUiGetShortPress(4);
  if (cVar1 != '\0') {
    local_a = 1;
  }
  return (int)local_a;
}



/* ---------------------------------------------------------------- */
/* cUiGetVert @ 00016e0c  (116 bytes) */

int cUiGetVert(void)

{
  char cVar1;
  short local_a;
  
  __gnu_mcount_nc();
  local_a = 0;
  cVar1 = cUiGetShortPress(1);
  if (cVar1 != '\0') {
    local_a = -1;
  }
  cVar1 = cUiGetShortPress(3);
  if (cVar1 != '\0') {
    local_a = 1;
  }
  return (int)local_a;
}



/* ---------------------------------------------------------------- */
/* cUiWaitForPress @ 00016e80  (72 bytes) */

int cUiWaitForPress(void)

{
  char cVar1;
  
  __gnu_mcount_nc();
  cVar1 = cUiTestShortPress(7);
  return (int)cVar1;
}



/* ---------------------------------------------------------------- */
/* cUiAlignX @ 00016ec8  (100 bytes) */

void cUiAlignX(void)

{
  undefined2 uVar1;
  int *piVar2;
  undefined1 local_10 [12];
  
  piVar2 = (int *)(local_10 + 0xc);
  uVar1 = __gnu_mcount_nc();
  do {
    *(undefined2 *)((int)piVar2 + -6) = uVar1;
    piVar2[-3] = *(ushort *)((int)piVar2 + -6) + 7 & 0xffff;
    piVar2[-3] = piVar2[-3] & 0xfff8;
    uVar1 = (undefined2)piVar2[-3];
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiUpdateCnt @ 00016f30  (992 bytes) */

void cUiUpdateCnt(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  __gnu_mcount_nc();
  if (UiInstance[0x7438] == '\0') {
    UiInstance._29716_4_ = __aeabi_i2f((int)*(short *)(UiInstance._22852_4_ + 0x1c));
    UiInstance._29720_4_ = __aeabi_i2f((int)*(short *)(UiInstance._22852_4_ + 0x1a));
    UiInstance._29724_4_ = __aeabi_i2f((int)*(short *)(UiInstance._22852_4_ + 0x1e));
    UiInstance[0x7438] = '\x01';
  }
  else {
    UiInstance._29716_4_ = __mulsf3(UiInstance._29716_4_,0x43958000);
    UiInstance._29720_4_ = __mulsf3(UiInstance._29720_4_,0x41e80000);
    UiInstance._29724_4_ = __mulsf3(UiInstance._29724_4_,0x41e80000);
    uVar1 = UiInstance._29716_4_;
    uVar2 = __aeabi_i2f((int)*(short *)(UiInstance._22852_4_ + 0x1c));
    UiInstance._29716_4_ = __addsf3(uVar1,uVar2);
    uVar1 = UiInstance._29720_4_;
    uVar2 = __aeabi_i2f((int)*(short *)(UiInstance._22852_4_ + 0x1a));
    UiInstance._29720_4_ = __addsf3(uVar1,uVar2);
    uVar1 = UiInstance._29724_4_;
    uVar2 = __aeabi_i2f((int)*(short *)(UiInstance._22852_4_ + 0x1e));
    UiInstance._29724_4_ = __addsf3(uVar1,uVar2);
    UiInstance._29716_4_ = __divsf3(UiInstance._29716_4_,0x43960000);
    UiInstance._29720_4_ = __divsf3(UiInstance._29720_4_,0x41f00000);
    UiInstance._29724_4_ = __divsf3(UiInstance._29724_4_,0x41f00000);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiUpdatePower @ 0001733c  (1144 bytes) */

void cUiUpdatePower(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  
  __gnu_mcount_nc();
  if ((UiInstance[0x7a40] == '\x02') || (UiInstance[0x7a40] == '\x03')) {
    uVar1 = __mulsf3(UiInstance._29716_4_,0x459c4000);
    uVar1 = __divsf3(uVar1,0x4a79f060);
    uVar1 = __divsf3(uVar1,0x41b00000);
    uVar2 = __mulsf3(UiInstance._29724_4_,0x459c4000);
    uVar2 = __divsf3(uVar2,0x4a79f060);
    uVar3 = __extendsfdf2(uVar2);
    uVar3 = __aeabi_ddiv((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0,0x3fe00000);
    uVar4 = __extendsfdf2(uVar1);
    uVar3 = __aeabi_dadd((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),(int)uVar4,
                         (int)((ulonglong)uVar4 >> 0x20));
    uVar3 = __aeabi_dadd((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0x9999999a,0x3fa99999);
    UiInstance._29736_4_ = __truncdfsf2((int)uVar3,(int)((ulonglong)uVar3 >> 0x20));
    uVar3 = __extendsfdf2(uVar1);
    uVar3 = __aeabi_ddiv((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0xc28f5c29,0x3fbc28f5);
    UiInstance._29740_4_ = __truncdfsf2((int)uVar3,(int)((ulonglong)uVar3 >> 0x20));
    uVar1 = __mulsf3(UiInstance._29720_4_,0x459c4000);
    uVar1 = __divsf3(uVar1,0x4a79f060);
    uVar1 = __divsf3(uVar1,0x41980000);
    uVar3 = __extendsfdf2(uVar1);
    uVar3 = __aeabi_ddiv((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0xc28f5c29,0x3fac28f5);
    UiInstance._29744_4_ = __truncdfsf2((int)uVar3,(int)((ulonglong)uVar3 >> 0x20));
  }
  else {
    uVar1 = __mulsf3(UiInstance._29716_4_,0x459c4000);
    uVar1 = __divsf3(uVar1,0x4a79f060);
    uVar1 = __divsf3(uVar1,0x41700000);
    uVar2 = __mulsf3(UiInstance._29724_4_,0x459c4000);
    uVar2 = __divsf3(uVar2,0x4a79f060);
    uVar3 = __extendsfdf2(uVar2);
    uVar3 = __aeabi_ddiv((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0,0x3fe00000);
    uVar4 = __extendsfdf2(uVar1);
    uVar3 = __aeabi_dadd((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),(int)uVar4,
                         (int)((ulonglong)uVar4 >> 0x20));
    uVar3 = __aeabi_dadd((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0x9999999a,0x3fa99999);
    UiInstance._29736_4_ = __truncdfsf2((int)uVar3,(int)((ulonglong)uVar3 >> 0x20));
    uVar3 = __extendsfdf2(uVar1);
    uVar3 = __aeabi_ddiv((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0x9999999a,0x3fa99999);
    UiInstance._29740_4_ = __truncdfsf2((int)uVar3,(int)((ulonglong)uVar3 >> 0x20));
    UiInstance._29744_4_ = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiUpdateTopline @ 0001780c  (2060 bytes) */

void cUiUpdateTopline(void)

{
  char cVar1;
  short sVar2;
  size_t sVar3;
  undefined8 uVar4;
  char acStack_2f [13];
  ushort local_22;
  ushort local_20;
  short local_1e;
  char local_1b;
  char local_1a;
  char local_19;
  
  __gnu_mcount_nc();
  if (UiInstance[0x7441] != '\0') {
    memset((void *)UiInstance._17664_4_,0,0xfd);
    local_19 = '\0';
    local_1b = cComGetBtStatus();
    if ('\0' < local_1b) {
      local_19 = '\x01';
      local_1b = local_1b >> 1;
      if ((-1 < local_1b) && (local_1b < '\x04')) {
        dLcdDrawIcon(UiInstance._17664_4_,1,0,1,1,
                     (int)*(char *)((int)&TopLineBtIconMap + (int)local_1b));
      }
    }
    if (local_19 != UiInstance[0x7487]) {
      UiInstance[0x7487] = local_19;
      UiInstance[0x7486] = 1;
    }
    local_19 = '\0';
    local_1a = cComGetWifiStatus();
    if ('\0' < local_1a) {
      local_19 = '\x01';
      local_1a = local_1a >> 1;
      if ((-1 < local_1a) && (local_1a < '\x04')) {
        dLcdDrawIcon(UiInstance._17664_4_,1,0x10,1,1,
                     (int)*(char *)((int)&TopLineWifiIconMap + (int)local_1a));
      }
    }
    if (local_19 != UiInstance[0x7488]) {
      UiInstance[0x7488] = local_19;
      UiInstance[0x7486] = 1;
    }
    cComGetBrickName(0xd,acStack_2f);
    local_22 = dLcdGetFontWidth(1);
    sVar2 = __aeabi_idiv(0xb2,(int)(short)local_22);
    local_20 = sVar2;
    sVar3 = strlen(acStack_2f);
    local_20 = ((short)(sVar2 - (short)sVar3) / 2) * local_22;
    dLcdDrawText(UiInstance._17664_4_,1,(int)(short)local_20,1,1,acStack_2f);
    if (DAT_000467d4 != '\0') {
      if (DAT_000467d4 == '\x01') {
        local_22 = 100;
        local_20 = 0x66;
        for (local_1e = 0; local_1e < 8; local_1e = local_1e + 1) {
          if (((int)DAT_000467d5 & 0x80 >> ((int)local_1e & 0xffU)) != 0) {
            dLcdFillRect(UiInstance._17664_4_,1,
                         (int)(((local_1e * 5 & 0xffffU) + (uint)local_22) * 0x10000) >> 0x10,2,5,6)
            ;
          }
          dLcdInversePixel(UiInstance._17664_4_,
                           (int)(((local_1e * 5 & 0xffffU) + (uint)local_20) * 0x10000) >> 0x10,5);
          dLcdInversePixel(UiInstance._17664_4_,
                           (int)(((local_1e * 5 & 0xffffU) + (uint)local_20) * 0x10000) >> 0x10,4);
        }
        DAT_000467d5 = '\0';
        DAT_000467d4 = '\x02';
      }
      else {
        DAT_000467d4 = '\x01';
      }
    }
    local_22 = dLcdGetIconWidth(1);
    local_20 = __aeabi_idiv(0xb2 - (short)local_22,(int)(short)local_22);
    cVar1 = cComGetUsbStatus();
    if (cVar1 != '\0') {
      dLcdDrawIcon(UiInstance._17664_4_,1,
                   ((short)local_20 + -1) * (int)(short)local_22 * 0x10000 >> 0x10,1,1,0x15);
    }
    uVar4 = __extendsfdf2(UiInstance._29736_4_);
    uVar4 = __aeabi_dmul((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0,0x408f4000);
    local_1e = __aeabi_d2iz((int)uVar4,(int)((ulonglong)uVar4 >> 0x20));
    local_1e = local_1e - UiInstance._29836_2_;
    local_1e = __aeabi_idiv((int)local_1e << 2,
                            (int)(short)UiInstance._29834_2_ - (int)(short)UiInstance._29836_2_);
    if (4 < local_1e) {
      local_1e = 4;
    }
    if (local_1e < 0) {
      local_1e = 0;
    }
    dLcdDrawIcon(UiInstance._17664_4_,1,(int)((uint)local_20 * (uint)local_22 * 0x10000) >> 0x10,1,1
                 ,(int)*(char *)((int)&TopLineBattIconMap + (int)local_1e));
    if (UiInstance[0x747d] == '\0') {
      dLcdDrawPixel(UiInstance._17664_4_,1,0xb0,4);
      dLcdDrawPixel(UiInstance._17664_4_,1,0xb0,5);
    }
    dLcdDrawLine(UiInstance._17664_4_,1,0,10,0xb2,10);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiUpdateLcd @ 00018060  (76 bytes) */

void cUiUpdateLcd(void)

{
  __gnu_mcount_nc();
  UiInstance[0x74a2] = 0;
  cUiUpdateTopline();
  dLcdUpdate(UiInstance._17664_4_);
  return;
}



/* ---------------------------------------------------------------- */
/* cUiRunScreen @ 000180b8  (1688 bytes) */

void cUiRunScreen(void)

{
  __gnu_mcount_nc();
  if (UiInstance[0x7476] != '\0') {
    return;
  }
  switch(UiInstance[0x7442]) {
  case '\0':
    break;
  case '\x01':
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\x02':
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\x03':
    UiInstance[0x7445] = 1;
    memset((void *)UiInstance._17664_4_,0,0xb80);
    cUiUpdateLcd();
    dLcdDrawPicture(UiInstance._17664_4_,1,8,0x27,0xa0,0xf,mindstorms_bits);
    cUiUpdateLcd();
    dLcdDrawText(UiInstance._17664_4_,1,8,0x4f,1,0x44402);
    cUiUpdateLcd();
    UiInstance._29696_4_ = 0;
    UiInstance[0x7446] = 0;
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    goto LAB_0001830c;
  case '\x04':
LAB_0001830c:
    if (UiInstance[0x7443] != '\0') {
      cUiSetLed(7);
    }
    dLcdDrawPicture(UiInstance._17664_4_,1,8,0x43,0xa0,2,Ani1x_bits);
    cUiUpdateLcd();
    UiInstance._29696_4_ = UiInstance._29692_4_;
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\x05':
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\x06':
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\a':
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\b':
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\t':
    dLcdDrawPicture(UiInstance._17664_4_,1,8,0x43,0xa0,2,Ani2x_bits);
    cUiUpdateLcd();
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\n':
    dLcdDrawPicture(UiInstance._17664_4_,1,8,0x43,0xa0,2,Ani3x_bits);
    cUiUpdateLcd();
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\v':
    dLcdDrawPicture(UiInstance._17664_4_,1,8,0x43,0xa0,2,Ani4x_bits);
    cUiUpdateLcd();
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  case '\f':
    dLcdDrawPicture(UiInstance._17664_4_,1,8,0x43,0xa0,2,Ani5x_bits);
    cUiUpdateLcd();
    UiInstance[0x7442] = UiInstance[0x7442] + '\x01';
    break;
  default:
    dLcdDrawPicture(UiInstance._17664_4_,1,8,0x43,0xa0,2,Ani6x_bits);
    cUiUpdateLcd();
    UiInstance[0x7442] = '\x04';
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiCheckVoltage @ 00018790  (648 bytes) */

void cUiCheckVoltage(void)

{
  int iVar1;
  
  __gnu_mcount_nc();
  cUiUpdatePower();
  iVar1 = __aeabi_fcmpge(UiInstance._29736_4_,UiInstance._29840_4_);
  if (iVar1 != 0) {
    UiInstance[0x7483] = UiInstance[0x7483] & 0xbf;
  }
  iVar1 = __aeabi_fcmple(UiInstance._29736_4_,UiInstance._29844_4_);
  if (iVar1 != 0) {
    UiInstance[0x7483] = UiInstance[0x7483] | 0x40;
  }
  iVar1 = __aeabi_fcmpge(UiInstance._29736_4_,UiInstance._29848_4_);
  if (iVar1 != 0) {
    UiInstance[0x7483] = UiInstance[0x7483] & 0xfb;
  }
  iVar1 = __aeabi_fcmplt(UiInstance._29736_4_,UiInstance._29852_4_);
  if (iVar1 == 0) {
    UiInstance._29704_4_ = UiInstance._29692_4_;
  }
  else {
    UiInstance[0x7483] = UiInstance[0x7483] | 4;
    ProgramEnd(1);
    if (9999 < (uint)(UiInstance._29692_4_ - UiInstance._29704_4_)) {
      UiInstance[0x747c] = 1;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiCheckTemp @ 00018a48  (472 bytes) */

void cUiCheckTemp(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  
  __gnu_mcount_nc();
  uVar1 = UiInstance._29736_4_;
  if (399 < (uint)(UiInstance._29692_4_ - UiInstance._29728_4_)) {
    UiInstance._29728_4_ = UiInstance._29728_4_ + 400;
    uVar2 = __mulsf3(UiInstance._29740_4_,0x3f8ccccd);
    UiInstance._29732_4_ = new_bat_temp(uVar1,uVar2);
  }
  iVar3 = __aeabi_fcmpge(UiInstance._29732_4_,0x42200000);
  if (iVar3 == 0) {
    UiInstance[0x7483] = UiInstance[0x7483] & 0xfe;
  }
  else {
    UiInstance[0x7483] = UiInstance[0x7483] | 1;
  }
  iVar3 = __aeabi_fcmpge(UiInstance._29732_4_,0x42340000);
  if (iVar3 != 0) {
    ProgramEnd(1);
    UiInstance[0x747c] = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiCheckMemory @ 00018c54  (192 bytes) */

void cUiCheckMemory(void)

{
  int local_10;
  undefined1 auStack_c [4];
  
  __gnu_mcount_nc();
  cMemoryGetUsage(auStack_c,&local_10,0);
  if (local_10 < 0x1f5) {
    UiInstance[0x7483] = UiInstance[0x7483] | 8;
  }
  else {
    UiInstance[0x7483] = UiInstance[0x7483] & 0xf7;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiCheckAlive @ 00018d20  (324 bytes) */

void cUiCheckAlive(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = __gnu_mcount_nc();
  UiInstance._29688_4_ = UiInstance._29688_4_ + (uint)uVar2;
  if ((UiInstance[0x7474] & 1) != 0) {
    UiInstance[0x7474] = UiInstance[0x7474] & 0xfe;
    cUiAlive();
  }
  cVar1 = GetSleepMinutes();
  if ((cVar1 != 0) && ((uint)(cVar1 * 60000) <= (uint)UiInstance._29688_4_)) {
    UiInstance[0x747c] = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiUpdate @ 00018e78  (3676 bytes) */

void cUiUpdate(void)

{
  char cVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  
  uVar2 = __gnu_mcount_nc();
  UiInstance._29692_4_ = UiInstance._29692_4_ + (uint)uVar2;
  cUiUpdateButtons((int)(short)uVar2);
  cUiUpdateInput();
  cUiUpdateCnt();
  UiInstance._29708_4_ = UiInstance._29708_4_ + (uint)uVar2;
  if ((99 < (uint)UiInstance._29708_4_) && (UiInstance[0x7411] = 1, UiInstance[0x7475] == '\0')) {
    dLcdAutoUpdate();
  }
  if (0x31 < (uint)(UiInstance._29692_4_ - UiInstance._29756_4_)) {
    UiInstance._29756_4_ = UiInstance._29692_4_;
    if (UiInstance[0x74a0] == '\0') {
      UiInstance[0x74a0] = cComGetEvent();
    }
    cVar1 = UiInstance[0x7439] + '\x01';
    switch(UiInstance[0x7439]) {
    case '\0':
      UiInstance[0x7439] = cVar1;
      if ((UiInstance[0x7440] != '\0') && (UiInstance[0x747d] == '\0')) {
        cUiCheckTemp();
      }
      break;
    case '\x01':
      UiInstance[0x7439] = cVar1;
      cUiRunScreen();
      break;
    case '\x02':
      UiInstance[0x7439] = cVar1;
      cUiCheckAlive(400);
      if (UiInstance[0x7440] != '\0') {
        cUiCheckMemory();
      }
      break;
    case '\x03':
      UiInstance[0x7439] = cVar1;
      cUiRunScreen();
      break;
    case '\x04':
      UiInstance[0x7439] = cVar1;
      if (UiInstance[0x7440] != '\0') {
        cUiCheckVoltage();
      }
      break;
    case '\x05':
      UiInstance[0x7439] = cVar1;
      cUiRunScreen();
      break;
    case '\x06':
      UiInstance[0x7439] = cVar1;
      if (UiInstance[0x7475] == '\0') {
        cUiUpdateTopline();
        dLcdUpdate(UiInstance._17664_4_);
      }
      break;
    default:
      UiInstance[0x7439] = cVar1;
      cUiRunScreen();
      UiInstance[0x7439] = '\0';
      UiInstance[0x7440] = '\x01';
    }
    if (UiInstance[0x7483] == 0) {
      if (UiInstance[0x7482] != '\0') {
        UiInstance[0x7482] = '\0';
        cUiSetLed((int)UiInstance[0x7448]);
      }
    }
    else if (UiInstance[0x7482] == '\0') {
      UiInstance[0x7482] = '\x01';
      cUiSetLed((int)UiInstance[0x7448]);
    }
    bVar3 = UiInstance[0x7483] & 0x3f;
    bVar4 = ~UiInstance[0x7484] & bVar3;
    if (((bVar4 != 0) && (UiInstance[0x7475] == '\0')) && (UiInstance[0x7476] == '\0')) {
      memcpy(UiInstance + 0xb80,UiInstance,0xb80);
      dLcdDrawPicture(UiInstance._17664_4_,1,0x10,0x32,0x90,0x41,POP3_bits);
      if ((bVar4 & 1) == 0) {
        if ((bVar4 & 2) == 0) {
          if ((bVar4 & 4) == 0) {
            if ((bVar4 & 8) == 0) {
              if ((bVar4 & 0x10) == 0) {
                if ((bVar4 & 0x20) != 0) {
                  dLcdDrawIcon(UiInstance._17664_4_,1,0x40,0x3c,2,8);
                  dLcdDrawIcon(UiInstance._17664_4_,1,0x58,0x3c,2,0x1b);
                  UiInstance[0x7484] = UiInstance[0x7484] | 0x20;
                }
              }
              else {
                dLcdDrawIcon(UiInstance._17664_4_,1,0x40,0x3c,2,8);
                dLcdDrawIcon(UiInstance._17664_4_,1,0x58,0x3c,2,0x18);
                UiInstance[0x7484] = UiInstance[0x7484] | 0x10;
              }
            }
            else {
              dLcdDrawIcon(UiInstance._17664_4_,1,0x40,0x3c,2,8);
              dLcdDrawIcon(UiInstance._17664_4_,1,0x58,0x3c,2,0x1b);
              UiInstance[0x7484] = UiInstance[0x7484] | 8;
            }
          }
          else {
            dLcdDrawIcon(UiInstance._17664_4_,1,0x40,0x3c,2,8);
            dLcdDrawIcon(UiInstance._17664_4_,1,0x58,0x3c,2,9);
            UiInstance[0x7484] = UiInstance[0x7484] | 4;
          }
        }
        else {
          dLcdDrawIcon(UiInstance._17664_4_,1,0x28,0x3c,2,8);
          dLcdDrawIcon(UiInstance._17664_4_,1,0x48,0x3c,2,10);
          dLcdDrawIcon(UiInstance._17664_4_,1,0x68,0x3c,2,7);
          UiInstance[0x7484] = UiInstance[0x7484] | 2;
        }
      }
      else {
        dLcdDrawIcon(UiInstance._17664_4_,1,0x28,0x3c,2,8);
        dLcdDrawIcon(UiInstance._17664_4_,1,0x48,0x3c,2,10);
        dLcdDrawIcon(UiInstance._17664_4_,1,0x68,0x3c,2,7);
        UiInstance[0x7484] = UiInstance[0x7484] | 1;
      }
      dLcdDrawLine(UiInstance._17664_4_,1,0x15,0x59,0x9b,0x59);
      dLcdDrawIcon(UiInstance._17664_4_,1,0x48,0x5a,2,1);
      dLcdUpdate(UiInstance._17664_4_);
      cUiButtonFlush();
      UiInstance[0x7476] = '\x01';
    }
    bVar4 = ~UiInstance[0x7485] & UiInstance[0x7484];
    if ((bVar4 != 0) && (cVar1 = cUiGetShortPress(2), cVar1 != '\0')) {
      UiInstance[0x7476] = '\0';
      memcpy(UiInstance,UiInstance + 0xb80,0xb80);
      dLcdUpdate(UiInstance._17664_4_);
      if ((bVar4 & 1) == 0) {
        if ((bVar4 & 2) == 0) {
          if ((bVar4 & 4) == 0) {
            if ((bVar4 & 8) == 0) {
              if ((bVar4 & 0x10) == 0) {
                if ((bVar4 & 0x20) != 0) {
                  UiInstance[0x7485] = UiInstance[0x7485] | 0x20;
                  UiInstance[0x7483] = UiInstance[0x7483] & 0xdf;
                }
              }
              else {
                UiInstance[0x7485] = UiInstance[0x7485] | 0x10;
                UiInstance[0x7483] = UiInstance[0x7483] & 0xef;
              }
            }
            else {
              UiInstance[0x7485] = UiInstance[0x7485] | 8;
            }
          }
          else {
            UiInstance[0x7485] = UiInstance[0x7485] | 4;
          }
        }
        else {
          UiInstance[0x7485] = UiInstance[0x7485] | 2;
        }
      }
      else {
        UiInstance[0x7485] = UiInstance[0x7485] | 1;
      }
    }
    bVar3 = UiInstance[0x7485] & UiInstance[0x7484] & ~bVar3 & 0x3f;
    UiInstance[0x7484] = UiInstance[0x7484] & ~bVar3;
    UiInstance[0x7485] = UiInstance[0x7485] & ~bVar3;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiNotification @ 00019d1c  (4204 bytes) */

bool cUiNotification(void)

{
  undefined2 uVar1;
  char cVar2;
  short sVar3;
  size_t sVar4;
  undefined2 extraout_r1;
  short extraout_r2;
  char extraout_r3;
  char in_stack_00000000;
  char in_stack_00000004;
  char *in_stack_00000008;
  char *in_stack_0000000c;
  short local_22;
  short local_20;
  short local_1e;
  short local_1c;
  char local_19;
  short local_18;
  short local_16;
  short local_12;
  
  cVar2 = __gnu_mcount_nc();
  if (*in_stack_0000000c == '\0') {
    *in_stack_0000000c = '\x01';
    UiInstance._22860_2_ = 0x90;
    UiInstance._22862_2_ = 0x41;
    UiInstance._23142_2_ = extraout_r2 + 10;
    UiInstance._22856_2_ = extraout_r1;
    UiInstance._22858_2_ = extraout_r2;
    UiInstance._23136_2_ = dLcdGetIconWidth(2);
    UiInstance._23138_2_ = dLcdGetIconHeight(2);
    UiInstance._23144_2_ = UiInstance._23136_2_;
    UiInstance._23152_2_ =
         (UiInstance._22856_2_ + (short)UiInstance._22860_2_ / 2) -
         (short)(((short)UiInstance._23136_2_ + 8) / 2);
    UiInstance._23152_2_ = cUiAlignX((int)(short)UiInstance._23152_2_);
    UiInstance._23154_2_ = UiInstance._22858_2_ + 0x28;
    UiInstance._23146_2_ = UiInstance._22856_2_ + 5;
    UiInstance._23148_2_ = UiInstance._22858_2_ + 0x27;
    UiInstance._23150_2_ = UiInstance._22856_2_ + 0x8b;
    UiInstance[0x5951] = 0;
    UiInstance[0x5950] = -1 < extraout_r3;
    if (-1 < in_stack_00000000) {
      UiInstance._22864_2_ = UiInstance._22864_2_ + 1;
    }
    if (-1 < in_stack_00000004) {
      UiInstance._22864_2_ = UiInstance._22864_2_ + 1;
    }
    UiInstance._22878_2_ = 0;
    if (*in_stack_00000008 == '\0') {
      UiInstance._23140_2_ =
           ((UiInstance._22856_2_ + (short)UiInstance._22860_2_ / 2) -
           (short)(((short)UiInstance._23136_2_ + 8) / 2)) -
           ((ushort)UiInstance._22864_2_ / 2) * UiInstance._23136_2_;
      UiInstance._23140_2_ = cUiAlignX((int)(short)UiInstance._23140_2_);
      UiInstance._22872_2_ = UiInstance._22858_2_ + 8;
    }
    else {
      UiInstance._23140_2_ = UiInstance._22856_2_ + 8;
      UiInstance._23140_2_ = cUiAlignX((int)(short)UiInstance._23140_2_);
      sVar3 = ((UiInstance._22856_2_ - UiInstance._23140_2_) * 2 + UiInstance._22860_2_) -
              UiInstance._22864_2_ * UiInstance._23144_2_;
      sVar4 = strlen(in_stack_00000008);
      UiInstance._22866_2_ = SUB42(sVar4,0);
      UiInstance[0x5a74] = '\x01';
      UiInstance._22868_2_ = dLcdGetFontWidth(1);
      local_20 = 0;
      if (sVar3 < (short)(UiInstance._22868_2_ * UiInstance._22866_2_)) {
        UiInstance[0x5a74] = '\x03';
        UiInstance._22868_2_ = dLcdGetFontWidth(3);
        sVar3 = sVar3 - UiInstance._22868_2_;
        local_1e = 0;
        for (; (in_stack_00000008[local_1e] != '\0' && (local_20 < 8)); local_20 = local_20 + 1) {
          local_1c = 0;
          for (local_22 = 0;
              ((in_stack_00000008[local_1e] != '\0' && (local_1c < 0x20)) &&
              ((int)local_22 < (int)sVar3 - (int)(short)UiInstance._22868_2_));
              local_22 = UiInstance._22868_2_ + local_22) {
            local_19 = in_stack_00000008[local_1e];
            if (local_19 == '_') {
              local_19 = ' ';
            }
            UiInstance[local_20 * 0x20 + (int)local_1c + 0x5960] = local_19;
            local_1e = local_1e + 1;
            local_1c = local_1c + 1;
          }
          for (; ((8 < local_1c && (in_stack_00000008[local_1e] != ' ')) &&
                 ((in_stack_00000008[local_1e] != '_' && (in_stack_00000008[local_1e] != '\0'))));
              local_1e = local_1e + -1) {
            local_1c = local_1c + -1;
          }
          if (in_stack_00000008[local_1e] != '\0') {
            local_1e = local_1e + 1;
          }
          UiInstance[local_20 * 0x20 + (int)local_1c + 0x5960] = 0;
        }
        UiInstance._22878_2_ = local_20;
        UiInstance._22870_2_ =
             UiInstance._23140_2_ + UiInstance._22864_2_ * UiInstance._23144_2_ +
             UiInstance._22868_2_;
        sVar3 = dLcdGetFontHeight((int)UiInstance[0x5a74]);
        UiInstance._22874_2_ = sVar3 + 1;
        sVar3 = (UiInstance._23148_2_ - UiInstance._22858_2_) + -5;
        for (; local_12 = UiInstance._22878_2_ * UiInstance._22874_2_, sVar3 < local_12;
            UiInstance._22878_2_ = UiInstance._22878_2_ + -1) {
        }
        UiInstance._22872_2_ = UiInstance._22858_2_ + (short)(((int)sVar3 - (int)local_12) / 2) + 5;
      }
      else {
        if (0x1f < (int)sVar3 - (int)(short)(UiInstance._22868_2_ * UiInstance._22866_2_)) {
          UiInstance._23140_2_ = UiInstance._23140_2_ + 0x20;
        }
        snprintf(UiInstance + 0x5960,0x20,"%s",in_stack_00000008);
        UiInstance._22878_2_ = UiInstance._22878_2_ + 1;
        UiInstance._22870_2_ = UiInstance._23140_2_ + UiInstance._22864_2_ * UiInstance._23144_2_;
        UiInstance._22872_2_ = UiInstance._22858_2_ + 0x12;
        sVar3 = dLcdGetFontHeight((int)UiInstance[0x5a74]);
        UiInstance._22874_2_ = sVar3 + 1;
      }
    }
    UiInstance[0x5a75] = '\x01';
  }
  if (UiInstance[0x5a75] != '\0') {
    UiInstance[0x5a75] = '\0';
    dLcdDrawPicture(UiInstance._17664_4_,(int)cVar2,(int)(short)UiInstance._22856_2_,
                    (int)(short)UiInstance._22858_2_,0x90,0x41,POP3_bits);
    uVar1 = UiInstance._23140_2_;
    local_18 = UiInstance._23140_2_;
    if (-1 < extraout_r3) {
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar2,(int)(short)UiInstance._23140_2_,
                   (int)(short)UiInstance._23142_2_,2,(int)extraout_r3);
      local_18 = UiInstance._23144_2_ + uVar1;
    }
    if (-1 < in_stack_00000000) {
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar2,(int)local_18,(int)(short)UiInstance._23142_2_,2,
                   (int)in_stack_00000000);
      local_18 = UiInstance._23144_2_ + local_18;
    }
    if (-1 < in_stack_00000004) {
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar2,(int)local_18,(int)(short)UiInstance._23142_2_,2,
                   (int)in_stack_00000004);
    }
    local_16 = UiInstance._22872_2_;
    for (local_20 = 0; local_20 < (short)UiInstance._22878_2_; local_20 = local_20 + 1) {
      dLcdDrawText(UiInstance._17664_4_,(int)cVar2,(int)(short)UiInstance._22870_2_,(int)local_16,
                   (int)UiInstance[0x5a74],local_20 * 0x20 + 0x41238);
      local_16 = UiInstance._22874_2_ + local_16;
    }
    dLcdDrawLine(UiInstance._17664_4_,(int)cVar2,(int)(short)UiInstance._23146_2_,
                 (int)(short)UiInstance._23148_2_,(int)(short)UiInstance._23150_2_,
                 (int)(short)UiInstance._23148_2_);
    dLcdDrawIcon(UiInstance._17664_4_,(int)cVar2,(int)(short)UiInstance._23152_2_,
                 (int)(short)UiInstance._23154_2_,2,1);
    cUiUpdateLcd();
    UiInstance[0x7475] = 0;
  }
  cVar2 = cUiGetShortPress(2);
  if (cVar2 != '\0') {
    cUiButtonFlush();
    *in_stack_0000000c = '\0';
  }
  return cVar2 == '\0';
}



/* ---------------------------------------------------------------- */
/* cUiQuestion @ 0001adb4  (2524 bytes) */

bool cUiQuestion(void)

{
  char cVar1;
  char cVar2;
  short sVar3;
  undefined2 extraout_r1;
  undefined2 extraout_r2;
  char extraout_r3;
  char in_stack_00000000;
  char *in_stack_00000008;
  char *in_stack_0000000c;
  bool local_1c;
  
  cVar1 = __gnu_mcount_nc();
  sVar3 = cUiGetHorz();
  if (sVar3 != 0) {
    UiInstance[0x5a97] = '\x01';
    *in_stack_0000000c = *in_stack_0000000c + (char)sVar3;
    if ('\x01' < *in_stack_0000000c) {
      *in_stack_0000000c = '\x01';
      UiInstance[0x5a97] = '\0';
    }
    if (*in_stack_0000000c < '\0') {
      *in_stack_0000000c = '\0';
      UiInstance[0x5a97] = '\0';
    }
  }
  if (*in_stack_00000008 == '\0') {
    *in_stack_00000008 = '\x01';
    UiInstance._23158_2_ = extraout_r1;
    UiInstance._23160_2_ = extraout_r2;
    UiInstance._23168_2_ = dLcdGetIconWidth(2);
    UiInstance._23170_2_ = dLcdGetIconHeight(2);
    UiInstance[0x5a7f] = 0;
    UiInstance[0x5a7e] = -1 < extraout_r3;
    if (-1 < in_stack_00000000) {
      UiInstance._23166_2_ = UiInstance._23166_2_ + 1;
    }
    UiInstance[0x5a96] = *in_stack_0000000c;
    UiInstance[0x5a97] = '\x01';
  }
  if (UiInstance[0x5a97] != '\0') {
    UiInstance[0x5a97] = '\0';
    dLcdDrawPicture(UiInstance._17664_4_,(int)cVar1,(int)(short)UiInstance._23158_2_,
                    (int)(short)UiInstance._23160_2_,0x90,0x41,POP3_bits);
    UiInstance._23162_2_ = 0x90;
    UiInstance._23164_2_ = 0x41;
    sVar3 = UiInstance._23168_2_;
    if ((short)UiInstance._23166_2_ < 2) {
      sVar3 = (short)UiInstance._23168_2_ / 2;
    }
    UiInstance._23172_2_ = (UiInstance._23158_2_ + 0x48) - sVar3;
    UiInstance._23172_2_ = cUiAlignX((int)(short)UiInstance._23172_2_);
    UiInstance._23176_2_ = UiInstance._23168_2_;
    UiInstance._23174_2_ = UiInstance._23160_2_ + 10;
    UiInstance._23184_2_ =
         (UiInstance._23158_2_ + (short)UiInstance._23162_2_ / 2 + -8) - UiInstance._23168_2_;
    UiInstance._23184_2_ = cUiAlignX((int)(short)UiInstance._23184_2_);
    UiInstance._23188_2_ = UiInstance._23168_2_ + 0x10;
    UiInstance._23186_2_ = UiInstance._23160_2_ + 0x28;
    UiInstance._23178_2_ = UiInstance._23158_2_ + 5;
    UiInstance._23180_2_ = UiInstance._23160_2_ + 0x27;
    UiInstance._23182_2_ = UiInstance._23158_2_ + 0x8b;
    if (UiInstance._23166_2_ == 1) {
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,(int)(short)UiInstance._23172_2_,
                   (int)(short)UiInstance._23174_2_,2,(int)extraout_r3);
    }
    else if (UiInstance._23166_2_ == 2) {
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,(int)(short)UiInstance._23172_2_,
                   (int)(short)UiInstance._23174_2_,2,(int)extraout_r3);
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,
                   (int)(((uint)(ushort)UiInstance._23172_2_ + (uint)(ushort)UiInstance._23176_2_) *
                        0x10000) >> 0x10,(int)(short)UiInstance._23174_2_,2,(int)in_stack_00000000);
    }
    if (*in_stack_0000000c == '\0') {
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,(int)(short)UiInstance._23184_2_,
                   (int)(short)UiInstance._23186_2_,2,3);
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,
                   (int)(((uint)(ushort)UiInstance._23184_2_ + (uint)(ushort)UiInstance._23188_2_) *
                        0x10000) >> 0x10,(int)(short)UiInstance._23186_2_,2,0);
    }
    else {
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,(int)(short)UiInstance._23184_2_,
                   (int)(short)UiInstance._23186_2_,2,2);
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,
                   (int)(((uint)(ushort)UiInstance._23184_2_ + (uint)(ushort)UiInstance._23188_2_) *
                        0x10000) >> 0x10,(int)(short)UiInstance._23186_2_,2,1);
    }
    dLcdDrawLine(UiInstance._17664_4_,(int)cVar1,(int)(short)UiInstance._23178_2_,
                 (int)(short)UiInstance._23180_2_,(int)(short)UiInstance._23182_2_,
                 (int)(short)UiInstance._23180_2_);
    cUiUpdateLcd();
    UiInstance[0x7475] = 0;
  }
  cVar1 = cUiGetShortPress(2);
  if (cVar1 != '\0') {
    cUiButtonFlush();
    *in_stack_00000008 = '\0';
  }
  cVar2 = cUiGetShortPress(6);
  if (cVar2 != '\0') {
    cUiButtonFlush();
    *in_stack_00000008 = '\0';
    *in_stack_0000000c = -1;
  }
  local_1c = cVar2 == '\0' && cVar1 == '\0';
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cUiIconQuestion @ 0001b7a4  (2280 bytes) */

undefined4 cUiIconQuestion(void)

{
  char cVar1;
  short sVar2;
  undefined2 extraout_r1;
  undefined2 extraout_r2;
  char *extraout_r3;
  uint uVar3;
  bool bVar4;
  uint *in_stack_00000000;
  undefined4 local_28;
  uint local_20;
  uint local_1c;
  ushort local_14;
  char local_11;
  
  cVar1 = __gnu_mcount_nc();
  local_28 = 1;
  if (*extraout_r3 == '\0') {
    *extraout_r3 = '\x01';
    UiInstance._23196_2_ = 0x90;
    UiInstance._23198_2_ = 0x30;
    UiInstance._23192_2_ = extraout_r1;
    UiInstance._23194_2_ = extraout_r2;
    UiInstance._23210_2_ = dLcdGetIconWidth(2);
    UiInstance._23212_2_ = dLcdGetIconHeight(2);
    UiInstance._23200_2_ = 2;
    UiInstance._23204_4_ = *in_stack_00000000;
    UiInstance._23208_2_ = 0;
    UiInstance._23220_2_ = 0;
    for (local_1c = UiInstance._23204_4_; local_1c != 0; local_1c = (int)local_1c >> 1) {
      if ((local_1c & 1) != 0) {
        UiInstance._23208_2_ = UiInstance._23208_2_ + 1;
      }
    }
    if (UiInstance._23208_2_ != 0) {
      UiInstance._23216_2_ =
           UiInstance._23194_2_ +
           (short)(((int)(short)UiInstance._23198_2_ - (int)(short)UiInstance._23212_2_) / 2);
      sVar2 = __aeabi_idiv((int)(short)UiInstance._23196_2_ -
                           (int)(short)UiInstance._23210_2_ * (int)(short)UiInstance._23208_2_,
                           (int)(short)UiInstance._23208_2_);
      UiInstance._23218_2_ = sVar2 + UiInstance._23210_2_ & 0xfff8;
      UiInstance._23214_2_ =
           UiInstance._23192_2_ +
           (short)(((int)(short)UiInstance._23196_2_ -
                   (int)(short)(UiInstance._23218_2_ * UiInstance._23208_2_ +
                               (UiInstance._23210_2_ - UiInstance._23218_2_))) / 2) + 7U & 0xfff8;
      UiInstance._23222_2_ = UiInstance._23214_2_ - 1;
      UiInstance._23224_2_ = UiInstance._23216_2_ + -1;
      UiInstance._23226_2_ = UiInstance._23210_2_ + 2;
      UiInstance._23228_2_ = UiInstance._23212_2_ + 2;
      UiInstance._23230_2_ = UiInstance._23218_2_;
    }
    UiInstance[0x5ac0] = '\x01';
  }
  if (UiInstance._23208_2_ != 0) {
    sVar2 = cUiGetHorz();
    if (sVar2 != 0) {
      UiInstance._23220_2_ = UiInstance._23220_2_ + sVar2;
      bVar4 = (short)UiInstance._23220_2_ < 0;
      if (bVar4) {
        UiInstance._23220_2_ = 0;
      }
      UiInstance[0x5ac0] = !bVar4;
      if ((short)UiInstance._23208_2_ <= (short)UiInstance._23220_2_) {
        UiInstance._23220_2_ = UiInstance._23208_2_ + -1;
        UiInstance[0x5ac0] = '\0';
      }
    }
  }
  if (UiInstance[0x5ac0] != '\0') {
    UiInstance[0x5ac0] = '\0';
    dLcdDrawPicture(UiInstance._17664_4_,(int)cVar1,(int)(short)UiInstance._23192_2_,
                    (int)(short)UiInstance._23194_2_,0x90,0x30,POP2_bits);
    UiInstance._23196_2_ = 0x90;
    UiInstance._23198_2_ = 0x30;
    local_11 = '\0';
    local_1c = UiInstance._23204_4_;
    for (local_14 = 0; (short)local_14 < (short)UiInstance._23208_2_; local_14 = local_14 + 1) {
      while (uVar3 = local_1c & 1, local_1c = (int)local_1c >> 1, uVar3 == 0) {
        local_11 = local_11 + '\x01';
      }
      dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,
                   (int)(((uint)(ushort)UiInstance._23214_2_ +
                         ((uint)(ushort)UiInstance._23218_2_ * (uint)local_14 & 0xffff)) * 0x10000)
                   >> 0x10,(int)(short)UiInstance._23216_2_,2,(int)local_11);
      local_11 = local_11 + '\x01';
    }
    dLcdInverseRect(UiInstance._17664_4_,
                    (int)(((uint)(ushort)UiInstance._23222_2_ +
                          ((uint)(ushort)UiInstance._23230_2_ * (uint)(ushort)UiInstance._23220_2_ &
                          0xffff)) * 0x10000) >> 0x10,(int)(short)UiInstance._23224_2_,
                    (int)(short)UiInstance._23226_2_,(int)(short)UiInstance._23228_2_);
    cUiUpdateLcd();
    UiInstance[0x7475] = 0;
  }
  cVar1 = cUiGetShortPress(2);
  if (cVar1 != '\0') {
    if (UiInstance._23208_2_ == 0) {
      *in_stack_00000000 = 0;
    }
    else {
      local_20 = 1;
      local_14 = UiInstance._23220_2_ + 1;
      do {
        if ((UiInstance._23204_4_ & local_20) != 0) {
          local_14 = local_14 + -1;
        }
        local_20 = local_20 << 1;
      } while ((local_14 != 0) && (local_20 != 0));
      *in_stack_00000000 = (int)local_20 >> 1;
    }
    cUiButtonFlush();
    local_28 = 0;
    *extraout_r3 = '\0';
  }
  cVar1 = cUiGetShortPress(6);
  if (cVar1 != '\0') {
    *in_stack_00000000 = 0;
    cUiButtonFlush();
    local_28 = 0;
    *extraout_r3 = '\0';
  }
  return local_28;
}



/* ---------------------------------------------------------------- */
/* cUiKeyboard @ 0001c0a4  (4472 bytes) */

int cUiKeyboard(void)

{
  char cVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  size_t sVar5;
  int iVar6;
  ushort extraout_r1;
  undefined2 extraout_r2;
  char extraout_r3;
  char in_stack_00000000;
  char *in_stack_00000004;
  char *in_stack_00000008;
  char *in_stack_0000000c;
  char acStackY_698b9 [432085];
  char acStack_b9 [144];
  char local_29;
  short *local_28;
  short local_22;
  short local_20;
  short local_1e;
  ushort local_1c;
  ushort local_1a;
  short local_18;
  short local_16;
  short local_14;
  char local_11;
  
  cVar1 = __gnu_mcount_nc();
  local_29 = '\0';
  memcpy(acStack_b9,C_117_8931,0x90);
  local_28 = (short *)(UiInstance + 0x5d02);
  if (*in_stack_00000008 != '\0') {
    UiInstance[0x5d27] = *in_stack_00000008;
    *in_stack_00000008 = '\0';
    UiInstance._23810_2_ = extraout_r1;
    UiInstance._23812_2_ = extraout_r2;
    if ((extraout_r3 < '\0') || ('\"' < extraout_r3)) {
      sVar3 = cUiAlignX((int)((extraout_r1 + 9) * 0x10000) >> 0x10);
      local_28[4] = sVar3;
    }
    else {
      sVar3 = cUiAlignX((int)((extraout_r1 + 7) * 0x10000) >> 0x10);
      local_28[2] = sVar3;
      local_28[3] = local_28[1] + 4;
      sVar3 = local_28[2];
      sVar4 = dLcdGetIconWidth(0);
      local_28[4] = sVar3 + sVar4;
    }
    local_28[5] = local_28[1] + 7;
    local_28[6] = *local_28 + 8;
    local_28[7] = local_28[1] + 0x16;
    local_28[8] = *local_28 + 0xd;
    local_28[9] = local_28[1] + 0x28;
    local_28[10] = 0xb;
    local_28[0xb] = 0xe;
    local_28[0xd] = 0xd;
    local_28[0xc] = 9;
    *(undefined1 *)(local_28 + 0x12) = 0;
    local_28[0xe] = 10;
    local_28[0xf] = 1;
    *(undefined1 *)(local_28 + 0x13) = 1;
  }
  sVar5 = strlen(acStack_b9 + (char)local_28[0x12] * 0x30 + local_28[0xf] * 0xc);
  local_22 = (short)sVar5 + -1;
  local_20 = 3;
  local_1e = cUiGetHorz();
  local_28[0xe] = local_28[0xe] + local_1e;
  if (local_28[0xe] < 0) {
    local_28[0xe] = 0;
  }
  if (local_22 < local_28[0xe]) {
    local_28[0xe] = local_22;
  }
  local_1e = cUiGetVert();
  local_28[0xf] = local_28[0xf] + local_1e;
  if (local_28[0xf] < 0) {
    local_28[0xf] = 0;
  }
  if (local_20 < local_28[0xf]) {
    local_28[0xf] = local_20;
  }
  local_11 = acStack_b9[(int)local_28[0xe] + local_28[0xf] * 0xc + (char)local_28[0x12] * 0x30];
  cVar2 = cUiGetShortPress(6);
  if (cVar2 != '\0') {
    local_29 = '\r';
    *in_stack_0000000c = '\0';
  }
  cVar2 = cUiGetShortPress(2);
  if (cVar2 == '\0') goto LAB_0001c7e0;
  local_29 = local_11;
  switch(local_11) {
  case '\x01':
    *(undefined1 *)(local_28 + 0x12) = 2;
    goto LAB_0001c764;
  case '\x02':
    *(undefined1 *)(local_28 + 0x12) = 0;
    goto LAB_0001c764;
  case '\x03':
    *(undefined1 *)(local_28 + 0x12) = 1;
    goto LAB_0001c764;
  case '\x04':
    *(undefined1 *)(local_28 + 0x12) = 0;
    goto LAB_0001c764;
  case '\x05':
    break;
  case '\x06':
    break;
  case '\a':
    break;
  case '\b':
    sVar5 = strlen(in_stack_0000000c);
    sVar3 = (short)sVar5;
    local_14 = sVar3;
    if (sVar3 != 0) {
      local_14 = sVar3 + -1;
      in_stack_0000000c[(short)(sVar3 + -1)] = '\0';
    }
    goto LAB_0001c764;
  case '\t':
    break;
  case '\n':
    break;
  case '\v':
    break;
  case '\f':
    break;
  case '\r':
    goto LAB_0001c764;
  }
  iVar6 = ValidateChar(&local_29,(int)*(char *)((int)local_28 + 0x25));
  if (iVar6 == 0) {
    sVar5 = strlen(in_stack_0000000c);
    sVar3 = (short)sVar5;
    in_stack_0000000c[sVar3] = local_29;
    local_14 = sVar3 + 1;
    if ((short)in_stack_00000000 <= (short)(sVar3 + 1)) {
      local_14 = sVar3;
    }
    in_stack_0000000c[local_14] = '\0';
  }
LAB_0001c764:
  local_11 = acStack_b9[(int)local_28[0xe] + local_28[0xf] * 0xc + (char)local_28[0x12] * 0x30];
  *(undefined1 *)(local_28 + 0x13) = 1;
LAB_0001c7e0:
  if ((local_28[0x10] != local_28[0xe]) || (local_28[0x11] != local_28[0xf])) {
    local_28[0x10] = local_28[0xe];
    local_28[0x11] = local_28[0xf];
    *(undefined1 *)(local_28 + 0x13) = 1;
  }
  if ((char)local_28[0x13] == '\0') goto LAB_0001d224;
  *(undefined1 *)(local_28 + 0x13) = 0;
  cVar2 = (char)local_28[0x12];
  if (cVar2 == '\x01') {
    dLcdDrawPicture(UiInstance._17664_4_,(int)cVar1,(int)*local_28,(int)local_28[1],0x90,99,
                    keyboards_bits);
  }
  else if (cVar2 == '\x02') {
    dLcdDrawPicture(UiInstance._17664_4_,(int)cVar1,(int)*local_28,(int)local_28[1],0x90,99,
                    keyboardn_bits);
  }
  else if (cVar2 == '\0') {
    dLcdDrawPicture(UiInstance._17664_4_,(int)cVar1,(int)*local_28,(int)local_28[1],0x90,99,
                    keyboardc_bits);
  }
  if ((-1 < extraout_r3) && (extraout_r3 < '#')) {
    dLcdDrawIcon(UiInstance._17664_4_,(int)cVar1,(int)local_28[2],(int)local_28[3],0,
                 (int)extraout_r3);
  }
  if (*in_stack_00000004 != '\0') {
    dLcdDrawText(UiInstance._17664_4_,(int)cVar1,(int)local_28[4],(int)local_28[5],1,
                 in_stack_00000004);
  }
  local_16 = 0;
  sVar5 = strlen(in_stack_0000000c);
  local_18 = (short)sVar5;
  if (0xf < local_18) {
    local_16 = local_18 + -0xf;
  }
  dLcdDrawText(UiInstance._17664_4_,(int)cVar1,(int)local_28[6],(int)local_28[7],0,
               in_stack_0000000c + local_16);
  dLcdDrawChar(UiInstance._17664_4_,(int)cVar1,
               (int)(((uint)(ushort)local_28[6] + ((int)local_18 - (int)local_16 & 0x1fffU) * 8) *
                    0x10000) >> 0x10,(int)local_28[7],0,0x5f);
  local_1c = local_28[8] + local_28[0xe] * local_28[10];
  local_1a = local_28[9] + local_28[0xf] * local_28[0xb];
  switch(local_11) {
  case '\x01':
    goto LAB_0001cd10;
  case '\x02':
    goto LAB_0001cd10;
  case '\x03':
LAB_0001cd10:
    dLcdInverseRect(UiInstance._17664_4_,(int)((local_1c - 8) * 0x10000) >> 0x10,
                    (int)(short)local_1a,(int)(((ushort)local_28[0xc] + 8) * 0x10000) >> 0x10,
                    (int)local_28[0xd]);
    goto LAB_0001d208;
  case '\x04':
    dLcdInverseRect(UiInstance._17664_4_,(int)((local_1c - 8) * 0x10000) >> 0x10,
                    (int)(((uint)(ushort)local_28[9] + (uint)(ushort)local_28[0xb]) * 0x10000) >>
                    0x10,(int)(((ushort)local_28[0xc] + 8) * 0x10000) >> 0x10,
                    (int)((((int)local_28[0xd] & 0x7fffU) * 2 + 1) * 0x10000) >> 0x10);
    goto LAB_0001d208;
  case '\x05':
    break;
  case '\x06':
    break;
  case '\a':
    break;
  case '\b':
    dLcdInverseRect(UiInstance._17664_4_,(int)((local_1c + 2) * 0x10000) >> 0x10,
                    (int)(short)local_1a,(int)(((ushort)local_28[0xc] + 5) * 0x10000) >> 0x10,
                    (int)local_28[0xd]);
    goto LAB_0001d208;
  case '\t':
    break;
  case '\n':
    break;
  case '\v':
    break;
  case '\f':
    break;
  case '\r':
    local_1c = local_28[8] + 0x70;
    local_1a = local_28[9] + local_28[0xb];
    dLcdInverseRect(UiInstance._17664_4_,(int)(short)local_1c,(int)(short)local_1a,
                    (int)(((ushort)local_28[0xc] + 5) * 0x10000) >> 0x10,
                    (int)(((ushort)local_28[0xb] + 1) * 0x10000) >> 0x10);
    local_1c = local_28[8] + 0x67;
    local_1a = local_28[9] + local_28[0xb] * 2 + 1;
    dLcdInverseRect(UiInstance._17664_4_,(int)(short)local_1c,(int)(short)local_1a,
                    (int)(((ushort)local_28[0xc] + 0xe) * 0x10000) >> 0x10,
                    (local_28[0xb] + -2) * 0x20000 >> 0x10);
    goto LAB_0001d208;
  case '\x0e':
    break;
  case '\x0f':
    break;
  case '\x10':
    break;
  case '\x11':
    break;
  case '\x12':
    break;
  case '\x13':
    break;
  case '\x14':
    break;
  case '\x15':
    break;
  case '\x16':
    break;
  case '\x17':
    break;
  case '\x18':
    break;
  case '\x19':
    break;
  case '\x1a':
    break;
  case '\x1b':
    break;
  case '\x1c':
    break;
  case '\x1d':
    break;
  case '\x1e':
    break;
  case '\x1f':
    break;
  case ' ':
    dLcdInverseRect(UiInstance._17664_4_,(int)(((ushort)local_28[8] + 0xb) * 0x10000) >> 0x10,
                    (int)((local_1a + 1) * 0x10000) >> 0x10,
                    (int)(((ushort)local_28[0xc] + 0x44) * 0x10000) >> 0x10,
                    (int)(((ushort)local_28[0xd] - 3) * 0x10000) >> 0x10);
    goto LAB_0001d208;
  }
  dLcdInverseRect(UiInstance._17664_4_,(int)((local_1c + 1) * 0x10000) >> 0x10,(int)(short)local_1a,
                  (int)local_28[0xc],(int)local_28[0xd]);
LAB_0001d208:
  cUiUpdateLcd();
  UiInstance[0x7475] = 0;
LAB_0001d224:
  return (int)local_29;
}



/* ---------------------------------------------------------------- */
/* cUiDrawBar @ 0001d23c  (2684 bytes) */

void cUiDrawBar(void)

{
  short sVar1;
  char cVar2;
  ushort extraout_r1;
  short extraout_r2;
  short extraout_r3;
  short in_stack_00000000;
  short in_stack_00000004;
  short in_stack_00000008;
  short in_stack_0000000c;
  short local_e;
  short local_a;
  
  cVar2 = __gnu_mcount_nc();
  local_a = 7;
  sVar1 = in_stack_00000008 - in_stack_00000004;
  if (extraout_r3 == 5) {
    local_a = 7;
  }
  else if (extraout_r3 == 6) {
    local_a = 9;
  }
  else if (0 < sVar1) {
    local_a = __aeabi_idiv((int)in_stack_00000000,(int)sVar1);
  }
  if (in_stack_0000000c < in_stack_00000004) {
    in_stack_0000000c = in_stack_00000004;
  }
  if (in_stack_00000008 < in_stack_0000000c) {
    in_stack_0000000c = in_stack_00000008;
  }
  dLcdRect(UiInstance._17664_4_,(int)cVar2,(int)(short)extraout_r1,(int)extraout_r2,(int)extraout_r3
           ,(int)in_stack_00000000);
  local_e = extraout_r2;
  if ((1 < sVar1) && (0 < in_stack_0000000c)) {
    local_e = __aeabi_idiv((in_stack_0000000c + -1) * ((int)in_stack_00000000 - (int)local_a),
                           sVar1 + -1);
    local_e = local_e + extraout_r2;
  }
  if (extraout_r3 == 5) {
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 1) * 0x10000) >> 0x10,
                  (int)local_e);
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 2) * 0x10000) >> 0x10,
                  (int)local_e);
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)local_e);
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 1) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 1));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 1));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 2) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 2));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 1) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 3));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 3));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 2) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 4));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 1) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 5));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 5));
    local_e = local_e + 6;
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 1) * 0x10000) >> 0x10,
                  (int)local_e);
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 2) * 0x10000) >> 0x10,
                  (int)local_e);
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)local_e);
  }
  else if (extraout_r3 == 6) {
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 2) * 0x10000) >> 0x10,
                  (int)local_e);
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)local_e);
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 1) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 1));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 4) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 1));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 2) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 3));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 3));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 2) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 5));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 5));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 1) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 7));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 4) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 7));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 2) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 8));
    dLcdDrawPixel(UiInstance._17664_4_,(int)cVar2,(int)((extraout_r1 + 3) * 0x10000) >> 0x10,
                  (int)(short)(local_e + 8));
  }
  else {
    dLcdFillRect(UiInstance._17664_4_,(int)cVar2,(int)(short)extraout_r1,(int)local_e,
                 (int)extraout_r3,(int)local_a);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiBrowser @ 0001dcc0  (15108 bytes) */

int cUiBrowser(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  short sVar5;
  int iVar6;
  char *pcVar7;
  size_t sVar8;
  ushort extraout_r1;
  ushort extraout_r2;
  ushort extraout_r3;
  ushort in_stack_00000000;
  char in_stack_00000004;
  byte *in_stack_00000008;
  char *in_stack_0000000c;
  short local_42;
  undefined1 auStack_40 [4];
  undefined1 auStack_3c [5];
  char local_37;
  char local_36;
  char local_35;
  undefined4 local_34;
  int local_30;
  ushort *local_2c;
  ushort local_26;
  ushort local_24;
  ushort local_22;
  ushort local_20;
  ushort local_1e;
  ushort local_1c;
  char local_19;
  char local_18;
  char local_17;
  short local_16;
  int local_14;
  
  bVar2 = __gnu_mcount_nc();
  local_30 = 1;
  DAT_000467d5 = DAT_000467d5 | 2;
  local_26 = CurrentProgramId();
  local_24 = CallingObjectId();
  local_2c = (ushort *)(UiInstance + 0x5ac4);
  local_17 = '\x01';
  if ((bVar2 & 0x20) == 0) {
    if ((bVar2 & 0x10) == 0) {
      local_16 = 0;
    }
    else {
      local_16 = 1;
    }
  }
  else {
    local_16 = -1;
  }
  bVar2 = bVar2 & 0xf;
  CheckUsbstick(&local_37,auStack_3c,auStack_40,0);
  if (local_37 != '\0') {
    UiInstance[0x7486] = '\x01';
  }
  CheckSdcard(&local_37,auStack_3c,auStack_40,0);
  if (local_37 != '\0') {
    UiInstance[0x7486] = '\x01';
  }
  iVar6 = ProgramStatusChange(1);
  if ((iVar6 == 0x40) && (bVar2 != 3)) {
    local_30 = 0;
    *in_stack_00000008 = 0;
  }
  if (*in_stack_00000008 == 0xfe) {
    UiInstance[0x7486] = '\x01';
  }
  if (*in_stack_00000008 == 0xff) {
    if (local_2c[0x1b] != 0) {
      cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1b);
    }
    if (local_2c[0x1a] != 0) {
      cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1a);
    }
    local_2c[0x1c] = 0;
    local_2c[0x1d] = 0;
    *in_stack_00000008 = 0;
  }
  if ((local_2c[0x1c] == 0) && (local_2c[0x1d] == 0)) {
    *local_2c = extraout_r1;
    local_2c[1] = extraout_r2;
    local_2c[2] = extraout_r3;
    local_2c[3] = in_stack_00000000;
    local_2c[6] = 5;
    uVar4 = dLcdGetIconHeight(0);
    local_2c[9] = uVar4;
    local_2c[7] = local_2c[9] + local_2c[6];
    uVar4 = __aeabi_idiv((int)(short)local_2c[3],(int)(short)local_2c[7]);
    local_2c[0x19] = uVar4;
    uVar4 = dLcdGetFontWidth(0);
    local_2c[4] = uVar4;
    uVar4 = dLcdGetFontHeight(0);
    local_2c[5] = uVar4;
    uVar4 = dLcdGetIconWidth(0);
    local_2c[8] = uVar4;
    uVar4 = __aeabi_idiv((int)(short)local_2c[2] - (int)(short)local_2c[8],(int)(short)local_2c[4]);
    local_2c[0x18] = uVar4;
    uVar4 = cUiAlignX((int)(short)*local_2c);
    local_2c[10] = uVar4;
    local_2c[0xb] = local_2c[1] + (short)local_2c[6] / 2;
    uVar4 = cUiAlignX((int)(((uint)*local_2c + (uint)local_2c[8]) * 0x10000) >> 0x10);
    local_2c[0xc] = uVar4;
    local_2c[0xd] = local_2c[1] + (short)(((int)(short)local_2c[7] - (int)(short)local_2c[5]) / 2);
    local_2c[0xe] = *local_2c + 1;
    local_2c[0x10] = (local_2c[2] - local_2c[4]) - 5;
    local_2c[0xf] = local_2c[0xb] - 1;
    local_2c[0x11] = local_2c[9] + 2;
    local_2c[0x14] = 6;
    local_2c[0x16] = 9;
    local_2c[0x12] = (*local_2c + local_2c[2]) - local_2c[0x14];
    local_2c[0x13] = local_2c[1] + 1;
    local_2c[0x15] = local_2c[3] - 2;
    local_2c[0x17] = local_2c[0x15] - local_2c[0x16];
    strncpy((char *)(local_2c + 0x25),in_stack_0000000c,0x77);
    local_2c[0x1c] = local_26;
    local_2c[0x1d] = local_24;
    local_2c[0x1e] = 0;
    local_2c[0x1f] = 0;
    local_2c[0x20] = 0;
    local_2c[0x21] = 0;
    local_2c[0x22] = 1;
    local_2c[0x23] = 1;
    *(undefined1 *)(local_2c + 0x24) = 1;
    UiInstance[0x7486] = '\x01';
  }
  if ((local_26 != local_2c[0x1c]) || (local_24 != local_2c[0x1d])) {
    *in_stack_0000000c = '\0';
    *in_stack_00000008 = 0xff;
    local_30 = 2;
    goto LAB_000217c0;
  }
  if (UiInstance[0x7486] == '\0') goto switchD_0001e538_default;
  UiInstance[0x7486] = '\0';
  if (local_2c[0x1b] != 0) {
    cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1b);
  }
  if (local_2c[0x1a] != 0) {
    cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1a);
  }
  local_2c[0x20] = 0;
  local_2c[0x21] = 0;
  *in_stack_00000008 = 0;
  switch(bVar2) {
  case 0:
    goto LAB_0001e550;
  case 1:
LAB_0001e550:
    iVar6 = cMemoryOpenFolder(local_26,1,local_2c + 0x25,local_2c + 0x1a);
    if (iVar6 == 0) {
      if (local_2c[0x20] != 0) {
        cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_2c[0x20],0x3e,
                       (int)local_2c + 0xc1,&local_35);
        iVar6 = strcmp((char *)((int)local_2c + 0xc1),"../prjs/SD_Card");
        if (iVar6 == 0) {
          local_1e = local_2c[0x23];
          cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,0x77,
                             (int)local_2c + 0x1af,in_stack_00000008,&local_36);
          local_30 = cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,
                                    0x3e,local_2c + 0x9c,in_stack_00000008);
          *in_stack_00000008 = 0x10;
          snprintf(in_stack_0000000c,(int)in_stack_00000004,"%s",local_2c + 0x9c);
        }
        else {
          iVar6 = strcmp((char *)((int)local_2c + 0xc1),"../prjs/USB_Stick");
          if (iVar6 == 0) {
            local_1e = local_2c[0x23];
            cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,0x77,
                               (int)local_2c + 0x1af,in_stack_00000008,&local_36);
            local_30 = cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e
                                      ,0x3e,local_2c + 0x9c,in_stack_00000008);
            *in_stack_00000008 = 0x20;
            snprintf(in_stack_0000000c,(int)in_stack_00000004,"%s",local_2c + 0x9c);
          }
          else {
            cMemoryOpenFolder(local_26,0,(int)local_2c + 0xc1,local_2c + 0x1b);
            local_30 = 1;
          }
        }
      }
    }
    else {
      local_2c[0x1c] = 0;
      local_2c[0x1d] = 0;
    }
    break;
  case 2:
    break;
  case 3:
    iVar6 = cMemoryOpenFolder(local_26,0,local_2c + 0x25,local_2c + 0x1b);
    if (iVar6 != 0) {
      local_2c[0x1c] = 0;
      local_2c[0x1d] = 0;
    }
  }
switchD_0001e538_default:
  pcVar7 = strstr((char *)((int)local_2c + 0xc1),"../prjs/SD_Card");
  if (pcVar7 == (char *)0x0) {
    *(undefined1 *)((int)local_2c + 0x49) = 0;
  }
  else {
    *(undefined1 *)((int)local_2c + 0x49) = 1;
  }
  local_14 = 0;
  switch(bVar2) {
  case 0:
    goto LAB_0001e8fc;
  case 1:
LAB_0001e8fc:
    local_14 = cMemoryGetFolderItems(local_2c[0x1c],(int)(short)local_2c[0x1a],local_2c + 0x1f);
    if ((local_2c[0x20] != 0) && (local_14 == 0)) {
      local_14 = cMemoryGetFolderItems(local_2c[0x1c],(int)(short)local_2c[0x1b],local_2c + 0x21);
    }
    break;
  case 2:
    cVar3 = cMemoryGetCacheFiles();
    local_2c[0x1f] = (short)cVar3;
    break;
  case 3:
    local_14 = cMemoryGetFolderItems(local_2c[0x1c],(int)(short)local_2c[0x1b],local_2c + 0x21);
  }
  if (((local_2c[0x20] != 0) && (local_2c[0x20] == local_2c[0x23])) &&
     (cVar3 = cUiGetShortPress(6), cVar3 != '\0')) {
    cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1b);
    if ((short)local_2c[0x20] < (short)local_2c[0x23]) {
      local_2c[0x23] = local_2c[0x23] - local_2c[0x21];
    }
    local_2c[0x20] = 0;
    local_2c[0x21] = 0;
  }
  if (((*(char *)((int)local_2c + 0x49) == '\x01') && (local_2c[0x20] == 0)) &&
     (cVar3 = cUiGetShortPress(6), cVar3 != '\0')) {
    if (local_2c[0x1b] != 0) {
      cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1b);
    }
    if (local_2c[0x1a] != 0) {
      cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1a);
    }
    local_2c[0x1c] = 0;
    local_2c[0x1d] = 0;
    memcpy(in_stack_0000000c,"../prjs",8);
    *in_stack_00000008 = 0;
    *(undefined1 *)((int)local_2c + 0xc1) = 0;
  }
  if ((int)(short)local_2c[0x1e] != (int)(short)local_2c[0x21] + (int)(short)local_2c[0x1f]) {
    local_2c[0x1e] = local_2c[0x21] + local_2c[0x1f];
    *(undefined1 *)(local_2c + 0x24) = 1;
  }
  cVar3 = cUiGetShortPress(2);
  if (cVar3 != '\0') {
    local_2c[0x1e] = 0;
    if (local_2c[0x20] != 0) {
      if (((short)local_2c[0x20] < (short)local_2c[0x23]) &&
         ((int)(short)local_2c[0x23] <= (int)(short)local_2c[0x20] + (int)(short)local_2c[0x21])) {
        local_1e = local_2c[0x23] - local_2c[0x20];
        local_30 = cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1b],(int)(short)local_1e,
                                  (int)in_stack_00000004,local_2c + 0x9c,in_stack_00000008);
        snprintf(in_stack_0000000c,(int)in_stack_00000004,"%s",local_2c + 0x9c);
      }
      else if (local_2c[0x20] == local_2c[0x23]) {
        local_1e = local_2c[0x20];
        local_30 = cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,
                                  (int)in_stack_00000004,in_stack_0000000c,in_stack_00000008);
      }
      else {
        cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1b);
        if ((short)local_2c[0x20] < (short)local_2c[0x23]) {
          local_2c[0x23] = local_2c[0x23] - local_2c[0x21];
        }
        local_2c[0x20] = 0;
        local_2c[0x21] = 0;
      }
    }
    if (local_2c[0x20] == 0) {
      switch(bVar2) {
      case 0:
        local_1e = local_2c[0x23];
        cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,0x77,
                           (int)local_2c + 0x1af,in_stack_00000008,&local_36);
        local_30 = cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,
                                  0x3e,local_2c + 0x9c,in_stack_00000008);
        snprintf(in_stack_0000000c,(int)in_stack_00000004,"%s/%s",(char *)(local_2c + 0x9c),
                 (char *)((int)local_2c + 0x1af));
        *in_stack_00000008 = 3;
        break;
      case 1:
        local_2c[0x20] = local_2c[0x23];
        cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_2c[0x20],0x3e,
                       (int)local_2c + 0xc1,&local_35);
        iVar6 = strcmp((char *)((int)local_2c + 0xc1),"../prjs/SD_Card");
        if (iVar6 == 0) {
          local_1e = local_2c[0x23];
          cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,0x77,
                             (int)local_2c + 0x1af,in_stack_00000008,&local_36);
          local_30 = cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,
                                    0x3e,local_2c + 0x9c,in_stack_00000008);
          *in_stack_00000008 = 0x10;
          snprintf(in_stack_0000000c,(int)in_stack_00000004,"%s",local_2c + 0x9c);
        }
        else {
          iVar6 = strcmp((char *)((int)local_2c + 0xc1),"../prjs/USB_Stick");
          if (iVar6 == 0) {
            local_1e = local_2c[0x23];
            cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,0x77,
                               (int)local_2c + 0x1af,in_stack_00000008,&local_36);
            local_30 = cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e
                                      ,0x3e,local_2c + 0x9c,in_stack_00000008);
            *in_stack_00000008 = 0x20;
            snprintf(in_stack_0000000c,(int)in_stack_00000004,"%s",local_2c + 0x9c);
          }
          else {
            local_2c[0x22] = local_2c[0x23];
            cMemoryOpenFolder(local_26,0,(int)local_2c + 0xc1,local_2c + 0x1b);
            local_30 = 1;
          }
        }
        break;
      case 2:
        local_1e = local_2c[0x23];
        cMemoryGetCacheName((int)(char)local_1e,0x3e,local_2c + 0x9c,(int)local_2c + 0x1af,
                            in_stack_00000008);
        snprintf(in_stack_0000000c,(int)in_stack_00000004,"%s",local_2c + 0x9c);
        local_30 = 0;
        break;
      case 3:
        if (((short)local_2c[0x20] < (short)local_2c[0x23]) &&
           ((int)(short)local_2c[0x23] <= (int)(short)local_2c[0x20] + (int)(short)local_2c[0x21]))
        {
          local_1e = local_2c[0x23] - local_2c[0x20];
          local_30 = cMemoryGetItem(local_2c[0x1c],(int)(short)local_2c[0x1b],(int)(short)local_1e,
                                    (int)in_stack_00000004,local_2c + 0x9c,in_stack_00000008);
          snprintf(in_stack_0000000c,(int)in_stack_00000004,"%s",local_2c + 0x9c);
          local_30 = 0;
        }
      }
    }
    *(undefined1 *)(local_2c + 0x24) = 1;
  }
  local_1c = local_2c[0x1f] + local_2c[0x21];
  if (local_14 == 0) {
    if (local_1c == 0) {
      local_2c[0x22] = 1;
      local_2c[0x23] = 1;
    }
    else {
      if ((short)local_1c < (short)local_2c[0x23]) {
        local_2c[0x23] = local_1c;
        *(undefined1 *)(local_2c + 0x24) = 1;
      }
      if ((short)local_2c[0x23] < (short)local_2c[0x22]) {
        local_2c[0x22] = local_2c[0x23];
        *(undefined1 *)(local_2c + 0x24) = 1;
      }
    }
  }
  else if (local_14 == 2) {
    local_2c[0x23] = local_1c;
    local_2c[0x22] = local_2c[0x23];
    *(undefined1 *)(local_2c + 0x24) = 1;
  }
  local_22 = cUiGetVert();
  if (local_22 != 0) {
    *(undefined1 *)(local_2c + 0x24) = 1;
    local_2c[0x23] = local_2c[0x23] + local_22;
    if ((short)local_2c[0x23] < 1) {
      local_2c[0x23] = 1;
      *(undefined1 *)(local_2c + 0x24) = 0;
    }
    if ((short)local_1c < (short)local_2c[0x23]) {
      local_2c[0x23] = local_1c;
      *(undefined1 *)(local_2c + 0x24) = 0;
    }
  }
  if (((short)local_2c[0x23] < (short)local_2c[0x22]) && (0 < (short)local_2c[0x23])) {
    local_2c[0x22] = local_2c[0x23];
  }
  if ((int)(short)local_2c[0x22] + (int)(short)local_2c[0x19] <= (int)(short)local_2c[0x23]) {
    local_2c[0x22] = local_2c[0x23] - local_2c[0x19];
    local_2c[0x22] = local_2c[0x22] + 1;
  }
  if ((char)local_2c[0x24] != '\0') {
    *(undefined1 *)(local_2c + 0x24) = 0;
    dLcdFillRect(UiInstance._17664_4_,0,(int)(short)*local_2c,(int)(short)local_2c[1],
                 (int)(short)local_2c[2],(int)(short)local_2c[3]);
    local_18 = '\0';
    for (local_22 = 0; (short)local_22 < (short)local_2c[0x19]; local_22 = local_22 + 1) {
      local_1e = local_2c[0x22] + local_22;
      local_19 = '\x01';
      local_36 = local_18;
      if ((short)local_1c < (short)local_1e) goto switchD_000209d4_default;
      if (local_2c[0x20] != 0) {
        if (((short)local_2c[0x20] < (short)local_1e) &&
           ((int)(short)local_1e <= (int)(short)local_2c[0x20] + (int)(short)local_2c[0x21])) {
          local_1e = local_1e - local_2c[0x20];
          local_19 = '\0';
        }
        else if ((short)local_2c[0x20] < (short)local_1e) {
          local_1e = local_1e - local_2c[0x21];
        }
      }
      if (local_19 == '\0') {
        cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1b],(int)(short)local_1e,
                           (int)(((local_2c[0x18] & 0xff) - 1) * 0x1000000) >> 0x18,
                           (int)local_2c + 0x1af,&local_35,&local_36);
        dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,
                     (int)(((uint)local_2c[10] + (uint)local_2c[4]) * 0x10000) >> 0x10,
                     (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                          0x10000) >> 0x10,0,(int)(char)null_ARRAY_0002e8d7[local_35]);
        dLcdDrawText(UiInstance._17664_4_,(int)local_17,
                     (int)(((uint)local_2c[0xc] + (uint)local_2c[4]) * 0x10000) >> 0x10,
                     (int)(((uint)local_2c[0xd] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                          0x10000) >> 0x10,0,(int)local_2c + 0x1af);
        if (((int)(short)local_22 == (short)local_2c[0x19] + -1) || (local_1e == local_2c[0x21])) {
          dLcdDrawLine(UiInstance._17664_4_,(int)local_17,
                       (int)((((uint)local_2c[10] + (uint)local_2c[4] & 0xffff) - 3) * 0x10000) >>
                       0x10,(int)(((uint)local_2c[0xf] +
                                  ((uint)local_2c[7] * (uint)local_22 & 0xffff)) * 0x10000) >> 0x10,
                       (int)((((uint)local_2c[10] + (uint)local_2c[4] & 0xffff) - 3) * 0x10000) >>
                       0x10,(int)(((((uint)local_2c[0xf] +
                                     ((uint)local_2c[7] * (uint)local_22 & 0xffff) & 0xffff) +
                                    (uint)local_2c[0x11] & 0xffff) - 1) * 0x10000) >> 0x10);
        }
        else {
          dLcdDrawLine(UiInstance._17664_4_,(int)local_17,
                       (int)((((uint)local_2c[10] + (uint)local_2c[4] & 0xffff) - 3) * 0x10000) >>
                       0x10,(int)(((uint)local_2c[0xf] +
                                  ((uint)local_2c[7] * (uint)local_22 & 0xffff)) * 0x10000) >> 0x10,
                       (int)((((uint)local_2c[10] + (uint)local_2c[4] & 0xffff) - 3) * 0x10000) >>
                       0x10,(int)(((((uint)local_2c[0xf] +
                                     ((uint)local_2c[7] * (uint)local_22 & 0xffff) & 0xffff) +
                                    (uint)local_2c[7] & 0xffff) - 1) * 0x10000) >> 0x10);
        }
        if ((int)(short)local_2c[0x23] == (int)(short)local_22 + (int)(short)local_2c[0x22]) {
          dLcdInverseRect(UiInstance._17664_4_,
                          (int)(((uint)local_2c[0xe] + (uint)local_2c[4]) * 0x10000) >> 0x10,
                          (int)(((uint)local_2c[0xf] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)
                                ) * 0x10000) >> 0x10,
                          (int)((((uint)local_2c[0x10] - (uint)local_2c[4] & 0xffff) + 1) * 0x10000)
                          >> 0x10,(int)(short)local_2c[0x11]);
        }
        goto switchD_000209d4_default;
      }
      switch(bVar2) {
      case 0:
        cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,
                           (int)(char)local_2c[0x18],(int)local_2c + 0x1af,&local_35,&local_36);
        iVar6 = cMemoryGetItemIcon(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,
                                   &local_42,&local_34);
        if (iVar6 == 0) {
          dLcdDrawBitmap(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                         (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff))
                              * 0x10000) >> 0x10,local_34);
          cMemoryCloseFile(local_2c[0x1c],(int)local_42);
        }
        else {
          dLcdDrawPicture(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                          (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)
                                ) * 0x10000) >> 0x10,0x18,0xc,PCApp_bits);
        }
        *(undefined1 *)(local_2c + 0x113) = 0;
        iVar6 = strcmp((char *)((int)local_2c + 0x1af),"Bluetooth");
        if (iVar6 == 0) {
          if (UiInstance[0x7487] == '\0') {
            *(undefined1 *)(local_2c + 0x113) = 0x2d;
          }
          else {
            *(undefined1 *)(local_2c + 0x113) = 0x2b;
          }
        }
        else {
          iVar6 = strcmp((char *)((int)local_2c + 0x1af),"WiFi");
          if (iVar6 == 0) {
            if (UiInstance[0x7488] == '\0') {
              *(undefined1 *)(local_2c + 0x113) = 0x2d;
            }
            else {
              *(undefined1 *)(local_2c + 0x113) = 0x2b;
            }
          }
          else {
            iVar6 = cMemoryGetItemText(local_2c[0x1c],(int)(short)local_2c[0x1a],
                                       (int)(short)local_1e,(int)(char)local_2c[0x18],
                                       local_2c + 0x113);
            if (iVar6 != 0) {
              *(undefined1 *)(local_2c + 0x113) = 0;
            }
          }
        }
        cVar3 = (char)local_2c[0x113];
        if (cVar3 == '+') {
          uVar4 = local_2c[0x18];
          uVar1 = local_2c[4];
          sVar5 = dLcdGetIconWidth(3);
          local_20 = (uVar4 - 1) * uVar1 - sVar5;
          dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,
                       (int)(((uint)local_2c[0xc] + (uint)local_20) * 0x10000) >> 0x10,
                       (int)((((uint)local_2c[0xd] + ((uint)local_2c[7] * (uint)local_22 & 0xffff) &
                              0xffff) - 2) * 0x10000) >> 0x10,3,9);
        }
        else if (cVar3 == '-') {
          uVar4 = local_2c[0x18];
          uVar1 = local_2c[4];
          sVar5 = dLcdGetIconWidth(3);
          local_20 = (uVar4 - 1) * uVar1 - sVar5;
          dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,
                       (int)(((uint)local_2c[0xc] + (uint)local_20) * 0x10000) >> 0x10,
                       (int)((((uint)local_2c[0xd] + ((uint)local_2c[7] * (uint)local_22 & 0xffff) &
                              0xffff) - 2) * 0x10000) >> 0x10,3,8);
        }
        else if (cVar3 != '\0') {
          uVar4 = local_2c[0x18];
          sVar8 = strlen((char *)(local_2c + 0x113));
          local_20 = ((uVar4 - 1) - (short)sVar8) * local_2c[4];
          dLcdDrawText(UiInstance._17664_4_,(int)local_17,
                       (int)(((uint)local_2c[0xc] + (uint)local_20) * 0x10000) >> 0x10,
                       (int)(((uint)local_2c[0xd] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                            0x10000) >> 0x10,0,local_2c + 0x113);
        }
        break;
      case 1:
        cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1a],(int)(short)local_1e,
                           (int)(char)local_2c[0x18],(int)local_2c + 0x1af,&local_35,&local_36);
        dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                     (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                          0x10000) >> 0x10,0,(int)(char)null_ARRAY_0002e8d7[local_35]);
        if ((local_36 == '\x01') || (local_36 == '\x02')) {
          dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                       (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                            0x10000) >> 0x10,0,2);
        }
        else if (local_36 == '\x03') {
          dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                       (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                            0x10000) >> 0x10,0,4);
        }
        else if (local_36 == '\x04') {
          dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                       (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                            0x10000) >> 0x10,0,3);
        }
        else {
          dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                       (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                            0x10000) >> 0x10,0,(int)(char)null_ARRAY_0002e8d7[local_35]);
        }
        if ((local_18 != local_36) &&
           (((local_36 == '\x01' || ('\x02' < local_36)) && (local_22 != 0)))) {
          dLcdDrawDotLine(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[0xe],
                          (int)(((((uint)local_2c[0xf] +
                                   (((short)local_22 + -1) * (int)(short)local_2c[7] & 0xffffU) &
                                  0xffff) + (uint)local_2c[7] & 0xffff) - 2) * 0x10000) >> 0x10,
                          (int)(((uint)local_2c[0xe] + (uint)local_2c[0x10]) * 0x10000) >> 0x10,
                          (int)(((((uint)local_2c[0xf] +
                                   (((short)local_22 + -1) * (int)(short)local_2c[7] & 0xffffU) &
                                  0xffff) + (uint)local_2c[7] & 0xffff) - 2) * 0x10000) >> 0x10,1,2)
          ;
        }
        break;
      case 2:
        cMemoryGetCacheName((int)(char)local_1e,(int)(char)local_2c[0x18],local_2c + 0x9c,
                            (int)local_2c + 0x1af,&local_35);
        dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                     (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                          0x10000) >> 0x10,0,(int)(char)null_ARRAY_0002e8d7[local_35]);
        break;
      case 3:
        cMemoryGetItemName(local_2c[0x1c],(int)(short)local_2c[0x1b],(int)(short)local_1e,
                           (int)(char)local_2c[0x18],(int)local_2c + 0x1af,&local_35,&local_36);
        dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[10],
                     (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                          0x10000) >> 0x10,0,(int)(char)null_ARRAY_0002e8d7[local_35]);
      }
      dLcdDrawText(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[0xc],
                   (int)(((uint)local_2c[0xd] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                        0x10000) >> 0x10,0,(int)local_2c + 0x1af);
      if (local_1e == local_2c[0x20]) {
        dLcdDrawIcon(UiInstance._17664_4_,(int)local_17,0x90,
                     (int)(((uint)local_2c[0xb] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)) *
                          0x10000) >> 0x10,0,0x21);
      }
      if ((int)(short)local_2c[0x23] == (int)(short)local_22 + (int)(short)local_2c[0x22]) {
        dLcdInverseRect(UiInstance._17664_4_,(int)(short)local_2c[0xe],
                        (int)(((uint)local_2c[0xf] + ((uint)local_2c[7] * (uint)local_22 & 0xffff))
                             * 0x10000) >> 0x10,(int)((local_2c[0x10] + 1) * 0x10000) >> 0x10,
                        (int)(short)local_2c[0x11]);
      }
      switch(bVar2) {
      case 0:
        break;
      case 1:
        break;
      case 2:
        if (((int)(short)local_22 + (int)(short)local_2c[0x22] == 1) &&
           ((int)(short)local_22 < (short)local_2c[0x19] + -1)) {
          dLcdDrawDotLine(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[0xe],
                          (int)(((((uint)local_2c[0xf] +
                                   ((uint)local_2c[7] * (uint)local_22 & 0xffff) & 0xffff) +
                                  (uint)local_2c[7] & 0xffff) - 2) * 0x10000) >> 0x10,
                          (int)(((uint)local_2c[0xe] + (uint)local_2c[0x10]) * 0x10000) >> 0x10,
                          (int)(((((uint)local_2c[0xf] +
                                   ((uint)local_2c[7] * (uint)local_22 & 0xffff) & 0xffff) +
                                  (uint)local_2c[7] & 0xffff) - 2) * 0x10000) >> 0x10,1,2);
        }
        if (((int)(short)local_22 + (int)(short)local_2c[0x22] == (int)(short)local_1c) &&
           ((int)(short)local_22 < (short)local_2c[0x19] + -1)) {
          dLcdDrawDotLine(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[0xe],
                          (int)(((((uint)local_2c[0xf] +
                                   ((uint)local_2c[7] * (uint)local_22 & 0xffff) & 0xffff) +
                                  (uint)local_2c[7] & 0xffff) - 2) * 0x10000) >> 0x10,
                          (int)(((uint)local_2c[0xe] + (uint)local_2c[0x10]) * 0x10000) >> 0x10,
                          (int)(((((uint)local_2c[0xf] +
                                   ((uint)local_2c[7] * (uint)local_22 & 0xffff) & 0xffff) +
                                  (uint)local_2c[7] & 0xffff) - 2) * 0x10000) >> 0x10,1,2);
        }
        goto switchD_000209d4_default;
      case 3:
        break;
      default:
        goto switchD_000209d4_default;
      }
      if (((int)(short)local_22 + (int)(short)local_2c[0x22] == (int)(short)local_1c) &&
         ((int)(short)local_22 < (short)local_2c[0x19] + -1)) {
        dLcdDrawDotLine(UiInstance._17664_4_,(int)local_17,(int)(short)local_2c[0xe],
                        (int)(((((uint)local_2c[0xf] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)
                                & 0xffff) + (uint)local_2c[7] & 0xffff) - 2) * 0x10000) >> 0x10,
                        (int)(((uint)local_2c[0xe] + (uint)local_2c[0x10]) * 0x10000) >> 0x10,
                        (int)(((((uint)local_2c[0xf] + ((uint)local_2c[7] * (uint)local_22 & 0xffff)
                                & 0xffff) + (uint)local_2c[7] & 0xffff) - 2) * 0x10000) >> 0x10,1,2)
        ;
      }
switchD_000209d4_default:
      local_18 = local_36;
    }
    cUiDrawBar(1,(int)(short)local_2c[0x12],(int)(short)local_2c[0x13],(int)(short)local_2c[0x14],
               (int)(short)local_2c[0x15],0,(int)(short)local_1c,(int)(short)local_2c[0x23]);
    cUiUpdateLcd();
    UiInstance[0x7475] = 0;
  }
  if (local_30 == 0) {
    *(undefined1 *)(local_2c + 0x24) = 1;
  }
  else {
    local_22 = cUiTestHorz();
    if (local_16 == local_22) {
      cUiGetHorz();
      local_22 = 0;
    }
    if (((local_22 != 0) || (cVar3 = cUiTestShortPress(6), cVar3 != '\0')) ||
       (cVar3 = cUiTestLongPress(6), cVar3 != '\0')) {
      if (bVar2 != 2) {
        if ((local_2c[0x20] != 0) && (local_2c[0x1b] != 0)) {
          cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1b);
        }
        if (local_2c[0x1a] != 0) {
          cMemoryCloseFolder(local_2c[0x1c],local_2c + 0x1a);
        }
      }
      local_2c[0x1c] = 0;
      local_2c[0x1d] = 0;
      *(undefined1 *)((int)local_2c + 0xc1) = 0;
      *in_stack_0000000c = '\0';
      *in_stack_00000008 = 0;
      local_30 = 0;
    }
  }
LAB_000217c0:
  if (('\0' < (char)*in_stack_00000008) && (*(char *)((int)local_2c + 0x49) != '\0')) {
    *in_stack_00000008 = *in_stack_00000008 | 0x10;
  }
  return local_30;
}



/* ---------------------------------------------------------------- */
/* cUiTextboxGetLines @ 00021810  (480 bytes) */

void cUiTextboxGetLines(void)

{
  int iVar1;
  int extraout_r2;
  int iVar2;
  int *piVar3;
  undefined8 uVar4;
  undefined1 local_20 [24];
  
  piVar3 = (int *)(local_20 + 0x1c);
  uVar4 = __gnu_mcount_nc();
  iVar2 = extraout_r2;
  do {
    iVar1 = (int)((ulonglong)uVar4 >> 0x20);
    piVar3[-7] = 0x159e8;
    piVar3[-7] = piVar3[-7] + 0x21838;
    piVar3[-4] = (int)uVar4;
    piVar3[-5] = iVar1;
    *(char *)((int)piVar3 + -0x15) = (char)iVar2;
    piVar3[-3] = 0;
    *(undefined2 *)(piVar3 + -2) = 0;
    if (*(char *)((int)piVar3 + -0x15) < '\b') {
      while ((iVar2 = piVar3[-3], *(char *)(piVar3[-4] + iVar2) != '\0' &&
             (iVar2 = piVar3[-3], iVar2 < piVar3[-5]))) {
        *(undefined1 *)((int)piVar3 + -5) = 0;
        while ((((*(char *)(piVar3[-4] + piVar3[-3]) != '\0' && (piVar3[-3] < piVar3[-5])) &&
                (*(char *)(piVar3[-7] + 0x2255 +
                          *(char *)((int)piVar3 + -0x15) * 3 + (int)*(char *)((int)piVar3 + -5)) !=
                 '\0')) &&
               ((int)*(char *)(piVar3[-4] + piVar3[-3]) ==
                (uint)*(byte *)(piVar3[-7] + 0x2255 +
                               *(char *)((int)piVar3 + -0x15) * 3 + (int)*(char *)((int)piVar3 + -5)
                               )))) {
          *(char *)((int)piVar3 + -5) = *(char *)((int)piVar3 + -5) + '\x01';
          piVar3[-3] = piVar3[-3] + 1;
        }
        iVar1 = piVar3[-7] + 0x2255;
        if (*(char *)(iVar1 + *(char *)((int)piVar3 + -0x15) * 3 + (int)*(char *)((int)piVar3 + -5))
            == '\0') {
          *(short *)(piVar3 + -2) = *(short *)(piVar3 + -2) + 1;
        }
        else if ((*(char *)(piVar3[-4] + piVar3[-3]) != '\0') && (piVar3[-3] < piVar3[-5])) {
          piVar3[-3] = piVar3[-3] + 1;
        }
      }
    }
    uVar4 = CONCAT44(iVar1,(int)*(short *)(piVar3 + -2));
    piVar3 = (int *)*piVar3;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiTextboxAppendLine @ 000219f8  (456 bytes) */

void cUiTextboxAppendLine(void)

{
  int extraout_r2;
  int iVar1;
  int extraout_r3;
  int iVar2;
  int *piVar3;
  undefined8 uVar4;
  undefined1 auStack_28 [32];
  
  piVar3 = (int *)(auStack_28 + 0x24);
  uVar4 = __gnu_mcount_nc();
  iVar1 = extraout_r2;
  iVar2 = extraout_r3;
  do {
    piVar3[-8] = 0x15800;
    piVar3[-8] = piVar3[-8] + 0x21a20;
    piVar3[-4] = (int)uVar4;
    piVar3[-5] = (int)((ulonglong)uVar4 >> 0x20);
    piVar3[-7] = iVar2;
    *(char *)((int)piVar3 + -0x15) = (char)iVar1;
    piVar3[-3] = 0;
    *(undefined1 *)((int)piVar3 + -5) = 0;
    iVar2 = (int)*(char *)((int)piVar3 + -0x15);
    if (iVar2 < 8) {
      while ((*(char *)(piVar3[-4] + piVar3[-3]) != '\0' && (piVar3[-3] < piVar3[-5]))) {
        piVar3[-3] = piVar3[-3] + 1;
      }
      if ((piVar3[-3] < piVar3[-5]) && (*(char *)(piVar3 + 1) != '\0')) {
        *(undefined1 *)(piVar3[-4] + piVar3[-3]) = *(undefined1 *)(piVar3 + 1);
        piVar3[-3] = piVar3[-3] + 1;
      }
      while ((piVar3[-3] < piVar3[-5] && (*(char *)piVar3[-7] != '\0'))) {
        *(undefined1 *)(piVar3[-4] + piVar3[-3]) = *(undefined1 *)piVar3[-7];
        piVar3[-3] = piVar3[-3] + 1;
        piVar3[-7] = piVar3[-7] + 1;
      }
      while( true ) {
        iVar1 = piVar3[-3];
        iVar2 = piVar3[-5];
        if (iVar2 <= iVar1) break;
        iVar1 = (int)*(char *)((int)piVar3 + -0x15);
        uVar4 = CONCAT44(piVar3[-8] + 0x2255,(int)*(char *)((int)piVar3 + -5));
        iVar2 = 0;
        if (*(char *)(piVar3[-8] + 0x2255 + iVar1 * 3 + (int)*(char *)((int)piVar3 + -5)) == '\0')
        break;
        uVar4 = CONCAT44(piVar3[-8] + 0x2255,(int)*(char *)((int)piVar3 + -5));
        *(undefined1 *)(piVar3[-4] + piVar3[-3]) =
             *(undefined1 *)
              (piVar3[-8] + 0x2255 +
              *(char *)((int)piVar3 + -0x15) * 3 + (int)*(char *)((int)piVar3 + -5));
        piVar3[-3] = piVar3[-3] + 1;
        *(char *)((int)piVar3 + -5) = *(char *)((int)piVar3 + -5) + '\x01';
      }
    }
    piVar3 = (int *)*piVar3;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiTextboxFindLine @ 00021bc8  (672 bytes) */

void cUiTextboxFindLine(void)

{
  int *piVar1;
  int iVar2;
  undefined1 *extraout_r2;
  undefined1 *puVar3;
  int extraout_r3;
  int *piVar4;
  undefined8 uVar5;
  undefined1 local_28 [32];
  
  piVar4 = (int *)(local_28 + 0x24);
  uVar5 = __gnu_mcount_nc();
  puVar3 = extraout_r2;
  iVar2 = extraout_r3;
  do {
    piVar4[-9] = 0x15630;
    piVar4[-9] = piVar4[-9] + 0x21bf0;
    piVar4[-6] = (int)uVar5;
    piVar4[-7] = (int)((ulonglong)uVar5 >> 0x20);
    *(char *)((int)piVar4 + -0x1d) = (char)puVar3;
    *(short *)(piVar4 + -8) = (short)iVar2;
    piVar4[-4] = 0xffffffff;
    piVar4[-3] = 0;
    *(undefined1 *)((int)piVar4 + -5) = 0;
    puVar3 = (undefined1 *)piVar4[1];
    *puVar3 = 0;
    if (*(char *)((int)piVar4 + -0x1d) < '\b') {
      piVar4[-4] = piVar4[-3];
      while (((*(short *)(piVar4 + -8) != 0 &&
              (puVar3 = (undefined1 *)piVar4[-3], puVar3[piVar4[-6]] != '\0')) &&
             (puVar3 = (undefined1 *)piVar4[-3], (int)puVar3 < piVar4[-7]))) {
        *(undefined1 *)((int)piVar4 + -5) = 0;
        while (((*(char *)(piVar4[-6] + piVar4[-3]) != '\0' && (piVar4[-3] < piVar4[-7])) &&
               ((*(char *)(piVar4[-9] + 0x2255 +
                          *(char *)((int)piVar4 + -0x1d) * 3 + (int)*(char *)((int)piVar4 + -5)) !=
                 '\0' && ((int)*(char *)(piVar4[-6] + piVar4[-3]) ==
                          (uint)*(byte *)(piVar4[-9] + 0x2255 +
                                         *(char *)((int)piVar4 + -0x1d) * 3 +
                                         (int)*(char *)((int)piVar4 + -5))))))) {
          *(char *)((int)piVar4 + -5) = *(char *)((int)piVar4 + -5) + '\x01';
          piVar4[-3] = piVar4[-3] + 1;
        }
        puVar3 = (undefined1 *)(int)*(char *)((int)piVar4 + -0x1d);
        iVar2 = piVar4[-9] + 0x2255;
        if (*(char *)(iVar2 + (int)puVar3 * 3 + (int)*(char *)((int)piVar4 + -5)) == '\0') {
          *(short *)(piVar4 + -8) = *(short *)(piVar4 + -8) + -1;
          if (*(short *)(piVar4 + -8) != 0) {
            piVar4[-4] = piVar4[-3];
          }
        }
        else {
          puVar3 = (undefined1 *)piVar4[-3];
          if ((puVar3[piVar4[-6]] != '\0') &&
             (puVar3 = (undefined1 *)piVar4[-3], (int)puVar3 < piVar4[-7])) {
            piVar4[-3] = piVar4[-3] + 1;
          }
        }
      }
      if (*(short *)(piVar4 + -8) != 0) {
        piVar4[-4] = 0xffffffff;
      }
      if (((-1 < piVar4[-4]) && (puVar3 = (undefined1 *)piVar4[-4], '\0' < (char)puVar3[piVar4[-6]])
          ) && (puVar3 = (undefined1 *)piVar4[-4], (char)puVar3[piVar4[-6]] < '\x04')) {
        puVar3 = (undefined1 *)piVar4[1];
        *puVar3 = *(undefined1 *)(piVar4[-6] + piVar4[-4]);
        piVar4[-4] = piVar4[-4] + 1;
      }
    }
    piVar1 = piVar4 + -4;
    uVar5 = CONCAT44(iVar2,*piVar1);
    piVar4 = (int *)*piVar4;
    iVar2 = *piVar1;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* cUiTextboxReadLine @ 00021e70  (680 bytes) */

void cUiTextboxReadLine(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char extraout_r2;
  char extraout_r3;
  undefined8 uVar5;
  short in_stack_00000000;
  char *in_stack_00000004;
  undefined4 in_stack_00000008;
  char local_22;
  int local_10;
  char local_a;
  
  uVar5 = __gnu_mcount_nc();
  iVar4 = (int)((ulonglong)uVar5 >> 0x20);
  iVar2 = (int)uVar5;
  local_a = '\0';
  bVar1 = true;
  iVar3 = cUiTextboxFindLine(iVar2,iVar4,(int)extraout_r2,(int)in_stack_00000000,in_stack_00000008);
  *in_stack_00000004 = '\0';
  local_10 = iVar3;
  if (-1 < iVar3) {
    while (((bVar1 && (*(char *)(iVar2 + local_10) != '\0')) && (local_10 < iVar4))) {
      local_a = '\0';
      for (; ((*(char *)(iVar2 + local_10) != '\0' && (local_10 < iVar4)) &&
             ((Delimiter[extraout_r2 * 3 + (int)local_a] != '\0' &&
              ((int)*(char *)(iVar2 + local_10) ==
               (uint)(byte)Delimiter[extraout_r2 * 3 + (int)local_a])))); local_10 = local_10 + 1) {
        local_a = local_a + '\x01';
      }
      if (Delimiter[extraout_r2 * 3 + (int)local_a] == '\0') {
        bVar1 = false;
      }
      else if ((*(char *)(iVar2 + local_10) != '\0') && (local_10 < iVar4)) {
        local_10 = local_10 + 1;
      }
    }
    local_22 = extraout_r3;
    if (((local_10 - local_a) - iVar3) + 1 < (int)extraout_r3) {
      local_22 = ((char)(local_10 - local_a) - (char)iVar3) + '\x01';
    }
    snprintf(in_stack_00000004,(int)local_22,"%s",iVar2 + iVar3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiTextbox @ 00022124  (3076 bytes) */

bool cUiTextbox(void)

{
  bool bVar1;
  char cVar2;
  char cVar3;
  undefined2 uVar4;
  short sVar5;
  undefined2 extraout_r1;
  undefined2 extraout_r2;
  undefined2 extraout_r3;
  undefined4 in_stack_00000000;
  undefined4 in_stack_00000004;
  char in_stack_00000008;
  short *in_stack_0000000c;
  short local_16;
  ushort local_14;
  
  uVar4 = __gnu_mcount_nc();
  if (*in_stack_0000000c < 0) {
    UiInstance[0x73cc] = UiInstance[0x74a2];
    UiInstance._29592_2_ = uVar4;
    UiInstance._29594_2_ = extraout_r1;
    UiInstance._29596_2_ = extraout_r2;
    UiInstance._29598_2_ = extraout_r3;
    UiInstance._29600_2_ = dLcdGetFontWidth((int)UiInstance[0x74a2]);
    UiInstance._29602_2_ = dLcdGetFontHeight((int)UiInstance[0x73cc]);
    UiInstance._29634_2_ =
         __aeabi_idiv((int)(short)UiInstance._29596_2_,(int)(short)UiInstance._29600_2_);
    UiInstance._29604_2_ = 5;
    UiInstance._29606_2_ = UiInstance._29602_2_ + 5;
    UiInstance._29636_2_ =
         __aeabi_idiv((int)(short)UiInstance._29598_2_,(int)(short)UiInstance._29606_2_);
    UiInstance._29610_2_ = cUiAlignX((int)(short)UiInstance._29592_2_);
    UiInstance._29612_2_ =
         UiInstance._29594_2_ +
         (short)(((int)(short)UiInstance._29606_2_ - (int)(short)UiInstance._29602_2_) / 2);
    UiInstance._29614_2_ = UiInstance._29592_2_;
    UiInstance._29618_2_ = (UiInstance._29596_2_ - UiInstance._29600_2_) + -5;
    UiInstance._29616_2_ = UiInstance._29612_2_ + -1;
    UiInstance._29620_2_ = UiInstance._29602_2_ + 1;
    UiInstance._29626_2_ = 5;
    UiInstance._29630_2_ = 7;
    UiInstance._29622_2_ = UiInstance._29592_2_ + UiInstance._29596_2_ + -5;
    UiInstance._29624_2_ = UiInstance._29594_2_ + 1;
    UiInstance._29628_2_ = UiInstance._29598_2_ + -2;
    UiInstance._29632_2_ = UiInstance._29598_2_ + -9;
    UiInstance._29638_2_ =
         cUiTextboxGetLines(in_stack_00000000,in_stack_00000004,(int)in_stack_00000008);
    UiInstance._29640_2_ = 1;
    UiInstance._29642_2_ = 1;
    UiInstance[0x73a8] = '\x01';
    *in_stack_0000000c = 0;
  }
  uVar4 = UiInstance._29638_2_;
  sVar5 = cUiGetVert();
  if (sVar5 != 0) {
    UiInstance._29642_2_ = UiInstance._29642_2_ + sVar5;
    bVar1 = (short)UiInstance._29642_2_ < 1;
    if (bVar1) {
      UiInstance._29642_2_ = 1;
    }
    UiInstance[0x73a8] = !bVar1;
    if ((short)uVar4 < (short)UiInstance._29642_2_) {
      UiInstance._29642_2_ = uVar4;
      UiInstance[0x73a8] = '\0';
    }
  }
  if (((short)UiInstance._29642_2_ < (short)UiInstance._29640_2_) &&
     (0 < (short)UiInstance._29642_2_)) {
    UiInstance._29640_2_ = UiInstance._29642_2_;
  }
  if ((int)(short)UiInstance._29640_2_ + (int)(short)UiInstance._29636_2_ <=
      (int)(short)UiInstance._29642_2_) {
    UiInstance._29640_2_ = (UiInstance._29642_2_ - UiInstance._29636_2_) + 1;
  }
  cVar2 = cUiGetShortPress(2);
  if (cVar2 != '\0') {
    *in_stack_0000000c = UiInstance._29642_2_;
  }
  cVar3 = cUiGetShortPress(6);
  if (cVar3 != '\0') {
    *in_stack_0000000c = -1;
  }
  if (UiInstance[0x73a8] != '\0') {
    UiInstance[0x73a8] = '\0';
    dLcdFillRect(UiInstance._17664_4_,0,(int)(short)UiInstance._29592_2_,
                 (int)(short)UiInstance._29594_2_,(int)(short)UiInstance._29596_2_,
                 (int)(short)UiInstance._29598_2_);
    local_14 = UiInstance._29612_2_ + 2;
    local_16 = 0;
    while( true ) {
      if ((short)UiInstance._29636_2_ <= local_16) break;
      if ((short)(UiInstance._29640_2_ + local_16) <= (short)uVar4) {
        cUiTextboxReadLine(in_stack_00000000,in_stack_00000004,(int)in_stack_00000008,0x18,
                           (int)(short)(UiInstance._29640_2_ + local_16),0x42ca5,0x42ca4);
        UiInstance._29600_2_ = dLcdGetFontWidth((int)UiInstance[0x73cc]);
        UiInstance._29602_2_ = dLcdGetFontHeight((int)UiInstance[0x73cc]);
        UiInstance._29604_2_ = 2;
        UiInstance._29606_2_ = UiInstance._29602_2_ + 2;
        UiInstance._29636_2_ =
             __aeabi_idiv((int)(short)UiInstance._29598_2_,(int)(short)UiInstance._29606_2_);
        UiInstance._29614_2_ = UiInstance._29592_2_;
        UiInstance._29618_2_ = (UiInstance._29596_2_ - UiInstance._29626_2_) + -2;
        UiInstance._29616_2_ = UiInstance._29612_2_ + -1;
        UiInstance._29620_2_ = UiInstance._29602_2_ + 1;
        UiInstance._29634_2_ =
             __aeabi_idiv((int)(short)UiInstance._29618_2_,(int)(short)UiInstance._29600_2_);
        UiInstance[(short)UiInstance._29634_2_ + 0x73cd] = 0;
        if ((int)(short)UiInstance._29594_2_ + (int)(short)UiInstance._29598_2_ <
            (int)(short)local_14 + (int)(short)UiInstance._29606_2_) {
          local_16 = UiInstance._29636_2_;
        }
        else {
          dLcdDrawText(UiInstance._17664_4_,1,(int)(short)UiInstance._29610_2_,(int)(short)local_14,
                       (int)UiInstance[0x73cc],0x42ca5);
        }
      }
      cUiDrawBar(1,(int)(short)UiInstance._29622_2_,(int)(short)UiInstance._29624_2_,
                 (int)(short)UiInstance._29626_2_,(int)(short)UiInstance._29628_2_,0,
                 (int)(short)uVar4,(int)(short)UiInstance._29642_2_);
      if (((int)(short)local_14 + (int)(short)UiInstance._29606_2_ <=
           (int)(short)UiInstance._29594_2_ + (int)(short)UiInstance._29598_2_) &&
         ((int)(short)UiInstance._29642_2_ == (int)local_16 + (int)(short)UiInstance._29640_2_)) {
        dLcdInverseRect(UiInstance._17664_4_,(int)(short)UiInstance._29614_2_,
                        (int)((local_14 - 1) * 0x10000) >> 0x10,(int)(short)UiInstance._29618_2_,
                        (int)(short)UiInstance._29606_2_);
      }
      local_14 = UiInstance._29606_2_ + local_14;
      local_16 = local_16 + 1;
    }
    cUiUpdateLcd();
    UiInstance[0x7475] = 0;
  }
  return cVar3 == '\0' && cVar2 == '\0';
}



/* ---------------------------------------------------------------- */
/* cUiGraphSetup @ 00022d3c  (804 bytes) */

void cUiGraphSetup(void)

{
  undefined4 uVar1;
  undefined2 extraout_r1;
  char extraout_r2;
  undefined4 extraout_r3;
  undefined4 in_stack_00000000;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  undefined4 in_stack_0000000c;
  char local_1d;
  short local_14;
  short local_12;
  
  UiInstance._29570_2_ = __gnu_mcount_nc();
  UiInstance[0x7388] = 0;
  UiInstance._23868_4_ = in_stack_00000000;
  UiInstance._23852_4_ = in_stack_00000004;
  UiInstance._23856_4_ = in_stack_00000008;
  UiInstance._23860_4_ = in_stack_0000000c;
  local_1d = extraout_r2;
  if (extraout_r2 < '\0') {
    local_1d = '\0';
  }
  if ('\b' < local_1d) {
    local_1d = '\b';
  }
  UiInstance[0x7387] = local_1d;
  UiInstance._29568_2_ = 0;
  UiInstance._23864_4_ = extraout_r3;
  UiInstance._29572_2_ = extraout_r1;
  for (local_14 = 0; local_14 < UiInstance[0x7387]; local_14 = local_14 + 1) {
    for (local_12 = 0; local_12 < (short)UiInstance._29572_2_; local_12 = local_12 + 1) {
      uVar1 = __divsf3(0,0);
      *(undefined4 *)(UiInstance + (local_14 * 0xb2 + (int)local_12 + 0x174e) * 4 + 8) = uVar1;
    }
  }
  UiInstance[0x7388] = 1;
  UiInstance._29580_4_ = *(undefined4 *)UiInstance._23852_4_;
  UiInstance[0x7394] = 0;
  uVar1 = __aeabi_fsub(*(undefined4 *)UiInstance._23856_4_,*(undefined4 *)UiInstance._23852_4_);
  UiInstance._29584_4_ = __divsf3(uVar1,0x41a00000);
  return;
}



/* ---------------------------------------------------------------- */
/* cUiGraphSample @ 000230a4  (1308 bytes) */

void cUiGraphSample(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  short local_14;
  short local_12;
  
  __gnu_mcount_nc();
  if (UiInstance[0x7388] != '\0') {
    if ((short)UiInstance._29568_2_ < (short)UiInstance._29572_2_) {
      for (local_14 = 0; local_14 < UiInstance[0x7387]; local_14 = local_14 + 1) {
        uVar3 = *(undefined4 *)(UiInstance._23860_4_ + local_14 * 4);
        uVar4 = __extendsfdf2(uVar3);
        uVar2 = (undefined4)((ulonglong)uVar4 >> 0x20);
        iVar1 = __unorddf2((int)uVar4,uVar2,(int)uVar4,uVar2);
        if (iVar1 == 0) {
          *(undefined4 *)
           (UiInstance + (local_14 * 0xb2 + (int)(short)UiInstance._29568_2_ + 0x174e) * 4 + 8) =
               uVar3;
        }
        else {
          iVar1 = (int)(short)UiInstance._29568_2_;
          uVar2 = __divsf3(0,0);
          *(undefined4 *)(UiInstance + (local_14 * 0xb2 + iVar1 + 0x174e) * 4 + 8) = uVar2;
        }
      }
      UiInstance._29568_2_ = UiInstance._29568_2_ + 1;
    }
    else {
      for (local_14 = 0; local_14 < UiInstance[0x7387]; local_14 = local_14 + 1) {
        for (local_12 = 0; (int)local_12 < (short)UiInstance._29572_2_ + -1; local_12 = local_12 + 1
            ) {
          *(undefined4 *)(UiInstance + (local_14 * 0xb2 + (int)local_12 + 0x174e) * 4 + 8) =
               *(undefined4 *)(UiInstance + (local_14 * 0xb2 + (int)local_12 + 0x174f) * 4 + 8);
        }
        uVar3 = *(undefined4 *)(UiInstance._23860_4_ + local_14 * 4);
        uVar4 = __extendsfdf2(uVar3);
        uVar2 = (undefined4)((ulonglong)uVar4 >> 0x20);
        iVar1 = __unorddf2((int)uVar4,uVar2,(int)uVar4,uVar2);
        if (iVar1 == 0) {
          *(undefined4 *)(UiInstance + (local_14 * 0xb2 + (int)local_12 + 0x174e) * 4 + 8) = uVar3;
        }
        else {
          uVar2 = __divsf3(0,0);
          *(undefined4 *)(UiInstance + (local_14 * 0xb2 + (int)local_12 + 0x174e) * 4 + 8) = uVar2;
        }
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiGraphDraw @ 000235e0  (4684 bytes) */

void cUiGraphDraw(void)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *extraout_r1;
  undefined4 *extraout_r2;
  undefined4 *extraout_r3;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined4 *in_stack_00000000;
  char local_27;
  short local_26;
  short local_24;
  short local_22;
  ushort local_20;
  ushort local_1e;
  
  cVar3 = __gnu_mcount_nc();
  uVar4 = __divsf3(0,0);
  *extraout_r1 = uVar4;
  uVar4 = __divsf3(0,0);
  *extraout_r2 = uVar4;
  uVar4 = __divsf3(0,0);
  *extraout_r3 = uVar4;
  uVar4 = __divsf3(0,0);
  *in_stack_00000000 = uVar4;
  local_27 = '\0';
  if ((UiInstance[0x7388] != '\0') && (UiInstance[0x7476] == '\0')) {
    if ((cVar3 < '\0') || (UiInstance[0x7387] <= cVar3)) {
      for (local_24 = 0; local_24 < UiInstance[0x7387]; local_24 = local_24 + 1) {
        local_1e = *(short *)(UiInstance._23864_4_ + local_24 * 2) +
                   *(short *)(UiInstance._23868_4_ + local_24 * 2);
        local_20 = UiInstance._29570_2_;
        for (local_22 = 0; local_20 = local_20 + 1, local_22 < (short)UiInstance._29568_2_;
            local_22 = local_22 + 1) {
          uVar4 = __aeabi_fsub(*(undefined4 *)
                                (UiInstance + (local_24 * 0xb2 + (int)local_22 + 0x174e) * 4 + 8),
                               *(undefined4 *)(UiInstance._23852_4_ + local_24 * 4));
          uVar6 = __aeabi_i2f((int)*(short *)(UiInstance._23868_4_ + local_24 * 2));
          uVar4 = __mulsf3(uVar4,uVar6);
          uVar6 = __aeabi_fsub(*(undefined4 *)(UiInstance._23856_4_ + local_24 * 4),
                               *(undefined4 *)(UiInstance._23852_4_ + local_24 * 4));
          uVar4 = __divsf3(uVar4,uVar6);
          local_26 = __aeabi_f2iz(uVar4);
          if (*(short *)(UiInstance._23868_4_ + local_24 * 2) < local_26) {
            local_26 = *(short *)(UiInstance._23868_4_ + local_24 * 2);
          }
          if (local_26 < 0) {
            local_26 = 0;
          }
          uVar2 = (*(short *)(UiInstance._23864_4_ + local_24 * 2) +
                  *(short *)(UiInstance._23868_4_ + local_24 * 2)) - local_26;
          if (local_22 < 2) {
            dLcdDrawPixel(UiInstance._17664_4_,1,(int)(short)local_20,(int)(short)uVar2);
          }
          else {
            if ((short)local_1e < (short)uVar2) {
              dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 2) * 0x10000) >> 0x10,
                           (int)((local_1e - 1) * 0x10000) >> 0x10,
                           (int)((local_20 - 1) * 0x10000) >> 0x10,
                           (int)((uVar2 - 1) * 0x10000) >> 0x10);
              dLcdDrawLine(UiInstance._17664_4_,1,(int)(short)local_20,
                           (int)((local_1e + 1) * 0x10000) >> 0x10,
                           (int)((local_20 + 1) * 0x10000) >> 0x10,
                           (int)((uVar2 + 1) * 0x10000) >> 0x10);
            }
            else if ((short)uVar2 < (short)local_1e) {
              dLcdDrawLine(UiInstance._17664_4_,1,(int)(short)local_20,
                           (int)((local_1e - 1) * 0x10000) >> 0x10,
                           (int)((local_20 + 1) * 0x10000) >> 0x10,
                           (int)((uVar2 - 1) * 0x10000) >> 0x10);
              dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 2) * 0x10000) >> 0x10,
                           (int)((local_1e + 1) * 0x10000) >> 0x10,
                           (int)((local_20 - 1) * 0x10000) >> 0x10,
                           (int)((uVar2 + 1) * 0x10000) >> 0x10);
            }
            else {
              dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 1) * 0x10000) >> 0x10,
                           (int)((local_1e - 1) * 0x10000) >> 0x10,(int)(short)local_20,
                           (int)((uVar2 - 1) * 0x10000) >> 0x10);
              dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 1) * 0x10000) >> 0x10,
                           (int)((local_1e + 1) * 0x10000) >> 0x10,(int)(short)local_20,
                           (int)((uVar2 + 1) * 0x10000) >> 0x10);
            }
            dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 1) * 0x10000) >> 0x10,
                         (int)(short)local_1e,(int)(short)local_20,(int)(short)uVar2);
          }
          local_1e = uVar2;
        }
      }
    }
    else {
      sVar1 = (short)cVar3;
      local_1e = *(short *)(UiInstance._23864_4_ + sVar1 * 2) +
                 *(short *)(UiInstance._23868_4_ + sVar1 * 2);
      local_20 = UiInstance._29570_2_;
      for (local_22 = 0; local_22 < (short)UiInstance._29568_2_; local_22 = local_22 + 1) {
        uVar6 = *(undefined4 *)(UiInstance + (sVar1 * 0xb2 + (int)local_22 + 0x174e) * 4 + 8);
        uVar7 = __extendsfdf2(uVar6);
        uVar4 = (undefined4)((ulonglong)uVar7 >> 0x20);
        iVar5 = __unorddf2((int)uVar7,uVar4,(int)uVar7,uVar4);
        if (iVar5 == 0) {
          *extraout_r1 = uVar6;
          uVar7 = __extendsfdf2(*in_stack_00000000);
          uVar4 = (undefined4)((ulonglong)uVar7 >> 0x20);
          iVar5 = __unorddf2((int)uVar7,uVar4,(int)uVar7,uVar4);
          if (iVar5 == 0) {
            iVar5 = __aeabi_fcmplt(*extraout_r1,*extraout_r2);
            if (iVar5 != 0) {
              *extraout_r2 = *extraout_r1;
            }
            iVar5 = __aeabi_fcmpgt(*extraout_r1,*extraout_r3);
            if (iVar5 != 0) {
              *extraout_r3 = *extraout_r1;
            }
          }
          else {
            *in_stack_00000000 = 0;
            *extraout_r2 = *extraout_r1;
            *extraout_r3 = *extraout_r1;
          }
          uVar4 = __addsf3(*in_stack_00000000,*extraout_r1);
          *in_stack_00000000 = uVar4;
          local_27 = local_27 + '\x01';
          uVar4 = __aeabi_fsub(uVar6,*(undefined4 *)(UiInstance._23852_4_ + sVar1 * 4));
          uVar6 = __aeabi_i2f((int)*(short *)(UiInstance._23868_4_ + sVar1 * 2));
          uVar4 = __mulsf3(uVar4,uVar6);
          uVar6 = __aeabi_fsub(*(undefined4 *)(UiInstance._23856_4_ + sVar1 * 4),
                               *(undefined4 *)(UiInstance._23852_4_ + sVar1 * 4));
          uVar4 = __divsf3(uVar4,uVar6);
          local_26 = __aeabi_f2iz(uVar4);
          if (*(short *)(UiInstance._23868_4_ + sVar1 * 2) < local_26) {
            local_26 = *(short *)(UiInstance._23868_4_ + sVar1 * 2);
          }
          if (local_26 < 0) {
            local_26 = 0;
          }
          uVar2 = (*(short *)(UiInstance._23864_4_ + sVar1 * 2) +
                  *(short *)(UiInstance._23868_4_ + sVar1 * 2)) - local_26;
          if (local_22 < 2) {
            dLcdDrawPixel(UiInstance._17664_4_,1,(int)(short)local_20,(int)(short)uVar2);
          }
          else {
            if ((short)local_1e < (short)uVar2) {
              dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 2) * 0x10000) >> 0x10,
                           (int)((local_1e - 1) * 0x10000) >> 0x10,
                           (int)((local_20 - 1) * 0x10000) >> 0x10,
                           (int)((uVar2 - 1) * 0x10000) >> 0x10);
              dLcdDrawLine(UiInstance._17664_4_,1,(int)(short)local_20,
                           (int)((local_1e + 1) * 0x10000) >> 0x10,
                           (int)((local_20 + 1) * 0x10000) >> 0x10,
                           (int)((uVar2 + 1) * 0x10000) >> 0x10);
            }
            else if ((short)uVar2 < (short)local_1e) {
              dLcdDrawLine(UiInstance._17664_4_,1,(int)(short)local_20,
                           (int)((local_1e - 1) * 0x10000) >> 0x10,
                           (int)((local_20 + 1) * 0x10000) >> 0x10,
                           (int)((uVar2 - 1) * 0x10000) >> 0x10);
              dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 2) * 0x10000) >> 0x10,
                           (int)((local_1e + 1) * 0x10000) >> 0x10,
                           (int)((local_20 - 1) * 0x10000) >> 0x10,
                           (int)((uVar2 + 1) * 0x10000) >> 0x10);
            }
            else {
              dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 1) * 0x10000) >> 0x10,
                           (int)((local_1e - 1) * 0x10000) >> 0x10,(int)(short)local_20,
                           (int)((uVar2 - 1) * 0x10000) >> 0x10);
              dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 1) * 0x10000) >> 0x10,
                           (int)((local_1e + 1) * 0x10000) >> 0x10,(int)(short)local_20,
                           (int)((uVar2 + 1) * 0x10000) >> 0x10);
            }
            dLcdDrawLine(UiInstance._17664_4_,1,(int)((local_20 - 1) * 0x10000) >> 0x10,
                         (int)(short)local_1e,(int)(short)local_20,(int)(short)uVar2);
          }
          local_1e = uVar2;
        }
        local_20 = local_20 + 1;
      }
      if (local_27 != '\0') {
        uVar6 = *in_stack_00000000;
        uVar4 = __aeabi_i2f((int)local_27);
        uVar4 = __divsf3(uVar6,uVar4);
        *in_stack_00000000 = uVar4;
      }
    }
    UiInstance[0x7475] = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiDraw @ 00024860  (11520 bytes) */

/* WARNING: Removing unreachable block (ram,0x00024a60) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cUiDraw(void)

{
  short sVar1;
  double param5;
  char cVar2;
  undefined1 *puVar3;
  short *psVar4;
  undefined4 *puVar5;
  char *pcVar6;
  int iVar7;
  int *piVar8;
  byte *pbVar9;
  ushort *puVar10;
  undefined4 uVar11;
  int param3;
  undefined8 uVar12;
  char acStackY_80b9 [29773];
  undefined4 local_c4c;
  undefined4 local_c48;
  undefined4 local_c44;
  undefined4 local_c40;
  undefined1 auStack_c39 [2816];
  char acStack_139 [153];
  short local_a0;
  short local_9e;
  int local_9c;
  undefined1 local_96;
  byte local_95;
  ushort local_94;
  ushort local_92;
  ushort local_90;
  ushort local_8e;
  short local_8c;
  short local_8a;
  undefined4 local_88;
  short local_82;
  char *local_80;
  char local_79;
  undefined4 local_78;
  char local_72;
  char local_71;
  int local_70;
  undefined4 local_6c;
  undefined4 local_68;
  char local_62;
  char local_61;
  undefined4 local_60;
  char local_5b;
  short local_5a;
  short local_58;
  ushort local_56;
  short local_54;
  byte local_51;
  ushort local_50;
  char local_4d;
  undefined4 local_4c;
  undefined4 local_48;
  char local_42;
  char local_41;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  short local_2c;
  short local_2a;
  short local_28;
  char local_26;
  char local_25;
  char local_24;
  char local_23;
  char local_22;
  char local_21;
  undefined4 local_20;
  undefined4 local_1c;
  
  __gnu_mcount_nc();
  local_a0 = CurrentProgramId();
  if ((local_a0 != 0) && (local_a0 != 4)) {
    UiInstance[0x7442] = 0;
  }
  if (UiInstance[0x7476] == '\0') {
    local_23 = '\0';
  }
  else {
    local_9e = CallingObjectId();
    if ((local_a0 == UiInstance._29816_2_) && (local_9e == UiInstance._29818_2_)) {
      local_23 = '\0';
    }
    else {
      local_23 = '\x01';
    }
  }
  local_9c = GetObjectIp();
  puVar3 = (undefined1 *)PrimParPointer();
  local_96 = *puVar3;
  switch(local_96) {
  case 0:
    if (local_23 == '\0') {
      cUiUpdateLcd();
      UiInstance[0x7475] = '\0';
    }
    break;
  case 1:
    if (local_23 == '\0') {
      UiInstance[0x74a2] = '\0';
      local_95 = 0;
      memset((void *)UiInstance._17664_4_,0,0xb80);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 2:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    if (local_23 == '\0') {
      dLcdDrawPixel(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                    (int)(short)local_92);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 3:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    if (local_23 == '\0') {
      dLcdDrawLine(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                   (int)(short)local_92,(int)(short)local_90,(int)(short)local_8e);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 4:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_82 = *psVar4;
    if ((local_82 != 0) && (local_23 == '\0')) {
      dLcdDrawCircle(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                     (int)(short)local_92,(int)local_82);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 5:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    local_80 = (char *)PrimParPointer();
    if (local_23 == '\0') {
      dLcdDrawText(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                   (int)(short)local_92,(int)UiInstance[0x74a2],local_80);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 6:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    pcVar6 = (char *)PrimParPointer();
    local_5b = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_79 = *pcVar6;
    if (local_23 == '\0') {
      dLcdDrawIcon(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                   (int)(short)local_92,(int)local_5b,(int)local_79);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 7:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    piVar8 = (int *)PrimParPointer();
    local_70 = *piVar8;
    if ((local_70 != 0) && (local_23 == '\0')) {
      dLcdDrawBitmap(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                     (int)(short)local_92,local_70);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 8:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    puVar5 = (undefined4 *)PrimParPointer();
    local_78 = *puVar5;
    pcVar6 = (char *)PrimParPointer();
    local_72 = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_71 = *pcVar6;
    uVar12 = __extendsfdf2(local_78);
    uVar11 = (undefined4)((ulonglong)uVar12 >> 0x20);
    iVar7 = __unorddf2((int)uVar12,uVar11,(int)uVar12,uVar11);
    if (iVar7 == 0) {
      if (local_72 < '\0') {
        local_72 = -local_72;
        iVar7 = (int)local_71;
        uVar12 = __extendsfdf2(local_78);
        snprintf(acStack_139 + 0x80,0x18,"%.*f",iVar7,(int)uVar12,(int)((ulonglong)uVar12 >> 0x20));
      }
      else {
        param3 = (int)local_72;
        iVar7 = (int)local_71;
        param5 = (double)__extendsfdf2(local_78);
        snprintf(acStack_139 + 0x80,0x18,"%*.*f",param3,iVar7,param5);
      }
      if (acStack_139[0x80] == '-') {
        local_72 = local_72 + '\x01';
      }
      acStack_139[local_72 + 0x80] = '\0';
    }
    else {
      if (local_72 < '\0') {
        local_72 = -local_72;
      }
      for (local_62 = '\0'; local_62 < local_72; local_62 = local_62 + '\x01') {
        acStack_139[local_62 + 0x80] = '-';
      }
      acStack_139[local_62 + 0x80] = '\0';
    }
    local_80 = acStack_139 + 0x80;
    if (local_23 == '\0') {
      dLcdDrawText(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                   (int)(short)local_92,(int)UiInstance[0x74a2],local_80);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 9:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    if (local_23 == '\0') {
      dLcdFillRect(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                   (int)(short)local_92,(int)(short)local_90,(int)(short)local_8e);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 10:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    if (local_23 == '\0') {
      dLcdRect(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,(int)(short)local_92,
               (int)(short)local_90,(int)(short)local_8e);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0xb:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    pcVar6 = (char *)PrimParPointer();
    local_26 = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_25 = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_24 = *pcVar6;
    local_80 = (char *)PrimParPointer();
    local_6c = PrimParPointer();
    if (local_23 == '\0') {
      cVar2 = cUiNotification((int)(char)local_95,(int)(short)local_94,(int)(short)local_92,
                              (int)local_26,(int)local_25,(int)local_24,local_80,local_6c);
      if (cVar2 == '\x01') {
        SetObjectIp(local_9c + -1);
        SetDispatchStatus(0x1000);
      }
    }
    else {
      SetObjectIp(local_9c + -1);
      SetDispatchStatus(0x1000);
    }
    break;
  case 0xc:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    pcVar6 = (char *)PrimParPointer();
    local_26 = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_25 = *pcVar6;
    local_80 = (char *)PrimParPointer();
    local_6c = PrimParPointer();
    local_68 = PrimParPointer();
    if (local_23 == '\0') {
      cVar2 = cUiQuestion((int)(char)local_95,(int)(short)local_94,(int)(short)local_92,
                          (int)local_26,(int)local_25,local_80,local_6c,local_68);
      if (cVar2 == '\x01') {
        SetObjectIp(local_9c + -1);
        SetDispatchStatus(0x1000);
      }
    }
    else {
      SetObjectIp(local_9c + -1);
      SetDispatchStatus(0x1000);
    }
    break;
  case 0xd:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    pcVar6 = (char *)PrimParPointer();
    local_79 = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_62 = *pcVar6;
    local_80 = (char *)PrimParPointer();
    local_20 = PrimParPointer();
    local_68 = PrimParPointer();
    if (-1 < _DAT_000447d4) {
      local_68 = VmMemoryResize((int)_DAT_000447d4,(int)local_62);
    }
    if (local_23 == '\0') {
      local_61 = cUiKeyboard((int)(char)local_95,(int)(short)local_94,(int)(short)local_92,
                             (int)local_79,(int)local_62,local_80,local_20,local_68);
      if (local_61 != '\r') {
        SetObjectIp(local_9c + -1);
        SetDispatchStatus(0x1000);
      }
    }
    else {
      SetObjectIp(local_9c + -1);
      SetDispatchStatus(0x1000);
    }
    break;
  case 0xe:
    pcVar6 = (char *)PrimParPointer();
    local_5b = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    pcVar6 = (char *)PrimParPointer();
    local_62 = *pcVar6;
    local_60 = PrimParPointer();
    local_68 = PrimParPointer();
    if (-1 < _DAT_000447d4) {
      local_68 = VmMemoryResize((int)_DAT_000447d4,(int)local_62);
    }
    if (local_23 == '\0') {
      iVar7 = cUiBrowser((int)local_5b,(int)(short)local_94,(int)(short)local_92,
                         (int)(short)local_90,(int)(short)local_8e,(int)local_62,local_60,local_68);
      if (iVar7 == 1) {
        SetObjectIp(local_9c + -1);
        SetDispatchStatus(0x1000);
      }
    }
    else {
      SetObjectIp(local_9c + -1);
      SetDispatchStatus(0x1000);
    }
    break;
  case 0xf:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_2c = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_2a = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_28 = *psVar4;
    if (local_23 == '\0') {
      cUiDrawBar((int)(char)local_95,(int)(short)local_94,(int)(short)local_92,(int)(short)local_90,
                 (int)(short)local_8e,(int)local_2c,(int)local_2a,(int)local_28);
    }
    break;
  case 0x10:
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    if (local_23 == '\0') {
      dLcdInverseRect(UiInstance._17664_4_,(int)(short)local_94,(int)(short)local_92,
                      (int)(short)local_90,(int)(short)local_8e);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0x11:
    pcVar6 = (char *)PrimParPointer();
    UiInstance[0x74a2] = *pcVar6;
    if (local_23 == '\0') {
      if ('\x03' < UiInstance[0x74a2]) {
        UiInstance[0x74a2] = '\x03';
      }
      if (UiInstance[0x74a2] < '\0') {
        UiInstance[0x74a2] = '\0';
      }
    }
    break;
  case 0x12:
    puVar3 = (undefined1 *)PrimParPointer();
    UiInstance[0x7441] = *puVar3;
    break;
  case 0x13:
    pbVar9 = (byte *)PrimParPointer();
    local_95 = *pbVar9;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    if (local_23 == '\0') {
      UiInstance[0x74a2] = '\0';
      if ((int)(short)local_92 + (int)(short)local_8e < 0x80) {
        if ((local_95 == 0) || (local_95 == 1)) {
          sVar1 = local_92 * 0x17;
          if (local_8e == 0) {
            local_8e = local_92 * -0x17 + 0xb80;
          }
          else {
            local_8e = local_8e * 0x17;
          }
          if (local_95 != 0) {
            local_95 = 0xff;
          }
          local_92 = sVar1;
          memset((void *)(UiInstance._17664_4_ + (int)sVar1),(int)(char)local_95,
                 (int)(short)local_8e);
        }
        else {
          if (local_8e == 0) {
            local_8e = 0x80;
          }
          local_8c = 0x17;
          for (local_50 = local_92; (short)local_50 < (short)local_8e; local_50 = local_50 + 1) {
            local_8a = local_50 * 0x17;
            memset((void *)(UiInstance._17664_4_ + (int)local_8a),(int)(char)local_95,(int)local_8c)
            ;
            local_95 = ~local_95;
          }
        }
      }
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0x14:
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    if ((0 < (short)local_92) && ((short)local_92 < 0x80)) {
      dLcdScroll(UiInstance._17664_4_,(int)(short)local_92);
    }
    break;
  case 0x15:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_5a = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_58 = *psVar4;
    if (local_23 == '\0') {
      dLcdDrawDotLine(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                      (int)(short)local_92,(int)(short)local_90,(int)(short)local_8e,(int)local_5a,
                      (int)local_58);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0x16:
    pbVar9 = (byte *)PrimParPointer();
    local_95 = *pbVar9;
    puVar10 = (ushort *)PrimParPointer();
    local_94 = *puVar10;
    puVar10 = (ushort *)PrimParPointer();
    local_92 = *puVar10;
    puVar5 = (undefined4 *)PrimParPointer();
    local_78 = *puVar5;
    pcVar6 = (char *)PrimParPointer();
    local_72 = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_71 = *pcVar6;
    if (local_23 == '\0') {
      if (local_72 < '\0') {
        local_72 = -local_72;
      }
      local_51 = local_95;
      local_56 = dLcdGetFontWidth((int)UiInstance[0x74a2]);
      local_54 = dLcdGetFontHeight((int)UiInstance[0x74a2]);
      local_90 = ((short)((ulonglong)((longlong)((short)local_56 + 2) * 0x55555556) >> 0x20) -
                 (short)((short)local_56 + 2 >> 0x1f)) - 1;
      local_8e = local_54 / 2;
      iVar7 = (int)local_71;
      uVar12 = __extendsfdf2(local_78);
      iVar7 = snprintf(acStack_139 + 0x80,0x18,"%.*f",iVar7,(int)uVar12,
                       (int)((ulonglong)uVar12 >> 0x20));
      local_62 = (char)iVar7;
      if (local_62 != '\0') {
        if (acStack_139[0x80] == '-') {
          local_51 = local_95;
          local_62 = local_62 + -1;
          local_80 = acStack_139 + 0x81;
        }
        else {
          local_51 = 1 - local_95;
          local_80 = acStack_139 + 0x80;
        }
        dLcdDrawLine(UiInstance._17664_4_,(int)((1 - (uint)local_95) * 0x1000000) >> 0x18,
                     (int)(((uint)local_94 - (uint)local_90) * 0x10000) >> 0x10,
                     (int)(((uint)local_92 + (uint)local_8e) * 0x10000) >> 0x10,
                     (int)(((((int)local_72 & 0xffffU) * (uint)local_56 & 0xffff) + (uint)local_94)
                          * 0x10000) >> 0x10,
                     (int)(((uint)local_92 + (uint)local_8e) * 0x10000) >> 0x10);
        if (0xc < local_54) {
          dLcdDrawLine(UiInstance._17664_4_,(int)((1 - (uint)local_95) * 0x1000000) >> 0x18,
                       (int)(((uint)local_94 - (uint)local_90) * 0x10000) >> 0x10,
                       (int)((((uint)local_92 + (uint)local_8e & 0xffff) - 1) * 0x10000) >> 0x10,
                       (int)(((((int)local_72 & 0xffffU) * (uint)local_56 & 0xffff) + (uint)local_94
                             ) * 0x10000) >> 0x10,
                       (int)((((uint)local_92 + (uint)local_8e & 0xffff) - 1) * 0x10000) >> 0x10);
        }
        for (local_50 = 0; (local_80[(short)local_50] != '\0' && (local_80[(short)local_50] != 'n'))
            ; local_50 = local_50 + 1) {
        }
        if (local_80[(short)local_50] == 'n') {
          for (local_50 = 0; (short)local_50 < (short)local_72; local_50 = local_50 + 1) {
            acStack_139[(short)local_50 + 0x80] = '-';
          }
          acStack_139[(short)local_50 + 0x80] = '\0';
          dLcdDrawText(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                       (int)(short)local_92,(int)UiInstance[0x74a2],acStack_139 + 0x80);
        }
        else {
          if (local_72 < local_62) {
            for (local_50 = 0; (short)local_50 < (short)local_72; local_50 = local_50 + 1) {
              acStack_139[(short)local_50 + 0x80] = '>';
            }
            acStack_139[(short)local_50 + 0x80] = '\0';
            local_62 = local_72;
            local_80 = acStack_139 + 0x80;
            local_51 = 1 - local_95;
            local_50 = ((short)local_72 - (short)local_72) * local_56;
          }
          else {
            local_50 = (short)((((int)local_72 - (int)local_62) + 1) / 2) * local_56;
          }
          dLcdDrawText(UiInstance._17664_4_,(int)(char)local_95,
                       (int)(((uint)local_94 + (uint)local_50) * 0x10000) >> 0x10,
                       (int)(short)local_92,(int)UiInstance[0x74a2],local_80);
          dLcdDrawLine(UiInstance._17664_4_,(int)(char)local_51,
                       (int)((((uint)local_94 - (uint)local_90 & 0xffff) + (uint)local_50) * 0x10000
                            ) >> 0x10,(int)(((uint)local_92 + (uint)local_8e) * 0x10000) >> 0x10,
                       (int)(((uint)local_94 + (uint)local_50) * 0x10000) >> 0x10,
                       (int)(((uint)local_92 + (uint)local_8e) * 0x10000) >> 0x10);
          if (0xc < local_54) {
            dLcdDrawLine(UiInstance._17664_4_,(int)(char)local_51,
                         (int)((((uint)local_94 - (uint)local_90 & 0xffff) + (uint)local_50) *
                              0x10000) >> 0x10,
                         (int)((((uint)local_92 + (uint)local_8e & 0xffff) - 1) * 0x10000) >> 0x10,
                         (int)(((uint)local_94 + (uint)local_50) * 0x10000) >> 0x10,
                         (int)((((uint)local_92 + (uint)local_8e & 0xffff) - 1) * 0x10000) >> 0x10);
          }
        }
      }
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0x17:
    pbVar9 = (byte *)PrimParPointer();
    local_95 = *pbVar9;
    puVar10 = (ushort *)PrimParPointer();
    local_94 = *puVar10;
    puVar10 = (ushort *)PrimParPointer();
    local_92 = *puVar10;
    puVar5 = (undefined4 *)PrimParPointer();
    local_78 = *puVar5;
    pcVar6 = (char *)PrimParPointer();
    local_72 = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_71 = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_4d = *pcVar6;
    local_4c = PrimParPointer();
    if (local_23 == '\0') {
      if (local_72 < '\0') {
        local_72 = -local_72;
      }
      local_51 = local_95;
      local_56 = dLcdGetFontWidth(2);
      local_54 = dLcdGetFontHeight(2);
      local_90 = ((short)((ulonglong)((longlong)((short)local_56 + 2) * 0x55555556) >> 0x20) -
                 (short)((short)local_56 + 2 >> 0x1f)) - 1;
      local_8e = local_54 / 2;
      iVar7 = (int)local_71;
      uVar12 = __extendsfdf2(local_78);
      iVar7 = snprintf(acStack_139 + 0x80,0x18,"%.*f",iVar7,(int)uVar12,
                       (int)((ulonglong)uVar12 >> 0x20));
      local_62 = (char)iVar7;
      if (local_62 != '\0') {
        if (acStack_139[0x80] == '-') {
          local_51 = local_95;
          local_62 = local_62 + -1;
          local_80 = acStack_139 + 0x81;
        }
        else {
          local_51 = 1 - local_95;
          local_80 = acStack_139 + 0x80;
        }
        dLcdDrawLine(UiInstance._17664_4_,(int)((1 - (uint)local_95) * 0x1000000) >> 0x18,
                     (int)(((uint)local_94 - (uint)local_90) * 0x10000) >> 0x10,
                     (int)(((uint)local_92 + (uint)local_8e) * 0x10000) >> 0x10,
                     (int)(((((int)local_72 & 0xffffU) * (uint)local_56 & 0xffff) + (uint)local_94)
                          * 0x10000) >> 0x10,
                     (int)(((uint)local_92 + (uint)local_8e) * 0x10000) >> 0x10);
        if (0xc < local_54) {
          dLcdDrawLine(UiInstance._17664_4_,(int)((1 - (uint)local_95) * 0x1000000) >> 0x18,
                       (int)(((uint)local_94 - (uint)local_90) * 0x10000) >> 0x10,
                       (int)((((uint)local_92 + (uint)local_8e & 0xffff) - 1) * 0x10000) >> 0x10,
                       (int)(((((int)local_72 & 0xffffU) * (uint)local_56 & 0xffff) + (uint)local_94
                             ) * 0x10000) >> 0x10,
                       (int)((((uint)local_92 + (uint)local_8e & 0xffff) - 1) * 0x10000) >> 0x10);
        }
        for (local_50 = 0; (local_80[(short)local_50] != '\0' && (local_80[(short)local_50] != 'n'))
            ; local_50 = local_50 + 1) {
        }
        if (local_80[(short)local_50] == 'n') {
          for (local_50 = 0; (short)local_50 < (short)local_72; local_50 = local_50 + 1) {
            acStack_139[(short)local_50 + 0x80] = '-';
          }
          acStack_139[(short)local_50 + 0x80] = '\0';
          dLcdDrawText(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                       (int)(short)local_92,2,acStack_139 + 0x80);
        }
        else {
          if (local_72 < local_62) {
            for (local_50 = 0; (short)local_50 < (short)local_72; local_50 = local_50 + 1) {
              acStack_139[(short)local_50 + 0x80] = '>';
            }
            acStack_139[(short)local_50 + 0x80] = '\0';
            local_62 = local_72;
            local_80 = acStack_139 + 0x80;
            local_51 = 1 - local_95;
          }
          local_50 = 0;
          dLcdDrawText(UiInstance._17664_4_,(int)(char)local_95,
                       (int)((uint)local_94 * 0x10000) >> 0x10,(int)(short)local_92,2,local_80);
          dLcdDrawLine(UiInstance._17664_4_,(int)(char)local_51,
                       (int)((((uint)local_94 - (uint)local_90 & 0xffff) + (uint)local_50) * 0x10000
                            ) >> 0x10,(int)(((uint)local_92 + (uint)local_8e) * 0x10000) >> 0x10,
                       (int)(((uint)local_94 + (uint)local_50) * 0x10000) >> 0x10,
                       (int)(((uint)local_92 + (uint)local_8e) * 0x10000) >> 0x10);
          if (0xc < local_54) {
            dLcdDrawLine(UiInstance._17664_4_,(int)(char)local_51,
                         (int)((((uint)local_94 - (uint)local_90 & 0xffff) + (uint)local_50) *
                              0x10000) >> 0x10,
                         (int)((((uint)local_92 + (uint)local_8e & 0xffff) - 1) * 0x10000) >> 0x10,
                         (int)(((uint)local_94 + (uint)local_50) * 0x10000) >> 0x10,
                         (int)((((uint)local_92 + (uint)local_8e & 0xffff) - 1) * 0x10000) >> 0x10);
          }
          local_50 = (short)local_62 * local_56;
          snprintf(acStack_139 + 0x80,(int)local_4d,"%s",local_4c);
          dLcdDrawText(UiInstance._17664_4_,(int)(char)local_95,
                       (int)(((uint)local_94 + (uint)local_50) * 0x10000) >> 0x10,
                       (int)(short)local_92,1,acStack_139 + 0x80);
        }
      }
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0x18:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_82 = *psVar4;
    if ((local_82 != 0) && (local_23 == '\0')) {
      dLcdDrawFilledCircle
                (UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,(int)(short)local_92,
                 (int)local_82);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0x19:
    pcVar6 = (char *)PrimParPointer();
    local_79 = *pcVar6;
    if ((local_23 == '\0') && (local_79 < '\x03')) {
      memcpy(UiInstance + local_79 * 0xb80 + 0x1700,UiInstance,0xb80);
    }
    break;
  case 0x1a:
    pcVar6 = (char *)PrimParPointer();
    local_79 = *pcVar6;
    if ((local_23 == '\0') && (local_79 < '\x03')) {
      memcpy(UiInstance,UiInstance + local_79 * 0xb80 + 0x1700,0xb80);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0x1b:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    local_6c = PrimParPointer();
    local_48 = PrimParPointer();
    if (local_23 == '\0') {
      iVar7 = cUiIconQuestion((int)(char)local_95,(int)(short)local_94,(int)(short)local_92,local_6c
                              ,local_48);
      if (iVar7 == 1) {
        SetObjectIp(local_9c + -1);
        SetDispatchStatus(0x1000);
      }
    }
    else {
      SetObjectIp(local_9c + -1);
      SetDispatchStatus(0x1000);
    }
    break;
  case 0x1c:
    pcVar6 = (char *)PrimParPointer();
    local_95 = *pcVar6;
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    local_80 = (char *)PrimParPointer();
    if ((local_23 == '\0') && (iVar7 = cMemoryGetImage(local_80,0xb80,auStack_c39), iVar7 == 0)) {
      dLcdDrawBitmap(UiInstance._17664_4_,(int)(char)local_95,(int)(short)local_94,
                     (int)(short)local_92,auStack_c39);
      UiInstance[0x7475] = '\x01';
    }
    break;
  case 0x1d:
    pcVar6 = (char *)PrimParPointer();
    local_22 = *pcVar6;
    if (local_23 == '\0') {
      if (local_22 == '\0') {
        memcpy(UiInstance,UiInstance + 0xb80,0xb80);
        dLcdUpdate(UiInstance._17664_4_);
        UiInstance._29816_2_ = 0xffff;
        UiInstance._29818_2_ = 0xffff;
        UiInstance[0x7476] = '\0';
      }
      else if (UiInstance[0x7475] == '\0') {
        local_9e = CallingObjectId();
        memcpy(UiInstance + 0xb80,UiInstance,0xb80);
        UiInstance._29816_2_ = local_a0;
        UiInstance._29818_2_ = local_9e;
        UiInstance[0x7476] = '\x01';
      }
      else {
        SetObjectIp(local_9c + -1);
        SetDispatchStatus(0x1000);
      }
    }
    else {
      SetObjectIp(local_9c + -1);
      SetDispatchStatus(0x1000);
    }
    break;
  case 0x1e:
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    pcVar6 = (char *)PrimParPointer();
    local_42 = *pcVar6;
    local_40 = PrimParPointer();
    local_3c = PrimParPointer();
    local_38 = PrimParPointer();
    local_34 = PrimParPointer();
    local_30 = PrimParPointer();
    if (local_23 == '\0') {
      cUiGraphSetup((int)(short)local_94,(int)(short)local_90,(int)local_42,local_40,local_3c,
                    local_38,local_34,local_30);
    }
    break;
  case 0x1f:
    pcVar6 = (char *)PrimParPointer();
    local_41 = *pcVar6;
    cUiGraphDraw((int)local_41,&local_c40,&local_c44,&local_c48,&local_c4c);
    puVar5 = (undefined4 *)PrimParPointer();
    *puVar5 = local_c40;
    puVar5 = (undefined4 *)PrimParPointer();
    *puVar5 = local_c44;
    puVar5 = (undefined4 *)PrimParPointer();
    *puVar5 = local_c48;
    puVar5 = (undefined4 *)PrimParPointer();
    *puVar5 = local_c4c;
    break;
  case 0x20:
    psVar4 = (short *)PrimParPointer();
    local_94 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_92 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_90 = *psVar4;
    psVar4 = (short *)PrimParPointer();
    local_8e = *psVar4;
    local_80 = (char *)PrimParPointer();
    puVar5 = (undefined4 *)PrimParPointer();
    local_88 = *puVar5;
    pcVar6 = (char *)PrimParPointer();
    local_21 = *pcVar6;
    local_1c = PrimParPointer();
    if (local_23 == '\0') {
      iVar7 = cUiTextbox((int)(short)local_94,(int)(short)local_92,(int)(short)local_90,
                         (int)(short)local_8e,local_80,local_88,(int)local_21,local_1c);
      if (iVar7 == 1) {
        SetObjectIp(local_9c + -1);
        SetDispatchStatus(0x1000);
      }
    }
    else {
      SetObjectIp(local_9c + -1);
      SetDispatchStatus(0x1000);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiFlush @ 000275b4  (24 bytes) */

void cUiFlush(void)

{
  __gnu_mcount_nc();
  cUiFlushBuffer();
  return;
}



/* ---------------------------------------------------------------- */
/* cUiRead @ 000275cc  (4936 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cUiRead(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  long *plVar4;
  long lVar5;
  uint *puVar6;
  size_t sVar7;
  char *pcVar8;
  short *psVar9;
  undefined4 *puVar10;
  int *piVar11;
  char *pcVar12;
  char *pcVar13;
  undefined8 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  int local_48;
  undefined4 local_44;
  char local_3d;
  int local_3c;
  undefined1 local_36;
  char local_35;
  char *local_34;
  char *local_30;
  short local_2c;
  char local_29;
  undefined1 *local_28;
  uint local_24;
  undefined1 *local_20;
  undefined4 *local_1c;
  
  __gnu_mcount_nc();
  local_3c = GetObjectIp();
  puVar3 = (undefined1 *)PrimParPointer();
  local_36 = *puVar3;
  switch(local_36) {
  case 1:
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29736_4_;
    break;
  case 2:
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29740_4_;
    break;
  case 3:
    pcVar8 = (char *)PrimParPointer();
    local_35 = *pcVar8;
    local_30 = (char *)PrimParPointer();
    if (-1 < _DAT_000447d4) {
      sVar7 = strlen(UiInstance + 0x7a14);
      local_3d = (char)sVar7 + '\x01';
      if ((local_3d < local_35) || (local_35 == -1)) {
        local_35 = local_3d;
      }
      local_30 = (char *)VmMemoryResize((int)_DAT_000447d4,(int)local_35);
    }
    if (local_30 != (char *)0x0) {
      snprintf(local_30,(int)local_35,"%s",0x432ec);
    }
    break;
  case 4:
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = UiInstance[0x74a0];
    UiInstance[0x74a0] = 0;
    break;
  case 5:
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29732_4_;
    break;
  case 6:
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29748_4_;
    break;
  case 7:
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29744_4_;
    break;
  case 8:
    if (UiInstance[0x78f1] == '\0') {
      SetObjectIp(local_3c + -1);
      SetDispatchStatus(0x1000);
    }
    else {
      pcVar8 = (char *)PrimParPointer();
      local_35 = *pcVar8;
      local_30 = (char *)PrimParPointer();
      local_34 = UiInstance + 0x788b;
      for (; (UiInstance[0x78f1] != '\0' && (local_35 != '\0')); local_35 = local_35 + -1) {
        *local_30 = *local_34;
        local_30 = local_30 + 1;
        local_34 = local_34 + 1;
        UiInstance[0x78f1] = UiInstance[0x78f1] + -1;
      }
      *local_30 = 0;
      UiInstance[0x78f0] = '\0';
    }
    break;
  case 9:
    pcVar8 = (char *)PrimParPointer();
    local_35 = *pcVar8;
    local_30 = (char *)PrimParPointer();
    if (-1 < _DAT_000447d4) {
      sVar7 = strlen(UiInstance + 0x79fc);
      local_3d = (char)sVar7 + '\x01';
      if ((local_3d < local_35) || (local_35 == -1)) {
        local_35 = local_3d;
      }
      local_30 = (char *)VmMemoryResize((int)_DAT_000447d4,(int)local_35);
    }
    if (local_30 != (char *)0x0) {
      snprintf(local_30,(int)local_35,"%s",0x432d4);
    }
    break;
  case 10:
    pcVar8 = (char *)PrimParPointer();
    local_35 = *pcVar8;
    local_30 = (char *)PrimParPointer();
    if (-1 < _DAT_000447d4) {
      sVar7 = strlen(UiInstance + 0x7a02);
      local_3d = (char)sVar7 + '\x01';
      if ((local_3d < local_35) || (local_35 == -1)) {
        local_35 = local_3d;
      }
      local_30 = (char *)VmMemoryResize((int)_DAT_000447d4,(int)local_35);
    }
    if (local_30 != (char *)0x0) {
      snprintf(local_30,(int)local_35,"%s",0x432da);
    }
    break;
  case 0xb:
    pcVar8 = (char *)PrimParPointer();
    local_35 = *pcVar8;
    local_30 = (char *)PrimParPointer();
    if (-1 < _DAT_000447d4) {
      sVar7 = strlen(UiInstance + 0x7a09);
      local_3d = (char)sVar7 + '\x01';
      if ((local_3d < local_35) || (local_35 == -1)) {
        local_35 = local_3d;
      }
      local_30 = (char *)VmMemoryResize((int)_DAT_000447d4,(int)local_35);
    }
    if (local_30 != (char *)0x0) {
      snprintf(local_30,(int)local_35,"%s",0x432e1);
    }
    break;
  case 0xc:
    pcVar8 = (char *)PrimParPointer();
    local_35 = *pcVar8;
    local_30 = (char *)PrimParPointer();
    if (-1 < _DAT_000447d4) {
      sVar7 = strlen(UiInstance + 0x7a25);
      local_3d = (char)sVar7 + '\x01';
      if ((local_3d < local_35) || (local_35 == -1)) {
        local_35 = local_3d;
      }
      local_30 = (char *)VmMemoryResize((int)_DAT_000447d4,(int)local_35);
    }
    if (local_30 != (char *)0x0) {
      snprintf(local_30,(int)local_35,"%s",0x432fd);
    }
    break;
  case 0xd:
    if (UiInstance[0x78f1] == '\0') {
      SetObjectIp(local_3c + -1);
      SetDispatchStatus(0x1000);
    }
    else {
      plVar4 = (long *)PrimParPointer();
      lVar5 = atol(UiInstance + 0x788b);
      *plVar4 = lVar5;
      UiInstance[0x78f1] = '\0';
    }
    break;
  case 0xe:
    if (UiInstance[0x78f1] == '\0') {
      SetObjectIp(local_3c + -1);
      SetDispatchStatus(0x1000);
    }
    else {
      puVar6 = (uint *)PrimParPointer();
      local_24 = *puVar6;
      puVar10 = (undefined4 *)PrimParPointer();
      local_28 = (undefined1 *)*puVar10;
      local_1c = (undefined4 *)(local_28 + 0x10);
      local_30 = local_28 + 0x1c;
      if (0x1c < local_24) {
        *local_28 = 0x6c;
        local_28[1] = 0x65;
        local_28[2] = 0x67;
        local_28[3] = 0x6f;
        *(undefined4 *)(local_28 + 4) = 0;
        *(undefined2 *)(local_28 + 8) = 0x6e;
        *(undefined2 *)(local_28 + 10) = 1;
        *(undefined4 *)(local_28 + 0xc) = 0;
        *local_1c = 0x1c;
        *(undefined2 *)(local_28 + 0x14) = 0;
        *(undefined2 *)(local_28 + 0x16) = 0;
        *(undefined4 *)(local_28 + 0x18) = 0x40;
        local_34 = UiInstance + 0x788b;
        local_48 = 0x1c;
        local_20 = local_28;
        for (local_24 = local_24 - 0x1d; (UiInstance[0x78f1] != '\0' && (local_24 != 0));
            local_24 = local_24 + -1) {
          local_29 = AtoN((int)*local_34);
          local_29 = local_29 << 4;
          local_34 = local_34 + 1;
          UiInstance[0x78f1] = UiInstance[0x78f1] + -1;
          if (UiInstance[0x78f1] == '\0') {
            local_29 = '\0';
            UiInstance[0x78f1] = '\0';
          }
          else {
            cVar1 = AtoN((int)*local_34);
            local_29 = cVar1 + local_29;
            local_34 = local_34 + 1;
            UiInstance[0x78f1] = UiInstance[0x78f1] + -1;
          }
          *local_30 = local_29;
          local_30 = local_30 + 1;
          local_48 = local_48 + 1;
        }
        *local_30 = '\n';
        local_48 = local_48 + 1;
        *(int *)(local_20 + 4) = local_48;
        memset(UiInstance + 0x7a41,0,0x3fd);
        puVar10 = (undefined4 *)PrimParPointer();
        *puVar10 = 0x43319;
        puVar3 = (undefined1 *)PrimParPointer();
        *puVar3 = 1;
      }
    }
    break;
  case 0xf:
    if (UiInstance[0x78f0] == '\0') {
      puVar3 = (undefined1 *)PrimParPointer();
      *puVar3 = 0;
    }
    else {
      puVar3 = (undefined1 *)PrimParPointer();
      *puVar3 = UiInstance[0x788b];
      UiInstance[0x78f0] = UiInstance[0x78f0] + -1;
      for (local_35 = '\0'; local_35 < UiInstance[0x78f0]; local_35 = local_35 + '\x01') {
        UiInstance[local_35 + 0x788b] = UiInstance[local_35 + 0x788c];
      }
    }
    break;
  case 0x10:
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = UiInstance[0x747c];
    UiInstance[0x747c] = 0;
    break;
  case 0x11:
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = UiInstance[0x7483];
    break;
  case 0x12:
    uVar14 = __extendsfdf2(UiInstance._29736_4_);
    uVar14 = __aeabi_dmul((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),0,0x408f4000);
    local_2c = __aeabi_d2iz((int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
    local_2c = local_2c - UiInstance._29836_2_;
    local_2c = __aeabi_idiv(local_2c * 100,
                            (int)(short)UiInstance._29834_2_ - (int)(short)UiInstance._29836_2_);
    if (100 < local_2c) {
      local_2c = 100;
    }
    if (local_2c < 0) {
      local_2c = 0;
    }
    puVar3 = (undefined1 *)PrimParPointer();
    *puVar3 = (char)local_2c;
    break;
  case 0x13:
    break;
  case 0x14:
    break;
  case 0x15:
    local_34 = (char *)PrimParPointer();
    piVar11 = (int *)PrimParPointer();
    local_48 = *piVar11;
    pcVar8 = (char *)PrimParPointer();
    local_3d = *pcVar8;
    pcVar8 = (char *)PrimParPointer();
    local_35 = *pcVar8;
    psVar9 = (short *)PrimParPointer();
    local_2c = *psVar9;
    local_30 = (char *)PrimParPointer();
    cUiTextboxReadLine(local_34,local_48,(int)local_3d,(int)local_35,(int)local_2c,local_30,
                       &local_3d);
    break;
  case 0x16:
    break;
  case 0x17:
    break;
  case 0x18:
    break;
  case 0x19:
    break;
  case 0x1a:
    uVar15 = 0x9999999a;
    uVar16 = 0x3ff19999;
    uVar17 = 0x45;
    pcVar12 = "Mar  5 2018";
    pcVar13 = "12:58:25";
    snprintf(UiInstance + 0x74a3,1000,"%s V%4.2f%c(%s %s)","LMS2012",1.1,'E',"Mar  5 2018",
             "12:58:25");
    pcVar8 = (char *)PrimParPointer();
    local_35 = *pcVar8;
    local_30 = (char *)PrimParPointer();
    local_34 = (char *)0x42d7b;
    if (-1 < _DAT_000447d4) {
      sVar7 = strlen(UiInstance + 0x74a3);
      local_3d = (char)sVar7 + '\x01';
      if ((local_3d < local_35) || (local_35 == -1)) {
        local_35 = local_3d;
      }
      local_30 = (char *)VmMemoryResize((int)_DAT_000447d4,(int)local_35);
    }
    if (local_30 != (char *)0x0) {
      snprintf(local_30,(int)local_35,"%s",0x42d7b,uVar15,uVar16,uVar17,pcVar12,pcVar13);
    }
    break;
  case 0x1b:
    pcVar8 = (char *)PrimParPointer();
    local_35 = *pcVar8;
    local_30 = (char *)PrimParPointer();
    if (-1 < _DAT_000447d4) {
      local_3d = '\x10';
      if (('\x10' < local_35) || (local_35 == -1)) {
        local_35 = '\x10';
      }
      local_30 = (char *)VmMemoryResize((int)_DAT_000447d4,(int)local_35);
    }
    if (local_30 != (char *)0x0) {
      snprintf(local_30,(int)local_35,"%s",0x43308);
    }
    break;
  case 0x1c:
    break;
  case 0x1d:
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29736_4_;
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29740_4_;
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29748_4_;
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = UiInstance._29744_4_;
    break;
  case 0x1e:
    puVar3 = (undefined1 *)PrimParPointer();
    uVar2 = CheckSdcard(&local_3d,&local_44,&local_48,0);
    *puVar3 = uVar2;
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = local_44;
    piVar11 = (int *)PrimParPointer();
    *piVar11 = local_48;
    break;
  case 0x1f:
    puVar3 = (undefined1 *)PrimParPointer();
    uVar2 = CheckUsbstick(&local_3d,&local_44,&local_48,0);
    *puVar3 = uVar2;
    puVar10 = (undefined4 *)PrimParPointer();
    *puVar10 = local_44;
    piVar11 = (int *)PrimParPointer();
    *piVar11 = local_48;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiWrite @ 000289c0  (2328 bytes) */

void cUiWrite(void)

{
  double param5;
  undefined1 *puVar1;
  uint param3;
  uint param4;
  uint param5_00;
  uint param6;
  undefined4 *puVar2;
  int *piVar3;
  ushort *puVar4;
  byte *pbVar5;
  char *pcVar6;
  int param4_00;
  int param3_00;
  undefined8 uVar7;
  byte local_77;
  char acStack_76 [50];
  int local_44;
  undefined1 local_3d;
  char *local_3c;
  int local_38;
  ushort local_32;
  int local_30;
  char *local_2c;
  uint local_28;
  undefined4 local_24;
  char local_1f;
  char local_1e;
  char local_1d;
  undefined4 local_1c;
  
  __gnu_mcount_nc();
  local_38 = 0x1000;
  local_44 = GetObjectIp();
  puVar1 = (undefined1 *)PrimParPointer();
  local_3d = *puVar1;
  switch(local_3d) {
  case 1:
    cUiFlush();
    local_38 = 0x100;
    break;
  case 2:
    puVar2 = (undefined4 *)PrimParPointer();
    local_24 = *puVar2;
    pcVar6 = (char *)PrimParPointer();
    local_1f = *pcVar6;
    pcVar6 = (char *)PrimParPointer();
    local_1e = *pcVar6;
    param3_00 = (int)local_1f;
    param4_00 = (int)local_1e;
    param5 = (double)__extendsfdf2(local_24);
    snprintf(acStack_76,0x20,"%*.*f",param3_00,param4_00,param5);
    cUiWriteString(acStack_76);
    local_38 = 0x100;
    break;
  case 3:
    local_3c = (char *)PrimParPointer();
    param3 = GetTime();
    param4 = CurrentProgramId();
    param5_00 = CallingObjectId();
    param6 = CurrentObjectIp();
    snprintf(acStack_76,0x32,"####[ %09u %01u %03u %06u %s]####\r\n",param3,param4,param5_00,param6,
             local_3c);
    cUiWriteString(acStack_76);
    cUiFlush();
    local_38 = 0x100;
    break;
  case 4:
  default:
switchD_00028a18_default:
    local_38 = 0x8000;
    break;
  case 5:
    goto switchD_00028a18_default;
  case 6:
    goto switchD_00028a18_default;
  case 7:
    goto switchD_00028a18_default;
  case 8:
    local_3c = (char *)PrimParPointer();
    cUiWriteString(local_3c);
    local_38 = 0x100;
    break;
  case 9:
    pbVar5 = (byte *)PrimParPointer();
    local_77 = *pbVar5;
    if (local_77 == 0x80) {
      snprintf(acStack_76,7,"nan");
    }
    else {
      snprintf(acStack_76,7,"%d",(int)(char)local_77);
    }
    cUiWriteString(acStack_76);
    local_38 = 0x100;
    break;
  case 10:
    puVar4 = (ushort *)PrimParPointer();
    local_32 = *puVar4;
    if (local_32 == 0x8000) {
      snprintf(acStack_76,7,"nan");
    }
    else {
      snprintf(acStack_76,9,"%d",(uint)local_32);
    }
    cUiWriteString(acStack_76);
    local_38 = 0x100;
    break;
  case 0xb:
    piVar3 = (int *)PrimParPointer();
    local_30 = *piVar3;
    if (local_30 == -0x80000000) {
      snprintf(acStack_76,7,"nan");
    }
    else {
      snprintf(acStack_76,0xe,"%ld",local_30);
    }
    cUiWriteString(acStack_76);
    local_38 = 0x100;
    break;
  case 0xc:
    puVar2 = (undefined4 *)PrimParPointer();
    local_24 = *puVar2;
    uVar7 = __extendsfdf2(local_24);
    snprintf(acStack_76,0x18,"%f",&DAT_0002e864,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
    cUiWriteString(acStack_76);
    local_38 = 0x100;
    break;
  case 0xd:
    goto switchD_00028a18_default;
  case 0xe:
    puVar2 = (undefined4 *)PrimParPointer();
    local_2c = (char *)*puVar2;
    piVar3 = (int *)PrimParPointer();
    local_30 = *piVar3;
    local_3c = local_2c;
    cUiWriteString("\r\n    ");
    for (local_28 = 0; (int)local_28 < local_30; local_28 = local_28 + 1) {
      snprintf(acStack_76,7,"%02X ",(uint)(byte)local_3c[local_28]);
      cUiWriteString(acStack_76);
      if (((local_28 & 3) == 3) && ((local_28 & 0xf) != 0xf)) {
        cUiWriteString(&DAT_0002ea30);
      }
      if (((local_28 & 0xf) == 0xf) && ((int)local_28 < local_30 + -1)) {
        cUiWriteString("\r\n    ");
      }
    }
    cUiWriteString(&DAT_0002ea34);
    local_38 = 0x100;
    break;
  case 0xf:
    UiInstance[0x7486] = 1;
    cUiDownloadSuccesSound();
    local_38 = 0x100;
    break;
  case 0x10:
    puVar1 = (undefined1 *)PrimParPointer();
    UiInstance[0x7476] = *puVar1;
    local_38 = 0x100;
    break;
  case 0x11:
    pbVar5 = (byte *)PrimParPointer();
    local_77 = *pbVar5;
    local_38 = 0x100;
    DAT_000467d4 = local_77;
    break;
  case 0x12:
    pbVar5 = (byte *)PrimParPointer();
    local_77 = *pbVar5;
    DAT_000467d5 = DAT_000467d5 | local_77;
    local_38 = 0x100;
    break;
  case 0x13:
    goto switchD_00028a18_default;
  case 0x14:
    goto switchD_00028a18_default;
  case 0x15:
    local_1c = PrimParPointer();
    piVar3 = (int *)PrimParPointer();
    local_30 = *piVar3;
    pbVar5 = (byte *)PrimParPointer();
    local_77 = *pbVar5;
    local_3c = (char *)PrimParPointer();
    cUiTextboxAppendLine(local_1c,local_30,(int)(char)local_77,local_3c,(int)UiInstance[0x74a2]);
    local_38 = 0x100;
    break;
  case 0x16:
    pbVar5 = (byte *)PrimParPointer();
    local_77 = *pbVar5;
    if (local_77 == 0) {
      UiInstance[0x7483] = UiInstance[0x7483] & 0x7f;
    }
    else {
      UiInstance[0x7483] = ~((byte)~(byte)(((uint)UiInstance[0x7483] << 0x19) >> 0x18) >> 1);
    }
    local_38 = 0x100;
    break;
  case 0x17:
    goto switchD_00028a18_default;
  case 0x18:
    pbVar5 = (byte *)PrimParPointer();
    local_77 = *pbVar5;
    cUiTestpin((int)(char)local_77);
    local_38 = 0x100;
    break;
  case 0x19:
    UiInstance[0x7442] = 3;
    local_38 = 0x100;
    break;
  case 0x1a:
    local_38 = 0x100;
    break;
  case 0x1b:
    pbVar5 = (byte *)PrimParPointer();
    local_77 = *pbVar5;
    if ((char)local_77 < '\0') {
      local_77 = 0;
    }
    if ('\t' < (char)local_77) {
      local_77 = 9;
    }
    cUiSetLed((int)(char)local_77);
    UiInstance[0x7443] = 0;
    local_38 = 0x100;
    break;
  case 0x1c:
    goto switchD_00028a18_default;
  case 0x1d:
    pbVar5 = (byte *)PrimParPointer();
    local_77 = *pbVar5;
    if (-1 < (int)UiInstance._29672_4_) {
      ioctl(UiInstance._29672_4_,0,&local_77);
    }
    local_38 = 0x100;
    break;
  case 0x1e:
    cUiGraphSample();
    local_38 = 0x100;
    break;
  case 0x1f:
    pcVar6 = (char *)PrimParPointer();
    local_1d = *pcVar6;
    if (local_1d == '\0') {
      SetTerminalEnable(0);
    }
    else {
      SetTerminalEnable(1);
    }
    local_38 = 0x100;
  }
  if (local_38 == 0x1000) {
    SetObjectIp(local_44 + -1);
  }
  SetDispatchStatus(local_38);
  return;
}



/* ---------------------------------------------------------------- */
/* cUiButton @ 00029330  (1208 bytes) */

void cUiButton(void)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  undefined1 *puVar6;
  char *pcVar7;
  undefined2 *puVar8;
  undefined1 local_d;
  undefined2 local_c;
  
  __gnu_mcount_nc();
  iVar5 = GetObjectIp();
  sVar3 = CurrentProgramId();
  if (UiInstance[0x7476] == '\0') {
    bVar1 = false;
  }
  else {
    sVar4 = CallingObjectId();
    if ((sVar3 == UiInstance._29816_2_) && (sVar4 == UiInstance._29818_2_)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  puVar6 = (undefined1 *)PrimParPointer();
  local_d = 0;
  local_c = 0;
  switch(*puVar6) {
  case 1:
    pcVar7 = (char *)PrimParPointer();
    if (!bVar1) {
      local_d = cUiGetShortPress((int)*pcVar7);
    }
    puVar6 = (undefined1 *)PrimParPointer();
    *puVar6 = local_d;
    break;
  case 2:
    pcVar7 = (char *)PrimParPointer();
    if (!bVar1) {
      local_d = cUiGetLongPress((int)*pcVar7);
    }
    puVar6 = (undefined1 *)PrimParPointer();
    *puVar6 = local_d;
    break;
  case 3:
    if (bVar1) {
      SetObjectIp(iVar5 + -1);
      SetDispatchStatus(0x1000);
    }
    else {
      cVar2 = cUiWaitForPress();
      if (cVar2 == '\0') {
        SetObjectIp(iVar5 + -1);
        SetDispatchStatus(0x1000);
      }
    }
    break;
  case 4:
    if (!bVar1) {
      cUiButtonFlush();
    }
    break;
  case 5:
    pcVar7 = (char *)PrimParPointer();
    cUiSetPress((int)*pcVar7,1);
    break;
  case 6:
    pcVar7 = (char *)PrimParPointer();
    cUiSetPress((int)*pcVar7,0);
    break;
  case 7:
    if (!bVar1) {
      local_c = cUiGetHorz();
    }
    puVar8 = (undefined2 *)PrimParPointer();
    *puVar8 = local_c;
    break;
  case 8:
    if (!bVar1) {
      local_c = cUiGetVert();
    }
    puVar8 = (undefined2 *)PrimParPointer();
    *puVar8 = local_c;
    break;
  case 9:
    pcVar7 = (char *)PrimParPointer();
    if (!bVar1) {
      local_d = cUiGetPress((int)*pcVar7);
    }
    puVar6 = (undefined1 *)PrimParPointer();
    *puVar6 = local_d;
    break;
  case 10:
    puVar6 = (undefined1 *)PrimParPointer();
    UiInstance[0x7444] = *puVar6;
    break;
  case 0xb:
    puVar6 = (undefined1 *)PrimParPointer();
    *puVar6 = UiInstance[0x7444];
    break;
  case 0xc:
    pcVar7 = (char *)PrimParPointer();
    if (!bVar1) {
      local_d = cUiTestShortPress((int)*pcVar7);
    }
    puVar6 = (undefined1 *)PrimParPointer();
    *puVar6 = local_d;
    break;
  case 0xd:
    pcVar7 = (char *)PrimParPointer();
    if (!bVar1) {
      local_d = cUiTestLongPress((int)*pcVar7);
    }
    puVar6 = (undefined1 *)PrimParPointer();
    *puVar6 = local_d;
    break;
  case 0xe:
    pcVar7 = (char *)PrimParPointer();
    if (!bVar1) {
      local_d = cUiGetBumbed((int)*pcVar7);
    }
    puVar6 = (undefined1 *)PrimParPointer();
    *puVar6 = local_d;
    break;
  case 0xf:
    puVar6 = (undefined1 *)PrimParPointer();
    *puVar6 = UiInstance[0x74a1];
    UiInstance[0x74a1] = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cUiKeepAlive @ 00029804  (52 bytes) */

void cUiKeepAlive(void)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  
  __gnu_mcount_nc();
  cUiAlive();
  puVar2 = (undefined1 *)PrimParPointer();
  uVar1 = GetSleepMinutes();
  *puVar2 = uVar1;
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdExec @ 00029838  (1096 bytes) */

void dLcdExec(void)

{
  uint3 uVar1;
  ushort uVar2;
  int iVar3;
  uint3 *local_18;
  undefined1 *local_14;
  ushort local_c;
  ushort local_a;
  
  local_18 = (uint3 *)__gnu_mcount_nc();
  if ((dbuf != (undefined1 *)0x0) && (iVar3 = memcmp(local_18,(void *)0x44815,0xb80), iVar3 != 0)) {
    local_14 = dbuf;
    for (local_a = 0; local_a < 0x80; local_a = local_a + 1) {
      for (local_c = 0; local_c < 7; local_c = local_c + 1) {
        uVar1 = *local_18;
        local_18 = (uint3 *)((int)local_18 + 3);
        *local_14 = (&PixelTab)[uVar1 & 7];
        local_14[1] = (&PixelTab)[uVar1 >> 3 & 7];
        local_14[2] = (&PixelTab)[uVar1 >> 6 & 7];
        local_14[3] = (&PixelTab)[uVar1 >> 9 & 7];
        local_14[4] = (&PixelTab)[uVar1 >> 0xc & 7];
        local_14[5] = (&PixelTab)[uVar1 >> 0xf & 7];
        local_14[6] = (&PixelTab)[uVar1 >> 0x12 & 7];
        local_14[7] = (&PixelTab)[uVar1 >> 0x15];
        local_14 = local_14 + 8;
      }
      uVar2 = (ushort)*local_18;
      local_18 = (uint3 *)((int)local_18 + 2);
      *local_14 = (&PixelTab)[uVar2 & 7];
      local_14[1] = (&PixelTab)[uVar2 >> 3 & 7];
      local_14[2] = (&PixelTab)[uVar2 >> 6 & 7];
      local_14[3] = (&PixelTab)[uVar2 >> 9 & 7];
      local_14 = local_14 + 4;
    }
    memcpy((void *)0x44815,UiInstance + 0x3980,0xb80);
    DAT_00045395 = 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdAutoUpdate @ 00029c98  (200 bytes) */

void dLcdAutoUpdate(void)

{
  __gnu_mcount_nc();
  if ((UiInstance[0x7411] != '\0') && (UiInstance[0x7410] != '\0')) {
    dLcdExec(0x3f258);
    UiInstance[0x7410] = '\0';
    UiInstance._29708_4_ = 0;
    UiInstance[0x7411] = '\0';
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdUpdate @ 00029d74  (92 bytes) */

void dLcdUpdate(void)

{
  void *__src;
  
  __src = (void *)__gnu_mcount_nc();
  memcpy(UiInstance + 0x3980,__src,0xb80);
  UiInstance[0x7410] = 1;
  dLcdAutoUpdate();
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdInit @ 00029ddc  (528 bytes) */

void dLcdInit(void)

{
  int iVar1;
  
  __gnu_mcount_nc();
  UiInstance._29684_4_ = open("/dev/fb0",2);
  if ((int)UiInstance._29684_4_ < 0) {
    LogErrorNumber(0xc);
  }
  ioctl(UiInstance._29684_4_,0x40045300,0);
  iVar1 = ioctl(UiInstance._29684_4_,0x4600,var);
  if (iVar1 == -1) {
    LogErrorNumber(0xc);
  }
  iVar1 = ioctl(UiInstance._29684_4_,0x4602,fix);
  if (iVar1 == -1) {
    LogErrorNumber(0xc);
  }
  dll = fix._44_4_;
  fll = ((uint)var._0_4_ >> 3) + 1;
  dbuf = mmap((void *)0x0,fix._44_4_ * var._4_4_,3,1,UiInstance._29684_4_,0);
  if (dbuf == (void *)0xffffffff) {
    LogErrorNumber(0xc);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdRead @ 0002a018  (36 bytes) */

void dLcdRead(void)

{
  __gnu_mcount_nc();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdExit @ 0002a03c  (104 bytes) */

void dLcdExit(void)

{
  __gnu_mcount_nc();
  if (2 < (int)UiInstance._29684_4_) {
    close(UiInstance._29684_4_);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdScroll @ 0002a0b0  (196 bytes) */

void dLcdScroll(void)

{
  void *__dest;
  short sVar1;
  undefined6 uVar2;
  
  uVar2 = __gnu_mcount_nc();
  sVar1 = (short)((uint6)uVar2 >> 0x20);
  __dest = (void *)uVar2;
  memmove(__dest,(void *)((int)__dest + sVar1 * 0x17),(0x80 - sVar1) * 0x17);
  memset((void *)((int)__dest + (0x80 - sVar1) * 0x17),0,sVar1 * 0x17);
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdDrawPixel @ 0002a174  (544 bytes) */

void dLcdDrawPixel(void)

{
  undefined1 *puVar1;
  uint uVar2;
  uint extraout_r2;
  undefined1 *extraout_r3;
  undefined1 *puVar3;
  uint uVar4;
  int *piVar5;
  undefined8 uVar6;
  undefined1 auStack_18 [20];
  
  piVar5 = (int *)(auStack_18 + 0x14);
  uVar6 = __gnu_mcount_nc();
  uVar4 = extraout_r2;
  puVar1 = extraout_r3;
  do {
    uVar2 = (uint)((ulonglong)uVar6 >> 0x20);
    piVar5[-2] = (int)uVar6;
    *(char *)((int)piVar5 + -9) = (char)((ulonglong)uVar6 >> 0x20);
    *(short *)(piVar5 + -3) = (short)uVar4;
    *(short *)((int)piVar5 + -0xe) = (short)puVar1;
    puVar3 = (undefined1 *)(int)*(short *)(piVar5 + -3);
    if ((((-1 < (int)puVar3) &&
         (puVar3 = (undefined1 *)(int)*(short *)(piVar5 + -3), (int)puVar3 < 0xb2)) &&
        (puVar3 = (undefined1 *)(int)*(short *)((int)piVar5 + -0xe), -1 < (int)puVar3)) &&
       (puVar3 = (undefined1 *)(int)*(short *)((int)piVar5 + -0xe), (int)puVar3 < 0x80)) {
      if (*(char *)((int)piVar5 + -9) == '\0') {
        puVar1 = (undefined1 *)
                 (piVar5[-2] +
                 (int)(*(short *)(piVar5 + -3) >> 3) + *(short *)((int)piVar5 + -0xe) * 0x17);
        uVar4 = (uint)*(byte *)(piVar5[-2] +
                               (int)(*(short *)(piVar5 + -3) >> 3) +
                               *(short *)((int)piVar5 + -0xe) * 0x17);
        uVar2 = (uint)((int)*(short *)(piVar5 + -3) >> 0x1f) >> 0x1d;
        puVar3 = (undefined1 *)
                 (uVar4 & ~(1 << ((int)(*(short *)(piVar5 + -3) % 8) & 0xffU) & 0xffU) & 0xff);
        *puVar1 = (char)puVar3;
      }
      else {
        puVar1 = (undefined1 *)
                 (piVar5[-2] +
                 (int)(*(short *)(piVar5 + -3) >> 3) + *(short *)((int)piVar5 + -0xe) * 0x17);
        uVar4 = (uint)*(byte *)(piVar5[-2] +
                               (int)(*(short *)(piVar5 + -3) >> 3) +
                               *(short *)((int)piVar5 + -0xe) * 0x17);
        uVar2 = (uint)((int)*(short *)(piVar5 + -3) >> 0x1f) >> 0x1d;
        puVar3 = (undefined1 *)(uVar4 | 1 << ((int)(*(short *)(piVar5 + -3) % 8) & 0xffU) & 0xffU);
        *puVar1 = (char)puVar3;
      }
    }
    uVar6 = CONCAT44(uVar2,puVar1);
    piVar5 = (int *)*piVar5;
    puVar1 = puVar3;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdInversePixel @ 0002a394  (304 bytes) */

void dLcdInversePixel(void)

{
  byte bVar1;
  byte *pbVar2;
  uint extraout_r2;
  uint uVar3;
  int *piVar4;
  undefined8 uVar5;
  undefined1 local_10 [12];
  
  piVar4 = (int *)(local_10 + 0xc);
  uVar5 = __gnu_mcount_nc();
  uVar3 = extraout_r2;
  do {
    piVar4[-2] = (int)uVar5;
    *(short *)((int)piVar4 + -10) = (short)((ulonglong)uVar5 >> 0x20);
    *(short *)(piVar4 + -3) = (short)uVar3;
    if ((((-1 < *(short *)((int)piVar4 + -10)) && (*(short *)((int)piVar4 + -10) < 0xb2)) &&
        (-1 < *(short *)(piVar4 + -3))) && (*(short *)(piVar4 + -3) < 0x80)) {
      pbVar2 = (byte *)(piVar4[-2] +
                       (int)(*(short *)((int)piVar4 + -10) >> 3) + *(short *)(piVar4 + -3) * 0x17);
      bVar1 = *(byte *)(piVar4[-2] +
                       (int)(*(short *)((int)piVar4 + -10) >> 3) + *(short *)(piVar4 + -3) * 0x17);
      uVar3 = (uint)bVar1;
      uVar5 = CONCAT44((uint)((int)*(short *)((int)piVar4 + -10) >> 0x1f) >> 0x1d,pbVar2);
      *pbVar2 = bVar1 ^ (byte)(1 << ((int)(*(short *)((int)piVar4 + -10) % 8) & 0xffU));
    }
    piVar4 = (int *)*piVar4;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdReadPixel @ 0002a4c4  (260 bytes) */

void dLcdReadPixel(void)

{
  uint uVar1;
  int extraout_r2;
  int iVar2;
  int *piVar3;
  undefined8 uVar4;
  undefined1 local_18 [20];
  
  piVar3 = (int *)(local_18 + 0x14);
  uVar4 = __gnu_mcount_nc();
  iVar2 = extraout_r2;
  do {
    uVar1 = (uint)((ulonglong)uVar4 >> 0x20);
    piVar3[-4] = (int)uVar4;
    *(short *)((int)piVar3 + -0x12) = (short)((ulonglong)uVar4 >> 0x20);
    *(short *)(piVar3 + -5) = (short)iVar2;
    *(undefined1 *)((int)piVar3 + -5) = 0;
    if ((((-1 < *(short *)((int)piVar3 + -0x12)) && (*(short *)((int)piVar3 + -0x12) < 0xb2)) &&
        (-1 < *(short *)(piVar3 + -5))) && (*(short *)(piVar3 + -5) < 0x80)) {
      iVar2 = (int)*(short *)((int)piVar3 + -0x12);
      uVar1 = (uint)(iVar2 >> 0x1f) >> 0x1d;
      if (((int)(uint)*(byte *)(piVar3[-4] +
                               (int)(*(short *)((int)piVar3 + -0x12) >> 3) +
                               *(short *)(piVar3 + -5) * 0x17) >>
           ((int)(*(short *)((int)piVar3 + -0x12) % 8) & 0xffU) & 1U) != 0) {
        *(undefined1 *)((int)piVar3 + -5) = 1;
      }
    }
    uVar4 = CONCAT44(uVar1,(int)*(char *)((int)piVar3 + -5));
    piVar3 = (int *)*piVar3;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdDrawLine @ 0002a5c8  (424 bytes) */

void dLcdDrawLine(void)

{
  int iVar1;
  undefined4 uVar2;
  char extraout_r1;
  short extraout_r2;
  short extraout_r3;
  short in_stack_00000000;
  short in_stack_00000004;
  short local_2a;
  short local_28;
  int local_1c;
  int local_18;
  short local_14;
  short local_12;
  int local_10;
  
  uVar2 = __gnu_mcount_nc();
  if (extraout_r2 < in_stack_00000000) {
    local_1c = (int)in_stack_00000000 - (int)extraout_r2;
    local_14 = 1;
  }
  else {
    local_1c = (int)extraout_r2 - (int)in_stack_00000000;
    local_14 = -1;
  }
  if (extraout_r3 < in_stack_00000004) {
    local_18 = (int)in_stack_00000004 - (int)extraout_r3;
    local_12 = 1;
  }
  else {
    local_18 = (int)extraout_r3 - (int)in_stack_00000004;
    local_12 = -1;
  }
  local_10 = local_1c - local_18;
  dLcdDrawPixel(uVar2,(int)extraout_r1,(int)extraout_r2,(int)extraout_r3);
  local_2a = extraout_r3;
  local_28 = extraout_r2;
  while ((local_28 != in_stack_00000000 || (local_2a != in_stack_00000004))) {
    iVar1 = local_10 << 1;
    if (-local_18 < iVar1) {
      local_10 = local_10 - local_18;
      local_28 = local_28 + local_14;
    }
    if (iVar1 < local_1c) {
      local_10 = local_10 + local_1c;
      local_2a = local_2a + local_12;
    }
    dLcdDrawPixel(uVar2,(int)extraout_r1,(int)local_28,(int)local_2a);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdDrawDotLine @ 0002a770  (728 bytes) */

void dLcdDrawDotLine(void)

{
  int iVar1;
  undefined4 uVar2;
  byte extraout_r1;
  short extraout_r2;
  short extraout_r3;
  short in_stack_00000000;
  short in_stack_00000004;
  short in_stack_00000008;
  short in_stack_0000000c;
  short local_2a;
  short local_28;
  int local_20;
  int local_1c;
  short local_18;
  short local_16;
  int local_14;
  short local_a;
  
  uVar2 = __gnu_mcount_nc();
  if ((extraout_r2 == in_stack_00000000) || (extraout_r3 == in_stack_00000004)) {
    if (in_stack_00000008 < 0) {
      in_stack_00000008 = 0;
    }
    if (0xff < in_stack_00000008) {
      in_stack_00000008 = 0xff;
    }
    if (in_stack_0000000c < 0) {
      in_stack_0000000c = 0;
    }
    if (0xff < in_stack_0000000c) {
      in_stack_0000000c = 0xff;
    }
    if (extraout_r2 < in_stack_00000000) {
      local_20 = (int)in_stack_00000000 - (int)extraout_r2;
      local_18 = 1;
    }
    else {
      local_20 = (int)extraout_r2 - (int)in_stack_00000000;
      local_18 = -1;
    }
    if (extraout_r3 < in_stack_00000004) {
      local_1c = (int)in_stack_00000004 - (int)extraout_r3;
      local_16 = 1;
    }
    else {
      local_1c = (int)extraout_r3 - (int)in_stack_00000004;
      local_16 = -1;
    }
    local_14 = local_20 - local_1c;
    dLcdDrawPixel(uVar2,(int)(char)extraout_r1,(int)extraout_r2,(int)extraout_r3);
    local_a = 1;
    local_2a = extraout_r3;
    local_28 = extraout_r2;
    while ((local_28 != in_stack_00000000 || (local_2a != in_stack_00000004))) {
      iVar1 = local_14 << 1;
      if (-local_1c < iVar1) {
        local_14 = local_14 - local_1c;
        local_28 = local_28 + local_18;
      }
      if (iVar1 < local_20) {
        local_14 = local_14 + local_20;
        local_2a = local_2a + local_16;
      }
      if ((int)local_a < (int)in_stack_00000008 + (int)in_stack_0000000c) {
        if (local_a < in_stack_00000008) {
          dLcdDrawPixel(uVar2,(int)(char)extraout_r1,(int)local_28,(int)local_2a);
        }
        else {
          dLcdDrawPixel(uVar2,(int)((1 - (uint)extraout_r1) * 0x1000000) >> 0x18,(int)local_28,
                        (int)local_2a);
        }
      }
      local_a = local_a + 1;
      if ((int)in_stack_00000008 + (int)in_stack_0000000c <= (int)local_a) {
        local_a = 0;
      }
    }
  }
  else {
    dLcdDrawLine(uVar2,(int)(char)extraout_r1,(int)extraout_r2,(int)extraout_r3,
                 (int)in_stack_00000000,(int)in_stack_00000004);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdPlotPoints @ 0002aa48  (724 bytes) */

void dLcdPlotPoints(void)

{
  undefined4 uVar1;
  char extraout_r1;
  ushort extraout_r2;
  ushort extraout_r3;
  ushort in_stack_00000000;
  ushort in_stack_00000004;
  
  uVar1 = __gnu_mcount_nc();
  dLcdDrawPixel(uVar1,(int)extraout_r1,
                (int)(((uint)extraout_r2 + (uint)in_stack_00000000) * 0x10000) >> 0x10,
                (int)(((uint)extraout_r3 + (uint)in_stack_00000004) * 0x10000) >> 0x10);
  dLcdDrawPixel(uVar1,(int)extraout_r1,
                (int)(((uint)extraout_r2 - (uint)in_stack_00000000) * 0x10000) >> 0x10,
                (int)(((uint)extraout_r3 + (uint)in_stack_00000004) * 0x10000) >> 0x10);
  dLcdDrawPixel(uVar1,(int)extraout_r1,
                (int)(((uint)extraout_r2 + (uint)in_stack_00000000) * 0x10000) >> 0x10,
                (int)(((uint)extraout_r3 - (uint)in_stack_00000004) * 0x10000) >> 0x10);
  dLcdDrawPixel(uVar1,(int)extraout_r1,
                (int)(((uint)extraout_r2 - (uint)in_stack_00000000) * 0x10000) >> 0x10,
                (int)(((uint)extraout_r3 - (uint)in_stack_00000004) * 0x10000) >> 0x10);
  dLcdDrawPixel(uVar1,(int)extraout_r1,
                (int)(((uint)extraout_r2 + (uint)in_stack_00000004) * 0x10000) >> 0x10,
                (int)(((uint)extraout_r3 + (uint)in_stack_00000000) * 0x10000) >> 0x10);
  dLcdDrawPixel(uVar1,(int)extraout_r1,
                (int)(((uint)extraout_r2 - (uint)in_stack_00000004) * 0x10000) >> 0x10,
                (int)(((uint)extraout_r3 + (uint)in_stack_00000000) * 0x10000) >> 0x10);
  dLcdDrawPixel(uVar1,(int)extraout_r1,
                (int)(((uint)extraout_r2 + (uint)in_stack_00000004) * 0x10000) >> 0x10,
                (int)(((uint)extraout_r3 - (uint)in_stack_00000000) * 0x10000) >> 0x10);
  dLcdDrawPixel(uVar1,(int)extraout_r1,
                (int)(((uint)extraout_r2 - (uint)in_stack_00000004) * 0x10000) >> 0x10,
                (int)(((uint)extraout_r3 - (uint)in_stack_00000000) * 0x10000) >> 0x10);
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdDrawCircle @ 0002ad1c  (372 bytes) */

void dLcdDrawCircle(void)

{
  undefined4 uVar1;
  char extraout_r1;
  short extraout_r2;
  short extraout_r3;
  short in_stack_00000000;
  int local_1c;
  int local_18;
  int local_14;
  
  uVar1 = __gnu_mcount_nc();
  local_18 = (int)in_stack_00000000;
  local_14 = in_stack_00000000 * -2 + 3;
  for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
    dLcdPlotPoints(uVar1,(int)extraout_r1,(int)extraout_r2,(int)extraout_r3,(int)(short)local_1c,
                   (int)(short)local_18);
    if (local_14 < 0) {
      local_14 = local_1c * 4 + local_14 + 6;
    }
    else {
      local_14 = (local_1c - local_18) * 4 + local_14 + 10;
      local_18 = local_18 + -1;
    }
  }
  dLcdPlotPoints(uVar1,(int)extraout_r1,(int)extraout_r2,(int)extraout_r3,(int)(short)local_1c,
                 (int)(short)local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdGetFontWidth @ 0002ae90  (96 bytes) */

void dLcdGetFontWidth(void)

{
  undefined2 uVar1;
  int *piVar2;
  undefined1 auStack_10 [12];
  
  piVar2 = (int *)(auStack_10 + 0xc);
  uVar1 = __gnu_mcount_nc();
  do {
    *(char *)((int)piVar2 + -5) = (char)uVar1;
    uVar1 = *(undefined2 *)(&DAT_0003b84e + *(char *)((int)piVar2 + -5) * 0xc);
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdGetFontHeight @ 0002aef8  (96 bytes) */

void dLcdGetFontHeight(void)

{
  undefined2 uVar1;
  int *piVar2;
  undefined1 auStack_10 [12];
  
  piVar2 = (int *)(auStack_10 + 0xc);
  uVar1 = __gnu_mcount_nc();
  do {
    *(char *)((int)piVar2 + -5) = (char)uVar1;
    uVar1 = *(undefined2 *)(&DAT_0003b84c + *(char *)((int)piVar2 + -5) * 0xc);
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdDrawChar @ 0002af60  (2448 bytes) */

void dLcdDrawChar(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  int iVar4;
  char extraout_r1;
  short extraout_r1_00;
  ushort extraout_r2;
  short extraout_r3;
  int iVar5;
  int iVar6;
  char in_stack_00000000;
  char in_stack_00000004;
  short local_2a;
  short local_1a;
  short local_18;
  ushort local_16;
  byte local_13;
  short local_12;
  short local_10;
  short local_e;
  ushort local_c;
  
  iVar4 = __gnu_mcount_nc();
  uVar2 = *(ushort *)(&DAT_0003b84e + in_stack_00000000 * 0xc);
  local_1a = *(short *)(&DAT_0003b84c + in_stack_00000000 * 0xc);
  if (((char)(&DAT_0003b852)[in_stack_00000000 * 0xc] <= in_stack_00000004) &&
     (in_stack_00000004 <= (char)(&DAT_0003b853)[in_stack_00000000 * 0xc])) {
    cVar1 = (&DAT_0003b852)[in_stack_00000000 * 0xc];
    __aeabi_idivmod((int)(char)(in_stack_00000004 - cVar1),
                    (int)*(short *)(&DAT_0003b850 + in_stack_00000000 * 0xc));
    iVar5 = (short)uVar2 + 7;
    if (iVar5 < 0) {
      iVar5 = (short)uVar2 + 0xe;
    }
    sVar3 = __aeabi_idiv((int)(char)(in_stack_00000004 - cVar1),
                         (int)*(short *)(&DAT_0003b850 + in_stack_00000000 * 0xc));
    iVar6 = (short)uVar2 + 7;
    if (iVar6 < 0) {
      iVar6 = (short)uVar2 + 0xe;
    }
    local_18 = local_1a * (short)(iVar6 >> 3) * sVar3 *
               *(short *)(&DAT_0003b850 + in_stack_00000000 * 0xc) +
               extraout_r1_00 * (short)(iVar5 >> 3);
    if (((uVar2 & 7) == 0) && ((extraout_r2 & 7) == 0)) {
      local_16 = ((short)(((short)extraout_r2 >> 3) << 3) >> 3) + extraout_r3 * 0x17;
      if (extraout_r1 == '\0') {
        for (; local_1a != 0; local_1a = local_1a + -1) {
          local_12 = 0;
          do {
            if (local_16 < 0xb80) {
              *(byte *)(iVar4 + (int)(short)local_16 + (int)local_12) =
                   ~*(byte *)(*(int *)(&FontInfo + in_stack_00000000 * 0xc) +
                             (int)local_18 + (int)local_12);
            }
            local_12 = local_12 + 1;
            iVar5 = (int)(short)uVar2;
            if (iVar5 < 0) {
              iVar5 = iVar5 + 7;
            }
          } while (local_12 < (short)(iVar5 >> 3));
          iVar5 = (int)(short)uVar2 * (int)*(short *)(&DAT_0003b850 + in_stack_00000000 * 0xc);
          if (iVar5 < 0) {
            iVar5 = iVar5 + 7;
          }
          local_18 = (short)(iVar5 >> 3) + local_18;
          local_16 = local_16 + 0x17;
        }
      }
      else {
        for (; local_1a != 0; local_1a = local_1a + -1) {
          local_12 = 0;
          do {
            if (local_16 < 0xb80) {
              *(undefined1 *)(iVar4 + (int)(short)local_16 + (int)local_12) =
                   *(undefined1 *)
                    (*(int *)(&FontInfo + in_stack_00000000 * 0xc) + (int)local_18 + (int)local_12);
            }
            local_12 = local_12 + 1;
            iVar5 = (int)(short)uVar2;
            if (iVar5 < 0) {
              iVar5 = iVar5 + 7;
            }
          } while (local_12 < (short)(iVar5 >> 3));
          iVar5 = (int)(short)uVar2 * (int)*(short *)(&DAT_0003b850 + in_stack_00000000 * 0xc);
          if (iVar5 < 0) {
            iVar5 = iVar5 + 7;
          }
          local_18 = (short)(iVar5 >> 3) + local_18;
          local_16 = local_16 + 0x17;
        }
      }
    }
    else {
      local_2a = extraout_r3;
      if (extraout_r1 == '\0') {
        for (local_e = 0; local_e < local_1a; local_e = local_e + 1) {
          local_10 = 0;
          local_c = extraout_r2;
          while( true ) {
            iVar5 = (short)uVar2 + 7;
            if (iVar5 < 0) {
              iVar5 = (short)uVar2 + 0xe;
            }
            if (iVar5 >> 3 <= (int)local_10) break;
            local_13 = *(byte *)(*(int *)(&FontInfo + in_stack_00000000 * 0xc) +
                                (int)local_18 + (int)local_10);
            local_12 = 0;
            for (; (local_12 < 8 && ((short)local_c < (short)(extraout_r2 + uVar2)));
                local_c = local_c + 1) {
              if ((local_13 & 1) == 0) {
                dLcdDrawPixel(iVar4,1,(int)(short)local_c,(int)local_2a);
              }
              else {
                dLcdDrawPixel(iVar4,0,(int)(short)local_c,(int)local_2a);
              }
              local_13 = local_13 >> 1;
              local_12 = local_12 + 1;
            }
            local_10 = local_10 + 1;
          }
          local_2a = local_2a + 1;
          iVar5 = (short)uVar2 + 7;
          if (iVar5 < 0) {
            iVar5 = (short)uVar2 + 0xe;
          }
          local_18 = (short)(iVar5 >> 3) * *(short *)(&DAT_0003b850 + in_stack_00000000 * 0xc) +
                     local_18;
        }
      }
      else {
        for (local_e = 0; local_e < local_1a; local_e = local_e + 1) {
          local_10 = 0;
          local_c = extraout_r2;
          while( true ) {
            iVar5 = (short)uVar2 + 7;
            if (iVar5 < 0) {
              iVar5 = (short)uVar2 + 0xe;
            }
            if (iVar5 >> 3 <= (int)local_10) break;
            local_13 = *(byte *)(*(int *)(&FontInfo + in_stack_00000000 * 0xc) +
                                (int)local_18 + (int)local_10);
            local_12 = 0;
            for (; (local_12 < 8 && ((short)local_c < (short)(extraout_r2 + uVar2)));
                local_c = local_c + 1) {
              if ((local_13 & 1) == 0) {
                dLcdDrawPixel(iVar4,0,(int)(short)local_c,(int)local_2a);
              }
              else {
                dLcdDrawPixel(iVar4,1,(int)(short)local_c,(int)local_2a);
              }
              local_13 = local_13 >> 1;
              local_12 = local_12 + 1;
            }
            local_10 = local_10 + 1;
          }
          local_2a = local_2a + 1;
          iVar5 = (short)uVar2 + 7;
          if (iVar5 < 0) {
            iVar5 = (short)uVar2 + 0xe;
          }
          local_18 = (short)(iVar5 >> 3) * *(short *)(&DAT_0003b850 + in_stack_00000000 * 0xc) +
                     local_18;
        }
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdDrawText @ 0002b8fc  (292 bytes) */

void dLcdDrawText(void)

{
  undefined4 uVar1;
  char extraout_r1;
  short extraout_r2;
  short extraout_r3;
  char in_stack_00000000;
  char *in_stack_00000004;
  short local_10;
  
  uVar1 = __gnu_mcount_nc();
  local_10 = extraout_r2;
  for (; *in_stack_00000004 != '\0'; in_stack_00000004 = in_stack_00000004 + 1) {
    if ((int)local_10 < 0xb2 - *(short *)(&DAT_0003b84e + in_stack_00000000 * 0xc)) {
      dLcdDrawChar(uVar1,(int)extraout_r1,(int)local_10,(int)extraout_r3,(int)in_stack_00000000,
                   (int)*in_stack_00000004);
      local_10 = *(short *)(&DAT_0003b84e + in_stack_00000000 * 0xc) + local_10;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdGetIconBits @ 0002ba28  (96 bytes) */

void dLcdGetIconBits(void)

{
  undefined4 uVar1;
  int *piVar2;
  undefined1 auStack_18 [20];
  
  piVar2 = (int *)(auStack_18 + 0x14);
  uVar1 = __gnu_mcount_nc();
  do {
    *(char *)((int)piVar2 + -0xd) = (char)uVar1;
    piVar2[-2] = *(undefined4 *)(IconInfo + *(char *)((int)piVar2 + -0xd) * 0xc);
    uVar1 = piVar2[-2];
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdGetIconWidth @ 0002ba90  (104 bytes) */

void dLcdGetIconWidth(void)

{
  undefined2 uVar1;
  int *piVar2;
  undefined1 auStack_10 [12];
  
  piVar2 = (int *)(auStack_10 + 0xc);
  uVar1 = __gnu_mcount_nc();
  do {
    *(char *)((int)piVar2 + -5) = (char)uVar1;
    uVar1 = *(undefined2 *)(IconInfo + *(char *)((int)piVar2 + -5) * 0xc + 8);
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdGetIconHeight @ 0002bb00  (96 bytes) */

void dLcdGetIconHeight(void)

{
  undefined2 uVar1;
  int *piVar2;
  undefined1 auStack_10 [12];
  
  piVar2 = (int *)(auStack_10 + 0xc);
  uVar1 = __gnu_mcount_nc();
  do {
    *(char *)((int)piVar2 + -5) = (char)uVar1;
    uVar1 = *(undefined2 *)(IconInfo + *(char *)((int)piVar2 + -5) * 0xc + 6);
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdGetNoOfIcons @ 0002bb68  (164 bytes) */

int dLcdGetNoOfIcons(void)

{
  char cVar1;
  short sVar2;
  
  cVar1 = __gnu_mcount_nc();
  sVar2 = __aeabi_idiv((int)*(short *)(IconInfo + cVar1 * 0xc + 4),
                       (int)*(short *)(IconInfo + cVar1 * 0xc + 6));
  return (int)sVar2;
}



/* ---------------------------------------------------------------- */
/* dLcdDrawPicture @ 0002bc14  (652 bytes) */

void dLcdDrawPicture(void)

{
  byte *pbVar1;
  uint extraout_r2;
  uint uVar2;
  undefined4 extraout_r3;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined8 uVar6;
  undefined1 auStack_20 [28];
  
  piVar5 = (int *)(auStack_20 + 0x1c);
  uVar6 = __gnu_mcount_nc();
  uVar2 = extraout_r2;
  uVar4 = extraout_r3;
  do {
    piVar5[-4] = (int)uVar6;
    *(char *)((int)piVar5 + -0x11) = (char)((ulonglong)uVar6 >> 0x20);
    *(short *)(piVar5 + -5) = (short)uVar2;
    *(short *)((int)piVar5 + -0x16) = (short)uVar4;
    *(undefined2 *)((int)piVar5 + -10) = 0;
    *(short *)(piVar5 + -5) = (*(short *)(piVar5 + -5) >> 3) << 3;
    pbVar1 = (byte *)((int)*(short *)(piVar5 + -5) >> 3 & 0xffff);
    uVar2 = (uint)*(short *)((int)piVar5 + -0x16);
    *(short *)(piVar5 + -2) =
         (short)((int)*(short *)(piVar5 + -5) >> 3) + *(short *)((int)piVar5 + -0x16) * 0x17;
    if (*(char *)((int)piVar5 + -0x11) == '\0') {
      while (*(short *)(piVar5 + 2) != 0) {
        *(undefined2 *)((int)piVar5 + -6) = 0;
        while( true ) {
          iVar3 = (int)*(short *)(piVar5 + 1);
          if (iVar3 < 0) {
            iVar3 = iVar3 + 7;
          }
          if ((short)(iVar3 >> 3) <= *(short *)((int)piVar5 + -6)) break;
          pbVar1 = (byte *)(piVar5[-4] +
                           (int)*(short *)(piVar5 + -2) + (int)*(short *)((int)piVar5 + -6));
          *pbVar1 = ~*(byte *)(piVar5[3] +
                              (int)*(short *)((int)piVar5 + -10) + (int)*(short *)((int)piVar5 + -6)
                              );
          *(short *)((int)piVar5 + -6) = *(short *)((int)piVar5 + -6) + 1;
        }
        iVar3 = (int)*(short *)(piVar5 + 1);
        if (iVar3 < 0) {
          iVar3 = iVar3 + 7;
        }
        uVar2 = iVar3 >> 3 & 0xffff;
        *(short *)((int)piVar5 + -10) = (short)(iVar3 >> 3) + *(short *)((int)piVar5 + -10);
        *(short *)(piVar5 + -2) = *(short *)(piVar5 + -2) + 0x17;
        *(short *)(piVar5 + 2) = *(short *)(piVar5 + 2) + -1;
      }
    }
    else {
      while (*(short *)(piVar5 + 2) != 0) {
        *(undefined2 *)((int)piVar5 + -6) = 0;
        while( true ) {
          iVar3 = (int)*(short *)(piVar5 + 1);
          if (iVar3 < 0) {
            iVar3 = iVar3 + 7;
          }
          if ((short)(iVar3 >> 3) <= *(short *)((int)piVar5 + -6)) break;
          pbVar1 = (byte *)(piVar5[-4] +
                           (int)*(short *)(piVar5 + -2) + (int)*(short *)((int)piVar5 + -6));
          *pbVar1 = *(byte *)(piVar5[3] +
                             (int)*(short *)((int)piVar5 + -10) + (int)*(short *)((int)piVar5 + -6))
          ;
          *(short *)((int)piVar5 + -6) = *(short *)((int)piVar5 + -6) + 1;
        }
        iVar3 = (int)*(short *)(piVar5 + 1);
        if (iVar3 < 0) {
          iVar3 = iVar3 + 7;
        }
        uVar2 = iVar3 >> 3 & 0xffff;
        *(short *)((int)piVar5 + -10) = (short)(iVar3 >> 3) + *(short *)((int)piVar5 + -10);
        *(short *)(piVar5 + -2) = *(short *)(piVar5 + -2) + 0x17;
        *(short *)(piVar5 + 2) = *(short *)(piVar5 + 2) + -1;
      }
    }
    uVar6 = CONCAT44(pbVar1,uVar4);
    uVar4 = 0;
    piVar5 = (int *)*piVar5;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdDrawIcon @ 0002bea0  (300 bytes) */

void dLcdDrawIcon(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  undefined4 uVar4;
  int iVar5;
  char extraout_r1;
  short extraout_r2;
  short extraout_r3;
  int iVar6;
  char in_stack_00000000;
  char in_stack_00000004;
  
  uVar4 = __gnu_mcount_nc();
  sVar1 = dLcdGetIconHeight((int)in_stack_00000000);
  sVar2 = dLcdGetIconWidth((int)in_stack_00000000);
  if (-1 < in_stack_00000004) {
    sVar3 = dLcdGetNoOfIcons((int)in_stack_00000000);
    if (in_stack_00000004 <= sVar3) {
      iVar5 = dLcdGetIconBits((int)in_stack_00000000);
      iVar6 = (int)sVar2 * (int)in_stack_00000004 * (int)sVar1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + 7;
      }
      dLcdDrawPicture(uVar4,(int)extraout_r1,(int)extraout_r2,(int)extraout_r3,(int)sVar2,(int)sVar1
                      ,iVar5 + (short)(iVar6 >> 3));
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdGetBitmapSize @ 0002bfcc  (124 bytes) */

void dLcdGetBitmapSize(void)

{
  undefined2 *extraout_r2;
  undefined2 *puVar1;
  int *piVar2;
  undefined8 uVar3;
  undefined1 auStack_18 [20];
  
  piVar2 = (int *)(auStack_18 + 0x14);
  uVar3 = __gnu_mcount_nc();
  puVar1 = extraout_r2;
  do {
    piVar2[-2] = (int)uVar3;
    piVar2[-3] = (int)((ulonglong)uVar3 >> 0x20);
    piVar2[-4] = (int)puVar1;
    *(undefined2 *)piVar2[-3] = 0;
    puVar1 = (undefined2 *)piVar2[-4];
    *puVar1 = 0;
    if (piVar2[-2] != 0) {
      *(ushort *)piVar2[-3] = (ushort)*(byte *)piVar2[-2];
      puVar1 = (undefined2 *)(uint)*(byte *)(piVar2[-2] + 1);
      *(ushort *)piVar2[-4] = (ushort)*(byte *)(piVar2[-2] + 1);
    }
    piVar2 = (int *)*piVar2;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* dLcdDrawBitmap @ 0002c048  (1688 bytes) */

/* WARNING: Removing unreachable block (ram,0x0002c650) */
/* WARNING: Removing unreachable block (ram,0x0002c514) */
/* WARNING: Removing unreachable block (ram,0x0002c680) */
/* WARNING: Removing unreachable block (ram,0x0002c258) */
/* WARNING: Removing unreachable block (ram,0x0002c544) */
/* WARNING: Removing unreachable block (ram,0x0002c3bc) */

void dLcdDrawBitmap(void)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  char extraout_r1;
  ushort extraout_r2;
  short extraout_r3;
  ushort uVar4;
  int iVar5;
  byte *in_stack_00000000;
  short local_32;
  ushort local_30;
  ushort local_20;
  short local_1e;
  byte local_15;
  short local_14;
  ushort local_12;
  short local_10;
  ushort local_e;
  short local_a;
  
  iVar3 = __gnu_mcount_nc();
  local_30 = extraout_r2;
  if ((short)extraout_r2 < 0) {
    local_30 = 0;
  }
  local_32 = extraout_r3;
  if (extraout_r3 < 0) {
    local_32 = 0;
  }
  if (in_stack_00000000 != (byte *)0x0) {
    uVar2 = (ushort)*in_stack_00000000;
    local_20 = (ushort)in_stack_00000000[1];
    if (((local_30 & 7) == 0) && ((*in_stack_00000000 & 7) == 0)) {
      local_1e = 0;
      local_a = ((short)local_30 >> 3) + local_32 * 0x17;
      sVar1 = (short)uVar2 >> 3;
      if (extraout_r1 == '\0') {
        for (; local_20 != 0; local_20 = local_20 - 1) {
          local_12 = local_30;
          for (local_14 = 0; local_14 < sVar1; local_14 = local_14 + 1) {
            if ((((int)local_a + (int)local_14 < 0xb80) && ((short)local_12 < 0xb2)) &&
               (-1 < (short)local_12)) {
              *(byte *)(iVar3 + (int)local_a + (int)local_14) =
                   ~in_stack_00000000[(int)local_1e + (int)local_14 + 2];
            }
            local_12 = local_12 + 8;
          }
          local_1e = sVar1 + local_1e;
          local_a = local_a + 0x17;
        }
      }
      else {
        for (; local_20 != 0; local_20 = local_20 - 1) {
          local_12 = local_30;
          for (local_14 = 0; local_14 < sVar1; local_14 = local_14 + 1) {
            if ((((int)local_a + (int)local_14 < 0xb80) && ((short)local_12 < 0xb2)) &&
               (-1 < (short)local_12)) {
              *(byte *)(iVar3 + (int)local_a + (int)local_14) =
                   in_stack_00000000[(int)local_1e + (int)local_14 + 2];
            }
            local_12 = local_12 + 8;
          }
          local_1e = sVar1 + local_1e;
          local_a = local_a + 0x17;
        }
      }
    }
    else {
      uVar4 = uVar2 + 7 & 0xfff8;
      sVar1 = (short)(uVar2 + 7) >> 3;
      if (extraout_r1 == '\0') {
        for (local_10 = 0; local_10 < (short)local_20; local_10 = local_10 + 1) {
          iVar5 = (int)local_10 * (int)(short)uVar4;
          if (iVar5 < 0) {
            iVar5 = iVar5 + 7;
          }
          local_e = local_30;
          for (local_12 = 0; (short)local_12 < sVar1; local_12 = local_12 + 1) {
            local_15 = in_stack_00000000[(int)(short)(iVar5 >> 3) + (int)(short)local_12 + 2];
            local_14 = 0;
            for (; (local_14 < 8 && ((short)local_e < (short)(local_30 + uVar2)));
                local_e = local_e + 1) {
              if ((local_15 & 1) == 0) {
                dLcdDrawPixel(iVar3,1,(int)(short)local_e,(int)local_32);
              }
              else {
                dLcdDrawPixel(iVar3,0,(int)(short)local_e,(int)local_32);
              }
              local_15 = local_15 >> 1;
              local_14 = local_14 + 1;
            }
          }
          local_32 = local_32 + 1;
        }
      }
      else {
        for (local_10 = 0; local_10 < (short)local_20; local_10 = local_10 + 1) {
          iVar5 = (int)local_10 * (int)(short)uVar4;
          if (iVar5 < 0) {
            iVar5 = iVar5 + 7;
          }
          local_e = local_30;
          for (local_12 = 0; (short)local_12 < sVar1; local_12 = local_12 + 1) {
            local_15 = in_stack_00000000[(int)(short)(iVar5 >> 3) + (int)(short)local_12 + 2];
            local_14 = 0;
            for (; (local_14 < 8 && ((short)local_e < (short)(local_30 + uVar2)));
                local_e = local_e + 1) {
              if ((local_15 & 1) == 0) {
                dLcdDrawPixel(iVar3,0,(int)(short)local_e,(int)local_32);
              }
              else {
                dLcdDrawPixel(iVar3,1,(int)(short)local_e,(int)local_32);
              }
              local_15 = local_15 >> 1;
              local_14 = local_14 + 1;
            }
          }
          local_32 = local_32 + 1;
        }
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdRect @ 0002c6e4  (484 bytes) */

void dLcdRect(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined4 uVar3;
  char extraout_r1;
  ushort extraout_r2;
  ushort extraout_r3;
  short in_stack_00000000;
  short in_stack_00000004;
  
  uVar3 = __gnu_mcount_nc();
  uVar1 = in_stack_00000000 - 1;
  uVar2 = in_stack_00000004 - 1;
  dLcdDrawLine(uVar3,(int)extraout_r1,(int)(short)extraout_r2,(int)(short)extraout_r3,
               (int)(((uint)extraout_r2 + (uint)uVar1) * 0x10000) >> 0x10,(int)(short)extraout_r3);
  dLcdDrawLine(uVar3,(int)extraout_r1,(int)(((uint)extraout_r2 + (uint)uVar1) * 0x10000) >> 0x10,
               (int)(short)extraout_r3,(int)(((uint)extraout_r2 + (uint)uVar1) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 + (uint)uVar2) * 0x10000) >> 0x10);
  dLcdDrawLine(uVar3,(int)extraout_r1,(int)(((uint)extraout_r2 + (uint)uVar1) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 + (uint)uVar2) * 0x10000) >> 0x10,(int)(short)extraout_r2,
               (int)(((uint)extraout_r3 + (uint)uVar2) * 0x10000) >> 0x10);
  dLcdDrawLine(uVar3,(int)extraout_r1,(int)(short)extraout_r2,
               (int)(((uint)extraout_r3 + (uint)uVar2) * 0x10000) >> 0x10,(int)(short)extraout_r2,
               (int)(short)extraout_r3);
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdFillRect @ 0002c8c8  (208 bytes) */

void dLcdFillRect(void)

{
  undefined4 uVar1;
  char extraout_r1;
  short extraout_r2;
  short extraout_r3;
  short in_stack_00000000;
  short in_stack_00000004;
  short local_1a;
  short local_18;
  
  uVar1 = __gnu_mcount_nc();
  for (local_1a = extraout_r3; local_1a < (short)(extraout_r3 + in_stack_00000004);
      local_1a = local_1a + 1) {
    for (local_18 = extraout_r2; local_18 < (short)(extraout_r2 + in_stack_00000000);
        local_18 = local_18 + 1) {
      dLcdDrawPixel(uVar1,(int)extraout_r1,(int)local_18,(int)local_1a);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdInverseRect @ 0002c998  (192 bytes) */

void dLcdInverseRect(void)

{
  short sVar1;
  short extraout_r2;
  short extraout_r3;
  undefined6 uVar2;
  short in_stack_00000000;
  short local_18;
  short local_16;
  
  uVar2 = __gnu_mcount_nc();
  sVar1 = (short)((uint6)uVar2 >> 0x20);
  for (local_18 = extraout_r2; local_18 < (short)(extraout_r2 + in_stack_00000000);
      local_18 = local_18 + 1) {
    for (local_16 = sVar1; local_16 < (short)(sVar1 + extraout_r3); local_16 = local_16 + 1) {
      dLcdInversePixel((int)uVar2,(int)local_16,(int)local_18);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdPlotLines @ 0002ca58  (692 bytes) */

void dLcdPlotLines(void)

{
  undefined4 uVar1;
  char extraout_r1;
  ushort extraout_r2;
  ushort extraout_r3;
  ushort in_stack_00000000;
  ushort in_stack_00000004;
  
  uVar1 = __gnu_mcount_nc();
  dLcdDrawLine(uVar1,(int)extraout_r1,
               (int)(((uint)extraout_r2 - (uint)in_stack_00000000) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 + (uint)in_stack_00000004) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r2 + (uint)in_stack_00000000) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 + (uint)in_stack_00000004) * 0x10000) >> 0x10);
  dLcdDrawLine(uVar1,(int)extraout_r1,
               (int)(((uint)extraout_r2 - (uint)in_stack_00000000) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 - (uint)in_stack_00000004) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r2 + (uint)in_stack_00000000) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 - (uint)in_stack_00000004) * 0x10000) >> 0x10);
  dLcdDrawLine(uVar1,(int)extraout_r1,
               (int)(((uint)extraout_r2 - (uint)in_stack_00000004) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 + (uint)in_stack_00000000) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r2 + (uint)in_stack_00000004) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 + (uint)in_stack_00000000) * 0x10000) >> 0x10);
  dLcdDrawLine(uVar1,(int)extraout_r1,
               (int)(((uint)extraout_r2 - (uint)in_stack_00000004) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 - (uint)in_stack_00000000) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r2 + (uint)in_stack_00000004) * 0x10000) >> 0x10,
               (int)(((uint)extraout_r3 - (uint)in_stack_00000000) * 0x10000) >> 0x10);
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdDrawFilledCircle @ 0002cd0c  (372 bytes) */

void dLcdDrawFilledCircle(void)

{
  undefined4 uVar1;
  char extraout_r1;
  short extraout_r2;
  short extraout_r3;
  short in_stack_00000000;
  int local_1c;
  int local_18;
  int local_14;
  
  uVar1 = __gnu_mcount_nc();
  local_18 = (int)in_stack_00000000;
  local_14 = in_stack_00000000 * -2 + 3;
  for (local_1c = 0; local_1c < local_18; local_1c = local_1c + 1) {
    dLcdPlotLines(uVar1,(int)extraout_r1,(int)extraout_r2,(int)extraout_r3,(int)(short)local_1c,
                  (int)(short)local_18);
    if (local_14 < 0) {
      local_14 = local_1c * 4 + local_14 + 6;
    }
    else {
      local_14 = (local_1c - local_18) * 4 + local_14 + 10;
      local_18 = local_18 + -1;
    }
  }
  dLcdPlotLines(uVar1,(int)extraout_r1,(int)extraout_r2,(int)extraout_r3,(int)(short)local_1c,
                (int)(short)local_18);
  return;
}



/* ---------------------------------------------------------------- */
/* dLcdCheckPixel @ 0002ce80  (180 bytes) */

undefined1 dLcdCheckPixel(void)

{
  char cVar1;
  undefined4 uVar2;
  char extraout_r1;
  short extraout_r2;
  short extraout_r3;
  undefined1 local_9;
  
  uVar2 = __gnu_mcount_nc();
  local_9 = 0;
  if ((((-1 < extraout_r2) && (extraout_r2 < 0xb2)) && (-1 < extraout_r3)) &&
     ((extraout_r3 < 0x80 &&
      (cVar1 = dLcdReadPixel(uVar2,(int)extraout_r2,(int)extraout_r3), extraout_r1 != cVar1)))) {
    local_9 = 1;
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* dLcdFlodfill @ 0002cf34  (768 bytes) */

void dLcdFlodfill(void)

{
  short sVar1;
  char cVar2;
  undefined4 uVar3;
  char extraout_r1;
  short extraout_r2;
  short extraout_r3;
  short local_c;
  short local_a;
  
  uVar3 = __gnu_mcount_nc();
  local_a = extraout_r3;
  while (cVar2 = dLcdCheckPixel(uVar3,(int)extraout_r1,(int)extraout_r2,(int)local_a),
        local_c = extraout_r2, cVar2 != '\0') {
    while (cVar2 = dLcdCheckPixel(uVar3,(int)extraout_r1,(int)local_c,(int)local_a), cVar2 != '\0')
    {
      if (local_c != extraout_r2) {
        dLcdDrawPixel(uVar3,(int)extraout_r1,(int)local_c,(int)local_a);
      }
      local_c = local_c + -1;
    }
    local_a = local_a + -1;
  }
  local_a = extraout_r3;
  while (cVar2 = dLcdCheckPixel(uVar3,(int)extraout_r1,(int)extraout_r2,(int)local_a),
        local_c = extraout_r2, cVar2 != '\0') {
    while (cVar2 = dLcdCheckPixel(uVar3,(int)extraout_r1,(int)local_c,(int)local_a), cVar2 != '\0')
    {
      if (local_c != extraout_r2) {
        dLcdDrawPixel(uVar3,(int)extraout_r1,(int)local_c,(int)local_a);
      }
      local_c = local_c + -1;
    }
    local_a = local_a + 1;
  }
  local_a = extraout_r3;
  while (cVar2 = dLcdCheckPixel(uVar3,(int)extraout_r1,(int)extraout_r2,(int)local_a),
        local_c = extraout_r2, sVar1 = extraout_r3, cVar2 != '\0') {
    while (cVar2 = dLcdCheckPixel(uVar3,(int)extraout_r1,(int)local_c,(int)local_a), cVar2 != '\0')
    {
      dLcdDrawPixel(uVar3,(int)extraout_r1,(int)local_c,(int)local_a);
      local_c = local_c + 1;
    }
    local_a = local_a + -1;
  }
  while( true ) {
    local_a = sVar1 + 1;
    cVar2 = dLcdCheckPixel(uVar3,(int)extraout_r1,(int)extraout_r2,(int)local_a);
    local_c = extraout_r2;
    if (cVar2 == '\0') break;
    while (cVar2 = dLcdCheckPixel(uVar3,(int)extraout_r1,(int)local_c,(int)local_a), sVar1 = local_a
          , cVar2 != '\0') {
      dLcdDrawPixel(uVar3,(int)extraout_r1,(int)local_c,(int)local_a);
      local_c = local_c + 1;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* dTerminalInit @ 0002d234  (496 bytes) */

undefined4 dTerminalInit(void)

{
  int iVar1;
  undefined4 local_c;
  
  __gnu_mcount_nc();
  local_c = 2;
  iVar1 = tcgetattr(0,(termios *)TerminalAttr);
  if (-1 < iVar1) {
    TerminalSavedAttr._0_4_ = TerminalAttr._0_4_;
    TerminalSavedAttr._4_4_ = TerminalAttr._4_4_;
    TerminalSavedAttr._8_4_ = TerminalAttr._8_4_;
    TerminalSavedAttr._12_4_ = TerminalAttr._12_4_;
    TerminalSavedAttr._16_4_ = TerminalAttr._16_4_;
    TerminalSavedAttr._20_4_ = TerminalAttr._20_4_;
    TerminalSavedAttr._24_4_ = TerminalAttr._24_4_;
    TerminalSavedAttr._28_4_ = TerminalAttr._28_4_;
    TerminalSavedAttr._32_4_ = TerminalAttr._32_4_;
    TerminalSavedAttr._36_4_ = TerminalAttr._36_4_;
    TerminalSavedAttr._40_4_ = TerminalAttr._40_4_;
    TerminalSavedAttr._44_4_ = TerminalAttr._44_4_;
    TerminalSavedAttr._48_4_ = TerminalAttr._48_4_;
    TerminalSavedAttr._52_4_ = TerminalAttr._52_4_;
    TerminalSavedAttr._56_4_ = TerminalAttr._56_4_;
    TerminalAttr._12_4_ = TerminalAttr._12_4_ & 0xffff7ff4 | 8;
    TerminalAttr._0_4_ = TerminalAttr._0_4_ & 0xfffffacd;
    TerminalAttr._8_4_ = TerminalAttr._8_4_ & 0xfffffecf | 0x30;
    TerminalAttr._4_4_ = TerminalAttr._4_4_ & 0xfffffffe;
    TerminalAttr._20_4_ = TerminalAttr._20_4_ & 0xffff;
    iVar1 = tcsetattr(0,0,(termios *)TerminalAttr);
    if (-1 < iVar1) {
      local_c = 0;
    }
  }
  TerminalResult = local_c;
  return local_c;
}



/* ---------------------------------------------------------------- */
/* dTerminalRead @ 0002d434  (128 bytes) */

undefined4 dTerminalRead(void)

{
  void *__buf;
  ssize_t sVar1;
  undefined4 local_10;
  
  __buf = (void *)__gnu_mcount_nc();
  local_10 = 2;
  if (TerminalResult == 0) {
    local_10 = 1;
    sVar1 = read(0,__buf,1);
    if (sVar1 == 1) {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* dTerminalWrite @ 0002d4bc  (148 bytes) */

undefined4 dTerminalWrite(void)

{
  uint uVar1;
  ushort uVar2;
  undefined6 uVar3;
  
  uVar3 = __gnu_mcount_nc();
  uVar2 = (ushort)((uint6)uVar3 >> 0x20);
  if ((TerminalResult == 0) && (uVar1 = write(1,(void *)uVar3,(uint)uVar2), uVar1 != uVar2)) {
    TerminalResult = 2;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* dTerminalExit @ 0002d558  (128 bytes) */

undefined4 dTerminalExit(void)

{
  __gnu_mcount_nc();
  if (TerminalResult == 0) {
    tcsetattr(0,2,(termios *)TerminalSavedAttr);
  }
  TerminalResult = 2;
  return 0;
}



/* ---------------------------------------------------------------- */
/* __aeabi_idiv @ 0002d5e4  (24 bytes) */

uint __aeabi_idiv(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  bool bVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  bool bVar24;
  bool bVar25;
  bool bVar26;
  bool bVar27;
  bool bVar28;
  bool bVar29;
  bool bVar30;
  bool bVar31;
  bool bVar32;
  bool bVar33;
  bool bVar34;
  bool bVar35;
  
  if (param_2 == 0) {
    bVar5 = (int)param_1 < 0;
    if (0 < (int)param_1) {
      param_1 = 0x7fffffff;
    }
    if (bVar5) {
      param_1 = 0x80000000;
    }
    uVar1 = __aeabi_ldiv0(param_1);
    return uVar1;
  }
  uVar4 = param_1 ^ param_2;
  uVar1 = param_2;
  if ((int)param_2 < 0) {
    uVar1 = -param_2;
  }
  if (uVar1 - 1 == 0) {
    if ((int)param_2 < 0) {
      param_1 = -param_1;
    }
    return param_1;
  }
  uVar3 = param_1;
  if ((int)param_1 < 0) {
    uVar3 = -param_1;
  }
  if (uVar3 <= uVar1) {
    if (uVar3 < uVar1) {
      param_1 = 0;
    }
    if (uVar3 == uVar1) {
      param_1 = (int)uVar4 >> 0x1f | 1;
    }
    return param_1;
  }
  if ((uVar1 & uVar1 - 1) == 0) {
    uVar3 = uVar3 >> (0x1fU - LZCOUNT(uVar1) & 0xff);
    if ((int)uVar4 < 0) {
      uVar3 = -uVar3;
    }
    return uVar3;
  }
  iVar2 = 0x1f - (LZCOUNT(uVar1) - LZCOUNT(uVar3));
  if (iVar2 != 0) {
                    /* WARNING: Could not recover jumptable at 0x0002d62c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(iVar2 * 0xc + 0x2d634))();
    return uVar1;
  }
  bVar5 = uVar1 << 0x1f <= uVar3;
  if (bVar5) {
    uVar3 = uVar3 + uVar1 * -0x80000000;
  }
  bVar6 = uVar1 << 0x1e <= uVar3;
  if (bVar6) {
    uVar3 = uVar3 + uVar1 * -0x40000000;
  }
  bVar7 = uVar1 << 0x1d <= uVar3;
  if (bVar7) {
    uVar3 = uVar3 + uVar1 * -0x20000000;
  }
  bVar8 = uVar1 << 0x1c <= uVar3;
  if (bVar8) {
    uVar3 = uVar3 + uVar1 * -0x10000000;
  }
  bVar9 = uVar1 << 0x1b <= uVar3;
  if (bVar9) {
    uVar3 = uVar3 + uVar1 * -0x8000000;
  }
  bVar10 = uVar1 << 0x1a <= uVar3;
  if (bVar10) {
    uVar3 = uVar3 + uVar1 * -0x4000000;
  }
  bVar11 = uVar1 << 0x19 <= uVar3;
  if (bVar11) {
    uVar3 = uVar3 + uVar1 * -0x2000000;
  }
  bVar12 = uVar1 << 0x18 <= uVar3;
  if (bVar12) {
    uVar3 = uVar3 + uVar1 * -0x1000000;
  }
  bVar13 = uVar1 << 0x17 <= uVar3;
  if (bVar13) {
    uVar3 = uVar3 + uVar1 * -0x800000;
  }
  bVar14 = uVar1 << 0x16 <= uVar3;
  if (bVar14) {
    uVar3 = uVar3 + uVar1 * -0x400000;
  }
  bVar15 = uVar1 << 0x15 <= uVar3;
  if (bVar15) {
    uVar3 = uVar3 + uVar1 * -0x200000;
  }
  bVar16 = uVar1 << 0x14 <= uVar3;
  if (bVar16) {
    uVar3 = uVar3 + uVar1 * -0x100000;
  }
  bVar17 = uVar1 << 0x13 <= uVar3;
  if (bVar17) {
    uVar3 = uVar3 + uVar1 * -0x80000;
  }
  bVar18 = uVar1 << 0x12 <= uVar3;
  if (bVar18) {
    uVar3 = uVar3 + uVar1 * -0x40000;
  }
  bVar19 = uVar1 << 0x11 <= uVar3;
  if (bVar19) {
    uVar3 = uVar3 + uVar1 * -0x20000;
  }
  bVar20 = uVar1 << 0x10 <= uVar3;
  if (bVar20) {
    uVar3 = uVar3 + uVar1 * -0x10000;
  }
  bVar21 = uVar1 << 0xf <= uVar3;
  if (bVar21) {
    uVar3 = uVar3 + uVar1 * -0x8000;
  }
  bVar22 = uVar1 << 0xe <= uVar3;
  if (bVar22) {
    uVar3 = uVar3 + uVar1 * -0x4000;
  }
  bVar23 = uVar1 << 0xd <= uVar3;
  if (bVar23) {
    uVar3 = uVar3 + uVar1 * -0x2000;
  }
  bVar24 = uVar1 << 0xc <= uVar3;
  if (bVar24) {
    uVar3 = uVar3 + uVar1 * -0x1000;
  }
  bVar25 = uVar1 << 0xb <= uVar3;
  if (bVar25) {
    uVar3 = uVar3 + uVar1 * -0x800;
  }
  bVar26 = uVar1 << 10 <= uVar3;
  if (bVar26) {
    uVar3 = uVar3 + uVar1 * -0x400;
  }
  bVar27 = uVar1 << 9 <= uVar3;
  if (bVar27) {
    uVar3 = uVar3 + uVar1 * -0x200;
  }
  bVar28 = uVar1 << 8 <= uVar3;
  if (bVar28) {
    uVar3 = uVar3 + uVar1 * -0x100;
  }
  bVar29 = uVar1 << 7 <= uVar3;
  if (bVar29) {
    uVar3 = uVar3 + uVar1 * -0x80;
  }
  bVar30 = uVar1 << 6 <= uVar3;
  if (bVar30) {
    uVar3 = uVar3 + uVar1 * -0x40;
  }
  bVar31 = uVar1 << 5 <= uVar3;
  if (bVar31) {
    uVar3 = uVar3 + uVar1 * -0x20;
  }
  bVar32 = uVar1 << 4 <= uVar3;
  if (bVar32) {
    uVar3 = uVar3 + uVar1 * -0x10;
  }
  bVar33 = uVar1 << 3 <= uVar3;
  if (bVar33) {
    uVar3 = uVar3 + uVar1 * -8;
  }
  bVar34 = uVar1 << 2 <= uVar3;
  if (bVar34) {
    uVar3 = uVar3 + uVar1 * -4;
  }
  bVar35 = uVar1 << 1 <= uVar3;
  if (bVar35) {
    uVar3 = uVar3 + uVar1 * -2;
  }
  uVar1 = (((((((((((((((((((((((((((((((uint)bVar5 * 2 + (uint)bVar6) * 2 + (uint)bVar7) * 2 +
                                     (uint)bVar8) * 2 + (uint)bVar9) * 2 + (uint)bVar10) * 2 +
                                  (uint)bVar11) * 2 + (uint)bVar12) * 2 + (uint)bVar13) * 2 +
                               (uint)bVar14) * 2 + (uint)bVar15) * 2 + (uint)bVar16) * 2 +
                            (uint)bVar17) * 2 + (uint)bVar18) * 2 + (uint)bVar19) * 2 + (uint)bVar20
                         ) * 2 + (uint)bVar21) * 2 + (uint)bVar22) * 2 + (uint)bVar23) * 2 +
                     (uint)bVar24) * 2 + (uint)bVar25) * 2 + (uint)bVar26) * 2 + (uint)bVar27) * 2 +
                 (uint)bVar28) * 2 + (uint)bVar29) * 2 + (uint)bVar30) * 2 + (uint)bVar31) * 2 +
             (uint)bVar32) * 2 + (uint)bVar33) * 2 + (uint)bVar34) * 2 + (uint)bVar35) * 2 +
          (uint)(uVar1 <= uVar3);
  if ((int)uVar4 < 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* .divsi3_nodiv0 @ 0002d5ec  (520 bytes) */

uint _divsi3_nodiv0(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool in_NG;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  bool bVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  bool bVar24;
  bool bVar25;
  bool bVar26;
  bool bVar27;
  bool bVar28;
  bool bVar29;
  bool bVar30;
  bool bVar31;
  bool bVar32;
  bool bVar33;
  bool bVar34;
  bool bVar35;
  
  uVar4 = param_1 ^ param_2;
  uVar1 = param_2;
  if (in_NG) {
    uVar1 = -param_2;
  }
  if (uVar1 - 1 == 0) {
    if ((int)param_2 < 0) {
      param_1 = -param_1;
    }
    return param_1;
  }
  uVar3 = param_1;
  if ((int)param_1 < 0) {
    uVar3 = -param_1;
  }
  if (uVar3 <= uVar1) {
    if (uVar3 < uVar1) {
      param_1 = 0;
    }
    if (uVar3 == uVar1) {
      param_1 = (int)uVar4 >> 0x1f | 1;
    }
    return param_1;
  }
  if ((uVar1 & uVar1 - 1) == 0) {
    uVar3 = uVar3 >> (0x1fU - LZCOUNT(uVar1) & 0xff);
    if ((int)uVar4 < 0) {
      uVar3 = -uVar3;
    }
    return uVar3;
  }
  iVar2 = 0x1f - (LZCOUNT(uVar1) - LZCOUNT(uVar3));
  if (iVar2 != 0) {
                    /* WARNING: Could not recover jumptable at 0x0002d62c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(iVar2 * 0xc + 0x2d634))();
    return uVar1;
  }
  bVar5 = uVar1 << 0x1f <= uVar3;
  if (bVar5) {
    uVar3 = uVar3 + uVar1 * -0x80000000;
  }
  bVar6 = uVar1 << 0x1e <= uVar3;
  if (bVar6) {
    uVar3 = uVar3 + uVar1 * -0x40000000;
  }
  bVar7 = uVar1 << 0x1d <= uVar3;
  if (bVar7) {
    uVar3 = uVar3 + uVar1 * -0x20000000;
  }
  bVar8 = uVar1 << 0x1c <= uVar3;
  if (bVar8) {
    uVar3 = uVar3 + uVar1 * -0x10000000;
  }
  bVar9 = uVar1 << 0x1b <= uVar3;
  if (bVar9) {
    uVar3 = uVar3 + uVar1 * -0x8000000;
  }
  bVar10 = uVar1 << 0x1a <= uVar3;
  if (bVar10) {
    uVar3 = uVar3 + uVar1 * -0x4000000;
  }
  bVar11 = uVar1 << 0x19 <= uVar3;
  if (bVar11) {
    uVar3 = uVar3 + uVar1 * -0x2000000;
  }
  bVar12 = uVar1 << 0x18 <= uVar3;
  if (bVar12) {
    uVar3 = uVar3 + uVar1 * -0x1000000;
  }
  bVar13 = uVar1 << 0x17 <= uVar3;
  if (bVar13) {
    uVar3 = uVar3 + uVar1 * -0x800000;
  }
  bVar14 = uVar1 << 0x16 <= uVar3;
  if (bVar14) {
    uVar3 = uVar3 + uVar1 * -0x400000;
  }
  bVar15 = uVar1 << 0x15 <= uVar3;
  if (bVar15) {
    uVar3 = uVar3 + uVar1 * -0x200000;
  }
  bVar16 = uVar1 << 0x14 <= uVar3;
  if (bVar16) {
    uVar3 = uVar3 + uVar1 * -0x100000;
  }
  bVar17 = uVar1 << 0x13 <= uVar3;
  if (bVar17) {
    uVar3 = uVar3 + uVar1 * -0x80000;
  }
  bVar18 = uVar1 << 0x12 <= uVar3;
  if (bVar18) {
    uVar3 = uVar3 + uVar1 * -0x40000;
  }
  bVar19 = uVar1 << 0x11 <= uVar3;
  if (bVar19) {
    uVar3 = uVar3 + uVar1 * -0x20000;
  }
  bVar20 = uVar1 << 0x10 <= uVar3;
  if (bVar20) {
    uVar3 = uVar3 + uVar1 * -0x10000;
  }
  bVar21 = uVar1 << 0xf <= uVar3;
  if (bVar21) {
    uVar3 = uVar3 + uVar1 * -0x8000;
  }
  bVar22 = uVar1 << 0xe <= uVar3;
  if (bVar22) {
    uVar3 = uVar3 + uVar1 * -0x4000;
  }
  bVar23 = uVar1 << 0xd <= uVar3;
  if (bVar23) {
    uVar3 = uVar3 + uVar1 * -0x2000;
  }
  bVar24 = uVar1 << 0xc <= uVar3;
  if (bVar24) {
    uVar3 = uVar3 + uVar1 * -0x1000;
  }
  bVar25 = uVar1 << 0xb <= uVar3;
  if (bVar25) {
    uVar3 = uVar3 + uVar1 * -0x800;
  }
  bVar26 = uVar1 << 10 <= uVar3;
  if (bVar26) {
    uVar3 = uVar3 + uVar1 * -0x400;
  }
  bVar27 = uVar1 << 9 <= uVar3;
  if (bVar27) {
    uVar3 = uVar3 + uVar1 * -0x200;
  }
  bVar28 = uVar1 << 8 <= uVar3;
  if (bVar28) {
    uVar3 = uVar3 + uVar1 * -0x100;
  }
  bVar29 = uVar1 << 7 <= uVar3;
  if (bVar29) {
    uVar3 = uVar3 + uVar1 * -0x80;
  }
  bVar30 = uVar1 << 6 <= uVar3;
  if (bVar30) {
    uVar3 = uVar3 + uVar1 * -0x40;
  }
  bVar31 = uVar1 << 5 <= uVar3;
  if (bVar31) {
    uVar3 = uVar3 + uVar1 * -0x20;
  }
  bVar32 = uVar1 << 4 <= uVar3;
  if (bVar32) {
    uVar3 = uVar3 + uVar1 * -0x10;
  }
  bVar33 = uVar1 << 3 <= uVar3;
  if (bVar33) {
    uVar3 = uVar3 + uVar1 * -8;
  }
  bVar34 = uVar1 << 2 <= uVar3;
  if (bVar34) {
    uVar3 = uVar3 + uVar1 * -4;
  }
  bVar35 = uVar1 << 1 <= uVar3;
  if (bVar35) {
    uVar3 = uVar3 + uVar1 * -2;
  }
  uVar1 = (((((((((((((((((((((((((((((((uint)bVar5 * 2 + (uint)bVar6) * 2 + (uint)bVar7) * 2 +
                                     (uint)bVar8) * 2 + (uint)bVar9) * 2 + (uint)bVar10) * 2 +
                                  (uint)bVar11) * 2 + (uint)bVar12) * 2 + (uint)bVar13) * 2 +
                               (uint)bVar14) * 2 + (uint)bVar15) * 2 + (uint)bVar16) * 2 +
                            (uint)bVar17) * 2 + (uint)bVar18) * 2 + (uint)bVar19) * 2 + (uint)bVar20
                         ) * 2 + (uint)bVar21) * 2 + (uint)bVar22) * 2 + (uint)bVar23) * 2 +
                     (uint)bVar24) * 2 + (uint)bVar25) * 2 + (uint)bVar26) * 2 + (uint)bVar27) * 2 +
                 (uint)bVar28) * 2 + (uint)bVar29) * 2 + (uint)bVar30) * 2 + (uint)bVar31) * 2 +
             (uint)bVar32) * 2 + (uint)bVar33) * 2 + (uint)bVar34) * 2 + (uint)bVar35) * 2 +
          (uint)(uVar1 <= uVar3);
  if ((int)uVar4 < 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* __aeabi_idivmod @ 0002d804  (32 bytes) */

void __aeabi_idivmod(int param_1,int param_2)

{
  bool bVar1;
  
  if (param_2 != 0) {
    _divsi3_nodiv0();
    return;
  }
  bVar1 = param_1 < 0;
  if (0 < param_1) {
    param_1 = 0x7fffffff;
  }
  if (bVar1) {
    param_1 = -0x80000000;
  }
  __aeabi_ldiv0(param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_drsub @ 0002d824  (8 bytes) */

void __aeabi_drsub(undefined4 param_1,uint param_2)

{
  __aeabi_dadd(param_1,param_2 ^ 0x80000000);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_dsub @ 0002d82c  (4 bytes) */

ulonglong __aeabi_dsub(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  bool bVar14;
  bool bVar15;
  
  uVar6 = param_4 ^ 0x80000000;
  uVar10 = param_2 << 1;
  iVar8 = (int)uVar10 >> 0x15;
  iVar1 = (int)(param_4 << 1) >> 0x15;
  if ((((((param_2 ^ param_4) & 0x7fffffff) == 0 && param_1 == param_3 ||
        uVar10 == 0 && param_1 == 0) || param_4 << 1 == 0 && param_3 == 0) || iVar8 == -1) ||
      iVar1 == -1) {
    if (iVar8 == -1 || iVar1 == -1) {
      uVar10 = param_3;
      uVar5 = uVar6;
      if (iVar8 == -1) {
        uVar10 = param_1;
        uVar5 = param_2;
      }
      if (iVar8 != -1 || iVar1 != -1) {
        param_3 = uVar10;
        uVar6 = uVar5;
      }
      bVar14 = (uVar5 & 0xfffff) == 0;
      bVar15 = uVar10 == 0 && bVar14;
      if (uVar10 == 0 && bVar14) {
        bVar15 = param_3 == 0 && (uVar6 & 0xfffff) == 0;
      }
      if (!bVar15 || uVar5 != uVar6) {
        uVar5 = uVar5 | 0x80000;
      }
      return CONCAT44(uVar5,uVar10);
    }
    if (((param_2 ^ param_4) & 0x7fffffff) != 0 || param_1 != param_3) {
      if (uVar10 == 0 && param_1 == 0) {
        param_1 = param_3;
        param_2 = uVar6;
      }
      return CONCAT44(param_2,param_1);
    }
    if (param_2 != uVar6) {
      return 0;
    }
    if ((param_2 & 0x7fffffff) >> 0x14 == 0) {
      bVar2 = (byte)(param_1 >> 0x1f);
      uVar10 = param_2 * 2 + (uint)bVar2;
      if (CARRY4(param_2,param_2) || CARRY4(param_2 * 2,(uint)bVar2)) {
        uVar10 = uVar10 | 0x80000000;
      }
      return CONCAT44(uVar10,param_1 << 1);
    }
    if (uVar10 < 0xffc00000) {
      return CONCAT44(param_2 + 0x100000,param_1);
    }
    param_2 = param_2 & 0x80000000;
LAB_0002daa0:
    return (ulonglong)(param_2 | 0x7ff00000) << 0x20;
  }
  uVar10 = (param_2 & 0x7fffffff) >> 0x14;
  uVar5 = (param_4 & 0x7fffffff) >> 0x14;
  uVar12 = uVar5 - uVar10;
  bVar14 = uVar12 != 0;
  if (uVar5 < uVar10) {
    uVar12 = -uVar12;
  }
  uVar11 = param_1;
  uVar7 = param_2;
  if (bVar14 && uVar10 <= uVar5) {
    uVar10 = uVar10 + uVar12;
    uVar11 = param_3;
    uVar7 = uVar6;
    param_3 = param_1;
    uVar6 = param_2;
  }
  if (0x36 < uVar12) {
    return CONCAT44(uVar7,uVar11);
  }
  uVar5 = uVar7 & 0xfffff | 0x100000;
  if ((uVar7 & 0x80000000) != 0) {
    bVar14 = uVar11 != 0;
    uVar11 = -uVar11;
    uVar5 = -(uVar5 + bVar14);
  }
  uVar7 = uVar6 & 0xfffff | 0x100000;
  if ((uVar6 & 0x80000000) != 0) {
    bVar14 = param_3 != 0;
    param_3 = -param_3;
    uVar7 = -(uVar7 + bVar14);
  }
  if (uVar10 == uVar12) {
    uVar7 = uVar7 ^ 0x100000;
    if (uVar10 == 0) {
      uVar5 = uVar5 ^ 0x100000;
      uVar10 = 1;
    }
    else {
      uVar12 = uVar12 - 1;
    }
  }
  uVar6 = -uVar12 + 0x20;
  if ((int)uVar12 < 0x21) {
    uVar13 = param_3 << (uVar6 & 0xff);
    param_3 = param_3 >> (uVar12 & 0xff);
    uVar4 = uVar11 + param_3;
    uVar9 = uVar7 << (uVar6 & 0xff);
    uVar6 = uVar4 + uVar9;
    uVar5 = uVar5 + CARRY4(uVar11,param_3) + ((int)uVar7 >> (uVar12 & 0xff)) +
            (uint)CARRY4(uVar4,uVar9);
  }
  else {
    uVar13 = uVar7 << (-uVar12 + 0x40 & 0xff);
    if (param_3 != 0) {
      uVar13 = uVar13 | 2;
    }
    uVar12 = (int)uVar7 >> (uVar12 - 0x20 & 0xff);
    uVar6 = uVar11 + uVar12;
    uVar5 = uVar5 + ((int)uVar7 >> 0x1f) + (uint)CARRY4(uVar11,uVar12);
  }
  param_2 = uVar5 & 0x80000000;
  uVar12 = uVar5;
  if ((int)uVar5 < 0) {
    bVar14 = uVar13 == 0;
    uVar13 = -uVar13;
    uVar12 = -uVar6;
    uVar6 = -(uVar6 + !bVar14);
    uVar12 = -(uVar5 + (bVar14 <= uVar12));
  }
  if (0xfffff < uVar12) {
    uVar11 = uVar10 - 1;
    if (0x1fffff < uVar12) {
      bVar2 = (byte)uVar12;
      uVar12 = uVar12 >> 1;
      bVar3 = (byte)uVar6;
      uVar6 = (uint)(bVar2 & 1) << 0x1f | uVar6 >> 1;
      uVar13 = (uint)(bVar3 & 1) << 0x1f | uVar13 >> 1;
      uVar11 = uVar10;
      if (0xffbfffff < uVar10 << 0x15) goto LAB_0002daa0;
    }
LAB_0002d948:
    bVar14 = 0x7fffffff < uVar13;
    if (uVar13 == 0x80000000) {
      bVar14 = (bool)((byte)uVar6 & 1);
    }
    return CONCAT44(uVar12 + uVar11 * 0x100000 + (uint)CARRY4(uVar6,(uint)bVar14) | param_2,
                    uVar6 + bVar14);
  }
  bVar2 = (byte)(uVar13 >> 0x1f);
  uVar13 = uVar13 << 1;
  uVar11 = uVar6 * 2;
  bVar14 = CARRY4(uVar6,uVar6);
  uVar6 = uVar6 * 2 + (uint)bVar2;
  uVar12 = uVar12 * 2 + (uint)(bVar14 || CARRY4(uVar11,(uint)bVar2));
  uVar11 = uVar10 - 2;
  if ((uVar12 & 0x100000) != 0) goto LAB_0002d948;
  uVar10 = uVar6;
  uVar7 = uVar12;
  if (uVar12 == 0) {
    uVar10 = 0;
    uVar7 = uVar6;
  }
  iVar8 = LZCOUNT(uVar7);
  if (uVar12 == 0) {
    iVar8 = iVar8 + 0x20;
  }
  uVar9 = iVar8 - 0xb;
  bVar15 = SBORROW4(uVar9,0x20);
  uVar6 = iVar8 - 0x2b;
  bVar14 = uVar6 == 0;
  uVar12 = uVar6;
  if ((int)uVar9 < 0x20) {
    bVar15 = SCARRY4(uVar6,0xc);
    uVar12 = iVar8 - 0x1f;
    bVar14 = uVar12 == 0;
    if (!bVar14 && -0xd < (int)uVar6) {
      uVar10 = uVar7 << (uVar9 & 0xff);
      uVar7 = uVar7 >> (0xc - uVar12 & 0xff);
      goto LAB_0002d9c8;
    }
    uVar6 = uVar9;
  }
  if (bVar14 || (int)uVar12 < 0 != bVar15) {
    uVar13 = 0x20 - uVar6;
  }
  uVar7 = uVar7 << (uVar6 & 0xff);
  if (bVar14 || (int)uVar12 < 0 != bVar15) {
    uVar7 = uVar7 | uVar10 >> (uVar13 & 0xff);
    uVar10 = uVar10 << (uVar6 & 0xff);
  }
LAB_0002d9c8:
  if ((int)uVar9 <= (int)uVar11) {
    return CONCAT44(uVar7 + (uVar11 - uVar9) * 0x100000 | param_2,uVar10);
  }
  uVar6 = ~(uVar11 - uVar9);
  if (0x1e < (int)uVar6) {
    return CONCAT44(uVar5,uVar7 >> (uVar6 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar6 - 0x13 == 0 || (int)(uVar6 - 0x1f) < -0xc) {
    uVar6 = uVar6 + 1;
    return CONCAT44(param_2 | uVar7 >> (uVar6 & 0xff),
                    uVar10 >> (uVar6 & 0xff) | uVar7 << (0x20 - uVar6 & 0xff));
  }
  uVar6 = 0xc - (uVar6 - 0x13);
  return CONCAT44(uVar5,uVar10 >> (0x20 - uVar6 & 0xff) | uVar7 << (uVar6 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __aeabi_dadd @ 0002d830  (684 bytes) */

ulonglong __aeabi_dadd(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  bool bVar14;
  bool bVar15;
  
  uVar9 = param_2 << 1;
  iVar7 = (int)uVar9 >> 0x15;
  iVar1 = (int)(param_4 << 1) >> 0x15;
  if ((((((param_2 ^ param_4) & 0x7fffffff) == 0 && param_1 == param_3 || uVar9 == 0 && param_1 == 0
        ) || param_4 << 1 == 0 && param_3 == 0) || iVar7 == -1) || iVar1 == -1) {
    if (iVar7 == -1 || iVar1 == -1) {
      uVar9 = param_3;
      uVar5 = param_4;
      if (iVar7 == -1) {
        uVar9 = param_1;
        uVar5 = param_2;
      }
      if (iVar7 != -1 || iVar1 != -1) {
        param_3 = uVar9;
        param_4 = uVar5;
      }
      bVar14 = (uVar5 & 0xfffff) == 0;
      bVar15 = uVar9 == 0 && bVar14;
      if (uVar9 == 0 && bVar14) {
        bVar15 = param_3 == 0 && (param_4 & 0xfffff) == 0;
      }
      if (!bVar15 || uVar5 != param_4) {
        uVar5 = uVar5 | 0x80000;
      }
      return CONCAT44(uVar5,uVar9);
    }
    if (((param_2 ^ param_4) & 0x7fffffff) != 0 || param_1 != param_3) {
      if (uVar9 == 0 && param_1 == 0) {
        param_1 = param_3;
        param_2 = param_4;
      }
      return CONCAT44(param_2,param_1);
    }
    if (param_2 != param_4) {
      return 0;
    }
    if ((param_2 & 0x7fffffff) >> 0x14 == 0) {
      bVar2 = (byte)(param_1 >> 0x1f);
      uVar9 = param_2 * 2 + (uint)bVar2;
      if (CARRY4(param_2,param_2) || CARRY4(param_2 * 2,(uint)bVar2)) {
        uVar9 = uVar9 | 0x80000000;
      }
      return CONCAT44(uVar9,param_1 << 1);
    }
    if (uVar9 < 0xffc00000) {
      return CONCAT44(param_2 + 0x100000,param_1);
    }
    param_2 = param_2 & 0x80000000;
LAB_0002daa0:
    return (ulonglong)(param_2 | 0x7ff00000) << 0x20;
  }
  uVar9 = (param_2 & 0x7fffffff) >> 0x14;
  uVar5 = (param_4 & 0x7fffffff) >> 0x14;
  uVar11 = uVar5 - uVar9;
  bVar14 = uVar11 != 0;
  if (uVar5 < uVar9) {
    uVar11 = -uVar11;
  }
  uVar10 = param_1;
  uVar6 = param_2;
  if (bVar14 && uVar9 <= uVar5) {
    uVar9 = uVar9 + uVar11;
    uVar10 = param_3;
    uVar6 = param_4;
    param_3 = param_1;
    param_4 = param_2;
  }
  if (0x36 < uVar11) {
    return CONCAT44(uVar6,uVar10);
  }
  uVar5 = uVar6 & 0xfffff | 0x100000;
  if ((uVar6 & 0x80000000) != 0) {
    bVar14 = uVar10 != 0;
    uVar10 = -uVar10;
    uVar5 = -(uVar5 + bVar14);
  }
  uVar6 = param_4 & 0xfffff | 0x100000;
  if ((param_4 & 0x80000000) != 0) {
    bVar14 = param_3 != 0;
    param_3 = -param_3;
    uVar6 = -(uVar6 + bVar14);
  }
  if (uVar9 == uVar11) {
    uVar6 = uVar6 ^ 0x100000;
    if (uVar9 == 0) {
      uVar5 = uVar5 ^ 0x100000;
      uVar9 = 1;
    }
    else {
      uVar11 = uVar11 - 1;
    }
  }
  uVar13 = -uVar11 + 0x20;
  if ((int)uVar11 < 0x21) {
    uVar12 = param_3 << (uVar13 & 0xff);
    param_3 = param_3 >> (uVar11 & 0xff);
    uVar4 = uVar10 + param_3;
    uVar8 = uVar6 << (uVar13 & 0xff);
    uVar13 = uVar4 + uVar8;
    uVar5 = uVar5 + CARRY4(uVar10,param_3) + ((int)uVar6 >> (uVar11 & 0xff)) +
            (uint)CARRY4(uVar4,uVar8);
  }
  else {
    uVar12 = uVar6 << (-uVar11 + 0x40 & 0xff);
    if (param_3 != 0) {
      uVar12 = uVar12 | 2;
    }
    uVar11 = (int)uVar6 >> (uVar11 - 0x20 & 0xff);
    uVar13 = uVar10 + uVar11;
    uVar5 = uVar5 + ((int)uVar6 >> 0x1f) + (uint)CARRY4(uVar10,uVar11);
  }
  param_2 = uVar5 & 0x80000000;
  uVar11 = uVar5;
  if ((int)uVar5 < 0) {
    bVar14 = uVar12 == 0;
    uVar12 = -uVar12;
    uVar11 = -uVar13;
    uVar13 = -(uVar13 + !bVar14);
    uVar11 = -(uVar5 + (bVar14 <= uVar11));
  }
  if (0xfffff < uVar11) {
    uVar10 = uVar9 - 1;
    if (0x1fffff < uVar11) {
      bVar2 = (byte)uVar11;
      uVar11 = uVar11 >> 1;
      bVar3 = (byte)uVar13;
      uVar13 = (uint)(bVar2 & 1) << 0x1f | uVar13 >> 1;
      uVar12 = (uint)(bVar3 & 1) << 0x1f | uVar12 >> 1;
      uVar10 = uVar9;
      if (0xffbfffff < uVar9 << 0x15) goto LAB_0002daa0;
    }
LAB_0002d948:
    bVar14 = 0x7fffffff < uVar12;
    if (uVar12 == 0x80000000) {
      bVar14 = (bool)((byte)uVar13 & 1);
    }
    return CONCAT44(uVar11 + uVar10 * 0x100000 + (uint)CARRY4(uVar13,(uint)bVar14) | param_2,
                    uVar13 + bVar14);
  }
  bVar2 = (byte)(uVar12 >> 0x1f);
  uVar12 = uVar12 << 1;
  uVar10 = uVar13 * 2;
  bVar14 = CARRY4(uVar13,uVar13);
  uVar13 = uVar13 * 2 + (uint)bVar2;
  uVar11 = uVar11 * 2 + (uint)(bVar14 || CARRY4(uVar10,(uint)bVar2));
  uVar10 = uVar9 - 2;
  if ((uVar11 & 0x100000) != 0) goto LAB_0002d948;
  uVar9 = uVar13;
  uVar6 = uVar11;
  if (uVar11 == 0) {
    uVar9 = 0;
    uVar6 = uVar13;
  }
  iVar7 = LZCOUNT(uVar6);
  if (uVar11 == 0) {
    iVar7 = iVar7 + 0x20;
  }
  uVar8 = iVar7 - 0xb;
  bVar15 = SBORROW4(uVar8,0x20);
  uVar11 = iVar7 - 0x2b;
  bVar14 = uVar11 == 0;
  uVar13 = uVar11;
  if ((int)uVar8 < 0x20) {
    bVar15 = SCARRY4(uVar11,0xc);
    uVar13 = iVar7 - 0x1f;
    bVar14 = uVar13 == 0;
    if (!bVar14 && -0xd < (int)uVar11) {
      uVar9 = uVar6 << (uVar8 & 0xff);
      uVar6 = uVar6 >> (0xc - uVar13 & 0xff);
      goto LAB_0002d9c8;
    }
    uVar11 = uVar8;
  }
  if (bVar14 || (int)uVar13 < 0 != bVar15) {
    uVar12 = 0x20 - uVar11;
  }
  uVar6 = uVar6 << (uVar11 & 0xff);
  if (bVar14 || (int)uVar13 < 0 != bVar15) {
    uVar6 = uVar6 | uVar9 >> (uVar12 & 0xff);
    uVar9 = uVar9 << (uVar11 & 0xff);
  }
LAB_0002d9c8:
  if ((int)uVar8 <= (int)uVar10) {
    return CONCAT44(uVar6 + (uVar10 - uVar8) * 0x100000 | param_2,uVar9);
  }
  uVar11 = ~(uVar10 - uVar8);
  if (0x1e < (int)uVar11) {
    return CONCAT44(uVar5,uVar6 >> (uVar11 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar11 - 0x13 == 0 || (int)(uVar11 - 0x1f) < -0xc) {
    uVar11 = uVar11 + 1;
    return CONCAT44(param_2 | uVar6 >> (uVar11 & 0xff),
                    uVar9 >> (uVar11 & 0xff) | uVar6 << (0x20 - uVar11 & 0xff));
  }
  uVar11 = 0xc - (uVar11 - 0x13);
  return CONCAT44(uVar5,uVar9 >> (0x20 - uVar11 & 0xff) | uVar6 << (uVar11 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __floatunsidf @ 0002dadc  (36 bytes) */

ulonglong __floatunsidf(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint in_r12;
  bool bVar6;
  bool bVar7;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar1 = 0;
  iVar4 = LZCOUNT(param_1);
  uVar5 = iVar4 + 0x15;
  bVar7 = SBORROW4(uVar5,0x20);
  uVar2 = iVar4 - 0xb;
  bVar6 = uVar2 == 0;
  uVar3 = uVar2;
  if (uVar5 < 0x20) {
    bVar7 = SCARRY4(uVar2,0xc);
    uVar3 = iVar4 + 1;
    bVar6 = uVar3 == 0;
    if (!bVar6 && -0xd < (int)uVar2) {
      uVar1 = param_1 << uVar5;
      param_1 = param_1 >> (0xc - uVar3 & 0xff);
      goto LAB_0002d9c8;
    }
    uVar2 = uVar5;
  }
  if (bVar6 || (int)uVar3 < 0 != bVar7) {
    in_r12 = 0x20 - uVar2;
  }
  param_1 = param_1 << (uVar2 & 0xff);
  if (bVar6 || (int)uVar3 < 0 != bVar7) {
    param_1 = param_1 | 0U >> (in_r12 & 0xff);
    uVar1 = 0 << (uVar2 & 0xff);
  }
LAB_0002d9c8:
  if (uVar5 < 0x433) {
    return CONCAT44(param_1 + (0x432 - uVar5) * 0x100000,uVar1);
  }
  uVar2 = ~(0x432 - uVar5);
  if (0x1e < (int)uVar2) {
    return (ulonglong)(param_1 >> (uVar2 - 0x1f & 0xff));
  }
  if (uVar2 - 0x13 == 0 || (int)(uVar2 - 0x1f) < -0xc) {
    uVar2 = uVar2 + 1;
    return CONCAT44(param_1 >> (uVar2 & 0xff),
                    uVar1 >> (uVar2 & 0xff) | param_1 << (0x20 - uVar2 & 0xff));
  }
  uVar2 = 0xc - (uVar2 - 0x13);
  return (ulonglong)(uVar1 >> (0x20 - uVar2 & 0xff) | param_1 << (uVar2 & 0xff));
}



/* ---------------------------------------------------------------- */
/* __aeabi_i2d @ 0002db00  (40 bytes) */

ulonglong __aeabi_i2d(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint in_r12;
  bool bVar8;
  bool bVar9;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar7 = param_1 & 0x80000000;
  uVar2 = param_1;
  if ((int)uVar7 < 0) {
    uVar2 = -param_1;
  }
  uVar1 = 0;
  iVar5 = LZCOUNT(uVar2);
  uVar6 = iVar5 + 0x15;
  bVar9 = SBORROW4(uVar6,0x20);
  uVar3 = iVar5 - 0xb;
  bVar8 = uVar3 == 0;
  uVar4 = uVar3;
  if (uVar6 < 0x20) {
    bVar9 = SCARRY4(uVar3,0xc);
    uVar4 = iVar5 + 1;
    bVar8 = uVar4 == 0;
    if (!bVar8 && -0xd < (int)uVar3) {
      uVar1 = uVar2 << uVar6;
      uVar2 = uVar2 >> (0xc - uVar4 & 0xff);
      goto LAB_0002d9c8;
    }
    uVar3 = uVar6;
  }
  if (bVar8 || (int)uVar4 < 0 != bVar9) {
    in_r12 = 0x20 - uVar3;
  }
  uVar2 = uVar2 << (uVar3 & 0xff);
  if (bVar8 || (int)uVar4 < 0 != bVar9) {
    uVar2 = uVar2 | 0U >> (in_r12 & 0xff);
    uVar1 = 0 << (uVar3 & 0xff);
  }
LAB_0002d9c8:
  if (uVar6 < 0x433) {
    return CONCAT44(uVar2 + (0x432 - uVar6) * 0x100000 | uVar7,uVar1);
  }
  uVar3 = ~(0x432 - uVar6);
  if (0x1e < (int)uVar3) {
    return CONCAT44(param_1,uVar2 >> (uVar3 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar3 - 0x13 == 0 || (int)(uVar3 - 0x1f) < -0xc) {
    uVar3 = uVar3 + 1;
    return CONCAT44(uVar7 | uVar2 >> (uVar3 & 0xff),
                    uVar1 >> (uVar3 & 0xff) | uVar2 << (0x20 - uVar3 & 0xff));
  }
  uVar7 = 0xc - (uVar3 - 0x13);
  return CONCAT44(param_1,uVar1 >> (0x20 - uVar7 & 0xff) | uVar2 << (uVar7 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __extendsfdf2 @ 0002db28  (64 bytes) */

ulonglong __extendsfdf2(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint in_r12;
  bool bVar9;
  bool bVar10;
  
  uVar2 = param_1 << 1;
  bVar9 = uVar2 == 0;
  uVar8 = param_1 & 0x80000000;
  uVar4 = (uint)((int)uVar2 >> 3) >> 1;
  uVar1 = uVar8 | uVar4;
  param_1 = param_1 << 0x1d;
  if (!bVar9) {
    param_4 = uVar2 & 0xff000000;
    bVar9 = param_4 == 0;
  }
  if (!bVar9) {
    bVar9 = param_4 == 0xff000000;
  }
  if (!bVar9) {
    return CONCAT44(uVar1,param_1) ^ 0x3800000000000000;
  }
  if (uVar2 == 0 || param_4 == 0xff000000) {
    return CONCAT44(uVar1,param_1);
  }
  uVar2 = param_1;
  uVar3 = uVar4;
  if (uVar4 == 0) {
    uVar2 = 0;
    uVar3 = param_1;
  }
  iVar6 = LZCOUNT(uVar3);
  if (uVar4 == 0) {
    iVar6 = iVar6 + 0x20;
  }
  uVar7 = iVar6 - 0xb;
  bVar10 = SBORROW4(uVar7,0x20);
  uVar4 = iVar6 - 0x2b;
  bVar9 = uVar4 == 0;
  uVar5 = uVar4;
  if ((int)uVar7 < 0x20) {
    bVar10 = SCARRY4(uVar4,0xc);
    uVar5 = iVar6 - 0x1f;
    bVar9 = uVar5 == 0;
    if (!bVar9 && -0xd < (int)uVar4) {
      uVar2 = uVar3 << (uVar7 & 0xff);
      uVar3 = uVar3 >> (0xc - uVar5 & 0xff);
      goto LAB_0002d9c8;
    }
    uVar4 = uVar7;
  }
  if (bVar9 || (int)uVar5 < 0 != bVar10) {
    in_r12 = 0x20 - uVar4;
  }
  uVar3 = uVar3 << (uVar4 & 0xff);
  if (bVar9 || (int)uVar5 < 0 != bVar10) {
    uVar3 = uVar3 | uVar2 >> (in_r12 & 0xff);
    uVar2 = uVar2 << (uVar4 & 0xff);
  }
LAB_0002d9c8:
  if ((int)uVar7 < 0x381) {
    return CONCAT44(uVar3 + (0x380 - uVar7) * 0x100000 | uVar8,uVar2);
  }
  uVar4 = ~(0x380 - uVar7);
  if (0x1e < (int)uVar4) {
    return CONCAT44(uVar1,uVar3 >> (uVar4 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar4 - 0x13 == 0 || (int)(uVar4 - 0x1f) < -0xc) {
    uVar4 = uVar4 + 1;
    return CONCAT44(uVar8 | uVar3 >> (uVar4 & 0xff),
                    uVar2 >> (uVar4 & 0xff) | uVar3 << (0x20 - uVar4 & 0xff));
  }
  uVar8 = 0xc - (uVar4 - 0x13);
  return CONCAT44(uVar1,uVar2 >> (0x20 - uVar8 & 0xff) | uVar3 << (uVar8 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __aeabi_ul2d @ 0002db68  (20 bytes) */

ulonglong __aeabi_ul2d(uint param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  bool bVar11;
  bool bVar12;
  
  if (param_1 == 0 && param_2 == 0) {
    return CONCAT44(param_2,param_1);
  }
  iVar10 = 0x432;
  uVar9 = 0;
  if (param_2 >> 0x16 != 0) {
    iVar10 = 3;
    if (param_2 >> 0x19 != 0) {
      iVar10 = 6;
    }
    if (param_2 >> 0x1c != 0) {
      iVar10 = iVar10 + 3;
    }
    iVar10 = iVar10 - ((int)param_2 >> 0x1f);
    uVar9 = param_1 << (0x20U - iVar10 & 0xff);
    param_1 = param_1 >> iVar10 | param_2 << (0x20U - iVar10 & 0xff);
    param_2 = param_2 >> iVar10;
    iVar10 = iVar10 + 0x432;
  }
  if (0xfffff < param_2) {
    if (0x1fffff < param_2) {
      bVar1 = (byte)param_2;
      param_2 = param_2 >> 1;
      bVar2 = (byte)param_1;
      param_1 = (uint)(bVar1 & 1) << 0x1f | param_1 >> 1;
      uVar9 = (uint)(bVar2 & 1) << 0x1f | uVar9 >> 1;
      iVar10 = iVar10 + 1;
      if (0xffbfffff < (uint)(iVar10 * 0x200000)) {
        return 0x7ff0000000000000;
      }
    }
LAB_0002d948:
    bVar11 = 0x7fffffff < uVar9;
    if (uVar9 == 0x80000000) {
      bVar11 = (bool)((byte)param_1 & 1);
    }
    return CONCAT44(param_2 + iVar10 * 0x100000 + (uint)CARRY4(param_1,(uint)bVar11),
                    param_1 + bVar11);
  }
  bVar1 = (byte)(uVar9 >> 0x1f);
  uVar9 = uVar9 << 1;
  uVar3 = param_1 * 2;
  bVar11 = CARRY4(param_1,param_1);
  param_1 = param_1 * 2 + (uint)bVar1;
  param_2 = param_2 * 2 + (uint)(bVar11 || CARRY4(uVar3,(uint)bVar1));
  iVar10 = iVar10 + -1;
  if ((param_2 & 0x100000) != 0) goto LAB_0002d948;
  uVar3 = param_1;
  uVar4 = param_2;
  if (param_2 == 0) {
    uVar3 = 0;
    uVar4 = param_1;
  }
  iVar7 = LZCOUNT(uVar4);
  if (param_2 == 0) {
    iVar7 = iVar7 + 0x20;
  }
  uVar8 = iVar7 - 0xb;
  bVar12 = SBORROW4(uVar8,0x20);
  uVar5 = iVar7 - 0x2b;
  bVar11 = uVar5 == 0;
  uVar6 = uVar5;
  if ((int)uVar8 < 0x20) {
    bVar12 = SCARRY4(uVar5,0xc);
    uVar6 = iVar7 - 0x1f;
    bVar11 = uVar6 == 0;
    if (!bVar11 && -0xd < (int)uVar5) {
      uVar3 = uVar4 << (uVar8 & 0xff);
      uVar4 = uVar4 >> (0xc - uVar6 & 0xff);
      goto LAB_0002d9c8;
    }
    uVar5 = uVar8;
  }
  if (bVar11 || (int)uVar6 < 0 != bVar12) {
    uVar9 = 0x20 - uVar5;
  }
  uVar4 = uVar4 << (uVar5 & 0xff);
  if (bVar11 || (int)uVar6 < 0 != bVar12) {
    uVar4 = uVar4 | uVar3 >> (uVar9 & 0xff);
    uVar3 = uVar3 << (uVar5 & 0xff);
  }
LAB_0002d9c8:
  if ((int)uVar8 <= iVar10) {
    return CONCAT44(uVar4 + (iVar10 - uVar8) * 0x100000,uVar3);
  }
  uVar9 = ~(iVar10 - uVar8);
  if (0x1e < (int)uVar9) {
    return (ulonglong)(uVar4 >> (uVar9 - 0x1f & 0xff));
  }
  if (uVar9 - 0x13 == 0 || (int)(uVar9 - 0x1f) < -0xc) {
    uVar9 = uVar9 + 1;
    return CONCAT44(uVar4 >> (uVar9 & 0xff),uVar3 >> (uVar9 & 0xff) | uVar4 << (0x20 - uVar9 & 0xff)
                   );
  }
  uVar9 = 0xc - (uVar9 - 0x13);
  return (ulonglong)(uVar3 >> (0x20 - uVar9 & 0xff) | uVar4 << (uVar9 & 0xff));
}



/* ---------------------------------------------------------------- */
/* __aeabi_l2d @ 0002db7c  (96 bytes) */

ulonglong __aeabi_l2d(uint param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  bool bVar12;
  bool bVar13;
  
  if (param_1 == 0 && param_2 == 0) {
    return CONCAT44(param_2,param_1);
  }
  uVar10 = param_2 & 0x80000000;
  uVar4 = param_2;
  if ((int)uVar10 < 0) {
    bVar12 = param_1 != 0;
    param_1 = -param_1;
    uVar4 = -(param_2 + bVar12);
  }
  iVar9 = 0x432;
  uVar11 = 0;
  if (uVar4 >> 0x16 != 0) {
    iVar9 = 3;
    if (uVar4 >> 0x19 != 0) {
      iVar9 = 6;
    }
    if (uVar4 >> 0x1c != 0) {
      iVar9 = iVar9 + 3;
    }
    iVar9 = iVar9 - ((int)uVar4 >> 0x1f);
    uVar11 = param_1 << (0x20U - iVar9 & 0xff);
    param_1 = param_1 >> iVar9 | uVar4 << (0x20U - iVar9 & 0xff);
    uVar4 = uVar4 >> iVar9;
    iVar9 = iVar9 + 0x432;
  }
  if (0xfffff < uVar4) {
    if (0x1fffff < uVar4) {
      bVar1 = (byte)uVar4;
      uVar4 = uVar4 >> 1;
      bVar2 = (byte)param_1;
      param_1 = (uint)(bVar1 & 1) << 0x1f | param_1 >> 1;
      uVar11 = (uint)(bVar2 & 1) << 0x1f | uVar11 >> 1;
      iVar9 = iVar9 + 1;
      if (0xffbfffff < (uint)(iVar9 * 0x200000)) {
        return (ulonglong)(uVar10 | 0x7ff00000) << 0x20;
      }
    }
LAB_0002d948:
    bVar12 = 0x7fffffff < uVar11;
    if (uVar11 == 0x80000000) {
      bVar12 = (bool)((byte)param_1 & 1);
    }
    return CONCAT44(uVar4 + iVar9 * 0x100000 + (uint)CARRY4(param_1,(uint)bVar12) | uVar10,
                    param_1 + bVar12);
  }
  bVar1 = (byte)(uVar11 >> 0x1f);
  uVar11 = uVar11 << 1;
  uVar3 = param_1 * 2;
  bVar12 = CARRY4(param_1,param_1);
  param_1 = param_1 * 2 + (uint)bVar1;
  uVar4 = uVar4 * 2 + (uint)(bVar12 || CARRY4(uVar3,(uint)bVar1));
  iVar9 = iVar9 + -1;
  if ((uVar4 & 0x100000) != 0) goto LAB_0002d948;
  uVar3 = param_1;
  uVar5 = uVar4;
  if (uVar4 == 0) {
    uVar3 = 0;
    uVar5 = param_1;
  }
  iVar7 = LZCOUNT(uVar5);
  if (uVar4 == 0) {
    iVar7 = iVar7 + 0x20;
  }
  uVar8 = iVar7 - 0xb;
  bVar13 = SBORROW4(uVar8,0x20);
  uVar4 = iVar7 - 0x2b;
  bVar12 = uVar4 == 0;
  uVar6 = uVar4;
  if ((int)uVar8 < 0x20) {
    bVar13 = SCARRY4(uVar4,0xc);
    uVar6 = iVar7 - 0x1f;
    bVar12 = uVar6 == 0;
    if (!bVar12 && -0xd < (int)uVar4) {
      uVar3 = uVar5 << (uVar8 & 0xff);
      uVar5 = uVar5 >> (0xc - uVar6 & 0xff);
      goto LAB_0002d9c8;
    }
    uVar4 = uVar8;
  }
  if (bVar12 || (int)uVar6 < 0 != bVar13) {
    uVar11 = 0x20 - uVar4;
  }
  uVar5 = uVar5 << (uVar4 & 0xff);
  if (bVar12 || (int)uVar6 < 0 != bVar13) {
    uVar5 = uVar5 | uVar3 >> (uVar11 & 0xff);
    uVar3 = uVar3 << (uVar4 & 0xff);
  }
LAB_0002d9c8:
  if ((int)uVar8 <= iVar9) {
    return CONCAT44(uVar5 + (iVar9 - uVar8) * 0x100000 | uVar10,uVar3);
  }
  uVar4 = ~(iVar9 - uVar8);
  if (0x1e < (int)uVar4) {
    return CONCAT44(param_2,uVar5 >> (uVar4 - 0x1f & 0xff)) & 0x80000000ffffffff;
  }
  if (uVar4 - 0x13 == 0 || (int)(uVar4 - 0x1f) < -0xc) {
    uVar4 = uVar4 + 1;
    return CONCAT44(uVar10 | uVar5 >> (uVar4 & 0xff),
                    uVar3 >> (uVar4 & 0xff) | uVar5 << (0x20 - uVar4 & 0xff));
  }
  uVar4 = 0xc - (uVar4 - 0x13);
  return CONCAT44(param_2,uVar3 >> (0x20 - uVar4 & 0xff) | uVar5 << (uVar4 & 0xff)) &
         0x80000000ffffffff;
}



/* ---------------------------------------------------------------- */
/* __aeabi_dmul @ 0002dbdc  (404 bytes) */

ulonglong __aeabi_dmul(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  ulonglong uVar2;
  byte bVar3;
  uint uVar4;
  uint extraout_r2;
  uint extraout_r3;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint unaff_r5;
  uint uVar8;
  uint uVar9;
  uint extraout_r12;
  uint uVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  ulonglong uVar14;
  
  uVar14 = CONCAT44(param_2,param_1);
  uVar9 = 0x7ff;
  uVar5 = param_2 >> 0x14 & 0x7ff;
  bVar11 = uVar5 == 0;
  if (!bVar11) {
    unaff_r5 = param_4 >> 0x14 & 0x7ff;
    bVar11 = unaff_r5 == 0;
  }
  if (!bVar11) {
    bVar11 = uVar5 == 0x7ff;
  }
  if (!bVar11) {
    bVar11 = unaff_r5 == 0x7ff;
  }
  if (bVar11) {
    uVar14 = FUN_0002ddbc();
    param_3 = extraout_r2;
    param_4 = extraout_r3;
    uVar9 = extraout_r12;
  }
  uVar4 = (uint)(uVar14 >> 0x20);
  uVar8 = (uint)uVar14;
  iVar6 = uVar5 + unaff_r5;
  uVar5 = uVar4 ^ param_4;
  uVar4 = uVar4 & ~(uVar9 << 0x15);
  param_4 = param_4 & ~(uVar9 << 0x15);
  bVar11 = (uVar4 & 0xfffff) == 0;
  bVar12 = uVar8 == 0 && bVar11;
  if (uVar8 != 0 || !bVar11) {
    bVar12 = param_3 == 0 && (param_4 & 0xfffff) == 0;
  }
  uVar4 = uVar4 | 0x100000;
  param_4 = param_4 | 0x100000;
  if (bVar12) {
    uVar8 = uVar8 | param_3;
    param_4 = (uVar5 & 0x80000000 | uVar4) ^ param_4;
    uVar5 = uVar9 >> 1;
    bVar12 = SBORROW4(iVar6,uVar5);
    uVar7 = iVar6 - uVar5;
    bVar11 = uVar7 == 0;
    uVar4 = uVar7;
    if (!bVar11 && (int)uVar5 <= iVar6) {
      bVar12 = SBORROW4(uVar9,uVar7);
      uVar4 = uVar9 - uVar7;
      bVar11 = uVar9 == uVar7;
    }
    if (!bVar11 && (int)uVar4 < 0 == bVar12) {
      return CONCAT44(param_4 | uVar7 * 0x100000,uVar8);
    }
    param_4 = param_4 | 0x100000;
    uVar9 = 0;
    bVar12 = SBORROW4(uVar7,1);
    uVar7 = uVar7 - 1;
    bVar11 = uVar7 == 0;
    uVar5 = uVar7;
  }
  else {
    uVar2 = (ulonglong)param_3 * (uVar14 & 0xffffffff);
    uVar14 = (ulonglong)param_4 * (uVar14 & 0xffffffff) +
             (ulonglong)param_3 * (ulonglong)uVar4 + (uVar2 >> 0x20);
    uVar10 = (uint)uVar14;
    lVar1 = (ulonglong)param_4 * (ulonglong)uVar4 + (uVar14 >> 0x20);
    uVar9 = (uint)lVar1;
    uVar8 = (uint)((ulonglong)lVar1 >> 0x20);
    if ((int)uVar2 != 0) {
      uVar10 = uVar10 | 1;
    }
    uVar7 = (iVar6 + -0xff) - ((uVar8 < 0x200) + 0x300);
    if (uVar8 < 0x200) {
      bVar3 = (byte)(uVar10 >> 0x1f);
      uVar10 = uVar10 << 1;
      lVar1 = CONCAT44(uVar8 * 2 + (uint)(CARRY4(uVar9,uVar9) || CARRY4(uVar9 * 2,(uint)bVar3)),
                       uVar9 * 2 + (uint)bVar3);
    }
    param_4 = uVar5 & 0x80000000 | (int)((ulonglong)lVar1 >> 0x20) << 0xb | (uint)lVar1 >> 0x15;
    uVar8 = (uint)lVar1 << 0xb | uVar10 >> 0x15;
    uVar9 = uVar10 * 0x800;
    bVar13 = 0xfc < uVar7;
    bVar12 = SBORROW4(uVar7,0xfd);
    uVar4 = uVar7 - 0xfd;
    bVar11 = uVar4 == 0;
    uVar5 = uVar4;
    if (bVar13 && !bVar11) {
      bVar13 = 0x6ff < uVar4;
      bVar12 = SBORROW4(uVar4,0x700);
      uVar5 = uVar7 - 0x7fd;
      bVar11 = uVar4 == 0x700;
    }
    if (!bVar13 || bVar11) {
      bVar11 = 0x7fffffff < uVar9;
      if (uVar9 == 0x80000000) {
        bVar11 = (bool)((byte)(uVar10 >> 0x15) & 1);
      }
      return CONCAT44(param_4 + uVar7 * 0x100000 + (uint)CARRY4(uVar8,(uint)bVar11),uVar8 + bVar11);
    }
  }
  if (!bVar11 && (int)uVar5 < 0 == bVar12) {
    return (ulonglong)(param_4 & 0x80000000 | 0x7ff00000) << 0x20;
  }
  if ((int)uVar7 < -0x35) {
    return (ulonglong)(param_4 & 0x80000000) << 0x20;
  }
  uVar5 = -uVar7;
  uVar4 = uVar5 - 0x20;
  if (0x1f < (int)uVar5) {
    uVar7 = uVar8 >> (uVar4 & 0xff) | param_4 << (0x20 - uVar4 & 0xff);
    uVar5 = (param_4 >> (uVar4 & 0xff) & ~((param_4 & 0x80000000) >> (uVar4 & 0xff))) -
            ((int)uVar7 >> 0x1f);
    if ((uVar9 == 0 && uVar8 << (0x20 - uVar4 & 0xff) == 0) && (uVar7 & 0x7fffffff) == 0) {
      uVar5 = uVar5 & ~(uVar7 >> 0x1f);
    }
    return CONCAT44(param_4,uVar5) & 0x80000000ffffffff;
  }
  if (uVar5 - 0x14 == 0 || (int)uVar4 < -0xc) {
    uVar4 = uVar8 << (uVar7 + 0x20 & 0xff);
    uVar8 = uVar8 >> (uVar5 & 0xff) | param_4 << (uVar7 + 0x20 & 0xff);
    uVar7 = uVar8 + -((int)uVar4 >> 0x1f);
    if (uVar9 == 0 && (uVar4 & 0x7fffffff) == 0) {
      uVar7 = uVar7 & ~(uVar4 >> 0x1f);
    }
    return CONCAT44((param_4 & 0x80000000) + ((param_4 & 0x7fffffff) >> (uVar5 & 0xff)) +
                    (uint)CARRY4(uVar8,-((int)uVar4 >> 0x1f)),uVar7);
  }
  uVar4 = 0xc - (uVar5 - 0x14);
  uVar5 = uVar8 << (uVar4 & 0xff);
  uVar8 = uVar8 >> (0x20 - uVar4 & 0xff) | param_4 << (uVar4 & 0xff);
  uVar4 = uVar8 + -((int)uVar5 >> 0x1f);
  if (uVar9 == 0 && (uVar5 & 0x7fffffff) == 0) {
    uVar4 = uVar4 & ~(uVar5 >> 0x1f);
  }
  return CONCAT44((param_4 & 0x80000000) + (uint)CARRY4(uVar8,-((int)uVar5 >> 0x1f)),uVar4);
}



/* ---------------------------------------------------------------- */
/* FUN_0002ddbc @ 0002ddbc  (216 bytes) */

ulonglong FUN_0002ddbc(int param_1,uint param_2,int param_3,uint param_4)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint unaff_r4;
  uint uVar4;
  uint uVar5;
  uint in_r12;
  bool bVar6;
  
  uVar4 = in_r12 & param_4 >> 0x14;
  if (unaff_r4 == in_r12 || uVar4 == in_r12) {
    bVar1 = (param_2 & 0x7fffffff) == 0;
    bVar6 = param_1 == 0 && bVar1;
    uVar5 = param_4;
    iVar2 = param_3;
    if (param_1 != 0 || !bVar1) {
      bVar6 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
      uVar5 = param_2;
      iVar2 = param_1;
    }
    uVar3 = uVar5;
    if (((bVar6) || ((unaff_r4 == in_r12 && (iVar2 != 0 || (uVar5 & 0xfffff) != 0)))) ||
       ((uVar4 == in_r12 &&
        (iVar2 = param_3, uVar3 = param_4, param_3 != 0 || (param_4 & 0xfffff) != 0)))) {
      return CONCAT44(uVar3,iVar2) | 0x7ff8000000000000;
    }
    return (ulonglong)((uVar5 ^ param_4) & 0x80000000 | 0x7ff00000) << 0x20;
  }
  bVar1 = (param_2 & 0x7fffffff) == 0;
  bVar6 = param_1 == 0 && bVar1;
  if (param_1 != 0 || !bVar1) {
    bVar6 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
  }
  if (bVar6) {
    return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
  }
  if (unaff_r4 == 0) {
    uVar5 = param_2 & 0x80000000;
    do {
      iVar2 = param_1 >> 0x1f;
      param_1 = param_1 << 1;
      param_2 = param_2 * 2 - iVar2;
    } while ((param_2 & 0x100000) == 0);
    param_2 = param_2 | uVar5;
    if (uVar4 != 0) {
      return CONCAT44(param_2,param_1);
    }
  }
  do {
    iVar2 = param_3 >> 0x1f;
    param_3 = param_3 << 1;
    param_4 = param_4 * 2 - iVar2;
  } while ((param_4 & 0x100000) == 0);
  return CONCAT44(param_2,param_1);
}



/* ---------------------------------------------------------------- */
/* __aeabi_ddiv @ 0002de48  (396 bytes) */

ulonglong __aeabi_ddiv(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint extraout_r2;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint unaff_r5;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint extraout_r12;
  uint uVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  undefined8 uVar16;
  
  uVar16 = CONCAT44(param_2,param_1);
  uVar11 = 0x7ff;
  uVar6 = param_2 >> 0x14 & 0x7ff;
  bVar13 = uVar6 == 0;
  if (!bVar13) {
    unaff_r5 = param_4 >> 0x14 & 0x7ff;
    bVar13 = unaff_r5 == 0;
  }
  if (!bVar13) {
    bVar13 = uVar6 == 0x7ff;
  }
  if (!bVar13) {
    bVar13 = unaff_r5 == 0x7ff;
  }
  if (bVar13) {
    uVar16 = FUN_0002dfdc();
    param_3 = extraout_r2;
    param_4 = extraout_r3;
    uVar11 = extraout_r12;
  }
  uVar8 = (uint)((ulonglong)uVar16 >> 0x20);
  uVar2 = (uint)uVar16;
  iVar7 = uVar6 - unaff_r5;
  if (param_3 == 0 && (param_4 & 0xfffff) == 0) {
    uVar6 = (uVar8 ^ param_4) & 0x80000000 | uVar8 & 0xfffff;
    bVar14 = SCARRY4(iVar7,uVar11 >> 1);
    uVar8 = iVar7 + (uVar11 >> 1);
    bVar13 = (int)uVar8 < 0;
    bVar15 = uVar8 == 0;
    if (!bVar15 && bVar13 == bVar14) {
      bVar14 = SBORROW4(uVar11,uVar8);
      bVar13 = (int)(uVar11 - uVar8) < 0;
      bVar15 = uVar11 == uVar8;
    }
    if (!bVar15 && bVar13 == bVar14) {
      return CONCAT44(uVar6 | uVar8 * 0x100000,uVar2);
    }
    uVar6 = uVar6 | 0x100000;
    uVar4 = 0;
    bVar15 = SBORROW4(uVar8,1);
    uVar8 = uVar8 - 1;
    bVar13 = uVar8 == 0;
    uVar11 = uVar8;
  }
  else {
    uVar4 = (param_4 & 0xfffff) << 8 | 0x10000000 | param_3 >> 0x18;
    uVar11 = param_3 << 8;
    uVar9 = (uVar8 & 0xfffff) << 8 | 0x10000000 | uVar2 >> 0x18;
    uVar2 = uVar2 * 0x100;
    uVar6 = (uVar8 ^ param_4) & 0x80000000;
    bVar13 = uVar4 <= uVar9;
    if (uVar9 == uVar4) {
      bVar13 = uVar11 <= uVar2;
    }
    iVar7 = iVar7 + (uint)bVar13;
    uVar8 = iVar7 + 0x3fd;
    if (!bVar13) {
      uVar4 = uVar4 >> 1;
      uVar11 = (uint)((byte)(param_3 >> 0x18) & 1) << 0x1f | (param_3 & 0xffffff) << 7;
    }
    uVar10 = uVar2 - uVar11;
    uVar9 = uVar9 - (uVar4 + (uVar2 < uVar11));
    uVar5 = uVar4 >> 1;
    uVar3 = (uint)((byte)uVar4 & 1) << 0x1f | uVar11 >> 1;
    uVar2 = 0x100000;
    uVar11 = 0x80000;
    while( true ) {
      bVar13 = uVar3 <= uVar10;
      if (uVar5 < uVar9 || uVar9 - uVar5 < (uint)bVar13) {
        uVar10 = uVar10 - uVar3;
        uVar2 = uVar2 | uVar11;
        uVar9 = uVar9 - (uVar5 + !bVar13);
      }
      uVar4 = uVar5 >> 1;
      uVar3 = (uint)((byte)uVar5 & 1) << 0x1f | uVar3 >> 1;
      bVar13 = uVar3 <= uVar10;
      if (uVar4 < uVar9 || uVar9 - uVar4 < (uint)bVar13) {
        uVar10 = uVar10 - uVar3;
        uVar2 = uVar2 | uVar11 >> 1;
        uVar9 = uVar9 - (uVar4 + !bVar13);
      }
      uVar12 = uVar5 >> 2;
      uVar1 = (uint)((byte)uVar4 & 1) << 0x1f | uVar3 >> 1;
      bVar13 = uVar1 <= uVar10;
      if (uVar12 < uVar9 || uVar9 - uVar12 < (uint)bVar13) {
        uVar10 = uVar10 - uVar1;
        uVar2 = uVar2 | uVar11 >> 2;
        uVar9 = uVar9 - (uVar12 + !bVar13);
      }
      uVar5 = uVar5 >> 3;
      uVar3 = (uint)((byte)uVar12 & 1) << 0x1f | uVar1 >> 1;
      bVar13 = uVar3 <= uVar10;
      if (uVar5 < uVar9 || uVar9 - uVar5 < (uint)bVar13) {
        uVar10 = uVar10 - uVar3;
        uVar2 = uVar2 | uVar11 >> 3;
        uVar9 = uVar9 - (uVar5 + !bVar13);
      }
      uVar4 = uVar9 | uVar10;
      if (uVar4 == 0) break;
      uVar9 = uVar9 << 4 | uVar10 >> 0x1c;
      uVar10 = uVar10 << 4;
      uVar5 = uVar5 << 3 | uVar3 >> 0x1d;
      uVar3 = (uVar1 >> 1) << 3;
      uVar11 = uVar11 >> 4;
      if (uVar11 == 0) {
        if ((uVar6 & 0x100000) != 0) goto LAB_0002df88;
        uVar6 = uVar6 | uVar2;
        uVar2 = 0;
        uVar11 = 0x80000000;
      }
    }
    if ((uVar6 & 0x100000) == 0) {
      uVar6 = uVar6 | uVar2;
      uVar2 = 0;
    }
LAB_0002df88:
    bVar14 = 0xfc < uVar8;
    bVar15 = SBORROW4(uVar8,0xfd);
    uVar12 = iVar7 + 0x300;
    bVar13 = uVar12 == 0;
    uVar11 = uVar12;
    if (bVar14 && !bVar13) {
      bVar14 = 0x6ff < uVar12;
      bVar15 = SBORROW4(uVar12,0x700);
      uVar11 = iVar7 - 0x400;
      bVar13 = uVar12 == 0x700;
    }
    if (!bVar14 || bVar13) {
      bVar13 = uVar5 <= uVar9;
      if (uVar9 == uVar5) {
        bVar13 = uVar3 <= uVar10;
      }
      if (uVar9 == uVar5 && uVar10 == uVar3) {
        bVar13 = (bool)((byte)uVar2 & 1);
      }
      return CONCAT44(uVar6 + uVar8 * 0x100000 + (uint)CARRY4(uVar2,(uint)bVar13),uVar2 + bVar13);
    }
  }
  if (!bVar13 && (int)uVar11 < 0 == bVar15) {
    return (ulonglong)(uVar6 & 0x80000000 | 0x7ff00000) << 0x20;
  }
  if ((int)uVar8 < -0x35) {
    return (ulonglong)(uVar6 & 0x80000000) << 0x20;
  }
  uVar11 = -uVar8;
  uVar9 = uVar11 - 0x20;
  if (0x1f < (int)uVar11) {
    uVar8 = uVar2 >> (uVar9 & 0xff) | uVar6 << (0x20 - uVar9 & 0xff);
    uVar11 = (uVar6 >> (uVar9 & 0xff) & ~((uVar6 & 0x80000000) >> (uVar9 & 0xff))) -
             ((int)uVar8 >> 0x1f);
    if ((uVar4 == 0 && uVar2 << (0x20 - uVar9 & 0xff) == 0) && (uVar8 & 0x7fffffff) == 0) {
      uVar11 = uVar11 & ~(uVar8 >> 0x1f);
    }
    return CONCAT44(uVar6,uVar11) & 0x80000000ffffffff;
  }
  if (uVar11 - 0x14 == 0 || (int)uVar9 < -0xc) {
    uVar9 = uVar2 << (uVar8 + 0x20 & 0xff);
    uVar2 = uVar2 >> (uVar11 & 0xff) | uVar6 << (uVar8 + 0x20 & 0xff);
    uVar8 = uVar2 + -((int)uVar9 >> 0x1f);
    if (uVar4 == 0 && (uVar9 & 0x7fffffff) == 0) {
      uVar8 = uVar8 & ~(uVar9 >> 0x1f);
    }
    return CONCAT44((uVar6 & 0x80000000) + ((uVar6 & 0x7fffffff) >> (uVar11 & 0xff)) +
                    (uint)CARRY4(uVar2,-((int)uVar9 >> 0x1f)),uVar8);
  }
  uVar8 = 0xc - (uVar11 - 0x14);
  uVar11 = uVar2 << (uVar8 & 0xff);
  uVar2 = uVar2 >> (0x20 - uVar8 & 0xff) | uVar6 << (uVar8 & 0xff);
  uVar8 = uVar2 + -((int)uVar11 >> 0x1f);
  if (uVar4 == 0 && (uVar11 & 0x7fffffff) == 0) {
    uVar8 = uVar8 & ~(uVar11 >> 0x1f);
  }
  return CONCAT44((uVar6 & 0x80000000) + (uint)CARRY4(uVar2,-((int)uVar11 >> 0x1f)),uVar8);
}



/* ---------------------------------------------------------------- */
/* FUN_0002dfdc @ 0002dfdc  (112 bytes) */

ulonglong FUN_0002dfdc(int param_1,uint param_2,int param_3,uint param_4)

{
  bool bVar1;
  int iVar2;
  uint unaff_r4;
  uint uVar3;
  uint uVar4;
  uint in_r12;
  bool bVar5;
  
  uVar3 = in_r12 & param_4 >> 0x14;
  if (unaff_r4 != in_r12 || uVar3 != in_r12) {
    if (unaff_r4 == in_r12) {
      if (param_1 == 0 && (param_2 & 0xfffff) == 0) {
        if (uVar3 != in_r12) {
LAB_0002de24:
          return (ulonglong)((param_2 ^ param_4) & 0x80000000 | 0x7ff00000) << 0x20;
        }
        param_1 = param_3;
        param_2 = param_4;
      }
    }
    else if (uVar3 == in_r12) {
      if (param_3 == 0 && (param_4 & 0xfffff) == 0) {
LAB_0002ddd8:
        return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
      }
      param_1 = param_3;
      param_2 = param_4;
    }
    else {
      bVar1 = (param_2 & 0x7fffffff) == 0;
      bVar5 = param_1 == 0 && bVar1;
      if (param_1 != 0 || !bVar1) {
        bVar5 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
      }
      if (!bVar5) {
        if (unaff_r4 == 0) {
          uVar4 = param_2 & 0x80000000;
          do {
            iVar2 = param_1 >> 0x1f;
            param_1 = param_1 << 1;
            param_2 = param_2 * 2 - iVar2;
          } while ((param_2 & 0x100000) == 0);
          param_2 = param_2 | uVar4;
          if (uVar3 != 0) {
            return CONCAT44(param_2,param_1);
          }
        }
        do {
          iVar2 = param_3 >> 0x1f;
          param_3 = param_3 << 1;
          param_4 = param_4 * 2 - iVar2;
        } while ((param_4 & 0x100000) == 0);
        return CONCAT44(param_2,param_1);
      }
      if (param_1 != 0 || (param_2 & 0x7fffffff) != 0) goto LAB_0002de24;
      if (param_3 != 0 || (param_4 & 0x7fffffff) != 0) goto LAB_0002ddd8;
    }
  }
  return CONCAT44(param_2,param_1) | 0x7ff8000000000000;
}



/* ---------------------------------------------------------------- */
/* __unorddf2 @ 0002e04c  (56 bytes) */

undefined4 __unorddf2(int param_1,uint param_2,int param_3,uint param_4)

{
  if ((((int)(param_2 << 1) >> 0x15 == -1) && (param_1 != 0 || (param_2 & 0xfffff) != 0)) ||
     (((int)(param_4 << 1) >> 0x15 == -1 && (param_3 != 0 || (param_4 & 0xfffff) != 0)))) {
    return 1;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* __aeabi_d2iz @ 0002e084  (92 bytes) */

uint __aeabi_d2iz(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = param_2 * 2 + 0x200000;
  if (param_2 * 2 < 0xffe00000) {
    if (-1 < iVar2) {
      return 0;
    }
    uVar1 = iVar2 >> 0x15;
    uVar3 = -uVar1 - 0x3e1;
    if (uVar1 < 0xfffffc20 && uVar3 != 0) {
      uVar1 = (param_2 << 0xb | 0x80000000 | param_1 >> 0x15) >> (uVar3 & 0xff);
      if ((param_2 & 0x80000000) != 0) {
        uVar1 = -uVar1;
      }
      return uVar1;
    }
  }
  else if (param_1 != 0 || (param_2 & 0xfffff) != 0) {
    return 0;
  }
  param_2 = param_2 & 0x80000000;
  if (param_2 == 0) {
    param_2 = 0x7fffffff;
  }
  return param_2;
}



/* ---------------------------------------------------------------- */
/* __truncdfsf2 @ 0002e0e0  (160 bytes) */

uint __truncdfsf2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint in_r12;
  bool bVar4;
  bool bVar5;
  
  uVar2 = param_2 * 2;
  bVar5 = uVar2 < 0x70000000;
  uVar3 = uVar2 + 0x90000000;
  uVar1 = uVar3;
  if (!bVar5) {
    in_r12 = uVar2 + 0x8fe00000;
    uVar1 = in_r12;
  }
  bVar4 = uVar1 == 0;
  if (!bVar5 && uVar3 >= 0x200000) {
    bVar4 = in_r12 == 0x1fc00000;
  }
  if (((bVar5 || uVar3 < 0x200000) || 0x1fc00000 < in_r12) || bVar4) {
    if ((param_2 & 0x40000000) != 0) {
      if (((int)uVar2 >> 0x15 == -1) && (param_1 != 0 || (param_2 & 0xfffff) != 0)) {
        return 0x7fc00000;
      }
      return param_2 & 0x80000000 | 0x7f800000;
    }
    if ((int)uVar3 < -0x2e00000) {
      return param_2 & 0x80000000;
    }
    uVar3 = 0x18 - (uVar2 + 0x92e00000 >> 0x15);
    uVar2 = param_1 >> (uVar3 & 0xff);
    if (param_1 << (0x20 - uVar3 & 0xff) != 0) {
      uVar2 = uVar2 | 1;
    }
    uVar1 = param_2 & 0x1fffff | 0x100000;
    param_1 = uVar2 | uVar1 << (0x20 - uVar3 & 0xff);
    uVar3 = (uVar1 >> (uVar3 & 0xff)) << 1;
  }
  uVar2 = (param_2 & 0x80000000 | param_1 >> 0x1d) + uVar3 * 4 + (uint)(0x7fffffff < param_1 * 8);
  if (param_1 * 8 == 0x80000000) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* __aeabi_frsub @ 0002e180  (8 bytes) */

void __aeabi_frsub(uint param_1)

{
  __addsf3(param_1 ^ 0x80000000);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fsub @ 0002e188  (4 bytes) */

uint __aeabi_fsub(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  
  uVar5 = param_2 ^ 0x80000000;
  uVar4 = param_1 << 1;
  bVar9 = uVar4 == 0;
  if (!bVar9) {
    param_4 = param_2 << 1;
    bVar9 = param_4 == 0;
  }
  if (!bVar9) {
    bVar9 = uVar4 == param_4;
  }
  iVar1 = (int)uVar4 >> 0x18;
  if (!bVar9) {
    bVar9 = iVar1 == -1;
  }
  if (!bVar9) {
    bVar9 = (int)param_4 >> 0x18 == -1;
  }
  if (bVar9) {
    iVar2 = (int)(param_2 << 1) >> 0x18;
    if (iVar1 == -1 || iVar2 == -1) {
      uVar4 = uVar5;
      if (iVar1 == -1) {
        uVar4 = param_1;
      }
      if (iVar1 != -1 || iVar2 != -1) {
        uVar5 = uVar4;
      }
      if (((uVar4 & 0x7fffff) != 0 || (uVar5 & 0x7fffff) != 0) || uVar4 != uVar5) {
        uVar4 = uVar4 | 0x400000;
      }
      return uVar4;
    }
    if (((param_1 ^ param_2) & 0x7fffffff) != 0) {
      if (uVar4 == 0) {
        param_1 = uVar5;
      }
      return param_1;
    }
    if (param_1 != uVar5) {
      return 0;
    }
    if ((uVar4 & 0xff000000) == 0) {
      uVar4 = param_1 << 1;
      if (SUB41(param_1 >> 0x1f,0)) {
        uVar4 = uVar4 | 0x80000000;
      }
      return uVar4;
    }
    if (uVar4 < 0xfe000000) {
      return param_1 + 0x800000;
    }
    param_1 = param_1 & 0x80000000;
LAB_0002e2ec:
    return param_1 | 0x7f800000;
  }
  uVar4 = (param_1 & 0x7fffffff) >> 0x17;
  param_4 = param_4 >> 0x18;
  uVar8 = param_4 - uVar4;
  uVar6 = uVar5;
  uVar7 = uVar4;
  if (uVar8 != 0 && uVar4 <= param_4) {
    uVar7 = uVar4 + uVar8;
    uVar6 = param_1;
    param_1 = uVar5;
  }
  if (param_4 < uVar4) {
    uVar8 = -uVar8;
  }
  if (0x19 < uVar8) {
    return param_1;
  }
  uVar4 = param_1 & 0xffffff | 0x800000;
  if ((param_1 & 0x80000000) != 0) {
    uVar4 = -uVar4;
  }
  uVar5 = uVar6 & 0xffffff | 0x800000;
  if ((uVar6 & 0x80000000) != 0) {
    uVar5 = -uVar5;
  }
  if (uVar7 == uVar8) {
    uVar5 = uVar5 ^ 0x800000;
    if (uVar7 == 0) {
      uVar4 = uVar4 ^ 0x800000;
      uVar7 = 1;
    }
    else {
      uVar8 = uVar8 - 1;
    }
  }
  uVar4 = uVar4 + ((int)uVar5 >> (uVar8 & 0xff));
  uVar5 = uVar5 << (0x20 - uVar8 & 0xff);
  param_1 = uVar4 & 0x80000000;
  if ((int)uVar4 < 0) {
    bVar9 = uVar5 != 0;
    uVar5 = -uVar5;
    uVar4 = -(uVar4 + bVar9);
  }
  if (uVar4 < 0x800000) {
    iVar1 = (int)uVar5 >> 0x1f;
    uVar5 = uVar5 << 1;
    uVar4 = uVar4 * 2 - iVar1;
    uVar8 = uVar7 - 2;
    if ((uVar4 & 0x800000) == 0) {
      uVar5 = LZCOUNT(uVar4) - 8;
      uVar4 = uVar4 << (uVar5 & 0xff);
      if ((int)uVar8 < (int)uVar5) {
        uVar4 = uVar4 >> (-(uVar8 - uVar5) & 0xff);
      }
      else {
        uVar4 = uVar4 + (uVar8 - uVar5) * 0x800000;
      }
      return uVar4 | param_1;
    }
  }
  else {
    uVar8 = uVar7 - 1;
    if (0xffffff < uVar4) {
      bVar3 = (byte)uVar4;
      uVar4 = uVar4 >> 1;
      uVar5 = (uint)(bVar3 & 1) << 0x1f | uVar5 >> 1;
      uVar8 = uVar7;
      if (0xfd < uVar7) goto LAB_0002e2ec;
    }
  }
  uVar4 = uVar4 + uVar8 * 0x800000 + (uint)(0x7fffffff < uVar5);
  if (uVar5 == 0x80000000) {
    uVar4 = uVar4 & 0xfffffffe;
  }
  return uVar4 | param_1;
}



/* ---------------------------------------------------------------- */
/* __addsf3 @ 0002e18c  (400 bytes) */

uint __addsf3(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  
  uVar4 = param_1 << 1;
  bVar9 = uVar4 == 0;
  if (!bVar9) {
    param_4 = param_2 << 1;
    bVar9 = param_4 == 0;
  }
  if (!bVar9) {
    bVar9 = uVar4 == param_4;
  }
  iVar1 = (int)uVar4 >> 0x18;
  if (!bVar9) {
    bVar9 = iVar1 == -1;
  }
  if (!bVar9) {
    bVar9 = (int)param_4 >> 0x18 == -1;
  }
  if (bVar9) {
    iVar2 = (int)(param_2 << 1) >> 0x18;
    if (iVar1 == -1 || iVar2 == -1) {
      uVar4 = param_2;
      if (iVar1 == -1) {
        uVar4 = param_1;
      }
      if (iVar1 != -1 || iVar2 != -1) {
        param_2 = uVar4;
      }
      if (((uVar4 & 0x7fffff) != 0 || (param_2 & 0x7fffff) != 0) || uVar4 != param_2) {
        uVar4 = uVar4 | 0x400000;
      }
      return uVar4;
    }
    if (((param_1 ^ param_2) & 0x7fffffff) != 0) {
      if (uVar4 == 0) {
        param_1 = param_2;
      }
      return param_1;
    }
    if (param_1 != param_2) {
      return 0;
    }
    if ((uVar4 & 0xff000000) == 0) {
      uVar4 = param_1 << 1;
      if (SUB41(param_1 >> 0x1f,0)) {
        uVar4 = uVar4 | 0x80000000;
      }
      return uVar4;
    }
    if (uVar4 < 0xfe000000) {
      return param_1 + 0x800000;
    }
    param_1 = param_1 & 0x80000000;
LAB_0002e2ec:
    return param_1 | 0x7f800000;
  }
  uVar4 = (param_1 & 0x7fffffff) >> 0x17;
  param_4 = param_4 >> 0x18;
  uVar8 = param_4 - uVar4;
  uVar5 = param_2;
  uVar7 = uVar4;
  if (uVar8 != 0 && uVar4 <= param_4) {
    uVar7 = uVar4 + uVar8;
    uVar5 = param_1;
    param_1 = param_2;
  }
  if (param_4 < uVar4) {
    uVar8 = -uVar8;
  }
  if (0x19 < uVar8) {
    return param_1;
  }
  uVar4 = param_1 & 0xffffff | 0x800000;
  if ((param_1 & 0x80000000) != 0) {
    uVar4 = -uVar4;
  }
  uVar6 = uVar5 & 0xffffff | 0x800000;
  if ((uVar5 & 0x80000000) != 0) {
    uVar6 = -uVar6;
  }
  if (uVar7 == uVar8) {
    uVar6 = uVar6 ^ 0x800000;
    if (uVar7 == 0) {
      uVar4 = uVar4 ^ 0x800000;
      uVar7 = 1;
    }
    else {
      uVar8 = uVar8 - 1;
    }
  }
  uVar4 = uVar4 + ((int)uVar6 >> (uVar8 & 0xff));
  uVar6 = uVar6 << (0x20 - uVar8 & 0xff);
  param_1 = uVar4 & 0x80000000;
  if ((int)uVar4 < 0) {
    bVar9 = uVar6 != 0;
    uVar6 = -uVar6;
    uVar4 = -(uVar4 + bVar9);
  }
  if (uVar4 < 0x800000) {
    iVar1 = (int)uVar6 >> 0x1f;
    uVar6 = uVar6 << 1;
    uVar4 = uVar4 * 2 - iVar1;
    uVar8 = uVar7 - 2;
    if ((uVar4 & 0x800000) == 0) {
      uVar7 = LZCOUNT(uVar4) - 8;
      uVar4 = uVar4 << (uVar7 & 0xff);
      if ((int)uVar8 < (int)uVar7) {
        uVar4 = uVar4 >> (-(uVar8 - uVar7) & 0xff);
      }
      else {
        uVar4 = uVar4 + (uVar8 - uVar7) * 0x800000;
      }
      return uVar4 | param_1;
    }
  }
  else {
    uVar8 = uVar7 - 1;
    if (0xffffff < uVar4) {
      bVar3 = (byte)uVar4;
      uVar4 = uVar4 >> 1;
      uVar6 = (uint)(bVar3 & 1) << 0x1f | uVar6 >> 1;
      uVar8 = uVar7;
      if (0xfd < uVar7) goto LAB_0002e2ec;
    }
  }
  uVar4 = uVar4 + uVar8 * 0x800000 + (uint)(0x7fffffff < uVar6);
  if (uVar6 == 0x80000000) {
    uVar4 = uVar4 & 0xfffffffe;
  }
  return uVar4 | param_1;
}



/* ---------------------------------------------------------------- */
/* __floatunsisf @ 0002e31c  (8 bytes) */

uint __floatunsisf(uint param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar1 = LZCOUNT(param_1);
  uVar2 = uVar1 - 8;
  iVar3 = uVar2 * -0x800000 + 0x4a800000;
  if (uVar1 < 8) {
    uVar2 = param_1 << uVar1 + 0x18;
    uVar1 = (iVar3 + (param_1 >> (0x20 - (uVar1 + 0x18) & 0xff))) - ((int)uVar2 >> 0x1f);
    if ((uVar2 & 0x7fffffff) == 0) {
      uVar1 = uVar1 & ~(uVar2 >> 0x1f);
    }
    return uVar1;
  }
  uVar1 = 0 << (uVar2 & 0xff);
  uVar2 = iVar3 + (param_1 << (uVar2 & 0xff)) + (0U >> (0x20 - uVar2 & 0xff)) +
          (uint)(0x7fffffff < uVar1);
  if (uVar1 == 0x80000000) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* __aeabi_i2f @ 0002e324  (32 bytes) */

uint __aeabi_i2f(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = param_1 & 0x80000000;
  if ((int)uVar3 < 0) {
    param_1 = -param_1;
  }
  if (param_1 == 0) {
    return 0;
  }
  uVar1 = LZCOUNT(param_1);
  uVar2 = uVar1 - 8;
  iVar4 = ((uVar3 | 0x4b000000) - 0x800000) + uVar2 * -0x800000;
  if (uVar1 < 8) {
    uVar3 = param_1 << uVar1 + 0x18;
    uVar1 = (iVar4 + (param_1 >> (0x20 - (uVar1 + 0x18) & 0xff))) - ((int)uVar3 >> 0x1f);
    if ((uVar3 & 0x7fffffff) == 0) {
      uVar1 = uVar1 & ~(uVar3 >> 0x1f);
    }
    return uVar1;
  }
  uVar3 = 0 << (uVar2 & 0xff);
  uVar1 = iVar4 + (param_1 << (uVar2 & 0xff)) + (0U >> (0x20 - uVar2 & 0xff)) +
          (uint)(0x7fffffff < uVar3);
  if (uVar3 == 0x80000000) {
    uVar1 = uVar1 & 0xfffffffe;
  }
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* __floatundisf @ 0002e344  (16 bytes) */

uint __floatundisf(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  if (param_1 == 0 && param_2 == 0) {
    return param_1;
  }
  uVar1 = param_1;
  uVar2 = param_2;
  if (param_2 == 0) {
    uVar1 = 0;
    uVar2 = param_1;
  }
  iVar5 = 0x5b000000;
  if (param_2 == 0) {
    iVar5 = 0x4b000000;
  }
  uVar3 = LZCOUNT(uVar2);
  uVar4 = uVar3 - 8;
  iVar5 = iVar5 + -0x800000 + uVar4 * -0x800000;
  if (uVar3 < 8) {
    uVar4 = uVar2 << uVar3 + 0x18;
    uVar2 = (iVar5 + (uVar2 >> (0x20 - (uVar3 + 0x18) & 0xff))) - ((int)uVar4 >> 0x1f);
    if (uVar1 == 0 && (uVar4 & 0x7fffffff) == 0) {
      uVar2 = uVar2 & ~(uVar4 >> 0x1f);
    }
    return uVar2;
  }
  uVar3 = uVar1 << (uVar4 & 0xff);
  uVar2 = iVar5 + (uVar2 << (uVar4 & 0xff)) + (uVar1 >> (0x20 - uVar4 & 0xff)) +
          (uint)(0x7fffffff < uVar3);
  if (uVar3 == 0x80000000) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* __floatdisf @ 0002e354  (124 bytes) */

uint __floatdisf(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  bool bVar7;
  
  if (param_1 == 0 && param_2 == 0) {
    return param_1;
  }
  uVar5 = param_2 & 0x80000000;
  if ((int)uVar5 < 0) {
    bVar7 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(param_2 + bVar7);
  }
  uVar1 = param_1;
  uVar2 = param_2;
  if (param_2 == 0) {
    uVar1 = 0;
    uVar2 = param_1;
  }
  uVar5 = uVar5 | 0x5b000000;
  if (param_2 == 0) {
    uVar5 = uVar5 + 0xf0000000;
  }
  uVar3 = LZCOUNT(uVar2);
  uVar4 = uVar3 - 8;
  iVar6 = (uVar5 - 0x800000) + uVar4 * -0x800000;
  if (uVar3 < 8) {
    uVar5 = uVar2 << uVar3 + 0x18;
    uVar2 = (iVar6 + (uVar2 >> (0x20 - (uVar3 + 0x18) & 0xff))) - ((int)uVar5 >> 0x1f);
    if (uVar1 == 0 && (uVar5 & 0x7fffffff) == 0) {
      uVar2 = uVar2 & ~(uVar5 >> 0x1f);
    }
    return uVar2;
  }
  uVar5 = uVar1 << (uVar4 & 0xff);
  uVar2 = iVar6 + (uVar2 << (uVar4 & 0xff)) + (uVar1 >> (0x20 - uVar4 & 0xff)) +
          (uint)(0x7fffffff < uVar5);
  if (uVar5 == 0x80000000) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* ---------------------------------------------------------------- */
/* __mulsf3 @ 0002e3d0  (408 bytes) */

uint __mulsf3(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  bool bVar10;
  bool bVar11;
  
  uVar4 = param_1 >> 0x17 & 0xff;
  bVar10 = uVar4 == 0;
  if (!bVar10) {
    param_4 = param_2 >> 0x17 & 0xff;
    bVar10 = param_4 == 0;
  }
  if (!bVar10) {
    bVar10 = uVar4 == 0xff;
  }
  if (!bVar10) {
    bVar10 = param_4 == 0xff;
  }
  if (bVar10) {
    param_4 = param_2 >> 0x17 & 0xff;
    if (uVar4 == 0xff || param_4 == 0xff) {
      uVar3 = param_2;
      if (param_1 != 0 && param_1 != 0x80000000) {
        uVar3 = param_1;
      }
      uVar6 = uVar3;
      if (((((param_1 == 0 || param_1 == 0x80000000) || param_2 == 0) || param_2 == 0x80000000) ||
          ((uVar4 == 0xff && ((uVar3 & 0x7fffff) != 0)))) ||
         ((param_4 == 0xff && (uVar6 = param_2, (param_2 & 0x7fffff) != 0)))) {
        return uVar6 | 0x7fc00000;
      }
      uVar3 = uVar3 ^ param_2;
      goto LAB_0002e54c;
    }
    if ((param_1 & 0x7fffffff) == 0 || (param_2 & 0x7fffffff) == 0) {
      return (param_1 ^ param_2) & 0x80000000;
    }
    bVar10 = uVar4 == 0;
    uVar3 = param_1 & 0x80000000;
    while( true ) {
      if (bVar10) {
        param_1 = param_1 << 1;
        bVar10 = (param_1 & 0x800000) == 0;
      }
      if (!bVar10) break;
      uVar4 = uVar4 - 1;
    }
    param_1 = param_1 | uVar3;
    bVar10 = param_4 == 0;
    uVar3 = param_2 & 0x80000000;
    while( true ) {
      if (bVar10) {
        param_2 = param_2 << 1;
        bVar10 = (param_2 & 0x800000) == 0;
      }
      if (!bVar10) break;
      param_4 = param_4 - 1;
    }
    param_2 = param_2 | uVar3;
  }
  iVar5 = uVar4 + param_4;
  uVar4 = param_1 ^ param_2;
  bVar10 = param_1 << 9 == 0;
  if (!bVar10) {
    param_2 = param_2 << 9;
    bVar10 = param_2 == 0;
  }
  if (bVar10) {
    if (param_1 << 9 == 0) {
      param_2 = param_2 << 9;
    }
    uVar3 = uVar4 & 0x80000000 | param_1 & 0x7fffff | param_2 >> 9;
    bVar11 = SBORROW4(iVar5,0x7f);
    iVar7 = iVar5 + -0x7f;
    bVar10 = iVar7 == 0;
    iVar8 = iVar7;
    if (!bVar10 && 0x7e < iVar5) {
      bVar11 = SBORROW4(0xff,iVar7);
      iVar8 = -iVar7 + 0xff;
      bVar10 = -iVar7 == -0xff;
    }
    if (!bVar10 && iVar8 < 0 == bVar11) {
      return uVar3 | iVar7 * 0x800000;
    }
    uVar3 = uVar3 | 0x800000;
    uVar9 = 0;
    bVar11 = SBORROW4(iVar7,1);
    uVar6 = iVar5 - 0x80;
    bVar10 = uVar6 == 0;
    uVar4 = uVar6;
  }
  else {
    lVar2 = (ulonglong)(param_2 >> 5 | 0x8000000) *
            (ulonglong)((param_1 & 0x7fffff) << 4 | 0x8000000);
    bVar10 = (uint)((ulonglong)lVar2 >> 0x20) < 0x800000;
    if (bVar10) {
      lVar2 = lVar2 * 2;
    }
    uVar9 = (uint)lVar2;
    uVar3 = uVar4 & 0x80000000 | (uint)((ulonglong)lVar2 >> 0x20);
    uVar6 = iVar5 - (bVar10 + 0x7f);
    bVar11 = SBORROW4(uVar6,0xfd);
    bVar10 = uVar6 == 0xfd;
    uVar4 = uVar6 - 0xfd;
    if (uVar6 < 0xfe) {
      uVar4 = uVar3 + uVar6 * 0x800000 + (uint)(0x7fffffff < uVar9);
      if (uVar9 == 0x80000000) {
        uVar4 = uVar4 & 0xfffffffe;
      }
      return uVar4;
    }
  }
  if (bVar10 || (int)uVar4 < 0 != bVar11) {
    if ((int)uVar6 < -0x18) {
      return uVar3 & 0x80000000;
    }
    uVar1 = (uVar3 << 1) >> (-uVar6 & 0xff);
    uVar4 = uVar3 << (uVar6 + 0x20 & 0xff);
    uVar3 = (uVar3 & 0x80000000 | uVar1 >> 1) + (uint)((byte)uVar1 & 1);
    if (uVar9 == 0 && (uVar4 & 0x7fffffff) == 0) {
      uVar3 = uVar3 & ~(uVar4 >> 0x1f);
    }
    return uVar3;
  }
LAB_0002e54c:
  return uVar3 & 0x80000000 | 0x7f800000;
}



/* ---------------------------------------------------------------- */
/* __divsf3 @ 0002e568  (352 bytes) */

uint __divsf3(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  bool bVar9;
  
  uVar2 = param_1 >> 0x17 & 0xff;
  bVar8 = uVar2 == 0;
  if (!bVar8) {
    param_4 = param_2 >> 0x17 & 0xff;
    bVar8 = param_4 == 0;
  }
  if (!bVar8) {
    bVar8 = uVar2 == 0xff;
  }
  if (!bVar8) {
    bVar8 = param_4 == 0xff;
  }
  if (bVar8) {
    param_4 = param_2 >> 0x17 & 0xff;
    if (uVar2 == 0xff) {
      if ((param_1 & 0x7fffff) != 0) {
LAB_0002e55c:
        return param_1 | 0x7fc00000;
      }
      if (param_4 == 0xff) {
        param_1 = param_2;
        goto LAB_0002e55c;
      }
    }
    else {
      if (param_4 == 0xff) {
        if ((param_2 & 0x7fffff) == 0) {
LAB_0002e500:
          return (param_1 ^ param_2) & 0x80000000;
        }
        param_1 = param_2;
        goto LAB_0002e55c;
      }
      if ((param_1 & 0x7fffffff) != 0 && (param_2 & 0x7fffffff) != 0) {
        bVar8 = uVar2 == 0;
        uVar7 = param_1 & 0x80000000;
        while( true ) {
          if (bVar8) {
            param_1 = param_1 << 1;
            bVar8 = (param_1 & 0x800000) == 0;
          }
          if (!bVar8) break;
          uVar2 = uVar2 - 1;
        }
        param_1 = param_1 | uVar7;
        bVar8 = param_4 == 0;
        uVar7 = param_2 & 0x80000000;
        while( true ) {
          if (bVar8) {
            param_2 = param_2 << 1;
            bVar8 = (param_2 & 0x800000) == 0;
          }
          if (!bVar8) break;
          param_4 = param_4 - 1;
        }
        param_2 = param_2 | uVar7;
        goto LAB_0002e580;
      }
      if ((param_1 & 0x7fffffff) == 0) {
        if ((param_2 & 0x7fffffff) != 0) goto LAB_0002e500;
        goto LAB_0002e55c;
      }
    }
    param_1 = param_1 ^ param_2;
  }
  else {
LAB_0002e580:
    iVar3 = uVar2 - param_4;
    if ((param_2 & 0x7fffff) == 0) {
      param_1 = (param_1 ^ param_2) & 0x80000000 | param_1 & 0x7fffff;
      bVar9 = SCARRY4(iVar3,0x7f);
      iVar5 = iVar3 + 0x7f;
      bVar8 = iVar5 == 0;
      iVar6 = iVar5;
      if (!bVar8 && -0x80 < iVar3) {
        bVar9 = SBORROW4(0xff,iVar5);
        iVar6 = -iVar5 + 0xff;
        bVar8 = -iVar5 == -0xff;
      }
      if (!bVar8 && iVar6 < 0 == bVar9) {
        return param_1 | iVar5 * 0x800000;
      }
      param_1 = param_1 | 0x800000;
      uVar2 = 0;
      bVar9 = SBORROW4(iVar5,1);
      uVar4 = iVar3 + 0x7e;
      bVar8 = uVar4 == 0;
      uVar7 = uVar4;
    }
    else {
      uVar1 = (param_2 & 0x7fffff) << 5 | 0x10000000;
      uVar2 = (param_1 & 0x7fffff) << 5 | 0x10000000;
      param_1 = (param_1 ^ param_2) & 0x80000000;
      bVar8 = uVar1 <= uVar2;
      if (!bVar8) {
        uVar2 = uVar2 << 1;
      }
      uVar4 = iVar3 + 0x7d + (uint)bVar8;
      uVar7 = 0x800000;
      do {
        if (uVar1 <= uVar2) {
          uVar2 = uVar2 - uVar1;
          param_1 = param_1 | uVar7;
        }
        if (uVar1 >> 1 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 1);
          param_1 = param_1 | uVar7 >> 1;
        }
        if (uVar1 >> 2 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 2);
          param_1 = param_1 | uVar7 >> 2;
        }
        if (uVar1 >> 3 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 3);
          param_1 = param_1 | uVar7 >> 3;
        }
        uVar2 = uVar2 * 0x10;
        bVar8 = uVar2 == 0;
        if (!bVar8) {
          uVar7 = uVar7 >> 4;
          bVar8 = uVar7 == 0;
        }
      } while (!bVar8);
      bVar9 = SBORROW4(uVar4,0xfd);
      bVar8 = uVar4 == 0xfd;
      uVar7 = uVar4 - 0xfd;
      if (uVar4 < 0xfe) {
        uVar7 = param_1 + uVar4 * 0x800000 + (uint)(uVar1 <= uVar2);
        if (uVar2 == uVar1) {
          uVar7 = uVar7 & 0xfffffffe;
        }
        return uVar7;
      }
    }
    if (bVar8 || (int)uVar7 < 0 != bVar9) {
      if ((int)uVar4 < -0x18) {
        return param_1 & 0x80000000;
      }
      uVar1 = (param_1 << 1) >> (-uVar4 & 0xff);
      uVar7 = param_1 << (uVar4 + 0x20 & 0xff);
      uVar4 = (param_1 & 0x80000000 | uVar1 >> 1) + (uint)((byte)uVar1 & 1);
      if (uVar2 == 0 && (uVar7 & 0x7fffffff) == 0) {
        uVar4 = uVar4 & ~(uVar7 >> 0x1f);
      }
      return uVar4;
    }
  }
  return param_1 & 0x80000000 | 0x7f800000;
}



/* ---------------------------------------------------------------- */
/* __gtsf2 @ 0002e6c8  (8 bytes) */

uint __gtsf2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  
  uVar1 = param_1 * 2;
  uVar2 = param_2 * 2;
  if (((int)uVar1 >> 0x18 == -1 || (int)uVar2 >> 0x18 == -1) &&
     ((((int)uVar1 >> 0x18 == -1 && ((param_1 & 0x7fffff) != 0)) ||
      (((int)uVar2 >> 0x18 == -1 && ((param_2 & 0x7fffff) != 0)))))) {
    return 0xffffffff;
  }
  bVar4 = (param_2 & 0x7fffffff) == 0;
  bVar5 = uVar1 == 0 && bVar4;
  uVar3 = 0;
  if (uVar1 != 0 || !bVar4) {
    uVar3 = param_1 ^ param_2;
    bVar5 = uVar3 == 0;
  }
  bVar4 = -1 < (int)uVar3;
  if (bVar4) {
    param_1 = uVar1 + param_2 * -2;
    bVar5 = param_1 == 0;
  }
  if ((bVar4 && uVar1 >= uVar2) && !bVar5) {
    param_1 = (int)param_2 >> 0x1f;
  }
  if (!bVar4 || uVar1 < uVar2) {
    param_1 = ~((int)param_2 >> 0x1f);
  }
  if (!bVar5) {
    param_1 = param_1 | 1;
  }
  return param_1;
}



/* ---------------------------------------------------------------- */
/* __ltsf2 @ 0002e6d0  (8 bytes) */

uint __ltsf2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  
  uVar1 = param_1 * 2;
  uVar2 = param_2 * 2;
  if (((int)uVar1 >> 0x18 == -1 || (int)uVar2 >> 0x18 == -1) &&
     ((((int)uVar1 >> 0x18 == -1 && ((param_1 & 0x7fffff) != 0)) ||
      (((int)uVar2 >> 0x18 == -1 && ((param_2 & 0x7fffff) != 0)))))) {
    return 1;
  }
  bVar4 = (param_2 & 0x7fffffff) == 0;
  bVar5 = uVar1 == 0 && bVar4;
  uVar3 = 0;
  if (uVar1 != 0 || !bVar4) {
    uVar3 = param_1 ^ param_2;
    bVar5 = uVar3 == 0;
  }
  bVar4 = -1 < (int)uVar3;
  if (bVar4) {
    param_1 = uVar1 + param_2 * -2;
    bVar5 = param_1 == 0;
  }
  if ((bVar4 && uVar1 >= uVar2) && !bVar5) {
    param_1 = (int)param_2 >> 0x1f;
  }
  if (!bVar4 || uVar1 < uVar2) {
    param_1 = ~((int)param_2 >> 0x1f);
  }
  if (!bVar5) {
    param_1 = param_1 | 1;
  }
  return param_1;
}



/* ---------------------------------------------------------------- */
/* __nesf2 @ 0002e6d8  (100 bytes) */

uint __nesf2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  
  uVar1 = param_1 * 2;
  uVar2 = param_2 * 2;
  if (((int)uVar1 >> 0x18 == -1 || (int)uVar2 >> 0x18 == -1) &&
     ((((int)uVar1 >> 0x18 == -1 && ((param_1 & 0x7fffff) != 0)) ||
      (((int)uVar2 >> 0x18 == -1 && ((param_2 & 0x7fffff) != 0)))))) {
    return 1;
  }
  bVar4 = (param_2 & 0x7fffffff) == 0;
  bVar5 = uVar1 == 0 && bVar4;
  uVar3 = 0;
  if (uVar1 != 0 || !bVar4) {
    uVar3 = param_1 ^ param_2;
    bVar5 = uVar3 == 0;
  }
  bVar4 = -1 < (int)uVar3;
  if (bVar4) {
    param_1 = uVar1 + param_2 * -2;
    bVar5 = param_1 == 0;
  }
  if ((bVar4 && uVar1 >= uVar2) && !bVar5) {
    param_1 = (int)param_2 >> 0x1f;
  }
  if (!bVar4 || uVar1 < uVar2) {
    param_1 = ~((int)param_2 >> 0x1f);
  }
  if (!bVar5) {
    param_1 = param_1 | 1;
  }
  return param_1;
}



/* ---------------------------------------------------------------- */
/* __aeabi_cfrcmple @ 0002e73c  (16 bytes) */

void __aeabi_cfrcmple(undefined4 param_1,undefined4 param_2)

{
  __aeabi_cfcmpeq(param_2,param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_cfcmpeq @ 0002e74c  (20 bytes) */

undefined8 __aeabi_cfcmpeq(undefined4 param_1,undefined4 param_2)

{
  __nesf2();
  return CONCAT44(param_2,param_1);
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpeq @ 0002e760  (20 bytes) */

undefined1 __aeabi_fcmpeq(void)

{
  undefined1 in_ZR;
  
  __aeabi_cfcmpeq();
  return in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmplt @ 0002e774  (20 bytes) */

bool __aeabi_fcmplt(void)

{
  undefined1 in_CY;
  
  __aeabi_cfcmpeq();
  return !(bool)in_CY;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmple @ 0002e788  (20 bytes) */

bool __aeabi_fcmple(void)

{
  undefined1 in_ZR;
  undefined1 in_CY;
  
  __aeabi_cfcmpeq();
  return !(bool)in_CY || (bool)in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpge @ 0002e79c  (20 bytes) */

bool __aeabi_fcmpge(void)

{
  undefined1 in_ZR;
  undefined1 in_CY;
  
  __aeabi_cfrcmple();
  return !(bool)in_CY || (bool)in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpgt @ 0002e7b0  (20 bytes) */

bool __aeabi_fcmpgt(void)

{
  undefined1 in_CY;
  
  __aeabi_cfrcmple();
  return !(bool)in_CY;
}



/* ---------------------------------------------------------------- */
/* __aeabi_f2iz @ 0002e7c4  (92 bytes) */

uint __aeabi_f2iz(uint param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_1 << 1 < 0x7f000000) {
    return 0;
  }
  uVar2 = (param_1 & 0x7fffffff) >> 0x17;
  iVar1 = -uVar2;
  uVar3 = iVar1 + 0x9e;
  if (uVar2 < 0x9f && uVar3 != 0) {
    uVar2 = (param_1 << 8 | 0x80000000) >> (uVar3 & 0xff);
    if ((param_1 & 0x80000000) != 0) {
      uVar2 = -uVar2;
    }
    return uVar2;
  }
  if ((iVar1 == -0xff) && ((param_1 & 0x7fffff) != 0)) {
    return 0;
  }
  param_1 = param_1 & 0x80000000;
  if (param_1 == 0) {
    param_1 = 0x7fffffff;
  }
  return param_1;
}



/* ---------------------------------------------------------------- */
/* __aeabi_ldiv0 @ 0002e820  (16 bytes) */

void __aeabi_ldiv0(void)

{
  raise(8);
  return;
}



/* ---------------------------------------------------------------- */
/* _fini @ 0002e830  (8 bytes) */

void _fini(void)

{
  return;
}



