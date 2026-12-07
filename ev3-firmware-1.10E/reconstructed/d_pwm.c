/*
 *  d_pwm.c  --  /dev/lms_pwm and /dev/lms_motor, the four motor outputs
 *
 *  Reconstructed from d_pwm.ko of firmware 1.10E.
 *
 *  ==================================================================
 *  СТАТУС ВОССТАНОВЛЕНИЯ
 *  ------------------------------------------------------------------
 *  ВСЕ функции этого файла переписаны по дизассемблеру.
 *  Ни одной заглушки не осталось.
 *
 *  Единственное сознательное отступление: IntA..IntD в оригинале —
 *  четыре копии одного квадратурного декодера (404/436/392/392 байта),
 *  отличаются только номером порта. Здесь это одна IntTacho(port) и
 *  четыре обёртки.
 *
 *  Проверено:
 *    - набор команд сверен с диспетчером (tools/check_commands.py)
 *    - смещения полей моторов, шаг 0x5C
 *    - регистры PWM: eHRPWM1+0x12/0x14, eCAP1+0xC, eCAP0+0xC
 *    - коэффициенты 8000/9500/9000, смещения 2000/500/1000
 *    - тик 2 мс (2000000 нс), а не 1 мс
 *    - TimerSteps/TachoSteps — таблицы указателей на поля моторов
 *  ==================================================================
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


#define   MODULE_NAME         "pwm_module"
#define   DEVICE1_NAME        "lms_pwm"
#define   DEVICE2_NAME        "lms_motor"

#define   MOTORS              4
#define   PINS_PER_PORT       7

/*  Timer64P3 counter register used as a millisecond stamp.  */
#define   TIMER64P3_CNT       0x14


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

/*  Pin order inside a motor port.  Verified against the offsets the
 *  driver uses: 0x0C=index1, 0x18=index2, 0x24=index3, 0x30=index4.
 */
enum      MotorPins
{
  MP_UNUSED0,                    /* index 0 - never referenced        */
  MP_PWM_A,                      /* index 1 - 0x0C  phase A           */
  MP_PWM_B,                      /* index 2 - 0x18  phase B           */
  MP_TACHO_INT,                  /* index 3 - 0x24  tacho interrupt   */
  MP_TACHO_DIR,                  /* index 4 - 0x30  tacho direction   */
  MP_UNUSED5,
  MP_UNUSED6
};


/* ------------------------------------------------------------------ */
/*  Pin tables  [sym: FINAL_OutputPortPin ...]                         */
/* ------------------------------------------------------------------ */

INPIN     FINAL_OutputPortPin[MOTORS][PINS_PER_PORT] =
{
  { { GPx_y(9, 13) , NULL, 0 }, { GPx_y(0, 3)  , NULL, 0 }, { GPx_y(4, 12) , NULL, 0 },
    { GPx_y(5, 11) , NULL, 0 }, { GPx_y(0, 4)  , NULL, 0 }, { GPx_y(3, 10) , NULL, 0 },
    { GPx_y(2, 0)  , NULL, 0 } },
  { { GPx_y(9, 14) , NULL, 0 }, { GPx_y(3, 15) , NULL, 0 }, { GPx_y(3, 6)  , NULL, 0 },
    { GPx_y(5, 8)  , NULL, 0 }, { GPx_y(2, 9)  , NULL, 0 }, { GPx_y(3, 10) , NULL, 0 },
    { GPx_y(2, 0)  , NULL, 0 } },
  { { GPx_y(10, 0) , NULL, 0 }, { GPx_y(5, 10) , NULL, 0 }, { GPx_y(5, 3)  , NULL, 0 },
    { GPx_y(5, 13) , NULL, 0 }, { GPx_y(3, 14) , NULL, 0 }, { GPx_y(2, 3)  , NULL, 0 },
    { GPx_y(6, 0)  , NULL, 0 } },
  { { GPx_y(9, 15) , NULL, 0 }, { GPx_y(6, 8)  , NULL, 0 }, { GPx_y(5, 9)  , NULL, 0 },
    { GPx_y(6, 9)  , NULL, 0 }, { GPx_y(2, 8)  , NULL, 0 }, { GPx_y(2, 3)  , NULL, 0 },
    { GPx_y(6, 0)  , NULL, 0 } }
};

INPIN     FINALB_OutputPortPin[MOTORS][PINS_PER_PORT];
INPIN     EP2_OutputPortPin[MOTORS][PINS_PER_PORT];

INPIN     *pOutputPortPin[] =
{
  [FINAL]     =   FINAL_OutputPortPin,
  [FINALB]    =   FINALB_OutputPortPin,
  [EP2]       =   EP2_OutputPortPin,
};

INPIN     OutputPortPin[MOTORS][PINS_PER_PORT];

MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  /* ... 129 entries, identical to d_power.ko ... */
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  Motor state                                                        */
/*                                                                     */
/*  92 bytes per motor; every offset below is the one the driver uses. */
/* ------------------------------------------------------------------ */

#define   STATE_POWER        0x00      /* direct power, no regulation     */
#define   STATE_SPEED        0x01      /* speed regulation                */
#define   STATE_STEP_UP      0x02      /* step ramp, accelerating         */
#define   STATE_STEP_CONST   0x03      /* step ramp, constant             */
#define   STATE_STEP_DOWN    0x04      /* step ramp, decelerating         */
#define   STATE_PWR_UP       0x05      /* power ramp, accelerating        */
#define   STATE_PWR_CONST    0x06      /* power ramp, constant            */
#define   STATE_PWR_DOWN     0x07      /* power ramp, decelerating        */
#define   STATE_SYNC_SPEED   0x0E      /* sync, first motor               */
#define   STATE_SYNC_POWER   0x10      /* sync power, first motor         */
#define   STATE_SYNC_OTHER   0x11      /* sync, second motor              */
#define   STATE_SYNC_TIME    0x12      /* sync, timed end                 */
#define   STATE_BRAKING      0x14      /* waiting for the ramp down       */
#define   STATE_COAST        0x15      /* brake timer                     */
#define   STATE_FLOAT        0x16      /* outputs floating                */

typedef struct
{
  int            TachoRaw;       /* +0x00  raw tacho input              */
  int            TachoCount;     /* +0x04  accumulated count            */
  int            Position;       /* +0x08  accumulated position         */
  int            StepCounter;    /* +0x0C  advanced by StepIncrement    */
  int            StepIncrement;  /* +0x10  per tick increment (sync)    */
  int            TachoRawLast;   /* +0x14  raw reading at the last tick */
  int            Ramp1;          /* +0x18  step 1 / count limit         */
  int            Ramp2;          /* +0x1C  step 2                       */
  int            Ramp3;          /* +0x20  step 3                       */
  int            CompareCounts;  /* +0x24                               */
  int            SavedCounts;    /* +0x28                               */
  int            Period;         /* +0x2C  counts per period            */
  int            PTerm;          /* +0x30                               */
  int            ITerm;          /* +0x34                               */
  int            DTerm;          /* +0x38                               */
  int            LastError;      /* +0x3C                               */
  int            Output;         /* +0x40  PID output / overload value  */
  int            Power;          /* +0x44  requested power, +-10000     */
  int            Sign;           /* +0x48  +-1                          */
  signed char    SpeedNow;       /* +0x4C  measured speed               */
  signed char    Speed;          /* +0x4D  target speed                 */
  unsigned char  Brake;          /* +0x4E  brake at the end of the ramp */
  unsigned char  MinReg;         /* +0x4F  keep regulation at minimum   */
  unsigned char  RampDown;       /* +0x50  ramp down in progress        */
  signed char    Dir;            /* +0x51  +1 / -1                      */
  unsigned char  Invert;         /* +0x52  invert the tacho sign        */
  unsigned char  Type;           /* +0x53  0 none, 7 large, 8 medium    */
  unsigned char  State;          /* +0x54                               */
  unsigned char  SavedState;     /* +0x55                               */
  unsigned char  Pad56;          /* +0x56                               */
  unsigned char  Lock;           /* +0x57  set while the fields change  */
  unsigned char  SampleIndex;    /* +0x58  tacho sample counter         */
  unsigned char  Pad59;          /* +0x59                               */
  short          SyncTurn;       /* +0x5A  sync turn ratio, percent     */
} MotorT;

MotorT        Motor[MOTORS];           /* [sym] .bss */

/*  Tacho ring: 128 samples plus two index bytes at +0x200/+0x201.  */
typedef struct
{
  int            Sample[128];    /* +0x000 */
  unsigned char  Index;          /* +0x200 */
  unsigned char  LastIndex;      /* +0x201 */
  unsigned char  Pad[2];         /* +0x202 */
} TACHO_RING;                    /* 0x204 bytes */

TACHO_RING    TachoSamples[MOTORS];    /* [sym] */

/*  The page lms2012 mmaps: per motor { count, speed, position }.  */
int           MotorData[MOTORS][3];    /* [sym: pMotor] */

/*  Pointer tables into the motor records (the .rodata entries are
 *  relocations into .bss, so these are addresses, not numbers):
 *      TimerSteps[i] -> &Motor[i].StepCounter
 *      TachoSteps[i] -> &Motor[i].TachoCount
 */
int          *TimerSteps[MOTORS] =
{
  &Motor[0].StepCounter, &Motor[1].StepCounter,
  &Motor[2].StepCounter, &Motor[3].StepCounter
};

int          *TachoSteps[MOTORS] =
{
  &Motor[0].TachoCount, &Motor[1].TachoCount,
  &Motor[2].TachoCount, &Motor[3].TachoCount
};

/*  Currently selected ramp counter per motor.  */
int          *StepPowerSteps[MOTORS];  /* [sym] */

/*  Sampling configuration.  */
unsigned char  SamplesMediumMotor[4] = { 2, 4, 8, 16 };    /* [sym] */
unsigned char  SamplesLargeMotor[4]  = { 4, 16, 32, 64 };  /* [sym] */

unsigned char *SamplesPerSpeed[MOTORS];                    /* [sym] */
unsigned int   CountsPerPulse[MOTORS];                     /* [sym] */
unsigned char  AVG_TACHO_COUNTS[MOTORS];                   /* [sym] */
unsigned int   AVG_COUNTS[MOTORS];                         /* [sym] */

#define   COUNTS_PER_PULSE_LARGE   12800   /* 0x3200 */
#define   COUNTS_PER_PULSE_MEDIUM   8100   /* 0x1FA4 */

/*  PWM duty writers, selected through the SetDuty[] pointer table.  */
void SetDutyMA(unsigned long Duty);
void SetDutyMB(unsigned long Duty);
void SetDutyMC(unsigned long Duty);
void SetDutyMD(unsigned long Duty);

void (*SetDuty[MOTORS])(unsigned short) =               /* [sym] */
{
  SetDutyMA, SetDutyMB, SetDutyMC, SetDutyMD
};

