/*
 *  libc_output.c  --  motor output library (c_output)
 *
 *  Reconstructed from libc_output.so of firmware 1.10E.
 *
 *  ==================================================================
 *  СТАТУС: все функции переписаны по дизассемблеру.
 *
 *  Раскладка пакетов проверена по libc_output_disasm.txt и совпадает
 *  с той, что разбирает d_pwm.ko (см. reconstructed/d_pwm.c):
 *
 *    3 байта  (0xA3/0xA4/0xA5/0xA7):  cmd, nos, value
 *    5 байт   (0xA1):                 cmd, type0..type3
 *    2 байта  (0xA6/0xB2):            cmd, nos
 *    20 байт  (0xAC..0xAF):
 *        +0 cmd, +1 nos, +2 value, +3 pad,
 *        +4 step1:s32, +8 step2:s32, +12 step3:s32, +16 brake:u8
 *    16 байт  (0xB0/0xB1):
 *        +0 cmd, +1 nos, +2 speed, +3 pad,
 *        +4 turn:s16, +8 amount:u32, +12 brake:u8
 *
 *  Смещение +3 в 20- и 16-байтных пакетах — выравнивание, проверено
 *  по `strh r3,[r11,#-0x24]` и `str r3,[r11,#-0x28]`.
 *  ==================================================================
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <fcntl.h>
#include  <unistd.h>
#include  <sys/mman.h>
#include  <sys/types.h>

#include  "lms2012.h"
#include  "c_output.h"


/* ------------------------------------------------------------------ */
/*  Instance (72 bytes in .bss)                                        */
/* ------------------------------------------------------------------ */

typedef struct
{
  unsigned char  Type[4];        /* +0x00  motor type per port          */
  short          Owner[4];       /* +0x04  object that started it       */
  int            PwmFd;          /* +0x0C  /dev/lms_pwm                 */
  int            MotorFd;        /* +0x10  /dev/lms_motor               */
  unsigned char  Pad[0x30];      /* +0x14                               */
  void          *MotorData;      /* +0x44  mmap of the motor page       */
} OUTPUT_INSTANCE;

OUTPUT_INSTANCE  OutputInstance;

unsigned char  BusyOnes = 0;
unsigned char  DaisyBuf[64];
unsigned int   DELAY_COUNTER = 0;
unsigned int   DAISY_PUSH_CONNECTION_STATES;
unsigned int   REPLY_INDEXES;
unsigned int   INFO_INDEXES;
unsigned int   DAISY_READ_ERROR_CODES;
unsigned int   INFO_STATES;

#define   LAYER_LOCAL    0
#define   DISPATCH_BUSY  0x0100
#define   DISPATCH_OK    0x1000


/* ------------------------------------------------------------------ */
/*  Command opcodes                                                    */
/* ------------------------------------------------------------------ */

#define   OP_SET_TYPES     0xA1
#define   OP_SET_TYPE      0xA2
#define   OP_STOP          0xA3
#define   OP_POWER         0xA4
#define   OP_SPEED         0xA5
#define   OP_START         0xA6
#define   OP_POLARITY      0xA7
#define   OP_STEP_POWER    0xAC
#define   OP_TIME_POWER    0xAD
#define   OP_STEP_SPEED    0xAE
#define   OP_TIME_SPEED    0xAF
#define   OP_STEP_SYNC     0xB0
#define   OP_TIME_SYNC     0xB1
#define   OP_CLR_COUNT     0xB2


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

int   cOutputInit(void);
int   cOutputOpen(void);
int   cOutputClose(void);
int   cOutputExit(void);
void  OutputReset(void);

void  cOutputSetTypes(void *Types);
void  cOutputSetType(void);
void  cOutputReset(void);
void  cOutputStop(void);
void  cOutputSpeed(void);
void  cOutputPower(void);
void  cOutputStart(void);
void  cOutputPolarity(void);
void  cOutputStepPower(void);
void  cOutputTimePower(void);
void  cOutputStepSpeed(void);
void  cOutputTimeSpeed(void);
void  cOutputStepSync(void);
void  cOutputTimeSync(void);
void  cOutputRead(void);
void  cOutputReady(void);
void  cOutputTest(void);
void  cOutputClrCount(void);
void  cOutputGetCount(void);
void  cOutputPrgStop(void);

