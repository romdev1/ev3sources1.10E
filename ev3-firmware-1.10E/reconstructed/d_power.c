/*
 *  d_power.c  --  power / GPIO module for the EV3 (lms_power)
 *
 *  Reconstructed from d_power.ko of firmware 1.10E.
 *  Every global, string and table below was recovered from the binary:
 *  symbol table, .data/.bss with relocations, .rodata.str1.1, .modinfo.
 *  Function bodies were rebuilt from the ARM disassembly.
 *
 *  Ownership notes:
 *    - names taken verbatim from the symbol table are marked [sym]
 *    - names inferred from context are marked [inferred]
 *    - the four GPIO register offsets are from the AM1808 TRM (see GPIO_*)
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

/*  Board support, provided by the kernel (arch/arm/mach-davinci).
 *  da8xx_syscfg0_base is a byte address here so that the +0x38 / +0x120
 *  offsets below read the same way they do in the binary.
 */
extern char                  *da8xx_syscfg0_base;
extern void                  *davinci_ioremap(unsigned long phys, unsigned int size, int flags);
extern void                   davinci_iounmap(void *addr);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("The LEGO Group");
MODULE_DESCRIPTION(MODULE_NAME);
MODULE_SUPPORTED_DEVICE(DEVICE1_NAME);

module_init(ModuleInit);
module_exit(ModuleExit);


/* ------------------------------------------------------------------ */
/*  Module and device names  [sym: .rodata.str1.1]                     */
/* ------------------------------------------------------------------ */

#define   MODULE_NAME         "power_module"
#define   DEVICE1_NAME        "lms_power"


/* ------------------------------------------------------------------ */
/*  Hardware platform selector  [sym: pPowerPin, FINAL, FINALB, EP2]   */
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
/*  Pins used by the power module                                      */
/* ------------------------------------------------------------------ */

enum      PowerPins
{
  P_EN,
  PENON,
  SW_RECHARGE,
  TESTPIN,
  POWER_PINS
};


/* ------------------------------------------------------------------ */
/*  GPIO description                                                   */
/* ------------------------------------------------------------------ */

/*  Pin numbering: GPx_y  ==  x * 16 + y  */
#define   GPx_y(x,y)          (((x) << 4) | (y))

/*  Offsets inside one GPIO bank, in 32-bit words.
 *  Reg points at DIR; the other registers follow it.
 *  (AM1808 / DA8xx GPIO, bank stride 0x28 bytes)
 */
#define   GPIO_DIR            0
#define   GPIO_OUT_DATA       1
#define   GPIO_SET_DATA       2
#define   GPIO_CLR_DATA       3
#define   GPIO_IN_DATA        4

typedef struct
{
  int                    Pin;      /* GPx_y, -1 == unused            */
  volatile unsigned int *Reg;      /* DIR register of the GPIO bank   */
  unsigned int           Mask;     /* bit inside the bank             */
} INPIN;

/*  One entry of the pin-mux table.
 *  Reg is the index into the SYSCFG PINMUX registers
 *  (register = da8xx_syscfg0_base + 0x120 + Reg * 4).
 */
typedef struct
{
  unsigned int   Pin;
  unsigned short Reg;
  unsigned short Pad;              /* alignment, always 0             */
  unsigned int   And;
  unsigned int   Or;
} MUXREG;


/* ------------------------------------------------------------------ */
/*  GPIO tables                                                        */
/* ------------------------------------------------------------------ */

INPIN     EP2_PowerPin[POWER_PINS] =
{
  { GPx_y(6, 5)  , NULL, 0 },      /* P_EN          */
  { GPx_y(6, 11) , NULL, 0 },      /* 5VPENON       */
  { GPx_y(8, 8)  , NULL, 0 },      /* SW_RECHARGE   */
  { GPx_y(6, 2)  , NULL, 0 }       /* ADCACK        */
};

INPIN     FINALB_PowerPin[POWER_PINS] =
{
  { GPx_y(6, 5)  , NULL, 0 },      /* P_EN          */
  { GPx_y(6, 11) , NULL, 0 },      /* 5VPENON       */
  { GPx_y(8, 8)  , NULL, 0 },      /* SW_RECHARGE   */
  { GPx_y(2, 7)  , NULL, 0 }       /* TP4           */
};

INPIN     FINAL_PowerPin[POWER_PINS] =
{
  { GPx_y(6, 5)  , NULL, 0 },      /* P_EN          */
  { GPx_y(6, 11) , NULL, 0 },      /* 5VPENON       */
  { GPx_y(8, 8)  , NULL, 0 },      /* SW_RECHARGE   */
  { GPx_y(2, 7)  , NULL, 0 }       /* TP4           */
};

