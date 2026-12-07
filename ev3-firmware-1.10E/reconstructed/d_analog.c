/*
 *  d_analog.c  --  /dev/lms_analog, the four input and four output ports
 *
 *  Reconstructed from d_analog.ko of firmware 1.10E.
 *
 *  Three misc devices:
 *    /dev/lms_analog   read:  "01110 00110 ..." per port, then the ADC
 *                      values as "%04u" fields; mmap gives lms2012 the
 *                      shared analog page
 *    /dev/lms_dcm      ioctl: test mode, pin read/write, pin mode
 *    /dev/lms_motor    read:  the DCM state of each output port
 *                      write: 4 command bytes, one per output port
 *
 *  Input ports are polled by a timer that bit-bangs SPI0 through an
 *  external ADC/mux, so one physical ADC serves nine channels.  Two
 *  sequences of register values implement the two sampling modes
 *  (MuxSetup1/Reading1 for the NXT-compatible mode, MuxSetup2/Reading2
 *  for the EV3 mode).
 *
 *  Output ports emulate the NXT motor protocol in software: the two
 *  tacho inputs are sampled and the state machine in
 *  Device3TimerInterrupt1 follows the same DCM_* states as the original
 *  NXT firmware, see DcmStateText[].
 *
 *  The device state machine is reproduced state by state; the parts that
 *  are only register shuffling are condensed but keep the exact register
 *  and pin selection.
 *
 *  ==================================================================
 *  СТАТУС
 *  ------------------------------------------------------------------
 *  Переписано по дизассемблеру:
 *    Device3TimerInterrupt1   — оба цикла (4 входа + 4 выхода), все
 *                               состояния 0..0x13, точные смещения
 *    Device1TimerInterrupt1   — обе ветки, точные индексы MuxTables
 *    NxtColorCommIntr         — все 8 состояний протокола NXT Color
 *    Device1Read, Device2Read, Device2Ioctl, Device3Write, Device3Read
 *    InitGpio, SetGpio, Spi*, InputPortFloat, OutputPortFloat,
 *    Device1GetInputPins / GetOutputPins, NxtColorCommStart/Stop/Ready,
 *    ModuleInit, ModuleExit
 *
 *  Найдено при разборе:
 *    - таблицы в .rodata — ОДИН непрерывный блок 0x00..0x78; код
 *      индексирует через границы (Reading1[i+9], ClockLow2[i+0x0E]),
 *      поэтому они объявлены как MuxTables[] с макросами
 *    - структура выходного порта: состояние по +7, а не по +4
 *      (проверено по iVar14 = 0x14ff9 = base+7)
 *    - протокол NXT Color использует линии с индексами 2 (такт) и
 *      3 (данные); PIN_9V — историческое имя третьей линии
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


#define   MODULE_NAME         "analog_module"
#define   DEVICE1_NAME        "lms_analog"
#define   DEVICE2_NAME        "lms_dcm"
#define   DEVICE3_NAME        "lms_motor"

#define   INPUT_PORTS         4
#define   OUTPUT_PORTS        4
#define   PINS_PER_PORT       5
#define   ADC_CHANNELS        16
#define   ADC_BUFFER_ENTRIES  300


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

/*  Wire order inside one port, as used by the code.  */
enum      PortPins
{
  PIN_AN,                        /* analogue input                */
  PIN_DIGI0,                     /* digital 0 / tacho A           */
  PIN_DIGI1,                     /* digital 1 / tacho B           */
  PIN_9V,                        /* sensor supply switch          */
  PIN_GND                        /* ground switch                 */
};


/* ------------------------------------------------------------------ */
/*  Tables                                                             */
/* ------------------------------------------------------------------ */

INPIN     FINAL_InputPortPin[INPUT_PORTS][PINS_PER_PORT] =
{
  { { GPx_y(8, 10) , NULL, 0 }, { GPx_y(2, 2)  , NULL, 0 }, { GPx_y(0, 2)  , NULL, 0 },
    { GPx_y(0, 15) , NULL, 0 }, { GPx_y(8, 11) , NULL, 0 } },
  { { GPx_y(8, 12) , NULL, 0 }, { GPx_y(8, 15) , NULL, 0 }, { GPx_y(0, 14) , NULL, 0 },
    { GPx_y(0, 13) , NULL, 0 }, { GPx_y(8, 14) , NULL, 0 } },
  { { GPx_y(8, 9)  , NULL, 0 }, { GPx_y(7, 11) , NULL, 0 }, { GPx_y(0, 12) , NULL, 0 },
    { GPx_y(1, 14) , NULL, 0 }, { GPx_y(7, 9)  , NULL, 0 } },
  { { GPx_y(7, 8)  , NULL, 0 }, { GPx_y(1, 13) , NULL, 0 }, { GPx_y(1, 15) , NULL, 0 },
    { GPx_y(7, 10) , NULL, 0 }, { GPx_y(7, 9)  , NULL, 0 } }
};

INPIN     FINAL_OutputPortPin[OUTPUT_PORTS][PINS_PER_PORT] =
{
  { { GPx_y(0, 3)  , NULL, 0 }, { GPx_y(4, 12) , NULL, 0 }, { GPx_y(5, 4)  , NULL, 0 },
    { GPx_y(5, 11) , NULL, 0 }, { GPx_y(0, 4)  , NULL, 0 } },
  { { GPx_y(3, 15) , NULL, 0 }, { GPx_y(3, 6)  , NULL, 0 }, { GPx_y(5, 2)  , NULL, 0 },
    { GPx_y(2, 5)  , NULL, 0 }, { GPx_y(5, 8)  , NULL, 0 } },
  { { GPx_y(2, 9)  , NULL, 0 }, { GPx_y(5, 3)  , NULL, 0 }, { GPx_y(5, 10) , NULL, 0 },
    { GPx_y(5, 9)  , NULL, 0 }, { GPx_y(3, 2)  , NULL, 0 } },
  { { GPx_y(6, 8)  , NULL, 0 }, { GPx_y(3, 14) , NULL, 0 }, { GPx_y(6, 2)  , NULL, 0 },
    { GPx_y(6, 8)  , NULL, 0 }, { GPx_y(2, 8)  , NULL, 0 } }
};

INPIN     FINAL_AdcPowerPin[2] =
{
  { GPx_y(6, 14) , NULL, 0 },
  { GPx_y(0, 6)  , NULL, 0 }
};

INPIN     *pInputPortPin[]  = { [FINAL] = FINAL_InputPortPin,  [FINALB] = FINAL_InputPortPin,  [EP2] = FINAL_InputPortPin  };
INPIN     *pOutputPortPin[] = { [FINAL] = FINAL_OutputPortPin, [FINALB] = FINAL_OutputPortPin, [EP2] = FINAL_OutputPortPin };
INPIN     *pAdcPowerPin[]   = { [FINAL] = FINAL_AdcPowerPin,   [FINALB] = FINAL_AdcPowerPin,   [EP2] = FINAL_AdcPowerPin   };

/*  Working copies  */
INPIN     InputPortPin[INPUT_PORTS][PINS_PER_PORT];
INPIN     OutputPortPin[OUTPUT_PORTS][PINS_PER_PORT];
INPIN     AdcPowerPin[2];

MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  /* ... 129 entries, identical to d_power.ko ... */
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  ADC sampling sequences                                             */
/* ------------------------------------------------------------------ */

/*  The whole sequence table block is ONE contiguous array in .rodata
 *  (+0x00..+0x78).  The driver indexes across the boundaries of the
 *  individual tables -- for example Reading1[i + 9] runs into NextTime1 --
 *  so they must not be separate objects or the access would be undefined.
 */
unsigned char  MuxTables[0x79] =
{
  /* +0x00 MuxSetup1   */ 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x20, 0x20,
  /* +0x0A InputReadMap*/ 0x06, 0x08, 0x0A, 0x0C, 0x05, 0x07, 0x09, 0x0B,
                          0x01, 0x00, 0x0D, 0x0E, 0x02, 0x0F, 0x03, 0x04,
  /* +0x1A Reading1    */ 0x80, 0x20, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
  /* +0x24 NextTime1   */ 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x01,
  /* +0x2E MuxSetup2   */ 0x13, 0x00, 0x01, 0x02, 0x10, 0x03, 0x04, 0x05,
                          0x11, 0x06, 0x07, 0x20, 0x12, 0x20, 0x20,
  /* +0x3D Reading2    */ 0x80, 0x20, 0x13, 0x00, 0x01, 0x02, 0x10, 0x03,
                          0x04, 0x05, 0x11, 0x06, 0x07, 0x80, 0x12,
  /* +0x4C ClockHigh2  */ 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                          0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
  /* +0x5B ClockLow2   */ 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
                          0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
  /* +0x6A NextTime2   */ 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01,
                          0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x01,
};

#define   MuxSetup1     (MuxTables + 0x00)
#define   InputReadMap  (MuxTables + 0x0A)
#define   Reading1      (MuxTables + 0x1A)
#define   NextTime1     (MuxTables + 0x24)
#define   MuxSetup2     (MuxTables + 0x2E)
#define   Reading2      (MuxTables + 0x3D)
#define   ClockHigh2    (MuxTables + 0x4C)
#define   ClockLow2     (MuxTables + 0x5B)
#define   NextTime2     (MuxTables + 0x6A)

