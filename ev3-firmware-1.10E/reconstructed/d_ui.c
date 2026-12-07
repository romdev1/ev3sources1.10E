/*
 *  d_ui.c  --  /dev/lms_ui, the four LEDs and six buttons
 *
 *  Reconstructed from d_ui.ko of firmware 1.10E.
 *
 *  Reading the device returns the hardware revision ("V0.30").
 *  Writing one ASCII digit '0'..'9' selects one of ten LED patterns.
 *
 *  A 50 ms timer shifts the 20 bit pattern of each LED one step; a 10 ms
 *  timer samples the six buttons into the shared mmap page, where lms2012
 *  reads them.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <linux/ioport.h>
#include  <asm/gpio.h>
#include  <asm/io.h>
#include  <linux/module.h>
#include  <linux/miscdevice.h>
#include  <linux/hrtimer.h>
#include  <asm/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("The LEGO Group");
MODULE_DESCRIPTION(MODULE_NAME);
MODULE_SUPPORTED_DEVICE(DEVICE1_NAME);

module_init(ModuleInit);
module_exit(ModuleExit);


extern char                  *da8xx_syscfg0_base;
extern void                  *davinci_ioremap(unsigned long phys, unsigned int size, int flags);
extern void                   davinci_iounmap(void *addr);


#define   MODULE_NAME         "ui_module"
#define   DEVICE1_NAME        "lms_ui"

#define   LEDS                4
#define   BUTTONS             6
#define   PATTERNS            10
#define   PATTERN_BITS        20


/* ------------------------------------------------------------------ */
/*  Board / GPIO description                                           */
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


/* ------------------------------------------------------------------ */
/*  Tables                                                             */
/* ------------------------------------------------------------------ */

/*  LED pins, one entry per LED.  [sym]  */
INPIN     FINAL_UiLedPin[6] =
{
  { GPx_y(6, 7)  , NULL, 0 },
  { GPx_y(6, 13) , NULL, 0 },
  { GPx_y(2, 1)  , NULL, 0 },
  { GPx_y(5, 7)  , NULL, 0 },
  { -1           , NULL, 0 },
  { -1           , NULL, 0 }
};

INPIN     FINALB_UiLedPin[6] =
{
  { GPx_y(6, 12) , NULL, 0 },
  { GPx_y(2, 1)  , NULL, 0 },
  { GPx_y(6, 13) , NULL, 0 },
  { GPx_y(6, 7)  , NULL, 0 },
  { -1           , NULL, 0 },
  { -1           , NULL, 0 }
};

INPIN     EP2_UiLedPin[6] =
{
  { GPx_y(6, 12) , NULL, 0 },
  { GPx_y(6, 14) , NULL, 0 },
  { GPx_y(6, 13) , NULL, 0 },
  { GPx_y(6, 7)  , NULL, 0 },
  { -1           , NULL, 0 },
  { -1           , NULL, 0 }
};

INPIN     *pUiLedPin[] =
{
  [FINAL]     =   FINAL_UiLedPin,
  [FINALB]    =   FINALB_UiLedPin,
  [EP2]       =   EP2_UiLedPin,
};

/*  Button pins.  [sym]  */
INPIN     FINAL_UiButPin[BUTTONS] =
{
  { GPx_y(7, 15) , NULL, 0 },      /* left            */
  { GPx_y(0, 1)  , NULL, 0 },      /* back            */
  { GPx_y(7, 14) , NULL, 0 },      /* up              */
  { GPx_y(7, 12) , NULL, 0 },      /* down            */
  { GPx_y(6, 6)  , NULL, 0 },      /* right           */
  { GPx_y(6, 10) , NULL, 0 }       /* enter           */
};

INPIN     FINALB_UiButPin[BUTTONS] =
{
  { GPx_y(7, 15) , NULL, 0 },
  { GPx_y(0, 1)  , NULL, 0 },
  { GPx_y(7, 14) , NULL, 0 },
  { GPx_y(7, 12) , NULL, 0 },
  { GPx_y(6, 6)  , NULL, 0 },
  { GPx_y(6, 10) , NULL, 0 }
};