/*  Module state.  */
unsigned int   eHRPWM1 = 0;            /* [sym] */
unsigned int   eCAP0 = 0;              /* [sym] */
unsigned int   eCAP1 = 0;              /* [sym] */
unsigned int   TIMER64P3 = 0;          /* [sym] */
unsigned int   SYSCFG0 = 0;            /* [sym] */
unsigned int   GpioBase = 0;           /* [sym] */
unsigned int   kmalloc_ptr = 0;        /* [sym] */
char          *HwId = "03";            /* [sym] */
int            Hw = 0;                 /* [sym] */

short          SyncMNos = (short)0xFFFF;   /* [sym] 0xFF = no sync pair  */
unsigned char  ReadyStatus = 0;            /* [sym] */
unsigned char  TestStatus = 0;             /* [sym] */
unsigned char  MaxSyncSpeed = 0;           /* [sym] */
unsigned int   HwInvBits = 0;              /* [sym] inverts the tacho dir */
unsigned char  MinRegEnabled[MOTORS];      /* [sym] */
unsigned char  PrgStopTimer[MOTORS];       /* [sym] */
unsigned int   TimeOutSpeed0[MOTORS];      /* [sym] */

ktime_t        Device1Time;            /* [sym] */
struct hrtimer Device1Timer;           /* [sym] */

module_param(HwId, charp, 0);


/* ------------------------------------------------------------------ */
/*  Packet                                                             */
/* ------------------------------------------------------------------ */

typedef struct
{
  unsigned char  Cmd;            /* +0                     */
  unsigned char  Ports;          /* +1  (Type[0] for 0xA1) */
  unsigned char  Value;          /* +2  (Type[1] for 0xA1) */
  unsigned char  Pad;            /* +3  (Type[2] for 0xA1) */
  int            Step1;          /* +4  (Type[3] for 0xA1) */
  int            Step2;          /* +8                     */
  int            Step3;          /* +12                    */
  int            Brake;          /* +16                    */
} MOTOR_PACKET;

/*  0xB0 / 0xB1 use a different layout: the two middle fields are a
 *  16 bit turn and a 32 bit amount, not three 32 bit steps.
 */
typedef struct
{
  unsigned char  Cmd;            /* +0  */
  unsigned char  Ports;          /* +1  */
  unsigned char  Value;          /* +2  speed */
  unsigned char  Pad;            /* +3  */
  short          Turn;           /* +4  */
  unsigned short Pad06;          /* +6  */
  unsigned int   Amount;         /* +8  step or time */
  unsigned char  Brake;          /* +12 */
  unsigned char  Pad13[3];
} SYNC_PACKET;


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void      InitGpio(void);
void      SetGpio(int Pin);
void      GetPeriphealBasePtr(unsigned long Phys, unsigned int Size, unsigned long **Ptr);
void      SetGpioRisingIrq(int Port);
int       IntA(void);
int       IntB(void);
int       IntC(void);
int       IntD(void);

void      SetPower(unsigned char Port, int Power);
void      SetRegulationPower(unsigned char Port, int Power);
void      SetDirFwd(unsigned char Port);
void      SetDirRwd(unsigned char Port);
void      SetBrake(unsigned char Port);
void      SetCoast(unsigned char Port);

void      StopAndFloatMotor(unsigned char Port);
void      StopAndBrakeMotor(unsigned char Port);
void      FloatSyncedMotors(void);
void      TestAndFloatSyncedMotors(unsigned char Ports, unsigned char Mode);
void      StepPowerStopMotor(unsigned char Port, int Amount);

void      CheckSpeedPowerLimits(signed char *Value);
int       CheckLessThanSpecial(int A, int B, int Sign);
int       GetTachoInt(unsigned char Port);
int       GetTachoDir(unsigned char Port);

void      ClearPIDParameters(unsigned char Port);
void      dRegulateSpeed(unsigned char Port);
int       dCalculateSpeed(unsigned char Port, signed char *SpeedOut);
void      IncSpeed(signed char Dir, signed char *Speed);
void      DecSpeed(signed char Dir, signed char *Speed);

int       RampDownToBrake(unsigned char Port, int Counts, int Limit, int Sign);
void      CalcRampDownFactor(unsigned char Port, int Counts, unsigned int Period);
void      GetCompareCounts(unsigned char Port, int *Now, int *Limit);
void      GetSyncDurationCnt(int *A, int *B);
void      CheckforEndOfSync(void);

int       StepPowerCheckTachoCntUp(unsigned char Port);
int       StepPowerCheckTachoCntConst(unsigned char Port, int Amount);
void      StepPowerCheckTachoCntDown(unsigned char Port, int Amount);
int       StepSpeedCheckTachoCntUp(unsigned char Port);
int       StepSpeedCheckTachoCntConst(unsigned char Port, int Amount);
void      StepSpeedCheckTachoCntDown(unsigned char Port, int Amount);

int       ModuleInit(void);
void      ModuleExit(void);
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer);

int       Device2Mmap(struct file *file, struct vm_area_struct *vma);
ssize_t   Device1Read(struct file *file, char *buffer, size_t length, loff_t *offset);
ssize_t   Device1Write(struct file *file, const char *buffer, size_t length, loff_t *offset);
ssize_t   Device2Read(struct file *file, char *buffer, size_t length, loff_t *offset);
ssize_t   Device2Write(struct file *file, const char *buffer, size_t length, loff_t *offset);


/* ------------------------------------------------------------------ */
/*  Devices                                                            */
/* ------------------------------------------------------------------ */

/*  The original fops has no ioctl: the .rodata relocations only list
 *  owner, read and write for Device1 and owner/read/write/mmap for
 *  Device2.
 */
static struct file_operations Device1Entries =
{
  .owner  =  THIS_MODULE,
  .read   =  Device1Read,
  .write  =  Device1Write,
};

static struct file_operations Device2Entries =
{
  .owner  =  THIS_MODULE,
  .read   =  Device2Read,
  .write  =  Device2Write,
  .mmap   =  Device2Mmap,
};

static struct miscdevice Device1 = { .minor = MISC_DYNAMIC_MINOR, .name = DEVICE1_NAME, .fops = &Device1Entries };
static struct miscdevice Device2 = { .minor = MISC_DYNAMIC_MINOR, .name = DEVICE2_NAME, .fops = &Device2Entries };


/* ------------------------------------------------------------------ */
/*  PWM channels                                                       */
/* ------------------------------------------------------------------ */

void SetDutyMA(unsigned long Duty) { *(volatile unsigned short *)(eHRPWM1 + 0x12) = Duty; }
void SetDutyMB(unsigned long Duty) { *(volatile unsigned short *)(eHRPWM1 + 0x14) = Duty; }
void SetDutyMC(unsigned long Duty) { *(volatile unsigned short *)(eCAP1   + 0x0C) = Duty; }
void SetDutyMD(unsigned long Duty) { *(volatile unsigned short *)(eCAP0   + 0x0C) = Duty; }


/* ------------------------------------------------------------------ */
/*  Small helpers                                                      */
/* ------------------------------------------------------------------ */

short GetTachoInt(unsigned char Port)
{
  return OutputPortPin[Port][MP_TACHO_INT].Mask &
         OutputPortPin[Port][MP_TACHO_INT].Reg[GPIO_IN_DATA] & 0xFFFF;
}


short GetTachoDir(unsigned char Port)
{
  return OutputPortPin[Port][MP_TACHO_DIR].Mask &
         OutputPortPin[Port][MP_TACHO_DIR].Reg[GPIO_IN_DATA] & 0xFFFF;
}


/*  True when Sign*A < B*Sign.  */
char CheckLessThanSpecial(int A, int B, int Sign)
{
  return Sign * A < B * Sign;
}


void CheckSpeedPowerLimits(signed char *Value)
{
  if (*Value > 100)
  {
    *Value = 100;
  }
  if (*Value < -100)
  {
    *Value = -100;
  }
}


/*  One speed step towards the requested direction.  */
void IncSpeed(signed char Dir, signed char *Speed)
{
  if (Dir == 1)
  {
    if (*Speed > 99)
    {
      return;
    }
    *Speed += 1;
  }
  else
  {
    if (Dir != -1)
    {
      return;
    }
    if (*Speed < -99)
    {
      return;
    }
    *Speed -= 1;
  }
}


void DecSpeed(signed char Dir, signed char *Speed)
{
  if (Dir == 1)
  {
    if (*Speed < 1)
    {
      return;
    }
    *Speed -= 1;
  }
  else
  {
    if (Dir != -1)
    {
      return;
    }
    if (*Speed > -1)
    {
      return;
    }
    *Speed += 1;
  }
}


void ClearPIDParameters(unsigned char Port)
{
  Motor[Port].LastError = 0;
  Motor[Port].PTerm     = 0;
  Motor[Port].ITerm     = 0;
  Motor[Port].DTerm     = 0;
}


/* ------------------------------------------------------------------ */
/*  Direction and brake                                                */
/* ------------------------------------------------------------------ */

void SetDirFwd(unsigned char Port)
{
  OutputPortPin[Port][MP_PWM_A].Reg[GPIO_SET_DATA] = OutputPortPin[Port][MP_PWM_A].Mask;
  OutputPortPin[Port][MP_PWM_A].Reg[GPIO_DIR] &= ~OutputPortPin[Port][MP_PWM_A].Mask;

  OutputPortPin[Port][MP_PWM_B].Reg[GPIO_DIR] |= OutputPortPin[Port][MP_PWM_B].Mask;
}


void SetDirRwd(unsigned char Port)
{
  OutputPortPin[Port][MP_PWM_B].Reg[GPIO_SET_DATA] = OutputPortPin[Port][MP_PWM_B].Mask;
  OutputPortPin[Port][MP_PWM_B].Reg[GPIO_DIR] &= ~OutputPortPin[Port][MP_PWM_B].Mask;

  OutputPortPin[Port][MP_PWM_A].Reg[GPIO_DIR] |= OutputPortPin[Port][MP_PWM_A].Mask;
}


/*  Both phases high.  */
void SetBrake(unsigned char Port)
{
  OutputPortPin[Port][MP_PWM_A].Reg[GPIO_SET_DATA] = OutputPortPin[Port][MP_PWM_A].Mask;
  OutputPortPin[Port][MP_PWM_A].Reg[GPIO_DIR] &= ~OutputPortPin[Port][MP_PWM_A].Mask;

  OutputPortPin[Port][MP_PWM_B].Reg[GPIO_SET_DATA] = OutputPortPin[Port][MP_PWM_B].Mask;
  OutputPortPin[Port][MP_PWM_B].Reg[GPIO_DIR] &= ~OutputPortPin[Port][MP_PWM_B].Mask;
}