/*  Step delays.  In the binary these are ktime arrays read with an
 *  8 byte stride from a .bss pointer (Ghidra names them Time1 / Time2).
 *  Their contents are not stored in .rodata and are not filled anywhere
 *  in this module, so the values are unknown; they are declared here so
 *  the indexing in the timer is faithful.
 */
ktime_t        Time1[16];              /* contents unresolved */
ktime_t        Time2[16];              /* contents unresolved */

unsigned char  InputPoint1 = 0;        /* [sym] */
unsigned char  InputPoint2 = 0;        /* [sym] */


/* ------------------------------------------------------------------ */
/*  Output port state machine names  [sym: DcmStateText]               */
/* ------------------------------------------------------------------ */

enum      DcmStates
{
  DCM_INIT = 0,
  DCM_FOR_PIN5_LOW = 4,
  DCM_WAITING_FOR_PIN6_LOW = 5,
  DCM_NXT_COLOR_INIT = 10,
  DCM_COLOR_BUSY = 14,
  DCM_CONNECTED_WAITING_FOR_PIN2_HIGH = 15,
  DCM_FOR_PIN1_TO_FLOAT = 18,
  DCM_PIN5_LOW = 20,
  DCM_WAITING_FOR_PORT_OPEN = 24,
  DCM_STATES = 25
};

char      DcmStateText[DCM_STATES][40] =
{
  "DCM_INIT", "", "", "", "DCM_FOR_PIN5_LOW", "DCM_WAITING_FOR_PIN6_LOW", "", "", "",
  "DCM_TOUCH_CHECK", "DCM_NXT_COLOR_INIT", "", "", "", "DCM_COLOR_BUSY",
  "DCM_CONNECTED_WAITING_FOR_PIN2_HIGH", "", "", "DCM_FOR_PIN1_TO_FLOAT", "",
  "DCM_PIN5_LOW", "", "", "DCM_WAITING_FOR_PIN6_LOW", "DCM_CONNECTED_WAITING_FOR_PORT_OPEN"
};


/* ------------------------------------------------------------------ */
/*  Port state                                                         */
/* ------------------------------------------------------------------ */

/*  One input port, 8 bytes.  [sym: InputPort]  */
typedef struct
{
  unsigned short Value;          /* +0x00 last stable analogue value   */
  unsigned char  Changed;        /* +0x02 value changed                */
  unsigned char  Command;        /* +0x03 pin mode from user space     */
  unsigned char  State;          /* +0x04 DcmStates / input states     */
  unsigned char  Pad05;
  unsigned char  PinState;       /* +0x06 last seen pin pattern        */
  unsigned char  Timer;          /* +0x07 state debounce counter       */
} InputPortT;

/*  One output port, 12 bytes.  Offsets verified against the timer:
 *  the state is at +7 (iVar14 = 0x14ff9 = base+7), pin state at +9 and
 *  the debounce counter at +10.
 */
typedef struct
{
  unsigned short ValueA;         /* +0x00 first sample  (x 5000 / 4095) */
  unsigned short ValueB;         /* +0x02 second sample                 */
  unsigned char  Changed;        /* +0x04                               */
  unsigned char  Pad05;
  unsigned char  Pad06;
  unsigned char  State;          /* +0x07                               */
  unsigned char  Pad08;
  unsigned char  PinState;       /* +0x09                               */
  unsigned char  Timer;          /* +0x0A                               */
  unsigned char  Pad0B;
} OutputPortT;

InputPortT   InputPort[INPUT_PORTS];      /* [sym] */
OutputPortT  OutputPort[OUTPUT_PORTS];    /* [sym] */

unsigned short  InputPortDefault[4]  = { 0, 0, 0xFF00, 0 };
unsigned char   OutputPortDefault[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0, 0, 0 };


/* ------------------------------------------------------------------ */
/*  Module state                                                       */
/* ------------------------------------------------------------------ */

#define   GPIO_BASE_ADDR      0x01E26000
#define   GPIO_BASE_SIZE      0xD8
#define   SPI0_BASE_ADDR      0x01C41000
#define   SPI0_BASE_SIZE      0x68
#define   SYSCFG_KICK0R       0x38
#define   SYSCFG_KICK1R       0x3C
#define   SYSCFG_KICK0        0x83E70B13
#define   SYSCFG_KICK1        0x95A4F1E0

#define   SPI_REG(off)        (*(volatile unsigned int *)(Spi0 + (off)))
#define   SPI_BUF             0x38
#define   SPI_FLAG            0x40
#define   SPI_BUSY            0x20000000

/*  Shared page offsets used by lms2012  */
#define   SHM_ADC             0x0000          /* short[16]            */
#define   SHM_INPUT_ADC       0x12E0          /* short[4]             */
#define   SHM_TYPE            0x1424          /* byte[4]              */
#define   SHM_STATE           0x1428          /* byte[4]              */
#define   SHM_COLOR_BUFFER    0x12F8          /* 4 * 0x36             */
#define   SHM_INDEX           0x970           /* short[4] write index */

unsigned int   GpioBase = 0;           /* [sym] */
unsigned int   Spi0 = 0;               /* [sym] */
unsigned int   kmalloc_ptr = 0;        /* [sym] */
char          *pAnalog = 0;            /* [sym] */
char          *pInputs = 0;            /* [sym] */
char          *HwId = "03";            /* [sym] */
int            Hw = 0;                 /* [sym] */

unsigned int   SpiSave0, SpiSave1, SpiSave2, SpiSave3;
unsigned int   SpiSave4, SpiSave5, SpiSave6, SpiSave7;

unsigned char  Device3State = 0;       /* [sym] */
unsigned char  TestMode = 0;           /* [sym] */
unsigned char  NxtPointer = 0;
unsigned char  Color = 0;
/*  Per port colour-protocol state.  Exact layout from .bss:
 *      NxtColorState     0x0204  u8[4]
 *      NxtColorInitCnt   0x174c  u8[4]
 *      NxtColorBytePnt   0x1750  u8[4]
 *      NxtColorByteCnt   0x1754  u8[4]
 *      NxtColorBitCnt    0x1758  u8[4]
 *      NxtColorCmd       0x175c  u8[4]
 *      NxtcolorLatchedCmd 0x1788 u8[4]
 *      Nxtcolor          0x178c  u8[4]
 *      NxtColorActive    0x17a0  u8[4]
 *      NxtColorBuffer    0x17b2  u8[4*0x36]
 *      NxtColorInitTimer 0x188a  u16[4]
 *      NxtColorTx        0x1892  u8[4]
 *      NxtColorClkHigh   0x1896  u8[4]
 *      NxtColorByte      0x189a  u8[4]
 */
unsigned char  NxtColorState[4];
unsigned char  NxtColorInitCnt[4];
unsigned char  NxtColorBytePnt[4];
unsigned char  NxtColorByteCnt[4];
unsigned char  NxtColorBitCnt[4];
unsigned char  NxtColorCmd[4];
unsigned char  NxtcolorLatchedCmd[4];
unsigned char  Nxtcolor[4];
unsigned char  NxtColorActive[4];
unsigned char  NxtColorBuffer[4 * 0x36];
unsigned short NxtColorInitTimer[4];
unsigned char  NxtColorTx[4];
unsigned char  NxtColorClkHigh[4];
unsigned char  NxtColorByte[4];

unsigned char  NxtColorInitInUse = 0;

/*  Sink for samples the sequence asks to read but not store.  */
unsigned short Discard;

ktime_t        NextTime;
ktime_t        Device3Time;
ktime_t        NxtColorTime;

struct hrtimer Device1Timer;           /* [sym] input sampling */
struct hrtimer Device3Timer;           /* [sym] output state machine */
struct hrtimer NxtColorTimer;          /* [sym] NXT colour protocol */

char           AnalogDefault = 0;      /* [sym] placeholder target */

module_param(HwId, charp, 0);


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void      InitGpio(void);
void      SetGpio(int Pin);
void      SpiInit(void);
void      SpiExit(void);
void      SpiSaveReg(void);
void      SpiRestoreReg(void);
unsigned int SpiUpdate(unsigned short Data);

void      InputPortFloat(int Port);
void      OutputPortFloat(int Port);
unsigned int Device1GetInputPins(unsigned char Port);
unsigned int Device1GetOutputPins(unsigned char Port);

void      NxtColorCommStart(unsigned char Port, unsigned char Command);
void      NxtColorCommStop(unsigned char Port);
int       NxtColorCommReady(unsigned char Port);

int       ModuleInit(void);
void      ModuleExit(void);
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer);
enum hrtimer_restart Device3TimerInterrupt1(struct hrtimer *Timer);
enum hrtimer_restart NxtColorCommIntr(struct hrtimer *Timer);

int       Device1Ioctl(struct inode *inode, struct file *file,
                       unsigned int cmd, unsigned long arg);
