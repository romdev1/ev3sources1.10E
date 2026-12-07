/*
 *  d_iic.c  --  /dev/lms_iic, the four sensor ports' I2C engine
 *
 *  Reconstructed from d_iic.ko of firmware 1.10E.
 *
 *  Every sensor port (1..4) has:
 *    - two GPIOs used as SCL/SDA plus one "power" GPIO, described by
 *      IicPortPin[][] per board revision
 *    - a 100 byte state block in IicPort[]
 *    - a 44 byte descriptor in IicStrings[]
 *    - 300 x 32 byte result buffer inside the shared mmap region
 *
 *  A 2 ms hrtimer advances each port's state machine.  Actual bit
 *  banging is done in an FIQ handler started by iic_fiq_start_transfer(),
 *  which lives in the kernel (arch/arm/mach-davinci), not here.
 *
 *  The ioctl numbers are _IOW/_IOR with magic 'i' (0x69):
 *    0xC00C6902  set the port type mask
 *    0xC02C6906  write a port descriptor
 *    0xC03C6903  read a port descriptor
 *    0xC04C6905  start a transfer / fetch the result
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
extern char                  *da8xx_syscfg1_base;
extern void                  *davinci_ioremap(unsigned long phys, unsigned int size, int flags);
extern void                   davinci_iounmap(void *addr);

/*  Provided by the kernel: arms the I2C bit-bang FIQ for one port.  */
extern void                   iic_fiq_start_transfer(unsigned int Port, int Start);


#define   MODULE_NAME         "iic_module"
#define   DEVICE1_NAME        "lms_iic"

#define   PORTS               4
#define   IIC_PORT_SIZE       100
#define   IIC_STRING_SIZE     44
#define   IIC_BUFFER_ENTRIES  300
#define   IIC_BUFFER_SIZE     32

#define   IOCTL_SET_PORT_TYPE  0xC00C6902
#define   IOCTL_WRITE_CONFIG   0xC02C6906
#define   IOCTL_READ_CONFIG    0xC03C6903
#define   IOCTL_TRANSFER       0xC04C6905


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

enum      IicPortPins
{
  IIC_SCL,
  IIC_SDA,
  IIC_POWER,
  IIC_PINS
};


/* ------------------------------------------------------------------ */
/*  Tables                                                             */
/* ------------------------------------------------------------------ */

INPIN     EP2_IicPortPin[PORTS][IIC_PINS] =
{
  { { GPx_y(8, 11) , NULL, 0 }, { GPx_y(1, 0)  , NULL, 0 }, { GPx_y(0, 15) , NULL, 0 } },
  { { GPx_y(8, 14) , NULL, 0 }, { GPx_y(8, 3)  , NULL, 0 }, { GPx_y(0, 13) , NULL, 0 } },
  { { GPx_y(7, 9)  , NULL, 0 }, { GPx_y(1, 12) , NULL, 0 }, { GPx_y(1, 14) , NULL, 0 } },
  { { GPx_y(7, 10) , NULL, 0 }, { GPx_y(1, 11) , NULL, 0 }, { GPx_y(1, 15) , NULL, 0 } }
};

INPIN     FINALB_IicPortPin[PORTS][IIC_PINS] =
{
  { { GPx_y(8, 11) , NULL, 0 }, { GPx_y(1, 0)  , NULL, 0 }, { GPx_y(0, 15) , NULL, 0 } },
  { { GPx_y(8, 14) , NULL, 0 }, { GPx_y(8, 3)  , NULL, 0 }, { GPx_y(0, 13) , NULL, 0 } },
  { { GPx_y(7, 9)  , NULL, 0 }, { GPx_y(1, 12) , NULL, 0 }, { GPx_y(1, 14) , NULL, 0 } },
  { { GPx_y(7, 10) , NULL, 0 }, { GPx_y(1, 11) , NULL, 0 }, { GPx_y(1, 15) , NULL, 0 } }
};

INPIN     FINAL_IicPortPin[PORTS][IIC_PINS] =
{
  { { GPx_y(8, 11) , NULL, 0 }, { GPx_y(0, 2)  , NULL, 0 }, { GPx_y(0, 15) , NULL, 0 } },
  { { GPx_y(8, 14) , NULL, 0 }, { GPx_y(0, 14) , NULL, 0 }, { GPx_y(0, 13) , NULL, 0 } },
  { { GPx_y(7, 9)  , NULL, 0 }, { GPx_y(0, 12) , NULL, 0 }, { GPx_y(1, 14) , NULL, 0 } },
  { { GPx_y(7, 10) , NULL, 0 }, { GPx_y(1, 13) , NULL, 0 }, { GPx_y(1, 15) , NULL, 0 } }
};