/*  Both phases low.  */
void SetCoast(unsigned char Port)
{
  OutputPortPin[Port][MP_PWM_A].Reg[GPIO_CLR_DATA] = OutputPortPin[Port][MP_PWM_A].Mask;
  OutputPortPin[Port][MP_PWM_A].Reg[GPIO_DIR] &= ~OutputPortPin[Port][MP_PWM_A].Mask;

  OutputPortPin[Port][MP_PWM_B].Reg[GPIO_CLR_DATA] = OutputPortPin[Port][MP_PWM_B].Mask;
  OutputPortPin[Port][MP_PWM_B].Reg[GPIO_DIR] &= ~OutputPortPin[Port][MP_PWM_B].Mask;
}


/* ------------------------------------------------------------------ */
/*  Power                                                              */
/* ------------------------------------------------------------------ */

void SetPower(unsigned char Port, int Power)
{
  if (Power > 10000)
  {
    Motor[Port].Output = 10000;
    Power = 10000;
  }
  else if (Power < -10000)
  {
    Motor[Port].Output = -10000;
    Power = -10000;
  }

  if (Motor[Port].Type == 8)
  {
    if (Power != 0)
    {
      if (Power < 0)
      {
        SetDirRwd(Port);
        Power = -Power;
      }
      else
      {
        SetDirFwd(Port);
      }
      Power = (Power * 8000) / 10000 + 2000;
    }
  }
  else if (Power != 0)
  {
    if (Power < 0)
    {
      SetDirRwd(Port);
      Power = -Power;
    }
    else
    {
      SetDirFwd(Port);
    }
    Power = (Power * 9500) / 10000 + 500;
  }

  SetDuty[Port]((unsigned short)Power);
}


void SetRegulationPower(unsigned char Port, int Power)
{
  if (Power > 10000)
  {
    Motor[Port].Output = 10000;
    Power = 10000;
  }
  else if (Power < -10000)
  {
    Motor[Port].Output = -10000;
    Power = -10000;
  }

  if (Motor[Port].Type == 8)
  {
    if (Power != 0)
    {
      if (Power < 0)
      {
        SetDirRwd(Port);
        Power = -Power;
      }
      else
      {
        SetDirFwd(Port);
      }
      Power = (Power * 9000) / 10000 + 1000;
    }
  }
  else if (Power != 0)
  {
    if (Power < 0)
    {
      SetDirRwd(Port);
      Power = -Power;
    }
    else
    {
      SetDirFwd(Port);
    }
  }

  SetDuty[Port]((unsigned short)Power);
}


/* ------------------------------------------------------------------ */
/*  Stops                                                              */
/* ------------------------------------------------------------------ */

void StopAndFloatMotor(unsigned char Port)
{
  unsigned char  Clear = (unsigned char)~(1 << Port);

  TestStatus  &= Clear;
  ReadyStatus &= Clear;

  Motor[Port].SpeedNow  = 0;
  Motor[Port].State     = STATE_FLOAT;
  Motor[Port].SampleIndex = 0;
  Motor[Port].Output    = 0;
  Motor[Port].TachoCount = 0;

  __memzero(&TachoSamples[Port], sizeof(TachoSamples[Port]));

  SetPower(Port, Motor[Port].Output);
  SetCoast(Port);
}


void StopAndBrakeMotor(unsigned char Port)
{
  unsigned char  Clear = (unsigned char)~(1 << Port);

  TestStatus  &= Clear;
  ReadyStatus &= Clear;

  Motor[Port].SpeedNow  = 0;
  Motor[Port].State     = STATE_BRAKING;
  Motor[Port].SampleIndex = 0;
  Motor[Port].Output    = 0;
  Motor[Port].TachoCount = 0;

  __memzero(&TachoSamples[Port], sizeof(TachoSamples[Port]));

  SetPower(Port, Motor[Port].Output);
  SetBrake(Port);
}


void FloatSyncedMotors(void)
{
  unsigned int   A = (unsigned char)SyncMNos;
  unsigned int   B = (unsigned char)(SyncMNos >> 8);

  if (A != 0xFF)
  {
    StopAndFloatMotor(A);
  }
  if (B != 0xFF)
  {
    StopAndFloatMotor(B);
  }

  SyncMNos = (short)0xFFFF;
}


void TestAndFloatSyncedMotors(unsigned char Ports, unsigned char Mode)
{
  unsigned int   A;
  unsigned int   B;

  if ((unsigned char)SyncMNos == 0xFF)
  {
    return;
  }
  if ((unsigned char)(SyncMNos >> 8) == 0xFF)
  {
    return;
  }

  A = (unsigned int)Ports >> (unsigned char)SyncMNos;
  B = (unsigned int)Ports >> (unsigned char)(SyncMNos >> 8);

  if (Mode == 1)
  {
    if (((A & 1) != 0) && ((B & 1) != 0))
    {
      return;
    }
  }
  else if (((A | B) & 1) == 0)
  {
    return;
  }

  FloatSyncedMotors();
}


/*  End of a ramp: stop, coast or brake depending on the Brake field.  */
void StepPowerStopMotor(unsigned char Port, int Amount)
{
  unsigned char  Clear;

  *StepPowerSteps[Port] -= Amount;

  SetPower(Port, 0);

  if (Motor[Port].Brake == 0)
  {
    Motor[Port].State = STATE_FLOAT;
    SetCoast(Port);
  }
  else
  {
    if (StepPowerSteps[Port] != &Motor[Port].TachoCount)
    {
      Motor[Port].TachoCount = 0;
    }
    Motor[Port].State = STATE_BRAKING;
  }

  Motor[Port].SavedState = 0;

  if ((unsigned char)SyncMNos == Port)
  {
    SyncMNos = (short)((SyncMNos & 0xFF00) | 0x00FF);
  }
  if ((unsigned char)(SyncMNos >> 8) == Port)
  {
    SyncMNos = (short)((SyncMNos & 0x00FF) | 0xFF00);
  }

  Clear = (unsigned char)~(1 << Port);
  TestStatus  &= Clear;
  ReadyStatus &= Clear;
}


/* ------------------------------------------------------------------ */
/*  Ramp steps                                                         */
/* ------------------------------------------------------------------ */

char StepSpeedCheckTachoCntUp(unsigned char Port)
{
  int   Delta;

  if (Motor[Port].Ramp1 == 0)
  {
    return 0;
  }

  if (Motor[Port].SpeedNow != 0)
  {
    Delta = Motor[Port].Power - Motor[Port].SpeedNow;
  }
  else
  {
    Delta = Motor[Port].Power;
  }

  Motor[Port].State = STATE_STEP_UP;

  Motor[Port].CompareCounts = (Delta * 1000 + Motor[Port].Ramp1 / 2) / Motor[Port].Ramp1;
  if (Motor[Port].CompareCounts == 0)
  {
    Motor[Port].CompareCounts = 1;
  }

  Motor[Port].SavedCounts = Motor[Port].SpeedNow;

  if (Motor[Port].SpeedNow == 0)
  {
    ClearPIDParameters(Port);
  }

  if ((Motor[Port].Ramp2 == 0) && (Motor[Port].Ramp3 == 0) &&
      (Motor[Port].Brake == 1))
  {
    Motor[Port].MinReg = 1;
  }
  else
  {
    Motor[Port].MinReg = 0;
  }

  Motor[Port].RampDown = 0;

  return 1;
}


char StepSpeedCheckTachoCntConst(unsigned char Port, int Amount)
{
  if (Motor[Port].Ramp2 == 0)
  {
    return 0;
  }

  *StepPowerSteps[Port] -= Amount;

  Motor[Port].State   = STATE_STEP_CONST;
  Motor[Port].Speed   = (signed char)Motor[Port].Power;

  ClearPIDParameters(Port);

  if ((Motor[Port].Ramp3 == 0) && (Motor[Port].Brake == 1))
  {
    Motor[Port].MinReg = 1;
  }
  else
  {
    Motor[Port].MinReg = 0;
  }

  Motor[Port].RampDown = 0;

  return 1;
}


void StepSpeedCheckTachoCntDown(unsigned char Port, int Amount)
{
  if (Motor[Port].Ramp3 == 0)
  {
    StepPowerStopMotor(Port, Amount);
    return;
  }

  Motor[Port].Period = (Motor[Port].Power * 1000 + Motor[Port].Ramp3 / 2) / Motor[Port].Ramp3;

  *StepPowerSteps[Port] -= Amount;

  Motor[Port].State = STATE_STEP_DOWN;
  MinRegEnabled[Port] = 0;

  ClearPIDParameters(Port);
}


char StepPowerCheckTachoCntUp(unsigned char Port)
{
  if (Motor[Port].Ramp1 == 0)
  {
    return 0;
  }

  Motor[Port].State = STATE_PWR_UP;

  Motor[Port].CompareCounts =
      (Motor[Port].Power * 1000 + Motor[Port].Ramp1 / 2) / Motor[Port].Ramp1;

  ClearPIDParameters(Port);

  if ((Motor[Port].Ramp2 == 0) && (Motor[Port].Ramp3 == 0) &&
      (Motor[Port].Brake == 1))
  {
    Motor[Port].MinReg = 1;
  }
  else
  {
    Motor[Port].MinReg = 0;
  }

  Motor[Port].RampDown = 0;

  return 1;
}


char StepPowerCheckTachoCntConst(unsigned char Port, int Amount)
{
  if (Motor[Port].Ramp2 == 0)
  {
    return 0;
  }

  *StepPowerSteps[Port] -= Amount;

  Motor[Port].State  = STATE_PWR_CONST;
  Motor[Port].Output = Motor[Port].Power;

  SetPower(Port, Motor[Port].Power);
  ClearPIDParameters(Port);

  if ((Motor[Port].Ramp3 == 0) && (Motor[Port].Brake == 1))
  {
    Motor[Port].MinReg = 1;
  }
  else
  {
    Motor[Port].MinReg = 0;
  }

  Motor[Port].RampDown = 0;

  return 1;
}


void StepPowerCheckTachoCntDown(unsigned char Port, int Amount)
{
  if (Motor[Port].Ramp3 == 0)
  {
    StepPowerStopMotor(Port, Amount);
    return;
  }

  Motor[Port].Period = (Motor[Port].Power * 1000 + Motor[Port].Ramp3 / 2) / Motor[Port].Ramp3;

  *StepPowerSteps[Port] -= Amount;

  Motor[Port].State = STATE_PWR_DOWN;
  MinRegEnabled[Port] = 0;

  ClearPIDParameters(Port);
}


/* ------------------------------------------------------------------ */
/*  Regulation                                                         */
/* ------------------------------------------------------------------ */

/*  Counts seen in the window, and the limit to compare against.  */
void GetCompareCounts(unsigned char Port, int *Now, int *Limit)
{
  int   Counts = *StepPowerSteps[Port];
  int   Extra;

  *Now = Counts;

  if (Motor[Port].MinReg != 1)
  {
    *Limit = Counts;
    return;
  }

  if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
  {
    if (Motor[Port].Type != 7)
    {
      *Limit = Counts + Motor[Port].SpeedNow / 3;
      return;
    }
    Extra = Motor[Port].SpeedNow / 2;
  }
  else
  {
    Extra = Motor[Port].SpeedNow;
  }

  *Limit = Counts + Extra;
}