int       Device1Mmap(struct file *file, struct vm_area_struct *vma);
ssize_t   Device1Read(struct file *file, char *buffer, size_t length, loff_t *offset);
ssize_t   Device1Write(struct file *file, const char *buffer, size_t length, loff_t *offset);

int       Device2Ioctl(struct inode *inode, struct file *file,
                       unsigned int cmd, unsigned long arg);
ssize_t   Device2Read(struct file *file, char *buffer, size_t length, loff_t *offset);
ssize_t   Device2Write(struct file *file, const char *buffer, size_t length, loff_t *offset);

ssize_t   Device3Read(struct file *file, char *buffer, size_t length, loff_t *offset);
ssize_t   Device3Write(struct file *file, const char *buffer, size_t length, loff_t *offset);


/* ------------------------------------------------------------------ */
/*  Devices                                                            */
/* ------------------------------------------------------------------ */

static struct file_operations Device1Entries =
{
  .owner  =  THIS_MODULE,
  .read   =  Device1Read,
  .write  =  Device1Write,
  .ioctl  =  Device1Ioctl,
  .mmap   =  Device1Mmap,
};

static struct file_operations Device2Entries =
{
  .owner  =  THIS_MODULE,
  .read   =  Device2Read,
  .write  =  Device2Write,
  .ioctl  =  Device2Ioctl,
};

static struct file_operations Device3Entries =
{
  .owner  =  THIS_MODULE,
  .read   =  Device3Read,
  .write  =  Device3Write,
};

static struct miscdevice Device1 = { .minor = MISC_DYNAMIC_MINOR, .name = DEVICE1_NAME, .fops = &Device1Entries };
static struct miscdevice Device2 = { .minor = MISC_DYNAMIC_MINOR, .name = DEVICE2_NAME, .fops = &Device2Entries };
static struct miscdevice Device3 = { .minor = MISC_DYNAMIC_MINOR, .name = DEVICE3_NAME, .fops = &Device3Entries };


/* ------------------------------------------------------------------ */
/*  SPI0 access                                                        */
/* ------------------------------------------------------------------ */

void SpiSaveReg(void)
{
  SpiSave0 = SPI_REG(0x00);
  SpiSave1 = SPI_REG(0x04);
  SpiSave2 = SPI_REG(0x14);
  SpiSave3 = SPI_REG(0x3C);
  SpiSave4 = SPI_REG(0x50);
  SpiSave5 = SPI_REG(0x48);
  SpiSave6 = SPI_REG(0x08);
  SpiSave7 = SPI_REG(0x4C);
}


void SpiRestoreReg(void)
{
  SPI_REG(0x00) = SpiSave0;
  SPI_REG(0x04) = SpiSave1;
  SPI_REG(0x14) = SpiSave2;
  SPI_REG(0x3C) = SpiSave3;
  SPI_REG(0x50) = SpiSave4;
  SPI_REG(0x48) = SpiSave5;
  SPI_REG(0x08) = SpiSave6;
  SPI_REG(0x4C) = SpiSave7;
}


/*  One 16 bit transfer, returns the low 12 bits of the reply.  */
short SpiUpdate(unsigned short Data)
{
  while (SPI_REG(SPI_FLAG) & SPI_BUSY)
  {
  }

  SPI_REG(SPI_BUF) = Data;

  while ((int)SPI_REG(SPI_FLAG) < 0)
  {
  }

  return SPI_REG(SPI_FLAG) & 0xFFFF;
}


void SpiInit(void)
{
  request_mem_region(SPI0_BASE_ADDR, SPI0_BASE_SIZE, MODULE_NAME);
  Spi0 = (unsigned int)davinci_ioremap(SPI0_BASE_ADDR, SPI0_BASE_SIZE, 0);

  SpiSaveReg();

  SPI_REG(0x04) = 3;
  SPI_REG(0x14) = 0x0E08;
  SPI_REG(0x3C) = 0;
  SPI_REG(0x50) = 0;             /* chip select / DMA config, see note */
  SPI_REG(0x48) = 0x0A0A0A0A;
  SPI_REG(0x08) = 0;
  SPI_REG(0x4C) = 8;
  SPI_REG(0x04) = 0x1000003;
}


void SpiExit(void)
{
  SpiRestoreReg();
  davinci_iounmap((void *)Spi0);
}


/* ------------------------------------------------------------------ */
/*  Port helpers                                                       */
/* ------------------------------------------------------------------ */

/*  Put all five wires of an input port into a safe state.  */
void InputPortFloat(int Port)
{
  InputPortPin[Port][PIN_AN].Reg[GPIO_CLR_DATA]    = InputPortPin[Port][PIN_AN].Mask;
  InputPortPin[Port][PIN_AN].Reg[GPIO_DIR]        &= ~InputPortPin[Port][PIN_AN].Mask;

  InputPortPin[Port][PIN_DIGI0].Reg[GPIO_DIR] |= InputPortPin[Port][PIN_DIGI0].Mask;
  InputPortPin[Port][PIN_DIGI1].Reg[GPIO_DIR] |= InputPortPin[Port][PIN_DIGI1].Mask;
  InputPortPin[Port][PIN_9V].Reg[GPIO_DIR]    |= InputPortPin[Port][PIN_9V].Mask;

  InputPortPin[Port][PIN_GND].Reg[GPIO_SET_DATA] = InputPortPin[Port][PIN_GND].Mask;
  InputPortPin[Port][PIN_GND].Reg[GPIO_DIR]     &= ~InputPortPin[Port][PIN_GND].Mask;
}


void OutputPortFloat(int Port)
{
  OutputPortPin[Port][PIN_AN].Reg[GPIO_CLR_DATA]    = OutputPortPin[Port][PIN_AN].Mask;
  OutputPortPin[Port][PIN_AN].Reg[GPIO_DIR]        &= ~OutputPortPin[Port][PIN_AN].Mask;

  OutputPortPin[Port][PIN_DIGI0].Reg[GPIO_CLR_DATA] = OutputPortPin[Port][PIN_DIGI0].Mask;
  OutputPortPin[Port][PIN_DIGI0].Reg[GPIO_DIR]     &= ~OutputPortPin[Port][PIN_DIGI0].Mask;

  OutputPortPin[Port][PIN_DIGI1].Reg[GPIO_CLR_DATA] = OutputPortPin[Port][PIN_DIGI1].Mask;
  OutputPortPin[Port][PIN_DIGI1].Reg[GPIO_DIR]     &= ~OutputPortPin[Port][PIN_DIGI1].Mask;

  OutputPortPin[Port][PIN_9V].Reg[GPIO_DIR] |= OutputPortPin[Port][PIN_9V].Mask;
}


/*  Bit map of the digital wires that currently read high.  */
short Device1GetInputPins(unsigned char Port)
{
  unsigned int   Result = 0;
  unsigned int   Bit = 1;
  int            i;

  for (i = 0; i < PINS_PER_PORT; i++)
  {
    if ((InputPortPin[Port][i].Mask &
         InputPortPin[Port][i].Reg[GPIO_IN_DATA]) != 0)
    {
      Result |= Bit;
    }
    Bit = (Bit & 0x7FFF) << 1;
  }

  return Result;
}


short Device1GetOutputPins(unsigned char Port)
{
  unsigned int   Result = 0;
  unsigned int   Bit = 1;
  int            i;

  for (i = 0; i < PINS_PER_PORT; i++)
  {
    if ((OutputPortPin[Port][i].Mask &
         OutputPortPin[Port][i].Reg[GPIO_IN_DATA]) != 0)
    {
      Result |= Bit;
    }
    Bit = (Bit & 0x7FFF) << 1;
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_analog                                                    */
/* ------------------------------------------------------------------ */

ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  return 0;
}


int Device1Mmap(struct file *file, struct vm_area_struct *vma)
{
  if (remap_pfn_range(vma, vma->vm_start, (unsigned long)pAnalog >> 12,
                      vma->vm_end - vma->vm_start, vma->vm_page_prot | 0x180) != 0)
  {
    return -11;
  }
  return 0;
}


/*  "01110 00110 01110 00110 01110 00110 01110 00110\r" then the ADC
 *  values as "%04u" and the ANSI cursor-home sequence.
 */
int Device1Read(struct file *file, char *buffer, size_t length,
                loff_t *offset)
{
  int            Done = 0;
  int            Port;
  unsigned int   Pins;
  int            i;

  for (Port = 0; Port < INPUT_PORTS; Port++)
  {
    Pins = Device1GetInputPins(Port);
    for (i = 0; i < 5; i++)
    {
      buffer[Done++] = (Pins & 1) ? '1' : '0';
      Pins = (Pins & 0x1FFFF) >> 1;
    }

    Pins = Device1GetOutputPins(Port);
    for (i = 0; i < 5; i++)
    {
      buffer[Done++] = (Pins & 1) ? '1' : '0';
      Pins = (Pins & 0x1FFFF) >> 1;
    }

    buffer[Done++] = ' ';
  }

  buffer[0x2C] = 0x0D;
  buffer[0x2D] = 0x1B;
  buffer[0x2E] = 0x5B;
  buffer[0x2F] = 0x42;

  Done = 0x2D;
  for (i = 0; i < ADC_CHANNELS; i++)
  {
    if (length <= 5)
    {
      break;
    }

    if (i == ADC_CHANNELS - 1)
    {
      Done += snprintf(buffer + Done, 7, "%04u\r",
                       *(unsigned short *)(pInputs + i * 2));
    }
    else
    {
      Done += snprintf(buffer + Done, 6, "%04u ",
                       *(unsigned short *)(pInputs + i * 2));
    }
    length -= 5;
  }

  buffer[Done]     = 0x1B;
  buffer[Done + 1] = 0x5B;
  buffer[Done + 2] = 0x41;

  return Done + 3;
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_dcm                                                       */
/* ------------------------------------------------------------------ */

ssize_t Device2Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  return 0;
}


/*  "01110 00110 ..." one line per port, same format as Device1Read.  */
ssize_t Device2Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  int            Done = 0;
  int            Port;
  unsigned int   Pins;
  int            i;

  if (length < 0x2E)
  {
    return 0;
  }

  for (Port = 0; Port < INPUT_PORTS; Port++)
  {
    Pins = Device1GetInputPins(Port);
    for (i = 0; i < 5; i++)
    {
      buffer[Done++] = (Pins & 1) ? '1' : '0';
      Pins = (Pins & 0x1FFFF) >> 1;
    }

    Pins = Device1GetOutputPins(Port);
    for (i = 0; i < 5; i++)
    {
      buffer[Done++] = (Pins & 1) ? '1' : '0';
      Pins = (Pins & 0x1FFFF) >> 1;
    }

    buffer[Done++] = ' ';
  }

  buffer[0x2C] = 0x0D;
  buffer[0x2D] = 0;
  return 0x2E;
}


