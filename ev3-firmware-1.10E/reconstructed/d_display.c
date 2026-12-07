/*
 *  d_display.c  --  /dev/lms_display, the 178x128 monochrome LCD
 *
 *  Reconstructed from d_display.ko of firmware 1.10E.
 *
 *  The panel is driven over SPI1 by an ST7586-style controller:
 *    - 178 x 128 pixels
 *    - user space writes 128 * 23 = 2944 bytes of 1 bpp rows
 *    - the driver expands every pixel to two bits (0x00 / 0x03) and packs
 *      three pixels per byte, 60 bytes per row, 7680 bytes per frame
 *
 *  A 1 ms hrtimer runs a six step power-up sequence; until it finishes,
 *  writes to the device are dropped (DispInitStatus == 0).
 *
 *  Command tables, pin list and all magic numbers come from .rodata/.data.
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
MODULE_AUTHOR("Tommy Christian Pedersen");
MODULE_DESCRIPTION(MODULE_NAME);
MODULE_SUPPORTED_DEVICE(DEVICE1_NAME);

module_init(ModuleInit);
module_exit(ModuleExit);


extern char                  *da8xx_syscfg0_base;
extern void                  *davinci_ioremap(unsigned long phys, unsigned int size, int flags);
extern void                   davinci_iounmap(void *addr);


#define   MODULE_NAME         "display_module"
#define   DEVICE1_NAME        "lms_display"


/* ------------------------------------------------------------------ */
/*  Geometry                                                           */
/* ------------------------------------------------------------------ */

#define   DISPLAY_WIDTH       178
#define   DISPLAY_HEIGHT      128
#define   ROW_BYTES_IN        23          /* 178 bits rounded up to bytes */
#define   ROW_BYTES_OUT       60          /* 178 pixels, 3 per byte       */
#define   FRAME_BYTES_IN      (DISPLAY_HEIGHT * ROW_BYTES_IN)    /* 2944 */
#define   FRAME_BYTES_OUT     (DISPLAY_HEIGHT * ROW_BYTES_OUT)   /* 7680 */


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

enum      DisplayPins
{
  DISP_PIN0,                     /* first pin toggled in WriteCommand  */
  DISP_PIN1,                     /* second pin toggled in WriteCommand */
  DISP_RESET,                    /* pulsed low by the init state machine */
  DISP_PIN3,
  DISP_PIN4,
  DISPLAY_PINS
};


/* ------------------------------------------------------------------ */
/*  Display pins  [sym: DisplayPin]                                    */
/* ------------------------------------------------------------------ */

INPIN     DisplayPin[DISPLAY_PINS] =
{
  { GPx_y(9, 9)  , NULL, 0 },
  { GPx_y(2, 11) , NULL, 0 },
  { GPx_y(9, 11) , NULL, 0 },
  { GPx_y(2, 12) , NULL, 0 },
  { GPx_y(5, 0)  , NULL, 0 }
};

MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  /* ... 129 entries, identical to d_power.ko ... */
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  Controller command tables                                          */
/*                                                                     */
/*  Layout of every table:  { command, param count, params..., }       */
/* ------------------------------------------------------------------ */