INPIN     *pIicPortPin[] =
{
  [FINAL]     =   FINAL_IicPortPin,
  [FINALB]    =   FINALB_IicPortPin,
  [EP2]       =   EP2_IicPortPin,
};

/*  Working copy, initialised from the table for the detected board.  */
INPIN     IicPortPin[PORTS][IIC_PINS];

MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  /* ... 129 entries, identical to d_power.ko ... */
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};


/* ------------------------------------------------------------------ */
/*  Port state                                                         */
/* ------------------------------------------------------------------ */

/*  Byte offsets inside one IicPort entry (100 bytes).  */
typedef struct
{
  int            Mode;              /* +0x00  0 idle, 1 done, 2 error,
                                               4 write, 8 read pending   */
  unsigned short Timeout;           /* +0x04  retry counter                */
  unsigned short Compare;           /* +0x06  value compared in SETUP_*    */
  unsigned char  Done;              /* +0x08                               */
  unsigned char  Busy;              /* +0x09                               */
  unsigned char  State;             /* +0x0a  IicStates                    */
  unsigned char  Pad0B;             /* +0x0b                               */
  unsigned char  Pad0C;             /* +0x0c                               */
  unsigned char  Address;           /* +0x0d  I2C slave address, 0xFF any  */
  unsigned char  Negative;          /* +0x0e  result is negative           */
  unsigned char  Length;            /* +0x0f                               */
  unsigned char  Command;           /* +0x10  register byte                */
  unsigned char  Repeat;            /* +0x11  repeats left                 */
  unsigned char  Pad12[0x0C];       /* +0x12                               */
  unsigned char  SignFlag;          /* +0x1e                               */
  unsigned char  Count;             /* +0x1f  bytes in this transfer       */
  unsigned char  Pad20;             /* +0x20                               */
  unsigned char  SendCount;         /* +0x21                               */
  unsigned char  Pad22;             /* +0x22                               */
  unsigned char  ReadBuf[0x20];     /* +0x23  32 bytes received            */
  unsigned char  SendBuf[0x20];     /* +0x43  32 bytes to send             */
} IicPortT;

/*  States, in the order of IicStateText[].  */
enum      IicStates
{
  IDLE,
  INIT,
  RESTART,
  ENABLE,
  IIC_NXT_TEMP_START,
  IIC_NXT_TEMP_WRITE,
  IIC_NXT_TEMP_READ,
  MANUFACTURER_START,
  MANUFACTURER_WRITE,
  MANUFACTURER_READ,
  TYPE_START,
  TYPE_WRITE,
  TYPE_READ,
  SETUP_WAIT,
  SETUP_START,
  SETUP_WRITE,
  SETUP_READ,
  WAITING,
  WRITING,
  READING,
  REPEAT,
  ERROR,
  EXIT,
  IIC_STATES
};

/*  Debug names, one 50 byte slot per state.  [sym: IicStateText]  */
char      IicStateText[IIC_STATES][50] =
{
  "IDLE",
  "INIT",
  "RESTART",
  "ENABLE",
  "IIC_NXT_TEMP_START",
  "IIC_NXT_TEMP_WRITE",
  "IIC_NXT_TEMP_READ",
  "MANUFACTURER_START",
  "MANUFACTURER_WRITE",
  "MANUFACTURER_READ",
  "TYPE_START",
  "TYPE_WRITE",
  "TYPE_READ",
  "SETUP_WAIT",
  "SETUP_START",
  "SETUP_WRITE",
  "SETUP_READ",
  "WAITING",
  "WRITING",
  "READING",
  "REPEAT",
  "ERROR",
  "EXIT"
};

/*  Power-on defaults for one port.  [sym: IicPortDefault]  */
IicPortT  IicPortDefault =
{
  .Mode = 4
};

/*  Per port descriptor, mirrored to user space.  [sym: IicStrings]  */
unsigned char  IicStrings[PORTS][IIC_STRING_SIZE];

/*  Per port state.  [sym: IicPort]  */
IicPortT  IicPort[PORTS];


/* ------------------------------------------------------------------ */
/*  Shared memory layout                                               */
/*                                                                     */
/*  The driver allocates 0xB000 bytes and mmaps them into lms2012.     */
/*  Fixed sub-regions inside that block:                               */
/* ------------------------------------------------------------------ */