/*  Test-mode ioctls.  The 11 byte structure is
 *      { port, count, 5 mode chars, 3 reserved }
 *  and for reads the same buffer comes back filled in.
 */
int Device2Ioctl(struct inode *inode, struct file *file,
                 unsigned int cmd, unsigned long arg)
{
  unsigned char  Data[11];
  unsigned char  Port;
  unsigned char  Count;
  int            i;

  if (access_ok(VERIFY_READ, (void *)arg, 11))
  {
    __copy_from_user(Data, (void *)arg, 11);
  }
  else
  {
    __memzero(Data, 11);
  }

  Port  = Data[0];
  Count = Data[1];

  switch (cmd)
  {
    /* ---- enter test mode ----------------------------------------- */
    case 0xC00B7401:
      TestMode     = 1;
      Device3State = 0;

      for (i = 0; i < INPUT_PORTS; i++)
      {
        InputPortFloat(i);
        pAnalog[SHM_TYPE  + i] = 0x7E;
        pAnalog[SHM_STATE + i] = 0x7E;
      }
      for (i = 0; i < OUTPUT_PORTS; i++)
      {
        OutputPortFloat(i);
        pAnalog[SHM_TYPE  + i] = 0x7E;
        pAnalog[SHM_STATE + i] = 0x7E;
      }
      break;

    /* ---- leave test mode ----------------------------------------- */
    case 0xC00B7402:
      OutputPort[0x2B / 12].State = 0;
      Device3State = 0;
      TestMode     = 0;
      InputPort[0].State  = 0;
      InputPort[1].State  = 0;
      InputPort[2].State  = 0;
      InputPort[3].State  = 0;
      OutputPort[0].Timer = 0;
      OutputPort[1].Timer = 0;
      OutputPort[2].Timer = 0;
      break;

    /* ---- read the pin states of one port ------------------------- */
    case 0xC00B7403:
      if (Count != 0)
      {
        Count--;

        if (Port < 4)
        {
          unsigned int  Pins = Device1GetInputPins(Port);

          for (i = 0; (i < 5) && (i < Count); i++)
          {
            Data[2 + i] = (Pins & 1) ? '1' : '0';
            Pins = (Pins & 0x1FFFF) >> 1;
          }
        }
        else if ((Port >= 0x10) && (Port <= 0x13))
        {
          unsigned int  Pins = Device1GetOutputPins(Port - 0x10);

          for (i = 0; (i < 5) && (i < Count); i++)
          {
            Data[2 + i] = (Pins & 1) ? '1' : '0';
            Pins = (Pins & 0x1FFFF) >> 1;
          }
        }
        else
        {
          i = 0;
        }

        for (; i < Count; i++)
        {
          Data[2 + i] = ' ';
        }
        Data[2 + i] = 0;
      }

      if (access_ok(VERIFY_WRITE, (void *)arg, 11))
      {
        __copy_to_user((void *)arg, Data, 11);
      }
      break;

    /* ---- drive the pins of one port ------------------------------ */
    case 0xC00B7404:
      if ((Count - 1) < 0xF)
      {
        INPIN  *Pins;
        int     Base;

        if (Port < 4)
        {
          Base = Port;
          Pins = InputPortPin[Port];
        }
        else if ((Port >= 0x10) && (Port <= 0x13))
        {
          Base = Port - 0x10;
          Pins = OutputPortPin[Base];
        }
        else
        {
          break;
        }

        for (i = 0; (i < 5) && (i < Count); i++)
        {
          char  c = Data[2 + i];

          if (c == '0')
          {
            Pins[i].Reg[GPIO_CLR_DATA] = Pins[i].Mask;
            Pins[i].Reg[GPIO_DIR] &= ~Pins[i].Mask;
          }
          else if (c == '1')
          {
            Pins[i].Reg[GPIO_SET_DATA] = Pins[i].Mask;
            Pins[i].Reg[GPIO_DIR] &= ~Pins[i].Mask;
          }
          else if (c == 'X' || c == 'x')
          {
            Pins[i].Reg[GPIO_DIR] |= Pins[i].Mask;
          }
        }
      }
      break;
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_motor                                                     */
/* ------------------------------------------------------------------ */

/*  Ten bytes: the four motor states plus the output driver state.  */
ssize_t Device3Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  if (length < 10)
  {
    return 0;
  }

  buffer[0] = pAnalog[0x1424];
  buffer[1] = pAnalog[0x1425];
  buffer[2] = pAnalog[0x1426];
  buffer[3] = pAnalog[0x1427];
  buffer[4] = pAnalog[0x142C];
  buffer[5] = pAnalog[0x142D];
  buffer[6] = pAnalog[0x142E];
  buffer[7] = pAnalog[0x142F];
  buffer[8] = 0x0D;
  buffer[9] = 0;

  return 10;
}


/*  Four command bytes, one per output port.
 *  '-' leaves the port alone, 'f' floats it, 0x30..0x37 drive the two
 *  tacho wires, 0x0D..0x11 select the NXT colour protocol.
 */
ssize_t Device3Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  unsigned char  Command[4];
  int            Port;
  unsigned char  c;

  if (length < 4)
  {
    return 0;
  }

  if (access_ok(VERIFY_READ, buffer, 4))
  {
    __copy_from_user(Command, buffer, 4);
  }
  else
  {
    __memzero(Command, 4);
  }

  for (Port = 0; Port < OUTPUT_PORTS; Port++)
  {
    c = Command[Port];

    if (c == '-')
    {
      continue;
    }

    if (c == 'f')
    {
      InputPortFloat(Port);
      continue;
    }

    if (InputPort[Port].Changed == 0)
    {
      continue;
    }

    if ((c & 0xF8) == 0x30)
    {
      /*  direct drive of the two tacho wires  */
      if ((c & 1) == 0)
      {
        InputPortPin[Port][PIN_DIGI0].Reg[GPIO_CLR_DATA] = InputPortPin[Port][PIN_DIGI0].Mask;
      }
      else
      {
        InputPortPin[Port][PIN_DIGI0].Reg[GPIO_SET_DATA] = InputPortPin[Port][PIN_DIGI0].Mask;
      }
      InputPortPin[Port][PIN_DIGI0].Reg[GPIO_DIR] &= ~InputPortPin[Port][PIN_DIGI0].Mask;

      if ((c & 2) == 0)
      {
        InputPortPin[Port][PIN_DIGI1].Reg[GPIO_CLR_DATA] = InputPortPin[Port][PIN_DIGI1].Mask;
      }
      else
      {
        InputPortPin[Port][PIN_DIGI1].Reg[GPIO_SET_DATA] = InputPortPin[Port][PIN_DIGI1].Mask;
      }
      InputPortPin[Port][PIN_DIGI1].Reg[GPIO_DIR] &= ~InputPortPin[Port][PIN_DIGI1].Mask;
    }
    else if ((c - 0x0D) < 5)
    {
      InputPort[Port].State   = 8;
      InputPort[Port].Command = c;
      InputPort[Port].Timer   = 0;
    }
  }

  return length;
}


/* ------------------------------------------------------------------ */
/*  NXT colour sensor protocol                                         */
/* ------------------------------------------------------------------ */

