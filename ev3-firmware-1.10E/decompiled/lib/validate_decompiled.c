/* validate.o : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* ShowOpcode @ 00010000  (1348 bytes) */

void ShowOpcode(byte param_1,char *param_2,size_t param_3)

{
  int iVar1;
  int param4;
  undefined *puVar2;
  char acStack_117 [255];
  uint local_18;
  char local_14;
  byte local_13;
  byte local_12;
  char local_11;
  int local_10;
  int local_c;
  
  local_11 = '\0';
  *param_2 = '\0';
  if (*(int *)(OpCodes + (uint)param_1 * 8 + 4) != 0) {
    local_c = 0;
    local_10 = snprintf(param_2,param_3,"  %s,",*(char **)(OpCodes + (uint)param_1 * 8 + 4));
    local_c = local_c + local_10;
    param4 = 0x17 - local_10;
    puVar2 = &DAT_00016794;
    iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%*.*s",0x17 - local_10,param4,"");
    local_c = local_c + iVar1;
    local_18 = *(uint *)(OpCodes + (uint)param_1 * 8);
    do {
      local_12 = (byte)local_18 & 0xf;
      if (local_12 == 1) {
        local_18 = local_18 >> 4;
        local_13 = (byte)local_18 & 0xf;
        for (local_14 = '\0'; local_14 < '!'; local_14 = local_14 + '\x01') {
          local_18 = 0;
          if (*(int *)(SubCodes + ((uint)local_13 * 0x21 + (int)local_14) * 8 + 4) != 0) {
            if (local_11 == '\0') {
              snprintf(acStack_117,0xff,"%s",param_2,param4,puVar2);
            }
            else {
              iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"\r\n",param_3 - local_c,param4,
                               puVar2);
              local_c = local_c + iVar1;
              iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s",acStack_117);
              local_c = local_c + iVar1;
            }
            local_11 = '\x01';
            iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",
                             *(undefined4 *)
                              (SubCodes + ((uint)local_13 * 0x21 + (int)local_14) * 8 + 4));
            local_c = local_c + iVar1;
            local_18 = *(uint *)(SubCodes + ((uint)local_13 * 0x21 + (int)local_14) * 8);
          }
          for (; 7 < (local_18 & 0xf); local_18 = local_18 >> 4) {
            if ((local_18 >> 4 & 0xf) != 1) {
              iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",
                               (&ParTypeNames)[(local_18 & 0xf) - 8],param4,puVar2);
              local_c = local_c + iVar1;
            }
          }
        }
      }
      if (local_12 == 2) {
        if ((local_18 >> 4 & 0xf) != 1) {
          iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",ParTypeNames,param4,puVar2);
          local_c = local_c + iVar1;
        }
        local_18 = local_18 >> 4;
      }
      if (local_12 == 3) {
        if ((local_18 >> 4 & 0xf) != 1) {
          iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",ParTypeNames,param4,puVar2);
          local_c = local_c + iVar1;
        }
        local_18 = local_18 >> 4;
      }
      if (local_12 == 4) {
        local_18 = local_18 >> 4;
      }
      if (7 < local_12) {
        if ((local_18 >> 4 & 0xf) != 1) {
          iVar1 = snprintf(param_2 + local_c,param_3 - local_c,"%s, ",
                           (&ParTypeNames)[(local_18 & 0xf) - 8]);
          local_c = local_c + iVar1;
        }
        local_18 = local_18 >> 4;
      }
    } while (local_12 != 0);
    snprintf(param_2 + local_c,param_3 - local_c,"\r\n");
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cValidateInit @ 00010568  (48 bytes) */