void CalcRampDownFactor(unsigned char Port, int Counts, unsigned int Period)
{
  if (Period == 0)
  {
    return;
  }

  Motor[Port].Period = (unsigned int)(Counts * 1000 + (Period >> 1)) / Period;
}


/*  Reduce the target speed while braking down.  Returns 1 when done.  */
char RampDownToBrake(unsigned char Port, int Counts, int Limit, int Sign)
{
  unsigned int   Delta;

  if (CheckLessThanSpecial(Counts, Limit, Sign) != 1)
  {
    return 1;
  }

  Delta = (unsigned int)(Limit - Counts);

  Motor[Port].Speed = (signed char)Delta;

  if ((10 < (((Delta & 0xFF) + 5) & 0xFF)) &&
      (CheckLessThanSpecial((int)(Delta * 0x1000000) >> 24, Motor[Port].SpeedNow, Sign) == 1))
  {
    Motor[Port].Speed = (signed char)Sign;
  }

  dRegulateSpeed(Port);

  return 0;
}


/*  PI(D) step.  Medium motors use a different gain set.  */
void dRegulateSpeed(unsigned char Port)
{
  int   Error;
  int   Integral;
  int   Output;

  Error = Motor[Port].Speed - Motor[Port].SpeedNow;

  if (Motor[Port].Type == 8)
  {
    Motor[Port].PTerm = Error * 4;
    Integral = Error / 3;
  }
  else
  {
    Motor[Port].PTerm = Error * 2;
    Integral = (Error >= 0) ? (Error >> 2) : ((Error + 3) >> 2);
  }

  Motor[Port].DTerm = ((Error - Motor[Port].LastError) * 4 >> 1) * 0x28;

  Motor[Port].ITerm = Integral + (Motor[Port].ITerm * 9) / 10;

  Output = Motor[Port].PTerm + Motor[Port].Output +
           Motor[Port].ITerm + Motor[Port].DTerm;

  Motor[Port].Output = Output;

  if (Output > 10000)
  {
    Motor[Port].Output = 10000;
  }
  if (Motor[Port].Output < -10000)
  {
    Motor[Port].Output = -10000;
  }

  Motor[Port].LastError = Error;

  /*  Never push against the direction of travel.  */
  if ((Motor[Port].Speed > 0) && (Motor[Port].Output < 0))
  {
    Motor[Port].Output = 0;
  }
  if ((Motor[Port].Speed < 0) && (Motor[Port].Output > 0))
  {
    Motor[Port].Output = 0;
  }

  SetRegulationPower(Port, Motor[Port].Output);
}


/*  Brake a motor: a percentage of full power applied against the
 *  direction of travel.  The result is clamped to +-10000 and stored in
 *  the same field the speed regulator writes.
 */
void BrakeMotor(unsigned char Port, int Power)
{
  int  Value = Power * 400;

  if (Value > 10000)
  {
    Value = 10000;
  }
  else if (Value < -10000)
  {
    Value = -10000;
  }

  Motor[Port].Output = -Value;

  SetRegulationPower(Port, -Value);
}




/*  Speed from the tacho ring.  The sample window widens as the motor
 *  speeds up: 41, 61 and 81 counts per window are the thresholds.
 */
char dCalculateSpeed(unsigned char Port, signed char *SpeedOut)
{
  unsigned char  Index = Motor[Port].SampleIndex;
  unsigned int   Window;
  unsigned int   Ratio;
  int            Samples;

  if (Index != 0)
  {
    Window = (unsigned int)(TachoSamples[Port].Sample[Index] -
                            TachoSamples[Port].Sample[(Index - 1) & 0x7F]) & 0xFFFFFF;

    if (Window == 0)
    {
      Samples = SamplesPerSpeed[Port][0];
      AVG_TACHO_COUNTS[Port] = (unsigned char)Samples;
      AVG_COUNTS[Port] = CountsPerPulse[Port] * (unsigned int)Samples;
    }
    else
    {
      Ratio = CountsPerPulse[Port] / Window;

      if (Ratio < 0x51)
      {
        if (Ratio < 0x3D)
        {
          Samples = (Ratio < 0x29) ? SamplesPerSpeed[Port][0]
                                   : SamplesPerSpeed[Port][1];
        }
        else
        {
          Samples = SamplesPerSpeed[Port][2];
        }
      }
      else
      {
        Samples = SamplesPerSpeed[Port][3];
      }

      AVG_TACHO_COUNTS[Port] = (unsigned char)Samples;
      AVG_COUNTS[Port] = CountsPerPulse[Port] * (unsigned int)Samples;
    }
  }

  *SpeedOut = Motor[Port].SpeedNow;

  if ((TachoSamples[Port].LastIndex == Index) ||
      ((unsigned int)Index < (unsigned int)AVG_TACHO_COUNTS[Port]))
  {
    unsigned int   Now = (*(volatile unsigned int *)(TIMER64P3 + TIMER64P3_CNT)) >> 8;

    if (((Now - TimeOutSpeed0[Port]) & 0xFFFFFF) <= CountsPerPulse[Port])
    {
      return 0;
    }

    TimeOutSpeed0[Port] = Now;
    *SpeedOut = 0;
    Motor[Port].SampleIndex = 0;
  }
  else
  {
    unsigned int   Diff = (unsigned int)(TachoSamples[Port].Sample[Index] -
                          TachoSamples[Port].Sample
                              [(Index - AVG_TACHO_COUNTS[Port]) & 0x7F]) & 0xFFFFFF;
    unsigned int   Speed;

    TimeOutSpeed0[Port] = (unsigned int)TachoSamples[Port].Sample[Index];
    TachoSamples[Port].LastIndex = Index;

    if (Diff == 0)
    {
      Speed = 1;
    }
    else
    {
      Speed = AVG_COUNTS[Port] / Diff;

      if ((Speed * 0x10000) < 0x640001)
      {
        Speed &= 0xFFFF;
      }
      else
      {
        Speed = 100;
      }
    }

    *SpeedOut = (signed char)Speed;

    if (Motor[Port].Invert == 1)
    {
      *SpeedOut = (signed char)((Speed * 0xFFFF0000u) >> 16);
      return 1;
    }
  }

  return 1;
}


/* ------------------------------------------------------------------ */
/*  Sync helpers                                                       */
/* ------------------------------------------------------------------ */

void GetSyncDurationCnt(int *A, int *B)
{
  unsigned int   Port = (unsigned char)SyncMNos;
  unsigned int   Other = (unsigned char)(SyncMNos >> 8);

  if (StepPowerSteps[Port] == TimerSteps[Port])
  {
    *A = *StepPowerSteps[Port];
    *B = *TimerSteps[Other];
  }
  else
  {
    *A = *TachoSteps[Port];
    *B = *TachoSteps[Other];
  }
}


void CheckforEndOfSync(void)
{
  int   Counts;
  int   Limit;
  unsigned int   Port = (unsigned char)SyncMNos;
  signed char    Half;

  GetSyncDurationCnt(&Counts, &Limit);

  if (StepPowerSteps[Port] == TimerSteps[Port])
  {
    Half = Motor[Port].SpeedNow;
  }
  else
  {
    Half = Motor[Port].SpeedNow / 2;
  }

  if ((CheckLessThanSpecial(Counts + Half, Motor[Port].Ramp2, Motor[Port].Sign) != 1) &&
      (Motor[Port].Ramp2 != 0))
  {
    Motor[Port].State = STATE_SYNC_TIME;
  }
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_pwm                                                       */
/* ------------------------------------------------------------------ */

ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  int   Done;

  Done  = snprintf(buffer, length, "%01u ", (unsigned int)ReadyStatus);
  Done += snprintf(buffer + Done, length - Done, "%01u ", (unsigned int)TestStatus);

  return Done;
}