INPIN     EP2_UiButPin[BUTTONS] =
{
  { GPx_y(7, 15) , NULL, 0 },
  { GPx_y(1, 13) , NULL, 0 },
  { GPx_y(7, 14) , NULL, 0 },
  { GPx_y(7, 12) , NULL, 0 },
  { GPx_y(6, 6)  , NULL, 0 },
  { GPx_y(6, 10) , NULL, 0 }
};

INPIN     *pUiButPin[] =
{
  [FINAL]     =   FINAL_UiButPin,
  [FINALB]    =   FINALB_UiButPin,
  [EP2]       =   EP2_UiButPin,
};

/*  Working copies  */
INPIN     UiLedPin[6];
INPIN     UiButPin[BUTTONS];

/*  Ten patterns per LED, each a 20 bit on/off sequence.  [sym]  */
unsigned int  LEDPATTERNDATA[5][PATTERNS] =
{
  { 0x00000000, 0x00007C1F, 0x00007C1F, 0x00000000,
    0x00000077, 0x00000077, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF },
  { 0xFFFFFFFF, 0x00007C1F, 0x00000000, 0x00007C1F,
    0x00000077, 0x00000000, 0x00000077, 0xFFFFFFFF,
    0xFFFFFFFF, 0x00000000 },
  { 0xFFFFFFFF, 0x00007C1F, 0x00007C1F, 0x00000000,
    0x00000077, 0x00000077, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF },
  { 0xFFFFFFFF, 0x00007C1F, 0x00000000, 0x00007C1F,
    0x00000077, 0x00000000, 0x00000077, 0xFFFFFFFF,
    0xFFFFFFFF, 0x00000000 },
  { 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000 }
};

MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  /* ... 129 entries, identical to d_power.ko ... */
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  Module state                                                       */
/* ------------------------------------------------------------------ */

#define   GPIO_BASE_ADDR      0x01E26000
#define   GPIO_BASE_SIZE      0xD8
#define   SYSCFG_KICK0R       0x38
#define   SYSCFG_KICK1R       0x3C
#define   SYSCFG_KICK0        0x83E70B13
#define   SYSCFG_KICK1        0x95A4F1E0

unsigned int   GpioBase = 0;           /* [sym] */
unsigned int   kmalloc_ptr = 0;        /* [sym] */
char          *pUi = 0;                /* [sym] shared page, 6 buttons */
char          *HwId = "03";            /* [sym] */
int            Hw = 0;                 /* [sym] */

unsigned char  PatternBits = PATTERN_BITS;   /* [sym] */
unsigned char  PatternBit = 0;               /* [sym] */
unsigned char  PatternBlock = 0;             /* [sym] */
unsigned int   ActPattern[LEDS];             /* [sym] */
unsigned int   TmpPattern[LEDS];

struct hrtimer Device1Timer;           /* [sym] LED timer   */
struct hrtimer Device2Timer;           /* [sym] button timer */
ktime_t        Device1Time;            /* [sym] */
ktime_t        Device2Time;            /* [sym] */

char           UiDefault = 0;          /* [sym] placeholder target */

module_param(HwId, charp, 0);


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void      InitGpio(void);
void      SetGpio(int Pin);

int       ModuleInit(void);
void      ModuleExit(void);
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer);
enum hrtimer_restart Device2TimerInterrupt1(struct hrtimer *Timer);

int       Device1Mmap(struct file *file, struct vm_area_struct *vma);
ssize_t   Device1Read(struct file *file, char *buffer, size_t length,
                      loff_t *offset);
ssize_t   Device1Write(struct file *file, const char *buffer, size_t length,
                       loff_t *offset);


/* ------------------------------------------------------------------ */
/*  Device                                                             */
/* ------------------------------------------------------------------ */

static struct file_operations Device1Entries =
{
  .owner  =  THIS_MODULE,
  .read   =  Device1Read,
  .write  =  Device1Write,
  .mmap   =  Device1Mmap,
};