void NxtColorCommStart(unsigned char Port, unsigned char Command)
{
  int   First = (NxtColorInitInUse == 0);

  /*  NxtColorCmd/State/BitCnt/InitCnt/BytePnt/ByteCnt are per port  */
  NxtColorState[Port] = 1;

  if (First)
  {
    NxtColorTime = ktime_set(0, 200000);
    hrtimer_init(&NxtColorTimer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
    NxtColorTimer.function = NxtColorCommIntr;
    hrtimer_start(&NxtColorTimer, NxtColorTime, HRTIMER_MODE_REL);
  }

  NxtColorInitInUse |= 1 << Port;
}


void NxtColorCommStop(unsigned char Port)
{
  NxtColorInitInUse &= ~(1 << Port);

  if (NxtColorInitInUse == 0)
  {
    hrtimer_cancel(&NxtColorTimer);
  }

  NxtColorState[Port] = 0;
}


char NxtColorCommReady(unsigned char Port)
{
  if (NxtColorState[Port] > 1)
  {
    return 0;
  }

  return 1 - NxtColorState[Port];
}


/*  Bit-bangs the 9 bit command on the two digital wires, 200 us per step.
 *
 *  One state machine per port, states 1..8 (see NxtColorState):
 *      1  clock line high, wait
 *      2  wait for the sensor to pull it low (or give up after a while)
 *      3  count the low pulses (needs two before continuing)
 *      4  settle timer, 500 ticks
 *      5  load the command byte into the transmit buffer
 *      6  send 0x36 bytes
 *      7  receive 0x36 bytes
 *      8  done
 *
 *  Two wires are used: index 2 (clock, PIN_DIGI1) and index 3 (data,
 *  named PIN_9V for historical reasons -- it is the second digital line).
 */
#define   PIN_COLOR_CLK   PIN_DIGI1
#define   PIN_COLOR_DAT   PIN_9V

int NxtColorCommIntr(struct hrtimer *Timer)
{
  ktime_t        Now;
  int            Port;

  Now = Timer->base->get_time();
  hrtimer_forward(Timer, Now, NxtColorTime);

  for (Port = 0; Port < 4; Port++)
  {
    INPIN         *Pin = &InputPortPin[Port][0];
    unsigned char  Bits;

    if (NxtColorState[Port] == 0)
    {
      continue;
    }

    switch (NxtColorState[Port])
    {
      case 1:
        /*  clock line high and driven  */
        Pin[PIN_COLOR_CLK].Reg[GPIO_SET_DATA] = Pin[PIN_COLOR_CLK].Mask;
        Pin[PIN_COLOR_CLK].Reg[GPIO_DIR] &= ~Pin[PIN_COLOR_CLK].Mask;
        NxtColorState[Port]++;
        break;

      case 2:
        if ((Pin[PIN_COLOR_CLK].Mask &
             Pin[PIN_COLOR_CLK].Reg[GPIO_IN_DATA]) == 0)
        {
          Pin[PIN_COLOR_CLK].Reg[GPIO_CLR_DATA] = Pin[PIN_COLOR_CLK].Mask;
          Pin[PIN_COLOR_CLK].Reg[GPIO_DIR] &= ~Pin[PIN_COLOR_CLK].Mask;
          NxtColorState[Port]++;
        }
        else if (NxtColorInitCnt[Port] == 0)
        {
          Pin[PIN_COLOR_CLK].Reg[GPIO_CLR_DATA] = Pin[PIN_COLOR_CLK].Mask;
          Pin[PIN_COLOR_CLK].Reg[GPIO_DIR] &= ~Pin[PIN_COLOR_CLK].Mask;
          NxtColorState[Port]++;
        }
        else
        {
          NxtColorState[Port] = 4;
          NxtColorInitTimer[Port] = 0;
        }
        break;

      case 3:
        Pin[PIN_COLOR_CLK].Reg[GPIO_CLR_DATA] = Pin[PIN_COLOR_CLK].Mask;
        Pin[PIN_COLOR_CLK].Reg[GPIO_DIR] &= ~Pin[PIN_COLOR_CLK].Mask;

        NxtColorInitCnt[Port]++;

        if (NxtColorInitCnt[Port] < 2)
        {
          NxtColorState[Port] = 1;          /* not settled yet, restart */
        }
        else
        {
          NxtColorState[Port]++;
        }
        break;

      case 4:
        Pin[PIN_COLOR_CLK].Reg[GPIO_CLR_DATA] = Pin[PIN_COLOR_CLK].Mask;
        Pin[PIN_COLOR_CLK].Reg[GPIO_DIR] &= ~Pin[PIN_COLOR_CLK].Mask;

        if (++NxtColorInitTimer[Port] > 499)
        {
          NxtColorState[Port]++;
        }
        break;

      case 5:
        NxtColorBytePnt[Port] = 0;
        NxtColorState[Port]   = 6;
        NxtColorTx[Port]      = 1;
        NxtColorBuffer[Port * 0x36] = NxtColorCmd[Port];
        NxtColorByteCnt[Port] = 1;
        break;

      case 6:
        if ((NxtColorBitCnt[Port] == 0) && (NxtColorByteCnt[Port] == 0))
        {
          NxtColorByteCnt[Port] = 0x36;
          NxtColorTx[Port]      = 0;
          NxtColorState[Port]   = 7;
          NxtColorBytePnt[Port] = 0;
        }
        break;

      case 7:
        if ((NxtColorBitCnt[Port] == 0) && (NxtColorByteCnt[Port] == 0))
        {
          NxtColorState[Port] = 8;
        }
        break;

      default:
        NxtColorState[Port] = 0;
        break;
    }

    Bits = NxtColorBitCnt[Port];

    if (Bits == 0)
    {
      /*  Between bytes: fetch the next one from the buffer.  */
      if (NxtColorByteCnt[Port] != 0)
      {
        if (NxtColorTx[Port] != 0)
        {
          NxtColorByte[Port] =
              NxtColorBuffer[Port * 0x36 + NxtColorBytePnt[Port]];
          NxtColorBytePnt[Port]++;
        }

        NxtColorBitCnt[Port]  = 8;
        NxtColorByteCnt[Port]--;
      }
    }
    else if (NxtColorClkHigh[Port] == 0)
    {
      /*  First half of the bit period: put the bit on the data line.  */
      if (NxtColorTx[Port] == 0)
      {
        /*  receiving: release the line  */
        Pin[PIN_COLOR_DAT].Reg[GPIO_DIR] |= Pin[PIN_COLOR_DAT].Mask;
      }
      else
      {
        if ((NxtColorByte[Port] & 1) == 0)
        {
          Pin[PIN_COLOR_DAT].Reg[GPIO_CLR_DATA] = Pin[PIN_COLOR_DAT].Mask;
        }
        else
        {
          Pin[PIN_COLOR_DAT].Reg[GPIO_SET_DATA] = Pin[PIN_COLOR_DAT].Mask;
        }
        Pin[PIN_COLOR_DAT].Reg[GPIO_DIR] &= ~Pin[PIN_COLOR_DAT].Mask;
        NxtColorByte[Port] >>= 1;
      }

      /*  clock high  */
      Pin[PIN_COLOR_CLK].Reg[GPIO_SET_DATA] = Pin[PIN_COLOR_CLK].Mask;
      Pin[PIN_COLOR_CLK].Reg[GPIO_DIR] &= ~Pin[PIN_COLOR_CLK].Mask;
      NxtColorClkHigh[Port] = 1;
    }
    else
    {
      /*  Second half: sample the line and pull the clock low.  */
      NxtColorBitCnt[Port]--;

      if (NxtColorTx[Port] == 0)
      {
        unsigned char  Value = NxtColorByte[Port] >> 1;

        /*  MSB-first reception: the sampled bit becomes bit 7.  */
        if ((Pin[PIN_COLOR_DAT].Mask &
             Pin[PIN_COLOR_DAT].Reg[GPIO_IN_DATA]) != 0)
        {
          Value |= 0x80;
        }

        NxtColorByte[Port] = Value;

        if (Bits == 1)
        {
          NxtColorBuffer[Port * 0x36 + NxtColorBytePnt[Port]] = Value;
          NxtColorBytePnt[Port]++;
        }
      }

      /*  clock low  */
      Pin[PIN_COLOR_CLK].Reg[GPIO_CLR_DATA] = Pin[PIN_COLOR_CLK].Mask;
      Pin[PIN_COLOR_CLK].Reg[GPIO_DIR] &= ~Pin[PIN_COLOR_CLK].Mask;
      NxtColorClkHigh[Port] = 0;
    }
  }

  return HRTIMER_RESTART;
}


/* ------------------------------------------------------------------ */
/*  Input sampling timer                                               */
/* ------------------------------------------------------------------ */

/*  Walks the MuxTables sequence once per tick:  MuxSetup1/Reading1 in
 *  NXT mode, MuxSetup2/Reading2 in EV3 mode.  Each entry clocks one SPI0
 *  transfer and stores the 12 bit result.
 *
 *  Step indices deliberately run past the end of the individual tables
 *  (Reading1[Step + 9], ClockLow2[Step + 0x0E]); that is why MuxTables is
 *  one array.  The delay is picked from Time1/Time2 by the "next" byte.
 */
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer)
{
  ktime_t        Now;
  unsigned int   Step;
  unsigned int   Point;
  unsigned int   Other;
  unsigned short *Dst;
  unsigned char  Next;
  unsigned short Value;
  ktime_t       *Delay = Time1;
  int            Wrapped;
  int            Last;

  Now = Timer->base->get_time();
  hrtimer_forward(Timer, Now, NextTime);

  Step = NxtPointer;

  if ((Step == 0) && (++InputPoint2 > 3))
  {
    InputPoint2 = NxtPointer;
  }

  if (Color == 0)
  {
    Point = InputPoint1;

    do
    {
      Dst  = (unsigned short *)(pInputs + Point * 2);
      Next = Reading1[Step];

      if ((MuxSetup1[Step] & 0x20) == 0)
      {
        Value = InputReadMap[MuxSetup1[Step] & 0x0F];
      }
      else
      {
        Value = InputReadMap[Point];
      }

      if ((Next & 0x20) == 0)
      {
        if ((Next & 0xF0) == 0)
        {
          Dst = (unsigned short *)(pInputs + Next * 2);
        }
        else
        {
          Dst = &Discard;
        }
      }
      else
      {
        Point = (Point + 1) & 0xFF;
        if (Point > 0x0F)
        {
          Point = 8;
        }
      }

      Value = SpiUpdate(((Value & 0x0F) << 7) | 0x1840);

      Step = (Step + 1) & 0xFF;
      Next = Reading1[Step + 9];

      *Dst = Value & 0xFFF;
    }
    while (Next == 0);

    Wrapped = (Step > 8);
    Last    = (Step == 9);
    Delay   = (ktime_t *)((unsigned char *)Time1 + (Next - 1) * 8);
    InputPoint1 = (unsigned char)Point;
  }
  else
  {
    Other = InputPoint2;
    Point = InputPoint1;

    do
    {
      unsigned char *Mux;

      if ((MuxSetup2[Step] & 0x20) == 0)
      {
        if ((MuxSetup2[Step] & 0x10) == 0)
        {
          Mux = MuxSetup1 + (MuxSetup2[Step] & 0x0F);
        }
        else
        {
          Mux = MuxSetup1 + Other;
        }
      }
      else
      {
        Mux = MuxSetup1 + Point;
      }

      Next = Reading2[Step];

      if ((Next & 0x20) == 0)
      {
        if ((Next & 0x10) == 0)
        {
          if ((Next & 0xF0) == 0)
          {
            Dst = (unsigned short *)(pInputs + Next * 2);
          }
          else
          {
            Dst = &Discard;
          }
        }
        else
        {
          Dst = (unsigned short *)(pAnalog + Other * 0x24 + (Next & 3) + 0x997);
        }
      }
      else
      {
        Dst = (unsigned short *)(pInputs + Point * 2);
        Point = (Point + 1) & 0xFF;
        if (Point > 0x0F)
        {
          Point = 8;
        }
      }

      *Dst = SpiUpdate(((Mux[10] & 0x0F) << 7) | 0x1840) & 0xFFF;

      /*  Clock the NXT colour sensor while its command is latched.  */
      if (NxtcolorLatchedCmd[Other] == 0x0D)
      {
        if ((ClockHigh2[Step] != 0) && (Nxtcolor[Other] != 0))
        {
          if (ClockHigh2[Step] == 1)
          {
            InputPortPin[Other][PIN_DIGI1].Reg[GPIO_SET_DATA] =
                InputPortPin[Other][PIN_DIGI1].Mask;
            InputPortPin[Other][PIN_DIGI1].Reg[GPIO_DIR] &=
                ~InputPortPin[Other][PIN_DIGI1].Mask;
          }
          else
          {
            InputPortPin[Other][PIN_DIGI1].Reg[GPIO_DIR] |=
                InputPortPin[Other][PIN_DIGI1].Mask;
          }
        }

        if ((ClockLow2[Step] != 0) && (Nxtcolor[Other] != 0))
        {
          InputPortPin[Other][PIN_DIGI1].Reg[GPIO_CLR_DATA] =
              InputPortPin[Other][PIN_DIGI1].Mask;
          InputPortPin[Other][PIN_DIGI1].Reg[GPIO_DIR] &=
              ~InputPortPin[Other][PIN_DIGI1].Mask;
        }
      }

      Step = (Step + 1) & 0xFF;
    }
    while (ClockLow2[Step + 0x0E] == 0);

    Wrapped = (Step > 0x0D);
    Last    = (Step == 0x0E);
    Delay   = (ktime_t *)((unsigned char *)Time2 +
                          (ClockLow2[Step + 0x0E] - 1) * 8);
    InputPoint1 = (unsigned char)Point;
  }

  NextTime   = *Delay;
  NxtPointer = (unsigned char)Step;

  if (Wrapped && !Last)
  {
    NxtPointer = 0;
  }

  /*  End of a full sweep: publish the colour samples.  */
  if (NxtPointer == 0)
  {
    unsigned short *Index = (unsigned short *)(pAnalog + 0x970 * 2);
    int            Port;

    Color = 0;

    for (Port = 0; Port < 4; Port++)
    {
      unsigned char  Active = NxtColorActive[Port];

      if (Active == 0)
      {
        unsigned short Slot = Index[4];
        int            Base = Port * 300 + Slot;

        *(unsigned short *)(pAnalog + (Base + 0x10) * 2) =
            *(unsigned short *)(pAnalog + Port * 2);
        *(unsigned short *)(pAnalog + (Base + 0x4C0) * 2) =
            *(unsigned short *)(pAnalog + (Port + 4) * 2);

        Index[0] = Slot;
        Index[4] = (unsigned short)(Slot + 1);
        if (Index[4] > 299)
        {
          Index[4] = 0;
        }

        if (Index[8] == Index[4])
        {
          Index[8] = (unsigned short)(Index[8] + 1);
          if (Index[8] > 299)
          {
            Index[8] = 0;
          }
        }
      }
      else
      {
        Color = 1;
      }

      Nxtcolor[Port] = Active;
      pAnalog[0x1420 + Port] = 1;
    }

    NxtcolorLatchedCmd[InputPoint2] = NxtColorCmd[InputPoint2];
  }

  return HRTIMER_RESTART;
}