#define   SHM_INDEX_A        0xA660   /* short[PORTS] write index        */
#define   SHM_INDEX_B        0xA668   /* short[PORTS] read index         */
#define   SHM_FLAGS          0xA670   /* byte[PORTS]: bit3 data ready    */
#define   SHM_KNOWN          0xA674   /* byte[PORTS]: type detected      */
#define   SHM_BUFFERS        0x1060   /* PORTS * 300 * 32 bytes          */
#define   SHM_BUFFER_STRIDE  0x2580   /* 300 * 32                        */

#define   PORT_FLAG_READY    0x08
#define   PORT_FLAG_ENABLED  0x10

#define   SHM_SHORT(off)     (*(unsigned short *)(pIic + (off)))
#define   SHM_BYTE(off)      (*(unsigned char  *)(pIic + (off)))


/* ------------------------------------------------------------------ */
/*  Module state                                                       */
/* ------------------------------------------------------------------ */

#define   GPIO_BASE_ADDR      0x01E26000
#define   GPIO_BASE_SIZE      0xD8
#define   SYSCFG_KICK0R       0x38
#define   SYSCFG_KICK1R       0x3C
#define   SYSCFG_KICK0        0x83E70B13
#define   SYSCFG_KICK1        0x95A4F1E0
#define   SYSCFG_PINMUX       0x120

unsigned int   GpioBase = 0;           /* [sym] */
char          *HwId = "03";            /* [sym] */
int            Hw = 0;                 /* [sym] */
unsigned int   kmalloc_ptr = 0;        /* [sym] */
char          *pIic = 0;               /* [sym] mapped block */

unsigned char  IicConfigured[PORTS];   /* [sym] */
unsigned char  IicPortType[PORTS];     /* [sym] */

struct hrtimer Device1Timer;           /* [sym] */
ktime_t        Device1Time;            /* [sym] */

module_param(HwId, charp, 0);


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void      InitGpio(void);
void      SetGpio(int Pin);
void      IicPortDisable(unsigned char Port);
void      IicPortSend(unsigned char Port);
int       IicPortReceive(unsigned char Port, char *Buffer);

int       ModuleInit(void);
void      ModuleExit(void);
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer);

int       Device1Ioctl(struct inode *inode, struct file *file,
                       unsigned int cmd, unsigned long arg);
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
  .ioctl  =  Device1Ioctl,
  .mmap   =  Device1Mmap,
};

static struct miscdevice Device1 =
{
  .minor  =  MISC_DYNAMIC_MINOR,
  .name   =  DEVICE1_NAME,
  .fops   =  &Device1Entries,
};


/* ------------------------------------------------------------------ */
/*  Port helpers                                                       */
/* ------------------------------------------------------------------ */

/*  Release one port: drop the flag, reset the pins and re-enable.  */
void IicPortDisable(unsigned char Port)
{
  IicConfigured[Port] = 0;

  if (Port != 4)
  {
    IicPortPin[Port][IIC_POWER].Reg[GPIO_OUT_DATA] = IicPortPin[Port][IIC_POWER].Mask;
  }

  IicPortPin[Port][IIC_SCL].Reg[GPIO_DIR] |= IicPortPin[Port][IIC_SCL].Mask;
  IicPortPin[Port][IIC_SDA].Reg[GPIO_DIR] |= IicPortPin[Port][IIC_SDA].Mask;
}


/*  Hand the prepared buffer to the FIQ bit-banger.  */
void IicPortSend(unsigned char Port)
{
  unsigned char  Count = IicPort[Port].SendCount;
  unsigned char  i;

  /*  The send buffer is copied into the FIQ's own control block.  */
  memcpy((void *)(pIic + Port * IIC_STRING_SIZE), IicPort[Port].SendBuf, Count);

  SHM_BYTE(Port + 0xA686) = Count - 1;   /* bytes to clock out             */
  SHM_BYTE(Port + 0xA685) = IicPort[Port].Count;
  SHM_BYTE(Port + 0xA68E) = Port;
  SHM_BYTE(Port + 0xA68B) = 1;           /* busy                           */
  SHM_BYTE(Port + 0xA68D) = 0;           /* error clear                    */
  SHM_BYTE(Port + 0xA687) = 1;

  iic_fiq_start_transfer(0x32, 1);
}


