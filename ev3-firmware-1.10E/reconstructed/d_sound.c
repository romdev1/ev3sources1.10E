/*
 *  d_sound.c  --  /dev/lms_sound, the speaker
 *
 *  Reconstructed from d_sound.ko of firmware 1.10E.
 *
 *  The speaker is driven by eHRPWM0 channel A.  A write to the device is a
 *  small command packet:
 *
 *      { 0 }                          stop
 *      { 1, Level, F, F, D, D }       tone,  F Hz for D ms at Level %
 *      { 2, Level }                   start playing the sample buffer
 *      { 4, s0, s1, ... }             append 16 bit samples (252 per chunk,
 *                                     three chunks, 1512 bytes total)
 *
 *  An hrtimer (1.5 ms, 0x1E848 ns) feeds the samples to the PWM duty
 *  register; for a plain tone the same timer switches the output off after
 *  the requested duration.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <linux/ioport.h>
#include  <asm/gpio.h>
#include  <asm/io.h>
#include  <linux/module.h>
#include  <linux/miscdevice.h>
#include <linux/hrtimer.h>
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


#define   MODULE_NAME         "sound_module"
#define   DEVICE1_NAME        "lms_sound"

#define   CHUNKS              3
#define   SAMPLES_PER_CHUNK   252
#define   CHUNK_BYTES         (SAMPLES_PER_CHUNK * 2)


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

enum      SoundPins
{
  SOUND_AMP,                     /* [inferred] amplifier enable     */
  SOUND_PWM,                     /* [inferred] PWM output           */
  SOUND_PINS
};

INPIN     SoundPin[SOUND_PINS] =
{
  { GPx_y(6, 15) , NULL, 0 },
  { GPx_y(10, 1) , NULL, 0 }
};

MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  /* ... 129 entries, identical to d_power.ko ... */
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  Timer modes                                                        */
/* ------------------------------------------------------------------ */

enum      TimerModes
{
  PLAY_BUFFER,                   /* 0  feed samples from SoundBuffers  */
  TONE_TIMED,                    /* 1  tone with a duration            */
  TONE_CONTINUOUS,               /* 2  tone until stopped              */
  WAIT_FOR_DATA,                 /* 3  buffer underrun                 */
  TIMER_IDLE                     /* 4  output off                      */
};


/* ------------------------------------------------------------------ */
/*  Module state                                                       */
/* ------------------------------------------------------------------ */

#define   GPIO_BASE_ADDR      0x01E26000
#define   GPIO_BASE_SIZE      0xD8
#define   SYSCFG_BASE_ADDR    0x01C14000
#define   SYSCFG_BASE_SIZE    0x0190
#define   HRPWM_BASE_ADDR     0x01F00000
#define   HRPWM_BASE_SIZE     0x1042
#define   PSC_BASE_ADDR       0x01E27000
#define   PSC_BASE_SIZE       0x0A80

#define   SYSCFG_KICK0R       0x38
#define   SYSCFG_KICK1R       0x3C
#define   SYSCFG_KICK0        0x83E70B13
#define   SYSCFG_KICK1        0x95A4F1E0

/*  eHRPWM0 register words  */
#define   HRPWM_CFG           0
#define   HRPWM_TBCTL         3
#define   HRPWM_TBPRD         5
#define   HRPWM_CMPA          10
#define   HRPWM_AQCTLA        12

unsigned int   GpioBase = 0;           /* [sym] */
unsigned int   eHRPWM0 = 0;            /* [sym] */
unsigned int   SYSCFG0 = 0;            /* [sym] */
unsigned int   PSC1 = 0;               /* [sym] */
unsigned int   kmalloc_ptr = 0;        /* [sym] */
char          *pSound = 0;             /* [sym] */
char          *HwId = "03";            /* [sym] */

unsigned char  TimerMode = TIMER_IDLE; /* [sym] */
unsigned char  Level = 0;              /* [sym] */
unsigned short Duration = 0;           /* [sym] */
unsigned short Period = 0;             /* [sym] */

unsigned char  SoundChunkSize[CHUNKS]; /* [sym] */
unsigned char  BufferWriteIndex = 0;   /* [sym] */
unsigned char  BufferReadIndex = 0;    /* [sym] */
unsigned short BufferReadPointer = 0;  /* [sym] */
short          SoundBuffers[CHUNKS][SAMPLES_PER_CHUNK];   /* [sym] */

struct hrtimer Device1Timer;           /* [sym] */
ktime_t        Device1Time;            /* [sym] */

char           SoundDefault = 0;       /* [sym] placeholder target */

module_param(HwId, charp, 0);


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void      InitGpio(void);
void      SetGpio(int Pin);
void      GetPeriphealBasePtr(unsigned long Phys, unsigned int Size, unsigned long **Ptr);

