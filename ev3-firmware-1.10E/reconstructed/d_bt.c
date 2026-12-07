/*
 *  d_bt.c  --  Bluetooth pin control and the update trigger
 *
 *  Reconstructed from d_bt.ko of firmware 1.10E.
 *
 *  Two misc devices:
 *    /dev/lms_bt      - one GPIO in / one GPIO out, used to reset and wake
 *                       the Bluetooth chip
 *    /dev/lms_update  - writing anything puts 0x5555AAAA into the boot ROM
 *                       scratch word, which makes the next reset enter the
 *                       firmware update mode instead of booting Linux
 *
 *  Globals, tables, strings and the two magic addresses come from the
 *  binary.  The pin names below are inferred: the module has no strings
 *  for them.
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
MODULE_SUPPORTED_DEVICE(DEVICE2_NAME);

module_init(ModuleInit);
module_exit(ModuleExit);


/*  Board support, provided by the kernel (arch/arm/mach-davinci)  */
extern char                  *da8xx_syscfg0_base;
extern void                  *davinci_ioremap(unsigned long phys, unsigned int size, int flags);
extern void                   davinci_iounmap(void *addr);


#define   MODULE_NAME         "bluetooth_module"
#define   DEVICE1_NAME        "lms_bt"
#define   DEVICE2_NAME        "lms_update"


/* ------------------------------------------------------------------ */
/*  Hardware platform selector                                         */
/* ------------------------------------------------------------------ */

enum      HwTypes
{
  EP1   = 0,
  EP1B,
  FINAL,
  FINALB,
  EP2,
  HW_TYPES
};


/* ------------------------------------------------------------------ */
/*  GPIO description                                                   */
/* ------------------------------------------------------------------ */

#define   GPx_y(x,y)          (((x) << 4) | (y))

#define   GPIO_DIR            0
#define   GPIO_OUT_DATA       1
#define   GPIO_SET_DATA       2
#define   GPIO_CLR_DATA       3
#define   GPIO_IN_DATA        4

typedef struct
{
  int                    Pin;
  volatile unsigned int *Reg;
  unsigned int           Mask;
} INPIN;

typedef struct
{
  unsigned int   Pin;
  unsigned short Reg;
  unsigned short Pad;
  unsigned int   And;
  unsigned int   Or;
} MUXREG;

enum      BluetoothPins
{
  BT_STATUS,                     /* [inferred] input  */
  BT_WAKE,                       /* [inferred] output, driven high at load  */
  BT_RESET,                      /* [inferred] output, driven low at load   */
  BLUETOOTH_PINS
};


/* ------------------------------------------------------------------ */
/*  Tables                                                             */
/* ------------------------------------------------------------------ */

/*  All three board revisions use the same three pins.  [sym]  */
INPIN     EP2_BluetoothPin[BLUETOOTH_PINS] =
{
  { GPx_y(5, 7)  , NULL, 0 },
  { GPx_y(4, 14) , NULL, 0 },
  { GPx_y(3, 3)  , NULL, 0 }
};

INPIN     FINALB_BluetoothPin[BLUETOOTH_PINS] =
{
  { GPx_y(5, 7)  , NULL, 0 },
  { GPx_y(4, 14) , NULL, 0 },
  { GPx_y(3, 3)  , NULL, 0 }
};

INPIN     FINAL_BluetoothPin[BLUETOOTH_PINS] =
{
  { GPx_y(5, 7)  , NULL, 0 },
  { GPx_y(4, 14) , NULL, 0 },
  { GPx_y(3, 3)  , NULL, 0 }
};

INPIN     *pBluetoothPin[] =
{
  [FINAL]     =   FINAL_BluetoothPin,
  [FINALB]    =   FINALB_BluetoothPin,
  [EP2]       =   EP2_BluetoothPin,
};

MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(0, 2)  , 0x001, 0, 0xFF0FFFFF, 0x00800000 },
  /* ... 129 entries, identical to d_power.ko ... */
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  Module state                                                       */
/* ------------------------------------------------------------------ */

#define   GPIO_BASE_ADDR      0x01E26000
#define   GPIO_BASE_SIZE      0xD8

/*  Boot ROM scratch area.  Writing UPDATE_MAGIC at +2 selects update mode.  */
#define   LOCAL_RAM_ADDR      0xFFFF1FFA
#define   LOCAL_RAM_SIZE      6
#define   UPDATE_MAGIC        0x5555AAAA