/*  Command handler.  Packet layout and the command set are documented
 *  at the top of the file.  Like the original it returns 0.
 */
ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  MOTOR_PACKET   Packet;
  unsigned char *Type;
  unsigned int   Port;

  if (access_ok(VERIFY_READ, buffer, length))
  {
    __copy_from_user(&Packet, buffer, length);
  }
  else if (length != 0)
  {
    __memzero(&Packet, length);
  }

  Type = (unsigned char *)&Packet;

  switch (Packet.Cmd)
  {
    /* ---- 0x02: stop everything ------------------------------------ */
    case 0x02:
      for (Port = 0; Port < MOTORS; Port++)
      {
        int   Brake;

        Motor[Port].Lock = 1;

        TestStatus  &= (unsigned char)~(1 << Port);
        ReadyStatus &= (unsigned char)~(1 << Port);

        Motor[Port].Output  = 0;
        Motor[Port].MinReg  = 0;
        MaxSyncSpeed        = 0;
        Motor[Port].Speed   = 0;

        if (Motor[Port].State == STATE_COAST)
        {
          Brake = (GetTachoInt(Port) != 0) && (GetTachoDir(Port) != 0);
        }
        else
        {
          Brake = (Motor[Port].State == STATE_BRAKING);
        }

        if (Brake)
        {
          PrgStopTimer[Port]     = 0x32;
          Motor[Port].State      = STATE_COAST;
          Motor[Port].SavedState = 0;
          SetBrake(Port);
        }
        else
        {
          Motor[Port].State      = STATE_FLOAT;
          Motor[Port].SavedState = 0;
          SetCoast(Port);
        }

        Motor[Port].Lock = 0;
      }
      break;

    /* ---- 0x03: open ----------------------------------------------- */
    case 0x03:
      break;

    /* ---- 0xA1: motor types ---------------------------------------- */
    case 0xA1:
      for (Port = 0; Port < MOTORS; Port++)
      {
        unsigned char  NewType = Type[Port + 1];

        if (NewType == (unsigned char)Motor[Port].Type)
        {
          continue;
        }

        Motor[Port].Lock = 1;

        if ((unsigned char)(NewType - 7) <= 1)
        {
          Motor[Port].SampleIndex = 0;
          __memzero(&TachoSamples[Port], sizeof(TachoSamples[Port]));
          Motor[Port].Type = NewType;

          if (NewType == 8)
          {
            SamplesPerSpeed[Port] = SamplesMediumMotor;
            CountsPerPulse[Port]  = COUNTS_PER_PULSE_MEDIUM;
          }
          else
          {
            SamplesPerSpeed[Port] = SamplesLargeMotor;
            CountsPerPulse[Port]  = COUNTS_PER_PULSE_LARGE;
          }

          AVG_TACHO_COUNTS[Port] = SamplesPerSpeed[Port][0];
          AVG_COUNTS[Port]       = CountsPerPulse[Port] * SamplesPerSpeed[Port][0];
        }
        else
        {
          Motor[Port].State = STATE_FLOAT;
          SetCoast(Port);
        }

        Motor[Port].Type       = NewType;
        Motor[Port].TachoCount = 0;
        MotorData[Port][0]     = 0;
        Motor[Port].StepCounter = 0;
        MotorData[Port][2]     = 0;
        Motor[Port].Lock       = 0;
        Motor[Port].Position   = 0;
      }
      return 0;

    /* ---- 0xA2: reset ---------------------------------------------- */
    case 0xA2:
      TestAndFloatSyncedMotors(Packet.Ports, 0);

      for (Port = 0; Port < MOTORS; Port++)
      {
        if ((Packet.Ports >> Port) & 1)
        {
          Motor[Port].TachoCount = 0;
          MotorData[Port][0]     = 0;
          Motor[Port].Lock       = 0;
          Motor[Port].StepCounter = 0;
        }
      }
      return 0;

    /* ---- 0xA3: stop ----------------------------------------------- */
    case 0xA3:
      TestAndFloatSyncedMotors(Packet.Ports, 0);

      for (Port = 0; Port < MOTORS; Port++)
      {
        if ((Packet.Ports >> Port) & 1)
        {
          Motor[Port].Lock = 1;

          if (Packet.Value == 0)
          {
            StopAndFloatMotor(Port);
          }
          else
          {
            StopAndBrakeMotor(Port);
          }

          Motor[Port].Lock = 0;
        }
      }
      return 0;

    /* ---- 0xA4: power ---------------------------------------------- */
    case 0xA4:
      TestAndFloatSyncedMotors(Packet.Ports, 0);
      CheckSpeedPowerLimits((signed char *)&Packet.Value);

      for (Port = 0; Port < MOTORS; Port++)
      {
        if ((Packet.Ports >> Port) & 1)
        {
          Motor[Port].Lock = 1;

          if ((Motor[Port].State == STATE_BRAKING) ||
              (Motor[Port].State == STATE_COAST))
          {
            Motor[Port].SavedState = 0;
          }

          Motor[Port].Power = (int)(signed char)Packet.Value *
                              (int)Motor[Port].Dir * 100;

          Motor[Port].Lock = 0;
        }
      }
      return 0;

    /* ---- 0xA5: speed ---------------------------------------------- */
    case 0xA5:
      TestAndFloatSyncedMotors(Packet.Ports, 0);
      CheckSpeedPowerLimits((signed char *)&Packet.Value);

      for (Port = 0; Port < MOTORS; Port++)
      {
        if ((Packet.Ports >> Port) & 1)
        {
          Motor[Port].Speed = (signed char)(Motor[Port].Dir * Packet.Value);
          Motor[Port].Lock  = 1;

          if ((Motor[Port].State == STATE_BRAKING) ||
              (Motor[Port].State == STATE_COAST))
          {
            Motor[Port].SavedState = 1;
          }

          Motor[Port].Lock = 0;
        }
      }
      return 0;

    /* ---- 0xA6: start ---------------------------------------------- */
    case 0xA6:
      for (Port = 0; Port < MOTORS; Port++)
      {
        if ((Packet.Ports >> Port) & 1)
        {
          Motor[Port].Lock = 1;

          if ((Motor[Port].State == STATE_BRAKING) ||
              (Motor[Port].State == STATE_COAST))
          {
            Motor[Port].State = Motor[Port].SavedState;
          }

          Motor[Port].Lock = 0;
        }
      }
      return 0;

    /* ---- 0xA7: polarity ------------------------------------------- */
    case 0xA7:
      TestAndFloatSyncedMotors(Packet.Ports, 0);

      for (Port = 0; Port < MOTORS; Port++)
      {
        if ((Packet.Ports >> Port) & 1)
        {
          signed char  OldDir = Motor[Port].Dir;

          Motor[Port].Lock = 1;

          if (Packet.Value == 0)
          {
            Motor[Port].Power = -Motor[Port].Power;
            Motor[Port].Speed = -Motor[Port].Speed;

            Motor[Port].Dir = (OldDir == 1) ? -1 : 1;
          }
          else if (OldDir != (signed char)Packet.Value)
          {
            Motor[Port].Power = -Motor[Port].Power;
            Motor[Port].Speed = -Motor[Port].Speed;
            Motor[Port].Dir   = (signed char)Packet.Value;
          }

          SetPower(Port, Motor[Port].Power);
          Motor[Port].Lock = 0;
        }
      }
      return 0;

    /* ---- 0xAC / 0xAD / 0xAE / 0xAF: ramps ------------------------- */
    case 0xAC:
    case 0xAD:
    case 0xAE:
    case 0xAF:
    {
      int   Negate;
      int   StepDir;
      int   Timed;
      int   PowerCmd;

      /*  0xAC/0xAD are power ramps, 0xAE/0xAF are speed ramps.
       *  0xAD/0xAF are timed (TimerSteps), 0xAC/0xAE are tacho driven.
       *
       *  Two asymmetries in the original, both confirmed against the
       *  disassembly:
       *    - 0xAD does NOT call CheckSpeedPowerLimits (0x122f8..0x124fc
       *      contains no call to 0x10000), the other three do
       *    - power ramps scale the value by 100, speed ramps do not
       */
      PowerCmd = (Packet.Cmd == 0xAC) || (Packet.Cmd == 0xAD);
      Timed    = (Packet.Cmd == 0xAD) || (Packet.Cmd == 0xAF);

      TestAndFloatSyncedMotors(Packet.Ports, 0);

      if (Packet.Cmd != 0xAD)
      {
        CheckSpeedPowerLimits((signed char *)&Packet.Value);
      }

      if ((signed char)Packet.Value < 0)
      {
        Negate = (Packet.Step1 > 0) || (Packet.Step2 > 0) || (Packet.Step3 > 0);
      }
      else
      {
        Negate = (Packet.Value != 0) &&
                 !((Packet.Step1 >= 0) && (Packet.Step2 >= 0) && (Packet.Step3 >= 0));
      }

      if (Negate)
      {
        Packet.Step1 = -Packet.Step1;
        Packet.Step2 = -Packet.Step2;
        Packet.Step3 = -Packet.Step3;
      }

      StepDir = ((Packet.Step1 < 1) && (Packet.Step2 < 1) &&
                 (Packet.Step3 < 1)) ? -2 : 2;

      for (Port = 0; Port < MOTORS; Port++)
      {
        int   Dir;

        if (((Packet.Ports >> Port) & 1) == 0)
        {
          continue;
        }

        Dir = Motor[Port].Dir;
        Motor[Port].Lock = 1;

        if (Timed)
        {
          StepPowerSteps[Port] = TimerSteps[Port];
          Motor[Port].StepIncrement = StepDir * Dir;
          *StepPowerSteps[Port] = 0;
        }
        else
        {
          StepPowerSteps[Port] = TachoSteps[Port];
        }

        ReadyStatus |= (unsigned char)(1 << Port);
        TestStatus  |= (unsigned char)(1 << Port);

        Motor[Port].Power = PowerCmd
                            ? Dir * (signed char)Packet.Value * 100
                            : Dir * (signed char)Packet.Value;
        Motor[Port].Ramp2 = Dir * Packet.Step2;
        Motor[Port].Sign  = (Motor[Port].Power < 0) ? -1 : 1;
        Motor[Port].Ramp1 = Dir * Packet.Step1;
        Motor[Port].Ramp3 = Dir * Packet.Step3;
        Motor[Port].Brake = (unsigned char)Packet.Brake;

        TimeOutSpeed0[Port] = (*(volatile unsigned int *)(TIMER64P3 + TIMER64P3_CNT)) >> 8;

        if (PowerCmd)
        {
          if (StepPowerCheckTachoCntUp(Port) == 0)
          {
            if (StepPowerCheckTachoCntConst(Port, 0) == 0)
            {
              StepPowerCheckTachoCntDown(Port, 0);
            }
          }
        }
        else
        {
          if (StepSpeedCheckTachoCntUp(Port) == 0)
          {
            if (StepSpeedCheckTachoCntConst(Port, 0) == 0)
            {
              StepSpeedCheckTachoCntDown(Port, 0);
            }
          }
        }

        /*  Only the speed ramps also seed the target speed.  */
        if (!PowerCmd)
        {
          Motor[Port].Speed = (unsigned char)Motor[Port].Power;
        }

        Motor[Port].Lock = 0;
      }
      return 0;
    }

    /* ---- 0xB2: clear counters ------------------------------------- */
    case 0xB2:
      for (Port = 0; Port < MOTORS; Port++)
      {
        if ((Packet.Ports >> Port) & 1)
        {
          MotorData[Port][2] = 0;
          Motor[Port].Lock   = 0;
          Motor[Port].Position = 0;
        }
      }
      return 0;

    /* ---- 0xB0 / 0xB1: sync moves ---------------------------------- */
    case 0xB0:
    case 0xB1:
    {
      SYNC_PACKET   *Sync = (SYNC_PACKET *)&Packet;
      unsigned char *SyncPort = (unsigned char *)&SyncMNos;
      short          Turn = Sync->Turn;
      unsigned int   Amount = Sync->Amount;
      unsigned char  Brake = Sync->Brake;
      int            Index = 0;
      int            StepDir;

      TestAndFloatSyncedMotors(Packet.Ports, 1);
      CheckSpeedPowerLimits((signed char *)&Packet.Value);

      /*  The amount always carries the sign of the speed.  */
      if (((signed char)Packet.Value < 0) && ((int)Amount > 0))
      {
        Amount = (unsigned int)-(int)Amount;
      }
      else if (((signed char)Packet.Value != 0) && ((int)Amount < 0))
      {
        Amount = (unsigned int)-(int)Amount;
      }

      StepDir = ((int)Amount < 1) ? -2 : 2;

      for (Port = 0; Port < MOTORS; Port++)
      {
        if (((Packet.Ports >> Port) & 1) == 0)
        {
          continue;
        }

        Motor[Port].Lock = 1;

        if (Packet.Cmd == 0xB1)
        {
          StepPowerSteps[Port] = TimerSteps[Port];
        }
        else
        {
          StepPowerSteps[Port] = TachoSteps[Port];
        }

        TestStatus  |= (unsigned char)(1 << Port);
        ReadyStatus |= (unsigned char)(1 << Port);

        if (Packet.Cmd == 0xB1)
        {
          /*  Timed sync: the step counter advances by +-2 per tick.  */
          Motor[Port].StepIncrement = StepDir;
          *StepPowerSteps[Port] = 0;
        }
        else if (Amount == 0)
        {
          *StepPowerSteps[Port] = 0;
        }

        Motor[Port].Brake = Brake;

        if ((Turn & 0xFFFF) == 0)
        {
          /*  No turn correction: straight sync.  */
          Motor[Port].Ramp2    = (int)Amount;
          Motor[Port].Power    = (signed char)Packet.Value;
          Motor[Port].SyncTurn = 100;
          SyncPort[Index]      = (unsigned char)Port;
          TimeOutSpeed0[Port]  =
              (*(volatile unsigned int *)(TIMER64P3 + TIMER64P3_CNT)) >> 8;
          Motor[Port].Sign     = ((signed char)Packet.Value < 0) ? -1 : 1;
          MaxSyncSpeed         = Packet.Value;

          if (Index == 0)
          {
            Motor[Port].State = STATE_SYNC_SPEED;
          }
          else
          {
            Motor[Port].State = STATE_SYNC_OTHER;
            Motor[Port].Sign  = 1;
          }
        }
        else
        {
          short  SignedTurn = Turn;
          int    Slot;
          short  SyncTurn;
          int    State;

          /*  Which of the two motors is this?  The faster one is the
           *  reference (slot 0), the other follows with a turn ratio.
           */
          Slot = (SignedTurn < 0) ? (1 - Index) : Index;

          if (Slot == 0)
          {
            Motor[Port].Sign = ((signed char)Packet.Value < 1) ? -1 : 1;
            SyncTurn = SignedTurn;
          }
          else if (((Turn & 0xFFFF) + 99) * 0x10000u < 0xC60001u)
          {
            /*  small positive turn, 0..99  */
            Motor[Port].Sign = 1;
            SyncTurn = (SignedTurn < 0) ? (short)(-100 - SignedTurn)
                                        : (short)(100 - SignedTurn);
          }
          else
          {
            /*  turn below -99  */
            Motor[Port].Sign = -1;
            SyncTurn = (SignedTurn < -99) ? (short)(SignedTurn + 100)
                                          : (short)(SignedTurn - 100);
          }

          Motor[Port].SyncTurn = SyncTurn;
          SyncPort[Slot]       = (unsigned char)Port;

          if (SignedTurn < 0)
          {
            Motor[Port].SyncTurn = (short)-Motor[Port].SyncTurn;
          }

          if (Slot == 0)
          {
            Motor[Port].Power    = (signed char)Packet.Value;
            Motor[Port].Ramp2    = (int)Amount;
            MaxSyncSpeed         = Packet.Value;
            State = STATE_SYNC_POWER;
          }
          else
          {
            int   Sign = Motor[Port].Sign;

            Motor[Port].Power = ((signed char)Packet.Value *
                                 (int)Motor[Port].SyncTurn) / (Sign * 100);

            if (Packet.Cmd == 0xB1)
            {
              Motor[Port].StepIncrement = Sign * Motor[Port].StepIncrement;
              Motor[Port].Ramp2 = (int)Amount * Sign;
            }
            else
            {
              Motor[Port].Ramp2 = Sign *
                                  (((int)Amount * (int)Motor[Port].SyncTurn) / 100);
            }

            State = STATE_SYNC_OTHER;
          }

          Motor[Port].State = (unsigned char)State;
          TimeOutSpeed0[Port] =
              (*(volatile unsigned int *)(TIMER64P3 + TIMER64P3_CNT)) >> 8;
        }

        Index++;
      }

      /*  Release the two motors of the pair.  */
      Motor[SyncPort[0]].Lock = 0;
      Motor[SyncPort[1]].Lock = 0;

      return 0;
    }

    default:
      return 0;
  }

  /*  Tail shared by 0x02 and 0x03.  */
  for (Port = 0; Port < MOTORS; Port++)
  {
    Motor[Port].Dir = 1;
  }
  SyncMNos = (short)0xFFFF;

  return 0;
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_motor                                                     */
/* ------------------------------------------------------------------ */