void      Device1TimerSetTiming(unsigned long Sec, unsigned long Nsec);
void      Device1TimerStart(void);
void      Device1TimerCancel(void);

int       ModuleInit(void);
void      ModuleExit(void);
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer);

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
/*  /dev/lms_sound                                                     */
/* ------------------------------------------------------------------ */

ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  return snprintf(buffer, length, "%s\r", DEVICE1_NAME);
}


int Device1Mmap(struct file *file, struct vm_area_struct *vma)
{
  int   Result;

  Result = remap_pfn_range(vma, vma->vm_start, (unsigned long)pSound >> 12,
                           vma->vm_end - vma->vm_start,
                           vma->vm_page_prot | 0x180);
  if (Result != 0)
  {
    return -11;
  }

  return 0;
}


ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  unsigned char  Packet[0x120];
  unsigned short Frequency;
  unsigned short DurationArg;
  unsigned int   i;
  unsigned int   Div;

  if (access_ok(VERIFY_READ, buffer, length))
  {
    __copy_from_user(Packet, buffer, length);
  }
  else if (length != 0)
  {
    __memzero(Packet, length);
  }

  switch (Packet[0])
  {
    /* ---- stop ---------------------------------------------------- */
    case 0:
      Device1TimerCancel();

      SoundPin[SOUND_PWM].Reg[GPIO_CLR_DATA] = SoundPin[SOUND_PWM].Mask;
      SoundPin[SOUND_PWM].Reg[GPIO_DIR] &= ~SoundPin[SOUND_PWM].Mask;

      *(volatile unsigned int *)(eHRPWM0 + HRPWM_CFG * 4) = 0xC033;
      TimerMode = TIMER_IDLE;
      *pSound   = 0;
      return 0;

    /* ---- tone with duration -------------------------------------- */
    case 1:
      SoundPin[SOUND_PWM].Reg[GPIO_CLR_DATA] = SoundPin[SOUND_PWM].Mask;
      SoundPin[SOUND_PWM].Reg[GPIO_DIR] &= ~SoundPin[SOUND_PWM].Mask;

      *(volatile unsigned int *)(eHRPWM0 + HRPWM_CFG * 4) = 0xC033;
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_TBCTL * 4) = 0;
      *(volatile unsigned int *)(eHRPWM0 + 4 * 4) = 0;
      *(volatile unsigned int *)(eHRPWM0 + 7 * 4) = 0;
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_AQCTLA * 4) = 0x102;
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_CFG * 4) = 0xDC30;

      *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
      *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;
      *(volatile unsigned int *)(SYSCFG0 + 0x180) |= 0x1000;
      *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = 0;
      *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = 0;

      Level    = Packet[1];
      Frequency = *(unsigned short *)(Packet + 2);
      DurationArg = *(unsigned short *)(Packet + 4);

      if (Frequency < 0xFA)
      {
        Frequency = 0xFA;
      }
      else if (Frequency > 9999)
      {
        Frequency = 10000;
      }

      Period = (unsigned short)((0xFBC52 / Frequency) - 1);
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_TBPRD * 4) = Period;

      if (Level > 100)
      {
        Level = 100;
      }

      *(volatile unsigned int *)(eHRPWM0 + HRPWM_CMPA * 4) =
          (unsigned short)(((unsigned int)Period * Level) / 200);

      Duration = DurationArg;

      if (DurationArg == 0)
      {
        TimerMode = TONE_CONTINUOUS;
      }
      else
      {
        Div = DurationArg / 1000;
        Device1TimerSetTiming(Div & 0xFFFF, ((Div & 0xFFFF) * -1000 + DurationArg) * 1000000);
        Device1TimerStart();
        TimerMode = TONE_TIMED;
      }

      /*  enable the amplifier  */
      SoundPin[SOUND_AMP].Reg[GPIO_SET_DATA] = SoundPin[SOUND_AMP].Mask;
      SoundPin[SOUND_AMP].Reg[GPIO_DIR] &= ~SoundPin[SOUND_AMP].Mask;
      return 0;

    /* ---- play the sample buffer ---------------------------------- */
    case 2:
      SoundPin[SOUND_PWM].Reg[GPIO_CLR_DATA] = SoundPin[SOUND_PWM].Mask;
      SoundPin[SOUND_PWM].Reg[GPIO_DIR] &= ~SoundPin[SOUND_PWM].Mask;

      *(volatile unsigned int *)(eHRPWM0 + HRPWM_CFG * 4) = 0xC033;
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_TBCTL * 4) = 0;
      *(volatile unsigned int *)(eHRPWM0 + 4 * 4) = 0;
      *(volatile unsigned int *)(eHRPWM0 + 7 * 4) = 0;
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_AQCTLA * 4) = 0x102;
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_CFG * 4) = 0xC030;

      *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
      *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;
      *(volatile unsigned int *)(SYSCFG0 + 0x180) |= 0x1000;
      *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = 0;
      *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = 0;

      Level  = Packet[1];
      Period = 0x80E;
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_TBPRD * 4) = 0x80E;

      BufferWriteIndex = 0;
      BufferReadIndex  = 0;
      BufferReadPointer = 0;
      SoundChunkSize[0] = 0;
      SoundChunkSize[1] = 0;
      SoundChunkSize[2] = 0;

      TimerMode = WAIT_FOR_DATA;
      Device1TimerSetTiming(0, 0x1E848);
      Device1TimerStart();

      if (Level != 0)
      {
        SoundPin[SOUND_AMP].Reg[GPIO_SET_DATA] = SoundPin[SOUND_AMP].Mask;
        SoundPin[SOUND_AMP].Reg[GPIO_DIR] &= ~SoundPin[SOUND_AMP].Mask;
      }

      return 2;

    /* ---- append samples ------------------------------------------ */
    case 4:
      if ((length > 1) && (SoundChunkSize[BufferWriteIndex] == 0))
      {
        for (i = 1; i < length; i++)
        {
          SoundBuffers[BufferWriteIndex][i - 1] = Packet[i];
        }

        SoundChunkSize[BufferWriteIndex] = (unsigned char)(length - 1);

        BufferWriteIndex++;
        if (BufferWriteIndex > 2)
        {
          BufferWriteIndex = 0;
        }

        return length - 1;
      }
      return 0;

    default:
      return 0;
  }
}


