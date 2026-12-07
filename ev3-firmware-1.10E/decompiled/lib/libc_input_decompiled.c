/* libc_input.so : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* _init @ 000118e0  (12 bytes) */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  iVar1 = call_gmon_start();
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* call_gmon_start @ 00011ca8  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x00011cbc) */

void processEntry call_gmon_start(void)

{
  __gmon_start__();
  return;
}



/* ---------------------------------------------------------------- */
/* __do_global_dtors_aux @ 00011ccc  (68 bytes) */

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
/* frame_dummy @ 00011d20  (56 bytes) */

/* WARNING: Removing unreachable block (ram,0x00011d4c) */

void frame_dummy(void)

{
  if (__JCR_END__ == 0) {
    return;
  }
  _Jv_RegisterClasses(&__JCR_END__);
  return;
}



/* ---------------------------------------------------------------- */
/* Memcpy @ 00011d64  (320 bytes) */

void Memcpy(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  uint local_24;
  undefined4 *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  undefined4 *local_c;
  
  local_24 = param_3;
  if ((((param_3 & 3) == 0) && (((uint)param_1 & 3) == 0)) && (((uint)param_2 & 3) == 0)) {
    local_10 = param_1;
    local_c = param_2;
    for (; local_24 != 0; local_24 = local_24 - 4) {
      *local_10 = *local_c;
      local_10 = local_10 + 1;
      local_c = local_c + 1;
    }
  }
  else if ((((param_3 & 1) == 0) && (((uint)param_1 & 1) == 0)) && (((uint)param_2 & 1) == 0)) {
    local_18 = param_1;
    local_14 = param_2;
    for (; local_24 != 0; local_24 = local_24 - 2) {
      *(undefined2 *)local_18 = *(undefined2 *)local_14;
      local_18 = (undefined4 *)((int)local_18 + 2);
      local_14 = (undefined4 *)((int)local_14 + 2);
    }
  }
  else {
    memcpy(param_1,param_2,param_3);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* ClrLayer @ 00011ea4  (140 bytes) */

void ClrLayer(void)

{
  ExecuteByteCode(CLR_LAYER_CLR_CHANGES,0,0);
  ExecuteByteCode(&CLR_LAYER_CLR_BUMBED,0,0);
  ExecuteByteCode(&CLR_LAYER_OUTPUT_RESET,0,0);
  ExecuteByteCode(&CLR_LAYER_OUTPUT_CLR_COUNT,0,0);
  ExecuteByteCode(CLR_LAYER_INPUT_WRITE,0,0);
  return;
}



/* ---------------------------------------------------------------- */
/* StopLayer @ 00011f48  (44 bytes) */

void StopLayer(void)

{
  ExecuteByteCode(&STOP_LAYER,0,0);
  return;
}



/* ---------------------------------------------------------------- */
/* cInputExpandDevice @ 00011f7c  (280 bytes) */

undefined4 cInputExpandDevice(char param_1,undefined1 *param_2,char *param_3,undefined1 *param_4)

{
  int iVar1;
  char local_11;
  undefined4 local_c;
  
  local_c = 2;
  if ((-1 < param_1) && (param_1 < ' ')) {
    if (param_1 < '\x10') {
      *param_4 = 0;
      *param_3 = param_1 % '\x04';
      local_11 = param_1;
    }
    else {
      *param_4 = 1;
      local_11 = param_1 + -0x10;
      *param_3 = local_11 % '\x04';
      *param_3 = *param_3 + '\x10';
    }
    iVar1 = (int)local_11;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 3;
    }
    *param_2 = (char)(iVar1 >> 2);
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cInputCompressDevice @ 00012094  (236 bytes) */

undefined4 cInputCompressDevice(char *param_1,char param_2,byte param_3)

{
  undefined4 local_c;
  
  local_c = 2;
  if (param_3 < 0x10) {
    *param_1 = param_2 << 2;
    *param_1 = *param_1 + param_3;
  }
  else {
    *param_1 = param_2 << 2;
    *param_1 = *param_1 + param_3;
  }
  if ((-1 < *param_1) && (*param_1 < ' ')) {
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cInputInsertNewIicString @ 00012180  (1236 bytes) */

int cInputInsertNewIicString
              (char param_1,char param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5,
              undefined4 param_6,undefined1 param_7,undefined4 param_8,undefined1 param_9)

{
  int iVar1;
  int local_14;
  int local_10;
  ushort local_a;
  
  local_10 = 2;
  local_a = 0;
  if (((param_1 < '\0') || (param_2 < '\0')) || ('\a' < param_2)) {
    printf("Iic  error %d: m=%d IIC\r\n",(int)param_1,(int)param_2);
  }
  else {
    while ((local_a < (ushort)InputInstance._93200_2_ && (local_10 != 1))) {
      if ((param_1 == *(char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 4)) &&
         (param_2 == *(char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 5))) {
        local_10 = 1;
      }
      local_a = local_a + 1;
    }
    if (((local_10 != 1) && ((ushort)InputInstance._93200_2_ < 0x400)) &&
       (iVar1 = cMemoryRealloc(InputInstance._93204_4_,&local_14,
                               ((ushort)InputInstance._93200_2_ + 1) * 0x2c), iVar1 == 0)) {
      InputInstance._93204_4_ = local_14;
      *(char *)(local_14 + (uint)local_a * 0x2c + 4) = param_1;
      *(char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 5) = param_2;
      snprintf((char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 6),9,"%s",param_3);
      snprintf((char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0xf),9,"%s",param_4);
      *(undefined1 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x18) = param_5;
      *(undefined4 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x1c) = param_6;
      *(undefined1 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x20) = param_7;
      *(undefined4 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x24) = param_8;
      *(undefined1 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x28) = param_9;
      InputInstance._93200_2_ = InputInstance._93200_2_ + 1;
      local_10 = 0;
    }
    if (local_10 == 2) {
      LogErrorNumber(1);
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cInputGetIicString @ 00012670  (944 bytes) */

int cInputGetIicString(char param_1,char param_2,int param_3)

{
  int local_10;
  ushort local_a;
  
  local_10 = 2;
  local_a = 0;
  *(undefined1 *)(param_3 + 0x18) = 0;
  *(undefined4 *)(param_3 + 0x1c) = 0;
  *(undefined1 *)(param_3 + 0x20) = 0;
  *(undefined4 *)(param_3 + 0x24) = 0;
  *(undefined1 *)(param_3 + 0x28) = 0;
  if (((-1 < param_1) && (-1 < param_2)) && (param_2 < '\b')) {
    while ((local_a < (ushort)InputInstance._93200_2_ && (local_10 != 0))) {
      if ((param_1 == *(char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 4)) &&
         (param_2 == *(char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 5))) {
        *(char *)(param_3 + 4) = param_1;
        *(char *)(param_3 + 5) = param_2;
        snprintf((char *)(param_3 + 6),0x21,"%s",InputInstance._93204_4_ + (uint)local_a * 0x2c + 6)
        ;
        snprintf((char *)(param_3 + 0xf),0x21,"%s",
                 InputInstance._93204_4_ + (uint)local_a * 0x2c + 0xf);
        *(undefined1 *)(param_3 + 0x18) =
             *(undefined1 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x18);
        *(undefined4 *)(param_3 + 0x1c) =
             *(undefined4 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x1c);
        *(undefined1 *)(param_3 + 0x20) =
             *(undefined1 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x20);
        *(undefined4 *)(param_3 + 0x24) =
             *(undefined4 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x24);
        *(undefined1 *)(param_3 + 0x28) =
             *(undefined1 *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0x28);
        local_10 = 0;
      }
      local_a = local_a + 1;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cInputChangeTypeData @ 00012a34  (484 bytes) */

int cInputChangeTypeData(char param_1,char param_2,char param_3,char param_4)

{
  int local_10;
  ushort local_a;
  
  local_10 = 2;
  local_a = 0;
  if (((((-1 < param_1) && (-1 < param_2)) && (param_2 < '\b')) &&
      ((-1 < param_3 && (-1 < param_4)))) && (param_4 < '\b')) {
    while ((local_a < (ushort)InputInstance._93194_2_ && (local_10 != 0))) {
      if ((param_1 == *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xc)) &&
         (param_2 == *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xe))) {
        *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xc) = param_3;
        *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xe) = param_4;
        local_10 = 0;
      }
      local_a = local_a + 1;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cInputGetNewTypeDataPointer @ 00012c28  (912 bytes) */

int cInputGetNewTypeDataPointer(char *param_1,char param_2,char param_3,char param_4,int *param_5)

{
  int iVar1;
  int local_10;
  ushort local_a;
  
  local_10 = 2;
  local_a = 0;
  *param_5 = 0;
  if (((param_2 < '\0') || (param_3 < '\0')) || ('\a' < param_3)) {
    printf("Type error %d: m=%d c=%d n=%s\r\n",(int)param_2,(int)param_3,(int)param_4,param_1);
  }
  else {
    while ((local_a < (ushort)InputInstance._93194_2_ && (local_10 != 1))) {
      if ((param_2 == *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xc)) &&
         ((param_3 == *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xe) &&
          (param_4 == *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xd))))) {
        *param_5 = InputInstance._93196_4_ + (uint)local_a * 0x38;
        local_10 = 1;
      }
      local_a = local_a + 1;
    }
    if (((local_10 != 1) && ((ushort)InputInstance._93194_2_ < 0x400)) &&
       (iVar1 = cMemoryRealloc(InputInstance._93196_4_,param_5,
                               ((ushort)InputInstance._93194_2_ + 1) * 0x38), iVar1 == 0)) {
      InputInstance._93196_4_ = *param_5;
      *param_5 = InputInstance._93196_4_ + (uint)(ushort)InputInstance._93194_2_ * 0x38;
      InputInstance[param_2 + 0x16b89] = InputInstance[param_2 + 0x16b89] + '\x01';
      InputInstance._93194_2_ = InputInstance._93194_2_ + 1;
      local_10 = 0;
    }
    if (local_10 == 2) {
      LogErrorNumber(1);
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cInputInsertTypeData @ 00012fd4  (1724 bytes) */

int cInputInsertTypeData(char *param_1,char param_2)

{
  undefined4 *local_49c;
  undefined4 local_498;
  undefined4 uStack_494;
  undefined4 uStack_490;
  undefined4 local_48c;
  undefined4 local_488;
  undefined4 uStack_484;
  undefined4 uStack_480;
  undefined4 uStack_47c;
  undefined4 local_478;
  undefined4 uStack_474;
  undefined4 uStack_470;
  undefined4 uStack_46c;
  undefined4 local_468;
  undefined4 uStack_464;
  char local_460 [4];
  uint local_45c;
  char local_458 [4];
  uint local_454;
  char local_450 [4];
  uint local_44c;
  undefined2 local_448 [2];
  undefined1 local_444 [4];
  undefined1 local_440 [4];
  undefined1 local_43c [4];
  undefined1 local_438 [4];
  undefined1 local_434 [4];
  undefined1 local_430 [4];
  char local_42c [4];
  char local_428 [4];
  undefined2 local_424 [2];
  char acStack_420 [256];
  char acStack_320 [256];
  char local_220 [256];
  char acStack_120 [256];
  int local_20;
  int local_1c;
  
  local_20 = 2;
  local_1c = sscanf(param_1,"%u %u %s %u %u %u %u %u %u %x %f %f %f %f %f %f %u %u %s",
                    (uint *)local_424,(uint *)local_42c,acStack_120,(uint *)local_430,
                    (uint *)local_434,(uint *)local_438,(uint *)local_43c,(uint *)local_440,
                    (uint *)local_428,(uint *)local_444,(double *)&uStack_484,(double *)&uStack_480,
                    (double *)&uStack_47c,(double *)&local_478,(double *)&uStack_474,
                    (double *)&uStack_470,(uint *)local_448,&local_44c,local_220);
  if (local_1c == 0x13) {
    local_48c = CONCAT22((short)(CONCAT13(local_430[0],CONCAT12(local_42c[0],local_424[0])) >> 0x10)
                         ,CONCAT11(local_428[0],(char)local_424[0]));
    local_488 = CONCAT13(local_440[0],CONCAT12(local_43c[0],CONCAT11(local_438[0],local_434[0])));
    local_468 = CONCAT31(local_468._1_3_,local_444[0]);
    uStack_46c = CONCAT22(uStack_46c._2_2_,local_448[0]);
    local_20 = cInputGetNewTypeDataPointer
                         (acStack_120,(int)(char)local_424[0],(int)local_42c[0],(int)local_428[0],
                          &local_49c);
    if ((local_20 == 0) || ((param_2 != '\0' && (local_20 == 1)))) {
      *local_49c = local_498;
      local_49c[1] = uStack_494;
      local_49c[2] = uStack_490;
      local_49c[3] = local_48c;
      local_49c[4] = local_488;
      local_49c[5] = uStack_484;
      local_49c[6] = uStack_480;
      local_49c[7] = uStack_47c;
      local_49c[8] = local_478;
      local_49c[9] = uStack_474;
      local_49c[10] = uStack_470;
      local_49c[0xb] = uStack_46c;
      local_49c[0xc] = local_468;
      local_49c[0xd] = uStack_464;
      for (local_1c = 0; (acStack_120[local_1c] != '\0' && (local_1c < 0xb));
          local_1c = local_1c + 1) {
        if (acStack_120[local_1c] == '_') {
          *(undefined1 *)((int)local_49c + local_1c) = 0x20;
        }
        else {
          *(char *)((int)local_49c + local_1c) = acStack_120[local_1c];
        }
      }
      *(undefined1 *)((int)local_49c + local_1c) = 0;
      if (local_220[0] == '_') {
        *(undefined1 *)((int)local_49c + 0x31) = 0;
      }
      else {
        for (local_1c = 0; (local_220[local_1c] != '\0' && (local_1c < 4)); local_1c = local_1c + 1)
        {
          if (local_220[local_1c] == '_') {
            *(undefined1 *)((int)local_49c + local_1c + 0x31) = 0x20;
          }
          else {
            *(char *)((int)local_49c + local_1c + 0x31) = local_220[local_1c];
          }
        }
        *(undefined1 *)((int)local_49c + local_1c + 0x31) = 0;
      }
      if (local_48c._1_1_ == 'x') {
        local_1c = sscanf(param_1,
                          "%u %u %s %u %u %u %u %u %u %x %f %f %f %f %f %f %u %u %s %s %s %u %X %u %X %d"
                          ,(uint *)local_424,(uint *)local_42c,acStack_120,(uint *)local_430,
                          (uint *)local_434,(uint *)local_438,(uint *)local_43c,(uint *)local_440,
                          (uint *)local_428,(uint *)local_444,(double *)&uStack_484,
                          (double *)&uStack_480,(double *)&uStack_47c,(double *)&local_478,
                          (double *)&uStack_474,(double *)&uStack_470,(uint *)local_448,&local_44c,
                          local_220,acStack_320,acStack_420,(uint *)local_450,&local_454,
                          (uint *)local_458,&local_45c,(int *)local_460);
        if (local_1c == 0x1a) {
          cInputInsertNewIicString
                    ((int)(char)local_424[0],(int)local_42c[0],acStack_320,acStack_420,
                     (int)local_450[0],local_454,(int)local_458[0],local_45c,(int)local_460[0]);
        }
      }
    }
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* cInputInsertTypeDataFile @ 000136ac  (204 bytes) */

undefined4 cInputInsertTypeDataFile(char *param_1)

{
  char local_114 [255];
  undefined1 local_15;
  undefined4 local_14;
  FILE *local_10;
  char *local_c;
  
  local_14 = 2;
  local_10 = fopen(param_1,"r");
  if (local_10 != (FILE *)0x0) {
    do {
      local_c = fgets(local_114,0xff,local_10);
      local_15 = 0;
      if (((local_c != (char *)0x0) && (local_114[0] != '/')) && (local_114[0] != '*')) {
        cInputInsertTypeData(local_114,0);
      }
    } while (local_c != (char *)0x0);
    fclose(local_10);
    local_14 = 0;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cInputTypeDataInit @ 00013780  (1072 bytes) */

void cInputTypeDataInit(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  char acStack_10b [255];
  ushort local_c;
  char local_9;
  
  local_9 = '\0';
  for (local_c = 0; local_c < 0x80; local_c = local_c + 1) {
    InputInstance[local_c + 0x16b89] = 0;
  }
  local_c = 0;
  while (((uint)local_c < (ushort)InputInstance._93194_2_ + 1 &&
         (TypeDefault[(uint)local_c * 0x38] != '\0'))) {
    puVar1 = (undefined4 *)(InputInstance._93196_4_ + (uint)local_c * 0x38);
    iVar2 = (uint)local_c * 0x38;
    uVar3 = *(undefined4 *)(TypeDefault + iVar2 + 4);
    uVar4 = *(undefined4 *)(TypeDefault + iVar2 + 8);
    uVar5 = *(undefined4 *)(&DAT_0002027c + iVar2);
    *puVar1 = *(undefined4 *)(TypeDefault + iVar2);
    puVar1[1] = uVar3;
    puVar1[2] = uVar4;
    puVar1[3] = uVar5;
    uVar3 = *(undefined4 *)(&DAT_00020284 + iVar2);
    uVar4 = *(undefined4 *)(&DAT_00020288 + iVar2);
    uVar5 = *(undefined4 *)(&DAT_0002028c + iVar2);
    puVar1[4] = *(undefined4 *)(&DAT_00020280 + iVar2);
    puVar1[5] = uVar3;
    puVar1[6] = uVar4;
    puVar1[7] = uVar5;
    uVar3 = *(undefined4 *)(&DAT_00020294 + iVar2);
    uVar4 = *(undefined4 *)(&DAT_00020298 + iVar2);
    uVar5 = *(undefined4 *)(&DAT_0002029c + iVar2);
    puVar1[8] = *(undefined4 *)(&DAT_00020290 + iVar2);
    puVar1[9] = uVar3;
    puVar1[10] = uVar4;
    puVar1[0xb] = uVar5;
    uVar3 = *(undefined4 *)(&DAT_000202a4 + iVar2);
    puVar1[0xc] = *(undefined4 *)(&DAT_000202a0 + iVar2);
    puVar1[0xd] = uVar3;
    snprintf((char *)(InputInstance._93196_4_ + (uint)local_c * 0x38),0xc,"%s",
             TypeDefault + (uint)local_c * 0x38);
    if (*(char *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0xc) == '~') {
      InputInstance._93060_2_ = local_c;
    }
    if (*(char *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0xc) == '}') {
      InputInstance._93062_2_ = local_c;
    }
    iVar2 = (int)*(char *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0xc);
    InputInstance[iVar2 + 0x16b89] = InputInstance[iVar2 + 0x16b89] + '\x01';
    local_c = local_c + 1;
  }
  snprintf(acStack_10b,0x78,"%s/%s%s","../sys/settings","typedata",".rcf");
  iVar2 = cInputInsertTypeDataFile(acStack_10b);
  if (iVar2 == 0) {
    local_9 = '\x01';
  }
  for (local_c = 0x32; local_c < 99; local_c = local_c + 1) {
    snprintf(acStack_10b,0x78,"%s/%s%02d%s","../sys/settings","typedata",(uint)local_c,".rcf");
    iVar2 = cInputInsertTypeDataFile(acStack_10b);
    if (iVar2 == 0) {
      local_9 = '\x01';
    }
  }
  if (local_9 == '\0') {
    LogErrorNumber(2);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputSetupDevice @ 00013be8  (792 bytes) */

undefined4
cInputSetupDevice(char param_1,undefined1 param_2,short param_3,char param_4,undefined4 param_5,
                 char param_6,undefined4 param_7,undefined4 *param_8)

{
  char local_15;
  short local_14;
  char local_9;
  
  InputInstance._90856_4_ = *param_8;
  if (param_1 < '\x04') {
    if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == 'x') {
      if ((int)InputInstance._90720_4_ < 3) {
        InputInstance._90856_4_ = 2;
      }
      else {
        local_15 = param_4;
        if (' ' < param_4) {
          local_15 = ' ';
        }
        if (' ' < param_6) {
          param_6 = ' ';
        }
        if (param_6 < -0x20) {
          param_6 = -0x20;
        }
        local_14 = param_3;
        if (param_3 != 0) {
          if (param_3 < 10) {
            local_14 = 10;
          }
          if (1000 < local_14) {
            local_14 = 1000;
          }
        }
        InputInstance._90862_2_ = local_14;
        InputInstance[0x162f0] = local_15;
        InputInstance[0x16311] = param_6;
        InputInstance[0x162ec] = param_1;
        InputInstance[0x162ed] = param_2;
        Memcpy(0x366d9,param_5,(int)local_15);
        ioctl(InputInstance._90720_4_,0xc04c6905,0x366d0);
        if (InputInstance._90856_4_ == 0) {
          local_9 = InputInstance[0x16311];
          if (InputInstance[0x16311] < '\0') {
            local_9 = -InputInstance[0x16311];
          }
          Memcpy(param_7,0x366fa,(int)local_9);
        }
      }
    }
    else {
      InputInstance._90856_4_ = 2;
    }
  }
  else {
    InputInstance._90856_4_ = 2;
  }
  *param_8 = InputInstance._90856_4_;
  return InputInstance._90856_4_;
}



/* ---------------------------------------------------------------- */
/* cInputFindDumbInputDevice @ 00013f30  (636 bytes) */

int cInputFindDumbInputDevice(char param_1,char param_2,char param_3,ushort *param_4)

{
  ushort uVar1;
  uint uVar2;
  int local_14;
  ushort local_c;
  
  local_14 = 2;
  local_c = 0;
  uVar2 = (*(short *)(InputInstance._5204_4_ + param_1 * 2) * 5000) / 0xfff;
  while ((local_c < (ushort)InputInstance._93194_2_ && (local_14 != 0))) {
    if ((*(char *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0xd) == 'y') &&
       (((uVar1 = *(ushort *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0x2e), 0x31 < uVar1
         && ((int)(uVar1 - 0x32) <= (int)(uVar2 & 0xffff))) && ((uVar2 & 0xffff) < uVar1 + 0x32))))
    {
      if (param_2 == '}') {
        *param_4 = local_c;
      }
      else if (param_2 == *(char *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0xc)) {
        *param_4 = local_c;
      }
      if (param_3 == *(char *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0xe)) {
        *param_4 = local_c;
        local_14 = 0;
      }
    }
    local_c = local_c + 1;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cInputFindDumbOutputDevice @ 000141c4  (484 bytes) */

int cInputFindDumbOutputDevice(char param_1,undefined4 param_2,char param_3,ushort *param_4)

{
  ushort uVar1;
  ushort uVar2;
  int local_14;
  ushort local_c;
  
  local_14 = 2;
  local_c = 0;
  uVar1 = *(ushort *)(InputInstance._5204_4_ + (param_1 + 0x9fc) * 2);
  while ((local_c < (ushort)InputInstance._93194_2_ && (local_14 != 0))) {
    if (((*(char *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0xd) == '{') &&
        (((uVar2 = *(ushort *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0x2e), 99 < uVar2 &&
          ((int)(uVar2 - 100) <= (int)(uint)uVar1)) && ((uint)uVar1 < uVar2 + 100)))) &&
       (*param_4 = local_c,
       param_3 == *(char *)(InputInstance._93196_4_ + (uint)local_c * 0x38 + 0xe))) {
      *param_4 = local_c;
      local_14 = 0;
    }
    local_c = local_c + 1;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cInputFindDevice @ 000143bc  (316 bytes) */

int cInputFindDevice(char param_1,char param_2,ushort *param_3)

{
  int local_10;
  ushort local_a;
  
  local_10 = 2;
  local_a = 0;
  while ((local_a < (ushort)InputInstance._93194_2_ && (local_10 != 0))) {
    if ((param_1 == *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xc)) &&
       (*param_3 = local_a,
       param_2 == *(char *)(InputInstance._93196_4_ + (uint)local_a * 0x38 + 0xe))) {
      *param_3 = local_a;
      local_10 = 0;
    }
    local_a = local_a + 1;
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cInputResetDevice @ 00014508  (564 bytes) */

void cInputResetDevice(char param_1,ushort param_2)

{
  ushort local_a;
  
  InputInstance[param_1 + 0x16341] =
       *(undefined1 *)(InputInstance._93196_4_ + (uint)param_2 * 0x38 + 0xc);
  InputInstance[param_1 + 0x16361] =
       *(undefined1 *)(InputInstance._93196_4_ + (uint)param_2 * 0x38 + 0xe);
  *(undefined2 *)(InputInstance + (param_1 + 0x58e) * 0x40 + 4) =
       *(undefined2 *)(InputInstance._93196_4_ + (uint)param_2 * 0x38 + 0x2c);
  *(undefined4 *)(InputInstance + param_1 * 0x40 + 0x16390) = 1;
  *(ushort *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8) = param_2;
  if (InputInstance[param_1 + 0x16341] != '}') {
    for (local_a = 0; local_a < 5; local_a = local_a + 1) {
      InputInstance[local_a + 0x1633c] = InputInstance[local_a + 0x1633c] + '\x01';
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputSetDeviceType @ 00014758  (2840 bytes) */

void cInputSetDeviceType(char param_1,char param_2,char param_3)

{
  int iVar1;
  char local_2a;
  char local_21;
  char local_20;
  char local_1f;
  short local_1e;
  undefined1 auStack_1b [4];
  undefined1 auStack_17 [5];
  ushort local_12;
  
  iVar1 = cInputExpandDevice((int)param_1,&local_1f,&local_20,&local_21);
  if (iVar1 == 0) {
    local_2a = param_2;
    if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == '~') {
      local_2a = '~';
    }
    local_1e = InputInstance._93062_2_;
    if (local_1f == '\0') {
      if (local_21 == '\0') {
        if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == 'y') {
          cInputFindDumbInputDevice((int)param_1,(int)local_2a,(int)param_3,&local_1e);
        }
        if (InputInstance._93062_2_ == local_1e) {
          cInputFindDevice((int)local_2a,(int)param_3,&local_1e);
        }
        if (*(short *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8) != local_1e) {
          cInputResetDevice((int)param_1,local_1e);
          *(byte *)(InputInstance._47952_4_ + (int)param_1 + 0xa670) =
               *(byte *)(InputInstance._47952_4_ + (int)param_1 + 0xa670) & 0xf7;
          *(byte *)(InputInstance._90704_4_ + (int)param_1 + 0xa670) =
               *(byte *)(InputInstance._90704_4_ + (int)param_1 + 0xa670) & 0xf7;
          *(undefined1 *)(InputInstance._5204_4_ + (int)param_1 + 0x1420) = 0;
          if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == 'x') {
            cInputGetIicString((int)(char)InputInstance[param_1 + 0x16341],
                               (int)(char)InputInstance[param_1 + 0x16361],0x37000);
            InputInstance._93210_2_ = *(undefined2 *)(InputInstance + (param_1 + 0x58e) * 0x40 + 4);
            InputInstance[0x16c18] = param_1;
            if (((InputInstance[0x16c30] != '\0') || (InputInstance[0x16c38] != '\0')) &&
               (2 < (int)InputInstance._90720_4_)) {
              ioctl(InputInstance._90720_4_,0xc02c6906,0x37000);
            }
          }
          for (local_12 = 0; local_12 < 4; local_12 = local_12 + 1) {
            auStack_1b[local_12] = 0x2d;
          }
          auStack_1b[local_12] = 0;
          auStack_1b[param_1] =
               *(undefined1 *)
                (InputInstance._93196_4_ +
                 (uint)*(ushort *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8) * 0x38 + 0x30);
          if (2 < (int)InputInstance._90716_4_) {
            write(InputInstance._90716_4_,auStack_1b,4);
          }
          for (local_12 = 0; local_12 < 4; local_12 = local_12 + 1) {
            InputInstance[local_12 + 0x16264] = InputInstance[(local_12 + 0x58e) * 0x40 + 10];
            InputInstance[local_12 + 0x16268] =
                 *(undefined1 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_12 + 0x58e) * 0x40 + 8) * 0x38 + 0xc);
            InputInstance[local_12 + 0x1626c] =
                 *(undefined1 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_12 + 0x58e) * 0x40 + 8) * 0x38 + 0xe);
          }
          if (2 < (int)InputInstance._90708_4_) {
            ioctl(InputInstance._90708_4_,0xc00c7500,0x3664c);
          }
          if (2 < (int)InputInstance._90720_4_) {
            ioctl(InputInstance._90720_4_,0xc00c6902,0x3664c);
          }
        }
      }
      else {
        if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == '{') {
          cInputFindDumbOutputDevice((int)param_1,(int)local_2a,(int)param_3,&local_1e);
        }
        if (InputInstance._93062_2_ == local_1e) {
          cInputFindDevice((int)local_2a,(int)param_3,&local_1e);
        }
        if (*(short *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8) != local_1e) {
          cInputResetDevice((int)param_1,local_1e);
          for (local_12 = 0; local_12 < 4; local_12 = local_12 + 1) {
            auStack_1b[local_12] = InputInstance[local_12 + 0x16351];
          }
          auStack_1b[local_12] = 0;
          cOutputSetTypes(auStack_1b);
        }
      }
    }
    else {
      cInputFindDevice((int)local_2a,(int)param_3,&local_1e);
      if (*(short *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8) != local_1e) {
        if (((InputInstance[(param_1 + 0x58e) * 0x40 + 10] == '~') ||
            (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == '\x7f')) ||
           (InputInstance[param_1 + 0x16341] == '}')) {
          cInputResetDevice((int)param_1,local_1e);
        }
        else {
          iVar1 = cDaisyReady();
          if (iVar1 == 1) {
            *(undefined4 *)(InputInstance + param_1 * 0x40 + 0x16390) = 1;
          }
          else {
            cInputResetDevice((int)param_1,local_1e);
            *(undefined2 *)(InputInstance + (param_1 + 0x58e) * 0x40 + 4) = 10;
            cInputComSetDeviceType
                      ((int)local_1f,(int)local_20,(int)(char)InputInstance[param_1 + 0x16341],
                       (int)(char)InputInstance[param_1 + 0x16361]);
          }
        }
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputCalDataInit @ 000152d0  (392 bytes) */

void cInputCalDataInit(void)

{
  ssize_t sVar1;
  char acStack_86 [120];
  char local_e;
  char local_d;
  int local_c;
  
  snprintf(acStack_86,0x78,"%s/%s%s","../sys/settings","caldata",".rcf");
  local_c = open(acStack_86,0);
  if (2 < local_c) {
    sVar1 = read(local_c,InputInstance + 0x16c48,0x2fa0);
    if (sVar1 == 0x2fa0) {
      close(local_c);
    }
    else {
      close(local_c);
      local_c = -1;
    }
  }
  if (local_c < 0) {
    for (local_e = '\0'; local_e != '\x7f'; local_e = local_e + '\x01') {
      for (local_d = '\0'; local_d < '\b'; local_d = local_d + '\x01') {
        InputInstance[local_d * 0xc + local_e * 0x60 + 0x16c48] = 0;
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputCalDataExit @ 00015478  (200 bytes) */

void cInputCalDataExit(void)

{
  char acStack_84 [120];
  int local_c;
  
  snprintf(acStack_84,0x78,"%s/%s%s","../sys/settings","caldata",".rcf");
  local_c = open(acStack_84,0x241,0x1a4);
  if (2 < local_c) {
    write(local_c,InputInstance + 0x16c48,0x2fa0);
    close(local_c);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputCalcFullScale @ 00015564  (264 bytes) */

void cInputCalcFullScale(ushort *param_1,ushort param_2,undefined1 param_3,char param_4)

{
  ushort uVar1;
  
  if (*param_1 < param_2) {
    *param_1 = 0;
  }
  else {
    *param_1 = *param_1 - param_2;
  }
  uVar1 = __aeabi_idiv((uint)*param_1 * 100,param_3);
  *param_1 = uVar1;
  if (0x3ff < *param_1) {
    *param_1 = 0x3ff;
  }
  if (param_4 == '\x01') {
    *param_1 = 0x3ff - *param_1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputCalibrateColor @ 00015670  (560 bytes) */

void cInputCalibrateColor(int param_1,undefined2 *param_2)

{
  byte local_9;
  
  if (*(ushort *)(param_1 + 0x3c) < *(ushort *)(param_1 + 0x32)) {
    local_9 = 2;
  }
  else if (*(ushort *)(param_1 + 0x3c) < *(ushort *)(param_1 + 0x30)) {
    local_9 = 1;
  }
  else {
    local_9 = 0;
  }
  *param_2 = 0;
  if (*(ushort *)(param_1 + 0x3c) < *(ushort *)(param_1 + 0x36)) {
    *param_2 = (short)(((uint)*(ushort *)(param_1 + 0x36) - (uint)*(ushort *)(param_1 + 0x3c)) *
                       *(int *)(param_1 + (uint)local_9 * 0x10) >> 0x10);
  }
  param_2[1] = 0;
  if (*(ushort *)(param_1 + 0x3c) < *(ushort *)(param_1 + 0x38)) {
    param_2[1] = (short)(((uint)*(ushort *)(param_1 + 0x38) - (uint)*(ushort *)(param_1 + 0x3c)) *
                         *(int *)(param_1 + ((uint)local_9 * 4 + 1) * 4) >> 0x10);
  }
  param_2[2] = 0;
  if (*(ushort *)(param_1 + 0x3c) < *(ushort *)(param_1 + 0x3a)) {
    param_2[2] = (short)(((uint)*(ushort *)(param_1 + 0x3a) - (uint)*(ushort *)(param_1 + 0x3c)) *
                         *(int *)(param_1 + ((uint)local_9 * 2 + 1) * 8) >> 0x10);
  }
  param_2[3] = *(undefined2 *)(param_1 + 0x3c);
  cInputCalcFullScale(param_2 + 3,0xd6,0x5c,0);
  param_2[3] = (short)((uint)(ushort)param_2[3] * *(int *)(param_1 + (uint)local_9 * 0x10 + 0xc) >>
                      0x10);
  return;
}



/* ---------------------------------------------------------------- */
/* cInputCalculateColor @ 000158a0  (1244 bytes) */

undefined4 cInputCalculateColor(int param_1)

{
  undefined4 local_c;
  
  __divsf3(0,0);
  if ((*(ushort *)(param_1 + 0x42) < *(ushort *)(param_1 + 0x3e)) &&
     (*(ushort *)(param_1 + 0x40) < *(ushort *)(param_1 + 0x3e))) {
    if ((*(ushort *)(param_1 + 0x3e) < 0x41) ||
       ((*(ushort *)(param_1 + 0x44) < 0x28 && (*(ushort *)(param_1 + 0x3e) < 0x6e)))) {
      local_c = 0x3f800000;
    }
    else if (((uint)(*(ushort *)(param_1 + 0x42) >> 2) + (uint)(*(ushort *)(param_1 + 0x42) >> 3) +
              (uint)*(ushort *)(param_1 + 0x42) < (uint)*(ushort *)(param_1 + 0x40)) &&
            ((uint)*(ushort *)(param_1 + 0x3e) < (uint)*(ushort *)(param_1 + 0x40) * 2)) {
      local_c = 0x40800000;
    }
    else if ((int)((uint)*(ushort *)(param_1 + 0x40) * 2 - (uint)(*(ushort *)(param_1 + 0x40) >> 2))
             < (int)(uint)*(ushort *)(param_1 + 0x3e)) {
      local_c = 0x40a00000;
    }
    else if (((*(ushort *)(param_1 + 0x42) < 0x46) || (*(ushort *)(param_1 + 0x40) < 0x46)) ||
            ((*(ushort *)(param_1 + 0x44) < 0x8c && (*(ushort *)(param_1 + 0x3e) < 0x8c)))) {
      local_c = 0x3f800000;
    }
    else {
      local_c = 0x40c00000;
    }
  }
  else if (*(ushort *)(param_1 + 0x42) < *(ushort *)(param_1 + 0x40)) {
    if ((*(ushort *)(param_1 + 0x40) < 0x28) ||
       ((*(ushort *)(param_1 + 0x44) < 0x1e && (*(ushort *)(param_1 + 0x40) < 0x46)))) {
      local_c = 0x3f800000;
    }
    else if ((uint)*(ushort *)(param_1 + 0x42) * 2 < (uint)*(ushort *)(param_1 + 0x3e)) {
      local_c = 0x40800000;
    }
    else if (((uint)*(ushort *)(param_1 + 0x3e) + (uint)(*(ushort *)(param_1 + 0x3e) >> 2) <
              (uint)*(ushort *)(param_1 + 0x40)) ||
            ((uint)*(ushort *)(param_1 + 0x42) + (uint)(*(ushort *)(param_1 + 0x42) >> 2) <
             (uint)*(ushort *)(param_1 + 0x40))) {
      local_c = 0x40400000;
    }
    else if (((*(ushort *)(param_1 + 0x3e) < 0x46) || (*(ushort *)(param_1 + 0x42) < 0x46)) ||
            ((*(ushort *)(param_1 + 0x44) < 0x8c && (*(ushort *)(param_1 + 0x40) < 0x8c)))) {
      local_c = 0x3f800000;
    }
    else {
      local_c = 0x40c00000;
    }
  }
  else if ((*(ushort *)(param_1 + 0x42) < 0x30) ||
          ((*(ushort *)(param_1 + 0x44) < 0x19 && (*(ushort *)(param_1 + 0x42) < 0x55)))) {
    local_c = 0x3f800000;
  }
  else if ((((uint)((int)((uint)*(ushort *)(param_1 + 0x3e) * 0x30) >> 5) <
             (uint)*(ushort *)(param_1 + 0x42)) &&
           ((uint)((int)((uint)*(ushort *)(param_1 + 0x40) * 0x30) >> 5) <
            (uint)*(ushort *)(param_1 + 0x42))) ||
          (((uint)((int)((uint)*(ushort *)(param_1 + 0x3e) * 0x3a) >> 5) <
            (uint)*(ushort *)(param_1 + 0x42) ||
           ((uint)((int)((uint)*(ushort *)(param_1 + 0x40) * 0x3a) >> 5) <
            (uint)*(ushort *)(param_1 + 0x42))))) {
    local_c = 0x40000000;
  }
  else if (((*(ushort *)(param_1 + 0x3e) < 0x3c) || (*(ushort *)(param_1 + 0x40) < 0x3c)) ||
          ((*(ushort *)(param_1 + 0x44) < 0x6e && (*(ushort *)(param_1 + 0x42) < 0x78)))) {
    local_c = 0x3f800000;
  }
  else if (((uint)*(ushort *)(param_1 + 0x3e) + (uint)(*(ushort *)(param_1 + 0x3e) >> 3) <
            (uint)*(ushort *)(param_1 + 0x42)) ||
          ((uint)*(ushort *)(param_1 + 0x40) + (uint)(*(ushort *)(param_1 + 0x40) >> 3) <
           (uint)*(ushort *)(param_1 + 0x42))) {
    local_c = 0x40000000;
  }
  else {
    local_c = 0x40c00000;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cInputGetColor @ 00015d98  (776 bytes) */

undefined4 cInputGetColor(char param_1,undefined1 *param_2)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 local_c;
  
  local_c = 2;
  cInputCalibrateColor
            (InputInstance._5204_4_ + 0x12f8 + param_1 * 0x48,
             InputInstance._5204_4_ + param_1 * 0x48 + 0x1336);
  switch(InputInstance[param_1 + 0x16361]) {
  case 0:
    Memcpy(param_2,InputInstance._5204_4_ + param_1 * 0x48 + 0x132e,2);
    local_c = 0;
    break;
  case 1:
    Memcpy(param_2,InputInstance._5204_4_ + param_1 * 0x48 + 0x1334,2);
    local_c = 0;
    break;
  case 2:
    uVar2 = cInputCalculateColor(InputInstance._5204_4_ + 0x12f8 + param_1 * 0x48);
    uVar1 = __aeabi_f2iz(uVar2);
    *param_2 = uVar1;
    local_c = 0;
    break;
  case 3:
    Memcpy(param_2,InputInstance._5204_4_ + param_1 * 0x48 + 0x1330,2);
    local_c = 0;
    break;
  case 4:
    Memcpy(param_2,InputInstance._5204_4_ + param_1 * 0x48 + 0x1332,2);
    local_c = 0;
    break;
  case 5:
    Memcpy(param_2,InputInstance._5204_4_ + param_1 * 0x48 + 0x1336,8);
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cInputSetChainedDeviceType @ 000160b0  (304 bytes) */

int cInputSetChainedDeviceType(undefined1 param_1,undefined1 param_2,char param_3,char param_4)

{
  char local_d;
  int local_c;
  
  local_c = 2;
  local_c = cInputCompressDevice(&local_d,param_1,param_2);
  if ((((local_c == 0) && ('\0' < (char)InputInstance[local_d + 0x16341])) &&
      ((char)InputInstance[local_d + 0x16341] < 'f')) && (param_3 != '}')) {
    cInputSetDeviceType((int)local_d,(int)param_3,(int)param_4,0x72d);
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cInputComSetDeviceInfo @ 000161f0  (100 bytes) */

undefined4 cInputComSetDeviceInfo(char param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_c;
  
  iVar1 = cDaisyReady();
  if (iVar1 == 1) {
    local_c = 1;
  }
  else {
    local_c = cComSetDeviceInfo((int)param_1,param_2);
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cInputComGetDeviceInfo @ 00016254  (72 bytes) */

undefined4 cInputComGetDeviceInfo(char param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = cComGetDeviceInfo((int)param_1,param_2);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cInputComSetDeviceType @ 0001629c  (116 bytes) */

undefined4 cInputComSetDeviceType(char param_1,char param_2,char param_3,char param_4)

{
  undefined4 uVar1;
  
  uVar1 = cComSetDeviceType((int)param_1,(int)param_2,(int)param_3,(int)param_4);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cInputComGetDeviceData @ 00016310  (116 bytes) */

undefined4
cInputComGetDeviceData
          (char param_1,char param_2,char param_3,undefined4 param_4,undefined4 param_5,
          undefined4 param_6)

{
  undefined4 uVar1;
  
  uVar1 = cComGetDeviceData((int)param_1,(int)param_2,(int)param_3,param_4,param_5,param_6);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cInputComGetDeviceType @ 00016384  (116 bytes) */

undefined4
cInputComGetDeviceType
          (char param_1,char param_2,char param_3,undefined4 param_4,undefined4 param_5,
          undefined4 param_6)

{
  undefined4 uVar1;
  
  uVar1 = cComGetDeviceData((int)param_1,(int)param_2,(int)param_3,param_4,param_5,param_6);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cInputGetDeviceData @ 000163f8  (120 bytes) */

undefined4
cInputGetDeviceData(char param_1,char param_2,char param_3,undefined4 param_4,undefined4 param_5,
                   undefined4 param_6)

{
  undefined4 uVar1;
  
  uVar1 = cInputGetData((int)param_1,(int)param_2,0,0,(int)param_3,param_4,param_5,param_6);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cInputGetData @ 00016470  (4304 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cInputGetData(char param_1,char param_2,short param_3,short *param_4,char param_5,
                 undefined1 *param_6,undefined1 *param_7,void *param_8)

{
  int iVar1;
  short local_1c;
  char local_11;
  int local_10;
  short local_c;
  short local_a;
  
  local_10 = 2;
  iVar1 = cInputCompressDevice(&local_11,param_1,param_2);
  if ((iVar1 == 0) && ('\x1f' < param_5)) {
    memset(param_8,0,(int)param_5);
    *param_6 = InputInstance[local_11 + 0x16341];
    *param_7 = InputInstance[local_11 + 0x16361];
    if ((InputInstance[(local_11 + 0x58e) * 0x40 + 10] != '~') &&
       (InputInstance[(local_11 + 0x58e) * 0x40 + 10] != '\x7f')) {
      if (param_1 == '\0') {
        if (param_2 < '\x10') {
          if ((param_3 < 0) || (local_1c = param_3, 300 < param_3)) {
            local_1c = 0;
          }
          if (InputInstance[(local_11 + 0x58e) * 0x40 + 10] == 'z') {
            local_a = *(short *)(InputInstance._47952_4_ + (param_2 + 0x5330) * 2);
            local_c = *(short *)(InputInstance._47952_4_ + (param_2 + 0x5334) * 2);
            if (param_4 != (short *)0x0) {
              if ((*param_4 < 0) || (300 < *param_4)) {
                *param_4 = local_a;
                *(undefined2 *)
                 (InputInstance._47952_4_ + (param_2 * 300 + (int)*param_4 + 0x380) * 2) = 0;
              }
              if (local_1c != 0) {
                local_a = *param_4;
                while ((local_1c != 0 &&
                       (1 < *(ushort *)
                             (InputInstance._47952_4_ + (param_2 * 300 + (int)local_a + 0x380) * 2))
                       )) {
                  *(short *)(InputInstance._47952_4_ + (param_2 * 300 + (int)local_a + 0x380) * 2) =
                       *(short *)(InputInstance._47952_4_ +
                                 (param_2 * 300 + (int)local_a + 0x380) * 2) + -1;
                  local_1c = local_1c + -1;
                }
                while ((local_1c != 0 && (local_a != local_c))) {
                  local_a = local_a + 1;
                  if (299 < local_a) {
                    local_a = 0;
                  }
                  if (local_a != local_c) {
                    *param_4 = local_a;
                  }
                  local_1c = local_1c + -1;
                }
                local_a = *param_4;
              }
            }
            Memcpy(param_8,InputInstance._47952_4_ + 0x1060 + (local_11 * 300 + (int)local_a) * 0x20
                   ,0x20);
            local_10 = 0;
          }
          else if (InputInstance[(local_11 + 0x58e) * 0x40 + 10] == 'x') {
            local_a = *(short *)(InputInstance._90704_4_ + (param_2 + 0x5330) * 2);
            local_c = *(short *)(InputInstance._90704_4_ + (param_2 + 0x5334) * 2);
            if (param_4 != (short *)0x0) {
              if ((*param_4 < 0) || (300 < *param_4)) {
                *param_4 = local_a;
                *(undefined2 *)
                 (InputInstance._90704_4_ + (param_2 * 300 + (int)*param_4 + 0x380) * 2) = 0;
              }
              if (local_1c != 0) {
                local_a = *param_4;
                while ((local_1c != 0 &&
                       (1 < *(ushort *)
                             (InputInstance._90704_4_ + (param_2 * 300 + (int)local_a + 0x380) * 2))
                       )) {
                  *(short *)(InputInstance._90704_4_ + (param_2 * 300 + (int)local_a + 0x380) * 2) =
                       *(short *)(InputInstance._90704_4_ +
                                 (param_2 * 300 + (int)local_a + 0x380) * 2) + -1;
                  local_1c = local_1c + -1;
                }
                while ((local_1c != 0 && (local_a != local_c))) {
                  local_a = local_a + 1;
                  if (299 < local_a) {
                    local_a = 0;
                  }
                  if (local_a != local_c) {
                    *param_4 = local_a;
                  }
                  local_1c = local_1c + -1;
                }
                local_a = *param_4;
              }
            }
            Memcpy(param_8,InputInstance._90704_4_ + 0x1060 + (local_11 * 300 + (int)local_a) * 0x20
                   ,0x20);
            local_10 = 0;
          }
          else if (InputInstance[(local_11 + 0x58e) * 0x40 + 10] == 'y') {
            if (param_4 == (short *)0x0) {
              if ((InputInstance[local_11 + 0x16341] == '\x10') &&
                 (InputInstance[local_11 + 0x16361] == '\x01')) {
                Memcpy(param_8,local_11 * 0x40 + 0x367a4,4);
              }
              else {
                Memcpy(param_8,InputInstance._5204_4_ + 8 + local_11 * 2,2);
              }
            }
            else {
              local_a = *(short *)(InputInstance._5204_4_ + (param_2 + 0x970) * 2);
              local_c = *(short *)(InputInstance._5204_4_ + (param_2 + 0x974) * 2);
              if ((*param_4 < 0) || (300 < *param_4)) {
                *param_4 = local_a;
              }
              if (local_1c != 0) {
                local_a = *param_4;
                while ((local_1c != 0 && (local_a != local_c))) {
                  local_a = local_a + 1;
                  if (299 < local_a) {
                    local_a = 0;
                  }
                  if (local_a != local_c) {
                    *param_4 = local_a;
                  }
                  local_1c = local_1c + -1;
                }
                local_a = *param_4;
              }
              if ((InputInstance[local_11 + 0x16341] == '\x10') &&
                 (InputInstance[local_11 + 0x16361] == '\x01')) {
                Memcpy(param_8,local_11 * 0x40 + 0x367a4,4);
              }
              else {
                Memcpy(param_8,InputInstance._5204_4_ + 0x980 + (local_11 * 300 + (int)local_a) * 2,
                       2);
              }
            }
            local_10 = 0;
          }
          else if (InputInstance[(local_11 + 0x58e) * 0x40 + 10] == 'v') {
            local_10 = cInputGetColor((int)local_11,param_8);
          }
          else {
            if (param_4 == (short *)0x0) {
              if ((InputInstance[local_11 + 0x16341] == '\x01') &&
                 (InputInstance[local_11 + 0x16361] == '\x01')) {
                Memcpy(param_8,local_11 * 0x40 + 0x367a8,4);
              }
              else {
                Memcpy(param_8,InputInstance._5204_4_ + local_11 * 2,2);
              }
            }
            else {
              local_a = *(short *)(InputInstance._5204_4_ + (param_2 + 0x970) * 2);
              local_c = *(short *)(InputInstance._5204_4_ + (param_2 + 0x974) * 2);
              if ((*param_4 < 0) || (300 < *param_4)) {
                *param_4 = local_a;
              }
              if (local_1c != 0) {
                local_a = *param_4;
                while ((local_1c != 0 && (local_a != local_c))) {
                  local_a = local_a + 1;
                  if (299 < local_a) {
                    local_a = 0;
                  }
                  if (local_a != local_c) {
                    *param_4 = local_a;
                  }
                  local_1c = local_1c + -1;
                }
                local_a = *param_4;
              }
              if ((InputInstance[local_11 + 0x16341] == '\x01') &&
                 (InputInstance[local_11 + 0x16361] == '\x01')) {
                Memcpy(param_8,local_11 * 0x40 + 0x367a8,4);
              }
              else {
                Memcpy(param_8,InputInstance._5204_4_ + 0x20 + (local_11 * 300 + (int)local_a) * 2,2
                      );
              }
            }
            local_10 = 0;
          }
        }
        else {
          if (InputInstance[local_11 + 0x16361] == '\x02') {
            Memcpy(param_8,_CallingObjectId + local_11 * 0xc + -0xbc,1);
          }
          else {
            Memcpy(param_8,_CallingObjectId + local_11 * 0xc + -0xb8,4);
          }
          local_10 = 0;
          *(undefined4 *)(InputInstance + local_11 * 0x40 + 0x16390) = 0;
        }
        if (local_10 == 0) {
          local_10 = *(int *)(InputInstance + local_11 * 0x40 + 0x16390);
        }
      }
      else {
        local_10 = cInputComGetDeviceData((int)param_1,(int)param_2,0x20,param_6,param_7,param_8);
      }
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cInputReadDeviceRaw @ 00017568  (1280 bytes) */

undefined4 cInputReadDeviceRaw(char param_1,char param_2,short param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  char local_21;
  char local_20;
  undefined1 uStack_1f;
  char local_1e;
  char local_1d;
  undefined4 local_1c;
  char local_15;
  undefined1 *local_14;
  
  local_1c = 0;
  local_1c = __divsf3(0,0);
  iVar1 = cInputExpandDevice((int)param_1,&local_1d,&local_1e,&uStack_1f);
  if (iVar1 == 0) {
    local_14 = InputInstance;
    uVar2 = __divsf3(0,0);
    *(undefined4 *)(InputInstance + (param_1 * 0x10 + (int)param_2 + 0x58e4) * 4 + 8) = uVar2;
    iVar1 = cInputGetData((int)local_1d,(int)local_1e,(int)param_3,param_4,0x20,&local_20,&local_21,
                          local_14);
    if (iVar1 == 0) {
      local_15 = *(char *)(InputInstance._93196_4_ +
                           (uint)*(ushort *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8) * 0x38 +
                          0xf);
      if (param_2 < local_15) {
        switch(*(byte *)(InputInstance._93196_4_ +
                         (uint)*(ushort *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8) * 0x38 +
                        0x10) & 0xf) {
        case 0:
          if (local_14[param_2] != -0x80) {
            uVar2 = __aeabi_i2f((int)(char)local_14[param_2]);
            *(undefined4 *)(InputInstance + (param_1 * 0x10 + (int)param_2 + 0x58e4) * 4 + 8) =
                 uVar2;
          }
          break;
        case 1:
          if (*(short *)(local_14 + param_2 * 2) != -0x8000) {
            uVar2 = __aeabi_i2f((int)*(short *)(local_14 + param_2 * 2));
            *(undefined4 *)(InputInstance + (param_1 * 0x10 + (int)param_2 + 0x58e4) * 4 + 8) =
                 uVar2;
            if (((local_20 == 'c') && (local_21 == '\a')) && (param_2 == '\x04')) {
              uVar2 = __mulsf3(*(undefined4 *)(InputInstance + (param_1 * 0x10 + 0x58e8) * 4 + 8),
                               0x447a0000);
              *(undefined4 *)(InputInstance + (param_1 * 0x10 + 0x58e8) * 4 + 8) = uVar2;
            }
          }
          break;
        case 2:
          if (*(int *)(local_14 + param_2 * 4) != -0x80000000) {
            uVar2 = __aeabi_i2f(*(undefined4 *)(local_14 + param_2 * 4));
            *(undefined4 *)(InputInstance + (param_1 * 0x10 + (int)param_2 + 0x58e4) * 4 + 8) =
                 uVar2;
          }
          break;
        case 3:
          *(undefined4 *)(InputInstance + (param_1 * 0x10 + (int)param_2 + 0x58e4) * 4 + 8) =
               *(undefined4 *)(local_14 + param_2 * 4);
        }
      }
      local_1c = *(undefined4 *)(InputInstance + (param_1 * 0x10 + (int)param_2 + 0x58e4) * 4 + 8);
    }
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cInputWriteDeviceRaw @ 00017a7c  (2192 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cInputWriteDeviceRaw(char param_1,undefined1 param_2,char param_3,undefined4 param_4)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  int iVar5;
  char local_23;
  
  local_23 = param_3;
  if (param_1 < '\x04') {
    if (param_3 == '\0') {
      local_23 = InputInstance[param_1 + 0x16341];
    }
    if (local_23 != InputInstance[param_1 + 0x16341]) {
      InputInstance[(param_1 + 0x58e) * 0x40 + 10] = param_2;
      cInputSetDeviceType((int)param_1,(int)local_23,0,0xaa1);
    }
    if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] != 'z') {
      if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == 'x') {
        uVar2 = __fixunssfsi(param_4);
        uVar3 = __fixunssfsi(param_4);
        *(undefined2 *)(InputInstance._5204_4_ + (param_1 + 0x970) * 2) = 0;
        if ((*(byte *)(InputInstance._93196_4_ +
                       (uint)*(ushort *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8) * 0x38 + 0x10
                      ) & 0xf) == 0) {
          *(undefined1 *)
           (InputInstance._90704_4_ +
           (param_1 * 300 + (uint)*(ushort *)(InputInstance._5204_4_ + (param_1 + 0x970) * 2) + 0x83
           ) * 0x20) = uVar2;
          *(undefined1 *)
           (InputInstance._90704_4_ +
            (param_1 * 300 + (uint)*(ushort *)(InputInstance._5204_4_ + (param_1 + 0x970) * 2)) *
            0x20 + 0x1061) = 0;
        }
        else {
          *(char *)(InputInstance._90704_4_ +
                   (param_1 * 300 +
                    (uint)*(ushort *)(InputInstance._5204_4_ + (param_1 + 0x970) * 2) + 0x83) * 0x20
                   ) = (char)uVar3;
          *(char *)(InputInstance._90704_4_ +
                    (param_1 * 300 +
                    (uint)*(ushort *)(InputInstance._5204_4_ + (param_1 + 0x970) * 2)) * 0x20 +
                   0x1061) = (char)((ushort)uVar3 >> 8);
        }
        *(undefined4 *)(InputInstance + param_1 * 0x40 + 0x16390) = 0;
      }
      else {
        *(undefined2 *)(InputInstance._5204_4_ + (param_1 + 0x970) * 2) = 0;
        *(undefined2 *)(InputInstance._5204_4_ + (param_1 + 0x974) * 2) = 0;
        uVar4 = InputInstance._5204_4_;
        if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == 'y') {
          uVar1 = *(ushort *)(InputInstance._5204_4_ + (param_1 + 0x970) * 2);
          uVar3 = __aeabi_f2iz(param_4);
          *(undefined2 *)(uVar4 + (param_1 * 300 + (uint)uVar1 + 0x4c0) * 2) = uVar3;
        }
        else {
          uVar1 = *(ushort *)(InputInstance._5204_4_ + (param_1 + 0x970) * 2);
          uVar3 = __aeabi_f2iz(param_4);
          *(undefined2 *)(uVar4 + (param_1 * 300 + (uint)uVar1 + 0x10) * 2) = uVar3;
        }
        *(undefined4 *)(InputInstance + param_1 * 0x40 + 0x16390) = 0;
        uVar4 = InputInstance._5204_4_;
        if (InputInstance[(param_1 + 0x58e) * 0x40 + 10] == 'y') {
          uVar3 = __aeabi_f2iz(param_4);
          *(undefined2 *)(uVar4 + (param_1 + 4) * 2) = uVar3;
        }
        else {
          uVar3 = __aeabi_f2iz(param_4);
          *(undefined2 *)(uVar4 + param_1 * 2) = uVar3;
        }
        *(undefined4 *)(InputInstance + param_1 * 0x40 + 0x16390) = 0;
      }
    }
  }
  if (('\x0f' < param_1) && (param_1 < '\x14')) {
    if (local_23 == '\0') {
      local_23 = InputInstance[param_1 + 0x16341];
    }
    if (local_23 != InputInstance[param_1 + 0x16341]) {
      InputInstance[(param_1 + 0x58e) * 0x40 + 10] = 0x6f;
      cInputSetDeviceType((int)param_1,(int)local_23,0,0xaee);
    }
    if (InputInstance[param_1 + 0x16361] == '\x02') {
      iVar5 = _CallingObjectId + param_1 * 0xc;
      uVar2 = __aeabi_f2iz(param_4);
      *(undefined1 *)(iVar5 + -0xbc) = uVar2;
    }
    else {
      iVar5 = _CallingObjectId + param_1 * 0xc;
      uVar4 = __aeabi_f2iz(param_4);
      *(undefined4 *)(iVar5 + -0xb8) = uVar4;
    }
    *(undefined4 *)(InputInstance + param_1 * 0x40 + 0x16390) = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputReadDevicePct @ 0001833c  (1268 bytes) */

int cInputReadDevicePct(char param_1,char param_2,short param_3,undefined4 param_4)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  char local_27;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  local_27 = -0x80;
  uVar4 = cInputReadDeviceRaw((int)param_1,(int)param_2,(int)param_3,param_4);
  uVar7 = __extendsfdf2(uVar4);
  uVar6 = (undefined4)((ulonglong)uVar7 >> 0x20);
  iVar5 = __unorddf2((int)uVar7,uVar6,(int)uVar7,uVar6);
  if (iVar5 == 0) {
    uVar3 = *(ushort *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8);
    cVar1 = *(char *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0xc);
    cVar2 = *(char *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0xe);
    local_1c = *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x14);
    local_18 = *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x18);
    if (((('\0' < cVar1) && (-1 < cVar2)) && (cVar2 < '\b')) &&
       (InputInstance[cVar2 * 0xc + cVar1 * 0x60 + 0x16c48] != '\0')) {
      local_1c = *(undefined4 *)(InputInstance + cVar2 * 0xc + cVar1 * 0x60 + 0x16c4c);
      local_18 = *(undefined4 *)(InputInstance + cVar2 * 0xc + cVar1 * 0x60 + 0x16c50);
    }
    uVar4 = __aeabi_fsub(uVar4,local_1c);
    uVar6 = __aeabi_fsub(*(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x20),
                         *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x1c));
    uVar4 = __mulsf3(uVar4,uVar6);
    uVar6 = __aeabi_fsub(local_18,local_1c);
    uVar4 = __divsf3(uVar4,uVar6);
    local_14 = __addsf3(uVar4,*(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x1c));
    iVar5 = __aeabi_fcmplt(*(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x20),
                           local_14);
    if (iVar5 != 0) {
      local_14 = *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x20);
    }
    iVar5 = __aeabi_fcmpgt(*(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x1c),
                           local_14);
    if (iVar5 != 0) {
      local_14 = *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x1c);
    }
    local_27 = __aeabi_f2iz(local_14);
  }
  return (int)local_27;
}



/* ---------------------------------------------------------------- */
/* cInputReadDeviceSi @ 00018848  (1520 bytes) */

undefined4 cInputReadDeviceSi(char param_1,char param_2,short param_3,undefined4 param_4)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined4 local_20;
  undefined4 local_18;
  undefined4 local_14;
  
  local_20 = cInputReadDeviceRaw((int)param_1,(int)param_2,(int)param_3,param_4);
  uVar7 = __extendsfdf2(local_20);
  uVar5 = (undefined4)((ulonglong)uVar7 >> 0x20);
  iVar4 = __unorddf2((int)uVar7,uVar5,(int)uVar7,uVar5);
  if (iVar4 == 0) {
    uVar3 = *(ushort *)(InputInstance + (param_1 + 0x58e) * 0x40 + 8);
    cVar1 = *(char *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0xc);
    cVar2 = *(char *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0xe);
    local_18 = *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x14);
    local_14 = *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x18);
    if (((('\0' < cVar1) && (-1 < cVar2)) && (cVar2 < '\b')) &&
       (InputInstance[cVar2 * 0xc + cVar1 * 0x60 + 0x16c48] != '\0')) {
      local_18 = *(undefined4 *)(InputInstance + cVar2 * 0xc + cVar1 * 0x60 + 0x16c4c);
      local_14 = *(undefined4 *)(InputInstance + cVar2 * 0xc + cVar1 * 0x60 + 0x16c50);
    }
    uVar5 = __aeabi_fsub(local_20,local_18);
    uVar6 = __aeabi_fsub(*(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x28),
                         *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x24));
    uVar5 = __mulsf3(uVar5,uVar6);
    uVar6 = __aeabi_fsub(local_14,local_18);
    uVar5 = __divsf3(uVar5,uVar6);
    local_20 = __addsf3(uVar5,*(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x24));
    cVar1 = *(char *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0xd);
    if ((((cVar1 == 'w') || (cVar1 == 'y')) || ((cVar1 == '{' || (cVar1 == '}')))) &&
       (((*(char *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x31) == 'p' ||
         (*(char *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x31) == ' ')) ||
        (*(char *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x31) == '\0')))) {
      iVar4 = __aeabi_fcmplt(*(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x28),
                             local_20);
      if (iVar4 != 0) {
        local_20 = *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x28);
      }
      iVar4 = __aeabi_fcmpgt(*(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x24),
                             local_20);
      if (iVar4 != 0) {
        local_20 = *(undefined4 *)(InputInstance._93196_4_ + (uint)uVar3 * 0x38 + 0x24);
      }
    }
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* cInputCheckUartInfo @ 00018e50  (1240 bytes) */

int cInputCheckUartInfo(byte param_1)

{
  int iVar1;
  int local_10;
  int local_c;
  
  local_c = 1;
  if (2 < (int)InputInstance._90708_4_) {
    if ((*(byte *)(InputInstance._47952_4_ + (uint)param_1 + 0xa670) & 1) != 0) {
      InputInstance[0x162a8] = param_1;
      if ((char)InputInstance[param_1 + 0x16338] < '\x01') {
        ioctl(InputInstance._90708_4_,0xc03c7503,0x36658);
        *(byte *)(InputInstance._47952_4_ + (uint)param_1 + 0xa670) =
             *(byte *)(InputInstance._47952_4_ + (uint)param_1 + 0xa670) & 0xfe;
        cInputSetDeviceType((int)(char)param_1,(int)(char)InputInstance[param_1 + 0x16341],0,0xba3);
      }
      else {
        InputInstance[param_1 + 0x16338] = InputInstance[param_1 + 0x16338] + -1;
        InputInstance[0x162a9] = InputInstance[param_1 + 0x16338];
        ioctl(InputInstance._90708_4_,0xc03c7501,0x36658);
        if (InputInstance[0x16270] != '\0') {
          local_c = cInputGetNewTypeDataPointer
                              (0x36658,(int)InputInstance[0x1627c],(int)InputInstance[0x1627e],0x7a,
                               &local_10);
          if (local_10 != 0) {
            if (InputInstance[param_1 + 0x16341] == '}') {
              InputInstance[param_1 + 0x16341] = InputInstance[0x1627c];
            }
            if (local_c == 0) {
              Memcpy(local_10,0x36658,0x38);
            }
            iVar1 = cInputComSetDeviceInfo(0x36,0x36658);
            if (iVar1 == 1) {
              ioctl(InputInstance._90708_4_,0xc03c7502,0x36658);
              InputInstance[param_1 + 0x16338] = InputInstance[param_1 + 0x16338] + '\x01';
            }
          }
        }
      }
    }
    if (((*(byte *)(InputInstance._47952_4_ + (uint)param_1 + 0xa670) & 8) != 0) &&
       ((*(byte *)(InputInstance._47952_4_ + (uint)param_1 + 0xa670) & 1) == 0)) {
      local_c = 0;
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cInputCheckIicInfo @ 00019368  (1152 bytes) */

undefined4 cInputCheckIicInfo(byte param_1)

{
  int iVar1;
  undefined4 local_10;
  char local_c;
  char local_b;
  ushort local_a;
  
  local_10 = 1;
  if (2 < (int)InputInstance._90720_4_) {
    if (*(char *)(InputInstance._5204_4_ + (uint)param_1 + 0x1424) == '{') {
      if (*(char *)(InputInstance._90704_4_ + (uint)param_1 + 0xa674) != '\0') {
        InputInstance[0x16c18] = param_1;
        ioctl(InputInstance._90720_4_,0xc03c6903,0x37000);
        local_a = 8;
        while ((local_a != 0 &&
               ((InputInstance[local_a + 0x16c1e] == ' ' ||
                (InputInstance[local_a + 0x16c1e] == '\0'))))) {
          InputInstance[local_a + 0x16c1e] = 0;
          local_a = local_a - 1;
        }
        local_a = 8;
        while ((local_a != 0 &&
               ((InputInstance[local_a + 0x16c27] == ' ' ||
                (InputInstance[local_a + 0x16c27] == '\0'))))) {
          InputInstance[local_a + 0x16c27] = 0;
          local_a = local_a - 1;
        }
        local_c = 'd';
        local_b = '\0';
        local_a = 0;
        while ((local_a < (ushort)InputInstance._93200_2_ && (local_c == 'd'))) {
          iVar1 = strcmp(InputInstance + 0x16c1e,
                         (char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 6));
          if ((iVar1 == 0) &&
             (iVar1 = strcmp(InputInstance + 0x16c27,
                             (char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 0xf)),
             iVar1 == 0)) {
            local_c = *(char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 4);
            local_b = *(char *)(InputInstance._93204_4_ + (uint)local_a * 0x2c + 5);
          }
          local_a = local_a + 1;
        }
        cInputSetDeviceType((int)(char)param_1,(int)local_c,(int)local_b,0xbe8);
      }
      *(undefined1 *)(InputInstance._90704_4_ + (uint)param_1 + 0xa674) = 0;
    }
    if ((*(byte *)(InputInstance._90704_4_ + (uint)param_1 + 0xa670) & 8) == 0) {
      local_10 = 1;
    }
    else {
      local_10 = 0;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cInputDcmUpdate @ 00019824  (2960 bytes) */

void cInputDcmUpdate(ushort param_1)

{
  int iVar1;
  short sVar2;
  undefined1 uStack_5c;
  char local_5b;
  undefined1 uStack_5a;
  char local_59;
  undefined4 *local_58;
  undefined4 local_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  undefined4 uStack_20;
  char local_19;
  int local_18;
  char local_13;
  undefined2 local_12;
  
  local_18 = 1;
  if (InputInstance[0x16b88] != '\0') {
    for (local_13 = '\0'; local_13 < ' '; local_13 = local_13 + '\x01') {
      if ((local_13 < '\0') || ('\x03' < local_13)) {
        if ((local_13 < '\x10') || ('\x13' < local_13)) {
          cInputExpandDevice((int)local_13,&local_59,&local_19,&uStack_5a);
          local_18 = cInputComGetDeviceType
                               ((int)local_59,(int)local_19,0x20,&local_5b,&uStack_5c,&local_54);
          if (((local_5b < '\x01') || ('e' < local_5b)) || (local_18 == 2)) {
            local_5b = '~';
            InputInstance[(local_13 + 0x58e) * 0x40 + 10] = 0x7e;
          }
          else {
            InputInstance[(local_13 + 0x58e) * 0x40 + 10] = 0x75;
          }
          if (InputInstance[local_13 + 0x16341] != local_5b) {
            cInputSetDeviceType((int)local_13,(int)local_5b,0,0xc5f);
          }
        }
        else {
          local_19 = local_13 + -0x10;
          if (InputInstance[(local_13 + 0x58e) * 0x40 + 10] !=
              *(char *)(InputInstance._5204_4_ + (int)local_19 + 0x1430)) {
            InputInstance[(local_13 + 0x58e) * 0x40 + 10] =
                 *(undefined1 *)(InputInstance._5204_4_ + (int)local_19 + 0x1430);
            cInputSetDeviceType((int)local_13,
                                (int)*(char *)(InputInstance._5204_4_ + (int)local_19 + 0x142c),0,
                                0xc44);
          }
          local_18 = 0;
        }
      }
      else {
        local_19 = local_13;
        if (InputInstance[(local_13 + 0x58e) * 0x40 + 10] !=
            *(char *)(InputInstance._5204_4_ + (int)local_13 + 0x1428)) {
          InputInstance[(local_13 + 0x58e) * 0x40 + 10] =
               *(undefined1 *)(InputInstance._5204_4_ + (int)local_13 + 0x1428);
          cInputSetDeviceType((int)local_13,
                              (int)*(char *)(InputInstance._5204_4_ + (int)local_13 + 0x1424),0,
                              0xc1c);
          InputInstance[local_13 + 0x16361] = 0;
          InputInstance[local_13 + 0x16338] = 8;
          *(undefined4 *)(InputInstance + local_13 * 0x40 + 0x16390) = 1;
        }
        if (InputInstance[(local_13 + 0x58e) * 0x40 + 10] == 'z') {
          local_18 = cInputCheckUartInfo(local_19);
        }
        else if (InputInstance[(local_13 + 0x58e) * 0x40 + 10] == 'x') {
          local_18 = cInputCheckIicInfo(local_19);
        }
        else if (*(char *)(InputInstance._5204_4_ + (int)local_13 + 0x1420) != '\0') {
          local_18 = 0;
        }
      }
      if ((InputInstance[(local_13 + 0x58e) * 0x40 + 10] == '~') ||
         (InputInstance[(local_13 + 0x58e) * 0x40 + 10] == '\x7f')) {
        *(undefined4 *)(InputInstance + local_13 * 0x40 + 0x16390) = 1;
      }
      else if (*(ushort *)(InputInstance + (local_13 + 0x58e) * 0x40 + 4) < param_1) {
        *(undefined2 *)(InputInstance + (local_13 + 0x58e) * 0x40 + 4) = 0;
        if (local_18 == 0) {
          *(undefined4 *)(InputInstance + local_13 * 0x40 + 0x16390) = 0;
        }
        else {
          *(undefined4 *)(InputInstance + local_13 * 0x40 + 0x16390) = 1;
        }
      }
      else {
        *(ushort *)(InputInstance + (local_13 + 0x58e) * 0x40 + 4) =
             *(short *)(InputInstance + (local_13 + 0x58e) * 0x40 + 4) - param_1;
        *(undefined4 *)(InputInstance + local_13 * 0x40 + 0x16390) = 1;
      }
      if (*(ushort *)(InputInstance + (local_13 + 0x58e) * 0x40 + 6) < param_1) {
        *(undefined2 *)(InputInstance + (local_13 + 0x58e) * 0x40 + 6) = 0;
      }
      else {
        *(ushort *)(InputInstance + (local_13 + 0x58e) * 0x40 + 6) =
             *(short *)(InputInstance + (local_13 + 0x58e) * 0x40 + 6) - param_1;
      }
    }
  }
  iVar1 = cInputComGetDeviceInfo(0x36,&local_54);
  if (iVar1 == 0) {
    local_18 = cInputGetNewTypeDataPointer
                         (&local_54,(int)(char)local_48,(int)local_48._2_1_,(int)local_48._1_1_,
                          &local_58);
    if ((local_58 != (undefined4 *)0x0) && (local_18 == 0)) {
      *local_58 = local_54;
      local_58[1] = uStack_50;
      local_58[2] = uStack_4c;
      local_58[3] = local_48;
      local_58[4] = local_44;
      local_58[5] = uStack_40;
      local_58[6] = uStack_3c;
      local_58[7] = uStack_38;
      local_58[8] = local_34;
      local_58[9] = uStack_30;
      local_58[10] = uStack_2c;
      local_58[0xb] = uStack_28;
      local_58[0xc] = local_24;
      local_58[0xd] = uStack_20;
    }
  }
  if ((int)(short)InputInstance._93254_2_ < (int)(uint)(ushort)InputInstance._93194_2_) {
    if (InputInstance._93252_2_ == 0) {
      local_12 = InputInstance._93254_2_;
      sVar2 = InputInstance._93254_2_ + 1;
      if (((*(char *)(InputInstance._93196_4_ + (short)InputInstance._93254_2_ * 0x38) != '\0') &&
          (*(char *)(InputInstance._93196_4_ + (short)InputInstance._93254_2_ * 0x38 + 0xc) < 'f'))
         && (iVar1 = (int)(short)InputInstance._93254_2_, InputInstance._93254_2_ = sVar2,
            iVar1 = cInputComSetDeviceInfo(0x36,InputInstance._93196_4_ + iVar1 * 0x38),
            sVar2 = InputInstance._93254_2_, iVar1 == 1)) {
        sVar2 = InputInstance._93254_2_ + -1;
      }
    }
    else {
      sVar2 = InputInstance._93254_2_;
      if ((int)(short)InputInstance._93252_2_ < (int)(uint)param_1) {
        InputInstance._93252_2_ = 0;
      }
      else {
        InputInstance._93252_2_ = InputInstance._93252_2_ - param_1;
      }
    }
  }
  else {
    InputInstance._93254_2_ = 0x7fff;
    sVar2 = InputInstance._93254_2_;
  }
  InputInstance._93254_2_ = sVar2;
  return;
}



/* ---------------------------------------------------------------- */
/* cInputStartTypeDataUpload @ 0001a3fc  (76 bytes) */

undefined4 cInputStartTypeDataUpload(void)

{
  InputInstance._93254_2_ = 0;
  InputInstance._93252_2_ = 10000;
  return 0;
}



/* ---------------------------------------------------------------- */
/* cInputUpdate @ 0001a45c  (836 bytes) */

void cInputUpdate(undefined2 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char local_11;
  undefined4 local_10;
  
  cInputDcmUpdate(param_1);
  for (local_11 = '\0'; local_11 < '\x04'; local_11 = local_11 + '\x01') {
    if ((InputInstance[local_11 + 0x16341] == '\x01') ||
       (InputInstance[local_11 + 0x16341] == '\x10')) {
      if (InputInstance[local_11 + 0x16341] == '\x01') {
        local_10 = __aeabi_i2f((int)*(short *)(InputInstance._5204_4_ + local_11 * 2));
      }
      if (InputInstance[local_11 + 0x16341] == '\x10') {
        local_10 = __aeabi_i2f((int)*(short *)(InputInstance._5204_4_ + (local_11 + 4) * 2));
      }
      uVar1 = __aeabi_fsub(local_10,*(undefined4 *)(InputInstance + local_11 * 0x40 + 0x163b8));
      iVar2 = __aeabi_fcmpge(uVar1,0x43fa0000);
      if (iVar2 != 0) {
        *(int *)(InputInstance + local_11 * 0x40 + 0x163c0) =
             *(int *)(InputInstance + local_11 * 0x40 + 0x163c0) + 1;
      }
      iVar2 = __aeabi_fcmple(uVar1,0xc3fa0000);
      if (iVar2 != 0) {
        *(int *)(InputInstance + local_11 * 0x40 + 0x163bc) =
             *(int *)(InputInstance + local_11 * 0x40 + 0x163bc) + 1;
      }
      *(undefined4 *)(InputInstance + local_11 * 0x40 + 0x163b8) = local_10;
    }
    else {
      *(undefined4 *)(InputInstance + local_11 * 0x40 + 0x163bc) = 0;
      *(undefined4 *)(InputInstance + local_11 * 0x40 + 0x163c0) = 0;
      *(undefined4 *)(InputInstance + local_11 * 0x40 + 0x163b8) = 0;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputInit @ 0001a7c8  (1892 bytes) */

undefined4 cInputInit(void)

{
  void *pvVar1;
  undefined4 uVar2;
  undefined4 local_28;
  ushort local_16;
  ushort local_14;
  ushort local_12;
  
  local_28 = 0;
  InputInstance._93254_2_ = 0x7fff;
  InputInstance._93194_2_ = 3;
  cMemoryRealloc(0,0x36ff4,0xa8);
  InputInstance._93200_2_ = 1;
  cMemoryRealloc(0,0x36ffc,0x2c);
  InputInstance._5204_4_ = 0x20408;
  InputInstance._47952_4_ = 0x21840;
  InputInstance._90704_4_ = 0x2bf3c;
  InputInstance._90712_4_ = open("/dev/lms_analog",0x1002);
  InputInstance._90708_4_ = open("/dev/lms_uart",0x1002);
  InputInstance._90716_4_ = open("/dev/lms_dcm",0x1002);
  InputInstance._90720_4_ = open("/dev/lms_iic",0x1002);
  InputInstance[0x16b88] = 1;
  if ((int)InputInstance._90712_4_ < 3) {
    LogErrorNumber(3);
    local_28 = 2;
    InputInstance[0x16b88] = 0;
  }
  else {
    pvVar1 = mmap((void *)0x0,0x1434,3,1,InputInstance._90712_4_,0);
    if (pvVar1 == (void *)0xffffffff) {
      LogErrorNumber(4);
      local_28 = 2;
      InputInstance[0x16b88] = 0;
    }
    else {
      InputInstance._5204_4_ = pvVar1;
    }
  }
  if ((int)InputInstance._90708_4_ < 3) {
    LogErrorNumber(5);
    local_28 = 2;
  }
  else {
    pvVar1 = mmap((void *)0x0,0xa6f8,3,1,InputInstance._90708_4_,0);
    if (pvVar1 == (void *)0xffffffff) {
      LogErrorNumber(6);
      local_28 = 2;
      InputInstance[0x16b88] = 0;
    }
    else {
      InputInstance._47952_4_ = pvVar1;
    }
  }
  if ((int)InputInstance._90720_4_ < 3) {
    LogErrorNumber(7);
    local_28 = 2;
  }
  else {
    pvVar1 = mmap((void *)0x0,0xa6f8,3,1,InputInstance._90720_4_,0);
    if (pvVar1 == (void *)0xffffffff) {
      LogErrorNumber(8);
      local_28 = 2;
      InputInstance[0x16b88] = 0;
    }
    else {
      InputInstance._90704_4_ = pvVar1;
    }
  }
  cInputTypeDataInit();
  cInputCalDataInit();
  for (local_14 = 0; local_14 < 0x20; local_14 = local_14 + 1) {
    for (local_12 = 0; local_12 < 8; local_12 = local_12 + 1) {
      uVar2 = __divsf3(0,0);
      *(undefined4 *)(InputInstance + ((uint)local_14 * 0x10 + (uint)local_12 + 0x58e4) * 4 + 8) =
           uVar2;
    }
    *(undefined2 *)(InputInstance + (uint)local_14 * 0x40 + 0x1638c) = 0;
    InputInstance[(uint)local_14 * 0x40 + 0x16394] = 0;
    InputInstance[(local_14 + 0x58e) * 0x40 + 10] = 0x7e;
    *(undefined4 *)(InputInstance + (uint)local_14 * 0x40 + 0x16390) = 1;
    *(undefined2 *)(InputInstance + (local_14 + 0x58e) * 0x40 + 8) = InputInstance._93060_2_;
    InputInstance[local_14 + 0x16341] = 0x7e;
    InputInstance[local_14 + 0x16361] = 0;
    *(undefined4 *)(InputInstance + (uint)local_14 * 0x40 + 0x163bc) = 0;
    *(undefined4 *)(InputInstance + (uint)local_14 * 0x40 + 0x163c0) = 0;
  }
  for (local_14 = 0; local_14 < 4; local_14 = local_14 + 1) {
    InputInstance[local_14 + 0x16338] = 8;
  }
  for (local_16 = 0; local_16 < 5; local_16 = local_16 + 1) {
    InputInstance[local_16 + 0x1633c] = 0;
  }
  return local_28;
}



/* ---------------------------------------------------------------- */
/* cInputOpen @ 0001afb0  (48 bytes) */

undefined4 cInputOpen(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cInputClose @ 0001afe0  (48 bytes) */

undefined4 cInputClose(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cInputExit @ 0001b010  (532 bytes) */

undefined4 cInputExit(void)

{
  cInputCalDataExit();
  if (2 < (int)InputInstance._90712_4_) {
    munmap((void *)InputInstance._5204_4_,0x1434);
    close(InputInstance._90712_4_);
  }
  if (2 < (int)InputInstance._90708_4_) {
    munmap((void *)InputInstance._47952_4_,0xa6f8);
    close(InputInstance._90708_4_);
  }
  if (2 < (int)InputInstance._90720_4_) {
    munmap((void *)InputInstance._90704_4_,0xa6fc);
    close(InputInstance._90720_4_);
  }
  if (2 < (int)InputInstance._90716_4_) {
    munmap((void *)InputInstance._47952_4_,0xa6f8);
    close(InputInstance._90716_4_);
  }
  if (InputInstance._93204_4_ != 0) {
    cMemoryFree(InputInstance._93204_4_);
  }
  if (InputInstance._93196_4_ != 0) {
    cMemoryFree(InputInstance._93196_4_);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cInputGetDevice @ 0001b25c  (88 bytes) */

int cInputGetDevice(void)

{
  char cVar1;
  char *pcVar2;
  byte *pbVar3;
  
  pcVar2 = (char *)PrimParPointer();
  cVar1 = *pcVar2;
  pbVar3 = (byte *)PrimParPointer();
  return (int)((((int)cVar1 & 0x3fU) * 4 + (uint)*pbVar3) * 0x1000000) >> 0x18;
}



/* ---------------------------------------------------------------- */
/* cInputSetType @ 0001b2b4  (344 bytes) */

void cInputSetType(char param_1,char param_2,char param_3,undefined4 param_4)

{
  char local_b;
  char local_a;
  
  if (*(int *)(InputInstance + param_1 * 0x40 + 0x16390) == 0) {
    local_a = param_2;
    if (param_2 == '\0') {
      local_a = InputInstance[param_1 + 0x16341];
    }
    local_b = param_3;
    if (param_3 == -1) {
      local_b = InputInstance[param_1 + 0x16361];
    }
    if ((local_a != InputInstance[param_1 + 0x16341]) ||
       (local_b != InputInstance[param_1 + 0x16361])) {
      cInputSetDeviceType((int)param_1,(int)local_a,(int)local_b,param_4);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputDeviceList @ 0001b420  (304 bytes) */

void cInputDeviceList(void)

{
  char cVar1;
  ushort uVar2;
  char *pcVar3;
  int iVar4;
  undefined1 *puVar5;
  char local_9;
  
  uVar2 = CurrentProgramId();
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  iVar4 = PrimParPointer();
  puVar5 = (undefined1 *)PrimParPointer();
  *puVar5 = InputInstance[uVar2 + 0x1633c];
  InputInstance[uVar2 + 0x1633c] = 0;
  for (local_9 = '\0'; (local_9 < cVar1 && (local_9 < ' ')); local_9 = local_9 + '\x01') {
    *(undefined1 *)(iVar4 + local_9) = InputInstance[local_9 + 0x16341];
  }
  if (local_9 < cVar1) {
    *(undefined1 *)(iVar4 + local_9) = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputDevice @ 0001b560  (10292 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cInputDevice(void)

{
  char cVar1;
  undefined1 uVar2;
  char *pcVar3;
  undefined4 uVar4;
  size_t sVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined4 uVar9;
  short *psVar10;
  undefined4 uVar11;
  undefined8 uVar12;
  int local_74;
  char local_70 [6];
  ushort local_6a;
  int local_68;
  char local_64;
  char local_63;
  char local_62;
  char local_61;
  int local_60;
  char local_5a;
  undefined1 local_59;
  char *local_58;
  undefined1 local_51;
  int local_50;
  char local_4c;
  char local_4b;
  undefined1 local_4a;
  char local_49;
  char local_48;
  undefined1 local_47;
  ushort local_46;
  short local_44;
  char local_41;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  char local_32;
  char local_31;
  short local_30;
  char local_2e;
  char local_2d;
  undefined4 local_2c;
  int local_28;
  char *local_24;
  char local_1f;
  char local_1e;
  char local_1d;
  undefined1 *local_1c;
  
  local_63 = '\0';
  local_5a = 0;
  local_59 = 0;
  local_51 = 0;
  local_50 = 0;
  local_47 = 0;
  local_46 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_68 = GetObjectIp();
  pcVar3 = (char *)PrimParPointer();
  local_64 = *pcVar3;
  if ((((((local_64 != '\x03') && (local_64 != '\a')) && (local_64 != '\b')) &&
       ((local_64 != '\x04' && (local_64 != '\x01')))) && (local_64 != '\x0e')) &&
     ((local_64 != '\n' && (local_64 != '\r')))) {
    local_63 = cInputGetDevice();
  }
  switch(local_64) {
  case '\x01':
    local_24 = (char *)PrimParPointer();
    pcVar3 = (char *)PrimParPointer();
    local_1f = *pcVar3;
    local_32 = 1;
    iVar7 = sscanf(local_24,"%u",local_70);
    if (((iVar7 == 1) && ('1' < local_70[0])) &&
       ((local_70[0] < 'c' && (iVar7 = cInputInsertTypeData(local_24,(int)local_1f), iVar7 == 0))))
    {
      local_32 = 0;
    }
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_32;
    break;
  case '\x02':
    if (local_63 < ' ') {
      local_5a = *(undefined1 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38 + 0xf);
      local_51 = *(undefined1 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38 + 0x10);
      local_59 = InputInstance[(char)InputInstance[local_63 + 0x16341] + 0x16b89];
      local_47 = *(undefined1 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38 + 0x13);
    }
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_5a;
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_51;
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_59;
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_47;
    break;
  case '\x03':
    pcVar3 = (char *)PrimParPointer();
    local_4c = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_4b = *pcVar3;
    puVar6 = (undefined4 *)PrimParPointer();
    local_3c = __aeabi_i2f(*puVar6);
    puVar6 = (undefined4 *)PrimParPointer();
    uVar9 = __aeabi_i2f(*puVar6);
    if ((('\0' < local_4c) && (-1 < local_4b)) && (local_4b < '\b')) {
      *(undefined4 *)(InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c4c) = local_3c;
      *(undefined4 *)(InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c50) = uVar9;
    }
    break;
  case '\x04':
    pcVar3 = (char *)PrimParPointer();
    local_4c = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    cVar1 = *pcVar3;
    if ((('\0' < local_4c) && (-1 < cVar1)) && (cVar1 < '\b')) {
      InputInstance[cVar1 * 0xc + local_4c * 0x60 + 0x16c48] = 0;
    }
    break;
  case '\x05':
    local_4c = 0x7e;
    local_4b = 0;
    if (local_63 < ' ') {
      local_4c = InputInstance[local_63 + 0x16341];
      local_4b = InputInstance[local_63 + 0x16361];
    }
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_4c;
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_4b;
    break;
  case '\x06':
    pcVar3 = (char *)PrimParPointer();
    local_61 = *pcVar3;
    local_60 = PrimParPointer();
    local_5a = '\0';
    if (local_63 < ' ') {
      local_58 = (char *)(InputInstance._93196_4_ +
                          (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38 +
                         0x31);
      if (-1 < _DAT_0003a768) {
        sVar5 = strlen(local_58);
        local_32 = (char)sVar5 + '\x01';
        if (local_61 == -1) {
          local_61 = local_32;
        }
        local_60 = VmMemoryResize((int)_DAT_0003a768,(int)local_61);
      }
      if (local_60 != 0) {
        for (; ((int)local_5a < local_61 + -1 && (local_58[local_5a] != '\0'));
            local_5a = local_5a + '\x01') {
          *(char *)(local_60 + local_5a) = local_58[local_5a];
        }
        for (; (int)local_5a < local_61 + -1; local_5a = local_5a + '\x01') {
          *(undefined1 *)(local_60 + local_5a) = 0x20;
        }
      }
    }
    if (local_60 != 0) {
      *(undefined1 *)(local_60 + local_5a) = 0;
    }
    break;
  case '\a':
    pcVar3 = (char *)PrimParPointer();
    local_4c = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_4b = *pcVar3;
    puVar6 = (undefined4 *)PrimParPointer();
    local_3c = __aeabi_i2f(*puVar6);
    if ((('\0' < local_4c) && (-1 < local_4b)) &&
       ((local_4b < '\b' &&
        (iVar7 = cInputFindDevice((int)local_4c,(int)local_4b,&local_6a), iVar7 == 0)))) {
      if (InputInstance[local_4b * 0xc + local_4c * 0x60 + 0x16c48] == '\0') {
        InputInstance[local_4b * 0xc + local_4c * 0x60 + 0x16c48] = 1;
        *(undefined4 *)(InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c50) =
             *(undefined4 *)(InputInstance._93196_4_ + (uint)local_6a * 0x38 + 0x18);
      }
      else {
        uVar11 = *(undefined4 *)(InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c4c);
        uVar9 = __aeabi_fsub(local_3c,*(undefined4 *)
                                       (InputInstance._93196_4_ + (uint)local_6a * 0x38 + 0x24));
        uVar4 = __aeabi_fsub(*(undefined4 *)
                              (InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c50),
                             *(undefined4 *)
                              (InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c4c));
        uVar9 = __mulsf3(uVar9,uVar4);
        uVar4 = __aeabi_fsub(*(undefined4 *)(InputInstance._93196_4_ + (uint)local_6a * 0x38 + 0x28)
                             ,*(undefined4 *)
                               (InputInstance._93196_4_ + (uint)local_6a * 0x38 + 0x24));
        uVar9 = __divsf3(uVar9,uVar4);
        local_3c = __addsf3(uVar11,uVar9);
      }
      *(undefined4 *)(InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c4c) = local_3c;
    }
    break;
  case '\b':
    pcVar3 = (char *)PrimParPointer();
    local_4c = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_4b = *pcVar3;
    puVar6 = (undefined4 *)PrimParPointer();
    local_38 = __aeabi_i2f(*puVar6);
    if (((('\0' < local_4c) && (-1 < local_4b)) && (local_4b < '\b')) &&
       (iVar7 = cInputFindDevice((int)local_4c,(int)local_4b,&local_6a), iVar7 == 0)) {
      if (InputInstance[local_4b * 0xc + local_4c * 0x60 + 0x16c48] == '\0') {
        InputInstance[local_4b * 0xc + local_4c * 0x60 + 0x16c48] = 1;
        *(undefined4 *)(InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c4c) =
             *(undefined4 *)(InputInstance._93196_4_ + (uint)local_6a * 0x38 + 0x14);
      }
      else {
        uVar11 = *(undefined4 *)(InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c4c);
        uVar9 = __aeabi_fsub(local_38,*(undefined4 *)
                                       (InputInstance._93196_4_ + (uint)local_6a * 0x38 + 0x24));
        uVar4 = __aeabi_fsub(*(undefined4 *)
                              (InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c50),
                             *(undefined4 *)
                              (InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c4c));
        uVar9 = __mulsf3(uVar9,uVar4);
        uVar4 = __aeabi_fsub(*(undefined4 *)(InputInstance._93196_4_ + (uint)local_6a * 0x38 + 0x28)
                             ,*(undefined4 *)
                               (InputInstance._93196_4_ + (uint)local_6a * 0x38 + 0x24));
        uVar9 = __divsf3(uVar9,uVar4);
        local_38 = __addsf3(uVar11,uVar9);
      }
      *(undefined4 *)(InputInstance + local_4b * 0xc + local_4c * 0x60 + 0x16c50) = local_38;
    }
    break;
  case '\t':
    pcVar3 = (char *)PrimParPointer();
    local_31 = *pcVar3;
    psVar10 = (short *)PrimParPointer();
    local_30 = *psVar10;
    pcVar3 = (char *)PrimParPointer();
    local_2e = *pcVar3;
    local_2c = PrimParPointer();
    pcVar3 = (char *)PrimParPointer();
    local_2d = *pcVar3;
    local_28 = PrimParPointer();
    if (-1 < _DAT_0003a768) {
      local_50 = (int)local_2d;
      if (local_50 < 0) {
        local_50 = -local_50;
      }
      local_28 = VmMemoryResize((int)_DAT_0003a768,local_50);
    }
    if (local_28 != 0) {
      local_74 = 1;
      iVar7 = cInputSetupDevice((int)local_63,(int)local_31,(int)local_30,(int)local_2e,local_2c,
                                (int)local_2d,local_28,&local_74);
      if (iVar7 == 1) {
        SetObjectIp(local_68 + -1);
        SetDispatchStatus(0x1000);
      }
    }
    break;
  case '\n':
    pcVar3 = (char *)PrimParPointer();
    local_62 = *pcVar3;
    if (local_62 == '\0') {
      ClrLayer();
    }
    else {
      local_74 = 0;
      if (local_62 == -1) {
        MoreLayers = '\x01';
        local_62 = ActLayer;
      }
      if (local_62 == '\0') {
        ClrLayer();
      }
      else {
        local_74 = cDaisyReady();
        if (local_74 == 0) {
          DaisyBuf[0] = 0;
          DaisyBuf[1] = 0;
          DaisyBuf[2] = 0x99;
          DaisyBuf[3] = 10;
          DaisyBuf[4] = 0;
          local_74 = cDaisyDownStreamCmd(DaisyBuf,5,(int)local_62);
        }
      }
      if ((local_74 != 1) && (MoreLayers != '\0')) {
        ActLayer = ActLayer + '\x01';
        if (ActLayer < '\x04') {
          local_74 = 1;
        }
        else {
          ActLayer = '\0';
          MoreLayers = '\0';
        }
      }
      if (local_74 == 1) {
        SetObjectIp(local_68 + -1);
        SetDispatchStatus(0x1000);
      }
    }
    break;
  case '\v':
    local_50 = 0x80000000;
    if (local_63 < ' ') {
      local_40 = cInputReadDeviceRaw((int)local_63,0,0,0);
      uVar12 = __extendsfdf2(local_40);
      uVar9 = (undefined4)((ulonglong)uVar12 >> 0x20);
      iVar7 = __unorddf2((int)uVar12,uVar9,(int)uVar12,uVar9);
      if (iVar7 == 0) {
        local_50 = __aeabi_f2iz(local_40);
      }
    }
    puVar6 = (undefined4 *)PrimParPointer();
    *puVar6 = local_50;
    break;
  case '\f':
    local_4a = 0x7e;
    if (local_63 < ' ') {
      local_4a = InputInstance[(local_63 + 0x58e) * 0x40 + 10];
    }
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_4a;
    break;
  case '\r':
    pcVar3 = (char *)PrimParPointer();
    local_62 = *pcVar3;
    if (local_62 == '\0') {
      StopLayer();
    }
    else {
      local_74 = 0;
      if (local_62 == -1) {
        MoreLayers = '\x01';
        local_62 = ActLayer;
      }
      if (local_62 == '\0') {
        StopLayer();
      }
      else {
        local_74 = cDaisyReady();
        if (local_74 == 0) {
          DaisyBuf[0] = 0;
          DaisyBuf[1] = 0;
          DaisyBuf[2] = 0x99;
          DaisyBuf[3] = 0xd;
          DaisyBuf[4] = 0;
          local_74 = cDaisyDownStreamCmd(DaisyBuf,5,(int)local_62);
        }
      }
      if ((local_74 != 1) && (MoreLayers != '\0')) {
        ActLayer = ActLayer + '\x01';
        if (ActLayer < '\x04') {
          local_74 = 1;
        }
        else {
          ActLayer = '\0';
          MoreLayers = '\0';
        }
      }
      if (local_74 == 1) {
        SetObjectIp(local_68 + -1);
        SetDispatchStatus(0x1000);
      }
    }
    break;
  case '\x0e':
    pcVar3 = (char *)PrimParPointer();
    local_4c = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_4b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_1e = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_1d = *pcVar3;
    local_32 = 1;
    if (((((('1' < local_4c) && (local_4c < 'c')) && (-1 < local_4b)) &&
         ((local_4b < '\b' && ('1' < local_1e)))) &&
        ((local_1e < 'c' && ((-1 < local_1d && (local_1d < '\b')))))) &&
       (iVar7 = cInputChangeTypeData((int)local_4c,(int)local_4b,(int)local_1e,(int)local_1d),
       iVar7 == 0)) {
      local_32 = 0;
    }
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_32;
    break;
  case '\x0f':
    pcVar3 = (char *)PrimParPointer();
    local_2e = *pcVar3;
    local_2c = PrimParPointer();
    pcVar3 = (char *)PrimParPointer();
    local_2d = *pcVar3;
    local_28 = PrimParPointer();
    local_1c = (undefined1 *)PrimParPointer();
    if (-1 < _DAT_0003a768) {
      local_50 = (int)local_2d;
      if (local_50 < 0) {
        local_50 = -local_50;
      }
      local_28 = VmMemoryResize((int)_DAT_0003a768,local_50);
    }
    if (local_28 != 0) {
      local_74 = 1;
      iVar7 = cInputSetupDevice((int)local_63,1,0,(int)local_2e,local_2c,(int)local_2d,local_28,
                                &local_74);
      if (iVar7 == 1) {
        SetObjectIp(local_68 + -1);
        SetDispatchStatus(0x1000);
      }
      *local_1c = (char)local_74;
    }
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
    pcVar3 = (char *)PrimParPointer();
    local_61 = *pcVar3;
    local_60 = PrimParPointer();
    local_5a = '\0';
    if (local_63 < ' ') {
      local_58 = (char *)(InputInstance._93196_4_ +
                         (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38);
      if (-1 < _DAT_0003a768) {
        sVar5 = strlen(local_58);
        local_32 = (char)sVar5 + '\x01';
        if (local_61 == -1) {
          local_61 = local_32;
        }
        local_60 = VmMemoryResize((int)_DAT_0003a768,(int)local_61);
      }
      if (local_60 != 0) {
        for (; ((int)local_5a < local_61 + -1 && (local_58[local_5a] != '\0'));
            local_5a = local_5a + '\x01') {
          *(char *)(local_60 + local_5a) = local_58[local_5a];
        }
        for (; (int)local_5a < local_61 + -1; local_5a = local_5a + '\x01') {
          *(undefined1 *)(local_60 + local_5a) = 0x20;
        }
      }
    }
    if (local_60 != 0) {
      *(undefined1 *)(local_60 + local_5a) = 0;
    }
    break;
  case '\x16':
    pcVar3 = (char *)PrimParPointer();
    local_4b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_61 = *pcVar3;
    local_60 = PrimParPointer();
    local_5a = '\0';
    if ((local_63 < ' ') && (local_4c = InputInstance[local_63 + 0x16341], -1 < local_4c)) {
      for (local_46 = 0; local_46 < (ushort)InputInstance._93194_2_; local_46 = local_46 + 1) {
        if ((local_4c == *(char *)(InputInstance._93196_4_ + (uint)local_46 * 0x38 + 0xc)) &&
           (local_4b == *(char *)(InputInstance._93196_4_ + (uint)local_46 * 0x38 + 0xe))) {
          local_58 = (char *)(InputInstance._93196_4_ + (uint)local_46 * 0x38);
          if (-1 < _DAT_0003a768) {
            sVar5 = strlen(local_58);
            local_32 = (char)sVar5 + '\x01';
            if (local_61 == -1) {
              local_61 = local_32;
            }
            local_60 = VmMemoryResize((int)_DAT_0003a768,(int)local_61);
          }
          if (local_60 != 0) {
            for (; ((int)local_5a < local_61 + -1 && (local_58[local_5a] != '\0'));
                local_5a = local_5a + '\x01') {
              *(char *)(local_60 + local_5a) = local_58[local_5a];
            }
            for (; (int)local_5a < local_61 + -1; local_5a = local_5a + '\x01') {
              *(undefined1 *)(local_60 + local_5a) = 0x20;
            }
          }
          local_46 = InputInstance._93194_2_;
        }
      }
    }
    if (local_60 != 0) {
      *(undefined1 *)(local_60 + local_5a) = 0;
    }
    break;
  case '\x17':
    pcVar3 = (char *)PrimParPointer();
    local_4c = *pcVar3;
    puVar6 = (undefined4 *)PrimParPointer();
    local_50 = *puVar6;
    cVar1 = InputInstance[(local_63 + 0x58e) * 0x40 + 10];
    uVar9 = __aeabi_i2f(local_50);
    cInputWriteDeviceRaw((int)local_63,(int)cVar1,(int)local_4c,uVar9);
    break;
  case '\x18':
    if (local_63 < ' ') {
      local_5a = *(undefined1 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38 + 0x11);
      local_51 = *(undefined1 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38 + 0x12);
    }
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_5a;
    puVar8 = (undefined1 *)PrimParPointer();
    *puVar8 = local_51;
    break;
  case '\x19':
    __divsf3(0,0);
    local_40 = 0;
    if (((local_63 < ' ') && (InputInstance[(local_63 + 0x58e) * 0x40 + 10] != '~')) &&
       (InputInstance[(local_63 + 0x58e) * 0x40 + 10] != '\x7f')) {
      local_40 = __aeabi_i2f(*(undefined4 *)(InputInstance + local_63 * 0x40 + 0x163bc));
    }
    puVar6 = (undefined4 *)PrimParPointer();
    *puVar6 = local_40;
    break;
  case '\x1a':
    if (local_63 < ' ') {
      *(undefined4 *)(InputInstance + local_63 * 0x40 + 0x163bc) = 0;
      *(undefined4 *)(InputInstance + local_63 * 0x40 + 0x163c0) = 0;
    }
    break;
  case '\x1b':
    goto LAB_0001d0cc;
  case '\x1c':
    goto LAB_0001d0cc;
  case '\x1d':
LAB_0001d0cc:
    pcVar3 = (char *)PrimParPointer();
    local_4c = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_4b = *pcVar3;
    pcVar3 = (char *)PrimParPointer();
    local_49 = *pcVar3;
    local_48 = '\0';
    local_41 = '\0';
    local_44 = CallingObjectId();
    if (local_63 < ' ') {
      if ((InputInstance[(local_63 + 0x58e) * 0x40 + 10] == '~') ||
         (InputInstance[(local_63 + 0x58e) * 0x40 + 10] == '\x7f')) {
        SetInstructions(0);
      }
      else {
        if (local_4c == '\0') {
          local_4c = InputInstance[local_63 + 0x16341];
        }
        if (local_4b == -1) {
          local_4b = InputInstance[local_63 + 0x16361];
        }
        if ((InputInstance[local_63 * 0x40 + 0x16394] == '\0') &&
           ((local_4c != InputInstance[local_63 + 0x16341] ||
            (local_4b != InputInstance[local_63 + 0x16361])))) {
          if ((*(short *)(InputInstance + local_63 * 0x40 + 0x1638c) == 0) ||
             (local_44 == *(short *)(InputInstance + local_63 * 0x40 + 0x1638c))) {
            *(short *)(InputInstance + local_63 * 0x40 + 0x1638c) = local_44;
            cInputSetDeviceType((int)local_63,(int)local_4c,(int)local_4b,0x119a);
            *(undefined2 *)(InputInstance + (local_63 + 0x58e) * 0x40 + 6) = 0x4b0;
            InputInstance[local_63 * 0x40 + 0x16394] = 0;
          }
          else {
            local_41 = '\x01';
          }
        }
        if (local_41 == '\0') {
          if (*(int *)(InputInstance + local_63 * 0x40 + 0x16390) == 1) {
            local_41 = '\x01';
            if (InputInstance[local_63 * 0x40 + 0x16394] == '\0') {
              *(undefined2 *)(InputInstance + (local_63 + 0x58e) * 0x40 + 6) = 0x4b0;
              InputInstance[local_63 * 0x40 + 0x16394] = 1;
            }
            else if (*(short *)(InputInstance + (local_63 + 0x58e) * 0x40 + 6) == 0) {
              *(undefined2 *)(InputInstance + local_63 * 0x40 + 0x1638c) = 0;
              InputInstance[local_63 * 0x40 + 0x16394] = 0;
              local_41 = '\0';
            }
          }
          else {
            for (; (local_48 < local_49 && (local_48 < '\b')); local_48 = local_48 + '\x01') {
              if (local_64 == '\x1c') {
                local_40 = cInputReadDeviceRaw((int)local_63,(int)local_48,0,0);
                uVar12 = __extendsfdf2(local_40);
                uVar9 = (undefined4)((ulonglong)uVar12 >> 0x20);
                iVar7 = __unorddf2((int)uVar12,uVar9,(int)uVar12,uVar9);
                if (iVar7 == 0) {
                  puVar6 = (undefined4 *)PrimParPointer();
                  uVar9 = __aeabi_f2iz(local_40);
                  *puVar6 = uVar9;
                }
                else {
                  puVar6 = (undefined4 *)PrimParPointer();
                  *puVar6 = 0x80000000;
                }
              }
              else if (local_64 == '\x1d') {
                local_40 = cInputReadDeviceSi((int)local_63,(int)local_48,0,0);
                puVar6 = (undefined4 *)PrimParPointer();
                *puVar6 = local_40;
              }
              else if (local_64 == '\x1b') {
                puVar8 = (undefined1 *)PrimParPointer();
                uVar2 = cInputReadDevicePct((int)local_63,(int)local_48,0,0);
                *puVar8 = uVar2;
              }
            }
          }
        }
      }
      if (*(int *)(InputInstance + local_63 * 0x40 + 0x16390) != 1) {
        *(undefined2 *)(InputInstance + local_63 * 0x40 + 0x1638c) = 0;
        InputInstance[local_63 * 0x40 + 0x16394] = 0;
      }
    }
    if (local_41 == '\0') {
      for (; local_48 < local_49; local_48 = local_48 + '\x01') {
        if (local_64 == '\x1c') {
          puVar6 = (undefined4 *)PrimParPointer();
          *puVar6 = 0x80000000;
        }
        else if (local_64 == '\x1d') {
          puVar6 = (undefined4 *)PrimParPointer();
          uVar9 = __divsf3(0,0);
          *puVar6 = uVar9;
        }
        else if (local_64 == '\x1b') {
          puVar8 = (undefined1 *)PrimParPointer();
          *puVar8 = 0x80;
        }
      }
    }
    else {
      SetObjectIp(local_68 + -1);
      SetDispatchStatus(0x1000);
    }
    break;
  case '\x1e':
    if (local_63 < ' ') {
      local_3c = *(undefined4 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38 + 0x24);
      local_38 = *(undefined4 *)
                  (InputInstance._93196_4_ +
                   (uint)*(ushort *)(InputInstance + (local_63 + 0x58e) * 0x40 + 8) * 0x38 + 0x28);
    }
    puVar6 = (undefined4 *)PrimParPointer();
    *puVar6 = local_3c;
    puVar6 = (undefined4 *)PrimParPointer();
    *puVar6 = local_38;
    break;
  case '\x1f':
    __divsf3(0,0);
    local_40 = 0;
    if (((local_63 < ' ') && (InputInstance[(local_63 + 0x58e) * 0x40 + 10] != '~')) &&
       (InputInstance[(local_63 + 0x58e) * 0x40 + 10] != '\x7f')) {
      local_40 = __aeabi_i2f(*(undefined4 *)(InputInstance + local_63 * 0x40 + 0x163c0));
    }
    puVar6 = (undefined4 *)PrimParPointer();
    *puVar6 = local_40;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputRead @ 0001de04  (160 bytes) */

void cInputRead(void)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  char *pcVar4;
  undefined1 *puVar5;
  
  cVar2 = cInputGetDevice();
  pcVar4 = (char *)PrimParPointer();
  cVar1 = *pcVar4;
  pcVar4 = (char *)PrimParPointer();
  if (cVar2 < ' ') {
    cInputSetType((int)cVar2,(int)cVar1,(int)*pcVar4,0x1326);
  }
  puVar5 = (undefined1 *)PrimParPointer();
  uVar3 = cInputReadDevicePct((int)cVar2,0,0,0);
  *puVar5 = uVar3;
  return;
}



/* ---------------------------------------------------------------- */
/* cInputReadSi @ 0001dea8  (156 bytes) */

void cInputReadSi(void)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  
  cVar2 = cInputGetDevice();
  pcVar3 = (char *)PrimParPointer();
  cVar1 = *pcVar3;
  pcVar3 = (char *)PrimParPointer();
  if (cVar2 < ' ') {
    cInputSetType((int)cVar2,(int)cVar1,(int)*pcVar3,0x134b);
  }
  puVar4 = (undefined4 *)PrimParPointer();
  uVar5 = cInputReadDeviceSi((int)cVar2,0,0,0);
  *puVar4 = uVar5;
  return;
}



/* ---------------------------------------------------------------- */
/* cInputTest @ 0001df48  (148 bytes) */

void cInputTest(void)

{
  char cVar1;
  undefined1 *puVar2;
  undefined1 local_a;
  
  local_a = 1;
  cVar1 = cInputGetDevice();
  if (cVar1 < ' ') {
    if (*(int *)(InputInstance + cVar1 * 0x40 + 0x16390) != 1) {
      local_a = 0;
    }
  }
  puVar2 = (undefined1 *)PrimParPointer();
  *puVar2 = local_a;
  return;
}



/* ---------------------------------------------------------------- */
/* cInputReady @ 0001dfe8  (148 bytes) */

void cInputReady(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = GetObjectIp();
  cVar1 = cInputGetDevice();
  if (cVar1 < ' ') {
    if (*(int *)(InputInstance + cVar1 * 0x40 + 0x16390) == 1) {
      SetObjectIp(iVar2 + -1);
      SetDispatchStatus(0x1000);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputWrite @ 0001e088  (692 bytes) */

void cInputWrite(void)

{
  char *pcVar1;
  undefined1 auStack_b9 [127];
  char local_3a;
  undefined1 auStack_39 [32];
  char local_19;
  int local_18;
  char local_12;
  char local_11;
  int local_10;
  int local_c;
  
  local_c = 0x8000;
  local_10 = GetObjectIp();
  local_12 = cInputGetDevice();
  pcVar1 = (char *)PrimParPointer();
  local_19 = *pcVar1;
  local_18 = PrimParPointer();
  if (local_12 < '\x10') {
    if (InputInstance[local_12 + 0x16341] == '|') {
      local_c = 0x100;
    }
    else if (InputInstance[(local_12 + 0x58e) * 0x40 + 10] == 'z') {
      if (('\0' < local_19) && (local_19 < '!')) {
        if ((*(byte *)(InputInstance._47952_4_ + (int)local_12 + 0xa670) & 0x10) == 0) {
          *(undefined4 *)(InputInstance + local_12 * 0x40 + 0x16390) = 1;
          *(byte *)(InputInstance._47952_4_ + (int)local_12 + 0xa670) =
               *(byte *)(InputInstance._47952_4_ + (int)local_12 + 0xa670) & 0xf7;
          local_3a = local_12;
          for (local_11 = '\0'; local_11 < local_19; local_11 = local_11 + '\x01') {
            auStack_39[local_11] = *(undefined1 *)(local_18 + local_11);
          }
          if (2 < (int)InputInstance._90708_4_) {
            write(InputInstance._90708_4_,&local_3a,(int)local_19 + 1);
          }
          local_c = 0x100;
        }
        else {
          local_c = 0x1000;
        }
      }
    }
    else {
      local_c = 0x100;
    }
  }
  if (local_c == 0x1000) {
    SetObjectIp(local_10 + -1);
  }
  SetDispatchStatus(local_c);
  return;
}



/* ---------------------------------------------------------------- */
/* cInputReadExt @ 0001e358  (696 bytes) */

void cInputReadExt(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  undefined1 uVar6;
  char *pcVar7;
  int iVar8;
  undefined1 *puVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined8 uVar13;
  char local_11;
  
  cVar5 = cInputGetDevice();
  pcVar7 = (char *)PrimParPointer();
  cVar1 = *pcVar7;
  pcVar7 = (char *)PrimParPointer();
  cVar2 = *pcVar7;
  pcVar7 = (char *)PrimParPointer();
  cVar3 = *pcVar7;
  pcVar7 = (char *)PrimParPointer();
  cVar4 = *pcVar7;
  local_11 = '\0';
  if (cVar5 < ' ') {
    cInputSetType((int)cVar5,(int)cVar1,(int)cVar2,0x1413);
    for (; (local_11 < cVar4 && (local_11 < '\b')); local_11 = local_11 + '\x01') {
      if (cVar3 == '\x12') {
        uVar11 = cInputReadDeviceRaw((int)cVar5,(int)local_11,0,0);
        uVar13 = __extendsfdf2(uVar11);
        uVar12 = (undefined4)((ulonglong)uVar13 >> 0x20);
        iVar8 = __unorddf2((int)uVar13,uVar12,(int)uVar13,uVar12);
        if (iVar8 == 0) {
          puVar10 = (undefined4 *)PrimParPointer();
          uVar11 = __aeabi_f2iz(uVar11);
          *puVar10 = uVar11;
        }
        else {
          puVar10 = (undefined4 *)PrimParPointer();
          *puVar10 = 0x80000000;
        }
      }
      else if (cVar3 == '\x13') {
        puVar10 = (undefined4 *)PrimParPointer();
        uVar11 = cInputReadDeviceSi((int)cVar5,(int)local_11,0,0);
        *puVar10 = uVar11;
      }
      else if (cVar3 == '\x10') {
        puVar9 = (undefined1 *)PrimParPointer();
        uVar6 = cInputReadDevicePct((int)cVar5,(int)local_11,0,0);
        *puVar9 = uVar6;
      }
      else {
        puVar9 = (undefined1 *)PrimParPointer();
        *puVar9 = 0x80;
      }
    }
  }
  for (; local_11 < cVar4; local_11 = local_11 + '\x01') {
    if (cVar3 == '\x12') {
      puVar10 = (undefined4 *)PrimParPointer();
      *puVar10 = 0x80000000;
    }
    else if (cVar3 == '\x13') {
      puVar10 = (undefined4 *)PrimParPointer();
      uVar11 = __divsf3(0,0);
      *puVar10 = uVar11;
    }
    else if (cVar3 == '\x10') {
      puVar9 = (undefined1 *)PrimParPointer();
      *puVar9 = 0x80;
    }
    else {
      puVar9 = (undefined1 *)PrimParPointer();
      *puVar9 = 0x80;
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cInputSample @ 0001e618  (592 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cInputSample(void)

{
  short sVar1;
  undefined4 *puVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  int local_1c;
  short local_16;
  char local_13;
  
  puVar2 = (undefined4 *)PrimParPointer();
  uVar10 = *puVar2;
  psVar3 = (short *)PrimParPointer();
  sVar1 = *psVar3;
  iVar4 = PrimParPointer();
  iVar5 = PrimParPointer();
  iVar6 = PrimParPointer();
  iVar7 = PrimParPointer();
  iVar8 = PrimParPointer();
  local_1c = PrimParPointer();
  if ((-1 < _DAT_0003a768) && (0 < sVar1)) {
    local_1c = VmMemoryResize((int)_DAT_0003a768,(int)sVar1);
  }
  if (local_1c != 0) {
    for (local_16 = 0; local_16 < sVar1; local_16 = local_16 + 1) {
      local_13 = *(char *)(iVar5 + local_16);
      if ('\x03' < local_13) {
        local_13 = local_13 + '\f';
      }
      uVar9 = __divsf3(0,0);
      *(undefined4 *)(local_1c + local_16 * 4) = uVar9;
      if ((-1 < local_13) && (local_13 < ' ')) {
        cInputSetType((int)local_13,(int)*(char *)(iVar6 + local_16),
                      (int)*(char *)(iVar7 + local_16),0x14a7);
        uVar9 = cInputReadDeviceSi((int)local_13,(int)*(char *)(iVar8 + local_16),(int)(short)uVar10
                                   ,iVar4 + local_16 * 2);
        *(undefined4 *)(local_1c + local_16 * 4) = uVar9;
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_idiv @ 0001e87c  (24 bytes) */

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
                    /* WARNING: Could not recover jumptable at 0x0001e8c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(iVar2 * 0xc + 0x1e8cc))();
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
/* .divsi3_nodiv0 @ 0001e884  (520 bytes) */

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
                    /* WARNING: Could not recover jumptable at 0x0001e8c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(iVar2 * 0xc + 0x1e8cc))();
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
/* __aeabi_idivmod @ 0001ea9c  (32 bytes) */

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
/* __aeabi_drsub @ 0001eabc  (8 bytes) */

void __aeabi_drsub(undefined4 param_1,uint param_2)

{
  __aeabi_dadd(param_1,param_2 ^ 0x80000000);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_dsub @ 0001eac4  (4 bytes) */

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
LAB_0001ed38:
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
      if (0xffbfffff < uVar10 << 0x15) goto LAB_0001ed38;
    }
LAB_0001ebe0:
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
  if ((uVar12 & 0x100000) != 0) goto LAB_0001ebe0;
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
      goto LAB_0001ec60;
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
LAB_0001ec60:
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
/* __aeabi_dadd @ 0001eac8  (684 bytes) */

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
LAB_0001ed38:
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
      if (0xffbfffff < uVar9 << 0x15) goto LAB_0001ed38;
    }
LAB_0001ebe0:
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
  if ((uVar11 & 0x100000) != 0) goto LAB_0001ebe0;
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
      goto LAB_0001ec60;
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
LAB_0001ec60:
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
/* __floatunsidf @ 0001ed74  (36 bytes) */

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
      goto LAB_0001ec60;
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
LAB_0001ec60:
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
/* __aeabi_i2d @ 0001ed98  (40 bytes) */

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
      goto LAB_0001ec60;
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
LAB_0001ec60:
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
/* __extendsfdf2 @ 0001edc0  (64 bytes) */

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
      goto LAB_0001ec60;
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
LAB_0001ec60:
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
/* __aeabi_ul2d @ 0001ee00  (20 bytes) */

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
LAB_0001ebe0:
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
  if ((param_2 & 0x100000) != 0) goto LAB_0001ebe0;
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
      goto LAB_0001ec60;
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
LAB_0001ec60:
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
/* __aeabi_l2d @ 0001ee14  (96 bytes) */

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
LAB_0001ebe0:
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
  if ((uVar4 & 0x100000) != 0) goto LAB_0001ebe0;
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
      goto LAB_0001ec60;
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
LAB_0001ec60:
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
/* __unorddf2 @ 0001ee74  (56 bytes) */

undefined4 __unorddf2(int param_1,uint param_2,int param_3,uint param_4)

{
  if ((((int)(param_2 << 1) >> 0x15 == -1) && (param_1 != 0 || (param_2 & 0xfffff) != 0)) ||
     (((int)(param_4 << 1) >> 0x15 == -1 && (param_3 != 0 || (param_4 & 0xfffff) != 0)))) {
    return 1;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* __aeabi_frsub @ 0001eeac  (8 bytes) */

void __aeabi_frsub(uint param_1)

{
  __addsf3(param_1 ^ 0x80000000);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fsub @ 0001eeb4  (4 bytes) */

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
LAB_0001f018:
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
      if (0xfd < uVar7) goto LAB_0001f018;
    }
  }
  uVar4 = uVar4 + uVar8 * 0x800000 + (uint)(0x7fffffff < uVar5);
  if (uVar5 == 0x80000000) {
    uVar4 = uVar4 & 0xfffffffe;
  }
  return uVar4 | param_1;
}



/* ---------------------------------------------------------------- */
/* __addsf3 @ 0001eeb8  (400 bytes) */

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
LAB_0001f018:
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
      if (0xfd < uVar7) goto LAB_0001f018;
    }
  }
  uVar4 = uVar4 + uVar8 * 0x800000 + (uint)(0x7fffffff < uVar6);
  if (uVar6 == 0x80000000) {
    uVar4 = uVar4 & 0xfffffffe;
  }
  return uVar4 | param_1;
}



/* ---------------------------------------------------------------- */
/* __floatunsisf @ 0001f048  (8 bytes) */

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
/* __aeabi_i2f @ 0001f050  (32 bytes) */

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
/* __floatundisf @ 0001f070  (16 bytes) */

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
/* __floatdisf @ 0001f080  (124 bytes) */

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
/* __mulsf3 @ 0001f0fc  (408 bytes) */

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
      goto LAB_0001f278;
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
LAB_0001f278:
  return uVar3 & 0x80000000 | 0x7f800000;
}



/* ---------------------------------------------------------------- */
/* __divsf3 @ 0001f294  (352 bytes) */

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
LAB_0001f288:
        return param_1 | 0x7fc00000;
      }
      if (param_4 == 0xff) {
        param_1 = param_2;
        goto LAB_0001f288;
      }
    }
    else {
      if (param_4 == 0xff) {
        if ((param_2 & 0x7fffff) == 0) {
LAB_0001f22c:
          return (param_1 ^ param_2) & 0x80000000;
        }
        param_1 = param_2;
        goto LAB_0001f288;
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
        goto LAB_0001f2ac;
      }
      if ((param_1 & 0x7fffffff) == 0) {
        if ((param_2 & 0x7fffffff) != 0) goto LAB_0001f22c;
        goto LAB_0001f288;
      }
    }
    param_1 = param_1 ^ param_2;
  }
  else {
LAB_0001f2ac:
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
/* __gtsf2 @ 0001f3f4  (8 bytes) */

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
/* __ltsf2 @ 0001f3fc  (8 bytes) */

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
/* __nesf2 @ 0001f404  (100 bytes) */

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
/* __aeabi_cfrcmple @ 0001f468  (16 bytes) */

void __aeabi_cfrcmple(undefined4 param_1,undefined4 param_2)

{
  __aeabi_cfcmpeq(param_2,param_1);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_cfcmpeq @ 0001f478  (20 bytes) */

undefined8 __aeabi_cfcmpeq(undefined4 param_1,undefined4 param_2)

{
  __nesf2();
  return CONCAT44(param_2,param_1);
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpeq @ 0001f48c  (20 bytes) */

undefined1 __aeabi_fcmpeq(void)

{
  undefined1 in_ZR;
  
  __aeabi_cfcmpeq();
  return in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmplt @ 0001f4a0  (20 bytes) */

bool __aeabi_fcmplt(void)

{
  undefined1 in_CY;
  
  __aeabi_cfcmpeq();
  return !(bool)in_CY;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmple @ 0001f4b4  (20 bytes) */

bool __aeabi_fcmple(void)

{
  undefined1 in_ZR;
  undefined1 in_CY;
  
  __aeabi_cfcmpeq();
  return !(bool)in_CY || (bool)in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpge @ 0001f4c8  (20 bytes) */

bool __aeabi_fcmpge(void)

{
  undefined1 in_ZR;
  undefined1 in_CY;
  
  __aeabi_cfrcmple();
  return !(bool)in_CY || (bool)in_ZR;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fcmpgt @ 0001f4dc  (20 bytes) */

bool __aeabi_fcmpgt(void)

{
  undefined1 in_CY;
  
  __aeabi_cfrcmple();
  return !(bool)in_CY;
}



/* ---------------------------------------------------------------- */
/* __aeabi_f2iz @ 0001f4f0  (92 bytes) */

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
/* __fixunssfsi @ 0001f54c  (84 bytes) */

uint __fixunssfsi(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  if ((SUB41(param_1 >> 0x1f,0)) || (param_1 << 1 < 0x7f000000)) {
    return 0;
  }
  iVar1 = -((param_1 & 0x7fffffff) >> 0x17);
  uVar2 = iVar1 + 0x9e;
  if (-1 < (int)uVar2) {
    return (param_1 << 8 | 0x80000000) >> (uVar2 & 0xff);
  }
  if ((iVar1 == -0xff) && ((param_1 & 0x7fffff) != 0)) {
    return 0;
  }
  return 0xffffffff;
}



/* ---------------------------------------------------------------- */
/* __aeabi_ldiv0 @ 0001f5a0  (16 bytes) */

void __aeabi_ldiv0(void)

{
  raise(8);
  return;
}



/* ---------------------------------------------------------------- */
/* _fini @ 0001f5b0  (8 bytes) */

void _fini(void)

{
  return;
}