unsigned int  cMotorGetBusyFlags(void);
void          cMotorSetBusyFlags(unsigned char Flags);
void          ResetDelayCounter(unsigned char Busy);
unsigned char cOutputPackParam(int Value, unsigned char *Buffer);


/* ------------------------------------------------------------------ */
/*  Life cycle                                                         */
/* ------------------------------------------------------------------ */

int cOutputInit(void)
{
  int   Result = 2;
  void *Map;

  OutputInstance.MotorData = (void *)0x1D1E0;

  OutputInstance.PwmFd = open("/dev/lms_pwm", O_RDWR);
  if (OutputInstance.PwmFd < 0)
  {
    return Result;
  }

  OutputInstance.MotorFd = open("/dev/lms_motor", O_RDWR | O_SYNC);
  if (OutputInstance.MotorFd < 0)
  {
    return Result;
  }

  Map = mmap(NULL, 0x30, PROT_READ | PROT_WRITE, MAP_SHARED,
             OutputInstance.MotorFd, 0);
  if (Map == MAP_FAILED)
  {
    LogErrorNumber(0x0D);
    close(OutputInstance.MotorFd);
    close(OutputInstance.PwmFd);
    return Result;
  }

  OutputInstance.MotorData = Map;

  return cOutputOpen();
}


int cOutputOpen(void)
{
  unsigned char  Command = 0x03;

  OutputReset();

  if (OutputInstance.PwmFd >= 0)
  {
    write(OutputInstance.PwmFd, &Command, 1);
  }

  return 0;
}


int cOutputClose(void)
{
  return 0;
}


int cOutputExit(void)
{
  OutputReset();

  if (OutputInstance.MotorFd >= 0)
  {
    munmap(OutputInstance.MotorData, 0x30);
    close(OutputInstance.MotorFd);
  }

  if (OutputInstance.PwmFd >= 0)
  {
    close(OutputInstance.PwmFd);
  }

  return 0;
}


/*  { 0xA3, 0x0F, 0x00 } and forget the owners.  */
void OutputReset(void)
{
  unsigned char  Command[3] = { OP_STOP, 0x0F, 0x00 };
  int            Port;

  for (Port = 0; Port < 4; Port++)
  {
    OutputInstance.Owner[Port] = 0;
  }

  if (OutputInstance.PwmFd >= 0)
  {
    write(OutputInstance.PwmFd, Command, 3);
  }
}


/* ------------------------------------------------------------------ */
/*  Types                                                              */
/* ------------------------------------------------------------------ */

/*  opOUTPUT_SET_TYPES: { 0xA1, t0, t1, t2, t3 }  */
void cOutputSetTypes(void *Types)
{
  unsigned char  Command[5];

  Command[0] = OP_SET_TYPES;
  memcpy(Command + 1, Types, 4);

  if (OutputInstance.PwmFd >= 0)
  {
    write(OutputInstance.PwmFd, Command, 5);
  }
}


/*  opOUTPUT_SET_TYPE(LAYER, PORT, TYPE)
 *
 *  Unlike the other commands this one does not call SetDispatchStatus;
 *  it only records the type and forwards the packet.
 */
void cOutputSetType(void)
{
  int            Ip = GetObjectIp();
  char           Layer = *(char *)PrimParPointer();
  char           Port  = *(char *)PrimParPointer();
  char           Type  = *(char *)PrimParPointer();
  int            Status = DISPATCH_BUSY;

  if (Layer == LAYER_LOCAL)
  {
    if ((Port >= 0) && (Port < 4) && (Type != OutputInstance.Type[Port]))
    {
      OutputInstance.Type[Port] = Type;
    }

    {
      unsigned char  Command[3];

      Command[0] = OP_SET_TYPE;
      Command[1] = Port;
      Command[2] = Type;

      if (OutputInstance.PwmFd >= 0)
      {
        write(OutputInstance.PwmFd, Command, 3);
      }
    }
  }
  else
  {
    if (cDaisyReady() == 1)
    {
      SetObjectIp(Ip - 1);
      Status = DISPATCH_OK;
    }
    else
    {
      int  Len;

      DaisyBuf[0] = 0x00;
      DaisyBuf[1] = 0x00;
      DaisyBuf[2] = OP_SET_TYPE;
      Len  = 3;
      Len += cOutputPackParam(0, DaisyBuf + Len);
      Len += cOutputPackParam(Port, DaisyBuf + Len);
      Len += cOutputPackParam(Type, DaisyBuf + Len);

      if (cDaisyDownStreamCmd(DaisyBuf, Len, Layer) != 0)
      {
        SetObjectIp(Ip - 1);
        Status = DISPATCH_OK;
      }
    }
  }

  SetDispatchStatus(Status);
}