#define   SYSCFG_KICK0R       0x38
#define   SYSCFG_KICK1R       0x3C
#define   SYSCFG_KICK0        0x83E70B13
#define   SYSCFG_KICK1        0x95A4F1E0
#define   SYSCFG_PINMUX       0x120

unsigned int  GpioBase = 0;            /* [sym] */
char         *HwId     = "03";         /* [sym] */
int           Hw       = 0;            /* [sym] */
char         *pLocalRam = 0;           /* [sym] */

module_param(HwId, charp, 0);


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void      InitGpio(void);
void      SetGpio(int Pin);

int       Device1Ioctl(struct inode *inode, struct file *file,
                       unsigned int cmd, unsigned long arg);
ssize_t   Device1Read(struct file *file, char *buffer, size_t length,
                      loff_t *offset);
ssize_t   Device1Write(struct file *file, const char *buffer, size_t length,
                       loff_t *offset);
ssize_t   Device2Read(struct file *file, char *buffer, size_t length,
                      loff_t *offset);
ssize_t   Device2Write(struct file *file, const char *buffer, size_t length,
                       loff_t *offset);


/* ------------------------------------------------------------------ */
/*  Devices                                                            */
/* ------------------------------------------------------------------ */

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

static struct file_operations Device2Entries =
{
  .owner  =  THIS_MODULE,
  .read   =  Device2Read,
  .write  =  Device2Write,
  .ioctl  =  Device1Ioctl,
};

static struct miscdevice Device2 =
{
  .minor  =  MISC_DYNAMIC_MINOR,
  .name   =  DEVICE2_NAME,
  .fops   =  &Device2Entries,
};


/* ------------------------------------------------------------------ */
/*  /dev/lms_bt                                                        */
/* ------------------------------------------------------------------ */

/*  Reading returns the state of BT_STATUS as a single byte, 0 or 1.  */
ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  if ((pBluetoothPin[Hw][BT_STATUS].Mask &
       pBluetoothPin[Hw][BT_STATUS].Reg[GPIO_IN_DATA]) == 0)
  {
    buffer[0] = 0;
  }
  else
  {
    buffer[0] = 1;
  }

  return 1;
}


/*  Two bytes are expected:  <action> <pin index>
 *
 *    action 0  ->  drive the pin low  and make it an output
 *    action 1  ->  drive the pin high and make it an output
 *    action 2+ ->  make the pin an input
 */
ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  unsigned char  Action;
  unsigned char  Index;

  if (access_ok(VERIFY_READ, buffer, length))
  {
    __copy_from_user(&Action, buffer, length);
  }
  else if (length != 0)
  {
    __memzero(&Action, length);
  }

  Index = *(unsigned char *)(&Action + 1);

  if (Index >= BLUETOOTH_PINS)
  {
    return length;
  }

  if (Action == 0)
  {
    pBluetoothPin[Hw][Index].Reg[GPIO_CLR_DATA] = pBluetoothPin[Hw][Index].Mask;
    pBluetoothPin[Hw][Index].Reg[GPIO_DIR] &= ~pBluetoothPin[Hw][Index].Mask;
  }
  else if (Action == 1)
  {
    pBluetoothPin[Hw][Index].Reg[GPIO_SET_DATA] = pBluetoothPin[Hw][Index].Mask;
    pBluetoothPin[Hw][Index].Reg[GPIO_DIR] &= ~pBluetoothPin[Hw][Index].Mask;
  }
  else
  {
    pBluetoothPin[Hw][Index].Reg[GPIO_DIR] |= pBluetoothPin[Hw][Index].Mask;
  }

  return length;
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_update                                                    */
/* ------------------------------------------------------------------ */

/*  Reading returns the two bytes in front of the magic word.  */
ssize_t Device2Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  buffer[0] = pLocalRam[0];
  buffer[1] = pLocalRam[1];

  return 1;
}


/*  Any write arms the update mode.  */
ssize_t Device2Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  *(unsigned int *)(pLocalRam + 2) = UPDATE_MAGIC;

  return 1;
}


/* ------------------------------------------------------------------ */
/*  GPIO helpers                                                       */
/* ------------------------------------------------------------------ */