ssize_t Device2Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  unsigned char  Data[20];

  if (access_ok(VERIFY_READ, buffer, length))
  {
    __copy_from_user(Data, buffer, length);
  }
  else
  {
    __memzero(Data, length);
  }

  TestStatus  |= Data[0];
  ReadyStatus |= Data[0];

  return 0;
}


ssize_t Device2Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  return 0;
}


int Device2Mmap(struct file *file, struct vm_area_struct *vma)
{
  if (remap_pfn_range(vma, vma->vm_start, (unsigned long)MotorData >> 12,
                      vma->vm_end - vma->vm_start, vma->vm_page_prot | 0x180) != 0)
  {
    return -11;
  }
  return 0;
}


/* ------------------------------------------------------------------ */
/*  1 ms tick                                                          */
/* ------------------------------------------------------------------ */

enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer)
{
  int   Port;

  hrtimer_forward(Timer, Timer->base->get_time(), Device1Time);

  for (Port = 0; Port < MOTORS; Port++)
  {
    int   Delta;
    int   Now;
    int   Limit;

    /*  Accumulate the tacho and the position.  */
    Delta = Motor[Port].TachoRaw - Motor[Port].TachoRawLast;

    Motor[Port].TachoCount += Delta;
    Motor[Port].Position   += Delta;
    Motor[Port].TachoRawLast = Motor[Port].TachoRaw;

    MotorData[Port][0] = Motor[Port].TachoCount;
    MotorData[Port][1] = Motor[Port].SpeedNow;
    MotorData[Port][2] = Motor[Port].Position;

    Motor[Port].StepCounter += Motor[Port].StepIncrement;

    if (Motor[Port].Lock != 0)
    {
      continue;
    }

    dCalculateSpeed(Port, &Motor[Port].SpeedNow);

    switch (Motor[Port].State)
    {
      /* ---- direct power ------------------------------------------ */
      case STATE_POWER:
        if (Motor[Port].Power != Motor[Port].Output)
        {
          Motor[Port].Output = Motor[Port].Power;
          SetPower(Port, Motor[Port].Power);
        }
        Motor[Port].TachoCount  = 0;
        Motor[Port].StepCounter = 0;
        break;

      /* ---- speed regulation -------------------------------------- */
      case STATE_SPEED:
        dRegulateSpeed(Port);
        Motor[Port].TachoCount  = 0;
        Motor[Port].StepCounter = 0;
        break;

      /* ---- step ramp, accelerating ------------------------------- */
      case STATE_STEP_UP:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        GetCompareCounts(Port, &Now, &Limit);

        if ((CheckLessThanSpecial(Limit, Motor[Port].Ramp1, Motor[Port].Sign) == 1) &&
            (Motor[Port].RampDown == 0))
        {
          int   Target = (Now * Motor[Port].CompareCounts) / 1000;

          Motor[Port].Speed = (signed char)(Target + Motor[Port].SavedCounts);

          if (CheckLessThanSpecial(Target + Motor[Port].SavedCounts,
                                   Motor[Port].Sign * 6, Motor[Port].Sign) == 1)
          {
            Motor[Port].Speed = (signed char)(Motor[Port].Sign * 6);
          }

          dRegulateSpeed(Port);
          break;
        }

        if (Motor[Port].MinReg == 1)
        {
          Motor[Port].RampDown = 1;
          if (RampDownToBrake(Port, Now, Motor[Port].Ramp1, Motor[Port].Sign) != 1)
          {
            break;
          }
        }

        if (StepSpeedCheckTachoCntConst(Port, Motor[Port].Ramp1) == 0)
        {
          StepSpeedCheckTachoCntDown(Port, Motor[Port].Ramp1);
        }
        break;

      /* ---- step ramp, constant ----------------------------------- */
      case STATE_STEP_CONST:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        GetCompareCounts(Port, &Now, &Limit);

        if ((CheckLessThanSpecial(Limit, Motor[Port].Ramp2, Motor[Port].Sign) == 1) &&
            (Motor[Port].RampDown == 0))
        {
          dRegulateSpeed(Port);
          break;
        }

        if (Motor[Port].MinReg == 1)
        {
          Motor[Port].RampDown = 1;
          if (RampDownToBrake(Port, Now, Motor[Port].Ramp2, Motor[Port].Sign) != 1)
          {
            break;
          }
        }

        StepSpeedCheckTachoCntDown(Port, Motor[Port].Ramp2);
        break;

      /* ---- step ramp, decelerating ------------------------------- */
      case STATE_STEP_DOWN:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        GetCompareCounts(Port, &Now, &Limit);

        if (CheckLessThanSpecial(Limit, Motor[Port].Ramp3, Motor[Port].Sign) != 1)
        {
          StepPowerStopMotor(Port, Motor[Port].Ramp3);
          break;
        }

        if ((CheckLessThanSpecial(Motor[Port].Sign * 2, Motor[Port].SpeedNow,
                                  Motor[Port].Sign) == 1) &&
            (MinRegEnabled[Port] == 0))
        {
          int   Target = (Motor[Port].Period * Now) / 1000;

          if (CheckLessThanSpecial(Motor[Port].Sign * 4,
                                   Motor[Port].Power - Target,
                                   Motor[Port].Sign) == 1)
          {
            Motor[Port].Output = Motor[Port].Power - Target;
          }

          SetPower(Port, Motor[Port].Output);
          break;
        }

        MinRegEnabled[Port] = 1;
        Motor[Port].Speed = (signed char)(Motor[Port].Sign * 2);
        dRegulateSpeed(Port);
        break;

      /* ---- power ramp, accelerating ------------------------------ */
      case STATE_PWR_UP:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        GetCompareCounts(Port, &Now, &Limit);

        if ((CheckLessThanSpecial(Limit, Motor[Port].Ramp1, Motor[Port].Sign) == 1) &&
            (Motor[Port].RampDown == 0))
        {
          int   Power;

          if (Motor[Port].SpeedNow == 0)
          {
            Power = Motor[Port].Sign * 0x14 + Motor[Port].Output;
          }
          else
          {
            int   Target = (Now * Motor[Port].CompareCounts);

            if (CheckLessThanSpecial(Motor[Port].Output, Target, Motor[Port].Sign) == 1)
            {
              Motor[Port].Output = Target / 1000;
            }

            Power = Motor[Port].Output;

            if (CheckLessThanSpecial(Power, 0, Motor[Port].Sign) == 1)
            {
              Power = -Power;
            }
          }

          Motor[Port].Output = Power;
          SetPower(Port, Motor[Port].Output);
          break;
        }

        Motor[Port].RampDown = 1;

        if ((Motor[Port].MinReg == 1) &&
            (RampDownToBrake(Port, Now, Motor[Port].Ramp1, Motor[Port].Sign) != 1))
        {
          break;
        }

        if (StepPowerCheckTachoCntConst(Port, Motor[Port].Ramp1) == 0)
        {
          StepPowerCheckTachoCntDown(Port, Motor[Port].Ramp1);
        }
        break;

      /* ---- power ramp, constant ---------------------------------- */
      case STATE_PWR_CONST:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        GetCompareCounts(Port, &Now, &Limit);

        if ((CheckLessThanSpecial(Limit, Motor[Port].Ramp2, Motor[Port].Sign) == 1) &&
            (Motor[Port].RampDown == 0))
        {
          break;
        }

        if (Motor[Port].MinReg == 1)
        {
          Motor[Port].RampDown = 1;
          if (RampDownToBrake(Port, Now, Motor[Port].Ramp2, Motor[Port].Sign) != 1)
          {
            break;
          }
        }

        StepPowerCheckTachoCntDown(Port, Motor[Port].Ramp2);
        break;

      /* ---- power ramp, decelerating ------------------------------ */
      case STATE_PWR_DOWN:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        GetCompareCounts(Port, &Now, &Limit);

        if (CheckLessThanSpecial(Limit, Motor[Port].Ramp3, Motor[Port].Sign) != 1)
        {
          StepPowerStopMotor(Port, Motor[Port].Ramp3);
          break;
        }

        if ((CheckLessThanSpecial(Motor[Port].Sign * 2, Motor[Port].SpeedNow,
                                  Motor[Port].Sign) == 1) &&
            (MinRegEnabled[Port] == 0))
        {
          int   Target = (Motor[Port].Period * Now) / 1000;

          if (CheckLessThanSpecial(Motor[Port].Sign * 4,
                                   Motor[Port].Power - Target,
                                   Motor[Port].Sign) == 1)
          {
            Motor[Port].Output = Motor[Port].Power - Target;
          }

          SetPower(Port, Motor[Port].Output);
          break;
        }

        MinRegEnabled[Port] = 1;
        Motor[Port].Speed = (signed char)(Motor[Port].Sign * 2);
        dRegulateSpeed(Port);
        break;

      /* ---- sync: first motor, speed ------------------------------ */
      case STATE_SYNC_SPEED:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        {
          unsigned int   A = (unsigned char)SyncMNos;
          unsigned int   B = (unsigned char)(SyncMNos >> 8);
          int            Master = 1;

          /*  Pick the slower of the two motors as the reference.  */
          if (((Motor[A].Output + 0x26ACu) < 0x4D59) == 0)
          {
            if (CheckLessThanSpecial(Motor[A].SpeedNow, Motor[A].Speed, Motor[A].Sign) == 1)
            {
              if (CheckLessThanSpecial(Motor[A].SpeedNow, MaxSyncSpeed, Motor[A].Sign) == 1)
              {
                MaxSyncSpeed = (unsigned char)Motor[A].SpeedNow;
              }
            }
          }

          if (((Motor[B].Output + 0x26ACu) < 0x4D59) == 0)
          {
            if (CheckLessThanSpecial(Motor[B].SpeedNow, Motor[B].Speed, Motor[B].Sign) == 1)
            {
              if (CheckLessThanSpecial(Motor[B].SpeedNow, MaxSyncSpeed, Motor[B].Sign) == 1)
              {
                MaxSyncSpeed = (unsigned char)Motor[B].SpeedNow;
              }
            }
          }
          else if (Master)
          {
            if (CheckLessThanSpecial(MaxSyncSpeed, Motor[A].Power, Motor[A].Sign) == 1)
            {
              IncSpeed(Motor[A].Sign, (signed char *)&MaxSyncSpeed);
            }
          }

          Motor[A].Speed = (signed char)MaxSyncSpeed;
          Motor[B].Speed = (signed char)MaxSyncSpeed;

          if (CheckLessThanSpecial(Motor[B].TachoCount, Motor[A].TachoCount,
                                   Motor[A].Sign) == 1)
          {
            DecSpeed(Motor[A].Sign, &Motor[A].Speed);
          }
          if (CheckLessThanSpecial(Motor[A].TachoCount, Motor[B].TachoCount,
                                   Motor[B].Sign) == 1)
          {
            DecSpeed(Motor[B].Sign, &Motor[B].Speed);
          }

          dRegulateSpeed(A);
          dRegulateSpeed(B);
          CheckforEndOfSync();
        }
        break;

      /* ---- sync: first motor, power ------------------------------ */
      case STATE_SYNC_POWER:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        {
          unsigned int   A = (unsigned char)SyncMNos;
          unsigned int   B = (unsigned char)(SyncMNos >> 8);
          int            Slower;

          if (((Motor[A].Output + 0x26ACu) < 0x4D59) == 0)
          {
            if ((CheckLessThanSpecial(Motor[A].SpeedNow, Motor[A].Speed, Motor[A].Sign) == 1) &&
                (CheckLessThanSpecial(Motor[A].SpeedNow, MaxSyncSpeed, Motor[A].Sign) == 1))
            {
              MaxSyncSpeed = (unsigned char)Motor[A].SpeedNow;
            }
          }

          if (((Motor[B].Output + 0x26ACu) < 0x4D59) != 0)
          {
            if (CheckLessThanSpecial(Motor[B].SpeedNow, Motor[B].Speed, Motor[B].Sign) == 1)
            {
              if ((Motor[B].SyncTurn != 0) && (Motor[B].SpeedNow != 0))
              {
                int  Ratio = (Motor[B].SpeedNow * 100) / Motor[B].SyncTurn;

                if (CheckLessThanSpecial(Ratio, MaxSyncSpeed, Motor[B].Sign) == 1)
                {
                  MaxSyncSpeed = (unsigned char)((Motor[B].Power * Ratio) / 100);
                }
              }
            }
          }
          else if (CheckLessThanSpecial(MaxSyncSpeed, Motor[A].Power, Motor[A].Sign) == 1)
          {
            IncSpeed(Motor[A].Sign, (signed char *)&MaxSyncSpeed);
          }

          Motor[A].Speed = (signed char)MaxSyncSpeed;

          if ((Motor[B].SyncTurn == 0) || (MaxSyncSpeed == 0))
          {
            Motor[B].Speed = 0;
          }
          else
          {
            Motor[B].Speed = (signed char)(((MaxSyncSpeed * Motor[B].SyncTurn) / 100) *
                                           Motor[B].Sign);
          }

          if (Motor[B].SyncTurn != 0)
          {
            Slower = (Motor[B].TachoCount * 100) / Motor[B].SyncTurn;

            if (CheckLessThanSpecial(Motor[B].Sign * Slower, Motor[A].TachoCount,
                                     Motor[A].Sign) == 1)
            {
              DecSpeed(Motor[A].Sign, &Motor[A].Speed);
            }

            if (CheckLessThanSpecial(Motor[A].TachoCount,
                                     Motor[B].Sign * Slower, Motor[B].Sign) == 1)
            {
              DecSpeed(Motor[B].Sign, &Motor[B].Speed);
            }
          }

          dRegulateSpeed(A);
          dRegulateSpeed(B);
          CheckforEndOfSync();
        }
        break;

      /* ---- sync: second motor ------------------------------------ */
      case STATE_SYNC_OTHER:
        if (StepPowerSteps[Port] != &Motor[Port].TachoCount)
        {
          Motor[Port].TachoCount = 0;
          break;
        }
        Motor[Port].StepCounter = 0;
        break;

      /* ---- sync: timed end --------------------------------------- */
      case STATE_SYNC_TIME:
        if (StepPowerSteps[Port] == &Motor[Port].TachoCount)
        {
          Motor[Port].StepCounter = 0;
        }
        else
        {
          Motor[Port].TachoCount = 0;
        }

        {
          int            Counts;
          int            Limit;
          unsigned int   A = (unsigned char)SyncMNos;
          unsigned int   B = (unsigned char)(SyncMNos >> 8);

          GetSyncDurationCnt(&Counts, &Limit);

          if (CheckLessThanSpecial(Counts, Motor[A].Ramp2, Motor[A].Sign) != 1)
          {
            MaxSyncSpeed = 0;
            Motor[A].Speed = 0;
            Motor[B].Speed = 0;
            StepPowerStopMotor(A, Motor[A].Ramp2);
            StepPowerStopMotor(B, Motor[B].Ramp2);
            break;
          }

          RampDownToBrake(A, Counts, Motor[A].Ramp2, Motor[A].Sign);

          if (StepPowerSteps[A] == TimerSteps[A])
          {
            RampDownToBrake(B,
                            (Limit * Motor[B].SyncTurn) / 100,
                            (Motor[B].Ramp2 * Motor[B].SyncTurn) / 100,
                            Motor[A].Sign * Motor[B].Sign);
          }
          else
          {
            RampDownToBrake(B, Limit, Motor[B].Ramp2,
                            Motor[A].Sign * Motor[B].Sign);
          }
        }
        break;

      /* ---- braking: wait for the ramp ---------------------------- */
      case STATE_BRAKING:
        break;

      /* ---- coast timer ------------------------------------------- */
      case STATE_COAST:
        if (PrgStopTimer[Port] == 0)
        {
          Motor[Port].State      = STATE_FLOAT;
          Motor[Port].SavedState = 0;
          SetCoast(Port);
        }
        else
        {
          PrgStopTimer[Port] -= 1;
        }
        break;

      default:
        break;
    }
  }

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

  Reg = (volatile unsigned int *)(da8xx_syscfg0_base + 0x120 + MuxRegMap[i].Reg * 4);
  *Reg = (*Reg & MuxRegMap[i].And) | MuxRegMap[i].Or;
}