/*  Collect the FIQ result.  Returns 1 while the transfer is running.  */
int IicPortReceive(unsigned char Port, char *Buffer)
{
  unsigned char  i;

  if (SHM_BYTE(Port + 0xA68B) != 0)
  {
    return 1;
  }

  __memzero(Buffer, 0x20);

  for (i = 0; i < IicPort[Port].Count; i++)
  {
    Buffer[i] = SHM_BYTE(Port + 0xA665 + i);
  }

  return (SHM_BYTE(Port + 0xA68D) != 0) ? 2 : 0;
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_iic                                                       */
/* ------------------------------------------------------------------ */

ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  return length;
}


/*  Four numbers, the state of each port, space separated.  */
int Device1Read(struct file *file, char *buffer, size_t length,
                loff_t *offset)
{
  int    Port;
  int    Done = 0;
  char   Format[8];

  for (Port = 0; Port < PORTS; Port++)
  {
    if (length <= (unsigned int)(Done + 4))
    {
      break;
    }

    if (Port == 3)
    {
      strcpy(Format, "%2u\r");
      Done += snprintf(buffer + Done, 5, Format, (unsigned int)IicPort[3].State);
    }
    else
    {
      strcpy(Format, "%2u ");
      Done += snprintf(buffer + Done, 4, Format, (unsigned int)IicPort[Port].State);
    }

    length -= 4;
  }

  return Done;
}


int Device1Mmap(struct file *file, struct vm_area_struct *vma)
{
  int   Result;

  Result = remap_pfn_range(vma, vma->vm_start, (unsigned long)pIic >> 12,
                           vma->vm_end - vma->vm_start,
                           vma->vm_page_prot | 0x180);
  if (Result != 0)
  {
    return -11;
  }

  return 0;
}