void SetGpio(int Pin)
{
  int      i;
  volatile unsigned int *Reg;

  for (i = 0; ; i++)
  {
    if (MuxRegMap[i].Pin == 0xFFFFFFFF)
    {
      printk("    GP%d_%-2d Not found (Const no. %d, Tmp = %d)\n",
             Pin >> 4, Pin & 0x0F, Pin, i);
      return;
    }
    if (MuxRegMap[i].Pin == Pin)
    {
      break;
    }
  }

  Reg = (volatile unsigned int *)
        (da8xx_syscfg0_base + SYSCFG_PINMUX + MuxRegMap[i].Reg * 4);

  *Reg = (*Reg & MuxRegMap[i].And) | MuxRegMap[i].Or;
}


void InitGpio(void)
{
  int   i;

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;

  for (i = 0; i < BLUETOOTH_PINS; i++)
  {
    pBluetoothPin[Hw][i].Reg  = (volatile unsigned int *)
                                (GpioBase + (pBluetoothPin[Hw][i].Pin >> 5) * 0x28 + 0x10);
    pBluetoothPin[Hw][i].Mask = 1 << (pBluetoothPin[Hw][i].Pin & 0x1F);
    SetGpio(pBluetoothPin[Hw][i].Pin);
  }

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = 0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = 0;
}


/* ------------------------------------------------------------------ */
/*  Module load / unload                                               */
/* ------------------------------------------------------------------ */

int ModuleInit(void)
{
  int   Result;

  Hw = (HwId[0] - '0') * 10 + (HwId[1] - '0');
  if (Hw < FINAL)
  {
    Hw = FINAL;
  }
  if (Hw > EP2)
  {
    Hw = EP2;
  }

  request_mem_region(LOCAL_RAM_ADDR, 4, MODULE_NAME);
  pLocalRam = (char *)davinci_ioremap(LOCAL_RAM_ADDR, LOCAL_RAM_SIZE, 0);

  request_mem_region(GPIO_BASE_ADDR, GPIO_BASE_SIZE, MODULE_NAME);
  GpioBase = (unsigned int)davinci_ioremap(GPIO_BASE_ADDR, GPIO_BASE_SIZE, 0);

  if (GpioBase != 0)
  {
    InitGpio();

    Result = misc_register(&Device1);
    if (Result != 0)
    {
      printk("  %s device register failed\n", DEVICE1_NAME);
    }

    Result = misc_register(&Device2);
    if (Result != 0)
    {
      printk("  %s device register failed\n", DEVICE2_NAME);
    }

    /*  Status: input  */
    pBluetoothPin[Hw][BT_STATUS].Reg[GPIO_DIR] |= pBluetoothPin[Hw][BT_STATUS].Mask;

    /*  Wake: high, output  */
    pBluetoothPin[Hw][BT_WAKE].Reg[GPIO_SET_DATA] = pBluetoothPin[Hw][BT_WAKE].Mask;
    pBluetoothPin[Hw][BT_WAKE].Reg[GPIO_DIR] &= ~pBluetoothPin[Hw][BT_WAKE].Mask;

    /*  Reset: low, output  */
    pBluetoothPin[Hw][BT_RESET].Reg[GPIO_CLR_DATA] = pBluetoothPin[Hw][BT_RESET].Mask;
    pBluetoothPin[Hw][BT_RESET].Reg[GPIO_DIR] &= ~pBluetoothPin[Hw][BT_RESET].Mask;
  }

  return 0;
}


void ModuleExit(void)
{
  /*  Wake: high, output  */
  pBluetoothPin[Hw][BT_WAKE].Reg[GPIO_SET_DATA] = pBluetoothPin[Hw][BT_WAKE].Mask;
  pBluetoothPin[Hw][BT_WAKE].Reg[GPIO_DIR] &= ~pBluetoothPin[Hw][BT_WAKE].Mask;

  /*  Reset: low, output  */
  pBluetoothPin[Hw][BT_RESET].Reg[GPIO_CLR_DATA] = pBluetoothPin[Hw][BT_RESET].Mask;
  pBluetoothPin[Hw][BT_RESET].Reg[GPIO_DIR] &= ~pBluetoothPin[Hw][BT_RESET].Mask;

  misc_deregister(&Device1);
  misc_deregister(&Device2);
}