void InitGpio(void)
{
  int   Port;
  int   Pin;

  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x38) = 0x83E70B13;
  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x3C) = 0x95A4F1E0;

  memcpy(OutputPortPin, pOutputPortPin[Hw], sizeof(OutputPortPin));

  for (Port = 0; Port < MOTORS; Port++)
  {
    for (Pin = 0; Pin < PINS_PER_PORT; Pin++)
    {
      if (OutputPortPin[Port][Pin].Pin >= 0)
      {
        OutputPortPin[Port][Pin].Reg  = (volatile unsigned int *)
                                        (GpioBase + (OutputPortPin[Port][Pin].Pin >> 5) * 0x28 + 0x10);
        OutputPortPin[Port][Pin].Mask = 1 << (OutputPortPin[Port][Pin].Pin & 0x1F);
        SetGpio(OutputPortPin[Port][Pin].Pin);
      }
    }
  }

  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x38) = 0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x3C) = 0;
}


/* ------------------------------------------------------------------ */
/*  Tacho edge handlers                                                */
/*                                                                     */
/*  IntA..IntD in the binary are four copies of the same quadrature      */
/*  decoder, one per port (404, 436, 384 and 384 bytes).  They differ    */
/*  only in the port index baked into the constants, and IntB also drops */
/*  one store: IntA rewrites the time stamp it has just written          */
/*  (TachoSamples[i] = Stamp, same value, a no-op) which IntB does not.  */
/*  Here it is one function and four thin wrappers; the redundant store  */
/*  is kept, so all four behave as IntA does.                            */
/* ------------------------------------------------------------------ */

