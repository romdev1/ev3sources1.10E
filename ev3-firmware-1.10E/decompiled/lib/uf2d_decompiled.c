/* uf2d : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00008000 */

/* ---------------------------------------------------------------- */
/* _DT_INIT @ 0000899c  (12 bytes) */

void _DT_INIT(void)

{
  FUN_00008c04();
  return;
}



/* ---------------------------------------------------------------- */
/* entry @ 00008bcc  (44 bytes) */

void processEntry entry(undefined4 param_1,undefined4 param_2,undefined1 param_3)

{
  __libc_start_main(FUN_00009340,param_2,&param_3,FUN_0000aaa8,&DAT_0000aaa4,param_1);
                    /* WARNING: Subroutine does not return */
  abort();
}



/* ---------------------------------------------------------------- */
/* FUN_00008c04 @ 00008c04  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x00008c18) */

void FUN_00008c04(void)

{
  __gmon_start__();
  return;
}



/* ---------------------------------------------------------------- */
/* _FINI_0 @ 00008c28  (24 bytes) */

void _FINI_0(void)

{
  if (DAT_000133a8 == '\0') {
    DAT_000133a8 = '\x01';
  }
  return;
}



/* ---------------------------------------------------------------- */
/* _INIT_0 @ 00008c44  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x00008c64) */

void _INIT_0(void)