/* ------------------------------------------------------------------ */
/*  Output state machine                                               */
/* ------------------------------------------------------------------ */

/*  Follows the NXT DCM state machine.  Each port is advanced one step
 *  per tick; the state numbers match DcmStateText[].
 *
 *  Two loops: the four input ports first, then the four output ports.
 *  Shared page offsets used here (byte offsets into pAnalog):
 *      +0x0010 + port*2   output value
 *      +0x12E0 + port*2   input value mirror
 *      +0x1418 + port*2   output position
 *      +0x1424 + port     input type
 *      +0x1428 + port     input state
 *      +0x142C + port     output type
 *      +0x1430 + port     output state
 *      +0x12F8 + port*0x48  colour sample block
 */
#define   SHM8(off)    (*(unsigned char  *)(pAnalog + (off)))
#define   SHM16(off)   (*(unsigned short *)(pAnalog + (off)))

enum hrtimer_restart Device3TimerInterrupt1(struct hrtimer *Timer)
{
  ktime_t        Now;
  int            Port;

  Now = Timer->base->get_time();
  hrtimer_forward(Timer, Now, Device3Time);

  if (Device3State == 1)
  {
    Device3StateTimer = 0;
    Device3State = 2;
    return HRTIMER_RESTART;
  }

  if (Device3State == 0)
  {
    if (TestMode != 0)
    {
      return HRTIMER_RESTART;
    }
    Device3State = 1;
    return HRTIMER_RESTART;
  }

  if (Device3State == 2)
  {
    Device3StateTimer++;
    if (Device3StateTimer < 200)
    {
      return HRTIMER_RESTART;
    }
    Device3State = 3;
    return HRTIMER_RESTART;
  }