unsigned char  SetColAdr[6]          = { 0x2A, 4, 0x00, 0x00, 0x00, 0x3B };
unsigned char  WriteDispData[2]      = { 0x2C, 0 };
unsigned char  DisableAutoRead[3]    = { 0xD7, 1, 0x9F };
unsigned char  EnableOtpRead[3]      = { 0xE0, 1, 0x00 };
unsigned char  OtpUpload[2]          = { 0xE3, 0 };
unsigned char  OtpControlOut[2]      = { 0xE1, 0 };
unsigned char  SleepOut[2]           = { 0x11, 0 };
unsigned char  DisplayOff[2]         = { 0x28, 0 };
unsigned char  VopOffset0[3]         = { 0xC7, 1, 0x00 };
unsigned char  SetVop[4]             = { 0xC0, 2, 0xF0, 0x00 };
unsigned char  SetBias[3]            = { 0xC3, 1, 0x02 };
unsigned char  SetBooster[3]         = { 0xC4, 1, 0x04 };
unsigned char  EnableAnalog[3]       = { 0xD0, 1, 0x1D };
unsigned char  SetNLine[3]           = { 0xB5, 1, 0x00 };
unsigned char  SetMonochromeMode[2]  = { 0x39, 0 };
unsigned char  EnableDDRRam[3]       = { 0x3A, 1, 0x02 };
unsigned char  SetScanDirection[3]   = { 0x36, 1, 0x00 };
unsigned char  SetDuty[3]            = { 0xB0, 1, 0x97 };
unsigned char  SetPartialDisp[3]     = { 0xB4, 1, 0xA0 };
unsigned char  SetPartialArea[6]     = { 0x30, 4, 0x00, 0x00, 0x00, 0x77 };
unsigned char  SetDisplayInvOff[2]   = { 0x20, 0 };
unsigned char  SetColAdrAll[6]       = { 0x2A, 4, 0x00, 0x00, 0x00, 0x7F };
unsigned char  SetRowAdrAll[6]       = { 0x2B, 4, 0x00, 0x00, 0x00, 0x9F };
unsigned char  SetRowAdr[6]          = { 0x2B, 4, 0x00, 0x00, 0x00, 0x7F };
unsigned char  DisplayOn[2]          = { 0x29, 0 };

/*  Row address with the row number patched in at run time  [sym]  */
unsigned char  SetRowAdrGen[6]       = { 0x2B, 4, 0x00, 0x00, 0x00, 0x00 };


/* ------------------------------------------------------------------ */
/*  Module state                                                       */
/* ------------------------------------------------------------------ */

#define   GPIO_BASE_ADDR      0x01E26000
#define   GPIO_BASE_SIZE      0xD8
#define   SPI1_BASE_ADDR      0x01F0E000
#define   SPI1_BASE_SIZE      0x68

#define   SYSCFG_KICK0R       0x38
#define   SYSCFG_KICK1R       0x3C
#define   SYSCFG_KICK0        0x83E70B13
#define   SYSCFG_KICK1        0x95A4F1E0
#define   SYSCFG_PINMUX       0x120

/*  SPI1 registers, word offsets  */
#define   SPI_REG(off)        (*(volatile unsigned int *)(Spi1 + (off)))
#define   SPI_BUF            0x38
#define   SPI_FLAG           0x40
#define   SPI_BUSY           0x20000000

unsigned int   GpioBase = 0;           /* [sym] */
unsigned int   Spi1 = 0;               /* [sym] */
char          *HwId = "03";            /* [sym] */
unsigned char  DispInitStatus = 0;     /* [sym] */
unsigned char  DispInitCnt = 0;        /* [sym] */
unsigned char  ResetTimer = 0;         /* [sym] */
unsigned short WaitTimer = 0;          /* [sym] */
int            Edma_Ch_No = -1;        /* [sym] */
unsigned int  *dmabufsrc1 = 0;         /* [sym] */
unsigned int   dmaphyssrc1 = 0;        /* [sym] */

unsigned char  pLcdMem[FRAME_BYTES_OUT];               /* [sym] */
struct hrtimer Device1Timer;                           /* [sym] */
ktime_t        Device1Time;                            /* [sym] */

module_param(HwId, charp, 0);


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void      InitGpio(void);
void      SetGpio(int Pin);

void      WriteCommand(unsigned char *Command);
void      WriteDisplayDataGen(int Buffer, unsigned char Row, int Rows);
void      ClearDispRam(void);
void      CreateDisplayMemGen(int Destination, int Source, int FirstRow, int Rows);

int       ModuleInit(void);
void      ModuleExit(void);
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer);

int       Device1Ioctl(struct inode *inode, struct file *file,
                       unsigned int cmd, unsigned long arg);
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
  .ioctl  =  Device1Ioctl,
};