INPIN     *pPowerPin[] =
{
  [FINAL]     =   FINAL_PowerPin,
  [FINALB]    =   FINALB_PowerPin,
  [EP2]       =   EP2_PowerPin,
};

/*  Working copy of the selected table.  [sym: PowerPin, .bss+0x04]  */
INPIN     PowerPin[POWER_PINS];

/*  Pin mux table for every GPIO the board can touch.  [sym: MuxRegMap] */
MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(0, 2)  , 0x001, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(0, 3)  , 0x001, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(0, 4)  , 0x001, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(0, 5)  , 0x001, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(0, 6)  , 0x001, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(0, 7)  , 0x001, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(0, 11) , 0x000, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(0, 12) , 0x000, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(0, 13) , 0x000, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(0, 14) , 0x000, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(0, 15) , 0x000, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(1, 0)  , 0x004, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(1, 8)  , 0x003, 0, 0xFFFFFFF0, 0x00000004 },
  { GPx_y(1, 9)  , 0x002, 0, 0xF0FFFFFF, 0x04000000 },
  { GPx_y(1, 10) , 0x002, 0, 0xFF0FFFFF, 0x00400000 },
  { GPx_y(1, 11) , 0x002, 0, 0xFFF0FFFF, 0x00040000 },
  { GPx_y(1, 12) , 0x002, 0, 0xFFFF0FFF, 0x00004000 },
  { GPx_y(1, 13) , 0x002, 0, 0xFFFFF0FF, 0x00000400 },
  { GPx_y(1, 14) , 0x002, 0, 0xFFFFFF0F, 0x00000040 },
  { GPx_y(1, 15) , 0x002, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(2, 0)  , 0x006, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(2, 1)  , 0x006, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(2, 2)  , 0x006, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(2, 3)  , 0x006, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(2, 4)  , 0x006, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(2, 5)  , 0x006, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(2, 6)  , 0x006, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(2, 7)  , 0x006, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(2, 8)  , 0x005, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(2, 9)  , 0x005, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(2, 10) , 0x005, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(2, 11) , 0x005, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(2, 12) , 0x005, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(2, 13) , 0x005, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(3, 0)  , 0x008, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(3, 1)  , 0x008, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(3, 2)  , 0x008, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(3, 3)  , 0x008, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(3, 4)  , 0x008, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(3, 5)  , 0x008, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(3, 6)  , 0x008, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(3, 7)  , 0x008, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(3, 8)  , 0x007, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(3, 9)  , 0x007, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(3, 10) , 0x007, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(3, 11) , 0x007, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(3, 12) , 0x007, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(3, 13) , 0x007, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(3, 14) , 0x007, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(3, 15) , 0x007, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(4, 1)  , 0x00a, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(4, 8)  , 0x009, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(4, 9)  , 0x009, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(4, 10) , 0x009, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(4, 12) , 0x009, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(4, 14) , 0x009, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(5, 0)  , 0x00c, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(5, 1)  , 0x00c, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(5, 2)  , 0x00c, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(5, 3)  , 0x00c, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(5, 4)  , 0x00c, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(5, 5)  , 0x00c, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(5, 6)  , 0x00c, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(5, 7)  , 0x00c, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(5, 8)  , 0x00b, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(5, 9)  , 0x00b, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(5, 10) , 0x00b, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(5, 11) , 0x00b, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(5, 12) , 0x00b, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(5, 13) , 0x00b, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(5, 14) , 0x00b, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(5, 15) , 0x00b, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(6, 0)  , 0x013, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(6, 1)  , 0x013, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(6, 2)  , 0x013, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(6, 3)  , 0x013, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(6, 4)  , 0x013, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(6, 5)  , 0x010, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(6, 6)  , 0x00e, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(6, 7)  , 0x00e, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(6, 8)  , 0x00d, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(6, 9)  , 0x00d, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(6, 10) , 0x00d, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(6, 11) , 0x00d, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(6, 12) , 0x00d, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(6, 13) , 0x00d, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(6, 14) , 0x00d, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(6, 15) , 0x00d, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(7, 4)  , 0x011, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(7, 8)  , 0x011, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(7, 9)  , 0x011, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(7, 10) , 0x010, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(7, 11) , 0x010, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(7, 12) , 0x010, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(7, 13) , 0x010, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(7, 14) , 0x010, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(7, 15) , 0x010, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(8, 2)  , 0x003, 0, 0xF0FFFFFF, 0x04000000 },
  { GPx_y(8, 3)  , 0x003, 0, 0xFF0FFFFF, 0x00400000 },
  { GPx_y(8, 5)  , 0x003, 0, 0xFFFF0FFF, 0x00004000 },
  { GPx_y(8, 6)  , 0x003, 0, 0xFFFFF0FF, 0x00000400 },
  { GPx_y(8, 8)  , 0x013, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(8, 9)  , 0x013, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(8, 10) , 0x012, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(8, 11) , 0x012, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(8, 12) , 0x012, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(8, 13) , 0x012, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(8, 14) , 0x012, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(8, 15) , 0x012, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(9, 1)  , 0x003, 0, 0xFF0FFFFF, 0x00200000 },
  { GPx_y(9, 2)  , 0x003, 0, 0xFFF0FFFF, 0x00020000 },
  { GPx_y(9, 3)  , 0x004, 0, 0x0FFFFFFF, 0x20000000 },
  { GPx_y(9, 4)  , 0x004, 0, 0xF0FFFFFF, 0x02000000 },
  { GPx_y(9, 5)  , 0x003, 0, 0xFFFF0FFF, 0x00001000 },
  { GPx_y(9, 6)  , 0x003, 0, 0xFFFFF0FF, 0x00000100 },
  { GPx_y(9, 7)  , 0x003, 0, 0xFFFFFFF0, 0x00000001 },
  { GPx_y(9, 8)  , 0x003, 0, 0xF0FFFFFF, 0x01000000 },
  { GPx_y(9, 9)  , 0x005, 0, 0xFF0FFFFF, 0x00100000 },
  { GPx_y(9, 10) , 0x005, 0, 0xFFF0FFFF, 0x00010000 },
  { GPx_y(9, 11) , 0x005, 0, 0xFFFFF0FF, 0x00000100 },
  { GPx_y(9, 12) , 0x005, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(9, 13) , 0x005, 0, 0xFFFFFFF0, 0x00000002 },
  { GPx_y(9, 14) , 0x005, 0, 0xFFFFFF0F, 0x00000020 },
  { GPx_y(9, 15) , 0x002, 0, 0x0FFFFFFF, 0x20000000 },
  { GPx_y(10, 0) , 0x001, 0, 0x0FFFFFFF, 0x40000000 },
  { GPx_y(10, 1) , 0x003, 0, 0xFFFFFF0F, 0x00000020 },
  { GPx_y(10, 2) , 0x002, 0, 0xFFF0FFFF, 0x00010000 },
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  Module state                                                       */
/* ------------------------------------------------------------------ */