  /* ---- input ports ------------------------------------------------- */
  for (Port = 0; Port < 4; Port++)
  {
    INPIN         *Pin = &InputPortPin[Port][0];
    InputPortT    *In  = &InputPort[Port];
    unsigned char  Pins;

    switch (In->State)
    {
      case 0:
        NxtColorActive[Port] = 0;
        NxtColorCommStop(Port);
        InputPortFloat(Port);
        SHM8(0x1424 + Port) = 0x7E;
        SHM8(0x1428 + Port) = 0x7E;
        In->State = 1;
        In->PinState = 0;
        In->Timer = 0;
        break;

      case 1:
        In->Timer++;
        if (In->Timer < 2)
        {
          break;
        }
        In->State = 2;
        In->Timer = 0;
        break;

      case 2:
        /*  Classify what is plugged in from the pin levels and the
         *  analogue value.  Bit 1 = DIGI0 low, 0x40 = analogue in the
         *  NXT range, 4 = DIGI1 low, 8 = DIGI2 high.
         */
        if ((Pin[PIN_DIGI0].Mask & Pin[PIN_DIGI0].Reg[GPIO_IN_DATA]) == 0)
        {
          Pins = 2;
        }
        else
        {
          Pins = 0;
        }

        if (SHM16(0x0000 + Port * 2) < 0xF5B)
        {
          Pins = (Pins == 0) ? 0x40 : 0x42;
        }

        if ((Pin[PIN_DIGI1].Mask & Pin[PIN_DIGI1].Reg[GPIO_IN_DATA]) == 0)
        {
          Pins |= 4;
        }

        if ((Pin[PIN_9V].Mask & Pin[PIN_9V].Reg[GPIO_IN_DATA]) != 0)
        {
          Pins |= 8;
        }

        if (In->PinState != Pins)
        {
          In->PinState = Pins;
          In->Timer = 0;
        }
        else if (In->PinState != 0)
        {
          In->Timer++;
          if (In->Timer > 0x22)
          {
            In->State = 5;
          }
        }
        break;

      case 5:
        Pins = In->PinState;

        if (Pins & 2)
        {
          In->State = 6;
        }
        else if (Pins & 0x40)
        {
          In->State = 0x0D;
        }
        else if (Pins & 8)
        {
          In->State = 0x0F;
        }
        else if (Pins & 4)
        {
          In->State = 0x11;
        }
        else
        {
          In->State = 0;
        }

        SHM16((Port + 0x970) * 2) = 0;
        SHM16((Port + 0x974) * 2) = 0;
        SHM16((Port + 0x978) * 2) = 0;
        break;

      case 6:
        In->Changed = 1;
        InputPortFloat(Port);

        Pins = In->PinState;
        In->Timer = 0;
        In->State = 0x0C;

        if ((Pins & 0x0C) == 8)
        {
          /*  NXT touch sensor  */
          if (SHM16(0x0000 + Port * 2) > 0x50)
          {
            SHM8(0x1424 + Port) = 0x7B;
            SHM8(0x1428 + Port) = 0x78;
          }
          else
          {
            SHM8(0x1424 + Port) = 4;
            SHM8(0x1428 + Port) = 0x76;
            In->State = 8;
          }
        }
        else if (Pins & 4)
        {
          if (Pins & 8)
          {
            SHM8(0x1424 + Port) = 0x65;
          }
          else
          {
            SHM8(0x1424 + Port) = 2;
          }
          SHM8(0x1428 + Port) = 0x77;
        }
        else
        {
          unsigned short  Value = SHM16(0x0000 + Port * 2);

          if (Value < 0x51)
          {
            SHM8(0x1424 + Port) = 4;
            SHM8(0x1428 + Port) = 0x76;
            In->State = 8;
          }
          else if (Value > 0xF5B)
          {
            SHM8(0x1424 + Port) = 1;
            SHM8(0x1428 + Port) = 0x77;
          }
          else if ((unsigned short)(Value - 0x2B9) > 0x50)
          {
            SHM8(0x1424 + Port) = 3;
            SHM8(0x1428 + Port) = 0x77;
          }
          else
          {
            In->Timer = 0;
            In->Value = Value;
            In->State = 7;
          }
        }
        break;

      case 7:
        In->Timer++;
        if (In->Timer > 1)
        {
          unsigned short  Value = SHM16(0x0000 + Port * 2);

          In->State = 0x0C;

          if (((int)(In->Value - 10) < (int)Value) &&
              ((int)Value < (int)(In->Value + 10)))
          {
            SHM8(0x1424 + Port) = 1;
            SHM8(0x1428 + Port) = 0x77;
          }
          else
          {
            SHM8(0x1424 + Port) = 3;
            SHM8(0x1428 + Port) = 0x77;
          }
        }
        break;

      case 8:
        NxtColorCmd[Port] = 0;
        NxtColorCommStop(Port);
        In->State = 9;
        In->Timer = 0;
        break;

      case 9:
        if (NxtcolorCmd[Port] == NxtcolorLatchedCmd[Port])
        {
          NxtColorCommStart(Port, In->Command);
          In->State = 0x0B;
        }
        break;

      case 0x0B:
        if (NxtColorCommReady(Port) != 0)
        {
          int  i;

          NxtcolorCmd[Port] = In->Command;
          In->State = 0x0C;
          In->Timer = 0;

          for (i = 0; i < 0x36; i++)
          {
            SHM8(0x12F8 + Port * 0x48 + i) = NxtColorBuffer[Port * 0x36 + i];
          }

          NxtColorCommStop(Port);
          NxtColorActive[Port] = 1;
        }

        In->Timer++;
        if (In->Timer > 0x32)
        {
          In->State = 0x0C;
          In->Timer = 0;
          NxtColorCommStop(Port);
        }
        break;

      case 0x0C:
        if ((Pin[PIN_DIGI1].Mask & Pin[PIN_DIGI1].Reg[GPIO_IN_DATA]) == 0)
        {
          In->Timer = 0;
        }
        else
        {
          In->Timer++;
          if (In->Timer > 9)
          {
            In->State = 0;
            In->Changed = 0;
          }
        }
        break;

      case 0x0D:
      {
        short  Value = SHM16(0x0000 + Port * 2);

        if (Value < 0x9EB)
        {
          SHM8(0x1424 + Port) = 0x7D;
          SHM8(0x1428 + Port) = (Value < 0x51) ? 0x7A : 0x79;
        }
        else
        {
          SHM8(0x1424 + Port) = 0x7F;
          SHM8(0x1428 + Port) = 0x7F;
        }

        In->State = 0x0E;
        In->Changed = 1;
        In->Timer = 0;
        break;
      }

      case 0x0E:
        if (SHM16(0x0000 + Port * 2) < 0xF5C)
        {
          In->Timer = 0;
        }
        else
        {
          In->Timer++;
          if (In->Timer > 9)
          {
            In->State = 0;
            In->Changed = 0;
          }
        }
        break;

      case 0x0F:
        SHM8(0x1424 + Port) = 0x7B;
        SHM8(0x1428 + Port) = 0x78;
        In->State = 0x10;
        In->Changed = 1;
        In->Timer = 0;
        break;

      case 0x10:
        if ((Pin[PIN_9V].Mask & Pin[PIN_9V].Reg[GPIO_IN_DATA]) != 0)
        {
          In->Timer = 0;
        }
        else
        {
          In->Timer++;
          if (In->Timer > 9)
          {
            In->State = 0;
            In->Changed = 0;
          }
        }
        break;

      case 0x11:
        SHM8(0x1424 + Port) = 0x7F;
        SHM8(0x1428 + Port) = 0x7F;
        In->State = 0x12;
        In->Changed = 1;
        In->Timer = 0;
        break;

      case 0x12:
        if ((Pin[PIN_DIGI1].Mask & Pin[PIN_DIGI1].Reg[GPIO_IN_DATA]) == 0)
        {
          In->Timer = 0;
        }
        else
        {
          In->Timer++;
          if (In->Timer > 9)
          {
            In->State = 0;
            In->Changed = 0;
          }
        }
        break;

      default:
        In->State = 0;
        break;
    }
  }