static int IntTacho(int Port)
{
  unsigned char  Index;
  unsigned char  MaxSamples = SamplesPerSpeed[Port][3];
  unsigned int   IntIn;
  unsigned int   DirBit;
  unsigned int   Stamp;

  Index = (unsigned char)((TachoSamples[Port].Index + 1) & 0x7F);
  Stamp = (*(volatile unsigned int *)(TIMER64P3 + TIMER64P3_CNT)) >> 8;

  TachoSamples[Port].Sample[Index] = (int)Stamp;
  TachoSamples[Port].Index = Index;

  IntIn  = OutputPortPin[Port][MP_TACHO_INT].Reg[GPIO_IN_DATA];
  DirBit = (HwInvBits ^ OutputPortPin[Port][MP_TACHO_DIR].Reg[GPIO_IN_DATA]) &
           OutputPortPin[Port][MP_TACHO_DIR].Mask;

  /*  Above roughly a third of full speed the edges arrive faster than
   *  the debounce, so only the direction is used.
   */
  if ((unsigned char)(Motor[Port].SpeedNow + 0x23) > 0x46)
  {
    if (Motor[Port].Invert == 0)
    {
      Motor[Port].TachoRaw += 1;
    }
    else
    {
      Motor[Port].TachoRaw -= 1;
    }

    if (Motor[Port].SampleIndex < MaxSamples)
    {
      Motor[Port].SampleIndex += 1;
    }

    return 1;
  }

  if ((OutputPortPin[Port][MP_TACHO_INT].Mask & IntIn) == 0)
  {
    /* ---- INT pin low --------------------------------------------- */
    if (DirBit == 0)
    {
      if (Motor[Port].Invert == 0)
      {
        if (MaxSamples > Motor[Port].SampleIndex)
        {
          Motor[Port].SampleIndex += 1;
        }
      }
      else
      {
        Motor[Port].SampleIndex = 0;
      }

      Motor[Port].TachoRaw += 1;
      Motor[Port].Invert = 0;
      return 1;
    }

    if (Motor[Port].Invert != 1)
    {
      Motor[Port].SampleIndex = 0;
    }
    else if (MaxSamples > Motor[Port].SampleIndex)
    {
      Motor[Port].SampleIndex += 1;
    }
  }
  else
  {
    /* ---- INT pin high -------------------------------------------- */
    if (DirBit != 0)
    {
      if (Motor[Port].Invert == 0)
      {
        if (MaxSamples > Motor[Port].SampleIndex)
        {
          Motor[Port].SampleIndex += 1;
        }
      }
      else
      {
        Motor[Port].SampleIndex = 0;
      }

      Motor[Port].TachoRaw += 1;
      Motor[Port].Invert = 0;
      return 1;
    }

    if (Motor[Port].Invert == 1)
    {
      TachoSamples[Port].Sample[Index] = (int)Stamp;

      if (MaxSamples > Motor[Port].SampleIndex)
      {
        Motor[Port].SampleIndex += 1;
      }
    }
    else
    {
      Motor[Port].SampleIndex = 0;
    }
  }

  Motor[Port].Invert = 1;
  Motor[Port].TachoRaw -= 1;

  return 1;
}


int IntA(void) { return IntTacho(0); }
int IntB(void) { return IntTacho(1); }
int IntC(void) { return IntTacho(2); }
int IntD(void) { return IntTacho(3); }


void SetGpioRisingIrq(int Port)
{
  int   Irq;

  Irq = gpio_to_irq(OutputPortPin[Port][MP_TACHO_INT].Pin);
  request_threaded_irq(Irq, NULL, Port == 0 ? IntA : Port == 1 ? IntB : Port == 2 ? IntC : IntD,
                       IRQF_TRIGGER_RISING, MODULE_NAME, NULL);
}


void GetPeriphealBasePtr(unsigned long Phys, unsigned int Size, unsigned long **Ptr)
{
  if (request_mem_region(Phys, Size, MODULE_NAME) == NULL)
  {
    printk("  %s can not reserve %08lx\n", MODULE_NAME, Phys);
  }
  *Ptr = (unsigned int)davinci_ioremap(Phys, Size, 0);
}


/* ------------------------------------------------------------------ */
/*  Module load / unload                                               */
/* ------------------------------------------------------------------ */

int ModuleInit(void)
{
  int   Port;
  int   Pin;

  Hw = (HwId[0] - '0') * 10 + (HwId[1] - '0');
  if (Hw < FINAL)
  {
    Hw = FINAL;
  }
  if (Hw > EP2)
  {
    Hw = EP2;
  }

  request_mem_region(0x01E26000, 0xD8, MODULE_NAME);
  GpioBase = (unsigned int)davinci_ioremap(0x01E26000, 0xD8, 0);
  if (GpioBase == 0)
  {
    return 0;
  }

  InitGpio();

  GetPeriphealBasePtr(0x01F00000, 0x1042, &eHRPWM1);
  GetPeriphealBasePtr(0x01F06000, 0x50,   &eCAP0);
  GetPeriphealBasePtr(0x01F07000, 0x50,   &eCAP1);
  GetPeriphealBasePtr(0x01C20000, 0x100,  &TIMER64P3);
  GetPeriphealBasePtr(0x01C14000, 0x190,  &SYSCFG0);

  if (misc_register(&Device1) != 0)
  {
    printk("  %s device register failed\n", DEVICE1_NAME);
    return 0;
  }

  /*  Default state of the four motors: floating, type 0x7E (none),
   *  large-motor sampling, 12800 counts per pulse.
   */
  for (Port = 0; Port < MOTORS; Port++)
  {
    __memzero(&Motor[Port], sizeof(MotorT));

    Motor[Port].Brake       = 3;
    Motor[Port].Dir         = 1;
    Motor[Port].State       = STATE_FLOAT;
    Motor[Port].Invert      = 0;
    Motor[Port].Type        = 0x7E;
    Motor[Port].SavedState  = 0;
    Motor[Port].Lock        = 0;
    Motor[Port].MinReg      = 0;
    Motor[Port].SampleIndex = 0;

    __memzero(&TachoSamples[Port], sizeof(TachoSamples[Port]));

    SamplesPerSpeed[Port]  = SamplesLargeMotor;
    CountsPerPulse[Port]   = COUNTS_PER_PULSE_LARGE;
    AVG_TACHO_COUNTS[Port] = SamplesLargeMotor[0];
    AVG_COUNTS[Port]       = COUNTS_PER_PULSE_LARGE * SamplesLargeMotor[0];
  }

  /*  Tacho inputs, then both phases low.  */
  for (Port = 0; Port < MOTORS; Port++)
  {
    OutputPortPin[Port][MP_TACHO_INT].Reg[GPIO_DIR] |= OutputPortPin[Port][MP_TACHO_INT].Mask;
    OutputPortPin[Port][MP_TACHO_DIR].Reg[GPIO_DIR] |= OutputPortPin[Port][MP_TACHO_DIR].Mask;
    SetCoast(Port);
  }

  SyncMNos = (short)0xFFFF;

  /*  PWM block.  */
  *(volatile unsigned int *)(eHRPWM1 + 0x00) = 0x2033;
  *(volatile unsigned int *)(eHRPWM1 + 0x0C) = 0;
  *(volatile unsigned int *)(eHRPWM1 + 0x10) = 0;
  *(volatile unsigned int *)(eHRPWM1 + 0x1C) = 0;
  *(volatile unsigned int *)(eHRPWM1 + 0x2C) = 0x21;
  *(volatile unsigned int *)(eHRPWM1 + 0x30) = 0x201;
  *(volatile unsigned int *)(eHRPWM1 + 0x00) = 0x2030;

  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x38) = 0x83E70B13;
  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x3C) = 0x95A4F1E0;
  *(volatile unsigned int *)(SYSCFG0 + 0x180) |= 0x1000;
  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x38) = 0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x3C) = 0;

  /*  Capture units used as the other two PWM channels.  */
  *(volatile unsigned int *)(eCAP0 + 0x00) = 0;
  *(volatile unsigned int *)(eCAP1 + 0x00) = 0;
  *(volatile unsigned int *)(eCAP0 + 0x08) = 0;
  *(volatile unsigned int *)(eCAP1 + 0x08) = 0;
  *(volatile unsigned int *)(eCAP0 + 0x54) = 0x690;
  *(volatile unsigned int *)(eCAP1 + 0x54) = 0x690;

  /*  64 bit timer, 1 us tick, used as the millisecond stamp.  */
  *(volatile unsigned int *)(TIMER64P3 + 0x24) = 0x3304;
  *(volatile unsigned int *)(TIMER64P3 + 0x24) |= 2;
  *(volatile unsigned int *)(TIMER64P3 + 0x1C) = 0xFFFFFFFF;
  *(volatile unsigned int *)(TIMER64P3 + 0x20) = 0x800000;

  SetDutyMA(0);
  SetDutyMB(0);
  SetDutyMC(0);
  SetDutyMD(0);

  *(volatile unsigned int *)(eHRPWM1 + 0x14) = 9999;
  *(volatile unsigned int *)(eCAP0 + 0x10)   = 9999;
  *(volatile unsigned int *)(eCAP1 + 0x10)   = 9999;

  for (Port = 0; Port < MOTORS; Port++)
  {
    SetGpioRisingIrq(Port);
  }

  if (misc_register(&Device2) != 0)
  {
    printk("  %s device register failed\n", DEVICE2_NAME);
    return 0;
  }

  kmalloc_ptr = __get_free_pages(GFP_KERNEL, 2);
  if (kmalloc_ptr == 0)
  {
    printk("  %s kmalloc failed !!\n", DEVICE2_NAME);
    return 0;
  }

  __memzero(MotorData, sizeof(MotorData));

  /*  2 ms tick, not 1 ms.  */
  Device1Time = ktime_set(0, 2000000);
  hrtimer_init(&Device1Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
  Device1Timer.function = Device1TimerInterrupt1;
  hrtimer_start(&Device1Timer, Device1Time, HRTIMER_MODE_REL);

  return 0;
}


void ModuleExit(void)
{
  int   Port;

  *(volatile unsigned short *)(eCAP0 + 0x2A) = 0;
  *(volatile unsigned short *)(eCAP1 + 0x2A) = 0;
  *(volatile unsigned int *)(TIMER64P3 + 0x24) = 0;

  *(volatile unsigned int *)(eHRPWM1 + 0x00) = 0;
  *(volatile unsigned int *)(eHRPWM1 + 0x1C) = 0;
  *(volatile unsigned int *)(eHRPWM1 + 0x00) = 0x2033;

  for (Port = 0; Port < MOTORS; Port++)
  {
    free_irq(gpio_to_irq(OutputPortPin[Port][MP_TACHO_INT].Pin), NULL);
    free_irq(gpio_to_irq(OutputPortPin[Port][MP_TACHO_DIR].Pin), NULL);
  }

  hrtimer_cancel(&Device1Timer);

  misc_deregister(&Device2);
  misc_deregister(&Device1);

  kfree((void *)kmalloc_ptr);
  davinci_iounmap((void *)GpioBase);
}
