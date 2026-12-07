/* d_usbhost.ko : decompiled by Ghidra
   language ARM:LE:32:v8, image base 00010000 */

/* ---------------------------------------------------------------- */
/* Device1Write @ 00010000  (20 bytes) */

undefined4 Device1Write(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  return param_3;
}



/* ---------------------------------------------------------------- */
/* cleanup_module @ 00010014  (24 bytes) */

void cleanup_module(void)

{
  misc_deregister(&Device1);
  return;
}



/* ---------------------------------------------------------------- */
/* Device1Read @ 00010030  (36 bytes) */

void Device1Read(undefined4 param_1,char *param_2,size_t param_3)

{
  snprintf(param_2,param_3,"%s\r","lms_usbhost");
  return;
}



/* ---------------------------------------------------------------- */
/* init_module @ 0001005c  (48 bytes) */

undefined4 init_module(void)

{
  int iVar1;
  
  iVar1 = misc_register(&Device1);
  if (iVar1 != 0) {
    printk("  %s device register failed\n","lms_usbhost");
  }
  return 0;
}