static struct miscdevice Device1 =
{
  .minor  =  MISC_DYNAMIC_MINOR,
  .name   =  DEVICE1_NAME,
  .fops   =  &Device1Entries,
};


/* ------------------------------------------------------------------ */
/*  /dev/lms_ui                                                        */
/* ------------------------------------------------------------------ */

int Device1Mmap(struct file *file, struct vm_area_struct *vma)
{
  int   Result;

  Result = remap_pfn_range(vma, vma->vm_start, (unsigned long)pUi >> 12,
                           vma->vm_end - vma->vm_start,
                           vma->vm_page_prot | 0x180);
  if (Result != 0)
  {
    return -11;
  }

  return 0;
}


/*  "V<major>.<minor>0"  */
ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  return snprintf(buffer, length, "V%c.%c0", HwId[0], HwId[1]);
}


/*  One ASCII digit selects a pattern.  */
ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  unsigned char  Data[2];
  unsigned int   Pattern;

  if (length < 2)
  {
    return 0;
  }

  if (access_ok(VERIFY_READ, buffer, 2))
  {
    __copy_from_user(Data, buffer, 2);
  }
  else
  {
    __memzero(Data, 2);
  }

  Pattern = (unsigned int)(Data[0] - '0');
  if (Pattern < PATTERNS)
  {
    ActPattern[0] = LEDPATTERNDATA[0][Pattern];
    ActPattern[1] = LEDPATTERNDATA[1][Pattern];
    ActPattern[2] = LEDPATTERNDATA[2][Pattern];
    ActPattern[3] = LEDPATTERNDATA[3][Pattern];

    PatternBlock = 0;
    PatternBits  = PATTERN_BITS;
    PatternBit   = 0;
  }

  return length;
}


/* ------------------------------------------------------------------ */
/*  Timers                                                             */
/* ------------------------------------------------------------------ */

/*  Shift the LED pattern one step every 50 ms.  */
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer)
{
  int   i;

  if (PatternBlock == 0)
  {
    for (i = 0; i < LEDS; i++)
    {
      if (PatternBit == 0)
      {
        TmpPattern[i] = ActPattern[i];
      }

      if ((TmpPattern[i] & 1) == 0)
      {
        UiLedPin[i].Reg[GPIO_CLR_DATA] = UiLedPin[i].Mask;
      }
      else
      {
        UiLedPin[i].Reg[GPIO_SET_DATA] = UiLedPin[i].Mask;
      }

      TmpPattern[i] >>= 1;
    }

    if (++PatternBit >= PatternBits)
    {
      PatternBit = 0;
    }
  }
  else
  {
    PatternBlock = 0;
  }

  hrtimer_forward(Timer, Timer->base->get_time(), ktime_set(0, 50000000));
  return HRTIMER_RESTART;
}


/*  Sample the buttons every 10 ms into the shared page.  */
enum hrtimer_restart Device2TimerInterrupt1(struct hrtimer *Timer)
{
  int   i;

  for (i = 0; i < BUTTONS; i++)
  {
    if ((UiButPin[i].Mask & UiButPin[i].Reg[GPIO_IN_DATA]) == 0)
    {
      pUi[i] = 0;
    }
    else
    {
      pUi[i] = 1;
    }
  }

  hrtimer_forward(Timer, Timer->base->get_time(), ktime_set(0, 10000000));
  return HRTIMER_RESTART;
}


/* ------------------------------------------------------------------ */
/*  GPIO helpers                                                       */
/* ------------------------------------------------------------------ */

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
    if (MuxRegMap[i].Pin == (unsigned int)Pin)
    {
      break;
    }
  }

  Reg = (volatile unsigned int *)
        (da8xx_syscfg0_base + 0x120 + MuxRegMap[i].Reg * 4);
  *Reg = (*Reg & MuxRegMap[i].And) | MuxRegMap[i].Or;
}