static struct miscdevice Device1 =
{
  .minor  =  MISC_DYNAMIC_MINOR,
  .name   =  DEVICE1_NAME,
  .fops   =  &Device1Entries,
};


/* ------------------------------------------------------------------ */
/*  Low level helpers                                                  */
/* ------------------------------------------------------------------ */

static inline void PinLow(INPIN *Pin)
{
  Pin->Reg[GPIO_CLR_DATA] = Pin->Mask;
  Pin->Reg[GPIO_DIR] &= ~Pin->Mask;
}

static inline void PinHigh(INPIN *Pin)
{
  Pin->Reg[GPIO_SET_DATA] = Pin->Mask;
  Pin->Reg[GPIO_DIR] &= ~Pin->Mask;
}

static inline void SpiWaitTxEmpty(void)
{
  while (SPI_REG(SPI_FLAG) & SPI_BUSY)
  {
  }
}

static inline void SpiWaitDone(void)
{
  while ((int)SPI_REG(SPI_FLAG) < 0)
  {
  }
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_display                                                   */
/* ------------------------------------------------------------------ */

ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  return 0;
}


/*  A frame write: 2944 bytes of 1 bpp rows.  */
ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  unsigned char  Frame[FRAME_BYTES_IN];

  if (DispInitStatus != 0)
  {
    if (access_ok(VERIFY_READ, buffer, FRAME_BYTES_IN))
    {
      __copy_from_user(Frame, buffer, FRAME_BYTES_IN);
    }
    else
    {
      __memzero(Frame, FRAME_BYTES_IN);
    }

    CreateDisplayMemGen((int)pLcdMem, (int)Frame, 0, DISPLAY_HEIGHT);
    WriteDisplayDataGen((int)pLcdMem, 0, DISPLAY_HEIGHT);
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  Bitmap conversion                                                  */
/* ------------------------------------------------------------------ */

/*  Expand 1 bpp rows into the controller's 3-pixels-per-byte format.
 *  Every set bit becomes 0b11, every clear bit 0b00.
 */
void CreateDisplayMemGen(int Destination, int Source, int FirstRow, int Rows)
{
  unsigned short  OutIndex = 0;
  unsigned char   PixelPair = 0;
  unsigned short  Bit;
  unsigned short  Row;
  unsigned short  BitInByte;

  for (Row = FirstRow * ROW_BYTES_IN; Row < (Rows + FirstRow) * ROW_BYTES_IN; Row++)
  {
    for (BitInByte = 0; BitInByte < 8; BitInByte++)
    {
      if (PixelPair < 2)
      {
        /*  first two pixels of a byte  */
        unsigned char  Value = *(unsigned char *)(Destination + OutIndex) << 3;

        *(unsigned char *)(Destination + OutIndex) = Value;
        if (((*(unsigned char *)(Source + Row) >> BitInByte) & 1) != 0)
        {
          *(unsigned char *)(Destination + OutIndex) = Value | 7;
        }
        PixelPair++;
      }
      else
      {
        /*  third pixel: 60 bytes per row means the byte boundary moves  */
        unsigned char  Value = *(unsigned char *)(Destination + OutIndex) << 2;

        *(unsigned char *)(Destination + OutIndex) = Value;
        OutIndex++;
        PixelPair = 0;
        if (((*(unsigned char *)(Source + Row) >> BitInByte) & 1) != 0)
        {
          *(unsigned char *)(Destination + OutIndex - 1) = Value | 3;
        }
      }
    }
  }
}


/* ------------------------------------------------------------------ */
/*  SPI transfers                                                      */
/* ------------------------------------------------------------------ */

/*  Send one controller command:  [cmd][count][data...]  */
void WriteCommand(unsigned char *Command)
{
  unsigned char  Count;
  unsigned char  i;

  SpiWaitTxEmpty();

  PinLow(&DisplayPin[DISP_PIN0]);
  PinLow(&DisplayPin[DISP_PIN1]);

  SpiWaitDone();
  SPI_REG(SPI_BUF) = *Command;

  Count = Command[1];

  SpiWaitDone();
  PinHigh(&DisplayPin[DISP_PIN1]);
  PinHigh(&DisplayPin[DISP_PIN0]);

  for (i = 0; i < Count; i++)
  {
    SpiWaitTxEmpty();
    PinLow(&DisplayPin[DISP_PIN1]);
    SPI_REG(SPI_BUF) = Command[2];
    SpiWaitDone();
    PinHigh(&DisplayPin[DISP_PIN1]);
    Command++;
  }
}


/*  Blit Rows rows of packed pixels, starting at Row.  */
void WriteDisplayDataGen(int Buffer, unsigned char Row, int Rows)
{
  unsigned int   i;

  SetRowAdrGen[3] = Row;

  WriteCommand(SetColAdr);
  WriteCommand(SetRowAdrGen);
  WriteCommand(WriteDispData);

  PinLow(&DisplayPin[DISP_PIN1]);

  for (i = 0; i < (unsigned int)(Rows * ROW_BYTES_OUT); i++)
  {
    SpiWaitTxEmpty();
    SPI_REG(SPI_BUF) = *(unsigned char *)(Buffer + i);
  }

  SpiWaitTxEmpty();
  SpiWaitDone();
  PinHigh(&DisplayPin[DISP_PIN1]);
}


/*  Clear the controller's internal frame memory.  */
void ClearDispRam(void)
{
  int   i;

  WriteCommand(WriteDispData);

  PinLow(&DisplayPin[DISP_PIN1]);

  for (i = 0; i < 0x4000; i++)
  {
    SpiWaitTxEmpty();
    SPI_REG(SPI_BUF) = 0;
  }

  SpiWaitDone();
  PinHigh(&DisplayPin[DISP_PIN1]);
}


/* ------------------------------------------------------------------ */
/*  Init state machine, driven by a 1 ms hrtimer                       */
/* ------------------------------------------------------------------ */

enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer)
{
  ktime_t  Now;

  Now = Timer->base->get_time();
  hrtimer_forward(Timer, Now, Device1Time);

  switch (DispInitCnt)
  {
    case 0:
      /*  reset low  */
      PinLow(&DisplayPin[DISP_RESET]);
      DispInitCnt = 1;
      ResetTimer = 0x0B;
      return HRTIMER_RESTART;

    case 1:
      if (ResetTimer == 0)
      {
        DispInitCnt = 2;
        ResetTimer = 0x79;
        PinHigh(&DisplayPin[DISP_RESET]);
        return HRTIMER_RESTART;
      }
      ResetTimer--;
      break;

    case 2:
      if (ResetTimer == 0)
      {
        WriteCommand(DisableAutoRead);
        WriteCommand(EnableOtpRead);
        DispInitCnt = 3;
        WaitTimer = 0x0B;
      }
      else
      {
        ResetTimer--;
      }
      break;

    case 3:
      if (WaitTimer == 0)
      {
        WriteCommand(OtpUpload);
        WaitTimer = 0x15;
        DispInitCnt = 4;
        return HRTIMER_RESTART;
      }
      WaitTimer--;
      break;

    case 4:
      if (WaitTimer == 0)
      {
        WriteCommand(OtpControlOut);
        WriteCommand(SleepOut);
        WriteCommand(DisplayOff);
        WaitTimer = 0x33;
        DispInitCnt = 5;
        return HRTIMER_RESTART;
      }
      WaitTimer--;
      break;

    case 5:
      if (WaitTimer == 0)
      {
        WriteCommand(VopOffset0);
        WriteCommand(SetVop);
        WriteCommand(SetBias);
        WriteCommand(SetBooster);
        WriteCommand(EnableAnalog);
        WriteCommand(SetNLine);
        WriteCommand(SetMonochromeMode);
        WriteCommand(EnableDDRRam);
        WriteCommand(SetScanDirection);
        WriteCommand(SetDuty);
        WriteCommand(SetPartialDisp);
        WriteCommand(SetPartialArea);
        WriteCommand(SetDisplayInvOff);
        WriteCommand(SetColAdrAll);
        WriteCommand(SetRowAdrAll);
        ClearDispRam();
        WriteCommand(SetColAdr);
        WriteCommand(SetRowAdr);
        WriteCommand(DisplayOn);
        DispInitStatus = 1;
        DispInitCnt = 6;
        return HRTIMER_NORESTART;
      }
      WaitTimer--;
      break;

    default:
      return HRTIMER_NORESTART;
  }

  return HRTIMER_RESTART;
}


