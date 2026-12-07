/* libc_memory.so : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* _init @ 0001190c  (12 bytes) */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  iVar1 = call_gmon_start();
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* call_gmon_start @ 00011cec  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x00011d00) */

void processEntry call_gmon_start(void)

{
  __gmon_start__();
  return;
}



/* ---------------------------------------------------------------- */
/* __do_global_dtors_aux @ 00011d10  (68 bytes) */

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
/* frame_dummy @ 00011d64  (56 bytes) */

/* WARNING: Removing unreachable block (ram,0x00011d90) */

void frame_dummy(void)

{
  if (__JCR_END__ == 0) {
    return;
  }
  _Jv_RegisterClasses(&__JCR_END__);
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetUsage @ 00011da8  (416 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cMemoryGetUsage(int *param_1,int *param_2,char param_3)

{
  int iVar1;
  statvfs local_58;
  uint local_10;
  undefined4 local_c;
  
  local_c = 0;
  local_10 = _DAT_0002c78c - _DAT_0002c7cc;
  if (((199 < local_10) || (_DAT_0002c7cc == 0)) || (param_3 != '\0')) {
    _DAT_0002c7cc = _DAT_0002c7cc + local_10;
    iVar1 = statvfs("/mnt/ramdisk",&local_58);
    if (iVar1 == 0) {
      _DAT_0002c7c8 =
           _DAT_0002c7c4 - (local_58.f_blocks - local_58.f_bavail) * (local_58.f_bsize >> 10);
      if (_DAT_0002c7c8 < 0) {
        _DAT_0002c7c8 = 0;
      }
    }
  }
  if (param_1 != (int *)0x0) {
    *param_1 = _DAT_0002c7c4;
  }
  if (param_2 != (int *)0x0) {
    *param_2 = _DAT_0002c7c8;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryRealloc @ 00011f54  (100 bytes) */

undefined4 cMemoryRealloc(void *param_1,int *param_2,size_t param_3)

{
  void *pvVar1;
  undefined4 local_c;
  
  local_c = 2;
  pvVar1 = realloc(param_1,param_3);
  *param_2 = (int)pvVar1;
  if (*param_2 != 0) {
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cMemoryFree @ 00011fb8  (56 bytes) */

undefined4 cMemoryFree(void *param_1)

{
  free(param_1);
  return 0;
}



/* ---------------------------------------------------------------- */
/* cMemoryAlloc @ 00011ff0  (692 bytes) */

undefined4
cMemoryAlloc(ushort param_1,undefined1 param_2,uint param_3,undefined4 *param_4,short *param_5)

{
  int iVar1;
  undefined4 local_18;
  short local_12;
  
  local_18 = 2;
  *param_5 = -1;
  if (((param_1 < 5) && (param_3 != 0)) && (param_3 < 0x3b9aca01)) {
    local_12 = 0;
    while ((local_12 < 500 &&
           (*(int *)(MemoryInstance + local_12 * 0xc + (uint)param_1 * 6000 + 0x1ac) != 0))) {
      local_12 = local_12 + 1;
    }
    if ((local_12 < 500) &&
       (iVar1 = cMemoryRealloc(0,local_12 * 0xc + (uint)param_1 * 6000 + 0x244e0,param_3),
       iVar1 == 0)) {
      *param_4 = *(undefined4 *)(MemoryInstance + local_12 * 0xc + (uint)param_1 * 6000 + 0x1ac);
      MemoryInstance[local_12 * 0xc + (uint)param_1 * 6000 + 0x1b4] = param_2;
      *(uint *)(MemoryInstance + local_12 * 0xc + (uint)param_1 * 6000 + 0x1b0) = param_3;
      *param_5 = local_12;
      local_18 = 0;
    }
  }
  return local_18;
}



/* ---------------------------------------------------------------- */
/* cMemoryReallocate @ 000122b4  (448 bytes) */

undefined4 cMemoryReallocate(ushort param_1,short param_2,uint param_3)

{
  int iVar1;
  undefined4 local_14;
  
  local_14 = 0;
  if (((param_1 < 5) && (-1 < param_2)) && (param_2 < 500)) {
    if (((param_3 != 0) && (param_3 < 0x3b9aca01)) &&
       (iVar1 = cMemoryRealloc(*(undefined4 *)
                                (MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1ac),
                               &local_14,param_3), iVar1 == 0)) {
      *(uint *)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1b0) = param_3;
    }
    *(undefined4 *)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1ac) = local_14;
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetPointer @ 00012484  (328 bytes) */

undefined4 cMemoryGetPointer(ushort param_1,short param_2,undefined4 *param_3)

{
  undefined4 local_c;
  
  local_c = 2;
  *param_3 = 0;
  if ((((param_1 < 5) && (-1 < param_2)) && (param_2 < 500)) &&
     (*(int *)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1ac) != 0)) {
    *param_3 = *(undefined4 *)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1ac);
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cMemoryArraryPointer @ 000125d8  (116 bytes) */

undefined4 cMemoryArraryPointer(undefined2 param_1,short param_2,int *param_3)

{
  int iVar1;
  int local_10;
  undefined4 local_c;
  
  local_c = 2;
  iVar1 = cMemoryGetPointer(param_1,(int)param_2,&local_10);
  if (iVar1 == 0) {
    *param_3 = local_10 + 0xc;
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cMemoryFreeHandle @ 0001264c  (752 bytes) */

undefined4 cMemoryFreeHandle(ushort param_1,short param_2)

{
  int *piVar1;
  undefined4 local_18;
  
  local_18 = 0x8000;
  if ((((param_1 < 5) && (-1 < param_2)) && (param_2 < 500)) &&
     (*(int *)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1ac) != 0)) {
    if (MemoryInstance[param_2 * 0xc + (uint)param_1 * 6000 + 0x1b4] == '\x01') {
      piVar1 = *(int **)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1ac);
      if ((char)piVar1[1] != '\0') {
        *(undefined1 *)(piVar1 + 1) = 0;
        close(*piVar1);
        sync();
        local_18 = 0x100;
      }
    }
    else {
      local_18 = 0x100;
    }
    cMemoryFree(*(undefined4 *)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1ac));
    *(undefined4 *)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1ac) = 0;
    *(undefined4 *)(MemoryInstance + param_2 * 0xc + (uint)param_1 * 6000 + 0x1b0) = 0;
  }
  return local_18;
}



/* ---------------------------------------------------------------- */
/* cMemoryFreePool @ 00012948  (228 bytes) */

void cMemoryFreePool(ushort param_1,int param_2)

{
  short local_12;
  
  local_12 = 0;
  while ((local_12 < 500 &&
         (*(int *)(MemoryInstance + local_12 * 0xc + (uint)param_1 * 6000 + 0x1ac) != param_2))) {
    local_12 = local_12 + 1;
  }
  if (local_12 < 500) {
    cMemoryFreeHandle(param_1,(int)local_12);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryFreeProgram @ 00012a38  (168 bytes) */

void cMemoryFreeProgram(ushort param_1)

{
  short local_a;
  
  for (local_a = 0; local_a < 500; local_a = local_a + 1) {
    cMemoryFreeHandle(param_1,(int)local_a);
  }
  MemoryInstance[(uint)param_1 * 0x54 + 8] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryFreeAll @ 00012aec  (68 bytes) */

void cMemoryFreeAll(void)

{
  ushort local_a;
  
  for (local_a = 0; local_a < 5; local_a = local_a + 1) {
    cMemoryFreeProgram(local_a);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryInit @ 00012b30  (600 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 cMemoryInit(void)

{
  ssize_t sVar1;
  char acStack_98 [120];
  undefined4 local_20;
  char local_19;
  ushort local_18;
  short local_16;
  int local_14;
  
  local_20 = 2;
  snprintf(acStack_98,0x78,"%s/%s%s","../sys/settings","lastrun",".rcf");
  local_14 = open(acStack_98,0);
  if (2 < local_14) {
    sVar1 = read(local_14,MemoryInstance + 0x76dc,0x528);
    if (sVar1 == 0x528) {
      close(local_14);
    }
    else {
      close(local_14);
      local_14 = -1;
    }
  }
  if (local_14 < 0) {
    for (local_19 = '\0'; local_19 < '\n'; local_19 = local_19 + '\x01') {
      MemoryInstance[local_19 * 0x78 + 0x76dc] = 0;
    }
  }
  for (local_18 = 0; local_18 < 5; local_18 = local_18 + 1) {
    for (local_16 = 0; local_16 < 500; local_16 = local_16 + 1) {
      *(undefined4 *)(MemoryInstance + local_16 * 0xc + (uint)local_18 * 6000 + 0x1ac) = 0;
    }
  }
  _DAT_0002c7c4 = 6000;
  _DAT_0002c7c8 = 6000;
  MemoryInstance._0_4_ = 0;
  MemoryInstance._4_4_ = 0;
  return 0;
}



/* ---------------------------------------------------------------- */
/* cMemoryOpen @ 00012db8  (92 bytes) */

undefined4 cMemoryOpen(undefined2 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined1 auStack_e [2];
  undefined4 local_c;
  
  local_c = 2;
  uVar1 = cMemoryAlloc(param_1,0,param_2,param_3,auStack_e);
  return uVar1;
}



/* ---------------------------------------------------------------- */
/* cMemoryClose @ 00012e14  (64 bytes) */

undefined4 cMemoryClose(undefined2 param_1)

{
  cMemoryFreeProgram(param_1);
  return 0;
}



/* ---------------------------------------------------------------- */
/* cMemoryExit @ 00012e54  (220 bytes) */

undefined4 cMemoryExit(void)

{
  char acStack_88 [120];
  undefined4 local_10;
  int local_c;
  
  local_10 = 2;
  snprintf(acStack_88,0x78,"%s/%s%s","../sys/settings","lastrun",".rcf");
  local_c = open(acStack_88,0x241,0x1b6);
  if (2 < local_c) {
    write(local_c,MemoryInstance + 0x76dc,0x528);
    close(local_c);
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cMemoryResize @ 00012f58  (212 bytes) */

int * cMemoryResize(undefined2 param_1,short param_2,int param_3)

{
  int iVar1;
  int *local_10;
  int local_c;
  
  local_10 = (int *)0x0;
  iVar1 = cMemoryGetPointer(param_1,(int)param_2,&local_10);
  if (iVar1 == 0) {
    local_c = (char)local_10[2] * param_3 + 0xc;
    local_10 = (int *)cMemoryReallocate(param_1,(int)param_2,local_c);
    if (local_10 != (int *)0x0) {
      *local_10 = param_3;
    }
  }
  if (local_10 != (int *)0x0) {
    local_10 = local_10 + 3;
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* FindName @ 0001302c  (584 bytes) */

void FindName(int param_1,int param_2,int param_3,int param_4)

{
  int local_10;
  int local_c;
  
  local_c = 0;
  for (local_10 = 0; *(char *)(param_1 + local_10) != '\0'; local_10 = local_10 + 1) {
  }
  for (; (0 < local_10 && (*(char *)(param_1 + local_10) != '/')); local_10 = local_10 + -1) {
  }
  if (*(char *)(param_1 + local_10) == '/') {
    if (param_2 != 0) {
      for (local_c = 0; local_c <= local_10; local_c = local_c + 1) {
        *(undefined1 *)(param_2 + local_c) = *(undefined1 *)(param_1 + local_c);
      }
    }
    local_10 = local_10 + 1;
  }
  if (param_2 != 0) {
    *(undefined1 *)(param_2 + local_c) = 0;
  }
  local_c = 0;
  for (; (*(char *)(param_1 + local_10) != '\0' && (*(char *)(param_1 + local_10) != '.'));
      local_10 = local_10 + 1) {
    if (param_3 != 0) {
      *(undefined1 *)(param_3 + local_c) = *(undefined1 *)(param_1 + local_10);
      local_c = local_c + 1;
    }
  }
  if (param_3 != 0) {
    *(undefined1 *)(param_3 + local_c) = 0;
  }
  if (param_4 != 0) {
    local_c = 0;
    for (; *(char *)(param_1 + local_10) != '\0'; local_10 = local_10 + 1) {
      *(undefined1 *)(param_4 + local_c) = *(undefined1 *)(param_1 + local_10);
      local_c = local_c + 1;
    }
    *(undefined1 *)(param_4 + local_c) = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryCheckFilename @ 00013274  (324 bytes) */

int cMemoryCheckFilename(char *param_1,char *param_2,char *param_3,char *param_4)

{
  char cVar1;
  size_t sVar2;
  char acStack_174 [120];
  char acStack_fc [120];
  char acStack_84 [120];
  int local_c;
  
  local_c = 2;
  sVar2 = strlen(param_1);
  if (sVar2 < 0x78) {
    FindName(param_1,acStack_84,acStack_fc,acStack_174);
    sVar2 = strlen(acStack_84);
    if (sVar2 < 0x54) {
      if (param_2 != (char *)0x0) {
        strcpy(param_2,acStack_84);
      }
      sVar2 = strlen(acStack_fc);
      if (sVar2 < 0x20) {
        if (param_3 != (char *)0x0) {
          strcpy(param_3,acStack_fc);
        }
        sVar2 = strlen(acStack_174);
        if (sVar2 < 5) {
          if (param_4 != (char *)0x0) {
            strcpy(param_4,acStack_174);
          }
          local_c = ValidateString(param_1,2);
        }
      }
    }
  }
  if (local_c != 0) {
    cVar1 = LogErrorNumberExists(0x1f);
    if (cVar1 == '\0') {
      LogErrorNumber(0x1f);
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* ConstructFilename @ 000133b8  (316 bytes) */

int ConstructFilename(ushort param_1,undefined4 param_2,char *param_3,undefined4 param_4)

{
  char local_85 [5];
  char acStack_80 [32];
  char local_60 [84];
  int local_c;
  
  local_c = 2;
  local_c = cMemoryCheckFilename(param_2,local_60,acStack_80,local_85);
  if (local_c == 0) {
    if (local_60[0] == '\0') {
      snprintf(local_60,0x54,"%s",(uint)param_1 * 0x54 + 0x2433c);
    }
    if (local_85[0] == '\0') {
      snprintf(local_85,5,"%s",param_4);
    }
    snprintf(param_3,0x78,"%s%s%s",local_60,acStack_80,local_85);
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* FindDot @ 00013504  (124 bytes) */

int FindDot(int param_1)

{
  int local_10;
  int local_c;
  
  local_10 = -1;
  for (local_c = 0; *(char *)(param_1 + local_c) != '\0'; local_c = local_c + 1) {
    if (*(char *)(param_1 + local_c) == '.') {
      local_10 = local_c;
    }
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cMemoryDeleteCacheFile @ 00013580  (360 bytes) */

void cMemoryDeleteCacheFile(char *param_1)

{
  bool bVar1;
  int iVar2;
  char local_a;
  
  local_a = '\0';
  bVar1 = false;
  while ((local_a < '\n' && (!bVar1))) {
    iVar2 = strcmp(MemoryInstance + local_a * 0x78 + 0x76dc,param_1);
    if (iVar2 == 0) {
      bVar1 = true;
    }
    else {
      local_a = local_a + '\x01';
    }
  }
  for (; local_a < '\t'; local_a = local_a + '\x01') {
    strcpy(MemoryInstance + local_a * 0x78 + 0x76dc,MemoryInstance + (local_a + 1) * 0x78 + 0x76dc);
  }
  MemoryInstance[local_a * 0x78 + 0x76dc] = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cMemorySort @ 000136f8  (284 bytes) */

int cMemorySort(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  char *__s1;
  char *__s2;
  int local_1c;
  
  __s1 = (char *)(*param_1 + 0xb);
  __s2 = (char *)(*param_2 + 0xb);
  iVar1 = FindDot(__s1);
  iVar2 = FindDot(__s2);
  if ((iVar1 < 0) || (iVar2 < 0)) {
    if ((iVar1 < 0) && (iVar2 < 0)) {
      local_1c = strcmp(__s1,__s2);
    }
    else if (iVar1 < 0) {
      local_1c = 1;
    }
    else {
      local_1c = -1;
    }
  }
  else {
    local_1c = strcmp(__s1 + iVar1,__s2 + iVar2);
    if (local_1c == 0) {
      local_1c = strcmp(__s1,__s2);
    }
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cMemoryFindSubFolders @ 00013814  (336 bytes) */

int cMemoryFindSubFolders(char *param_1)

{
  int iVar1;
  bool bVar2;
  dirent **local_14;
  int local_10;
  char local_9;
  
  local_9 = '\0';
  local_10 = scandir(param_1,&local_14,(__selector *)0x0,cMemorySort);
  if (-1 < local_10) {
    while( true ) {
      bVar2 = local_10 == 0;
      iVar1 = local_10 + -1;
      local_10 = local_10 + -1;
      if (bVar2) break;
      if ((local_14[local_10]->d_name[0] != '.') &&
         (((local_14[local_10]->d_name[0] != 'C' || (local_14[local_10]->d_name[1] != 'V')) ||
          (local_14[local_10]->d_name[2] != 'S')))) {
        local_9 = local_9 + '\x01';
      }
      free(local_14[local_10]);
    }
    local_10 = iVar1;
    free(local_14);
  }
  return (int)local_9;
}



/* ---------------------------------------------------------------- */
/* cMemoryFindType @ 0001396c  (380 bytes) */

undefined1 cMemoryFindType(char *param_1)

{
  int iVar1;
  undefined1 local_9;
  
  local_9 = 0;
  if (*param_1 == '\0') {
    local_9 = 1;
  }
  else {
    iVar1 = strcmp(param_1,".rsf");
    if (iVar1 == 0) {
      local_9 = 2;
    }
    else {
      iVar1 = strcmp(param_1,".rgf");
      if (iVar1 == 0) {
        local_9 = 4;
      }
      else {
        iVar1 = strcmp(param_1,".rbf");
        if (iVar1 == 0) {
          local_9 = 3;
        }
        else {
          iVar1 = strcmp(param_1,".rdf");
          if (iVar1 == 0) {
            local_9 = 5;
          }
          else {
            iVar1 = strcmp(param_1,".rpf");
            if (iVar1 == 0) {
              local_9 = 6;
            }
            else {
              iVar1 = strcmp(param_1,".rtf");
              if (iVar1 == 0) {
                local_9 = 7;
              }
            }
          }
        }
      }
    }
  }
  return local_9;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetSubFolderName @ 00013b04  (792 bytes) */

int cMemoryGetSubFolderName(char param_1,char param_2,char *param_3,char *param_4)

{
  dirent **local_1c;
  char local_15;
  int local_14;
  int local_10;
  char local_a;
  char local_9;
  
  local_15 = '\0';
  local_9 = '\0';
  *param_4 = '\0';
  local_14 = scandir(param_3,&local_1c,(__selector *)0x0,cMemorySort);
  local_10 = 0;
  if (-1 < local_14) {
    for (; local_10 < local_14; local_10 = local_10 + 1) {
      if (((local_1c[local_10]->d_name[0] != '.') &&
          (((local_1c[local_10]->d_name[0] != 'C' || (local_1c[local_10]->d_name[1] != 'V')) ||
           (local_1c[local_10]->d_name[2] != 'S')))) &&
         (local_9 = local_9 + '\x01', param_1 == local_9)) {
        for (local_a = '\0';
            (local_1c[local_10]->d_name[local_a] != '\0' &&
            (local_1c[local_10]->d_name[local_a] != '.')); local_a = local_a + '\x01') {
        }
        if (local_1c[local_10]->d_name[local_a] == '.') {
          local_15 = cMemoryFindType(local_1c[local_10]->d_name + local_a);
          local_1c[local_10]->d_name[local_a] = '\0';
          snprintf(param_4,(int)param_2,"%s",local_1c[local_10]->d_name);
        }
        else {
          snprintf(param_4,(int)param_2,"%s",local_1c[local_10]->d_name);
          local_15 = '\x01';
        }
      }
      free(local_1c[local_10]);
    }
    free(local_1c);
  }
  return (int)local_15;
}



/* ---------------------------------------------------------------- */
/* cMemoryDeleteSubFolders @ 00013e28  (272 bytes) */

void cMemoryDeleteSubFolders(char *param_1)

{
  int iVar1;
  char acStack_114 [256];
  dirent *local_14;
  DIR *local_10;
  char local_9;
  
  local_9 = '\x01';
  iVar1 = strcmp(param_1,"../prjs/BrkProg_SAVE/Demo.rpf");
  if (iVar1 == 0) {
    local_9 = '\0';
  }
  if (local_9 != '\0') {
    local_10 = opendir(param_1);
    if (local_10 == (DIR *)0x0) {
      cMemoryDeleteCacheFile(param_1);
      remove(param_1);
    }
    else {
      while (local_14 = readdir(local_10), local_14 != (dirent *)0x0) {
        sprintf(acStack_114,"%s/%s",param_1,local_14->d_name);
        remove(acStack_114);
        cMemoryDeleteCacheFile(acStack_114);
      }
      closedir(local_10);
      remove(param_1);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryFindSize @ 00013f44  (372 bytes) */

int cMemoryFindSize(char *param_1,int *param_2)

{
  int iVar1;
  bool bVar2;
  stat sStack_70;
  dirent **local_14;
  int local_10;
  int local_c;
  
  local_c = 0;
  *param_2 = 0;
  iVar1 = stat(param_1,&sStack_70);
  if (iVar1 == 0) {
    local_c = local_c + sStack_70.st_size;
    local_10 = scandir(param_1,&local_14,(__selector *)0x0,cMemorySort);
    if (-1 < local_10) {
      *param_2 = local_10;
      while( true ) {
        bVar2 = local_10 == 0;
        iVar1 = local_10 + -1;
        local_10 = local_10 + -1;
        if (bVar2) break;
        stat(local_14[local_10]->d_name,&sStack_70);
        local_c = local_c + sStack_70.st_size;
        free(local_14[local_10]);
      }
      local_10 = iVar1;
      free(local_14);
    }
  }
  iVar1 = local_c + 0x3ff;
  if (local_c + 0x3ff < 0) {
    iVar1 = local_c + 0x7fe;
  }
  return iVar1 >> 10;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetCacheName @ 000140c0  (640 bytes) */

undefined4
cMemoryGetCacheName(char param_1,char param_2,char *param_3,char *param_4,undefined1 *param_5)

{
  undefined1 uVar1;
  int iVar2;
  size_t sVar3;
  char acStack_105 [120];
  undefined1 auStack_8d [3];
  char acStack_8a [34];
  undefined1 auStack_68 [84];
  undefined4 local_14;
  
  local_14 = 2;
  *param_3 = '\0';
  *param_4 = '\0';
  *param_5 = 0;
  if ((('\0' < param_1) && (param_1 < '\v')) && (param_1 * 0x78 != -0x2b998)) {
    snprintf(acStack_105,0x78,"%s",param_1 * 0x78 + 0x2b998);
    iVar2 = cMemoryCheckFilename(acStack_105,auStack_68,acStack_8a + 2,auStack_8d);
    if ((iVar2 == 0) && (snprintf(param_3,(int)param_2,"%s",acStack_105), '\x01' < param_2)) {
      sVar3 = strlen(acStack_8a + 2);
      if ((uint)(int)param_2 <= sVar3) {
        acStack_8a[param_2 + 1] = '\0';
        acStack_8a[param_2] = '\x7f';
      }
      snprintf(param_4,(int)param_2,"%s",acStack_8a + 2);
      uVar1 = cMemoryFindType(auStack_8d);
      *param_5 = uVar1;
      local_14 = 0;
    }
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetCacheFiles @ 00014350  (172 bytes) */

int cMemoryGetCacheFiles(void)

{
  char local_a;
  char local_9;
  
  local_a = '\0';
  for (local_9 = '\0'; local_9 < '\n'; local_9 = local_9 + '\x01') {
    if (MemoryInstance[local_9 * 0x78 + 0x76dc] != '\0') {
      local_a = local_a + '\x01';
    }
  }
  return (int)local_a;
}



/* ---------------------------------------------------------------- */
/* cMemoryFindFiles @ 00014408  (328 bytes) */

int cMemoryFindFiles(char *param_1)

{
  int iVar1;
  bool bVar2;
  dirent **local_14;
  int local_10;
  char local_9;
  
  local_9 = '\0';
  local_10 = scandir(param_1,&local_14,(__selector *)0x0,alphasort);
  if (-1 < local_10) {
    while( true ) {
      bVar2 = local_10 == 0;
      iVar1 = local_10 + -1;
      local_10 = local_10 + -1;
      if (bVar2) break;
      if ((local_14[local_10]->d_name[0] != '.') &&
         (((local_14[local_10]->d_name[0] != 'C' || (local_14[local_10]->d_name[1] != 'V')) ||
          (local_14[local_10]->d_name[2] != 'S')))) {
        local_9 = local_9 + '\x01';
      }
      free(local_14[local_10]);
    }
    local_10 = iVar1;
    free(local_14);
  }
  return (int)local_9;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetResourcePath @ 00014558  (120 bytes) */

void cMemoryGetResourcePath(ushort param_1,char *param_2,char param_3)

{
  snprintf(param_2,(int)param_3,"%s",(uint)param_1 * 0x54 + 0x2433c);
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetIcon @ 000145dc  (400 bytes) */

undefined4 cMemoryGetIcon(char *param_1,char param_2,undefined4 *param_3)

{
  size_t sVar1;
  int iVar2;
  size_t sVar3;
  char acStack_d1 [119];
  char local_5a [52];
  undefined1 auStack_26 [2];
  void *local_24;
  undefined4 local_20;
  size_t local_1c;
  undefined2 local_16;
  FILE *local_14;
  
  local_20 = 2;
  local_16 = CurrentProgramId();
  cMemoryGetSubFolderName((int)param_2,0x34,param_1,local_5a);
  if (local_5a[0] != '\0') {
    snprintf(acStack_d1,0x77,"%s%s/icon%s",param_1,local_5a,".rgf");
    local_14 = fopen(acStack_d1,"rb");
    if (local_14 != (FILE *)0x0) {
      fseek(local_14,0,2);
      local_1c = ftell(local_14);
      rewind(local_14);
      iVar2 = cMemoryAlloc(local_16,0,local_1c,&local_24,auStack_26);
      sVar1 = local_1c;
      if ((iVar2 == 0) && (sVar3 = fread(local_24,1,local_1c,local_14), sVar1 == sVar3)) {
        *param_3 = local_24;
        local_20 = 0;
      }
      fclose(local_14);
    }
  }
  return local_20;
}



/* ---------------------------------------------------------------- */
/* cMemoryFilename @ 0001477c  (268 bytes) */

void cMemoryFilename(ushort param_1,char *param_2,char *param_3,char param_4,char *param_5)

{
  if ((((*param_2 == '.') || (*param_2 == '/')) || (*param_2 == '~')) || (*param_2 == '\"')) {
    snprintf(param_5,(int)param_4,"%s%s",param_2,param_3);
  }
  else {
    snprintf(param_5,(int)param_4,"%s%s%s",MemoryInstance + (uint)param_1 * 0x54 + 8,param_2,param_3
            );
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetFileHandle @ 00014898  (464 bytes) */

undefined4 cMemoryGetFileHandle(ushort param_1,char *param_2,short *param_3,undefined1 *param_4)

{
  int iVar1;
  int local_1c [2];
  short local_12;
  
  local_1c[1] = 0x8000;
  *param_3 = -1;
  *param_4 = 0;
  local_12 = 0;
  while ((local_12 < 500 && (*param_3 == -1))) {
    if ((MemoryInstance[local_12 * 0xc + (uint)param_1 * 6000 + 0x1b4] == '\x01') &&
       (((iVar1 = cMemoryGetPointer(param_1,(int)local_12,local_1c), iVar1 == 0 &&
         (*(char *)(local_1c[0] + 4) != '\0')) &&
        (iVar1 = strcmp(param_2,(char *)(local_1c[0] + 5)), iVar1 == 0)))) {
      *param_3 = local_12;
      if (((*(char *)(local_1c[0] + 4) == '\x01') || (*(char *)(local_1c[0] + 4) == '\x02')) ||
         (*(char *)(local_1c[0] + 4) == '\x04')) {
        *param_4 = 1;
      }
      local_1c[1] = 0x100;
    }
    local_12 = local_12 + 1;
  }
  return 0x100;
}



/* ---------------------------------------------------------------- */
/* cMemoryCheckOpenWrite @ 00014a74  (136 bytes) */

undefined4 cMemoryCheckOpenWrite(undefined4 param_1)

{
  int iVar1;
  undefined1 auStack_87 [120];
  char local_f;
  undefined1 auStack_e [2];
  undefined4 local_c;
  
  local_c = 2;
  iVar1 = ConstructFilename(1,param_1,auStack_87,&DAT_0001b3e8);
  if ((iVar1 == 0) && (cMemoryGetFileHandle(1,auStack_87,auStack_e,&local_f), local_f != '\0')) {
    local_c = 0;
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cMemoryOpenFile @ 00014b04  (484 bytes) */

int cMemoryOpenFile(undefined2 param_1,undefined1 param_2,char *param_3,undefined2 *param_4,
                   __off_t *param_5)

{
  int iVar1;
  stat sStack_70;
  int *local_14;
  int local_10;
  int local_c;
  
  local_10 = 0x8000;
  local_c = -1;
  *param_4 = 0;
  *param_5 = 0;
  switch(param_2) {
  case 1:
    local_c = open(param_3,0x241,0x1b6);
    chmod(param_3,0x1b6);
    break;
  case 2:
    local_c = open(param_3,0x441,0x1b6);
    chmod(param_3,0x1b6);
    break;
  case 3:
    local_c = open(param_3,0);
    local_10 = 0x100;
    break;
  case 4:
    local_c = open(param_3,0x441,0x1b6);
    chmod(param_3,0x1b6);
  }
  if (2 < local_c) {
    iVar1 = cMemoryAlloc(param_1,1,0x80,&local_14,param_4);
    if (iVar1 == 0) {
      *local_14 = local_c;
      *(undefined1 *)(local_14 + 1) = param_2;
      snprintf((char *)((int)local_14 + 5),0x77,"%s",param_3);
      stat(param_3,&sStack_70);
      *param_5 = sStack_70.st_size;
      local_10 = 0x100;
    }
    else {
      close(local_c);
    }
  }
  if (local_10 == 0x8000) {
    LogErrorNumber(0x1a);
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cMemoryWriteFile @ 00014cfc  (484 bytes) */

int cMemoryWriteFile(undefined2 param_1,short param_2,size_t param_3,char param_4,void *param_5)

{
  int iVar1;
  size_t sVar2;
  size_t sVar3;
  int local_14;
  int *local_10;
  int local_c;
  
  local_c = 0x8000;
  iVar1 = cMemoryGetPointer(param_1,(int)param_2,&local_10);
  if ((iVar1 == 0) &&
     ((((char)local_10[1] == '\x01' || ((char)local_10[1] == '\x02')) ||
      ((char)local_10[1] == '\x04')))) {
    cMemoryGetUsage(0,&local_14,1);
    iVar1 = param_3 + 0x3ff;
    if ((int)(param_3 + 0x3ff) < 0) {
      iVar1 = param_3 + 0x7fe;
    }
    if (((iVar1 >> 10 <= local_14) && (sVar2 = write(*local_10,param_5,param_3), sVar2 == param_3))
       && (param_4 < '\b')) {
      if (param_4 == '\0') {
        local_c = 0x100;
      }
      else {
        sVar2 = strlen(&Delimiter + param_4 * 3);
        sVar3 = write(*local_10,&Delimiter + param_4 * 3,sVar2);
        if (sVar3 == sVar2) {
          local_c = 0x100;
        }
      }
    }
  }
  if (local_c == 0x8000) {
    LogErrorNumber(0x1c);
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cMemoryReadFile @ 00014ee8  (660 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cMemoryReadFile(undefined2 param_1,short param_2,int param_3,char param_4,char *param_5)

{
  int iVar1;
  ssize_t sVar2;
  int local_20;
  char local_15;
  int *local_14;
  int local_10;
  char local_a;
  char local_9;
  
  local_10 = 0x8000;
  iVar1 = cMemoryGetPointer(param_1,(int)param_2,&local_14);
  if (((iVar1 == 0) && (3 < *local_14)) && ((char)local_14[1] == '\x03')) {
    if ((-1 < _DAT_0002c79c) && (0 < param_3)) {
      param_5 = (char *)VmMemoryResize((int)_DAT_0002c79c,param_3);
    }
    local_a = '\x01';
    local_9 = '\0';
    local_20 = param_3;
    while ((local_a == '\x01' && (0 < local_20))) {
      sVar2 = read(*local_14,&local_15,1);
      local_a = (char)sVar2;
      if ((param_4 < '\b') && (param_4 != '\0')) {
        if (param_4 == '\a') {
          if (((int)local_15 == (uint)bRam00024286) && ((int)local_9 == (uint)bRam00024285)) {
            local_a = '\0';
          }
          local_9 = local_15;
        }
        else if ((int)local_15 == (uint)(byte)(&Delimiter)[param_4 * 3]) {
          local_a = '\0';
        }
      }
      if (local_a != '\0') {
        *param_5 = local_15;
        param_5 = param_5 + 1;
        local_20 = local_20 + -1;
      }
    }
    if (local_20 != 0) {
      *param_5 = '\0';
    }
    local_10 = 0x100;
  }
  if (local_10 == 0x8000) {
    LogErrorNumber(0x1b);
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cMemoryCloseFile @ 0001518c  (100 bytes) */

int cMemoryCloseFile(undefined2 param_1,short param_2)

{
  int iVar1;
  
  iVar1 = cMemoryFreeHandle(param_1,(int)param_2);
  if (iVar1 == 0x8000) {
    LogErrorNumber(0x1d);
  }
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* cMemoryFindLogName @ 000151f0  (480 bytes) */

void cMemoryFindLogName(ushort param_1,char *param_2)

{
  short local_16;
  
  *param_2 = '\0';
  if (param_1 < 5) {
    for (local_16 = 0; local_16 < 500; local_16 = local_16 + 1) {
      if (((*(int *)(MemoryInstance + local_16 * 0xc + (uint)param_1 * 6000 + 0x1ac) != 0) &&
          (MemoryInstance[local_16 * 0xc + (uint)param_1 * 6000 + 0x1b4] == '\x01')) &&
         (*(char *)(*(int *)(MemoryInstance + local_16 * 0xc + (uint)param_1 * 6000 + 0x1ac) + 4) ==
          '\x04')) {
        snprintf(param_2,0x77,"%s",
                 *(int *)(MemoryInstance + local_16 * 0xc + (uint)param_1 * 6000 + 0x1ac) + 5);
        local_16 = 500;
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetImage @ 000153e0  (184 bytes) */

undefined4 cMemoryGetImage(undefined4 param_1,short param_2,void *param_3)

{
  int iVar1;
  char acStack_93 [119];
  undefined4 local_1c;
  undefined2 local_16;
  int local_14;
  
  local_1c = 2;
  local_16 = CurrentProgramId();
  iVar1 = ConstructFilename(local_16,param_1,acStack_93,&DAT_0001b380);
  if (iVar1 == 0) {
    local_14 = open(acStack_93,0);
    if (2 < local_14) {
      read(local_14,param_3,(int)param_2);
      close(local_14);
      local_1c = 0;
    }
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetMediaName @ 000154a0  (316 bytes) */

undefined4 cMemoryGetMediaName(char *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 local_14;
  
  local_14 = 2;
  uVar1 = setmntent("/proc/mounts",&DAT_0001b3fc);
  while( true ) {
    iVar3 = getmntent(uVar1);
    if (iVar3 == 0) break;
    if ((*param_1 == 'm') && (iVar2 = strcmp(*(char **)(iVar3 + 4),"/media/card"), iVar2 == 0)) {
      local_14 = 0;
    }
    if ((*param_1 == 's') && (iVar3 = strcmp(*(char **)(iVar3 + 4),"/media/usb"), iVar3 == 0)) {
      local_14 = 0;
    }
  }
  endmntent(uVar1);
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cMemorySortEntry @ 000155f8  (1264 bytes) */

void cMemorySortEntry(int param_1,char param_2,char *param_3)

{
  char cVar1;
  int iVar2;
  char acStack_43 [52];
  char local_f;
  char local_e;
  char local_d;
  char local_c;
  char local_b;
  undefined1 local_a;
  char local_9;
  
  local_f = *(char *)(param_1 + 7);
  local_9 = *(char *)((int)&NoOfFavourites + (int)local_f);
  local_b = local_9;
  if ((param_2 == '\x04') || (param_2 == '\n')) {
    if (local_f == '\x01') {
      local_b = '\0';
      for (local_c = '\x01'; local_c < *(char *)((int)&NoOfFavourites + (int)local_f);
          local_c = local_c + '\x01') {
        iVar2 = strcmp(param_3,*(char **)(&pFavourites + (local_f * 8 + (int)local_c) * 4));
        if (iVar2 == 0) {
          local_b = local_c;
        }
      }
    }
    else {
      for (local_c = '\0'; local_c < *(char *)((int)&NoOfFavourites + (int)local_f);
          local_c = local_c + '\x01') {
        iVar2 = strcmp(param_3,*(char **)(&pFavourites + (local_f * 8 + (int)local_c) * 4));
        if (iVar2 == 0) {
          local_b = local_c;
        }
      }
    }
  }
  else {
    for (local_c = '\0'; (param_3[local_c] != '\0' && (param_3[local_c] != '.'));
        local_c = local_c + '\x01') {
    }
    cVar1 = cMemoryFindType(param_3 + local_c);
    local_b = FavouriteExts[cVar1];
    if (local_b == '\0') {
      local_b = '!';
    }
    local_9 = '!';
  }
  snprintf((char *)(param_1 + 0x7f + *(short *)(param_1 + 4) * 0x34),0x34,"%s",param_3);
  *(char *)(param_1 + *(short *)(param_1 + 4) + 0x1a4b) = local_b;
  *(short *)(param_1 + 4) = *(short *)(param_1 + 4) + 1;
  if (local_b < local_9) {
    for (local_e = '\0'; (int)local_e < *(short *)(param_1 + 4) + -1; local_e = local_e + '\x01') {
      for (local_d = '\0'; (int)local_d < *(short *)(param_1 + 4) + -1; local_d = local_d + '\x01')
      {
        if (*(char *)(param_1 + local_d + 0x1a4c) < *(char *)(param_1 + local_d + 0x1a4b)) {
          local_a = *(undefined1 *)(param_1 + local_d + 0x1a4b);
          strcpy(acStack_43,(char *)(param_1 + 0x7f + local_d * 0x34));
          *(undefined1 *)(param_1 + local_d + 0x1a4b) = *(undefined1 *)(param_1 + local_d + 0x1a4c);
          strcpy((char *)(param_1 + 0x7f + local_d * 0x34),
                 (char *)(param_1 + 0x7f + (local_d + 1) * 0x34));
          *(undefined1 *)(param_1 + local_d + 0x1a4c) = local_a;
          strcpy((char *)(param_1 + 0x7f + (local_d + 1) * 0x34),acStack_43);
        }
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemorySortList @ 00015b00  (80 bytes) */

void cMemorySortList(int param_1)

{
  short local_a;
  
  for (local_a = 0; local_a < *(short *)(param_1 + 4); local_a = local_a + 1) {
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryOpenFolder @ 00015b50  (440 bytes) */

int cMemoryOpenFolder(undefined2 param_1,undefined1 param_2,char *param_3,undefined4 param_4)

{
  int *piVar1;
  DIR *pDVar2;
  int iVar3;
  int *local_18;
  int local_14;
  
  local_14 = cMemoryAlloc(param_1,0,0x1acc,&local_18,param_4);
  if (local_14 == 0) {
    *local_18 = 0;
    *(undefined2 *)(local_18 + 1) = 0;
    *(undefined1 *)((int)local_18 + 6) = param_2;
    snprintf((char *)(local_18 + 2),0x77,"%s",param_3);
    piVar1 = local_18;
    pDVar2 = opendir((char *)(local_18 + 2));
    *piVar1 = (int)pDVar2;
    if (*local_18 == 0) {
      local_14 = 2;
    }
    else {
      iVar3 = strcmp(param_3,"../prjs");
      if (iVar3 == 0) {
        *(undefined1 *)((int)local_18 + 7) = 1;
      }
      else {
        iVar3 = strcmp(param_3,"../apps");
        if (iVar3 == 0) {
          *(undefined1 *)((int)local_18 + 7) = 2;
        }
        else {
          iVar3 = strcmp(param_3,"../tools");
          if (iVar3 == 0) {
            *(undefined1 *)((int)local_18 + 7) = 3;
          }
          else {
            *(undefined1 *)((int)local_18 + 7) = 0;
          }
        }
      }
    }
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetFolderItems @ 00015d20  (528 bytes) */

int cMemoryGetFolderItems(undefined2 param_1,short param_2,undefined2 *param_3)

{
  char cVar1;
  int iVar2;
  undefined1 auStack_19 [5];
  int *local_14;
  int local_10;
  dirent *local_c;
  
  local_10 = cMemoryGetPointer(param_1,(int)param_2,&local_14);
  *param_3 = 0;
  if (local_10 == 0) {
    if (*local_14 != 0) {
      local_c = readdir((DIR *)*local_14);
      if (local_c == (dirent *)0x0) {
        cMemorySortList(local_14);
        closedir((DIR *)*local_14);
        *local_14 = 0;
      }
      else {
        if ((((short)local_14[1] < 0x7f) && (local_c->d_name[0] != '.')) &&
           (iVar2 = strcmp(local_c->d_name,"CVS"), iVar2 != 0)) {
          if (*(char *)((int)local_14 + 6) == '\x01') {
            if ((local_c->d_type == '\x04') || (local_c->d_type == '\n')) {
              cMemorySortEntry(local_14,local_c->d_type,local_c->d_name);
            }
          }
          else if (local_c->d_type == '\b') {
            FindName(local_c->d_name,0,0,auStack_19);
            cVar1 = cMemoryFindType(auStack_19);
            if (cVar1 != '\0') {
              cMemorySortEntry(local_14,local_c->d_type,local_c->d_name);
            }
          }
        }
        local_10 = 1;
      }
    }
    *param_3 = (short)local_14[1];
  }
  return local_10;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetItemName @ 00015f38  (528 bytes) */

int cMemoryGetItemName(undefined2 param_1,short param_2,short param_3,char param_4,char *param_5,
                      undefined1 *param_6,undefined1 *param_7)

{
  undefined1 uVar1;
  int iVar2;
  size_t sVar3;
  undefined1 auStack_35 [3];
  char acStack_32 [34];
  int local_10;
  int local_c;
  
  local_c = 2;
  local_c = cMemoryGetPointer(param_1,(int)param_2,&local_10);
  *param_6 = 0;
  *param_7 = 0x7f;
  *param_5 = '\0';
  if (local_c == 0) {
    if ((param_3 < 1) || (*(short *)(local_10 + 4) < param_3)) {
      local_c = 2;
    }
    else if (param_4 < '\x02') {
      local_c = 2;
    }
    else {
      iVar2 = cMemoryCheckFilename(local_10 + param_3 * 0x34 + 0x4b,0,acStack_32 + 2,auStack_35);
      if (iVar2 == 0) {
        uVar1 = cMemoryFindType(auStack_35);
        *param_6 = uVar1;
        sVar3 = strlen(acStack_32 + 2);
        if ((uint)(int)param_4 <= sVar3) {
          acStack_32[param_4 + 1] = '\0';
          acStack_32[param_4] = '\x7f';
        }
        snprintf(param_5,(int)param_4,"%s",acStack_32 + 2);
        *param_7 = *(undefined1 *)(local_10 + param_3 + 0x1a4a);
      }
      else {
        local_c = 2;
      }
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetItemIcon @ 00016154  (484 bytes) */

int cMemoryGetItemIcon(undefined2 param_1,short param_2,short param_3,undefined4 param_4,
                      undefined4 *param_5)

{
  int iVar1;
  size_t sVar2;
  stat sStack_f8;
  void *local_9c;
  char acStack_97 [119];
  int local_20;
  int local_1c;
  size_t local_18;
  int local_14;
  
  local_1c = 2;
  local_1c = cMemoryGetPointer(param_1,(int)param_2,&local_20);
  if (((local_1c == 0) && (local_1c = 2, 0 < param_3)) && (param_3 <= *(short *)(local_20 + 4))) {
    snprintf(acStack_97,0x77,"%s/%s/%s%s",(char *)(local_20 + 8),
             (char *)(local_20 + param_3 * 0x34 + 0x4b),"icon",".rgf");
    local_14 = open(acStack_97,0);
    if (2 < local_14) {
      stat(acStack_97,&sStack_f8);
      local_18 = sStack_f8.st_size;
      iVar1 = cMemoryAlloc(param_1,0,sStack_f8.st_size,&local_9c,param_4);
      if ((iVar1 == 0) && (sVar2 = read(local_14,local_9c,local_18), sVar2 == local_18)) {
        *param_5 = local_9c;
        local_1c = 0;
      }
      close(local_14);
    }
  }
  return local_1c;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetItemText @ 00016348  (632 bytes) */

int cMemoryGetItemText(undefined2 param_1,short param_2,short param_3,char param_4,char *param_5)

{
  char local_9f;
  char local_90;
  char acStack_8f [119];
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  
  local_14 = 2;
  for (local_90 = '\0'; local_90 < param_4; local_90 = local_90 + '\x01') {
    param_5[local_90] = '\0';
  }
  local_14 = cMemoryGetPointer(param_1,(int)param_2,&local_18);
  if (local_14 == 0) {
    if (((param_3 < 1) || (*(short *)(local_18 + 4) < param_3)) || (param_4 == '\0')) {
      local_14 = 2;
    }
    else {
      snprintf(acStack_8f,0x77,"%s/%s%s","../sys/settings",
               (char *)(local_18 + param_3 * 0x34 + 0x4b),".rtf");
      local_10 = open(acStack_8f,0);
      if (2 < local_10) {
        local_14 = 0;
        local_c = 1;
        local_9f = param_4;
        while ((local_c == 1 && ('\x01' < local_9f))) {
          local_c = read(local_10,&local_90,1);
          if ((local_90 == '\t') || ((local_90 == '\r' || (local_90 == '\n')))) {
            local_c = 0;
          }
          if (local_c != 0) {
            *param_5 = local_90;
            param_5 = param_5 + 1;
            *param_5 = '\0';
            local_9f = local_9f + -1;
          }
        }
        close(local_10);
      }
    }
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cMemorySetItemText @ 000165d0  (424 bytes) */

int cMemorySetItemText(undefined2 param_1,short param_2,short param_3,char *param_4)

{
  size_t sVar1;
  char acStack_8f [119];
  int local_18;
  int local_14;
  FILE *local_10;
  char local_9;
  
  local_14 = 2;
  sVar1 = strlen(param_4);
  local_9 = (char)sVar1;
  local_14 = cMemoryGetPointer(param_1,(int)param_2,&local_18);
  if (local_14 == 0) {
    if (((param_3 < 1) || (*(short *)(local_18 + 4) < param_3)) || (local_9 == '\0')) {
      local_14 = 2;
    }
    else {
      snprintf(acStack_8f,0x77,"%s/%s/%s%s",(char *)(local_18 + 8),
               (char *)(local_18 + param_3 * 0x34 + 0x4b),"text",".rtf");
      local_10 = fopen(acStack_8f,"wb");
      if (local_10 != (FILE *)0x0) {
        fwrite(param_4,1,(int)local_9,local_10);
        local_14 = 0;
        fclose(local_10);
      }
    }
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cMemoryGetItem @ 0001678c  (392 bytes) */

int cMemoryGetItem(undefined2 param_1,short param_2,short param_3,char param_4,char *param_5,
                  undefined1 *param_6)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 auStack_89 [5];
  char acStack_84 [32];
  char acStack_64 [84];
  int local_10;
  int local_c;
  
  local_c = 2;
  local_c = cMemoryGetPointer(param_1,(int)param_2,&local_10);
  *param_6 = 0;
  *param_5 = '\0';
  if (local_c == 0) {
    if ((param_3 < 1) || (*(short *)(local_10 + 4) < param_3)) {
      local_c = 2;
    }
    else {
      iVar2 = cMemoryCheckFilename
                        (local_10 + param_3 * 0x34 + 0x4b,acStack_64,acStack_84,auStack_89);
      if (iVar2 == 0) {
        uVar1 = cMemoryFindType(auStack_89);
        *param_6 = uVar1;
        snprintf(param_5,(int)param_4,"%s%s/%s",(char *)(local_10 + 8),acStack_64,acStack_84);
      }
      else {
        local_c = 2;
      }
    }
  }
  return local_c;
}



/* ---------------------------------------------------------------- */
/* cMemoryCloseFolder @ 0001691c  (156 bytes) */

void cMemoryCloseFolder(undefined2 param_1,short *param_2)

{
  int *local_10;
  int local_c;
  
  local_c = cMemoryGetPointer(param_1,(int)*param_2,&local_10);
  if (local_c == 0) {
    if (*local_10 != 0) {
      closedir((DIR *)*local_10);
    }
    cMemoryFreePool(param_1,local_10);
  }
  *param_2 = 0;
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryFile @ 000169b8  (8556 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cMemoryFile(void)

{
  double param5;
  short sVar1;
  undefined1 uVar2;
  char cVar3;
  undefined1 *puVar4;
  undefined2 *puVar5;
  short *psVar6;
  int *piVar7;
  undefined4 *puVar8;
  char *pcVar9;
  int iVar10;
  size_t sVar11;
  size_t *psVar12;
  int iVar13;
  undefined1 auStack_7e8 [6];
  short sStack_7e2;
  int *local_7e0;
  int local_7dc;
  stat sStack_7d8;
  undefined4 local_77c;
  undefined4 local_776;
  undefined1 local_772;
  undefined1 local_771;
  undefined1 local_770;
  undefined1 local_76f;
  char local_38e;
  char acStack_38d [119];
  char acStack_316 [119];
  char acStack_29f [52];
  char acStack_26b [120];
  char acStack_1f3 [120];
  char local_17b [5];
  char acStack_176 [31];
  char acStack_157 [85];
  char local_102 [120];
  short local_8a;
  void *local_88;
  size_t local_84;
  int local_80;
  int local_7c;
  undefined1 local_75;
  void *local_74;
  ushort local_6e;
  size_t local_6c;
  char *local_68;
  int *local_64;
  int *local_60;
  short local_5a;
  char local_58;
  char local_57;
  char local_56;
  char local_55;
  undefined4 local_54;
  int local_50;
  short local_4c;
  char local_4a;
  char local_49;
  int local_48;
  undefined4 local_44;
  int *local_40;
  int local_3c;
  int local_38;
  undefined4 local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  char *local_1c;
  char local_15;
  int local_14;
  
  local_7c = 0x1000;
  local_15 = '\0';
  local_6e = CurrentProgramId();
  local_80 = GetObjectIp();
  puVar4 = (undefined1 *)PrimParPointer();
  local_75 = *puVar4;
  local_74 = (void *)0x0;
  local_84 = 0;
  switch(local_75) {
  case 0:
    local_68 = (char *)PrimParPointer();
    iVar10 = ConstructFilename(local_6e,local_68,local_102,&DAT_0001b3e8);
    if (iVar10 == 0) {
      local_7c = cMemoryOpenFile(local_6e,2,local_102,&local_8a,&local_84);
    }
    psVar6 = (short *)PrimParPointer();
    *psVar6 = local_8a;
    break;
  case 1:
    local_68 = (char *)PrimParPointer();
    iVar10 = ConstructFilename(local_6e,local_68,local_102,&DAT_0001b3e8);
    if (iVar10 == 0) {
      local_7c = cMemoryOpenFile(local_6e,3,local_102,&local_8a,&local_84);
    }
    psVar6 = (short *)PrimParPointer();
    *psVar6 = local_8a;
    psVar12 = (size_t *)PrimParPointer();
    *psVar12 = local_84;
    break;
  case 2:
    local_68 = (char *)PrimParPointer();
    iVar10 = ConstructFilename(local_6e,local_68,local_102,&DAT_0001b3e8);
    if (iVar10 == 0) {
      local_7c = cMemoryOpenFile(local_6e,1,local_102,&local_8a,&local_84);
    }
    psVar6 = (short *)PrimParPointer();
    *psVar6 = local_8a;
    break;
  case 3:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    pcVar9 = (char *)PrimParPointer();
    local_55 = *pcVar9;
    local_56 = '@';
    local_776._0_1_ = '\0';
    local_60 = &local_776;
    local_77c = 0;
    local_7c = cMemoryReadFile(local_6e,(int)local_8a,0x40,(int)local_55,local_60);
    sscanf((char *)&local_776,"%f",&local_77c);
    puVar8 = (undefined4 *)PrimParPointer();
    *puVar8 = local_77c;
    break;
  case 4:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    pcVar9 = (char *)PrimParPointer();
    local_55 = *pcVar9;
    puVar8 = (undefined4 *)PrimParPointer();
    local_77c = *puVar8;
    pcVar9 = (char *)PrimParPointer();
    local_4a = *pcVar9;
    pcVar9 = (char *)PrimParPointer();
    local_49 = *pcVar9;
    iVar13 = (int)local_4a;
    iVar10 = (int)local_49;
    param5 = (double)__extendsfdf2(local_77c);
    snprintf((char *)&local_776,1000,"%*.*f",iVar13,iVar10,param5);
    sVar1 = local_8a;
    sVar11 = strlen((char *)&local_776);
    local_7c = cMemoryWriteFile(local_6e,(int)sVar1,sVar11,(int)local_55,&local_776);
    break;
  case 5:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    pcVar9 = (char *)PrimParPointer();
    local_55 = *pcVar9;
    puVar5 = (undefined2 *)PrimParPointer();
    local_56 = (char)*puVar5;
    local_60 = (int *)PrimParPointer();
    local_7c = cMemoryReadFile(local_6e,(int)local_8a,(int)local_56,(int)local_55,local_60);
    break;
  case 6:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    pcVar9 = (char *)PrimParPointer();
    local_55 = *pcVar9;
    local_64 = (int *)PrimParPointer();
    sVar1 = local_8a;
    sVar11 = strlen((char *)local_64);
    local_7c = cMemoryWriteFile(local_6e,(int)sVar1,sVar11,(int)local_55,local_64);
    break;
  case 7:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    local_7c = cMemoryCloseFile(local_6e,(int)local_8a);
    break;
  case 8:
    psVar6 = (short *)PrimParPointer();
    local_5a = *psVar6;
    local_68 = (char *)PrimParPointer();
    local_7c = 0x8000;
    local_84 = 0;
    local_74 = (void *)0x0;
    iVar10 = ProgramStatus(local_5a);
    if (iVar10 == 0x40) {
      iVar10 = cMemoryCheckFilename(local_68,acStack_157 + 1,acStack_176,local_17b);
      if (iVar10 == 0) {
        if (acStack_157[1] == '\0') {
          snprintf(acStack_157 + 1,0x54,"%s/",&DAT_0001b578);
        }
        if (local_17b[0] == '\0') {
          snprintf(local_17b,5,"%s",&DAT_0001b388);
        }
        snprintf(MemoryInstance + local_5a * 0x54 + 8,0x54,"%s",acStack_157 + 1);
        snprintf((char *)(local_5a * 0x114 + 0x2c2b6),0x20,"%s",acStack_176);
        snprintf(local_102,0x78,"%s%s%s",acStack_157 + 1,acStack_176,local_17b);
        local_50 = open(local_102,0);
        if (2 < local_50) {
          stat(local_102,&sStack_7d8);
          local_84 = sStack_7d8.st_size;
          iVar10 = cMemoryAlloc(local_5a,0,sStack_7d8.st_size,&local_88,&local_8a);
          if ((iVar10 == 0) && (sVar11 = read(local_50,local_88,local_84), sVar11 == local_84)) {
            local_74 = local_88;
            local_7c = 0x100;
          }
          close(local_50);
        }
        psVar12 = (size_t *)PrimParPointer();
        *psVar12 = local_84;
        puVar8 = (undefined4 *)PrimParPointer();
        *puVar8 = local_74;
      }
      else {
        PrimParPointer();
        PrimParPointer();
      }
    }
    else {
      PrimParPointer();
      PrimParPointer();
    }
    local_7c = 0x100;
    break;
  case 9:
    local_68 = (char *)PrimParPointer();
    local_8a = 0;
    local_38e = '\0';
    iVar10 = ConstructFilename(local_6e,local_68,local_102,&DAT_0001b3e8);
    if (iVar10 == 0) {
      local_7c = cMemoryGetFileHandle(local_6e,local_102,&local_8a,&local_38e);
    }
    psVar6 = (short *)PrimParPointer();
    *psVar6 = local_8a;
    pcVar9 = (char *)PrimParPointer();
    *pcVar9 = local_38e;
    break;
  case 10:
    local_60 = (int *)PrimParPointer();
    snprintf(acStack_157 + 1,0x54,"%s",local_60);
    local_6c = strlen(acStack_157 + 1);
    if ((local_6c != 0) && (acStack_157[local_6c] == '/')) {
      acStack_157[local_6c] = '\0';
    }
    local_38e = '\0';
    iVar10 = stat(acStack_157 + 1,&sStack_7d8);
    if (iVar10 == 0) {
      local_38e = '\x01';
    }
    else {
      mkdir(acStack_157 + 1,0x1ff);
      chmod(acStack_157 + 1,0x1ff);
      sync();
      iVar10 = stat(acStack_157 + 1,&sStack_7d8);
      if (iVar10 == 0) {
        local_38e = '\x01';
      }
    }
    pcVar9 = (char *)PrimParPointer();
    *pcVar9 = local_38e;
    local_7c = 0x100;
    break;
  case 0xb:
    psVar12 = (size_t *)PrimParPointer();
    local_84 = *psVar12;
    local_7c = 0x8000;
    local_8a = -1;
    iVar10 = cMemoryAlloc(local_6e,0,local_84,&local_88,&local_8a);
    if (iVar10 == 0) {
      local_74 = local_88;
      local_7c = 0x100;
    }
    psVar6 = (short *)PrimParPointer();
    *psVar6 = local_8a;
    puVar8 = (undefined4 *)PrimParPointer();
    *puVar8 = local_74;
    break;
  case 0xc:
    puVar8 = (undefined4 *)PrimParPointer();
    MemoryInstance._0_4_ = *puVar8;
    puVar8 = (undefined4 *)PrimParPointer();
    MemoryInstance._4_4_ = *puVar8;
    local_7c = 0x100;
    break;
  case 0xd:
    local_54 = PrimParPointer();
    puVar4 = (undefined1 *)PrimParPointer();
    uVar2 = cMemoryFindSubFolders(local_54);
    *puVar4 = uVar2;
    local_7c = 0x100;
    break;
  case 0xe:
    puVar8 = (undefined4 *)PrimParPointer();
    *puVar8 = MemoryInstance._0_4_;
    puVar8 = (undefined4 *)PrimParPointer();
    *puVar8 = MemoryInstance._4_4_;
    local_7c = 0x100;
    break;
  case 0xf:
    local_54 = PrimParPointer();
    pcVar9 = (char *)PrimParPointer();
    local_58 = *pcVar9;
    pcVar9 = (char *)PrimParPointer();
    local_56 = *pcVar9;
    local_60 = (int *)PrimParPointer();
    cMemoryGetSubFolderName((int)local_58,(int)local_56,local_54,local_60);
    local_7c = 0x100;
    break;
  case 0x10:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    puVar8 = (undefined4 *)PrimParPointer();
    local_44 = *puVar8;
    pcVar9 = (char *)PrimParPointer();
    local_57 = *pcVar9;
    local_48 = PrimParPointer();
    local_7c = 0x8000;
    if (local_57 != '\0') {
      local_77c = __aeabi_i2f(local_44);
      local_4c = 0;
      memcpy(&local_776,&local_77c,4);
      for (local_58 = '\0'; local_4c = local_4c + 4, local_58 < local_57;
          local_58 = local_58 + '\x01') {
        memcpy((void *)((int)&local_776 + (int)local_4c),(void *)(local_48 + local_58 * 4),4);
      }
      if (MemoryInstance[local_8a * 0xc + (uint)local_6e * 6000 + 0x1b4] == '\0') {
        iVar10 = cMemoryGetPointer(local_6e,(int)local_8a,&local_7e0);
        if (iVar10 == 0) {
          local_40 = local_7e0;
          local_3c = (int)local_4c + local_7e0[1];
          local_38 = *local_7e0;
          if (local_38 < local_3c) {
            local_38 = local_38 + 1000;
            cMemoryGetUsage(0,&local_7dc,0);
            iVar10 = local_38 + 0x3ff;
            if (local_38 + 0x3ff < 0) {
              iVar10 = local_38 + 0x7fe;
            }
            if ((iVar10 >> 10) + 500 < local_7dc) {
              iVar10 = cMemoryResize(local_6e,(int)local_8a,local_38);
              if (iVar10 == 0) {
                local_15 = '!';
              }
            }
            else {
              local_7c = 0x100;
              local_15 = '!';
            }
          }
          if (local_15 == '\0') {
            iVar10 = cMemoryGetPointer(local_6e,(int)local_8a,&local_7e0);
            if (iVar10 == 0) {
              local_40 = local_7e0;
              local_60 = local_7e0 + 3;
              local_3c = local_7e0[1];
              memcpy((char *)((int)local_60 + local_3c),&local_776,(int)local_4c);
              local_40[1] = local_4c + local_3c;
            }
            else {
              local_15 = '!';
            }
          }
        }
      }
      else {
        cMemoryWriteFile(local_6e,(int)local_8a,(int)local_4c,0,&local_776);
      }
    }
    if (local_15 == '!') {
      DAT_000334f7 = DAT_000334f7 | 0x20;
    }
    else {
      DAT_000334f7 = DAT_000334f7 & 0xdf;
    }
    local_7c = 0x100;
    break;
  case 0x11:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    local_68 = (char *)PrimParPointer();
    iVar10 = ConstructFilename(local_6e,local_68,local_102,&DAT_0001b390);
    if (iVar10 == 0) {
      local_7c = cMemoryGetFileHandle(local_6e,local_102,&sStack_7e2,&local_38e);
      if (MemoryInstance[local_8a * 0xc + (uint)local_6e * 6000 + 0x1b4] == '\0') {
        if (local_102[0] == '\0') {
          local_7c = 0x100;
        }
        else {
          iVar10 = cMemoryGetPointer(local_6e,(int)local_8a,&local_7e0);
          if (iVar10 == 0) {
            local_40 = local_7e0;
            if (local_7c == 0x100) {
              local_64 = local_7e0 + 3;
              local_776._0_1_ = -1;
              local_776._1_1_ = 0xff;
              local_776._2_1_ = 0xff;
              local_776._3_1_ = 0xff;
              local_772 = 0xff;
              local_771 = 0xff;
              local_770 = 0xff;
              local_76f = 0xff;
              local_4c = 8;
              local_3c = local_7e0[1] + 8;
              local_38 = *local_7e0;
              cMemoryGetUsage(0,&local_7dc,0);
              iVar10 = local_38;
              if (local_38 < local_3c) {
                local_38 = local_38 + 1000;
                iVar13 = iVar10 + 0x7e7;
                if (iVar13 < 0) {
                  iVar13 = iVar10 + 0xbe6;
                }
                if ((iVar13 >> 10) + 500 < local_7dc) {
                  iVar10 = cMemoryResize(local_6e,(int)local_8a,local_38);
                  if (iVar10 == 0) {
                    local_15 = '!';
                  }
                }
                else {
                  local_15 = '!';
                }
              }
              if (local_15 == '\0') {
                memcpy((char *)((int)local_64 + local_40[1]),&local_776,(int)local_4c);
              }
              if (local_7dc * 0x400 < local_3c) {
                local_3c = local_7dc << 10;
              }
              local_7c = cMemoryWriteFile(local_6e,(int)sStack_7e2,local_3c,0,local_64);
            }
            if (local_7c == 0x100) {
              local_7c = cMemoryCloseFile(local_6e,(int)sStack_7e2);
              sync();
            }
          }
        }
        cMemoryFreeHandle(local_6e,(int)local_8a);
        DAT_000334f7 = DAT_000334f7 & 0xdf;
      }
      else {
        local_776._0_1_ = -1;
        local_776._1_1_ = 0xff;
        local_776._2_1_ = 0xff;
        local_776._3_1_ = 0xff;
        local_772 = 0xff;
        local_771 = 0xff;
        local_770 = 0xff;
        local_76f = 0xff;
        local_4c = 8;
        local_7c = cMemoryWriteFile(local_6e,(int)local_8a,8,0,&local_776);
        local_7c = cMemoryCloseFile(local_6e,(int)local_8a);
        sync();
      }
    }
    local_7c = 0x100;
    break;
  case 0x12:
  default:
switchD_00016a2c_default:
    local_7c = 0x8000;
    break;
  case 0x13:
    local_54 = PrimParPointer();
    local_68 = (char *)PrimParPointer();
    local_7c = 0x100;
    local_57 = cMemoryFindSubFolders(local_54);
    local_38e = '\0';
    local_58 = '\0';
    while (('\0' < local_57 && (local_58 == '\0'))) {
      local_38e = local_38e + '\x01';
      cMemoryGetSubFolderName((int)local_38e,0x34,local_54,acStack_29f);
      iVar10 = strcmp(local_68,acStack_29f);
      if (iVar10 == 0) {
        local_58 = local_38e;
      }
      local_57 = local_57 + -1;
    }
    pcVar9 = (char *)PrimParPointer();
    *pcVar9 = local_58;
    break;
  case 0x14:
    local_57 = '\0';
    for (local_38e = '\0'; local_38e < '\n'; local_38e = local_38e + '\x01') {
      if (MemoryInstance[local_38e * 0x78 + 0x76dc] != '\0') {
        local_57 = local_57 + '\x01';
      }
    }
    pcVar9 = (char *)PrimParPointer();
    *pcVar9 = local_57;
    local_7c = 0x100;
    break;
  case 0x15:
    local_68 = (char *)PrimParPointer();
    local_7c = 0x100;
    iVar10 = cMemoryCheckFilename(local_68,acStack_157 + 1,acStack_176,local_17b);
    if (iVar10 == 0) {
      local_58 = '\0';
      local_38e = '\0';
      while ((local_58 < '\n' && (local_38e == '\0'))) {
        iVar10 = strcmp(MemoryInstance + local_58 * 0x78 + 0x76dc,local_68);
        if (iVar10 == 0) {
          local_38e = '\x01';
        }
        else {
          local_58 = local_58 + '\x01';
        }
      }
      for (; local_58 < '\t'; local_58 = local_58 + '\x01') {
        strcpy(MemoryInstance + local_58 * 0x78 + 0x76dc,
               MemoryInstance + (local_58 + 1) * 0x78 + 0x76dc);
      }
      MemoryInstance[local_58 * 0x78 + 0x76dc] = 0;
      for (local_58 = '\t'; '\0' < local_58; local_58 = local_58 + -1) {
        strcpy(MemoryInstance + local_58 * 0x78 + 0x76dc,MemoryInstance + local_58 * 0x78 + 0x7664);
      }
      strcpy(MemoryInstance + local_58 * 0x78 + 0x76dc,local_68);
    }
    break;
  case 0x16:
    pcVar9 = (char *)PrimParPointer();
    local_58 = *pcVar9;
    pcVar9 = (char *)PrimParPointer();
    local_56 = *pcVar9;
    local_60 = (int *)PrimParPointer();
    local_7c = 0x8000;
    if ((('\0' < local_58) && (local_58 < '\v')) && (local_58 * 0x78 != -0x2b998)) {
      snprintf((char *)local_60,(int)local_56,"%s",local_58 * 0x78 + 0x2b998);
      local_7c = 0x100;
    }
    break;
  case 0x17:
    local_68 = (char *)PrimParPointer();
    cMemoryDeleteCacheFile(local_68);
    local_7c = 0x100;
    break;
  case 0x18:
    local_54 = PrimParPointer();
    pcVar9 = (char *)PrimParPointer();
    local_58 = *pcVar9;
    cMemoryGetSubFolderName((int)local_58,0x34,local_54,acStack_29f);
    snprintf(acStack_316,0x77,"%s%s",local_54,acStack_29f);
    cMemoryDeleteSubFolders(acStack_316);
    local_7c = 0x100;
    break;
  case 0x19:
    pcVar9 = (char *)PrimParPointer();
    local_56 = *pcVar9;
    local_68 = (char *)PrimParPointer();
    cMemoryFindLogName(local_6e,acStack_38d);
    if (-1 < _DAT_0002c79c) {
      local_6c = strlen(acStack_38d);
      local_6c = local_6c + 1;
      if (0 < (int)local_6c) {
        local_68 = (char *)VmMemoryResize((int)_DAT_0002c79c,local_6c);
      }
      local_56 = (char)local_6c;
    }
    if (local_68 != (char *)0x0) {
      snprintf(local_68,(int)local_56,"%s",acStack_38d);
    }
    local_7c = 0x100;
    break;
  case 0x1a:
    goto switchD_00016a2c_default;
  case 0x1b:
    local_68 = (char *)PrimParPointer();
    piVar7 = (int *)PrimParPointer();
    local_30 = *piVar7;
    piVar7 = (int *)PrimParPointer();
    local_2c = *piVar7;
    piVar7 = (int *)PrimParPointer();
    local_28 = *piVar7;
    piVar7 = (int *)PrimParPointer();
    local_24 = *piVar7;
    piVar7 = (int *)PrimParPointer();
    local_20 = *piVar7;
    local_1c = (char *)PrimParPointer();
    local_8a = 0;
    iVar10 = ConstructFilename(local_6e,local_68,local_102,&DAT_0001b390);
    if (iVar10 == 0) {
      iVar10 = snprintf((char *)&local_776,1000,"Sync data\t%d\t%d\t%d\t%d\t%d\r\n%s",local_30,
                        local_2c,local_28,local_24,local_20,local_1c);
      local_4c = (short)iVar10;
      local_7c = 0x100;
      if ((local_24 < 10) || (local_102[0] == '\0')) {
        if (local_102[0] != '\0') {
          local_7c = cMemoryOpenFile(local_6e,4,local_102,&local_8a,&local_84);
        }
        if (local_7c == 0x100) {
          local_38 = 1000;
          local_34 = 1;
          local_84 = 0x3f4;
          iVar10 = cMemoryAlloc(local_6e,0,0x3f4,&local_7e0,&local_8a);
          if (iVar10 == 0) {
            *(undefined1 *)((int)local_7e0 + 9) = 0;
            *(char *)(local_7e0 + 2) = (char)local_34;
            *local_7e0 = local_38;
            local_7e0[1] = 0;
            local_40 = local_7e0;
            local_60 = local_7e0 + 3;
            local_3c = local_7e0[1];
            local_38 = 0;
            for (; local_4c != 0; local_4c = local_4c + -1) {
              *(char *)((int)(local_7e0 + 3) + local_3c) = *(char *)((int)&local_776 + local_38);
              local_3c = local_3c + 1;
              local_38 = local_38 + 1;
            }
            local_7e0[1] = local_3c;
          }
          else {
            local_7c = 0x8000;
          }
        }
      }
      else {
        local_7c = cMemoryOpenFile(local_6e,4,local_102,&local_8a,&local_84);
        if (local_7c == 0x100) {
          local_7c = cMemoryWriteFile(local_6e,(int)local_8a,(int)local_4c,0,&local_776);
        }
      }
    }
    psVar6 = (short *)PrimParPointer();
    *psVar6 = local_8a;
    break;
  case 0x1c:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    psVar6 = (short *)PrimParPointer();
    local_4c = *psVar6;
    local_60 = (int *)PrimParPointer();
    local_7c = cMemoryReadFile(local_6e,(int)local_8a,(int)local_4c,0,local_60);
    break;
  case 0x1d:
    psVar6 = (short *)PrimParPointer();
    local_8a = *psVar6;
    psVar6 = (short *)PrimParPointer();
    local_4c = *psVar6;
    local_64 = (int *)PrimParPointer();
    local_7c = cMemoryWriteFile(local_6e,(int)local_8a,(int)local_4c,0,local_64);
    break;
  case 0x1e:
    local_68 = (char *)PrimParPointer();
    iVar10 = ConstructFilename(local_6e,local_68,local_102,&DAT_0001b3e8);
    if (iVar10 == 0) {
      cMemoryDeleteSubFolders(local_102);
      SetUiUpdate();
    }
    local_7c = 0x100;
    break;
  case 0x1f:
    local_64 = (int *)PrimParPointer();
    local_60 = (int *)PrimParPointer();
    local_7c = 0x100;
    iVar10 = ConstructFilename(local_6e,local_64,acStack_1f3,&DAT_0001b3e8);
    if ((iVar10 == 0) &&
       (iVar10 = ConstructFilename(local_6e,local_60,acStack_26b,&DAT_0001b3e8), iVar10 == 0)) {
      snprintf((char *)&local_776,1000,"cp -r \"%s\" \"%s\"",acStack_1f3,acStack_26b);
      iVar10 = stat(acStack_26b,&sStack_7d8);
      if (iVar10 == 0) {
        cMemoryDeleteSubFolders(acStack_26b);
        sync();
      }
      local_14 = cMemoryFindSize(acStack_1f3,auStack_7e8);
      cMemoryGetUsage(0,&local_7dc,1);
      iVar10 = local_14 + 0x3ff;
      if (local_14 + 0x3ff < 0) {
        iVar10 = local_14 + 0x7fe;
      }
      if (iVar10 >> 10 < local_7dc) {
        system((char *)&local_776);
      }
      else {
        local_7c = 0x8000;
      }
      sync();
      SetUiUpdate();
    }
  }
  if ((local_15 != '\0') && (cVar3 = LogErrorNumberExists((int)local_15), cVar3 == '\0')) {
    LogErrorNumber((int)local_15);
  }
  if (local_7c == 0x1000) {
    SetObjectIp(local_80 + -1);
  }
  SetDispatchStatus(local_7c);
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryArray @ 00018b90  (4204 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cMemoryArray(void)

{
  undefined1 *puVar1;
  undefined2 *puVar2;
  short *psVar3;
  int iVar4;
  int *piVar5;
  undefined1 *puVar6;
  undefined2 *puVar7;
  int *piVar8;
  int local_6c;
  int *local_68;
  int *local_64;
  short local_5e;
  int local_5c;
  short local_58;
  short local_56;
  int local_54;
  undefined1 local_4d;
  short local_4c;
  short local_4a;
  int local_48;
  int local_44;
  size_t local_40;
  int local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int local_28;
  undefined1 local_23;
  undefined2 local_22;
  int local_20;
  int local_1c;
  int local_18;
  int *local_14;
  
  local_5c = 0x1000;
  local_58 = CurrentProgramId();
  local_54 = GetObjectIp();
  puVar1 = (undefined1 *)PrimParPointer();
  local_4d = *puVar1;
  switch(local_4d) {
  case 0:
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    cMemoryFreeHandle(local_58,(int)local_5e);
    local_5c = 0x100;
    break;
  case 1:
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    if (local_48 < 0) {
      local_48 = 0;
    }
    local_3c = 1;
    local_40 = local_48 + 0xc;
    iVar4 = cMemoryAlloc(local_58,0,local_40,&local_64,&local_5e);
    if (iVar4 == 0) {
      *(undefined1 *)((int)local_64 + 9) = 0;
      *(char *)(local_64 + 2) = (char)local_3c;
      *local_64 = local_48;
      local_5c = 0x100;
    }
    else {
      local_5c = 0x8000;
    }
    psVar3 = (short *)PrimParPointer();
    *psVar3 = local_5e;
    break;
  case 2:
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    local_3c = 2;
    local_40 = local_48 * 2 + 0xc;
    iVar4 = cMemoryAlloc(local_58,0,local_40,&local_64,&local_5e);
    if (iVar4 == 0) {
      *(undefined1 *)((int)local_64 + 9) = 1;
      *(char *)(local_64 + 2) = (char)local_3c;
      *local_64 = local_48;
      local_5c = 0x100;
    }
    else {
      local_5c = 0x8000;
    }
    psVar3 = (short *)PrimParPointer();
    *psVar3 = local_5e;
    break;
  case 3:
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    local_3c = 4;
    local_40 = local_48 * 4 + 0xc;
    iVar4 = cMemoryAlloc(local_58,0,local_40,&local_64,&local_5e);
    if (iVar4 == 0) {
      *(undefined1 *)((int)local_64 + 9) = 2;
      *(char *)(local_64 + 2) = (char)local_3c;
      *local_64 = local_48;
      local_5c = 0x100;
    }
    else {
      local_5c = 0x8000;
    }
    psVar3 = (short *)PrimParPointer();
    *psVar3 = local_5e;
    break;
  case 4:
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    local_3c = 4;
    local_40 = local_48 * 4 + 0xc;
    iVar4 = cMemoryAlloc(local_58,0,local_40,&local_64,&local_5e);
    if (iVar4 == 0) {
      *(undefined1 *)((int)local_64 + 9) = 3;
      *(char *)(local_64 + 2) = (char)local_3c;
      *local_64 = local_48;
      local_5c = 0x100;
    }
    else {
      local_5c = 0x8000;
    }
    psVar3 = (short *)PrimParPointer();
    *psVar3 = local_5e;
    break;
  case 5:
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    iVar4 = cMemoryResize(local_58,(int)local_5e,local_48);
    if (iVar4 == 0) {
      local_5c = 0x8000;
    }
    else {
      local_5c = 0x100;
    }
    break;
  case 6:
    local_58 = CurrentProgramId();
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    iVar4 = cMemoryGetPointer(local_58,(int)local_5e,&local_64);
    if (iVar4 == 0) {
      local_14 = local_64 + 3;
      local_48 = *local_64;
      local_44 = 0;
      switch(*(undefined1 *)((int)local_64 + 9)) {
      case 0:
        puVar1 = (undefined1 *)PrimParPointer();
        local_23 = *puVar1;
        local_38 = local_14;
        for (; local_44 < local_48; local_44 = local_44 + 1) {
          *(undefined1 *)((int)local_14 + local_44) = local_23;
        }
        local_5c = 0x100;
        break;
      case 1:
        puVar2 = (undefined2 *)PrimParPointer();
        local_22 = *puVar2;
        local_34 = local_14;
        for (; local_44 < local_48; local_44 = local_44 + 1) {
          *(undefined2 *)((int)local_14 + local_44 * 2) = local_22;
        }
        local_5c = 0x100;
        break;
      case 2:
        piVar5 = (int *)PrimParPointer();
        local_20 = *piVar5;
        local_30 = local_14;
        for (; local_44 < local_48; local_44 = local_44 + 1) {
          local_14[local_44] = local_20;
        }
        local_5c = 0x100;
        break;
      case 3:
        piVar5 = (int *)PrimParPointer();
        local_1c = *piVar5;
        local_2c = local_14;
        for (; local_44 < local_48; local_44 = local_44 + 1) {
          local_14[local_44] = local_1c;
        }
        local_5c = 0x100;
      }
    }
    break;
  case 7:
    psVar3 = (short *)PrimParPointer();
    local_4c = *psVar3;
    psVar3 = (short *)PrimParPointer();
    local_4a = *psVar3;
    local_5c = 0x8000;
    iVar4 = cMemoryGetPointer(local_58,(int)local_4c,&local_68);
    if (((iVar4 == 0) && (iVar4 = cMemoryGetPointer(local_58,(int)local_4a,&local_6c), iVar4 == 0))
       && (*(char *)((int)local_68 + 9) == *(char *)(local_6c + 9))) {
      local_48 = *local_68;
      local_5c = 0x100;
      iVar4 = cMemoryResize(local_58,(int)local_4a,local_48);
      if (iVar4 == 0) {
        local_5c = 0x8000;
      }
      if (local_5c == 0x100) {
        iVar4 = cMemoryGetPointer(local_58,(int)local_4a,&local_6c);
        if (iVar4 == 0) {
          local_40 = (char)local_68[2] * local_48;
          memcpy((void *)(local_6c + 0xc),local_68 + 3,local_40);
        }
        else {
          local_5c = 0x8000;
        }
      }
    }
    break;
  case 8:
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    piVar5 = (int *)PrimParPointer();
    local_44 = *piVar5;
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    local_5c = 0x8000;
    iVar4 = cMemoryGetPointer(local_58,(int)local_5e,&local_64);
    if (((iVar4 == 0) && (-1 < local_44)) && (local_44 + local_48 <= *local_64)) {
      local_38 = local_64 + 3;
      local_14 = local_38;
      for (; local_48 != 0; local_48 = local_48 + -1) {
        puVar6 = (undefined1 *)((int)local_38 + local_44);
        puVar1 = (undefined1 *)PrimParPointer();
        *puVar6 = *puVar1;
        local_44 = local_44 + 1;
      }
      local_5c = 0x100;
    }
    break;
  case 9:
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    piVar5 = (int *)PrimParPointer();
    local_44 = *piVar5;
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    local_5c = 0x8000;
    iVar4 = cMemoryGetPointer(local_58,(int)local_5e,&local_64);
    if (((iVar4 == 0) && (-1 < local_44)) && (local_44 + local_48 <= *local_64)) {
      local_34 = local_64 + 3;
      local_14 = local_34;
      for (; local_48 != 0; local_48 = local_48 + -1) {
        puVar7 = (undefined2 *)((int)local_34 + local_44 * 2);
        puVar2 = (undefined2 *)PrimParPointer();
        *puVar7 = *puVar2;
        local_44 = local_44 + 1;
      }
      local_5c = 0x100;
    }
    break;
  case 10:
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    piVar5 = (int *)PrimParPointer();
    local_44 = *piVar5;
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    local_5c = 0x8000;
    iVar4 = cMemoryGetPointer(local_58,(int)local_5e,&local_64);
    if (((iVar4 == 0) && (-1 < local_44)) && (local_44 + local_48 <= *local_64)) {
      local_30 = local_64 + 3;
      local_14 = local_30;
      for (; local_48 != 0; local_48 = local_48 + -1) {
        piVar8 = local_30 + local_44;
        piVar5 = (int *)PrimParPointer();
        *piVar8 = *piVar5;
        local_44 = local_44 + 1;
      }
      local_5c = 0x100;
    }
    break;
  case 0xb:
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    piVar5 = (int *)PrimParPointer();
    local_44 = *piVar5;
    piVar5 = (int *)PrimParPointer();
    local_48 = *piVar5;
    local_5c = 0x8000;
    iVar4 = cMemoryGetPointer(local_58,(int)local_5e,&local_64);
    if (((iVar4 == 0) && (-1 < local_44)) && (local_44 + local_48 <= *local_64)) {
      local_2c = local_64 + 3;
      local_14 = local_2c;
      for (; local_48 != 0; local_48 = local_48 + -1) {
        piVar8 = local_2c + local_44;
        piVar5 = (int *)PrimParPointer();
        *piVar8 = *piVar5;
        local_44 = local_44 + 1;
      }
      local_5c = 0x100;
    }
    break;
  case 0xc:
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    local_48 = 0;
    local_58 = CurrentProgramId();
    iVar4 = cMemoryGetPointer(local_58,(int)local_5e,&local_64);
    if (iVar4 == 0) {
      local_48 = *local_64;
    }
    piVar5 = (int *)PrimParPointer();
    *piVar5 = local_48;
    local_5c = 0x100;
    break;
  case 0xd:
    psVar3 = (short *)PrimParPointer();
    local_56 = *psVar3;
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    piVar5 = (int *)PrimParPointer();
    local_44 = *piVar5;
    piVar5 = (int *)PrimParPointer();
    local_18 = *piVar5;
    local_28 = PrimParPointer();
    local_5c = 0x8000;
    if (local_56 == -1) {
      local_56 = local_58;
    }
    iVar4 = cMemoryGetPointer(local_56,(int)local_5e,&local_64);
    if (iVar4 == 0) {
      if (-1 < _DAT_0002c79c) {
        local_28 = VmMemoryResize((int)_DAT_0002c79c,local_18);
      }
      local_40 = *local_64 * (int)(char)local_64[2];
      if ((-1 < local_44) && (local_28 != 0)) {
        local_38 = local_64 + 3;
        local_20 = 0;
        for (; (local_20 < local_18 && (local_44 < (int)local_40)); local_44 = local_44 + 1) {
          *(undefined1 *)(local_28 + local_20) = *(undefined1 *)((int)local_38 + local_44);
          local_20 = local_20 + 1;
        }
        for (; local_20 < local_18; local_20 = local_20 + 1) {
          *(undefined1 *)(local_28 + local_20) = 0;
        }
        local_5c = 0x100;
        local_14 = local_38;
      }
    }
    break;
  case 0xe:
    psVar3 = (short *)PrimParPointer();
    local_56 = *psVar3;
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    piVar5 = (int *)PrimParPointer();
    local_44 = *piVar5;
    piVar5 = (int *)PrimParPointer();
    local_18 = *piVar5;
    local_28 = PrimParPointer();
    local_5c = 0x8000;
    if (local_56 == -1) {
      local_56 = local_58;
    }
    iVar4 = cMemoryGetPointer(local_56,(int)local_5e,&local_64);
    if ((iVar4 == 0) && (local_3c = (int)(char)local_64[2], local_3c != 0)) {
      local_48 = __aeabi_idiv(local_44 + local_18 + local_3c + -1,local_3c);
      local_40 = local_48 * local_3c;
      local_64 = (int *)cMemoryResize(local_56,(int)local_5e,local_48);
      if ((local_64 != (int *)0x0) && ((-1 < local_44 && (local_28 != 0)))) {
        local_20 = 0;
        for (; (local_20 < local_18 && (local_44 < (int)local_40)); local_44 = local_44 + 1) {
          *(undefined1 *)((int)local_64 + local_44) = *(undefined1 *)(local_28 + local_20);
          local_20 = local_20 + 1;
        }
        local_5c = 0x100;
        local_38 = local_64;
      }
    }
    break;
  case 0xf:
    psVar3 = (short *)PrimParPointer();
    local_56 = *psVar3;
    psVar3 = (short *)PrimParPointer();
    local_5e = *psVar3;
    local_18 = 0;
    local_5c = 0x8000;
    if (local_56 == -1) {
      local_56 = local_58;
    }
    iVar4 = cMemoryGetPointer(local_56,(int)local_5e,&local_64);
    if (iVar4 == 0) {
      local_18 = *local_64 * (int)(char)local_64[2];
    }
    piVar5 = (int *)PrimParPointer();
    *piVar5 = local_18;
    local_5c = 0x100;
  }
  if (local_5c == 0x1000) {
    SetObjectIp(local_54 + -1);
  }
  SetDispatchStatus(local_5c);
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryArrayWrite @ 00019c0c  (672 bytes) */

void cMemoryArrayWrite(void)

{
  short *psVar1;
  int *piVar2;
  int iVar3;
  int *local_44;
  int local_40;
  undefined2 local_3c;
  short local_3a;
  int *local_38;
  int *local_34;
  int local_30;
  int local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  int local_14;
  int local_10;
  size_t local_c;
  
  local_40 = 0x8000;
  local_3c = CurrentProgramId();
  psVar1 = (short *)PrimParPointer();
  local_3a = *psVar1;
  piVar2 = (int *)PrimParPointer();
  local_2c = *piVar2;
  local_38 = (int *)PrimParPointer();
  iVar3 = cMemoryGetPointer(local_3c,(int)local_3a,&local_44);
  if ((iVar3 == 0) && (local_34 = local_44, -1 < local_2c)) {
    local_30 = local_2c + 1;
    local_c = 0;
    local_40 = 0x100;
    if (*local_44 < local_30) {
      local_10 = (int)(char)local_44[2] * *local_44;
      local_14 = (char)local_44[2] * local_2c;
      local_c = local_14 - local_10;
      iVar3 = cMemoryResize(local_3c,(int)local_3a,local_30);
      if (iVar3 == 0) {
        local_40 = 0x8000;
      }
    }
    if ((local_40 == 0x100) &&
       (iVar3 = cMemoryGetPointer(local_3c,(int)local_3a,&local_44), iVar3 == 0)) {
      local_34 = local_44;
      local_28 = local_44 + 3;
      if (0 < (int)local_c) {
        memset((void *)((int)local_28 + local_10),0,local_c);
      }
      switch(*(undefined1 *)((int)local_34 + 9)) {
      case 0:
        local_24 = local_28;
        *(char *)((int)local_28 + local_2c) = (char)*local_38;
        local_40 = 0x100;
        break;
      case 1:
        local_20 = local_28;
        *(short *)((int)local_28 + local_2c * 2) = (short)*local_38;
        local_40 = 0x100;
        break;
      case 2:
        local_1c = local_28;
        local_28[local_2c] = *local_38;
        local_40 = 0x100;
        break;
      case 3:
        local_18 = local_28;
        local_28[local_2c] = *local_38;
        local_40 = 0x100;
      }
    }
  }
  if (local_40 != 0x100) {
    SetDispatchStatus(local_40);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryArrayRead @ 00019eac  (440 bytes) */

void cMemoryArrayRead(void)

{
  short *psVar1;
  int *piVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined2 *puVar5;
  int *local_2c;
  int local_28;
  undefined2 local_24;
  short local_22;
  int local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  int *local_c;
  
  local_28 = 0x8000;
  local_24 = CurrentProgramId();
  psVar1 = (short *)PrimParPointer();
  local_22 = *psVar1;
  piVar2 = (int *)PrimParPointer();
  local_20 = *piVar2;
  iVar3 = cMemoryGetPointer(local_24,(int)local_22,&local_2c);
  if (((iVar3 == 0) && (-1 < local_20)) && (local_20 < *local_2c)) {
    local_1c = local_2c + 3;
    switch(*(undefined1 *)((int)local_2c + 9)) {
    case 0:
      local_18 = local_1c;
      puVar4 = (undefined1 *)PrimParPointer();
      *puVar4 = *(undefined1 *)((int)local_18 + local_20);
      local_28 = 0x100;
      break;
    case 1:
      local_14 = local_1c;
      puVar5 = (undefined2 *)PrimParPointer();
      *puVar5 = *(undefined2 *)((int)local_14 + local_20 * 2);
      local_28 = 0x100;
      break;
    case 2:
      local_10 = local_1c;
      piVar2 = (int *)PrimParPointer();
      *piVar2 = local_10[local_20];
      local_28 = 0x100;
      break;
    case 3:
      local_c = local_1c;
      piVar2 = (int *)PrimParPointer();
      *piVar2 = local_c[local_20];
      local_28 = 0x100;
    }
  }
  if (local_28 != 0x100) {
    PrimParAdvance();
    SetDispatchStatus(local_28);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryArrayAppend @ 0001a064  (532 bytes) */

void cMemoryArrayAppend(void)

{
  short *psVar1;
  int iVar2;
  int *local_38;
  int local_34;
  undefined2 local_30;
  short local_2e;
  int *local_2c;
  int *local_28;
  int local_24;
  int local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  int *local_c;
  
  local_34 = 0x8000;
  local_30 = CurrentProgramId();
  psVar1 = (short *)PrimParPointer();
  local_2e = *psVar1;
  local_2c = (int *)PrimParPointer();
  iVar2 = cMemoryGetPointer(local_30,(int)local_2e,&local_38);
  if (iVar2 == 0) {
    local_28 = local_38;
    local_20 = *local_38;
    local_24 = local_20 + 1;
    local_34 = 0x100;
    if ((*local_38 < local_24) &&
       (iVar2 = cMemoryResize(local_30,(int)local_2e,local_24), iVar2 == 0)) {
      local_34 = 0x8000;
    }
    if ((local_34 == 0x100) &&
       (iVar2 = cMemoryGetPointer(local_30,(int)local_2e,&local_38), iVar2 == 0)) {
      local_28 = local_38;
      local_1c = local_38 + 3;
      switch(*(undefined1 *)((int)local_38 + 9)) {
      case 0:
        *(char *)((int)local_1c + local_20) = (char)*local_2c;
        local_34 = 0x100;
        local_18 = local_1c;
        break;
      case 1:
        *(short *)((int)local_1c + local_20 * 2) = (short)*local_2c;
        local_34 = 0x100;
        local_14 = local_1c;
        break;
      case 2:
        local_1c[local_20] = *local_2c;
        local_34 = 0x100;
        local_10 = local_1c;
        break;
      case 3:
        local_1c[local_20] = *local_2c;
        local_34 = 0x100;
        local_c = local_1c;
      }
    }
  }
  if (local_34 != 0x100) {
    SetDispatchStatus(local_34);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryUsage @ 0001a278  (84 bytes) */

void cMemoryUsage(void)

{
  undefined4 *puVar1;
  undefined4 local_10;
  undefined4 local_c;
  
  cMemoryGetUsage(&local_c,&local_10,1);
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = local_c;
  puVar1 = (undefined4 *)PrimParPointer();
  *puVar1 = local_10;
  return;
}



/* ---------------------------------------------------------------- */
/* cMemoryFileName @ 0001a2cc  (2000 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cMemoryFileName(void)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  char *pcVar4;
  size_t sVar5;
  char *pcVar6;
  undefined4 local_378;
  char acStack_372 [270];
  char acStack_264 [119];
  char acStack_1ed [119];
  char acStack_176 [118];
  char acStack_100 [120];
  stat sStack_88;
  undefined2 local_2e;
  undefined1 local_2b;
  char local_2a;
  char local_29;
  char *local_28;
  char *local_24;
  char *local_20;
  char *local_1c;
  short local_18;
  short local_16;
  short local_14;
  short local_12;
  size_t local_10;
  undefined4 local_c;
  
  local_2e = CurrentProgramId();
  puVar1 = (undefined1 *)PrimParPointer();
  local_2b = *puVar1;
  switch(local_2b) {
  case 0x10:
    local_28 = (char *)PrimParPointer();
    cMemoryFilename(local_2e,local_28,&DAT_0001b3e8,0x77,acStack_100 + 1);
    local_2a = 0;
    iVar3 = stat(acStack_100 + 1,&sStack_88);
    if (iVar3 == 0) {
      local_2a = 1;
    }
    puVar1 = (undefined1 *)PrimParPointer();
    *puVar1 = local_2a;
    break;
  case 0x11:
    local_28 = (char *)PrimParPointer();
    cMemoryFilename(local_2e,local_28,&DAT_0001b3e8,0x77,acStack_100 + 1);
    local_c = cMemoryFindSize(acStack_100 + 1,&local_378);
    puVar2 = (undefined4 *)PrimParPointer();
    *puVar2 = local_378;
    puVar2 = (undefined4 *)PrimParPointer();
    *puVar2 = local_c;
    break;
  case 0x12:
    local_28 = (char *)PrimParPointer();
    pcVar4 = (char *)PrimParPointer();
    local_29 = *pcVar4;
    local_24 = (char *)PrimParPointer();
    local_16 = _DAT_0002c79c;
    local_20 = (char *)PrimParPointer();
    local_14 = _DAT_0002c79c;
    local_1c = (char *)PrimParPointer();
    local_12 = _DAT_0002c79c;
    local_2a = local_29;
    FindName(local_28,acStack_176,acStack_1ed,acStack_264);
    local_29 = local_2a;
    if (-1 < local_16) {
      local_10 = strlen(acStack_176);
      local_10 = local_10 + 1;
      if (0 < (int)local_10) {
        local_24 = (char *)VmMemoryResize((int)local_16,local_10);
      }
      local_29 = (char)local_10;
    }
    snprintf(local_24,(int)local_29,"%s",acStack_176);
    local_29 = local_2a;
    if (-1 < local_14) {
      local_10 = strlen(acStack_1ed);
      local_10 = local_10 + 1;
      if (0 < (int)local_10) {
        local_20 = (char *)VmMemoryResize((int)local_14,local_10);
      }
      local_29 = (char)local_10;
    }
    snprintf(local_20,(int)local_29,"%s",acStack_1ed);
    local_29 = local_2a;
    if (-1 < local_12) {
      local_10 = strlen(acStack_264);
      local_10 = local_10 + 1;
      if (0 < (int)local_10) {
        local_1c = (char *)VmMemoryResize((int)local_12,local_10);
      }
      local_29 = (char)local_10;
    }
    snprintf(local_1c,(int)local_29,"%s",acStack_264);
    break;
  case 0x13:
    local_24 = (char *)PrimParPointer();
    local_20 = (char *)PrimParPointer();
    local_1c = (char *)PrimParPointer();
    pcVar4 = (char *)PrimParPointer();
    local_29 = *pcVar4;
    local_28 = (char *)PrimParPointer();
    local_18 = _DAT_0002c79c;
    pcVar4 = local_20;
    pcVar6 = local_1c;
    snprintf(acStack_100 + 1,0x77,"%s/%s%s",local_24,local_20,local_1c);
    if (-1 < local_18) {
      local_10 = strlen(acStack_100 + 1);
      local_10 = local_10 + 1;
      if (0 < (int)local_10) {
        local_28 = (char *)VmMemoryResize((int)local_18,local_10);
      }
      local_29 = (char)local_10;
    }
    snprintf(local_28,(int)local_29,"%s",acStack_100 + 1,pcVar4,pcVar6);
    break;
  case 0x14:
    local_2a = 0;
    local_28 = (char *)PrimParPointer();
    iVar3 = cMemoryCheckFilename(local_28,0,0,0);
    if (iVar3 == 0) {
      local_2a = 1;
    }
    puVar1 = (undefined1 *)PrimParPointer();
    *puVar1 = local_2a;
    break;
  case 0x15:
    local_20 = (char *)PrimParPointer();
    FindName(local_20,acStack_176,acStack_1ed,acStack_264);
    snprintf(acStack_372,0x10e,"tar -cz -f %s%s%s -C %s %s%s &> /dev/null",acStack_176,acStack_1ed,
             ".raf",acStack_176,acStack_1ed,acStack_264);
    system(acStack_372);
    sync();
    break;
  case 0x16:
    local_20 = (char *)PrimParPointer();
    FindName(local_20,acStack_176,acStack_1ed,acStack_264);
    snprintf(acStack_372,0x10e,"tar -xz -f %s%s%s -C %s &> /dev/null",acStack_176,acStack_1ed,".raf"
             ,acStack_176);
    system(acStack_372);
    sync();
    break;
  case 0x17:
    pcVar4 = (char *)PrimParPointer();
    local_29 = *pcVar4;
    local_28 = (char *)PrimParPointer();
    local_18 = _DAT_0002c79c;
    cMemoryGetResourcePath(local_2e,acStack_100 + 1,0x77);
    sVar5 = strlen(acStack_100 + 1);
    local_10 = sVar5;
    if ((0 < (int)sVar5) && (acStack_100[sVar5] == '/')) {
      local_10 = sVar5 - 1;
      acStack_100[sVar5] = '\0';
    }
    if (-1 < local_18) {
      local_10 = local_10 + 1;
      if (0 < (int)local_10) {
        local_28 = (char *)VmMemoryResize((int)local_18,local_10);
      }
      local_29 = (char)local_10;
    }
    if (local_28 != (char *)0x0) {
      snprintf(local_28,(int)local_29,"%s",acStack_100 + 1);
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_idiv @ 0001aac4  (24 bytes) */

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
                    /* WARNING: Could not recover jumptable at 0x0001ab0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(iVar2 * 0xc + 0x1ab14))();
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
/* .divsi3_nodiv0 @ 0001aacc  (520 bytes) */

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
                    /* WARNING: Could not recover jumptable at 0x0001ab0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(iVar2 * 0xc + 0x1ab14))();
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
/* __aeabi_idivmod @ 0001ace4  (32 bytes) */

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
/* __aeabi_drsub @ 0001ad04  (8 bytes) */

void __aeabi_drsub(undefined4 param_1,uint param_2)

{
  __aeabi_dadd(param_1,param_2 ^ 0x80000000);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_dsub @ 0001ad0c  (4 bytes) */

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
LAB_0001af80:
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
      if (0xffbfffff < uVar10 << 0x15) goto LAB_0001af80;
    }
LAB_0001ae28:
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
  if ((uVar12 & 0x100000) != 0) goto LAB_0001ae28;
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
      goto LAB_0001aea8;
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
LAB_0001aea8:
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
/* __aeabi_dadd @ 0001ad10  (684 bytes) */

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
LAB_0001af80:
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
      if (0xffbfffff < uVar9 << 0x15) goto LAB_0001af80;
    }
LAB_0001ae28:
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
  if ((uVar11 & 0x100000) != 0) goto LAB_0001ae28;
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
      goto LAB_0001aea8;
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
LAB_0001aea8:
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
/* __floatunsidf @ 0001afbc  (36 bytes) */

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
      goto LAB_0001aea8;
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
LAB_0001aea8:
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
/* __aeabi_i2d @ 0001afe0  (40 bytes) */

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
      goto LAB_0001aea8;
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
LAB_0001aea8:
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
/* __extendsfdf2 @ 0001b008  (64 bytes) */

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
      goto LAB_0001aea8;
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
LAB_0001aea8:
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
/* __aeabi_ul2d @ 0001b048  (20 bytes) */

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
LAB_0001ae28:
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
  if ((param_2 & 0x100000) != 0) goto LAB_0001ae28;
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
      goto LAB_0001aea8;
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
LAB_0001aea8:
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
/* __aeabi_l2d @ 0001b05c  (96 bytes) */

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
LAB_0001ae28:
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
  if ((uVar4 & 0x100000) != 0) goto LAB_0001ae28;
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
      goto LAB_0001aea8;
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
LAB_0001aea8:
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
/* __aeabi_frsub @ 0001b0bc  (8 bytes) */

void __aeabi_frsub(uint param_1)

{
  __addsf3(param_1 ^ 0x80000000);
  return;
}



/* ---------------------------------------------------------------- */
/* __aeabi_fsub @ 0001b0c4  (4 bytes) */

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
LAB_0001b228:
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
      if (0xfd < uVar7) goto LAB_0001b228;
    }
  }
  uVar4 = uVar4 + uVar8 * 0x800000 + (uint)(0x7fffffff < uVar5);
  if (uVar5 == 0x80000000) {
    uVar4 = uVar4 & 0xfffffffe;
  }
  return uVar4 | param_1;
}



/* ---------------------------------------------------------------- */
/* __addsf3 @ 0001b0c8  (400 bytes) */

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
LAB_0001b228:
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
      if (0xfd < uVar7) goto LAB_0001b228;
    }
  }
  uVar4 = uVar4 + uVar8 * 0x800000 + (uint)(0x7fffffff < uVar6);
  if (uVar6 == 0x80000000) {
    uVar4 = uVar4 & 0xfffffffe;
  }
  return uVar4 | param_1;
}



/* ---------------------------------------------------------------- */
/* __floatunsisf @ 0001b258  (8 bytes) */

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
/* __aeabi_i2f @ 0001b260  (32 bytes) */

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
/* __floatundisf @ 0001b280  (16 bytes) */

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
/* __floatdisf @ 0001b290  (124 bytes) */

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
/* __aeabi_ldiv0 @ 0001b30c  (16 bytes) */

void __aeabi_ldiv0(void)

{
  raise(8);
  return;
}



/* ---------------------------------------------------------------- */
/* stat @ 0001b31c  (28 bytes) */

int stat(char *__file,stat *__buf)

{
  int iVar1;
  
  iVar1 = __xstat(3,__file,__buf);
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* _fini @ 0001b32c  (8 bytes) */

void _fini(void)

{
  return;
}