/* ------------------------------------------------------------------ */
/*  Timer                                                              */
/* ------------------------------------------------------------------ */

void Device1TimerSetTiming(unsigned long Sec, unsigned long Nsec)
{
  Device1Time = ktime_set(Sec, Nsec);
}


void Device1TimerStart(void)
{
  hrtimer_start(&Device1Timer, Device1Time, HRTIMER_MODE_REL);
}


void Device1TimerCancel(void)
{
  TimerMode = TIMER_IDLE;
  hrtimer_cancel(&Device1Timer);
}


enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer)
{
  ktime_t        Now;
  unsigned int   Index;
  short          Sample;
  unsigned char  Left;

  Now = Timer->base->get_time();
  hrtimer_forward(Timer, Now, Device1Time);

  switch (TimerMode)
  {
    /*  playing the sample buffer  */
    case PLAY_BUFFER:
      Index = BufferReadIndex;

      if (SoundChunkSize[Index] == 0)
      {
        SoundPin[SOUND_PWM].Reg[GPIO_CLR_DATA] = SoundPin[SOUND_PWM].Mask;
        SoundPin[SOUND_PWM].Reg[GPIO_DIR] &= ~SoundPin[SOUND_PWM].Mask;

        TimerMode = TIMER_IDLE;
        *pSound   = 0;
        return HRTIMER_NORESTART;
      }

      Sample = SoundBuffers[Index][BufferReadPointer];
      if (Sample == 0)
      {
        Sample = 1;
      }

      BufferReadPointer++;
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_CMPA * 4) = Level * Sample;

      Left = SoundChunkSize[Index] - 1;
      SoundChunkSize[Index] = Left;

      if (Left == 0)
      {
        BufferReadIndex = (unsigned char)(Index + 1);
        BufferReadPointer = 0;
        if (BufferReadIndex > 2)
        {
          BufferReadIndex = 0;
        }
      }
      break;

    /*  tone finished  */
    case TONE_TIMED:
      *(volatile unsigned int *)(eHRPWM0 + HRPWM_CFG * 4) = 0xC033;

      SoundPin[SOUND_PWM].Reg[GPIO_CLR_DATA] = SoundPin[SOUND_PWM].Mask;
      SoundPin[SOUND_PWM].Reg[GPIO_DIR] &= ~SoundPin[SOUND_PWM].Mask;

      TimerMode = TIMER_IDLE;
      *pSound   = 0;
      return HRTIMER_NORESTART;

    case TONE_CONTINUOUS:
    case TIMER_IDLE:
      break;

    /*  waiting for the first chunk  */
    case WAIT_FOR_DATA:
      if (SoundChunkSize[BufferReadIndex] != 0)
      {
        TimerMode = PLAY_BUFFER;
      }
      break;

    default:
      return HRTIMER_NORESTART;
  }

  return HRTIMER_RESTART;
}


/* ------------------------------------------------------------------ */
/*  GPIO and peripherals                                               */
/* ------------------------------------------------------------------ */