/* ------------------------------------------------------------------ */
/*  Optional DMA path                                                  */
/* ------------------------------------------------------------------ */

int StartEdma(void)
{
  unsigned int   Slot[5];
  unsigned int   Params;

  Edma_Ch_No = edma_alloc_channel(EDMA_CHANNEL_ANY, davinci_spi_dma_tx_callback, 0, 0);
  if (Edma_Ch_No < 0)
  {
    printk("Unable to request DMA channel for SPI TX\n");
    return -11;
  }

  printk("EDMA ch allocated    No %d \n", Edma_Ch_No);

  edma_set_src(Edma_Ch_No, (unsigned long)pLcdMem, 0, 0);
  edma_set_dest(Edma_Ch_No, Spi1 + SPI_BUF, 0, 0);
  edma_set_src_index(Edma_Ch_No, 1, 0);
  edma_set_transfer_params(Edma_Ch_No, 100, 0x1E00, 1, 0, 0);

  edma_read_slot(Edma_Ch_No, Slot);
  Slot[0] = ((Edma_Ch_No & 0xFFFF) << 12) | 0x100000;
  Params = 0xFFFF;
  edma_write_slot(Edma_Ch_No, Slot);

  SPI_REG(8) |= 0x10000;

  return edma_start(Edma_Ch_No);
}


