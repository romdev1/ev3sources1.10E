/*
 *  d_usbhost.c  --  /dev/lms_usbhost
 *
 *  Reconstructed from d_usbhost.ko of firmware 1.10E.
 *
 *  The device is a one-line information node: reading it returns the name of
 *  the module, writing is accepted and ignored.  Real USB host handling is
 *  done by the kernel's USB stack plus d_usbdev.ko; this module only gives
 *  user space a handle that says "the host driver is loaded".
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <linux/ioport.h>
#include  <asm/gpio.h>
#include  <asm/io.h>
#include  <linux/module.h>
#include  <linux/miscdevice.h>
#include  <asm/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("The LEGO Group");
MODULE_DESCRIPTION(MODULE_NAME);
MODULE_SUPPORTED_DEVICE(DEVICE1_NAME);

module_init(ModuleInit);
module_exit(ModuleExit);


#define   MODULE_NAME         "usbhost_module"
#define   DEVICE1_NAME        "lms_usbhost"


/*  The pin-mux table is linked in but never used by this module:
 *  it is only there because it comes from a shared header.  [sym: MuxRegMap]
 */

typedef struct
{
  unsigned int   Pin;
  unsigned short Reg;
  unsigned short Pad;
  unsigned int   And;
  unsigned int   Or;
} MUXREG;

MUXREG    MuxRegMap[] =
{
  { 0x01, 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  { 0x02, 0x001, 0, 0xFF0FFFFF, 0x00800000 },
  /* ... full table identical to d_power.ko, 129 entries + terminator ... */
  { 0xA3, 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  Device                                                             */
/* ------------------------------------------------------------------ */

int       Device1Ioctl(struct inode *inode, struct file *file,
                       unsigned int cmd, unsigned long arg);
ssize_t   Device1Read(struct file *file, char *buffer, size_t length,
                      loff_t *offset);
ssize_t   Device1Write(struct file *file, const char *buffer, size_t length,
                       loff_t *offset);

static struct file_operations Device1Entries =
{
  .owner  =  THIS_MODULE,
  .read   =  Device1Read,
  .write  =  Device1Write,
  .ioctl  =  Device1Ioctl,
};

static struct miscdevice Device1 =
{
  .minor  =  MISC_DYNAMIC_MINOR,
  .name   =  DEVICE1_NAME,
  .fops   =  &Device1Entries,
};


/*  Writing is accepted and ignored; the length is reported back.  */
ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  return length;
}


/*  Reading always answers with the module name.  */
ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  return snprintf(buffer, length, "%s\r", DEVICE1_NAME);
}


/* ------------------------------------------------------------------ */
/*  Module load / unload                                               */
/* ------------------------------------------------------------------ */

int ModuleInit(void)
{
  int   Result;

  Result = misc_register(&Device1);
  if (Result != 0)
  {
    printk("  %s device register failed\n", DEVICE1_NAME);
  }

  return 0;
}


void ModuleExit(void)
{
  misc_deregister(&Device1);
}