void SetGpio(int Pin)
{
  int      i;
  volatile unsigned int *Reg;

  for (i = 0; MuxRegMap[i].Pin != 0xFFFFFFFF; i++)
  {
    if (MuxRegMap[i].Pin == (unsigned int)Pin)
    {
      break;
    }
  }

  if (MuxRegMap[i].Pin != (unsigned int)Pin)
  {
    return;
  }

  Reg = (volatile unsigned int *)(da8xx_syscfg0_base + 0x120 + MuxRegMap[i].Reg * 4);
  *Reg = (*Reg & MuxRegMap[i].And) | MuxRegMap[i].Or;
}


void InitGpio(void)
{
  int   i;

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;

  for (i = 0; i < SOUND_PINS; i++)
  {
    SoundPin[i].Mask = 1 << (SoundPin[i].Pin & 0x1F);
    SoundPin[i].Reg  = (volatile unsigned int *)
                       (GpioBase + (SoundPin[i].Pin >> 5) * 0x28 + 0x10);
    SetGpio(SoundPin[i].Pin);
  }

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = 0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = 0;
}


void GetPeriphealBasePtr(unsigned long Phys, unsigned int Size, unsigned long **Ptr)
{
  request_mem_region(Phys, Size, MODULE_NAME);
  *Ptr = (unsigned int)davinci_ioremap(Phys, Size, 0);
}


/* ------------------------------------------------------------------ */
/*  Module load / unload                                               */
/* ------------------------------------------------------------------ */

int ModuleInit(void)
{
  request_mem_region(GPIO_BASE_ADDR, GPIO_BASE_SIZE, MODULE_NAME);
  GpioBase = (unsigned int)davinci_ioremap(GPIO_BASE_ADDR, GPIO_BASE_SIZE, 0);

  if (GpioBase != 0)
  {
    InitGpio();

    GetPeriphealBasePtr(SYSCFG_BASE_ADDR, SYSCFG_BASE_SIZE, &SYSCFG0);
    GetPeriphealBasePtr(HRPWM_BASE_ADDR,  HRPWM_BASE_SIZE,  &eHRPWM0);
    GetPeriphealBasePtr(PSC_BASE_ADDR,    PSC_BASE_SIZE,    &PSC1);

    if (misc_register(&Device1) == 0)
    {
      kmalloc_ptr = __get_free_pages(GFP_KERNEL, 2);
      if (kmalloc_ptr != 0)
      {
        pSound = (char *)((kmalloc_ptr + 0xFFF) & 0xFFFFF000);

        *(unsigned int *)(mem_map + (((kmalloc_ptr + 0xFFF) >> 12) - 0xC0000) * 0x20) |= 0x400;

        *(volatile unsigned int *)(PSC1 + 0xA44) = 3;
        *(volatile unsigned int *)(PSC1 + 0x120) = 3;

        *(volatile unsigned int *)(eHRPWM0 + HRPWM_CFG * 4) = 0xC033;
        *(volatile unsigned int *)(eHRPWM0 + HRPWM_TBCTL * 4) = 0;
        *(volatile unsigned int *)(eHRPWM0 + 4 * 4) = 0;
        *(volatile unsigned int *)(eHRPWM0 + 7 * 4) = 0;
        *(volatile unsigned int *)(eHRPWM0 + HRPWM_AQCTLA * 4) = 0x102;
        *(volatile unsigned int *)(eHRPWM0 + HRPWM_CFG * 4) = 0xC030;

        *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
        *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;
        *(volatile unsigned int *)(SYSCFG0 + 0x180) |= 0x1000;
        *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = 0;
        *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = 0;

        Device1TimerSetTiming(0, 0x1E848);
        hrtimer_init(&Device1Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
        Device1Timer.function = Device1TimerInterrupt1;
        Device1TimerCancel();

        SoundPin[SOUND_PWM].Reg[GPIO_CLR_DATA] = SoundPin[SOUND_PWM].Mask;
        SoundPin[SOUND_PWM].Reg[GPIO_DIR] &= ~SoundPin[SOUND_PWM].Mask;

        *pSound = 0;
      }
    }
  }

  return 0;
}


void ModuleExit(void)
{
  unsigned int  Old;

  SoundPin[SOUND_PWM].Reg[GPIO_CLR_DATA] = SoundPin[SOUND_PWM].Mask;
  SoundPin[SOUND_PWM].Reg[GPIO_DIR] &= ~SoundPin[SOUND_PWM].Mask;

  Device1TimerCancel();
  misc_deregister(&Device1);

  davinci_iounmap((void *)SYSCFG0);
  davinci_iounmap((void *)eHRPWM0);
  davinci_iounmap((void *)PSC1);

  Old = (unsigned int)pSound;
  pSound = &SoundDefault;
  *(unsigned int *)(mem_map + ((Old >> 12) - 0xC0000) * 0x20) &= 0xFFFFFBFF;

  kfree((void *)kmalloc_ptr);
  davinci_iounmap((void *)GpioBase);
}