int Device1Ioctl(struct inode *inode, struct file *file,
                 unsigned int cmd, unsigned long arg)
{
  unsigned char  *Data = (unsigned char *)arg;
  int             Port;
  int             Value;

  switch (cmd)
  {
    /* ---- set which ports are in use --------------------------------- */
    case IOCTL_SET_PORT_TYPE:
    {
      unsigned char *ShmFlag = (unsigned char *)(pIic + 0xA670);
      unsigned char *ShmBit  = (unsigned char *)(pIic + 0xA670);

      for (Port = 0; Port < PORTS; Port++)
      {
        if (Data[Port] == 'x')
        {
          if (IicConfigured[Port] == 0)
          {
            IicConfigured[Port] = 1;
            IicPortType[Port]   = Data[Port + 4];
            IicPort[Port].State = 1;                 /* INIT */
          }
          else if ((IicPort[Port].Done != 0) &&
                   (IicPort[Port].Length != Data[Port + 8]))
          {
            IicPort[Port].Length = Data[Port + 8];
            IicPort[Port].Busy   = 1;
            *ShmBit &= 0xF7;
            IicPort[Port].State  = 0x0E;             /* SETUP_START */
          }
        }
        else
        {
          *ShmFlag &= 0xF7;
          if (IicConfigured[Port] != 0)
          {
            IicConfigured[Port] = 0;
            IicPort[Port].State = 0x16;              /* EXIT */
          }
        }
        ShmFlag++;
        ShmBit++;
      }
      break;
    }

    /* ---- write a port descriptor ------------------------------------ */
    case IOCTL_WRITE_CONFIG:
    {
      unsigned char  Port0 = Data[0];

      memcpy(IicStrings[Port0], Data, IIC_STRING_SIZE);
      IicPort[Port0].State = 0x0E;                   /* SETUP_START */
      break;
    }

    /* ---- read a port descriptor ------------------------------------- */
    case IOCTL_READ_CONFIG:
    {
      unsigned char  Port0 = Data[0];

      memcpy(Data + 6,  IicStrings[Port0] + 6,  9);
      memcpy(Data + 15, IicStrings[Port0] + 15, 9);
      SHM_BYTE(Port0 + 0xA674) = 0;                  /* type unknown */
      break;
    }

    /* ---- transfer ---------------------------------------------------- */
    case IOCTL_TRANSFER:
    {
      Port = Data[4];

      if (IicPort[Port].Address == 0xFF)
      {
        IicPort[Port].Mode = 4;
      }

      Value = IicPort[Port].Mode;

      if (Value == 1 || Value == 8)
      {
        /*  busy or already done: nothing to do  */
        break;
      }

      if (Value == 4)
      {
        /*  arm a write  */
        IicPort[Port].Address   = Data[5];
        *(unsigned short *)&IicPort[Port].Compare = *(unsigned short *)(Data + 6);
        IicPort[Port].SendCount = Data[8];

        Value = (signed char)Data[0x29];
        IicPort[Port].Count = (Value < 0) ? -Value : Value;
        IicPort[Port].Negative = (Value < 0);

        if (IicPort[Port].SendCount > 0x20)
        {
          IicPort[Port].SendCount = 0x20;
        }
        if (IicPort[Port].Count > 0x20)
        {
          IicPort[Port].Count = 0x20;
        }

        memcpy(IicPort[Port].SendBuf, Data + 9, IicPort[Port].SendCount);
        __memzero(IicPort[Port].ReadBuf, 0x20);

        IicPort[Port].Mode = 8;
      }
      else
      {
        /*  fetch the result of the previous transfer  */
        if (Value == 0)
        {
          memcpy(Data + 0x2A, IicPort[Port].ReadBuf, IicPort[Port].Count);
          Data[0] = 0;
          Data[1] = 0;
          Data[2] = 0;
          Data[3] = 0;
        }
        else
        {
          Data[0] = 2;
          Data[1] = 0;
          Data[2] = 0;
          Data[3] = 0;
        }

        IicPort[Port].Mode = 4;
      }
      break;
    }
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  State machine                                                      */
/* ------------------------------------------------------------------ */

enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer)
{
  ktime_t        Now;
  unsigned int   Port;
  IicPortT      *P;
  unsigned char *S;
  char           Buffer[36];
  int            Result;
  int            i;

  Now = Timer->base->get_time();
  hrtimer_forward(Timer, Now, Device1Time);

  for (Port = 0; Port < PORTS; Port++)
  {
    P = &IicPort[Port];
    S = (unsigned char *)(pIic + Port);

    switch (P->State)
    {
      case IDLE:
        S[0xA670] = 0;
        break;

      case INIT:
        __memzero(IicStrings[Port] + 6,  9);
        __memzero(IicStrings[Port] + 15, 9);
        /* fall through */
      case RESTART:
        P->State = ENABLE;
        break;

      case ENABLE:
        SetGpio(IicPortPin[Port][IIC_SCL].Pin);
        SetGpio(IicPortPin[Port][IIC_SDA].Pin);
        SetGpio(IicPortPin[Port][IIC_POWER].Pin);

        /*  SCL and SDA open drain (input), power driven low  */
        IicPortPin[Port][IIC_SCL].Reg[GPIO_DIR]   |= IicPortPin[Port][IIC_SCL].Mask;
        IicPortPin[Port][IIC_SDA].Reg[GPIO_DIR]   |= IicPortPin[Port][IIC_SDA].Mask;
        IicPortPin[Port][IIC_POWER].Reg[GPIO_CLR_DATA] = IicPortPin[Port][IIC_POWER].Mask;
        IicPortPin[Port][IIC_POWER].Reg[GPIO_DIR] &= ~IicPortPin[Port][IIC_POWER].Mask;

        S[0xA693] = 1;                       /* enabled */
        IicConfigured[Port] |= 1 << Port;

        memcpy(&IicPort[Port], &IicPortDefault, IIC_PORT_SIZE);
        P->Timeout = 0;
        P->State   = IIC_NXT_TEMP_START;
        break;

      case IIC_NXT_TEMP_START:
        /*  probe the temperature sensor  */
        P->SendBuf[0] = 0x4C;
        P->SendBuf[1] = 0x60;
        P->SendCount  = 3;
        P->Timeout    = 0;
        P->Address    = 1;
        P->State      = IIC_NXT_TEMP_WRITE;
        P->SendBuf[2] = 1;
        P->SendBuf[3] = 0;
        P->Count      = 1;
        P->Compare    = 0;
        break;

      case IIC_NXT_TEMP_WRITE:
        IicPortSend(Port);
        P->Timeout = 0;
        P->State   = IIC_NXT_TEMP_READ;
        break;

      case IIC_NXT_TEMP_READ:
        Result = IicPortReceive(Port, Buffer);
        if (Result != 1)
        {
          if (Buffer[0] == 0x60)
          {
            /*  a temperature sensor answered  */
            memcpy(IicStrings[Port] + 6,  "Temp.", 8);
            IicStrings[Port][14] = 0;
            memcpy(IicStrings[Port] + 15, "Temp.", 8);
            IicStrings[Port][23] = 0;
            SHM_BYTE(Port + 0xA674) = 1;
            P->Timeout = 0;
            P->Done    = 1;
            P->State   = SETUP_WAIT;
          }
          else
          {
            P->Timeout = 0;
            P->State   = MANUFACTURER_START;
          }
        }

        if (++P->Timeout > 0x18)
        {
          P->Timeout = 0;
          P->State   = MANUFACTURER_START;
        }
        break;

      case MANUFACTURER_START:
        P->SendBuf[0] = P->Command;
        P->SendCount  = 2;
        P->Timeout    = 0;
        P->Address    = 1;
        P->State      = MANUFACTURER_WRITE;
        P->SendBuf[1] = 8;
        P->SendBuf[2] = 0;
        P->SendBuf[3] = 0;
        P->Count      = 8;
        P->Compare    = 0;
        break;

      case MANUFACTURER_WRITE:
        IicPortSend(Port);
        P->Timeout = 0;
        P->State   = MANUFACTURER_READ;
        break;

      case MANUFACTURER_READ:
        Result = IicPortReceive(Port, Buffer);
        if (Result != 1)
        {
          memcpy(IicStrings[Port] + 6, Buffer, 8);
          IicStrings[Port][14] = 0;

          if (Buffer[0] == 0x08)
          {
            if (P->Command < 0x50)
            {
              P->Timeout = 0;
              P->Command++;
              P->State   = MANUFACTURER_START;
            }
            else if (--P->Repeat == 0)
            {
              P->Done  = 1;
              P->State = SETUP_START;
            }
            else
            {
              P->Timeout = 0;
              P->Command = 1;
              P->State   = MANUFACTURER_START;
            }
          }
          else
          {
            if (Buffer[0] == 0)
            {
              memcpy(IicStrings[Port] + 6, "Temp.", 8);
              IicStrings[Port][14] = 0;
            }
            P->Done  = 1;
            P->State = TYPE_START;
          }
        }

        if (++P->Timeout > 0x18)
        {
          printk("IIC timeout\n");
          P->Command = 1;
          S[0xA670] &= 0xEF;
          S[0xA670] &= 0xF7;
          P->State = 0x11;                   /* WAITING */
        }
        break;

      case TYPE_START:
        P->SendBuf[0] = P->Command;
        P->SendBuf[1] = 0x10;
        P->SendCount  = 2;
        P->Count      = 8;
        P->Address    = 1;
        P->Timeout    = 0;
        P->State      = TYPE_WRITE;
        P->SendBuf[2] = 0;
        P->SendBuf[3] = 0;
        P->Compare    = 0;
        break;

      case TYPE_WRITE:
        IicPortSend(Port);
        P->Timeout = 0;
        P->State   = TYPE_READ;
        break;

      case TYPE_READ:
        Result = IicPortReceive(Port, Buffer);
        if (Result != 1)
        {
          memcpy(IicStrings[Port] + 15, Buffer, 8);
          IicStrings[Port][23] = 0;

          if (Buffer[0] == 0)
          {
            memcpy(IicStrings[Port] + 15, "Store", 8);
            IicStrings[Port][14] = 0;
          }

          SHM_BYTE(Port + 0xA674) = 1;
          P->Timeout = 0;
          P->Done    = 1;
          P->State   = SETUP_WAIT;
        }

        if (++P->Timeout > 0x18)
        {
          S[0xA670] &= 0xEF;
          S[0xA670] &= 0xF7;
          P->State = 0x11;
        }
        break;

      case SETUP_WAIT:
        if (++P->Timeout > 499)
        {
          memcpy(&IicPort[Port], &IicPortDefault, IIC_PORT_SIZE);
          P->Timeout = 0;
          P->State   = IIC_NXT_TEMP_START;
        }
        break;

      case SETUP_START:
        SHM_SHORT((Port + 0x5330) * 2) = 0;
        SHM_SHORT((Port + 0x5334) * 2) = 0;

        if (IicStrings[Port][0x18] == 0)
        {
          P->State = SETUP_READ;
        }
        else
        {
          unsigned int  Value = *(unsigned int *)(IicStrings[Port] + 0x1C);

          P->Compare    = 0;
          P->Address    = 1;
          P->SendBuf[0] = (unsigned char)(Value >> 24);
          P->SendBuf[1] = (unsigned char)(Value >> 16);
          P->SendBuf[2] = (unsigned char)(Value >> 8);
          P->SendBuf[3] = (unsigned char)Value;
          P->SendCount  = IicStrings[Port][0x18];
          P->State      = SETUP_WRITE;
          P->Count      = 0;
        }
        break;

      case SETUP_WRITE:
        IicPortSend(Port);
        P->Timeout = 0;
        P->State   = SETUP_READ;
        break;

      case SETUP_READ:
        Result = IicPortReceive(Port, Buffer);
        if (Result != 1)
        {
          P->State = WAITING;

          if (IicStrings[Port][0x20] != 0)
          {
            unsigned int  Value = *(unsigned int *)(IicStrings[Port] + 0x24);

            P->SendCount  = IicStrings[Port][0x20];
            P->SendBuf[1] = (unsigned char)(Value >> 16);
            P->SendBuf[2] = (unsigned char)(Value >> 8);
            P->SendBuf[0] = (unsigned char)(Value >> 24);
            P->SendBuf[3] = (unsigned char)Value;

            Value = (signed char)IicStrings[Port][0x28];
            P->SignFlag = ((signed char)IicStrings[Port][0x28] < 0);
            P->Count    = (P->SignFlag) ? -Value : Value;

            P->Address  = 0xFF;
            P->Compare  = *(unsigned short *)(IicStrings[Port] + 2);
            P->Timeout  = 0;
            P->State    = READING;
            S[0xA670]   = 0;
          }

          P->Done = 1;
        }

        if (++P->Timeout > 0x18)
        {
          P->Mode  = 4;
          S[0xA670] &= 0xEF;
          S[0xA670] &= 0xF7;
          P->State = 0x11;
        }
        break;

      case WAITING:
        if ((++P->Timeout > 4) && (P->Mode == 8) && (SHM_BYTE(0xA695) == 0))
        {
          P->Mode    = 1;
          P->Timeout = 0;
          P->State   = READING;
        }
        break;

      case WRITING:
        IicPortSend(Port);
        P->State = READING;
        P->Timeout++;
        break;

      case READING:
        Result = IicPortReceive(Port, Buffer);
        if (Result != 1)
        {
          if (P->Count < 2)
          {
            P->ReadBuf[0] = Buffer[0];
            P->ReadBuf[1] = 0;

            i = (Port * IIC_BUFFER_ENTRIES + SHM_SHORT((Port + 0x5334) * 2));
            *(char *)(pIic + i * IIC_BUFFER_SIZE + 0x83 * IIC_BUFFER_SIZE) = Buffer[0];
            *(char *)(pIic + i * IIC_BUFFER_SIZE + 0x1061) = 0;
          }
          else if (P->SignFlag == 0)
          {
            for (i = 0; i < P->Count; i++)
            {
              char  c = Buffer[(P->Count - i) - 1];

              P->ReadBuf[i] = c;
              *(char *)(pIic + (Port * IIC_BUFFER_ENTRIES +
                                SHM_SHORT((Port + 0x5334) * 2)) * IIC_BUFFER_SIZE
                        + i + 0x1060) = c;
            }
          }
          else
          {
            for (i = 0; i < P->Count; i++)
            {
              char  c = Buffer[i];

              P->ReadBuf[i] = c;
              *(char *)(pIic + (Port * IIC_BUFFER_ENTRIES +
                                SHM_SHORT((Port + 0x5334) * 2)) * IIC_BUFFER_SIZE
                        + i + 0x1060) = c;
            }
          }

          SHM_SHORT((Port + 0x5330) * 2) = SHM_SHORT((Port + 0x5334) * 2);
          SHM_SHORT((Port * IIC_BUFFER_ENTRIES +
                     SHM_SHORT((Port + 0x5330) * 2) + 0x380) * 2) = 0;

          if (++SHM_SHORT((Port + 0x5334) * 2) > 299)
          {
            SHM_SHORT((Port + 0x5334) * 2) = 0;
          }

          S[0xA670] |= PORT_FLAG_READY;
          P->Mode    = 0;
          P->State   = WAITING;
        }

        if (++P->Timeout > 0xF9)
        {
          P->Mode  = 2;
          P->State = WAITING;
        }

        if (P->State == WAITING)
        {
          if (P->Address == 0xFF)
          {
            P->State = REPEAT;
          }
          else if (--P->Address != 0)
          {
            P->State = REPEAT;
          }
        }
        break;

      case REPEAT:
        if ((S[0xA670] & PORT_FLAG_ENABLED) == 0)
        {
          if (++P->Timeout >= (P->Compare >> 1))
          {
            P->Timeout = 0;
            P->State   = WRITING;
          }
        }
        else
        {
          S[0xA670] = PORT_FLAG_ENABLED;
          P->State  = WAITING;
        }
        break;

      case EXIT:
        IicPortDisable(Port);
        memcpy(&IicPort[Port], &IicPortDefault, IIC_PORT_SIZE);
        S[0xA670] = 0;
        P->State  = IDLE;
        break;

      default:
        break;
    }

    /*  advance the shared read pointer  */
    {
      int  Slot = (Port * IIC_BUFFER_ENTRIES +
                   SHM_SHORT((Port + 0x5330) * 2) + 0x380) * 2;

      *(short *)(pIic + Slot) += 2;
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

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;

  for (i = 0; ; i++)
  {
    if (MuxRegMap[i].Pin == 0xFFFFFFFF)
    {
      printk("*   GP%d_%-2d  ********* ERROR not found *********\n",
             Pin >> 4, Pin & 0x0F);
      break;
    }
    if (MuxRegMap[i].Pin == Pin)
    {
      Reg = (volatile unsigned int *)
            (da8xx_syscfg0_base + SYSCFG_PINMUX + MuxRegMap[i].Reg * 4);

      *Reg = (*Reg & MuxRegMap[i].And) | MuxRegMap[i].Or;
      break;
    }
  }

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = 0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = 0;
}


unsigned int InitGpio(void)
{
  int             Port;
  int             Pin;
  unsigned int    Old;

  memcpy(IicPortPin, pIicPortPin[Hw], sizeof(IicPortPin));
  if (memcmp(IicPortPin, pIicPortPin[Hw], sizeof(IicPortPin)) != 0)
  {
    printk("%s IicPortPin tabel broken!\n", MODULE_NAME);
  }

  for (Port = 0; Port < PORTS; Port++)
  {
    for (Pin = 0; Pin < IIC_PINS; Pin++)
    {
      if (IicPortPin[Port][Pin].Pin >= 0)
      {
        IicPortPin[Port][Pin].Mask = 1 << (IicPortPin[Port][Pin].Pin & 0x1F);
        IicPortPin[Port][Pin].Reg  = (volatile unsigned int *)
                                     (GpioBase + (IicPortPin[Port][Pin].Pin >> 5) * 0x28 + 0x10);
        SetGpio(IicPortPin[Port][Pin].Pin);
      }
    }
  }

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = SYSCFG_KICK0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = SYSCFG_KICK1;

  Old = *(volatile unsigned int *)(da8xx_syscfg1_base + 0x0C);
  *(volatile unsigned int *)(da8xx_syscfg1_base + 0x0C) = 0;

  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK0R) = 0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + SYSCFG_KICK1R) = 0;

  return Old;
}


/* ------------------------------------------------------------------ */
/*  Module load / unload                                               */
/* ------------------------------------------------------------------ */

int ModuleInit(void)
{
  int   Result;
  int   Port;
  unsigned int  Page;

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

  Result = misc_register(&Device1);
  if (Result != 0)
  {
    printk("  %s device register failed\n", DEVICE1_NAME);
    return 0;
  }

  kmalloc_ptr = __get_free_pages(GFP_KERNEL, 4);
  if (kmalloc_ptr == 0)
  {
    printk("  %s kmalloc failed !!\n", DEVICE1_NAME);
    return 0;
  }

  pIic = (char *)((kmalloc_ptr + 0xFFF) & 0xFFFFF000);

  for (Page = (unsigned int)pIic; Page != (unsigned int)pIic + 0xB000; Page += 0x1000)
  {
    *(unsigned int *)(mem_map + ((Page >> 12) - 0xC0000) * 0x20) |= 0x400;
  }

  __memzero(pIic, 0xA6FC);

  for (Port = 0; Port < PORTS; Port++)
  {
    memcpy(&IicPort[Port], &IicPortDefault, IIC_PORT_SIZE);
    IicConfigured[Port] = 0;
    IicStrings[Port][0]  = 0;
    IicStrings[Port][9]  = 0;
  }

  Device1Time = ktime_set(0, 2000000);                /* 2 ms */
  hrtimer_init(&Device1Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
  Device1Timer.function = Device1TimerInterrupt1;
  hrtimer_start(&Device1Timer, Device1Time, HRTIMER_MODE_REL);

  return 0;
}


void ModuleExit(void)
{
  unsigned int  Page;
  unsigned int  Old = (unsigned int)pIic;

  hrtimer_cancel(&Device1Timer);

  pIic = (char *)&IicDefault;

  for (Page = 0; Page != 0xB000; Page += 0x1000)
  {
    *(unsigned int *)(mem_map + ((((Old + Page) >> 12) - 0xC0000)) * 0x20) &= 0xFFFFFBFF;
  }

  kfree((void *)kmalloc_ptr);
  misc_deregister(&Device1);
  davinci_iounmap((void *)GpioBase);
}