void davinci_spi_dma_tx_callback(void)
{
  printk(" TX call back is reached ...... \n");

  edma_stop(Edma_Ch_No);
  edma_free_slot(Edma_Ch_No);
  edma_free_channel(Edma_Ch_No);

  SpiWaitTxEmpty();
  SpiWaitDone();
  PinHigh(&DisplayPin[DISP_PIN1]);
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

  for (i = 0; i < DISPLAY_PINS; i++)
  {
    DisplayPin[i].Reg  = (volatile unsigned int *)
                         (GpioBase + (DisplayPin[i].Pin >> 5) * 0x28 + 0x10);
    DisplayPin[i].Mask = 1 << (DisplayPin[i].Pin & 0x1F);
    SetGpio(DisplayPin[i].Pin);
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

  printk("HwId = %d\n", (HwId[0] - '0') * 10 + (HwId[1] - '0'));

  request_mem_region(GPIO_BASE_ADDR, GPIO_BASE_SIZE, MODULE_NAME);
  GpioBase = (unsigned int)davinci_ioremap(GPIO_BASE_ADDR, GPIO_BASE_SIZE, 0);

  if (GpioBase != 0)
  {
    InitGpio();

    Result = misc_register(&Device1);
    if (Result == 0)
    {
      Device1Time = ktime_set(0, 1000000);            /* 1 ms */
      hrtimer_init(&Device1Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
      Device1Timer.function = Device1TimerInterrupt1;

      request_mem_region(SPI1_BASE_ADDR, SPI1_BASE_SIZE, MODULE_NAME);
      Spi1 = (unsigned int)davinci_ioremap(SPI1_BASE_ADDR, SPI1_BASE_SIZE, 0);

      DispInitStatus = 1;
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
  hrtimer_cancel(&Device1Timer);
  misc_deregister(&Device1);
  davinci_iounmap((void *)GpioBase);
}