  /* ---- output ports ------------------------------------------------ */
  for (Port = 0; Port < 4; Port++)
  {
    INPIN          *Pin = &OutputPortPin[Port][0];
    OutputPortT   *Out = (OutputPortT *)&OutputPort[Port];
    unsigned char   Pins;

    switch (Out->State)
    {
      case 0:
        OutputPortFloat(Port);
        SHM8(0x142C + Port) = 0x7E;
        SHM8(0x1430 + Port) = 0x7E;
        Out->PinState = 0;
        Out->State = 1;
        Out->Timer = 0;
        break;

      case 1:
        Out->Timer++;
        if (Out->Timer > 1)
        {
          Out->Timer = 0;
          Out->State = 2;
        }
        break;

      case 2:
        Pins = 0;

        if ((Pin[PIN_9V].Mask & Pin[PIN_9V].Reg[GPIO_IN_DATA]) != 0)
        {
          Pins = 0x10;
        }

        if ((unsigned short)(SHM16(0x0010 + Port * 2) - 0x7AD) > 0xA4)
        {
          Pins |= 0x40;
        }

        if (Out->PinState != Pins)
        {
          Out->PinState = Pins;
          Out->Timer = 0;
        }
        else if ((Out->PinState != 0) && (++Out->Timer > 0x22))
        {
          Out->ValueA = (unsigned short)((SHM16(0x0010 + Port * 2) * 5000) / 0xFFF);
          Out->Timer = 0;
          Out->State = 4;
          Pin[PIN_9V].Reg[GPIO_DIR] |= Pin[PIN_9V].Mask;
        }
        break;

      case 3:
        Out->Timer++;
        if (Out->Timer > 1)
        {
          Out->ValueB = (unsigned short)((SHM16(0x0010 + Port * 2) * 5000) / 0xFFF);
          Out->State = 5;

          Pin[PIN_DIGI1].Reg[GPIO_CLR_DATA] = Pin[PIN_DIGI1].Mask;
          Pin[PIN_DIGI1].Reg[GPIO_DIR] &= ~Pin[PIN_DIGI1].Mask;

          if ((unsigned short)(Out->ValueB - 0x4B0) < 400)
          {
            SHM8(0x142C + Port) = 9;
          }
          else if ((unsigned short)(Out->ValueB - 0x640) < 400)
          {
            SHM8(0x142C + Port) = 8;
          }
          else
          {
            SHM8(0x142C + Port) = 7;
          }

          SHM8(0x1430 + Port) = 0x7D;
          Out->Changed = 1;
          Out->State = 0x13;
        }
        break;

      case 4:
        Out->Timer++;
        if (Out->Timer > 1)
        {
          Out->ValueB = (unsigned short)((SHM16(0x0010 + Port * 2) * 5000) / 0xFFF);
          Out->State = 5;
          Pin[PIN_9V].Reg[GPIO_DIR] |= Pin[PIN_9V].Mask;
        }
        break;

      case 5:
      {
        unsigned int  A = Out->ValueA;
        unsigned int  B = Out->ValueB;

        Out->State = 0x13;

        if (((A + 0x31) - B) * 0x10000u < 0x620001u)
        {
          /*  The two samples are close to each other.  */
          if (((((A - 0x960) * 0x10000u < 0xC80001u) && ((Out->PinState & 0x10) != 0)) ||
               (A < 100)) ||
              (((A - 0x28A) * 0x10000u < 0xC80001u) ||
               ((A - 0xAF0) * 0x10000u < 0x3840001u)))
          {
            SHM8(0x142C + Port) = 0x7F;
            SHM8(0x1430 + Port) = 0x7F;
            Out->Changed = 1;
            break;
          }

          if (A < 0x960)
          {
            if ((unsigned short)(A - 0x47E) < 0x4B0)
            {
              SHM16((Port + 0xA0C) * 2) = Out->ValueA;
              SHM8(0x142C + Port) = 0x7D;
              SHM8(0x1430 + Port) = 0x7B;
            }
            else if ((unsigned short)(A - 0x352) < 300)
            {
              SHM8(0x142C + Port) = 0x7D;
              SHM8(0x1430 + Port) = 0x7C;
            }
            else if ((A - 0x1C2) * 0x10000u < 0xC70001u)
            {
              SHM8(0x142C + Port) = 9;
              SHM8(0x1430 + Port) = 0x7D;
            }
            else if ((A - 0xFA) * 0x10000u < 0xC70001u)
            {
              SHM8(0x142C + Port) = 8;
              SHM8(0x1430 + Port) = 0x7D;
            }
            else
            {
              SHM8(0x142C + Port) = 7;
              SHM8(0x1430 + Port) = 0x7D;
            }

            Out->Changed = 1;
          }
          else
          {
            Pin[PIN_DIGI1].Reg[GPIO_SET_DATA] = Pin[PIN_DIGI1].Mask;
            Pin[PIN_DIGI1].Reg[GPIO_DIR] &= ~Pin[PIN_DIGI1].Mask;
            Out->State = 3;
          }
        }
        else
        {
          if ((unsigned short)(B - 0x65) < 0x8FB)
          {
            SHM16((Port + 0xA0C) * 2) = Out->ValueB;
            SHM8(0x142C + Port) = 0x7D;
            SHM8(0x1430 + Port) = 0x7B;
          }
          else
          {
            SHM8(0x142C + Port) = 0x7F;
            SHM8(0x1430 + Port) = 0x7F;
          }

          Out->Changed = 1;
        }

        Out->Timer = 0;
        break;
      }

      case 0x13:
        if ((unsigned short)(SHM16(0x0010 + Port * 2) - 0x7AD) > 0xA4)
        {
          Out->Timer = 0;
        }

        if ((Pin[PIN_9V].Mask & Pin[PIN_9V].Reg[GPIO_IN_DATA]) != 0)
        {
          Out->Timer = 0;
        }

        Out->Timer++;
        if (Out->Timer > 9)
        {
          Out->State = 0;
          Out->Changed = 0;
        }
        break;

      default:
        Out->State = 0;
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

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;

  memcpy(InputPortPin, pInputPortPin[Hw], sizeof(InputPortPin));
  if (memcmp(InputPortPin, pInputPortPin[Hw], sizeof(InputPortPin)) != 0)
  {
    printk("%s InputPortPin tabel broken!\n", MODULE_NAME);
  }

  for (Port = 0; Port < INPUT_PORTS; Port++)
  {
    for (Pin = 0; Pin < PINS_PER_PORT; Pin++)
    {
      if (InputPortPin[Port][Pin].Pin >= 0)
      {
        InputPortPin[Port][Pin].Reg  = (volatile unsigned int *)
                                       (GpioBase + (InputPortPin[Port][Pin].Pin >> 5) * 0x28 + 0x10);
        InputPortPin[Port][Pin].Mask = 1 << (InputPortPin[Port][Pin].Pin & 0x1F);
        SetGpio(InputPortPin[Port][Pin].Pin);
      }
    }
  }

  memcpy(OutputPortPin, pOutputPortPin[Hw], sizeof(OutputPortPin));
  if (memcmp(OutputPortPin, pOutputPortPin[Hw], sizeof(OutputPortPin)) != 0)
  {
    printk("%s OutputPortPin tabel broken!\n", MODULE_NAME);
  }

  for (Port = 0; Port < OUTPUT_PORTS; Port++)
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

  memcpy(AdcPowerPin, pAdcPowerPin[Hw], sizeof(AdcPowerPin));
  for (Pin = 0; Pin < 2; Pin++)
  {
    if (AdcPowerPin[Pin].Pin >= 0)
    {
      AdcPowerPin[Pin].Reg  = (volatile unsigned int *)
                              (GpioBase + (AdcPowerPin[Pin].Pin >> 5) * 0x28 + 0x10);
      AdcPowerPin[Pin].Mask = 1 << (AdcPowerPin[Pin].Pin & 0x1F);
      SetGpio(AdcPowerPin[Pin].Pin);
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
  int   Port;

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
  SpiInit();

  if (misc_register(&Device1) != 0)
  {
    printk("  %s device register failed\n", DEVICE1_NAME);
    return 0;
  }
  if (misc_register(&Device2) != 0)
  {
    printk("  %s device register failed\n", DEVICE2_NAME);
  }
  if (misc_register(&Device3) != 0)
  {
    printk("  %s device register failed\n", DEVICE3_NAME);
  }

  kmalloc_ptr = __get_free_pages(GFP_KERNEL, 2);
  if (kmalloc_ptr == 0)
  {
    return 0;
  }

  pAnalog = (char *)((kmalloc_ptr + 0xFFF) & 0xFFFFF000);
  pInputs = pAnalog;

  for (Port = 0; Port < 2; Port++)
  {
    *(unsigned int *)(mem_map + ((((unsigned int)pAnalog >> 12) + Port) - 0xC0000) * 0x20) |= 0x400;
  }

  __memzero(pAnalog, 5172);

  for (Port = 0; Port < INPUT_PORTS; Port++)
  {
    memcpy(&InputPort[Port], &InputPortDefault, sizeof(InputPortT));
  }
  for (Port = 0; Port < OUTPUT_PORTS; Port++)
  {
    memcpy(&OutputPort[Port], &OutputPortDefault, sizeof(OutputPortT));
  }

  NextTime = ktime_set(0, 1000000);
  hrtimer_init(&Device1Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
  Device1Timer.function = Device1TimerInterrupt1;
  hrtimer_start(&Device1Timer, NextTime, HRTIMER_MODE_REL);

  Device3Time = ktime_set(0, 1000000);
  hrtimer_init(&Device3Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
  Device3Timer.function = Device3TimerInterrupt1;
  hrtimer_start(&Device3Timer, Device3Time, HRTIMER_MODE_REL);

  return 0;
}


void ModuleExit(void)
{
  int   Port;

  AdcPowerPin[1].Reg[GPIO_CLR_DATA] = AdcPowerPin[1].Mask;
  AdcPowerPin[1].Reg[GPIO_DIR] &= ~AdcPowerPin[1].Mask;

  OutputPortPin[3][PIN_9V].Reg[GPIO_SET_DATA] = OutputPortPin[3][PIN_9V].Mask;
  OutputPortPin[3][PIN_9V].Reg[GPIO_DIR] &= ~OutputPortPin[3][PIN_9V].Mask;

  hrtimer_cancel(&Device3Timer);

  for (Port = 0; Port < INPUT_PORTS; Port++)
  {
    InputPortFloat(Port);
  }

  misc_deregister(&Device3);
  misc_deregister(&Device2);

  hrtimer_cancel(&Device1Timer);
  SpiExit();

  pAnalog = &AnalogDefault;
  pInputs = &AnalogDefault;

  for (Port = 0; Port < 2; Port++)
  {
    *(unsigned int *)(mem_map + ((((unsigned int)pAnalog >> 12) + Port) - 0xC0000) * 0x20) &= 0xFFFFFBFF;
  }

  kfree((void *)kmalloc_ptr);
  misc_deregister(&Device1);
  davinci_iounmap((void *)GpioBase);
}