{
  if (DAT_00013180 == 0) {
    return;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00008c74 @ 00008c74  (72 bytes) */

undefined8 FUN_00008c74(uint param_1,uint param_2)

{
  return CONCAT44(param_1 >> 0x18 | param_1 << 0x18 | (param_1 & 0xff0000) >> 8 |
                  (param_1 & 0xff00) << 8,
                  param_2 >> 0x18 | param_2 << 0x18 | (param_2 & 0xff0000) >> 8 |
                  (param_2 & 0xff00) << 8);
}



/* ---------------------------------------------------------------- */
/* FUN_00008cbc @ 00008cbc  (60 bytes) */

void FUN_00008cbc(int param_1)

{
  int __fd;
  char *__buf;
  
  __fd = open("/sys/devices/platform/musb_hdrc/gadget/lun0/active",1);
  __buf = "1";
  if (param_1 == 0) {
    __buf = "0";
  }
  write(__fd,__buf,1);
  close(__fd);
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00008d04 @ 00008d04  (144 bytes) */

void FUN_00008d04(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  size_t __n;
  int __fd;
  char *__fmt;
  char *local_2c;
  char *local_28;
  undefined4 *local_24;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  local_24 = &uStack_c;
  uStack_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  vasprintf(&local_28,param_1,local_24);
  if (*local_28 == '<') {
    __fmt = "%s\n";
  }
  else {
    __fmt = "<6>%s\n";
  }
  asprintf(&local_2c,__fmt);
  __n = strlen(local_2c);
  __fd = open("/dev/kmsg",1);
  write(__fd,local_2c,__n);
  close(__fd);
  free(local_28);
  free(local_2c);
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00008da0 @ 00008da0  (72 bytes) */

void FUN_00008da0(ulong param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  
  iVar1 = ioctl(DAT_00013908,param_1,param_2);
  if (iVar1 < 0) {
    piVar2 = __errno_location();
    pcVar3 = strerror(*piVar2);
    FUN_00008d04("<4>ioctl(%ud) failed [%s]",param_1,pcVar3);
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00008df0 @ 00008df0  (72 bytes) */

void FUN_00008df0(void)

{
  close(DAT_000138d4);
  FUN_00008da0(0xab00,DAT_000138d8);
  FUN_00008da0(0xab03,0);
  FUN_00008da0(0xab05,0);
  FUN_00008da0(0xab04,0);
                    /* WARNING: Subroutine does not return */
  exit(0);
}



/* ---------------------------------------------------------------- */
/* FUN_00008e48 @ 00008e48  (84 bytes) */

void FUN_00008e48(int param_1,void *param_2,size_t param_3)

{
  ssize_t sVar1;
  
  while( true ) {
    if (param_3 == 0) {
      return;
    }
    sVar1 = write(param_1,param_2,param_3);
    if (sVar1 < 0) break;
    param_2 = (void *)((int)param_2 + sVar1);
    param_3 = param_3 - sVar1;
  }
  FUN_00008d04("<4>write failed on fd:%d",param_1);
                    /* WARNING: Subroutine does not return */
  exit(1);
}



/* ---------------------------------------------------------------- */
/* FUN_00008ea0 @ 00008ea0  (120 bytes) */

void FUN_00008ea0(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 auStack_218 [129];
  
  FUN_00008d04("read @%d len=%d",param_1,param_2);
  uVar2 = 0x10;
  DAT_000138fc = 0;
  puVar1 = &DAT_000138f8;
  iVar3 = 0;
  while( true ) {
    FUN_00008e48(DAT_000138d0,puVar1,uVar2);
    if (param_2 <= iVar3) break;
    FUN_0000a7dc(iVar3 + param_1,auStack_218);
    uVar2 = 0x200;
    puVar1 = auStack_218;
    iVar3 = iVar3 + 1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00008f24 @ 00008f24  (84 bytes) */

void FUN_00008f24(int param_1,void *param_2,size_t param_3)

{
  ssize_t sVar1;
  
  while( true ) {
    if (param_3 == 0) {
      return;
    }
    sVar1 = read(param_1,param_2,param_3);
    if (sVar1 < 0) break;
    param_2 = (void *)((int)param_2 + sVar1);
    param_3 = param_3 - sVar1;
  }
  FUN_00008d04("<4>read failed on fd:%d",param_1);
                    /* WARNING: Subroutine does not return */
  exit(1);
}



/* ---------------------------------------------------------------- */
/* FUN_00008f7c @ 00008f7c  (124 bytes) */

void FUN_00008f7c(int param_1,int param_2)

{
  int iVar1;
  undefined1 auStack_218 [516];
  
  FUN_00008d04("write @%d len=%d",param_1,param_2);
  for (iVar1 = 0; iVar1 < param_2; iVar1 = iVar1 + 1) {
    FUN_00008f24(DAT_000138d0,auStack_218);
    FUN_00009cb8(iVar1 + param_1,auStack_218);
  }
  DAT_000138fc = 0;
  FUN_00008e48(DAT_000138d0,&DAT_000138f8,0x10);
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00009004 @ 00009004  (728 bytes) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00009004(void)

{
  int iVar1;
  char *pcVar2;
  __pid_t _Var3;
  ssize_t sVar4;
  int *piVar5;
  char *pcVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  ulonglong uVar10;
  
  FUN_0000a3a8();
  iVar1 = socketpair(1,1,0,&DAT_000138d4);
  if (iVar1 < 0) {
    pcVar2 = "err >= 0";
    uVar7 = 0x80;
  }
  else {
    DAT_00013908 = open(DAT_0001333c,2);
    if (DAT_00013908 < 0) {
      pcVar2 = "nbd >= 0";
      uVar7 = 0x83;
    }
    else {
      FUN_00008da0(0x1261,0);
      FUN_00008da0(0xab01,0x200);
      FUN_00008da0(0xab07,65000);
      FUN_00008da0(0xab04,0);
      _Var3 = fork();
      if (_Var3 == 0) {
        FUN_00008df0();
      }
      iVar1 = open(DAT_0001333c,0);
      if (iVar1 != -1) {
        close(iVar1);
        close(DAT_000138d8);
        DAT_000138d0 = DAT_000138d4;
        DAT_000138fc = 0;
        DAT_000138f8 = 0x98664467;
LAB_000090fc:
        do {
          sVar4 = read(DAT_000138d0,&DAT_000138dc,0x1c);
          if (sVar4 < 0) {
            piVar5 = __errno_location();
            pcVar2 = strerror(*piVar5);
            pcVar6 = "<4>nbd read err %s";
LAB_000092d0:
            FUN_00008d04(pcVar6,pcVar2);
                    /* WARNING: Subroutine does not return */
            exit(1);
          }
          if (sVar4 == 0) {
            return;
          }
          if (sVar4 != 0x1c) {
            pcVar2 = "nread == sizeof(request)";
            uVar7 = 0xa0;
            goto LAB_00009060;
          }
          memcpy(&DAT_00013900,&DAT_000138e4,8);
          DAT_000138fc = 0;
          if (_DAT_000138dc != 0x13956025) {
            pcVar2 = 
            "request.magic == (__extension__ ({ register unsigned int __bsx = (0x25609513); ((((__bsx) & 0xff000000u) >> 24) | (((__bsx) & 0x00ff0000u) >> 8) | (((__bsx) & 0x0000ff00u) << 8) | (((__bsx) & 0x000000ffu) << 24)); }))"
            ;
            uVar7 = 0xa4;
            goto LAB_00009060;
          }
          uVar7 = uRam000138f4 >> 0x18 | uRam000138f4 << 0x18 | (uRam000138f4 & 0xff0000) >> 8;
          uVar9 = uRam000138f4 & 0xff00;
          if ((uVar7 & 0x1ff) != 0) {
            pcVar2 = "(len & 511) == 0";
            uVar7 = 0xa7;
            goto LAB_00009060;
          }
          uVar10 = FUN_00008c74(uRam000138ec,uRam000138f0);
          if ((uVar10 & 0x1ff) != 0) {
            pcVar2 = "(from & 511) == 0";
            uVar7 = 0xaa;
            goto LAB_00009060;
          }
          pcVar2 = (char *)(uRam000138e0 >> 0x18 | uRam000138e0 << 0x18 |
                            (uRam000138e0 & 0xff0000) >> 8 | (uRam000138e0 & 0xff00) << 8);
          uVar8 = (uint)uVar10 >> 9 | (int)(uVar10 >> 0x20) << 0x17;
          uVar7 = (uVar7 | uVar9 << 8) >> 9;
          if (pcVar2 == (char *)0x1) {
            FUN_00008f7c(uVar8,uVar7);
            goto LAB_000090fc;
          }
          if (pcVar2 != (char *)0x0) {
            if (pcVar2 == (char *)0x2) {
              return;
            }
            pcVar6 = "<4>invalid cmd: %d";
            goto LAB_000092d0;
          }
          FUN_00008ea0(uVar8,uVar7);
        } while( true );
      }
      pcVar2 = "fd != -1";
      uVar7 = 0x8e;
    }
  }
LAB_00009060:
                    /* WARNING: Subroutine does not return */
  __assert_fail(pcVar2,"main.c",uVar7,"runNBD");
}



/* ---------------------------------------------------------------- */
/* FUN_00009340 @ 00009340  (204 bytes) */

longlong FUN_00009340(uint param_1,uint param_2,undefined4 param_3)

{
  __pid_t __pid;
  int iVar1;
  uint uVar2;
  uint local_14;
  undefined4 uStack_10;
  
  local_14 = param_2;
  uStack_10 = param_3;
  daemon(0,1);
  if (1 < (int)param_1) {
    DAT_0001333c = *(undefined4 *)(param_2 + 4);
  }
  while (__pid = fork(), __pid != 0) {
    sleep(1);
    FUN_00008cbc(1);
    local_14 = 0;
    waitpid(__pid,(int *)&local_14,0);
    FUN_00008cbc(0);
    iVar1 = -1;
    if (((local_14 & 0x7f) == 0) && ((local_14 & 0xff00) == 0)) {
      uVar2 = 2;
    }
    else {
      uVar2 = local_14 & 0x7f;
      if ((local_14 & 0x7f) == 0) {
        iVar1 = (int)(local_14 & 0xff00) >> 8;
      }
      if ((int)((uVar2 + 1) * 0x1000000) >> 0x19 < 1) {
        uVar2 = 0xffffffff;
      }
      FUN_00008d04("abnormal child return, %d, exit: %d, signal: %d",__pid,iVar1,uVar2);
      uVar2 = 5;
    }
    sleep(uVar2);
  }
  FUN_00009004();
  return (ulonglong)param_1 << 0x20;
}



/* ---------------------------------------------------------------- */
/* FUN_00009444 @ 00009444  (36 bytes) */

void FUN_00009444(int param_1)

{
  int iVar1;
  
  for (iVar1 = 0; *(char *)(param_1 + iVar1) != '\0' && *(char *)(param_1 + iVar1) != '.';
      iVar1 = iVar1 + 1) {
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00009468 @ 00009468  (68 bytes) */

undefined4 FUN_00009468(int param_1,int param_2)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  
  iVar3 = 0;
  while ((cVar2 = *(char *)(param_1 + iVar3), cVar2 != '.' && cVar2 != '\0' ||
         (*(char *)(param_2 + iVar3) != '.' && *(char *)(param_2 + iVar3) != '\0'))) {
    pcVar1 = (char *)(param_2 + iVar3);
    iVar3 = iVar3 + 1;
    if (cVar2 != *pcVar1) {
      return 0;
    }
  }
  return 1;
}



/* ---------------------------------------------------------------- */
/* FUN_0000959c @ 0000959c  (92 bytes) */

void FUN_0000959c(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  
  for (iVar2 = 0; iVar2 < param_3; iVar2 = iVar2 + 1) {
    if (param_1 == (char *)0x0) {
      param_2[1] = -1;
      *param_2 = -1;
    }
    else {
      cVar1 = *param_1;
      param_2[1] = '\0';
      *param_2 = cVar1;
      cVar1 = *param_1;
      param_1 = param_1 + 1;
      if (cVar1 == '\0') {
        param_1 = (char *)0x0;
      }
    }
    param_2 = param_2 + 2;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_000095f8 @ 000095f8  (48 bytes) */

uint FUN_000095f8(int param_1)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  iVar2 = 0;
  do {
    pbVar1 = (byte *)(param_1 + iVar2);
    iVar2 = iVar2 + 1;
    uVar3 = ((uint)*pbVar1 + (uVar3 >> 1) & 0xff) + uVar3 * 0x80 & 0xff;
  } while (iVar2 != 0xb);
  return uVar3;
}



/* ---------------------------------------------------------------- */
/* FUN_00009628 @ 00009628  (136 bytes) */

void FUN_00009628(undefined4 *param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  
  DAT_00013340 = (int *)(param_1[1] + (int)DAT_00013340);
  piVar2 = DAT_00013340;
  if (DAT_0001390c != (undefined4 *)0x0) {
    piVar2 = (int *)&DAT_00013a40;
  }
  iVar1 = param_1[0x14];
  if (DAT_0001390c != (undefined4 *)0x0) {
    *(undefined4 **)(*piVar2 + 100) = param_1;
  }
  else {
    DAT_0001390c = param_1;
  }
  DAT_00013a40 = param_1;
  if (iVar1 != 0) {
    if (iVar1 < *(int *)(param_2 + 0x10)) {
      *(int *)(param_2 + 0x10) = iVar1;
    }
    else {
      *(int *)(param_2 + 0x10) = *(int *)(param_2 + 0x10);
    }
  }
  iVar1 = *(int *)(param_2 + 0x14);
  param_1[0x1b] = param_2;
  if (iVar1 < (int)param_1[0x12]) {
    *(undefined4 *)(param_2 + 0x14) = param_1[0x12];
  }
  else {
    *(int *)(param_2 + 0x14) = iVar1;
  }
  FUN_00008d04("add cluster: flags=%d size=%d numcl=%d",*param_1,param_1[0xd],param_1[1]);
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_000096c0 @ 000096c0  (76 bytes) */

bool FUN_000096c0(int param_1)

{
  uint uVar1;
  char *pcVar2;
  
  if (param_1 == 0) {
    return false;
  }
  uVar1 = param_1 - 0x41U;
  if (0x19 < param_1 - 0x41U) {
    uVar1 = param_1 - 0x61;
  }
  if ((uVar1 < 0x1a) || (param_1 - 0x30U < 10)) {
    return true;
  }
  pcVar2 = strchr("_-",param_1);
  return pcVar2 != (char *)0x0;
}



/* ---------------------------------------------------------------- */
/* FUN_00009710 @ 00009710  (212 bytes) */

void FUN_00009710(undefined4 *param_1)

{
  int iVar1;
  size_t __n;
  char *__s1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  char acStack_2c [20];
  
  puVar3 = param_1;
LAB_000097d4:
  if (puVar3 == (undefined4 *)0x0) {
    return;
  }
  iVar4 = 1;
  do {
    puVar2 = param_1;
    while( true ) {
      __s1 = (char *)(puVar2 + 8);
      if (puVar2 == (undefined4 *)0x0 || puVar2 == puVar3) {
        iVar4 = puVar3[7];
        if (iVar4 != 0) {
          __s1 = (char *)(iVar4 + 0x70);
        }
        if (iVar4 == 0) {
          __s1 = "(no data)";
        }
        FUN_00008d04("setname: %s [%s] cl=%s @ %d sz=%d dents=%d",puVar3 + 0xb,puVar3 + 8,__s1,
                     *puVar3,puVar3[2],puVar3[3]);
        puVar3 = (undefined4 *)puVar3[6];
        goto LAB_000097d4;
      }
      iVar1 = strcmp(__s1,(char *)(puVar3 + 8));
      if (iVar1 == 0) break;
      puVar2 = (undefined4 *)puVar2[6];
    }
    sprintf(acStack_2c,"~%d",iVar4);
    __n = strlen(acStack_2c);
    iVar4 = iVar4 + 1;
    memcpy((void *)((int)puVar3 + (0x28 - __n)),acStack_2c,__n);
  } while( true );
}



/* ---------------------------------------------------------------- */
/* FUN_000097f0 @ 000097f0  (168 bytes) */

void FUN_000097f0(void)

{
  int __fd;
  size_t sVar1;
  undefined1 local_418;
  undefined1 local_417;
  char acStack_40b [1015];
  
  memset(&local_418,0,0x400);
  __fd = open("/dev/lms_usbdev",2);
  memcpy(&local_418,&DAT_00013344,0xd);
  strcpy(acStack_40b,&DAT_00013914);
  sVar1 = strlen(&DAT_00013914);
  memcpy(acStack_40b + sVar1,&DAT_00013351,8);
  local_417 = (undefined1)(sVar1 + 0x13 >> 8);
  local_418 = (undefined1)(sVar1 + 0x13);
  ioctl(__fd,0x4400746c,&local_418);
  close(__fd);
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_000098cc @ 000098cc  (96 bytes) */

void FUN_000098cc(void)

{
  int __fd;
  undefined1 auStack_410 [1028];
  
  memset(auStack_410,0,0x400);
  memcpy(auStack_410,&DAT_00013359,7);
  __fd = open("/dev/lms_usbdev",2);
  ioctl(__fd,0x4400746c,auStack_410);
  close(__fd);
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00009938 @ 00009938  (40 bytes) */

void * FUN_00009938(int param_1)

{
  void *__s;
  
  __s = malloc(param_1 + 0x71U);
  memset(__s,0,param_1 + 0x71U);
  return __s;
}



/* ---------------------------------------------------------------- */
/* FUN_00009960 @ 00009960  (148 bytes) */

void FUN_00009960(int param_1,byte *param_2,int param_3)

{
  int iVar1;
  __int32_t **pp_Var2;
  undefined1 uVar3;
  uint uVar4;
  int iVar5;
  
  for (iVar5 = 0; iVar5 < param_3; iVar5 = iVar5 + 1) {
    uVar4 = (uint)*param_2;
    iVar1 = FUN_000096c0(uVar4);
    if (iVar1 == 0) {
      if (uVar4 == 0x2e) {
        param_2 = &DAT_0000ab70;
      }
      if (*param_2 == 0) {
        uVar3 = 0x20;
      }
      else {
        uVar3 = 0x5f;
      }
      *(undefined1 *)(param_1 + iVar5) = uVar3;
      while ((*param_2 != 0 && (iVar1 = FUN_000096c0(), iVar1 == 0))) {
        param_2 = param_2 + 1;
      }
    }
    else {
      pp_Var2 = __ctype_toupper_loc();
      param_2 = param_2 + 1;
      *(char *)(param_1 + iVar5) = (char)(*pp_Var2)[uVar4];
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_000099f8 @ 000099f8  (172 bytes) */

undefined4 * FUN_000099f8(char *param_1)

{
  char cVar1;
  size_t sVar2;
  undefined4 *__s;
  int iVar3;
  
  sVar2 = strlen(param_1);
  __s = malloc(sVar2 + 0x2d);
  memset(__s,0,sVar2 + 0x2d);
  *__s = DAT_00013340;
  __s[6] = 0;
  sVar2 = strlen(param_1);
  iVar3 = FUN_0000a888(sVar2 + 0xd,0xd);
  __s[3] = iVar3 + 1;
  strcpy((char *)(__s + 0xb),param_1);
  FUN_00009960(__s + 8,param_1,8);
  for (; cVar1 = *param_1, cVar1 != '\0' && cVar1 != '.'; param_1 = param_1 + 1) {
  }
  if (cVar1 == '.') {
    param_1 = param_1 + 1;
  }
  else {
    param_1 = "";
  }
  FUN_00009960(__s + 10,param_1,3);
  return __s;
}



/* ---------------------------------------------------------------- */
/* FUN_00009aac @ 00009aac  (156 bytes) */

void FUN_00009aac(undefined4 param_1,char *param_2,int param_3)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  time_t tVar4;
  
  iVar1 = FUN_000099f8();
  *(int *)(iVar1 + 8) = param_3;
  *(int *)(iVar1 + 0x18) = DAT_00013910;
  DAT_00013910 = iVar1;
  strlen(param_2);
  puVar2 = (undefined4 *)FUN_00009938();
  iVar3 = FUN_0000ab14(param_2,puVar2 + 2);
  if (iVar3 < 0) {
    tVar4 = time((time_t *)0x0);
    puVar2[0x12] = tVar4;
    puVar2[0x14] = tVar4;
  }
  *puVar2 = 0x10;
  strcpy((char *)(puVar2 + 0x1c),param_2);
  iVar3 = param_3 + 0xff;
  if (param_3 + 0xff < 0) {
    iVar3 = param_3 + 0x1fe;
  }
  puVar2[1] = iVar3 >> 8;
  puVar2[0xd] = param_3;
  FUN_00009628(puVar2,iVar1);
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_00009b4c @ 00009b4c  (160 bytes) */

int FUN_00009b4c(undefined4 param_1,char *param_2)

{
  int iVar1;
  size_t sVar2;
  undefined4 *puVar3;
  time_t tVar4;
  
  iVar1 = FUN_000099f8();
  *(int *)(iVar1 + 0x18) = DAT_00013910;
  DAT_00013910 = iVar1;
  sVar2 = strlen(param_2);
  *(size_t *)(iVar1 + 8) = sVar2;
  if (0 < (int)sVar2) {
    if (0x200 < (int)sVar2) {
                    /* WARNING: Subroutine does not return */
      __assert_fail("sz <= 512","fat.c",0x168,"addRootText");
    }
    puVar3 = (undefined4 *)FUN_00009938();
    tVar4 = time((time_t *)0x0);
    *puVar3 = 1;
    puVar3[0x12] = tVar4;
    puVar3[0x14] = tVar4;
    strcpy((char *)(puVar3 + 0x1c),param_2);
    puVar3[0xd] = sVar2;
    puVar3[1] = 1;
    FUN_00009628(puVar3,iVar1);
  }
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* FUN_00009bfc @ 00009bfc  (172 bytes) */

undefined1 * FUN_00009bfc(int param_1)

{
  undefined4 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *__src;
  
  iVar4 = 0;
  do {
    cVar2 = *(char *)(param_1 + iVar4);
    __src = (char *)(param_1 + iVar4);
    if (cVar2 == '\0' || cVar2 == '/') {
      (&DAT_000133ac)[iVar4] = 0;
      goto LAB_00009c38;
    }
    (&DAT_000133ac)[iVar4] = cVar2;
    iVar4 = iVar4 + 1;
  } while (iVar4 != 300);
  __src = "";
LAB_00009c38:
  iVar5 = 0;
  iVar4 = 0;
  while( true ) {
    puVar1 = (undefined4 *)((int)&DAT_00013360 + iVar4);
    iVar4 = iVar4 + 0xc;
    if ((char *)*puVar1 == (char *)0x0) {
      return (undefined1 *)0x0;
    }
    iVar3 = strcmp((char *)*puVar1,&DAT_000133ac);
    if (iVar3 == 0) break;
    iVar5 = iVar5 + 1;
  }
  strcpy(&DAT_000133ac,(char *)(&DAT_00013364)[iVar5 * 3]);
  strcat(&DAT_000133ac,__src);
  DAT_00013a44 = (&DAT_00013368)[iVar5 * 3];
  return &DAT_000133ac;
}



/* ---------------------------------------------------------------- */
/* FUN_00009cb8 @ 00009cb8  (852 bytes) */

void FUN_00009cb8(undefined4 param_1,int *param_2)

{
  uint uVar1;
  size_t sVar2;
  char *pcVar3;
  char *pcVar4;
  size_t sVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  uint uVar9;
  char *__s;
  char *pcVar10;
  bool bVar11;
  char acStack_30 [4];
  undefined1 *local_2c;
  
  if ((*param_2 == 0x20da6d81) && (param_2[1] == 0x747e09d4)) {
    FUN_00008d04("restart req, #wr=%d",DAT_000134d8);
    if (DAT_000134d8 != 0) {
                    /* WARNING: Subroutine does not return */
      exit(0);
    }
    return;
  }
  DAT_000134d8 = DAT_000134d8 + 1;
  if ((*param_2 == 0xa324655) && (param_2[1] == -0x61a2aea9)) {
    bVar11 = param_2[0x7f] == 0xab16f30;
  }
  else {
    bVar11 = false;
  }
  if (!bVar11) {
    return;
  }
  sVar2 = 0;
  *(undefined1 *)((int)param_2 + 0x1fb) = 0;
  pcVar10 = (char *)((int)param_2 + param_2[4] + 0x20U);
  if ((uint)param_2[4] < 0x1d3) {
    sVar2 = strlen(pcVar10);
  }
  if (((((param_2[2] & 0x1000U) == 0) || (0x4000000 < (uint)param_2[7])) ||
      ((int)sVar2 < 1 || (uint)param_2[7] <= (uint)param_2[3])) || (0x96 < (int)sVar2))
  goto LAB_00009f34;
  pcVar3 = strchr(pcVar10,0x2f);
  pcVar4 = strrchr(pcVar10,0x2f);
  __s = pcVar10;
  if (pcVar4 != (char *)0x0) {
    __s = pcVar4 + 1;
  }
  local_2c = acStack_30;
  sVar2 = strlen(__s);
  sVar5 = strlen(DAT_00013364);
  iVar6 = -(sVar2 + sVar5 + 0x10 & 0xfffffff8);
  sprintf(acStack_30 + iVar6,"%s/%s",DAT_00013364,__s);
  pcVar4 = acStack_30 + iVar6;
  if (((pcVar3 != (char *)0x0) && (pcVar4 = acStack_30 + iVar6, __s == pcVar3 + 1)) &&
     (pcVar10 = (char *)FUN_00009bfc(pcVar10), pcVar4 = acStack_30 + iVar6, pcVar10 != (char *)0x0))
  {
    pcVar4 = pcVar10;
  }
  pcVar10 = strrchr(pcVar4,0x2f);
  *pcVar10 = '\0';
  mkdir(pcVar4,0x1ff);
  *pcVar10 = '/';
  iVar6 = open(pcVar4,0x41,0x1ff);
  if (iVar6 < 0) {
    piVar7 = __errno_location();
    if (*piVar7 != 0x1a) goto LAB_00009f34;
    unlink(pcVar4);
    iVar6 = open(pcVar4,0x41,0x1ff);
    if (iVar6 < 0) goto LAB_00009f34;
  }
  ftruncate(iVar6,param_2[7]);
  lseek(iVar6,param_2[3],0);
  write(iVar6,param_2 + 8,param_2[4]);
  close(iVar6);
  sVar2 = strlen(pcVar4);
  if ((4 < sVar2) && (iVar6 = strcmp(pcVar4 + (sVar2 - 4),".rbf"), iVar6 == 0)) {
    strcpy(&DAT_00013914,pcVar4);
  }
LAB_00009f34:
  uVar9 = param_2[6];
  if (uVar9 != 0) {
    if (DAT_000134dc != uVar9) {
      if ((uVar9 < 8000) && (DAT_000134dc == 0)) {
        DAT_000134dc = uVar9;
      }
      else {
        DAT_000134dc = 0xffffffff;
      }
    }
    uVar9 = DAT_000134dc;
    uVar8 = param_2[5];
    if (uVar8 < 8000) {
      uVar1 = 1 << (uVar8 & 7);
      if ((uVar1 & 0xff & (uint)(byte)(&DAT_000134e4)[uVar8 >> 3]) == 0) {
        DAT_000134e0 = DAT_000134e0 + 1;
        (&DAT_000134e4)[uVar8 >> 3] = (byte)uVar1 | (&DAT_000134e4)[uVar8 >> 3];
        FUN_00008d04("write %d/%d #%d",DAT_000134e0,uVar9,uVar8);
      }
      if (DAT_000134dc <= DAT_000134e0) {
        if (DAT_00013914 != '\0') {
          FUN_000098cc();
        }
        __sysv_signal(0xe,(__sighandler_t)&DAT_000098a8);
        alarm(1);
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_0000a048 @ 0000a048  (312 bytes) */

uint * FUN_0000a048(char *param_1)

{
  char *__name;
  DIR *__dirp;
  dirent *pdVar1;
  size_t sVar2;
  size_t sVar3;
  uint *__ptr;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint *param0;
  uint *puVar7;
  
  __name = (char *)FUN_00009bfc();
  __dirp = opendir(__name);
  if (__dirp == (DIR *)0x0) {
    puVar7 = (uint *)0x0;
  }
  else {
    puVar7 = (uint *)0x0;
    while (pdVar1 = readdir(__dirp), pdVar1 != (dirent *)0x0) {
      sVar2 = strlen(param_1);
      sVar3 = strlen(pdVar1->d_name);
      __ptr = (uint *)FUN_00009938(sVar2 + sVar3 + 1);
      param0 = __ptr + 0x1c;
      *__ptr = DAT_00013a44;
      __ptr[0x18] = (uint)puVar7;
      sprintf((char *)param0,"%s/%s",param_1,pdVar1->d_name);
      uVar4 = FUN_00009bfc(param0);
      iVar5 = FUN_0000ab14(uVar4,__ptr + 2);
      if (iVar5 < 0) {
                    /* WARNING: Subroutine does not return */
        __assert_fail("err >= 0","fat.c",0x10c,"readDir");
      }
      if (((__ptr[6] & 0xf000) == 0x8000) && (sVar2 = strlen((char *)param0), sVar2 < 0x96)) {
        uVar6 = __ptr[0xd];
        if ((*__ptr & 0x10) == 0) {
          iVar5 = uVar6 + 0xff;
          if ((int)(uVar6 + 0xff) < 0) {
            iVar5 = uVar6 + 0x1fe;
          }
          uVar6 = iVar5 >> 8;
        }
        else {
          iVar5 = uVar6 + 0x1ff;
          if ((int)(uVar6 + 0x1ff) < 0) {
            iVar5 = uVar6 + 0x3fe;
          }
          uVar6 = iVar5 >> 9;
        }
        __ptr[1] = uVar6;
        puVar7 = __ptr;
      }
      else {
        free(__ptr);
      }
    }
    closedir(__dirp);
  }
  return puVar7;
}



/* ---------------------------------------------------------------- */
/* FUN_0000a194 @ 0000a194  (520 bytes) */

void FUN_0000a194(undefined4 param_1)

{
  uint *puVar1;
  char *pcVar2;
  size_t __n;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  undefined4 local_38;
  uint *local_34;
  undefined1 *local_30;
  int local_2c;
  
  iVar9 = 0;
  local_2c = 0;
  local_38 = param_1;
  puVar1 = (uint *)FUN_0000a048();
  iVar10 = 0;
  iVar8 = 0;
  puVar11 = &local_38;
  for (; puVar1 != (uint *)0x0; puVar1 = (uint *)puVar1[0x18]) {
    iVar3 = iVar8;
    local_30 = (undefined1 *)puVar11;
    if ((puVar1[0x19] == 0) && (puVar1 != DAT_00013a40)) {
      local_34 = puVar1 + 0x1c;
      pcVar2 = strchr((char *)local_34,0x2f);
      pcVar2 = pcVar2 + 1;
      __n = FUN_00009444(pcVar2);
      iVar3 = -(__n + 0x12 & 0xfffffff8);
      if ((*puVar1 & 2) != 0) {
        memcpy((undefined1 *)((int)puVar11 + iVar3),pcVar2,__n);
        strcpy((char *)((int)puVar11 + __n + iVar3),".uf2");
        pcVar2 = (char *)((int)puVar11 + iVar3);
      }
      iVar3 = FUN_000099f8(pcVar2);
      if ((*puVar1 & 2) == 0) {
        uVar5 = puVar1[0xd];
      }
      else {
        uVar5 = puVar1[1] << 9;
      }
      *(uint *)(iVar3 + 8) = uVar5;
      *(int *)(iVar3 + 0x18) = iVar8;
      *(uint **)(iVar3 + 0x1c) = puVar1;
      iVar8 = *(int *)(iVar3 + 0xc);
      FUN_00009628(puVar1,iVar3);
      if ((*puVar1 & 2) != 0) {
        for (puVar7 = (uint *)puVar1[0x18]; puVar7 != (uint *)0x0; puVar7 = (uint *)puVar7[0x18]) {
          iVar4 = FUN_00009468(local_34,puVar7 + 0x1c);
          if (iVar4 != 0) {
            *puVar7 = *puVar7 | 8;
            *(uint *)(iVar3 + 8) = *(int *)(iVar3 + 8) + puVar7[1] * 0x200;
            FUN_00009628(puVar7,iVar3);
          }
        }
      }
      iVar6 = *(int *)(iVar3 + 0x14);
      iVar4 = *(int *)(iVar3 + 0x10);
      if (iVar10 == 0) {
        iVar10 = iVar6;
        local_2c = iVar4;
      }
      else {
        if (iVar10 < iVar6) {
          iVar10 = iVar6;
        }
        if (iVar4 <= local_2c) {
          local_2c = iVar4;
        }
      }
      iVar9 = iVar9 + iVar8;
    }
    iVar8 = iVar3;
    puVar11 = (undefined4 *)local_30;
  }
  if (iVar9 != 0) {
    FUN_00009710(iVar8);
    iVar3 = FUN_000099f8(local_38);
    iVar4 = FUN_00009938(0);
    iVar6 = iVar9 + 0x10;
    if (iVar6 < 0) {
      iVar6 = iVar9 + 0x1f;
    }
    *(int *)(iVar4 + 4) = iVar6 >> 4;
    *(int *)(iVar4 + 0x68) = iVar8;
    *(int *)(iVar3 + 0x1c) = iVar4;
    FUN_00009628(iVar4,iVar3);
    *(undefined1 *)(iVar3 + 4) = 0x10;
    **(undefined4 **)(iVar3 + 0x1c) = 4;
    *(int *)(iVar3 + 0x18) = DAT_00013910;
    *(int *)(iVar3 + 0x14) = iVar10;
    DAT_00013910 = iVar3;
    *(int *)(iVar3 + 0x10) = local_2c;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_0000a3a8 @ 0000a3a8  (120 bytes) */

void FUN_0000a3a8(void)

{
  int *piVar1;
  int iVar2;
  
  FUN_00009b4c("info_uf2.txt",
               "UF2 Bootloader v0.1.0 F\r\nModel: Mindstorms EV3\r\nBoard-ID: LEGO-EV3-v0\r\n");
  FUN_00009b4c("index.html",
               "<!doctype html>\n<html><body><script>\nlocation.replace(\"https://makecode.com/lego\");\n</script></body></html>\n"
              );
  FUN_00009aac("dmesg.txt","/tmp/dmesg.txt",0x20000);
  iVar2 = 0;
  while( true ) {
    piVar1 = (int *)((int)&DAT_00013360 + iVar2);
    iVar2 = iVar2 + 0xc;
    if (*piVar1 == 0) break;
    FUN_0000a194();
  }
  FUN_00009710(DAT_00013910);
  iVar2 = FUN_00009b4c(&DAT_0000ae73,&DAT_0000ab70);
  *(undefined1 *)(iVar2 + 4) = 0x28;
  *(undefined4 *)(iVar2 + 0xc) = 1;
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_0000a448 @ 0000a448  (128 bytes) */

void FUN_0000a448(time_t param_1,ushort *param_2,ushort *param_3)

{
  time_t local_44 [2];
  tm local_3c;
  
  local_44[0] = param_1;
  localtime_r(local_44,&local_3c);
  if (param_3 != (ushort *)0x0) {
    *param_3 = (ushort)(local_3c.tm_hour << 0xb) | (ushort)(local_3c.tm_min << 5) |
               (ushort)(local_3c.tm_sec / 2);
  }
  if (param_2 != (ushort *)0x0) {
    *param_2 = (ushort)local_3c.tm_mday | ((short)local_3c.tm_mon + 1) * 0x20 |
               (ushort)((local_3c.tm_year - 0x50U & ~((int)(local_3c.tm_year - 0x50U) >> 0x1f)) << 9
                       );
  }
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_0000a7dc @ 0000a7dc  (1172 bytes) */

void FUN_0000a7dc(uint param_1,byte *param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  undefined4 uVar4;
  char *__file;
  ssize_t sVar5;
  size_t sVar6;
  int iVar7;
  uint uVar8;
  short sVar9;
  int *piVar10;
  short sVar11;
  int iVar12;
  undefined4 unaff_r4;
  uint *puVar13;
  undefined4 *puVar14;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  int iVar15;
  undefined4 unaff_r7;
  undefined4 unaff_r8;
  bool bVar16;
  
  memset(param_2,0,0x200);
  if (param_1 == 0) {
    memcpy(param_2,&DAT_0000ae48,0x3e);
    param_2[0x1ff] = 0xaa;
    param_2[0x1fe] = 0x55;
    return;
  }
  if (0x1fc < param_1) {
    if (param_1 < 0x201) {
      iVar7 = param_1 - 0x1fd;
      puVar14 = DAT_00013910;
    }
    else {
      puVar13 = DAT_0001390c;
      iVar7 = param_1 - 0x201;
      while( true ) {
        if (puVar13 == (uint *)0x0) {
          return;
        }
        if (iVar7 < (int)puVar13[1]) break;
        iVar7 = iVar7 - puVar13[1];
        puVar13 = (uint *)puVar13[0x19];
      }
      puVar14 = (undefined4 *)puVar13[0x1a];
      if (puVar14 == (undefined4 *)0x0) {
        uVar8 = *puVar13;
        if ((uVar8 & 1) == 0) {
          if ((uVar8 & 0x10) != 0) {
            memset(param_2,10,0x200);
            puVar13 = puVar13 + 0x1c;
            if ((char)*puVar13 != '/') {
              puVar13 = (uint *)FUN_00009bfc();
            }
            iVar12 = open((char *)puVar13,0);
            if (iVar12 < 0) {
              return;
            }
            lseek(iVar12,iVar7 << 9,0);
            read(iVar12,param_2,0x200);
            close(iVar12);
            return;
          }
          if ((uVar8 & 2) == 0) {
            return;
          }
          piVar10 = (int *)puVar13[0x1b];
          param_2[0] = 0x55;
          param_2[1] = 0x46;
          param_2[2] = 0x32;
          param_2[3] = 10;
          uVar8 = puVar13[0xd];
          param_2[4] = 0x57;
          param_2[5] = 0x51;
          param_2[6] = 0x5d;
          param_2[7] = 0x9e;
          param_2[0x1fc] = 0x30;
          param_2[0x1fd] = 0x6f;
          param_2[0x1fe] = 0xb1;
          param_2[0x1ff] = 10;
          param_2[8] = 0;
          param_2[9] = 0x10;
          param_2[10] = 0;
          param_2[0xb] = 0;
          *(uint *)(param_2 + 0x14) = (2 - *piVar10) + (param_1 - 0x201);
          iVar12 = piVar10[2];
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0x1ff;
          }
          *(int *)(param_2 + 0x18) = iVar12 >> 9;
          *(int *)(param_2 + 0xc) = iVar7 << 8;
          *(uint *)(param_2 + 0x1c) = uVar8;
          param_2[0x10] = 0;
          param_2[0x11] = 1;
          param_2[0x12] = 0;
          param_2[0x13] = 0;
          __file = (char *)FUN_00009bfc(puVar13 + 0x1c);
          iVar7 = open(__file,0);
          if (iVar7 < 0) {
            param_2[0x10] = 0xff;
            param_2[0x11] = 0xff;
            param_2[0x12] = 0xff;
            param_2[0x13] = 0xff;
          }
          else {
            lseek(iVar7,*(__off_t *)(param_2 + 0xc),0);
            sVar5 = read(iVar7,param_2 + 0x20,0x100);
            *(ssize_t *)(param_2 + 0x10) = sVar5;
            close(iVar7);
          }
          sVar6 = strlen((char *)(puVar13 + 0x1c));
          if (0x1db - sVar6 <= *(uint *)(param_2 + 0x10)) {
            return;
          }
          param_2 = param_2 + *(uint *)(param_2 + 0x10) + 0x20;
        }
        strcpy((char *)param_2,(char *)(puVar13 + 0x1c));
        return;
      }
    }
    uVar8 = iVar7 * -0x10;
    while( true ) {
      if (puVar14 == (undefined4 *)0x0) {
        return;
      }
      if (0xf < (int)uVar8) break;
      iVar7 = 0;
      while( true ) {
        iVar12 = puVar14[3];
        if (iVar12 <= iVar7) break;
        iVar15 = (iVar12 + -2) - iVar7;
        bVar1 = (char)iVar15 + 1;
        if (uVar8 < 0x10) {
          if (iVar7 == iVar12 + -1) {
            memcpy(param_2,puVar14 + 8,0xb);
            param_2[0xb] = *(byte *)(puVar14 + 1);
            param_2[0x1c] = *(byte *)(puVar14 + 2);
            param_2[0x1d] = *(byte *)((int)puVar14 + 9);
            param_2[0x1e] = *(byte *)((int)puVar14 + 10);
            param_2[0x1f] = *(byte *)((int)puVar14 + 0xb);
            uVar4 = *puVar14;
            param_2[0x1b] = (byte)((uint)uVar4 >> 8);
            param_2[0x1a] = (byte)uVar4;
            FUN_0000a448(puVar14[5],param_2 + 0x18,param_2 + 0x16);
            FUN_0000a448(puVar14[4],param_2 + 0x10,param_2 + 0xe);
          }
          else {
            *param_2 = bVar1;
            if (iVar7 == 0) {
              *param_2 = bVar1 | 0x40;
            }
            param_2[0xb] = 0xf;
            param_2[0xc] = 0;
            bVar1 = FUN_000095f8(puVar14 + 8);
            iVar12 = iVar15 * 0xd + (int)puVar14;
            param_2[0xd] = bVar1;
            param_2[0x1b] = 0;
            param_2[0x1a] = 0;
            uVar4 = FUN_0000959c(iVar12 + 0x2c,param_2 + 1,5,iVar12,unaff_r4,unaff_r5,unaff_r6,
                                 unaff_r7,unaff_r8);
            uVar4 = FUN_0000959c(uVar4,param_2 + 0xe,6);
            FUN_0000959c(uVar4,param_2 + 0x1c,2);
          }
          param_2 = param_2 + 0x20;
        }
        iVar7 = iVar7 + 1;
        uVar8 = uVar8 + 1;
      }
      puVar14 = (undefined4 *)puVar14[6];
    }
    return;
  }
  uVar8 = param_1 - 1;
  if (0xfd < uVar8) {
    uVar8 = param_1 - 0xff;
  }
  iVar7 = uVar8 * -0x100;
  pbVar2 = param_2;
  if (-1 < iVar7) {
    pbVar2 = param_2 + 2;
    param_2[0] = 0xf0;
    param_2[1] = 0xff;
  }
  if (0xff < iVar7 + 1) {
    return;
  }
  pbVar3 = pbVar2;
  if (-1 < iVar7 + 1) {
    pbVar3 = pbVar2 + 2;
    pbVar2[0] = 0xff;
    pbVar2[1] = 0xff;
  }
  iVar7 = iVar7 + 2;
  if (iVar7 == 0x100) {
    return;
  }
  sVar11 = 2;
  puVar13 = DAT_0001390c;
  do {
    if (puVar13 == (uint *)0x0) {
      return;
    }
    iVar12 = 0;
    sVar9 = sVar11;
    while( true ) {
      sVar11 = sVar11 + 1;
      if ((int)(puVar13[1] - 1) <= iVar12) break;
      bVar16 = -1 < iVar7;
      iVar7 = iVar7 + 1;
      pbVar2 = pbVar3;
      if (bVar16) {
        pbVar2 = pbVar3 + 2;
        *(short *)pbVar3 = sVar11;
      }
      sVar9 = sVar9 + 1;
      pbVar3 = pbVar2;
      iVar12 = iVar12 + 1;
      if (0xff < iVar7) {
        return;
      }
    }
    if (((uint *)puVar13[0x19] == (uint *)0x0) || ((*(uint *)puVar13[0x19] & 8) == 0)) {
      if (-1 < iVar7) {
        sVar11 = -1;
        goto LAB_00009568;
      }
    }
    else if (-1 < iVar7) {
      sVar11 = sVar9 + 1;
LAB_00009568:
      *(short *)pbVar3 = sVar11;
      pbVar3 = pbVar3 + 2;
    }
    iVar7 = iVar7 + 1;
    if (0xff < iVar7) {
      return;
    }
    puVar13 = (uint *)puVar13[0x19];
    sVar11 = sVar9 + 1;
  } while( true );
}



/* ---------------------------------------------------------------- */
/* FUN_0000a888 @ 0000a888  (508 bytes) */

ulonglong FUN_0000a888(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  bool bVar4;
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
  ulonglong uVar34;
  
  if (param_2 - 1 == 0) {
    return CONCAT44(param_2,param_1);
  }
  if (param_2 == 0) {
    uVar1 = raise(8);
    return (ulonglong)uVar1;
  }
  if (param_1 <= param_2) {
    return CONCAT44(param_2,(uint)(param_1 == param_2));
  }
  if ((param_2 & param_2 - 1) == 0) {
    return CONCAT44(param_2,param_1 >> (0x1fU - LZCOUNT(param_2) & 0xff));
  }
  iVar2 = 0x1f - (LZCOUNT(param_2) - LZCOUNT(param_1));
  if (iVar2 != 0) {
                    /* WARNING: Could not recover jumptable at 0x0000a8bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar34 = (*(code *)(iVar2 * 0xc + 0xa8c4))();
    return uVar34;
  }
  bVar3 = param_2 << 0x1f <= param_1;
  if (bVar3) {
    param_1 = param_1 + param_2 * -0x80000000;
  }
  bVar4 = param_2 << 0x1e <= param_1;
  if (bVar4) {
    param_1 = param_1 + param_2 * -0x40000000;
  }
  bVar5 = param_2 << 0x1d <= param_1;
  if (bVar5) {
    param_1 = param_1 + param_2 * -0x20000000;
  }
  bVar6 = param_2 << 0x1c <= param_1;
  if (bVar6) {
    param_1 = param_1 + param_2 * -0x10000000;
  }
  bVar7 = param_2 << 0x1b <= param_1;
  if (bVar7) {
    param_1 = param_1 + param_2 * -0x8000000;
  }
  bVar8 = param_2 << 0x1a <= param_1;
  if (bVar8) {
    param_1 = param_1 + param_2 * -0x4000000;
  }
  bVar9 = param_2 << 0x19 <= param_1;
  if (bVar9) {
    param_1 = param_1 + param_2 * -0x2000000;
  }
  bVar10 = param_2 << 0x18 <= param_1;
  if (bVar10) {
    param_1 = param_1 + param_2 * -0x1000000;
  }
  bVar11 = param_2 << 0x17 <= param_1;
  if (bVar11) {
    param_1 = param_1 + param_2 * -0x800000;
  }
  bVar12 = param_2 << 0x16 <= param_1;
  if (bVar12) {
    param_1 = param_1 + param_2 * -0x400000;
  }
  bVar13 = param_2 << 0x15 <= param_1;
  if (bVar13) {
    param_1 = param_1 + param_2 * -0x200000;
  }
  bVar14 = param_2 << 0x14 <= param_1;
  if (bVar14) {
    param_1 = param_1 + param_2 * -0x100000;
  }
  bVar15 = param_2 << 0x13 <= param_1;
  if (bVar15) {
    param_1 = param_1 + param_2 * -0x80000;
  }
  bVar16 = param_2 << 0x12 <= param_1;
  if (bVar16) {
    param_1 = param_1 + param_2 * -0x40000;
  }
  bVar17 = param_2 << 0x11 <= param_1;
  if (bVar17) {
    param_1 = param_1 + param_2 * -0x20000;
  }
  bVar18 = param_2 << 0x10 <= param_1;
  if (bVar18) {
    param_1 = param_1 + param_2 * -0x10000;
  }
  bVar19 = param_2 << 0xf <= param_1;
  if (bVar19) {
    param_1 = param_1 + param_2 * -0x8000;
  }
  bVar20 = param_2 << 0xe <= param_1;
  if (bVar20) {
    param_1 = param_1 + param_2 * -0x4000;
  }
  bVar21 = param_2 << 0xd <= param_1;
  if (bVar21) {
    param_1 = param_1 + param_2 * -0x2000;
  }
  bVar22 = param_2 << 0xc <= param_1;
  if (bVar22) {
    param_1 = param_1 + param_2 * -0x1000;
  }
  bVar23 = param_2 << 0xb <= param_1;
  if (bVar23) {
    param_1 = param_1 + param_2 * -0x800;
  }
  bVar24 = param_2 << 10 <= param_1;
  if (bVar24) {
    param_1 = param_1 + param_2 * -0x400;
  }
  bVar25 = param_2 << 9 <= param_1;
  if (bVar25) {
    param_1 = param_1 + param_2 * -0x200;
  }
  bVar26 = param_2 << 8 <= param_1;
  if (bVar26) {
    param_1 = param_1 + param_2 * -0x100;
  }
  bVar27 = param_2 << 7 <= param_1;
  if (bVar27) {
    param_1 = param_1 + param_2 * -0x80;
  }
  bVar28 = param_2 << 6 <= param_1;
  if (bVar28) {
    param_1 = param_1 + param_2 * -0x40;
  }
  bVar29 = param_2 << 5 <= param_1;
  if (bVar29) {
    param_1 = param_1 + param_2 * -0x20;
  }
  bVar30 = param_2 << 4 <= param_1;
  if (bVar30) {
    param_1 = param_1 + param_2 * -0x10;
  }
  bVar31 = param_2 << 3 <= param_1;
  if (bVar31) {
    param_1 = param_1 + param_2 * -8;
  }
  bVar32 = param_2 << 2 <= param_1;
  if (bVar32) {
    param_1 = param_1 + param_2 * -4;
  }
  bVar33 = param_2 << 1 <= param_1;
  if (bVar33) {
    param_1 = param_1 + param_2 * -2;
  }
  return CONCAT44(param_2,(((((((((((((((((((((((((((((((uint)bVar3 * 2 + (uint)bVar4) * 2 +
                                                      (uint)bVar5) * 2 + (uint)bVar6) * 2 +
                                                    (uint)bVar7) * 2 + (uint)bVar8) * 2 +
                                                  (uint)bVar9) * 2 + (uint)bVar10) * 2 +
                                                (uint)bVar11) * 2 + (uint)bVar12) * 2 + (uint)bVar13
                                              ) * 2 + (uint)bVar14) * 2 + (uint)bVar15) * 2 +
                                           (uint)bVar16) * 2 + (uint)bVar17) * 2 + (uint)bVar18) * 2
                                        + (uint)bVar19) * 2 + (uint)bVar20) * 2 + (uint)bVar21) * 2
                                     + (uint)bVar22) * 2 + (uint)bVar23) * 2 + (uint)bVar24) * 2 +
                                  (uint)bVar25) * 2 + (uint)bVar26) * 2 + (uint)bVar27) * 2 +
                               (uint)bVar28) * 2 + (uint)bVar29) * 2 + (uint)bVar30) * 2 +
                            (uint)bVar31) * 2 + (uint)bVar32) * 2 + (uint)bVar33) * 2 +
                          (uint)(param_2 <= param_1));
}



/* ---------------------------------------------------------------- */
/* FUN_0000aaa8 @ 0000aaa8  (96 bytes) */

/* WARNING: Removing unreachable block (ram,0x0000aad8) */

void FUN_0000aaa8(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  _DT_INIT();
  (*(code *)__DT_INIT_ARRAY)(param_1,param_2,param_3);
  return;
}



/* ---------------------------------------------------------------- */
/* FUN_0000ab14 @ 0000ab14  (28 bytes) */

void FUN_0000ab14(char *param_1,stat *param_2)

{
  __xstat(3,param_1,param_2);
  return;
}



/* ---------------------------------------------------------------- */
/* _DT_FINI @ 0000ab24  (8 bytes) */

void _DT_FINI(void)

{
  return;
}