/*  opOUTPUT_RESET(LAYER, NOS)  */
void cOutputReset(void)
{
  int            Ip = GetObjectIp();
  char           Layer = *(char *)PrimParPointer();
  char           Nos   = *(char *)PrimParPointer();
  int            Status = DISPATCH_BUSY;
  int            Port;

  if (Layer == LAYER_LOCAL)
  {
    unsigned char  Command[2] = { OP_SET_TYPE, 0x00 };

    if (OutputInstance.PwmFd >= 0)
    {
      write(OutputInstance.PwmFd, Command, 2);
    }

    for (Port = 0; Port < 4; Port++)
    {
      if ((Nos >> Port) & 1)
      {
        OutputInstance.Type[Port]  = 0;
        OutputInstance.Owner[Port] = 0;
      }
    }
  }
  else
  {
    if (cDaisyReady() == 1)
    {
      SetObjectIp(Ip - 1);
      Status = DISPATCH_OK;
    }
    else
    {
      int  Len;

      DaisyBuf[0] = 0x00;
      DaisyBuf[1] = 0x00;
      DaisyBuf[2] = OP_SET_TYPE;
      Len  = 3;
      Len += cOutputPackParam(0, DaisyBuf + Len);
      Len += cOutputPackParam(Nos, DaisyBuf + Len);

      if (cDaisyDownStreamCmd(DaisyBuf, Len, Layer) != 0)
      {
        SetObjectIp(Ip - 1);
        Status = DISPATCH_OK;
      }
    }
  }

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  Three byte commands:  STOP / POWER / SPEED / POLARITY              */
/* ------------------------------------------------------------------ */

static void Send3(unsigned char Opcode, char Layer, char Nos, char Value,
                  int Ip, int *Status)
{
  if (Layer == LAYER_LOCAL)
  {
    unsigned char  Command[3];

    Command[0] = Opcode;
    Command[1] = Nos;
    Command[2] = Value;

    if (OutputInstance.PwmFd >= 0)
    {
      write(OutputInstance.PwmFd, Command, 3);
    }
  }
  else
  {
    if (cDaisyReady() == 1)
    {
      SetObjectIp(Ip - 1);
      *Status = DISPATCH_OK;
    }
    else
    {
      int  Len;

      DaisyBuf[0] = 0x00;
      DaisyBuf[1] = 0x00;
      DaisyBuf[2] = Opcode;
      Len  = 3;
      Len += cOutputPackParam(0, DaisyBuf + Len);
      Len += cOutputPackParam(Nos, DaisyBuf + Len);
      Len += cOutputPackParam(Value, DaisyBuf + Len);

      if (cDaisyDownStreamCmd(DaisyBuf, Len, Layer) != 0)
      {
        SetObjectIp(Ip - 1);
        *Status = DISPATCH_OK;
      }
    }
  }
}


/*  opOUTPUT_STOP(LAYER, NOS, BRAKE)  */
void cOutputStop(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Brake = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  Send3(OP_STOP, Layer, Nos, Brake, Ip, &Status);
  SetDispatchStatus(Status);
}


/*  opOUTPUT_POWER(LAYER, NOS, POWER)  */
void cOutputPower(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Power = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  Send3(OP_POWER, Layer, Nos, Power, Ip, &Status);
  SetDispatchStatus(Status);
}


/*  opOUTPUT_SPEED(LAYER, NOS, SPEED)  */
void cOutputSpeed(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Speed = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  Send3(OP_SPEED, Layer, Nos, Speed, Ip, &Status);
  SetDispatchStatus(Status);
}


/*  opOUTPUT_POLARITY(LAYER, NOS, POLARITY)  */
void cOutputPolarity(void)
{
  int   Ip = GetObjectIp();
  char  Layer    = *(char *)PrimParPointer();
  char  Nos      = *(char *)PrimParPointer();
  char  Polarity = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  Send3(OP_POLARITY, Layer, Nos, Polarity, Ip, &Status);
  SetDispatchStatus(Status);
}


/*  opOUTPUT_START(LAYER, NOS)  */
void cOutputStart(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;
  int   Port;

  if (Layer == LAYER_LOCAL)
  {
    unsigned char  Command[2] = { OP_START, (unsigned char)Nos };

    if (OutputInstance.PwmFd >= 0)
    {
      write(OutputInstance.PwmFd, Command, 2);

      for (Port = 0; Port < 4; Port++)
      {
        if ((Nos >> Port) & 1)
        {
          OutputInstance.Owner[Port] = CallingObjectId();
        }
      }
    }
  }
  else
  {
    if (cDaisyReady() == 1)
    {
      SetObjectIp(Ip - 1);
      Status = DISPATCH_OK;
    }
    else
    {
      int  Len;

      DaisyBuf[0] = 0x00;
      DaisyBuf[1] = 0x00;
      DaisyBuf[2] = OP_START;
      Len  = 3;
      Len += cOutputPackParam(0, DaisyBuf + Len);
      Len += cOutputPackParam(Nos, DaisyBuf + Len);

      if (cDaisyDownStreamCmd(DaisyBuf, Len, Layer) != 0)
      {
        SetObjectIp(Ip - 1);
        Status = DISPATCH_OK;
      }
    }
  }

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  20 byte commands:  STEP/TIME POWER and STEP/TIME SPEED             */
/*                                                                     */
/*  Layout:  cmd, nos, value, pad, step1:s32, step2:s32, step3:s32,    */
/*           brake:u8                                  (20 bytes)      */
/* ------------------------------------------------------------------ */

static void Send20(unsigned char Opcode, char Layer, char Nos, char Value,
                   int Step1, int Step2, int Step3, char Brake,
                   int Ip, int *Status)
{
  if (Layer == LAYER_LOCAL)
  {
    unsigned char  Command[20];
    int            Port;

    memset(Command, 0, sizeof(Command));
    Command[0] = Opcode;
    Command[1] = Nos;
    Command[2] = Value;
    memcpy(Command + 4,  &Step1, 4);
    memcpy(Command + 8,  &Step2, 4);
    memcpy(Command + 12, &Step3, 4);
    Command[16] = Brake;

    if (OutputInstance.PwmFd >= 0)
    {
      write(OutputInstance.PwmFd, Command, sizeof(Command));

      for (Port = 0; Port < 4; Port++)
      {
        if ((Nos >> Port) & 1)
        {
          OutputInstance.Owner[Port] = CallingObjectId();
        }
      }
    }
  }
  else
  {
    if (cDaisyReady() == 1)
    {
      SetObjectIp(Ip - 1);
      *Status = DISPATCH_OK;
    }
    else
    {
      int  Len;

      DaisyBuf[0] = 0x00;
      DaisyBuf[1] = 0x00;
      DaisyBuf[2] = Opcode;
      Len  = 3;
      Len += cOutputPackParam(0, DaisyBuf + Len);
      Len += cOutputPackParam(Nos, DaisyBuf + Len);
      Len += cOutputPackParam(Value, DaisyBuf + Len);
      Len += cOutputPackParam(Step1, DaisyBuf + Len);
      Len += cOutputPackParam(Step2, DaisyBuf + Len);
      Len += cOutputPackParam(Step3, DaisyBuf + Len);
      Len += cOutputPackParam(Brake, DaisyBuf + Len);

      if (cDaisyDownStreamCmd(DaisyBuf, Len, Layer) != 0)
      {
        SetObjectIp(Ip - 1);
        *Status = DISPATCH_OK;
      }
    }
  }
}


void cOutputStepPower(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Power = *(char *)PrimParPointer();
  int   Step1 = *(int *)PrimParPointer();
  int   Step2 = *(int *)PrimParPointer();
  int   Step3 = *(int *)PrimParPointer();
  char  Brake = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  Send20(OP_STEP_POWER, Layer, Nos, Power, Step1, Step2, Step3, Brake, Ip, &Status);
  SetDispatchStatus(Status);
}


void cOutputTimePower(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Power = *(char *)PrimParPointer();
  int   Time1 = *(int *)PrimParPointer();
  int   Time2 = *(int *)PrimParPointer();
  int   Time3 = *(int *)PrimParPointer();
  char  Brake = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  Send20(OP_TIME_POWER, Layer, Nos, Power, Time1, Time2, Time3, Brake, Ip, &Status);
  SetDispatchStatus(Status);
}


void cOutputStepSpeed(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Speed = *(char *)PrimParPointer();
  int   Step1 = *(int *)PrimParPointer();
  int   Step2 = *(int *)PrimParPointer();
  int   Step3 = *(int *)PrimParPointer();
  char  Brake = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  Send20(OP_STEP_SPEED, Layer, Nos, Speed, Step1, Step2, Step3, Brake, Ip, &Status);
  SetDispatchStatus(Status);
}


void cOutputTimeSpeed(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Speed = *(char *)PrimParPointer();
  int   Time1 = *(int *)PrimParPointer();
  int   Time2 = *(int *)PrimParPointer();
  int   Time3 = *(int *)PrimParPointer();
  char  Brake = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  Send20(OP_TIME_SPEED, Layer, Nos, Speed, Time1, Time2, Time3, Brake, Ip, &Status);
  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  16 byte commands:  STEP/TIME SYNC                                  */
/*                                                                     */
/*  Layout:  cmd, nos, speed, pad, turn:s16, amount:u32, brake:u8      */
/*                                                                     */
/*  Both require that exactly two ports are selected; otherwise the    */
/*  instruction does nothing at all (the original only enters the body */
/*  when the popcount of NOS is 2).                                    */
/* ------------------------------------------------------------------ */

static int CountPorts(char Nos)
{
  int   Count = 0;
  int   Port;

  for (Port = 0; Port < 4; Port++)
  {
    if ((Nos >> Port) & 1)
    {
      Count++;
    }
  }

  return Count;
}


static void Send16(unsigned char Opcode, char Layer, char Nos, char Speed,
                   short Turn, unsigned int Amount, char Brake,
                   int Ip, int *Status)
{
  if (Layer == LAYER_LOCAL)
  {
    unsigned char  Command[16];
    int            Port;

    memset(Command, 0, sizeof(Command));
    Command[0] = Opcode;
    Command[1] = Nos;
    Command[2] = Speed;
    memcpy(Command + 4, &Turn, 2);
    memcpy(Command + 8, &Amount, 4);
    Command[12] = Brake;

    if (OutputInstance.PwmFd >= 0)
    {
      write(OutputInstance.PwmFd, Command, sizeof(Command));

      for (Port = 0; Port < 4; Port++)
      {
        if ((Nos >> Port) & 1)
        {
          OutputInstance.Owner[Port] = CallingObjectId();
        }
      }
    }
  }
  else
  {
    if (cDaisyReady() == 1)
    {
      SetObjectIp(Ip - 1);
      *Status = DISPATCH_OK;
    }
    else
    {
      int  Len;

      DaisyBuf[0] = 0x00;
      DaisyBuf[1] = 0x00;
      DaisyBuf[2] = Opcode;
      Len  = 3;
      Len += cOutputPackParam(0, DaisyBuf + Len);
      Len += cOutputPackParam(Nos, DaisyBuf + Len);
      Len += cOutputPackParam(Speed, DaisyBuf + Len);
      Len += cOutputPackParam(Turn, DaisyBuf + Len);
      Len += cOutputPackParam((int)Amount, DaisyBuf + Len);
      Len += cOutputPackParam(Brake, DaisyBuf + Len);

      if (cDaisyDownStreamCmd(DaisyBuf, Len, Layer) != 0)
      {
        SetObjectIp(Ip - 1);
        *Status = DISPATCH_OK;
      }
    }
  }
}


void cOutputStepSync(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Speed = *(char *)PrimParPointer();
  short Turn  = *(short *)PrimParPointer();
  unsigned int  Step = *(unsigned int *)PrimParPointer();
  char  Brake = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  if (CountPorts(Nos) == 2)
  {
    Send16(OP_STEP_SYNC, Layer, Nos, Speed, Turn, Step, Brake, Ip, &Status);
  }

  SetDispatchStatus(Status);
}


void cOutputTimeSync(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  char  Speed = *(char *)PrimParPointer();
  short Turn  = *(short *)PrimParPointer();
  unsigned int  Time = *(unsigned int *)PrimParPointer();
  char  Brake = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  if (CountPorts(Nos) == 2)
  {
    Send16(OP_TIME_SYNC, Layer, Nos, Speed, Turn, Time, Brake, Ip, &Status);
  }

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  Reading back the state                                             */
/* ------------------------------------------------------------------ */

/*  opOUTPUT_READ(LAYER, PORT, &SPEED, &TACHO)  */
void cOutputRead(void)
{
  char           Layer = *(char *)PrimParPointer();
  char           Port  = *(char *)PrimParPointer();
  unsigned char  Speed = 0;
  int            Tacho = 0;

  if ((Layer == LAYER_LOCAL) && (Port < 4))
  {
    unsigned char *Base = (unsigned char *)OutputInstance.MotorData + Port * 12;

    Speed = Base[4];
    Tacho = *(int *)Base;
  }

  *(unsigned char *)PrimParPointer() = Speed;
  *(int *)PrimParPointer() = Tacho;
}


/*  opOUTPUT_READY(LAYER, NOS)  --  true when a port in NOS is done and
 *  still owned by the calling object.
 */
void cOutputReady(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  short Owner = CallingObjectId();
  int   Status = DISPATCH_BUSY;
  unsigned char  Port;

  if (Layer == LAYER_LOCAL)
  {
    if (OutputInstance.PwmFd >= 0)
    {
      char  Text[10];
      unsigned int  Ready = 0;
      unsigned int  Busy  = 0;

      read(OutputInstance.PwmFd, Text, 4);
      sscanf(Text, "%u %u", &Ready, &Busy);

      for (Port = 0; (Port < 4) && (Status == DISPATCH_BUSY); Port++)
      {
        if (((Nos >> Port) & 1) &&
            ((Ready >> Port) & 1) &&
            (Owner == OutputInstance.Owner[Port]))
        {
          Status = DISPATCH_OK;
        }
      }
    }
  }
  else
  {
    unsigned int  Ready;

    Ready = cDaisyCheckBusyBit(Layer, Nos);

    for (Port = 0; (Port < 4) && (Status == DISPATCH_BUSY); Port++)
    {
      if (((Nos >> Port) & 1) &&
          ((Ready >> Port) & 1) &&
          (Owner == OutputInstance.Owner[Port]))
      {
        Status = DISPATCH_OK;
      }
    }
  }

  if (Status == DISPATCH_OK)
  {
    SetObjectIp(Ip - 1);
  }

  SetDispatchStatus(Status);
}


/*  opOUTPUT_TEST(LAYER, NOS, &BUSY)  */
void cOutputTest(void)
{
  char           Layer = *(char *)PrimParPointer();
  unsigned char  Nos   = *(unsigned char *)PrimParPointer();
  unsigned char  Busy  = 0;

  if (Layer == LAYER_LOCAL)
  {
    if (OutputInstance.PwmFd >= 0)
    {
      char  Text[20];
      unsigned int  A = 0;
      unsigned int  B = 0;

      read(OutputInstance.PwmFd, Text, 10);
      sscanf(Text, "%u %u", &A, &B);

      if ((B & 0xFF) & Nos)
      {
        Busy = 1;
      }
    }
  }
  else
  {
    if (cDaisyCheckBusyBit(Layer, Nos) != 0)
    {
      Busy = 1;
    }
  }

  *(unsigned char *)PrimParPointer() = Busy;
}


/*  opOUTPUT_CLR_COUNT(LAYER, NOS)  */
void cOutputClrCount(void)
{
  int   Ip = GetObjectIp();
  char  Layer = *(char *)PrimParPointer();
  char  Nos   = *(char *)PrimParPointer();
  int   Status = DISPATCH_BUSY;

  if (Layer == LAYER_LOCAL)
  {
    unsigned char  Command[2] = { OP_CLR_COUNT, (unsigned char)Nos };
    unsigned char  Port;

    if (OutputInstance.PwmFd >= 0)
    {
      write(OutputInstance.PwmFd, Command, 2);
    }

    for (Port = 0; Port < 4; Port++)
    {
      if ((Nos >> Port) & 1)
      {
        *(unsigned int *)((unsigned char *)OutputInstance.MotorData +
                          Port * 12 + 8) = 0;
      }
    }
  }
  else
  {
    if (cDaisyReady() == 1)
    {
      SetObjectIp(Ip - 1);
      Status = DISPATCH_OK;
    }
    else
    {
      int  Len;

      DaisyBuf[0] = 0x00;
      DaisyBuf[1] = 0x00;
      DaisyBuf[2] = OP_CLR_COUNT;
      Len  = 3;
      Len += cOutputPackParam(0, DaisyBuf + Len);
      Len += cOutputPackParam(Nos, DaisyBuf + Len);

      if (cDaisyDownStreamCmd(DaisyBuf, Len, Layer) != 0)
      {
        SetObjectIp(Ip - 1);
        Status = DISPATCH_OK;
      }
    }
  }

  SetDispatchStatus(Status);
}


/*  opOUTPUT_GET_COUNT(LAYER, PORT, &COUNT)  */
void cOutputGetCount(void)
{
  char  Layer = *(char *)PrimParPointer();
  char  Port  = *(char *)PrimParPointer();
  int   Count = 0;

  if ((Layer == LAYER_LOCAL) && (Port < 4))
  {
    Count = *(int *)((unsigned char *)OutputInstance.MotorData + Port * 12 + 8);
  }

  *(int *)PrimParPointer() = Count;
}


/*  opOUTPUT_PRG_STOP  */
void cOutputPrgStop(void)
{
  unsigned char  Command = 0x02;

  if (OutputInstance.PwmFd >= 0)
  {
    write(OutputInstance.PwmFd, &Command, 1);
  }

  SetDispatchStatus(DISPATCH_BUSY);
}


/* ------------------------------------------------------------------ */
/*  Busy flags                                                         */
/* ------------------------------------------------------------------ */

unsigned int cMotorGetBusyFlags(void)
{
  unsigned int  Ready = 0;
  unsigned int  Busy  = 0;

  if (OutputInstance.PwmFd >= 0)
  {
    char  Text[10];

    read(OutputInstance.PwmFd, Text, 4);
    sscanf(Text, "%u %u", &Ready, &Busy);
  }

  if (DELAY_COUNTER < 0x19)
  {
    Ready = BusyOnes;
    DELAY_COUNTER++;
  }

  return Ready & 0xFF;
}


void cMotorSetBusyFlags(unsigned char Flags)
{
  if (OutputInstance.MotorFd >= 0)
  {
    write(OutputInstance.MotorFd, &Flags, 1);
  }
}


void ResetDelayCounter(unsigned char Busy)
{
  BusyOnes = Busy;
  DELAY_COUNTER = 0;
}


/* ------------------------------------------------------------------ */
/*  Daisy chain parameter packing                                      */
/* ------------------------------------------------------------------ */

unsigned char cOutputPackParam(int Value, unsigned char *Buffer)
{
  unsigned char  B0 = (unsigned char)Value;

  if ((Value < 0x20) && (Value > -0x20))
  {
    Buffer[0] = B0 & 0x3F;
    return 1;
  }

  if ((Value < 0x7F) && (Value > -0x7F))
  {
    Buffer[0] = 0x81;
    Buffer[1] = B0;
    return 2;
  }

  if ((Value < 0x7FFF) && (Value > -0x7FFF))
  {
    Buffer[0] = 0x82;
    Buffer[1] = B0;
    Buffer[2] = (unsigned char)((unsigned int)Value >> 8);
    return 3;
  }

  Buffer[0] = 0x83;
  Buffer[1] = B0;
  Buffer[2] = (unsigned char)((unsigned int)Value >> 8);
  Buffer[3] = (unsigned char)((unsigned int)Value >> 16);
  Buffer[4] = (unsigned char)((unsigned int)Value >> 24);
  return 5;
}