void InitGpio(void)
{
  int   i;

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;

  memcpy(UiLedPin, pUiLedPin[Hw], sizeof(UiLedPin));
  if (memcmp(UiLedPin, pUiLedPin[Hw], sizeof(UiLedPin)) != 0)
  {
    printk("%s UiLedPin tabel broken!\n", MODULE_NAME);
  }

  for (i = 0; i < LEDS; i++)
  {
    if (UiLedPin[i].Pin >= 0)
    {
      UiLedPin[i].Reg  = (volatile unsigned int *)
                         (GpioBase + (UiLedPin[i].Pin >> 5) * 0x28 + 0x10);
      UiLedPin[i].Mask = 1 << (UiLedPin[i].Pin & 0x1F);
      SetGpio(UiLedPin[i].Pin);
    }
  }

  memcpy(UiButPin, pUiButPin[Hw], sizeof(UiButPin));
  if (memcmp(UiButPin, pUiButPin[Hw], sizeof(UiButPin)) != 0)
  {
    printk("%s UiButPin tabel broken!\n", MODULE_NAME);
  }

  for (i = 0; i < BUTTONS; i++)
  {
    if (UiButPin[i].Pin >= 0)
    {
      UiButPin[i].Mask = 1 << (UiButPin[i].Pin & 0x1F);
      UiButPin[i].Reg  = (volatile unsigned int *)
                         (GpioBase + (UiButPin[i].Pin >> 5) * 0x28 + 0x10);
      SetGpio(UiButPin[i].Pin);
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
  int   i;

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

  if (GpioBase == 0)
  {
    return 0;
  }

  InitGpio();

  if (misc_register(&Device1) != 0)
  {
    printk("  %s device register failed\n", DEVICE1_NAME);
    return 0;
  }

  kmalloc_ptr = __get_free_pages(GFP_KERNEL, 2);
  if (kmalloc_ptr == 0)
  {
    return 0;
  }

  pUi = (char *)((kmalloc_ptr + 0xFFF) & 0xFFFFF000);
  *(unsigned int *)(mem_map + (((kmalloc_ptr + 0xFFF) >> 12) - 0xC0000) * 0x20) |= 0x400;

  __memzero(pUi, BUTTONS);

  /*  LEDs off  */
  for (i = 0; i < LEDS; i++)
  {
    UiLedPin[i].Reg[GPIO_CLR_DATA] = UiLedPin[i].Mask;
    UiLedPin[i].Reg[GPIO_DIR] &= ~UiLedPin[i].Mask;
  }

  /*  buttons as inputs  */
  for (i = 0; i < BUTTONS; i++)
  {
    UiButPin[i].Reg[GPIO_DIR] |= UiButPin[i].Mask;
  }

  Device2Time = ktime_set(0, 10000000);
  hrtimer_init(&Device2Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
  Device2Timer.function = Device2TimerInterrupt1;
  hrtimer_start(&Device2Timer, Device2Time, HRTIMER_MODE_REL);

  Device1Time = ktime_set(0, 50000000);
  hrtimer_init(&Device1Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
  Device1Timer.function = Device1TimerInterrupt1;
  hrtimer_start(&Device1Timer, Device1Time, HRTIMER_MODE_REL);

  return 0;
}


void ModuleExit(void)
{
  unsigned int  Old;

  hrtimer_cancel(&Device1Timer);
  hrtimer_cancel(&Device2Timer);

  UiLedPin[0].Reg[GPIO_CLR_DATA] = UiLedPin[0].Mask;
  UiLedPin[1].Reg[GPIO_CLR_DATA] = UiLedPin[1].Mask;
  UiLedPin[2].Reg[GPIO_CLR_DATA] = UiLedPin[2].Mask;
  UiLedPin[3].Reg[GPIO_CLR_DATA] = UiLedPin[3].Mask;

  Old = (unsigned int)pUi;
  pUi = &UiDefault;
  *(unsigned int *)(mem_map + ((Old >> 12) - 0xC0000) * 0x20) &= 0xFFFFFBFF;

  kfree((void *)kmalloc_ptr);
  misc_deregister(&Device1);
  davinci_iounmap((void *)GpioBase);
}
