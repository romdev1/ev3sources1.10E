/* libc_sound.so : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* _init @ 00010908  (12 bytes) */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  iVar1 = call_gmon_start();
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* call_gmon_start @ 00010a0c  (40 bytes) */

/* WARNING: Removing unreachable block (ram,0x00010a20) */

void processEntry call_gmon_start(void)

{
  __gmon_start__();
  return;
}



/* ---------------------------------------------------------------- */
/* __do_global_dtors_aux @ 00010a30  (68 bytes) */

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
/* frame_dummy @ 00010a84  (56 bytes) */

/* WARNING: Removing unreachable block (ram,0x00010ab0) */

void frame_dummy(void)

{
  if (__JCR_END__ == 0) {
    return;
  }
  _Jv_RegisterClasses(&__JCR_END__);
  return;
}



/* ---------------------------------------------------------------- */
/* cSoundInit @ 00010ac8  (276 bytes) */

undefined4 cSoundInit(void)

{
  int __fd;
  void *pvVar1;
  undefined4 local_14;
  
  local_14 = 2;
  SoundInstance._0_4_ = 0xffffffff;
  SoundInstance._4_4_ = 0xffffffff;
  SoundInstance._12_4_ = 0x1a8ea;
  __fd = open("/dev/lms_sound",0x1002);
  if (-1 < __fd) {
    pvVar1 = mmap((void *)0x0,2,3,1,__fd,0);
    if (pvVar1 == (void *)0xffffffff) {
      LogErrorNumber(0x19);
    }
    else {
      local_14 = 0;
      SoundInstance._12_4_ = pvVar1;
    }
    close(__fd);
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cSoundOpen @ 00010bec  (48 bytes) */

undefined4 cSoundOpen(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cSoundClose @ 00010c1c  (324 bytes) */

undefined4 cSoundClose(void)

{
  undefined1 local_10d [253];
  undefined4 local_10;
  ushort local_a;
  
  local_10 = 2;
  local_10d[0] = 0;
  local_a = 1;
  SoundInstance._0_4_ = open("/dev/lms_sound",1);
  if (-1 < (int)SoundInstance._0_4_) {
    write(SoundInstance._0_4_,local_10d,(uint)local_a);
    close(SoundInstance._0_4_);
    SoundInstance._0_4_ = 0xffffffff;
  }
  SoundInstance[9] = 0;
  if (-1 < (int)SoundInstance._4_4_) {
    close(SoundInstance._4_4_);
    SoundInstance._4_4_ = 0xffffffff;
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cSoundInitAdPcm @ 00010d6c  (112 bytes) */

void cSoundInitAdPcm(void)

{
  SoundInstance._28_2_ = 0x7f;
  SoundInstance._30_2_ = 0x14;
  SoundInstance._32_2_ = 0x32;
  return;
}



/* ---------------------------------------------------------------- */
/* cSoundGetAdPcmValue @ 00010de8  (928 bytes) */

ushort cSoundGetAdPcmValue(byte param_1)

{
  short sVar1;
  short local_c;
  
  sVar1 = (&StepSizeTable)[(short)SoundInstance._30_2_];
  SoundInstance._30_2_ = SoundInstance._30_2_ + *(short *)(IndexTable + (uint)param_1 * 2);
  if ((short)SoundInstance._30_2_ < 0) {
    SoundInstance._30_2_ = 0;
  }
  else if (0x58 < (short)SoundInstance._30_2_) {
    SoundInstance._30_2_ = 0x58;
  }
  local_c = sVar1 >> 3;
  if ((param_1 & 4) != 0) {
    local_c = sVar1 + local_c;
  }
  if ((param_1 & 2) != 0) {
    local_c = (sVar1 >> 1) + local_c;
  }
  if ((param_1 & 1) != 0) {
    local_c = (sVar1 >> 2) + local_c;
  }
  if ((param_1 & 8) != 0) {
    local_c = -local_c;
  }
  SoundInstance._28_2_ = SoundInstance._28_2_ + local_c;
  if ((short)SoundInstance._28_2_ < 0x100) {
    if ((short)SoundInstance._28_2_ < 0) {
      SoundInstance._28_2_ = 0;
    }
  }
  else {
    SoundInstance._28_2_ = 0xff;
  }
  SoundInstance._32_2_ = (&StepSizeTable)[(short)SoundInstance._30_2_];
  return (ushort)(byte)SoundInstance[0x1c];
}



/* ---------------------------------------------------------------- */
/* cSoundUpdate @ 00011198  (2368 bytes) */

undefined4 cSoundUpdate(void)

{
  undefined1 uVar1;
  ssize_t sVar2;
  int iVar3;
  byte abStack_9d [125];
  ssize_t local_20;
  int local_1c;
  ushort local_18;
  byte local_15;
  undefined4 local_14;
  
  local_15 = 0;
  local_14 = 2;
  switch(SoundInstance[9]) {
  case '\0':
    break;
  case '\x01':
    break;
  case '\x02':
    goto LAB_00011200;
  case '\x03':
LAB_00011200:
    if (SoundInstance[0x22] == 0) {
      if (SoundInstance._20_2_ == 0) {
        if (SoundInstance[9] == '\x03') {
          lseek(SoundInstance._4_4_,0,0);
          stat(SoundInstance + 0x23,(stat *)(SoundInstance + 0xa0));
          SoundInstance._20_2_ = SoundInstance._204_2_;
        }
        else {
          SoundInstance[9] = '\0';
          if (-1 < (int)SoundInstance._4_4_) {
            close(SoundInstance._4_4_);
            SoundInstance._4_4_ = 0xffffffff;
          }
          if (-1 < (int)SoundInstance._0_4_) {
            close(SoundInstance._0_4_);
            SoundInstance._0_4_ = 0xffffffff;
          }
        }
      }
      else {
        SoundInstance[0xf8] = 4;
        if (SoundInstance._18_2_ == 0x101) {
          if ((ushort)SoundInstance._20_2_ < 0x7e) {
            local_18 = SoundInstance._20_2_;
          }
          else {
            local_18 = 0x7d;
          }
          if (-1 < (int)SoundInstance._4_4_) {
            local_20 = read(SoundInstance._4_4_,abStack_9d,(uint)local_18);
            for (local_1c = 0; local_1c < local_20; local_1c = local_1c + 1) {
              iVar3 = local_1c * 2;
              uVar1 = cSoundGetAdPcmValue(abStack_9d[local_1c] >> 4);
              SoundInstance[iVar3 + 0xf9] = uVar1;
              iVar3 = local_1c + 1;
              uVar1 = cSoundGetAdPcmValue(abStack_9d[local_1c] & 0xf);
              SoundInstance[iVar3 * 2 + 0xf8] = uVar1;
            }
            SoundInstance[0x22] = (char)local_20 * '\x02' + 1;
          }
        }
        else {
          if ((ushort)SoundInstance._20_2_ < 0xfb) {
            local_18 = SoundInstance._20_2_;
          }
          else {
            local_18 = 0xfa;
          }
          if (-1 < (int)SoundInstance._4_4_) {
            local_20 = read(SoundInstance._4_4_,SoundInstance + 0xf9,(uint)local_18);
            SoundInstance[0x22] = (char)local_20 + 1;
          }
        }
        SoundInstance._0_4_ = open("/dev/lms_sound",1);
        if ((int)SoundInstance._0_4_ < 0) {
          SoundInstance[9] = '\0';
          if (-1 < (int)SoundInstance._4_4_) {
            close(SoundInstance._4_4_);
            SoundInstance._4_4_ = 0xffffffff;
          }
        }
        else {
          sVar2 = write(SoundInstance._0_4_,SoundInstance + 0xf8,(uint)SoundInstance[0x22]);
          local_15 = (byte)sVar2;
          close(SoundInstance._0_4_);
          SoundInstance._0_4_ = 0xffffffff;
          local_14 = 0;
          if (1 < local_15) {
            if (SoundInstance._18_2_ == 0x101) {
              SoundInstance._20_2_ = SoundInstance._20_2_ - (ushort)(local_15 >> 1);
              SoundInstance[0x22] = SoundInstance[0x22] + ~local_15;
            }
            else {
              SoundInstance._20_2_ = SoundInstance._20_2_ - (ushort)local_15;
              SoundInstance[0x22] = SoundInstance[0x22] + ~local_15;
            }
          }
        }
      }
    }
    else {
      SoundInstance._0_4_ = open("/dev/lms_sound",1);
      if ((int)SoundInstance._0_4_ < 0) {
        SoundInstance[9] = '\0';
        if (-1 < (int)SoundInstance._4_4_) {
          close(SoundInstance._4_4_);
          SoundInstance._4_4_ = 0xffffffff;
        }
      }
      else {
        sVar2 = write(SoundInstance._0_4_,SoundInstance + 0xf8,(uint)SoundInstance[0x22]);
        local_15 = (byte)sVar2;
        close(SoundInstance._0_4_);
        SoundInstance._0_4_ = 0xffffffff;
        local_14 = 0;
        if (1 < local_15) {
          if (SoundInstance._18_2_ == 0x101) {
            SoundInstance._20_2_ = SoundInstance._20_2_ - (ushort)(local_15 >> 1);
            SoundInstance[0x22] = SoundInstance[0x22] + ~local_15;
          }
          else {
            SoundInstance._20_2_ = SoundInstance._20_2_ - (ushort)local_15;
            SoundInstance[0x22] = SoundInstance[0x22] + ~local_15;
          }
        }
      }
    }
    break;
  case '\x04':
    if (*(char *)SoundInstance._12_4_ == '\0') {
      SoundInstance[9] = '\0';
      if (-1 < (int)SoundInstance._0_4_) {
        close(SoundInstance._0_4_);
        SoundInstance._0_4_ = 0xffffffff;
      }
      if (-1 < (int)SoundInstance._4_4_) {
        close(SoundInstance._4_4_);
        SoundInstance._4_4_ = 0xffffffff;
      }
      local_14 = 0;
    }
  }
  return local_14;
}



/* ---------------------------------------------------------------- */
/* cSoundExit @ 00011ae8  (48 bytes) */

undefined4 cSoundExit(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cSoundEntry @ 00011b18  (2408 bytes) */

void cSoundEntry(void)

{
  char *pcVar1;
  undefined2 *puVar2;
  ssize_t sVar3;
  undefined2 local_192;
  char local_190 [119];
  char local_119 [3];
  undefined1 local_116;
  undefined1 local_115;
  undefined1 local_114;
  int local_1c;
  ushort local_18;
  char local_15;
  undefined2 local_14;
  undefined2 local_12;
  ushort local_10;
  undefined2 local_e;
  char *local_c;
  
  local_15 = '\0';
  local_e = 0;
  pcVar1 = (char *)PrimParPointer();
  local_119[0] = *pcVar1;
  local_1c = (int)local_119[0];
  local_10 = 0;
  switch(local_119[0]) {
  case '\0':
    local_10 = 1;
    SoundInstance[9] = '\0';
    if (-1 < (int)SoundInstance._4_4_) {
      close(SoundInstance._4_4_);
      SoundInstance._4_4_ = 0xffffffff;
    }
    break;
  case '\x01':
    *(undefined1 *)SoundInstance._12_4_ = 1;
    SoundInstance[8] = CallingObjectId();
    pcVar1 = (char *)PrimParPointer();
    local_18 = (ushort)*pcVar1;
    if (local_18 == 0) {
      local_119[1] = 0;
    }
    else if (local_18 < 0x31) {
      if (local_18 < 0x19) {
        if (local_18 < 0x11) {
          if (local_18 < 9) {
            local_119[1] = 1;
          }
          else {
            local_119[1] = 2;
          }
        }
        else {
          local_119[1] = 3;
        }
      }
      else if (local_18 < 0x29) {
        if (local_18 < 0x21) {
          local_119[1] = 4;
        }
        else {
          local_119[1] = 5;
        }
      }
      else {
        local_119[1] = 6;
      }
    }
    else if (local_18 < 0x49) {
      if (local_18 < 0x41) {
        if (local_18 < 0x39) {
          local_119[1] = 7;
        }
        else {
          local_119[1] = 8;
        }
      }
      else {
        local_119[1] = 9;
      }
    }
    else if (local_18 < 0x59) {
      if (local_18 < 0x51) {
        local_119[1] = 10;
      }
      else {
        local_119[1] = 0xb;
      }
    }
    else if (local_18 < 0x61) {
      local_119[1] = 0xc;
    }
    else {
      local_119[1] = 0xd;
    }
    puVar2 = (undefined2 *)PrimParPointer();
    local_14 = *puVar2;
    puVar2 = (undefined2 *)PrimParPointer();
    local_12 = *puVar2;
    local_119[2] = (char)local_14;
    local_116 = (undefined1)((ushort)local_14 >> 8);
    local_115 = (undefined1)local_12;
    local_114 = (undefined1)((ushort)local_12 >> 8);
    local_10 = 6;
    SoundInstance[9] = '\x04';
    break;
  case '\x02':
    goto LAB_00011e20;
  case '\x03':
    local_15 = '\x01';
    local_119[0] = '\x02';
LAB_00011e20:
    SoundInstance[9] = '\0';
    if (-1 < (int)SoundInstance._4_4_) {
      close(SoundInstance._4_4_);
      SoundInstance._4_4_ = 0xffffffff;
    }
    *(undefined1 *)SoundInstance._12_4_ = 1;
    SoundInstance[8] = CallingObjectId();
    pcVar1 = (char *)PrimParPointer();
    local_18 = (ushort)*pcVar1;
    if (local_18 == 0) {
      local_119[1] = 0;
    }
    else if (local_18 < 0x33) {
      if (local_18 < 0x1a) {
        if (local_18 < 0xe) {
          local_119[1] = 1;
        }
        else {
          local_119[1] = 2;
        }
      }
      else if (local_18 < 0x27) {
        local_119[1] = 3;
      }
      else {
        local_119[1] = 4;
      }
    }
    else if (local_18 < 0x4c) {
      if (local_18 < 0x40) {
        local_119[1] = 5;
      }
      else {
        local_119[1] = 6;
      }
    }
    else if (local_18 < 0x59) {
      local_119[1] = 7;
    }
    else {
      local_119[1] = 8;
    }
    local_10 = 2;
    local_c = (char *)PrimParPointer();
    if (local_c != (char *)0x0) {
      local_190[0] = '\0';
      if (*local_c == '.') {
        sprintf(SoundInstance + 0x23,"%s.rsf",local_c);
      }
      else {
        GetResourcePath(local_190,0x77);
        sprintf(SoundInstance + 0x23,"%s%s.rsf",local_190,local_c);
      }
      SoundInstance._4_4_ = open(SoundInstance + 0x23,0,0x1b6);
      if (-1 < (int)SoundInstance._4_4_) {
        stat(SoundInstance + 0x23,(stat *)(SoundInstance + 0xa0));
        SoundInstance._26_2_ = SoundInstance._204_2_;
        read(SoundInstance._4_4_,(void *)((int)&local_192 + 1),1);
        read(SoundInstance._4_4_,&local_192,1);
        SoundInstance._18_2_ = local_192;
        read(SoundInstance._4_4_,(void *)((int)&local_192 + 1),1);
        read(SoundInstance._4_4_,&local_192,1);
        SoundInstance._20_2_ = local_192;
        read(SoundInstance._4_4_,(void *)((int)&local_192 + 1),1);
        read(SoundInstance._4_4_,&local_192,1);
        SoundInstance._22_2_ = local_192;
        read(SoundInstance._4_4_,(void *)((int)&local_192 + 1),1);
        read(SoundInstance._4_4_,&local_192,1);
        SoundInstance._24_2_ = local_192;
        SoundInstance[9] = '\x01';
        if (SoundInstance._18_2_ == 0x101) {
          cSoundInitAdPcm();
        }
      }
    }
    break;
  default:
    local_10 = 0;
  }
  if (local_10 != 0) {
    SoundInstance._0_4_ = open("/dev/lms_sound",1);
    if ((int)SoundInstance._0_4_ < 0) {
      SoundInstance[9] = '\0';
    }
    else {
      sVar3 = write(SoundInstance._0_4_,local_119,(uint)local_10);
      local_e = (undefined2)sVar3;
      close(SoundInstance._0_4_);
      SoundInstance._0_4_ = 0xffffffff;
      if (SoundInstance[9] == '\x01') {
        SoundInstance[0x22] = 0;
        if (local_15 == '\x01') {
          SoundInstance[9] = '\x03';
        }
        else {
          SoundInstance[9] = '\x02';
        }
      }
    }
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cSoundTest @ 0001249c  (96 bytes) */

void cSoundTest(void)

{
  undefined1 *puVar1;
  
  if (*(char *)SoundInstance._12_4_ == '\x01') {
    puVar1 = (undefined1 *)PrimParPointer();
    *puVar1 = 1;
  }
  else {
    puVar1 = (undefined1 *)PrimParPointer();
    *puVar1 = 0;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cSoundReady @ 00012504  (112 bytes) */

void cSoundReady(void)

{
  int iVar1;
  
  iVar1 = GetObjectIp();
  if (*(char *)SoundInstance._12_4_ == '\x01') {
    SetDispatchStatus(0x1000);
    SetObjectIp(iVar1 + -1);
  }
  return;
}



/* ---------------------------------------------------------------- */
/* stat @ 0001257c  (28 bytes) */

int stat(char *__file,stat *__buf)

{
  int iVar1;
  
  iVar1 = __xstat(3,__file,__buf);
  return iVar1;
}



/* ---------------------------------------------------------------- */
/* _fini @ 0001258c  (8 bytes) */

void _fini(void)

{
  return;
}