#define   GPIO_BASE_ADDR      0x01E26000
#define   GPIO_BASE_SIZE      0xD8

/*  SYSCFG unlock (KICK) registers, needed before touching PINMUX */
#define   SYSCFG_KICK0R       0x38
#define   SYSCFG_KICK1R       0x3C
#define   SYSCFG_KICK0        0x83E70B13
#define   SYSCFG_KICK1        0x95A4F1E0
#define   SYSCFG_PINMUX       0x120

unsigned int  GpioBase = 0;            /* [sym] mapped GPIO block         */
char         *HwId     = "03";         /* [sym] module parameter          */
int           Hw       = 0;            /* [sym] selected platform         */
char          PowerOffFlag = 0;        /* [sym] set by the ioctl          */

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

int       ModuleInit(void);
void      ModuleExit(void);


/* ------------------------------------------------------------------ */
/*  Device registration                                                */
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


/* ------------------------------------------------------------------ */
/*  /dev/lms_power                                                     */
/* ------------------------------------------------------------------ */

/*  Any ioctl asks the module to cut the power on unload.  */
int Device1Ioctl(struct inode *inode, struct file *file,
                 unsigned int cmd, unsigned long arg)
{
  PowerOffFlag = 1;
  return 0;
}


/*  Reading returns the state of the recharge switch:
 *  '1' when the switch is closed (pin low), '0' otherwise.
 */
ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  char  Value;

  if ((PowerPin[SW_RECHARGE].Mask &
       PowerPin[SW_RECHARGE].Reg[GPIO_IN_DATA]) == 0)
  {
    Value = '1';
  }
  else
  {
    Value = '0';
  }

  return snprintf(buffer, length, "%c\r", Value);
}


/*  Writing one byte drives the fourth pin (TP4 on FINAL/FINALB,
 *  ADCACK on EP2) high or low.
 */
ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  char  Value;

  if (length == 1)
  {
    if (access_ok(VERIFY_READ, buffer, 1))
    {
      __copy_from_user(&Value, buffer, 1);
    }
    else
    {
      __memzero(&Value, 1);
    }

    if (Value != 0)
    {
      PowerPin[TESTPIN].Reg[GPIO_SET_DATA] = PowerPin[TESTPIN].Mask;
    }
    else
    {
      PowerPin[TESTPIN].Reg[GPIO_CLR_DATA] = PowerPin[TESTPIN].Mask;
    }

    PowerPin[TESTPIN].Reg[GPIO_DIR] &= ~PowerPin[TESTPIN].Mask;
  }

  return length;
}