undefined4 cValidateInit(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cValidateExit @ 00010598  (48 bytes) */

undefined4 cValidateExit(void)

{
  return 0;
}



/* ---------------------------------------------------------------- */
/* cValidateSetErrorIndex @ 000105c8  (80 bytes) */

void cValidateSetErrorIndex(int param_1)

{
  if (param_1 == 0) {
    ValidateInstance._4_4_ = 0;
  }
  if (ValidateInstance._4_4_ == 0) {
    ValidateInstance._4_4_ = param_1;
  }
  return;
}



/* ---------------------------------------------------------------- */
/* cValidateGetErrorIndex @ 0001061c  (32 bytes) */

undefined4 cValidateGetErrorIndex(void)

{
  return ValidateInstance._4_4_;
}



/* ---------------------------------------------------------------- */
/* cValidateDisassemble @ 00010640  (5536 bytes) */

undefined4 cValidateDisassemble(int param_1,int *param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  byte bVar5;
  int iVar6;
  uint local_38;
  undefined4 local_34;
  uint local_30;
  uint local_2c;
  byte local_28;
  char local_27;
  byte local_26;
  byte local_25;
  uint *local_24;
  char local_1d;
  uint local_1c;
  int local_18;
  int local_14;
  
  local_34 = 2;
  local_25 = 0;
  iVar6 = *param_2;
  iVar4 = cValidateGetErrorIndex();
  if (iVar6 == iVar4) {
    printf("ERROR ");
  }
  local_30 = (uint)*(byte *)(param_1 + *param_2);
  if (*(int *)(OpCodes + local_30 * 8 + 4) != 0) {
    local_1d = '\0';
    local_18 = printf("  /* %4d */  %s,",*param_2,*(char **)(OpCodes + local_30 * 8 + 4));
    *param_2 = *param_2 + 1;
    local_14 = local_18;
    if ((local_30 == 10) || (local_30 == 0)) {
      local_34 = 4;
    }
    else {
      local_34 = 0;
      local_2c = *(uint *)(OpCodes + local_30 * 8);
      do {
        local_28 = (byte)local_2c & 0xf;
        if (local_28 == 1) {
          local_27 = (char)*local_24;
          local_26 = (byte)(local_2c >> 4) & 0xf;
          local_2c = 0;
          if ((local_27 < '!') &&
             (*(int *)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4) != 0)) {
            if ((char)local_25 < '\0') {
              if ((local_25 & 7) == 1) {
                iVar4 = printf("LC1(%s),",
                               *(char **)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4
                                         ));
                local_14 = local_14 + iVar4;
              }
              if ((local_25 & 7) == 2) {
                iVar4 = printf("LC2(%s),",
                               *(char **)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4
                                         ));
                local_14 = local_14 + iVar4;
              }
              if ((local_25 & 7) == 3) {
                iVar4 = printf("LC4(%s),",
                               *(char **)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4
                                         ));
                local_14 = local_14 + iVar4;
              }
            }
            else {
              iVar4 = printf("LC0(%s),",
                             *(char **)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8 + 4))
              ;
              local_14 = local_14 + iVar4;
            }
            local_2c = *(uint *)(SubCodes + ((uint)local_26 * 0x21 + (int)local_27) * 8);
          }
        }
        if (local_28 == 4) {
          local_2c = local_2c >> 4 & 0xf;
          for (local_1c = *local_24; local_1c != 0; local_1c = local_1c - 1) {
            if (0x4f < local_14 + 10) {
              printf("\r\n%*.*s",local_18,local_18,"");
              local_14 = local_18;
            }
            local_38 = 0;
            local_24 = &local_38;
            local_25 = *(byte *)(param_1 + *param_2);
            *param_2 = *param_2 + 1;
            if ((char)local_25 < '\0') {
              if ((local_25 & 0x10) == 0) {
                if ((local_25 & 8) != 0) {
                  iVar4 = printf("ADR(");
                  local_14 = local_14 + iVar4;
                }
              }
              else {
                iVar4 = printf("HND(");
                local_14 = local_14 + iVar4;
              }
              if ((local_25 & 0x40) == 0) {
                if ((local_25 & 0x10) == 0) {
                  if ((local_25 & 8) != 0) {
                    iVar4 = printf("ADR(");
                    local_14 = local_14 + iVar4;
                  }
                }
                else {
                  iVar4 = printf("HND(");
                  local_14 = local_14 + iVar4;
                }
                if ((local_25 & 0x20) == 0) {
                  switch(local_25 & 7) {
                  case 0:
                  case 4:
                    iVar4 = printf("LCS,");
                    local_14 = local_14 + iVar4;
                    while (*(char *)(param_1 + *param_2) != '\0') {
                      if (0x4f < local_14 + 5) {
                        printf("\r\n%*.*s",local_18,local_18,"");
                        local_14 = local_18;
                      }
                      if (*(char *)(param_1 + *param_2) == '\n') {
                        iVar4 = printf("\'\\n\',");
                        local_14 = local_14 + iVar4;
                      }
                      else if (*(char *)(param_1 + *param_2) == '\r') {
                        iVar4 = printf("\'\\r\',");
                        local_14 = local_14 + iVar4;
                      }
                      else {
                        iVar4 = printf("\'%c\',",*(uchar *)(param_1 + *param_2));
                        local_14 = local_14 + iVar4;
                      }
                      *param_2 = *param_2 + 1;
                    }
                    *param_2 = *param_2 + 1;
                    if (0x4f < local_14 + 2) {
                      printf("\r\n%*.*s",local_18,local_18,"");
                      local_14 = local_18;
                    }
                    iVar4 = printf("0");
                    local_14 = local_14 + iVar4;
                    break;
                  case 1:
                    bVar5 = *(byte *)(param_1 + *param_2);
                    local_38 = (uint)bVar5;
                    *param_2 = *param_2 + 1;
                    if ((bVar5 & 0x80) != 0) {
                      local_38 = ~(~(local_38 << 0x18) >> 0x18);
                    }
                    if ((local_2c & 0xf) != 1) {
                      iVar4 = printf("LC1(%d)",local_38);
                      local_14 = local_14 + iVar4;
                    }
                    break;
                  case 2:
                    uVar1 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    bVar5 = *(byte *)(param_1 + *param_2);
                    local_38 = (uint)CONCAT11(bVar5,uVar1);
                    *param_2 = *param_2 + 1;
                    if ((bVar5 & 0x80) != 0) {
                      local_38 = ~(~(local_38 << 0x10) >> 0x10);
                    }
                    if ((local_2c & 0xf) != 1) {
                      iVar4 = printf("LC2(%d)",local_38);
                      local_14 = local_14 + iVar4;
                    }
                    break;
                  case 3:
                    uVar1 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    uVar2 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    uVar3 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    local_38 = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                        CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                    *param_2 = *param_2 + 1;
                    if ((local_2c & 0xf) != 1) {
                      iVar4 = printf("LC4(%ld)",local_38);
                      local_14 = local_14 + iVar4;
                    }
                  }
                }
                else {
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_38 = (uint)bVar5;
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_38 = ~(~(local_38 << 0x18) >> 0x18);
                  }
                  iVar4 = printf("LAB1(%d)",local_38 & 0xff);
                  local_14 = local_14 + iVar4;
                }
              }
              else {
                if ((local_25 & 0x20) == 0) {
                  iVar4 = printf("LV");
                  local_14 = local_14 + iVar4;
                }
                else {
                  iVar4 = printf("GV");
                  local_14 = local_14 + iVar4;
                }
                bVar5 = local_25 & 7;
                if (bVar5 == 2) {
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_38 = (uint)CONCAT11(*(undefined1 *)(param_1 + *param_2),uVar1);
                  *param_2 = *param_2 + 1;
                  iVar4 = printf("2(%d)",local_38);
                  local_14 = local_14 + iVar4;
                }
                else if (bVar5 == 3) {
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar2 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar3 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_38 = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                      CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                  *param_2 = *param_2 + 1;
                  iVar4 = printf("4(%d)",local_38);
                  local_14 = local_14 + iVar4;
                }
                else if (bVar5 == 1) {
                  local_38 = (uint)*(byte *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  iVar4 = printf("1(%d)",local_38);
                  local_14 = local_14 + iVar4;
                }
              }
              if ((local_25 & 0x10) == 0) {
                if ((local_25 & 8) == 0) {
                  iVar4 = printf(",");
                  local_14 = local_14 + iVar4;
                }
                else {
                  iVar4 = printf("),");
                  local_14 = local_14 + iVar4;
                }
              }
              else {
                iVar4 = printf("),");
                local_14 = local_14 + iVar4;
              }
            }
            else {
              if ((local_25 & 0x40) == 0) {
                local_38 = local_25 & 0x3f;
                if ((local_25 & 0x20) != 0) {
                  local_38 = ~(~((uint)local_25 << 0x1a) >> 0x1a);
                }
                iVar4 = printf("LC0(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
              else if ((local_25 & 0x20) == 0) {
                iVar4 = printf("LV0(%u)",local_25 & 0x1f);
                local_14 = local_14 + iVar4;
              }
              else {
                iVar4 = printf("GV0(%u)",local_25 & 0x1f);
                local_14 = local_14 + iVar4;
              }
              iVar4 = printf(",");
              local_14 = local_14 + iVar4;
            }
            if ((local_28 == 2) && ((local_25 & 0x40) == 0)) {
              local_1d = (char)*local_24;
            }
          }
          local_2c = 0;
        }
        if (((7 < local_28) || (local_28 == 2)) || (local_28 == 3)) {
          if (0x4f < local_14 + 10) {
            printf("\r\n%*.*s",local_18,local_18,"");
            local_14 = local_18;
          }
          local_38 = 0;
          local_24 = &local_38;
          local_25 = *(byte *)(param_1 + *param_2);
          *param_2 = *param_2 + 1;
          local_2c = local_2c >> 4;
          if ((char)local_25 < '\0') {
            if ((local_25 & 0x10) == 0) {
              if ((local_25 & 8) != 0) {
                iVar4 = printf("ADR(");
                local_14 = local_14 + iVar4;
              }
            }
            else {
              iVar4 = printf("HND(");
              local_14 = local_14 + iVar4;
            }
            if ((local_25 & 0x40) == 0) {
              if ((local_25 & 0x10) == 0) {
                if ((local_25 & 8) != 0) {
                  iVar4 = printf("ADR(");
                  local_14 = local_14 + iVar4;
                }
              }
              else {
                iVar4 = printf("HND(");
                local_14 = local_14 + iVar4;
              }
              if ((local_25 & 0x20) == 0) {
                switch(local_25 & 7) {
                case 0:
                case 4:
                  iVar4 = printf("LCS,");
                  local_14 = local_14 + iVar4;
                  while (*(char *)(param_1 + *param_2) != '\0') {
                    if (0x4f < local_14 + 5) {
                      printf("\r\n%*.*s",local_18,local_18,"");
                      local_14 = local_18;
                    }
                    if (*(char *)(param_1 + *param_2) == '\n') {
                      iVar4 = printf("\'\\n\',");
                      local_14 = local_14 + iVar4;
                    }
                    else if (*(char *)(param_1 + *param_2) == '\r') {
                      iVar4 = printf("\'\\r\',");
                      local_14 = local_14 + iVar4;
                    }
                    else {
                      iVar4 = printf("\'%c\',",*(uchar *)(param_1 + *param_2));
                      local_14 = local_14 + iVar4;
                    }
                    *param_2 = *param_2 + 1;
                  }
                  *param_2 = *param_2 + 1;
                  if (0x4f < local_14 + 2) {
                    printf("\r\n%*.*s",local_18,local_18,"");
                    local_14 = local_18;
                  }
                  iVar4 = printf("0");
                  local_14 = local_14 + iVar4;
                  break;
                case 1:
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_38 = (uint)bVar5;
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_38 = ~(~(local_38 << 0x18) >> 0x18);
                  }
                  if ((local_2c & 0xf) != 1) {
                    iVar4 = printf("LC1(%d)",local_38);
                    local_14 = local_14 + iVar4;
                  }
                  break;
                case 2:
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_38 = (uint)CONCAT11(bVar5,uVar1);
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_38 = ~(~(local_38 << 0x10) >> 0x10);
                  }
                  if ((local_2c & 0xf) != 1) {
                    iVar4 = printf("LC2(%d)",local_38);
                    local_14 = local_14 + iVar4;
                  }
                  break;
                case 3:
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar2 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar3 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_38 = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                      CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                  *param_2 = *param_2 + 1;
                  if ((local_2c & 0xf) != 1) {
                    iVar4 = printf("LC4(%ld)",local_38);
                    local_14 = local_14 + iVar4;
                  }
                }
              }
              else {
                bVar5 = *(byte *)(param_1 + *param_2);
                local_38 = (uint)bVar5;
                *param_2 = *param_2 + 1;
                if ((bVar5 & 0x80) != 0) {
                  local_38 = ~(~(local_38 << 0x18) >> 0x18);
                }
                iVar4 = printf("LAB1(%d)",local_38 & 0xff);
                local_14 = local_14 + iVar4;
              }
            }
            else {
              if ((local_25 & 0x20) == 0) {
                iVar4 = printf("LV");
                local_14 = local_14 + iVar4;
              }
              else {
                iVar4 = printf("GV");
                local_14 = local_14 + iVar4;
              }
              bVar5 = local_25 & 7;
              if (bVar5 == 2) {
                uVar1 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                local_38 = (uint)CONCAT11(*(undefined1 *)(param_1 + *param_2),uVar1);
                *param_2 = *param_2 + 1;
                iVar4 = printf("2(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
              else if (bVar5 == 3) {
                uVar1 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                uVar2 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                uVar3 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                local_38 = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                    CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                *param_2 = *param_2 + 1;
                iVar4 = printf("4(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
              else if (bVar5 == 1) {
                local_38 = (uint)*(byte *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                iVar4 = printf("1(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
            }
            if ((local_25 & 0x10) == 0) {
              if ((local_25 & 8) == 0) {
                iVar4 = printf(",");
                local_14 = local_14 + iVar4;
              }
              else {
                iVar4 = printf("),");
                local_14 = local_14 + iVar4;
              }
            }
            else {
              iVar4 = printf("),");
              local_14 = local_14 + iVar4;
            }
          }
          else {
            if ((local_25 & 0x40) == 0) {
              local_38 = local_25 & 0x3f;
              if ((local_25 & 0x20) != 0) {
                local_38 = ~(~((uint)local_25 << 0x1a) >> 0x1a);
              }
              if ((local_2c & 0xf) != 1) {
                iVar4 = printf("LC0(%d)",local_38);
                local_14 = local_14 + iVar4;
              }
            }
            else if ((local_25 & 0x20) == 0) {
              iVar4 = printf("LV0(%u)",local_25 & 0x1f);
              local_14 = local_14 + iVar4;
            }
            else {
              iVar4 = printf("GV0(%u)",local_25 & 0x1f);
              local_14 = local_14 + iVar4;
            }
            if ((local_2c & 0xf) != 1) {
              iVar4 = printf(",");
              local_14 = local_14 + iVar4;
            }
          }
          if ((local_28 == 2) && ((local_25 & 0x40) == 0)) {
            local_1d = (char)*local_24;
          }
          if (local_1d != '\0') {
            local_1d = local_1d + -1;
            local_2c = 10;
          }
        }
      } while ((local_28 != 0) || (local_1d != '\0'));
    }
    puts("\r");
  }
  return local_34;
}



/* ---------------------------------------------------------------- */
/* cValidateDisassembleProgram @ 00011c88  (2004 bytes) */

undefined4 cValidateDisassembleProgram(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  double param2;
  ulong local_4c;
  undefined4 local_48;
  ulong local_44;
  ushort local_3e;
  ulong local_3c;
  ulong local_38;
  uint local_34;
  int local_30;
  ushort local_2c;
  char local_29;
  uint local_28;
  byte local_21;
  uint local_20;
  int local_1c;
  int local_18;
  ushort local_12;
  
  local_48 = 0;
  local_18 = param_2 + 4;
  local_12 = *(ushort *)(param_2 + 10);
  local_44 = *(ulong *)(param_2 + 4);
  local_1c = param_2;
  printf("\r\n//****************************************************************************");
  printf("\r\n// Disassembler Listing");
  printf("\r\n//****************************************************************************");
  puts("\r\n\nUBYTE     prg[] =\r\n{\r");
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  iVar1 = cValidateGetErrorIndex();
  if ((iVar1 != 0) && (uVar2 = cValidateGetErrorIndex(), uVar2 < 0x10)) {
    printf("ERROR ");
  }
  uVar3 = __aeabi_ui2f(*(undefined2 *)(local_1c + 8));
  uVar3 = __aeabi_fdiv(uVar3,0x42c80000);
  param2 = (double)__aeabi_f2d(uVar3);
  printf("  /* %4u */  PROGRAMHeader(%.2f,%d,%d),\r\n",local_34,param2,
         (uint)*(ushort *)(local_1c + 10),*(int *)(local_1c + 0xc));
  local_34 = local_34 + 0x10;
  for (local_3e = 1; local_3e <= local_12; local_3e = local_3e + 1) {
    uVar2 = cValidateGetErrorIndex();
    if ((local_34 <= uVar2) && (uVar2 = cValidateGetErrorIndex(), uVar2 < local_34 + 0xc)) {
      printf("ERROR ");
    }
    if (*(short *)(local_18 + (uint)local_3e * 0xc + 4) == 0) {
      if (*(short *)(local_18 + (uint)local_3e * 0xc + 6) == 1) {
        if (*(int *)(local_18 + (uint)local_3e * 0xc) == local_30) {
          ValidateInstance._0_4_ =
               printf("  /* %4u */  SUBCALLHeader(%u,%u),",local_34,
                      *(uint *)(local_18 + (uint)local_3e * 0xc),
                      *(uint *)(local_18 + (uint)local_3e * 0xc + 8));
        }
        else {
          ValidateInstance._0_4_ =
               printf("  /* %4u */  SUBCALLHeader(%u,%u),",local_34,
                      *(uint *)(local_18 + (uint)local_3e * 0xc),
                      *(uint *)(local_18 + (uint)local_3e * 0xc + 8));
        }
      }
      else {
        ValidateInstance._0_4_ =
             printf("  /* %4u */  VMTHREADHeader(%u,%u),",local_34,
                    *(uint *)(local_18 + (uint)local_3e * 0xc),
                    *(uint *)(local_18 + (uint)local_3e * 0xc + 8));
      }
    }
    else {
      ValidateInstance._0_4_ =
           printf("  /* %4u */  BLOCKHeader(%u,%u,%u),",local_34,
                  *(uint *)(local_18 + (uint)local_3e * 0xc),
                  (uint)*(ushort *)(local_18 + (uint)local_3e * 0xc + 4),
                  (uint)*(ushort *)(local_18 + (uint)local_3e * 0xc + 6));
    }
    ValidateInstance._0_4_ = 0x29 - (int)ValidateInstance;
    if (*(int *)(local_18 + (uint)local_3e * 0xc) == local_30) {
      printf("%*.*s// Object %-3u (Alias for object %u)\r\n",(int)ValidateInstance,
             (int)ValidateInstance," ",(uint)local_3e,(uint)local_2c);
    }
    else {
      printf("%*.*s// Object %-3u\r\n",(int)ValidateInstance,(int)ValidateInstance," ",
             (uint)local_3e);
    }
    ValidateInstance._0_4_ = 0;
    local_30 = *(int *)(local_18 + (uint)local_3e * 0xc);
    local_2c = local_3e;
    local_34 = local_34 + 0xc;
  }
  for (local_3e = 1; local_3e <= local_12; local_3e = local_3e + 1) {
    local_3c = *(ulong *)(local_18 + (uint)local_3e * 0xc);
    if (local_3e == local_12) {
      local_38 = local_44;
    }
    else {
      local_38 = *(ulong *)(local_18 + (local_3e + 1) * 0xc);
    }
    if (*(short *)(local_18 + (uint)local_3e * 0xc + 4) == 0) {
      if (*(short *)(local_18 + (uint)local_3e * 0xc + 6) == 1) {
        printf("\r\n  /* Object %2d (SUBCALL) [%lu..%lu] */\r\n\n",(uint)local_3e,local_3c,local_38)
        ;
        iVar1 = (int)ValidateInstance;
        iVar4 = printf("  /* %4d */  ",local_3c);
        ValidateInstance._0_4_ = iVar1 + iVar4;
        local_28 = (uint)*(byte *)(param_2 + local_3c);
        local_3c = local_3c + 1;
        printf("%u,",local_28);
        for (; local_28 != 0; local_28 = local_28 - 1) {
          local_21 = *(byte *)(param_2 + local_3c);
          local_3c = local_3c + 1;
          if ((char)local_21 < '\0') {
            printf("IN_");
          }
          if ((local_21 & 0x40) != 0) {
            printf("OUT_");
          }
          switch(local_21 & 7) {
          case 0:
            printf("8,");
            break;
          case 1:
            printf("16,");
            break;
          case 2:
            printf("32,");
            break;
          case 3:
            printf("F,");
            break;
          case 4:
            local_20 = (uint)*(byte *)(param_2 + local_3c);
            local_3c = local_3c + 1;
            printf("(%d),",local_20);
          }
        }
        puts("\r\n");
      }
      else {
        printf("\r\n  /* Object %2d (VMTHREAD) [%lu..%lu] */\r\n\n",(uint)local_3e,local_3c,local_38
              );
      }
    }
    else {
      printf("\r\n  /* Object %2d (BLOCK) [%lu..%lu] */\r\n\n",(uint)local_3e,local_3c,local_38);
    }
    ValidateInstance._0_4_ = 0;
    local_4c = local_3c;
    local_29 = '\0';
    while (((local_38 == 0 || (local_4c < local_38)) && (local_29 == '\0'))) {
      local_29 = cValidateDisassemble(param_2,&local_4c,param_3);
    }
    local_34 = local_4c;
  }
  puts("};\r");
  puts("\r\n//****************************************************************************\r\n");
  return local_48;
}



/* ---------------------------------------------------------------- */
/* cValidateCheckAlignment @ 000124e0  (208 bytes) */

undefined4 cValidateCheckAlignment(uint param_1,char param_2)

{
  if (param_2 == '\t') {
    if ((param_1 & 1) == 0) {
      return 0;
    }
    return 2;
  }
  if ('\b' < param_2) {
    if (param_2 == '\n') {
      if ((param_1 & 3) == 0) {
        return 0;
      }
      return 2;
    }
    if (param_2 == '\v') {
      if ((param_1 & 3) == 0) {
        return 0;
      }
      return 2;
    }
  }
  return 0;
}



/* ---------------------------------------------------------------- */
/* cValidateBytecode @ 000125b0  (3588 bytes) */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

int cValidateBytecode(int param_1,int *param_2,int param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  byte bVar5;
  uint local_2c;
  int local_28;
  int local_24;
  uint local_20;
  uint local_1c;
  char local_18;
  byte local_17;
  byte local_16;
  byte local_15;
  uint *local_14;
  char local_e;
  char local_d;
  uint local_c;
  
  local_28 = 2;
  local_24 = 0;
  local_20 = (uint)*(byte *)(param_1 + *param_2);
  if (*(int *)(OpCodes + local_20 * 8 + 4) != 0) {
    local_e = '\0';
    local_d = '\0';
    *param_2 = *param_2 + 1;
    if ((local_20 == 0) || (local_20 == 10)) {
      if (local_20 == 10) {
        local_28 = 4;
      }
    }
    else {
      local_28 = 2;
      if (local_20 == 0x42) {
        local_c = 0;
      }
      local_1c = *(uint *)(OpCodes + local_20 * 8);
      do {
        local_16 = (byte)local_1c & 0xf;
        if ((local_1c & 0xf) == 0) {
          local_28 = 0;
        }
        if (local_16 == 1) {
          local_18 = (char)*local_14;
          local_17 = (byte)(local_1c >> 4) & 0xf;
          local_1c = 0;
          if ((local_18 < '!') &&
             (*(int *)(SubCodes + ((uint)local_17 * 0x21 + (int)local_18) * 8 + 4) != 0)) {
            local_1c = *(uint *)(SubCodes + ((uint)local_17 * 0x21 + (int)local_18) * 8);
            local_28 = 0;
          }
        }
        if (local_16 == 4) {
          local_1c = local_1c >> 4 & 0xf;
          for (local_c = *local_14; local_c != 0; local_c = local_c - 1) {
            local_2c = 0;
            local_14 = &local_2c;
            local_15 = *(byte *)(param_1 + *param_2);
            *param_2 = *param_2 + 1;
            local_24 = 0;
            if ((char)local_15 < '\0') {
              if ((local_15 & 0x40) == 0) {
                if ((local_15 & 0x20) == 0) {
                  switch(local_15 & 7) {
                  case 0:
                  case 4:
                    while (*(char *)(param_1 + *param_2) != '\0') {
                      *param_2 = *param_2 + 1;
                    }
                    *param_2 = *param_2 + 1;
                    break;
                  case 1:
                    bVar5 = *(byte *)(param_1 + *param_2);
                    local_2c = (uint)bVar5;
                    *param_2 = *param_2 + 1;
                    if ((bVar5 & 0x80) != 0) {
                      local_2c = ~(~(local_2c << 0x18) >> 0x18);
                    }
                    break;
                  case 2:
                    uVar1 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    bVar5 = *(byte *)(param_1 + *param_2);
                    local_2c = (uint)CONCAT11(bVar5,uVar1);
                    *param_2 = *param_2 + 1;
                    if ((bVar5 & 0x80) != 0) {
                      local_2c = ~(~(local_2c << 0x10) >> 0x10);
                    }
                    break;
                  case 3:
                    uVar1 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    uVar2 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    uVar3 = *(undefined1 *)(param_1 + *param_2);
                    *param_2 = *param_2 + 1;
                    local_2c = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                        CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                    *param_2 = *param_2 + 1;
                  }
                }
                else {
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_2c = (uint)bVar5;
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_2c = ~(~(local_2c << 0x18) >> 0x18);
                  }
                }
              }
              else {
                bVar5 = local_15 & 7;
                if (bVar5 == 2) {
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_2c = (uint)CONCAT11(*(undefined1 *)(param_1 + *param_2),uVar1);
                  *param_2 = *param_2 + 1;
                }
                else if (bVar5 == 3) {
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar2 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar3 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_2c = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                      CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                  *param_2 = *param_2 + 1;
                }
                else if (bVar5 == 1) {
                  local_2c = (uint)*(byte *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                }
              }
            }
            else if ((local_15 & 0x40) == 0) {
              local_2c = local_15 & 0x3f;
              if ((local_15 & 0x20) != 0) {
                local_2c = ~(~((uint)local_15 << 0x1a) >> 0x1a);
              }
            }
            else {
              local_2c = local_15 & 0x3f;
            }
            if ((((7 < local_1c) && (local_1c < 0xb)) &&
                (*(int *)(ParMin + (local_16 - 8) * 4) <= (int)local_2c)) &&
               ((int)local_2c <= *(int *)(ParMax + (local_16 - 8) * 4))) {
              local_28 = 0;
            }
            if (((local_1c == 0xb) && (iVar4 = __aeabi_fcmpge(local_2c,0xcf000000), iVar4 != 0)) &&
               (iVar4 = __aeabi_fcmple(*local_14,0x4f000000), iVar4 != 0)) {
              local_28 = 0;
            }
            if (local_1c == 0xf) {
              local_28 = 0;
            }
          }
          local_1c = 0;
        }
        if (((7 < local_16) || (local_16 == 2)) || (local_16 == 3)) {
          local_2c = 0;
          local_14 = &local_2c;
          local_15 = *(byte *)(param_1 + *param_2);
          *param_2 = *param_2 + 1;
          local_24 = 0;
          if ((char)local_15 < '\0') {
            if ((local_15 & 0x40) == 0) {
              if ((local_15 & 0x20) == 0) {
                switch(local_15 & 7) {
                case 0:
                case 4:
                  while (*(char *)(param_1 + *param_2) != '\0') {
                    *param_2 = *param_2 + 1;
                  }
                  *param_2 = *param_2 + 1;
                  break;
                case 1:
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_2c = (uint)bVar5;
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_2c = ~(~(local_2c << 0x18) >> 0x18);
                  }
                  break;
                case 2:
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  bVar5 = *(byte *)(param_1 + *param_2);
                  local_2c = (uint)CONCAT11(bVar5,uVar1);
                  *param_2 = *param_2 + 1;
                  if ((bVar5 & 0x80) != 0) {
                    local_2c = ~(~(local_2c << 0x10) >> 0x10);
                  }
                  break;
                case 3:
                  uVar1 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar2 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  uVar3 = *(undefined1 *)(param_1 + *param_2);
                  *param_2 = *param_2 + 1;
                  local_2c = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                      CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                  *param_2 = *param_2 + 1;
                }
              }
              else {
                bVar5 = *(byte *)(param_1 + *param_2);
                local_2c = (uint)bVar5;
                *param_2 = *param_2 + 1;
                if ((bVar5 & 0x80) != 0) {
                  local_2c = ~(~(local_2c << 0x18) >> 0x18);
                }
              }
            }
            else {
              bVar5 = local_15 & 7;
              if (bVar5 == 2) {
                uVar1 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                local_2c = (uint)CONCAT11(*(undefined1 *)(param_1 + *param_2),uVar1);
                *param_2 = *param_2 + 1;
              }
              else if (bVar5 == 3) {
                uVar1 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                uVar2 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                uVar3 = *(undefined1 *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
                local_2c = CONCAT13(*(undefined1 *)(param_1 + *param_2),
                                    CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
                *param_2 = *param_2 + 1;
              }
              else if (bVar5 == 1) {
                local_2c = (uint)*(byte *)(param_1 + *param_2);
                *param_2 = *param_2 + 1;
              }
            }
          }
          else if ((local_15 & 0x40) == 0) {
            local_2c = local_15 & 0x3f;
            if ((local_15 & 0x20) != 0) {
              local_2c = ~(~((uint)local_15 << 0x1a) >> 0x1a);
            }
          }
          else {
            local_2c = local_15 & 0x3f;
          }
          if ((local_15 & 0x40) == 0) {
            if ((((7 < local_16) && (local_16 < 0xb)) &&
                (*(int *)(ParMin + (local_16 - 8) * 4) <= (int)local_2c)) &&
               ((int)local_2c <= *(int *)(ParMax + (local_16 - 8) * 4))) {
              local_28 = 0;
            }
            if (local_16 == 0xb) {
              local_28 = 0;
            }
          }
          else {
            local_28 = 0;
          }
          if (local_16 == 0xf) {
            local_28 = 0;
          }
          if (((local_16 == 2) && (local_d = '\x01', (local_15 & 0x40) == 0)) &&
             ((-1 < (int)local_2c && ((int)local_2c < 0x80)))) {
            local_e = (char)local_2c;
            local_28 = 0;
          }
          if (((local_16 == 3) && ((local_15 & 0x40) == 0)) &&
             ((-1 < (int)local_2c && ((int)local_2c < 0x20)))) {
            if (param_3 != 0) {
              *(int *)(param_3 + local_2c * 4) = *param_2;
            }
            local_28 = 0;
          }
          if (local_d == '\0') {
            if ((char)local_15 < '\0') {
              if ((local_15 & 0x40) != 0) {
                if ((local_15 & 0x10) == 0) {
                  local_24 = cValidateCheckAlignment(local_2c,(int)(char)local_16);
                }
                else {
                  local_24 = cValidateCheckAlignment(local_2c,9);
                }
              }
            }
            else if ((local_15 & 0x40) != 0) {
              local_24 = cValidateCheckAlignment(local_2c,(int)(char)local_16);
            }
          }
          local_1c = local_1c >> 4;
          if (local_e != '\0') {
            local_e = local_e + -1;
            local_1c = 10;
          }
        }
        if (local_24 != 0) {
          local_28 = 2;
        }
      } while ((local_16 != 0) && (local_28 == 0));
    }
  }
  return local_28;
}



/* ---------------------------------------------------------------- */
/* cValidateProgram @ 000133f4  (932 bytes) */

undefined4 cValidateProgram(undefined2 param_1,int param_2,undefined4 param_3,char param_4)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  uint local_30;
  int local_2c;
  int local_28;
  uint local_24;
  ushort local_1e;
  int local_1c;
  int local_18;
  ushort local_12;
  uint local_10;
  char local_a;
  byte local_9;
  
  local_10 = 0;
  cValidateSetErrorIndex(0);
  local_24 = *(uint *)(param_2 + 4);
  local_1e = *(ushort *)(param_2 + 10);
  local_30 = (uint)local_1e * 0xc + 0x10;
  local_28 = param_2;
  if ((local_24 < local_30) || (local_1e == 0)) {
    cValidateSetErrorIndex(4);
  }
  else {
    local_18 = param_2 + 4;
    local_1c = 0;
    for (local_12 = 1; local_12 <= local_1e; local_12 = local_12 + 1) {
      local_1c = *(int *)(local_18 + (uint)local_12 * 0xc) + local_1c;
    }
    local_2c = 0;
    local_12 = 1;
    while ((local_12 <= local_1e && (local_2c == 0))) {
      if (*(int *)(local_18 + (uint)local_12 * 0xc) == 0) {
        *(uint *)(local_18 + (uint)local_12 * 0xc) = local_30;
      }
      if ((*(short *)(local_18 + (uint)local_12 * 0xc + 4) == 0) &&
         (*(short *)(local_18 + (uint)local_12 * 0xc + 6) == 1)) {
        if (*(uint *)(local_18 + (uint)local_12 * 0xc) < local_30) {
          local_2c = 4;
        }
        else {
          pcVar3 = (char *)(param_2 + local_30);
          local_30 = local_30 + 1;
          for (local_a = *pcVar3; local_a != '\0'; local_a = local_a + -1) {
            local_9 = *(byte *)(param_2 + local_30);
            uVar1 = local_30 + 1;
            if ((local_9 & 7) == 4) {
              uVar1 = local_30 + 2;
            }
            local_30 = uVar1;
          }
        }
      }
      while ((local_2c == 0 && (local_30 < local_24))) {
        local_10 = local_30;
        local_2c = cValidateBytecode(param_2,&local_30,param_3);
      }
      if (local_2c == 2) {
        cValidateSetErrorIndex(local_10);
      }
      else {
        local_2c = 0;
      }
      local_12 = local_12 + 1;
    }
    if (local_30 != local_24) {
      cValidateSetErrorIndex(local_10);
    }
  }
  if ((*(ushort *)(local_28 + 8) < 0x6e) && (*(short *)(local_28 + 8) != 0)) {
    cValidateSetErrorIndex(8);
  }
  if (param_4 != '\0') {
    cValidateDisassembleProgram(param_1,param_2,param_3);
  }
  iVar2 = cValidateGetErrorIndex();
  if (iVar2 == 0) {
    local_2c = 0;
  }
  else {
    iVar2 = cValidateGetErrorIndex();
    if (iVar2 == 8) {
      local_2c = 0;
    }
    else {
      local_2c = 2;
    }
  }
  return local_2c;
}