/* ------------------------------------------------------------------ */
/*  GPIO helpers                                                       */
/* ------------------------------------------------------------------ */

/*  Program the pin mux for one GPIO so that it is a plain GPIO.  */
void SetGpio(int Pin)
{
  int      i;
  volatile unsigned int *Reg;

  if (Pin < 0)
  {
    return;
  }

  for (i = 0; ; i++)
  {
    if (MuxRegMap[i].Pin == 0xFFFFFFFF)
    {
      printk("*   GP%d_%-2d  ********* ERROR not found *********\n",
             Pin >> 4, Pin & 0x0F);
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


/*  Copy the platform table into PowerPin and resolve every pin.  */
void InitGpio(void)
{
  int   i;

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;

  memcpy(PowerPin, pPowerPin[Hw], sizeof(PowerPin));
  if (memcmp(PowerPin, pPowerPin[Hw], sizeof(PowerPin)) != 0)
  {
    printk("%s PowerPin tabel broken!\n", MODULE_NAME);
  }

  for (i = 0; i < POWER_PINS; i++)
  {
    if (PowerPin[i].Pin >= 0)
    {
      PowerPin[i].Mask = 1 << (PowerPin[i].Pin & 0x1F);
      PowerPin[i].Reg  = (volatile unsigned int *)
                         (GpioBase + ((PowerPin[i].Pin >> 5) * 0x28 + 0x10));
      SetGpio(PowerPin[i].Pin);
    }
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

  /*  HwId is the two digit hardware revision, e.g. "03"  */
  Hw = (HwId[0] - '0') * 10 + (HwId[1] - '0');
  if (Hw < FINAL)
  {
    Hw = FINAL;
  }
  if (Hw > EP2)
  {
    Hw = EP2;
  }

  request_mem_region(GPIO_BASE_ADDR, GPIO_BASE_SIZE, MODULE_NAME);
  GpioBase = (unsigned int)davinci_ioremap(GPIO_BASE_ADDR, GPIO_BASE_SIZE, 0);

  if (GpioBase != 0)
  {
    InitGpio();

    /*  P_EN high, output  */
    PowerPin[P_EN].Reg[GPIO_SET_DATA]  =  PowerPin[P_EN].Mask;
    PowerPin[P_EN].Reg[GPIO_DIR]       &= ~PowerPin[P_EN].Mask;

    /*  5VPENON high, output  */
    PowerPin[PENON].Reg[GPIO_SET_DATA] =  PowerPin[PENON].Mask;
    PowerPin[PENON].Reg[GPIO_DIR]      &= ~PowerPin[PENON].Mask;

    /*  TP4 / ADCACK low, output  */
    PowerPin[TESTPIN].Reg[GPIO_CLR_DATA] = PowerPin[TESTPIN].Mask;
    PowerPin[TESTPIN].Reg[GPIO_DIR]      &= ~PowerPin[TESTPIN].Mask;

    /*  SW_RECHARGE input  */
    PowerPin[SW_RECHARGE].Reg[GPIO_DIR] |= PowerPin[SW_RECHARGE].Mask;

    Result = misc_register(&Device1);
    if (Result == 0)
    {
      PowerOffFlag = 0;
    }
    else
    {
      printk("  %s device register failed\n", DEVICE1_NAME);
    }
  }

  return 0;
}


void ModuleExit(void)
{
  /*  TP4 / ADCACK low, output  */
  PowerPin[TESTPIN].Reg[GPIO_CLR_DATA] = PowerPin[TESTPIN].Mask;
  PowerPin[TESTPIN].Reg[GPIO_DIR]      &= ~PowerPin[TESTPIN].Mask;

  misc_deregister(&Device1);

  if (PowerOffFlag != 0)
  {
    /*  Deliberate hang: the original spins here until the counters
     *  wrap to -1 (CMN #1), driving 5VPENON low on every pass.
     *  The brick dies when the rail collapses, so the loop never
     *  really ends.  Written as an infinite loop on purpose.
     */
    for (;;)
    {
      PowerPin[PENON].Reg[GPIO_DIR]      &= ~PowerPin[PENON].Mask;
      PowerPin[PENON].Reg[GPIO_CLR_DATA] =  PowerPin[PENON].Mask;
    }
  }

  davinci_iounmap((void *)GpioBase);
}
