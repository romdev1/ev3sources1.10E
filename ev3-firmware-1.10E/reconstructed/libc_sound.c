/*
 *  libc_sound.c  --  sound library (c_sound)
 *
 *  Reconstructed from libc_sound.so of firmware 1.10E.
 *
 *  ==================================================================
 *  СТАТУС: все функции переписаны по дизассемблеру.
 *
 *  Драйвер /dev/lms_sound принимает пакеты:
 *      { 0 }                          стоп
 *      { 1, level, freq:2, dur:2 }    тон
 *      { 2, level }                   играть файл
 *      { 4, samples... }              сырые сэмплы / ADPCM
 *
 *  Состояния (SoundInstance.State, смещение +0x09):
 *      0  idle      1  тон      2  файл      3  повтор      4  сырые
 *
 *  Буфер пакета лежит по +0xF8: первый байт — команда, дальше сэмплы.
 *  Счётчик неотправленных байт — +0x22.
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
#include  <sys/stat.h>
#include  <sys/types.h>

#include  "lms2012.h"
#include  "c_sound.h"


/* ------------------------------------------------------------------ */
/*  IMA ADPCM tables (copied from .rodata, standard IMA values)        */
/* ------------------------------------------------------------------ */

short  StepSizeTable[89] =
{
     7,     8,     9,    10,    11,    12,    13,    14,
    16,    17,    19,    21,    23,    25,    28,    31,
    34,    37,    41,    45,    50,    55,    60,    66,
    73,    80,    88,    97,   107,   118,   130,   143,
   157,   173,   190,   209,   230,   253,   279,   307,
   337,   371,   408,   449,   494,   544,   598,   658,
   724,   796,   876,   963,  1060,  1166,  1282,  1411,
  1552,  1707,  1878,  2066,  2272,  2499,  2749,  3024,
  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,
  7132,  7845,  8630,  9493, 10442, 11487, 12635, 13899,
 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
 32767
};

short  IndexTable[16] =
{
  -1, -1, -1, -1, 2, 4, 6, 8,
  -1, -1, -1, -1, 2, 4, 6, 8
};


/* ------------------------------------------------------------------ */
/*  Instance (offsets as used by the code)                             */
/* ------------------------------------------------------------------ */

typedef struct
{
  int            FdSound;        /* +0x00  /dev/lms_sound, write side   */
  int            FdFile;         /* +0x04  the .rsf being played        */
  unsigned char  Owner;          /* +0x08  object that started it       */
  unsigned char  State;          /* +0x09  0..4, see above              */
  unsigned char  Pad0A[2];
  void          *PlayingFlag;    /* +0x0C  mmap'ed 2 byte page          */
  unsigned char  Pad10[8];
  short          Format;         /* +0x18  0x101 = IMA ADPCM            */
  unsigned char  Pad1A[6];
  unsigned short BytesLeft;      /* +0x20  bytes still to play          */
  unsigned char  Pending;        /* +0x22  bytes waiting in Packet[]    */
  char           Path[0x7D];     /* +0x23  file name                    */
  struct stat    FileStat;       /* +0xA0                               */
  unsigned char  Packet[0xFC];   /* +0xF8  command + payload            */
  short          AdpcmIndex;     /* +0x1F4                              */
  short          AdpcmSample;    /* +0x1F6                              */
} SOUND_INSTANCE;

SOUND_INSTANCE  SoundInstance;

#define   SOUND_IDLE      0
#define   SOUND_TONE      1
#define   SOUND_FILE      2
#define   SOUND_REPEAT    3
#define   SOUND_RAW       4

#define   FORMAT_ADPCM    0x0101

#define   CMD_STOP        0
#define   CMD_TONE        1
#define   CMD_FILE        2
#define   CMD_SAMPLES     4

#define   DISPATCH_BUSY   0x0100
#define   DISPATCH_OK     0x1000


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

int   cSoundInit(void);
int   cSoundOpen(void);
int   cSoundClose(void);
int   cSoundExit(void);
void  cSoundEntry(void);
int   cSoundUpdate(void);
void  cSoundTest(void);
void  cSoundReady(void);
void  cSoundInitAdPcm(void);
unsigned short cSoundGetAdPcmValue(unsigned char Nibble);


/* ------------------------------------------------------------------ */
/*  Life cycle                                                         */
/* ------------------------------------------------------------------ */

int cSoundInit(void)
{
  int   Result = 2;
  int   Fd;
  void *Map;

  SoundInstance.FdFile  = -1;
  SoundInstance.FdSound = -1;
  SoundInstance.PlayingFlag = (void *)0x1A8EA;

  Fd = open("/dev/lms_sound", O_RDWR | O_SYNC);
  if (Fd < 0)
  {
    return Result;
  }

  Map = mmap(NULL, 2, PROT_READ | PROT_WRITE, MAP_SHARED, Fd, 0);
  if (Map == MAP_FAILED)
  {
    LogErrorNumber(0x19);
  }
  else
  {
    Result = 0;
    SoundInstance.PlayingFlag = Map;
  }

  close(Fd);

  return Result;
}


int cSoundOpen(void)
{
  return 0;
}


/*  Stop everything: send { 0 }, then close both descriptors.  */
int cSoundClose(void)
{
  unsigned char  Command = CMD_STOP;
  int            Result = 2;

  SoundInstance.FdSound = open("/dev/lms_sound", O_WRONLY);

  if (SoundInstance.FdSound >= 0)
  {
    write(SoundInstance.FdSound, &Command, 1);
    close(SoundInstance.FdSound);
    SoundInstance.FdSound = -1;
  }

  SoundInstance.State = SOUND_IDLE;

  if (SoundInstance.FdFile >= 0)
  {
    close(SoundInstance.FdFile);
    SoundInstance.FdFile = -1;
  }

  return Result - 2;            /* the original returns 0 here */
}


int cSoundExit(void)
{
  if (SoundInstance.FdFile >= 0)
  {
    close(SoundInstance.FdFile);
    SoundInstance.FdFile = -1;
  }

  if (SoundInstance.FdSound >= 0)
  {
    close(SoundInstance.FdSound);
    SoundInstance.FdSound = -1;
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  opSOUND                                                            */
/* ------------------------------------------------------------------ */

/*  The level is quantised to 13 steps by a chain of range comparisons;
 *  the thresholds below are the ones in the binary (8 apart).
 */
static unsigned char QuantiseTone(unsigned char Level)
{
  if (Level == 0)   return 0;
  if (Level < 9)    return 1;
  if (Level < 0x11) return 2;
  if (Level < 0x19) return 3;
  if (Level < 0x21) return 4;
  if (Level < 0x29) return 5;
  if (Level < 0x31) return 6;
  if (Level < 0x39) return 7;
  if (Level < 0x41) return 8;
  if (Level < 0x49) return 9;
  if (Level < 0x51) return 10;
  if (Level < 0x59) return 11;
  if (Level < 0x61) return 12;
  return 13;
}


static unsigned char QuantiseFile(unsigned char Level)
{
  if (Level == 0)   return 0;
  if (Level < 0x0E) return 1;
  if (Level < 0x1A) return 2;
  if (Level < 0x27) return 3;
  if (Level < 0x40) return 4;
  if (Level < 0x4C) return 5;
  return 6;
}


/*  opSOUND(TYPE, LEVEL, FREQUENCY, DURATION)  */
void cSoundEntry(void)
{
  unsigned char  Packet[6];
  unsigned char  Type;
  unsigned char  Level;
  unsigned short Frequency;
  unsigned short Duration;
  int            Len = 0;

  Type = *(unsigned char *)PrimParPointer();

  switch (Type)
  {
    case 0:
      Len = 1;
      Packet[0] = CMD_STOP;
      SoundInstance.State = SOUND_IDLE;

      if (SoundInstance.FdSound >= 0)
      {
        close(SoundInstance.FdSound);
        SoundInstance.FdSound = -1;
      }
      break;

    case 1:
      *(unsigned char *)SoundInstance.PlayingFlag = 1;
      SoundInstance.Owner = CallingObjectId();

      Level     = *(unsigned char *)PrimParPointer();
      Frequency = *(unsigned short *)PrimParPointer();
      Duration  = *(unsigned short *)PrimParPointer();

      Packet[0] = CMD_TONE;
      Packet[1] = QuantiseTone(Level);
      Packet[2] = (unsigned char)(Frequency & 0xFF);
      Packet[3] = (unsigned char)(Frequency >> 8);
      Packet[4] = (unsigned char)(Duration & 0xFF);
      Packet[5] = (unsigned char)(Duration >> 8);

      Len = 6;
      SoundInstance.State = SOUND_RAW;
      break;

    case 2:
    case 3:
      SoundInstance.State = SOUND_IDLE;

      if (SoundInstance.FdFile >= 0)
      {
        close(SoundInstance.FdFile);
        SoundInstance.FdFile = -1;
      }

      *(unsigned char *)SoundInstance.PlayingFlag = 1;
      SoundInstance.Owner = CallingObjectId();

      Level = *(unsigned char *)PrimParPointer();
      Packet[1] = QuantiseFile(Level);

      strncpy(SoundInstance.Path, (char *)PrimParPointer(),
              sizeof(SoundInstance.Path) - 1);
      SoundInstance.Path[sizeof(SoundInstance.Path) - 1] = 0;

      SoundInstance.FdFile = open(SoundInstance.Path, O_RDONLY, 0666);
      if (SoundInstance.FdFile >= 0)
      {
        SoundInstance.State = (Type == 3) ? SOUND_REPEAT : SOUND_FILE;
      }

      Packet[0] = CMD_FILE;
      Len = 2;
      break;

    default:
      Len = 0;
      break;
  }

  if (Len != 0)
  {
    if (SoundInstance.FdSound < 0)
    {
      SoundInstance.FdSound = open("/dev/lms_sound", O_WRONLY);
    }

    if (SoundInstance.FdSound >= 0)
    {
      write(SoundInstance.FdSound, Packet, Len);
    }
  }
}


void cSoundTest(void)
{
  if (*(unsigned char *)SoundInstance.PlayingFlag == 1)
  {
    *(unsigned char *)PrimParPointer() = 1;
  }
  else
  {
    *(unsigned char *)PrimParPointer() = 0;
  }
}


void cSoundReady(void)
{
  int   Ip = GetObjectIp();

  if (*(unsigned char *)SoundInstance.PlayingFlag == 1)
  {
    SetDispatchStatus(DISPATCH_OK);
    SetObjectIp(Ip - 1);
  }
}


/* ------------------------------------------------------------------ */
/*  Streaming                                                          */
/* ------------------------------------------------------------------ */

/*  Called from the scheduler every pass.  Refills Packet[] from the file
 *  and pushes it to the driver.  For ADPCM each byte becomes two samples,
 *  so the packet grows by two bytes per input byte.
 */
int cSoundUpdate(void)
{
  int            Result = 2;
  unsigned char  Sent = 0;
  unsigned char  Chunk[125];
  int            Got;
  unsigned short Count;
  int            i;

  switch (SoundInstance.State)
  {
    case SOUND_IDLE:
    case SOUND_TONE:
      break;

    case SOUND_FILE:
    case SOUND_REPEAT:
      if (SoundInstance.Pending == 0)
      {
        if (SoundInstance.BytesLeft == 0)
        {
          if (SoundInstance.State == SOUND_REPEAT)
          {
            lseek(SoundInstance.FdFile, 0, SEEK_SET);
            stat(SoundInstance.Path, &SoundInstance.FileStat);
            SoundInstance.BytesLeft =
                (unsigned short)SoundInstance.FileStat.st_size;
          }
          else
          {
            SoundInstance.State = SOUND_IDLE;

            if (SoundInstance.FdFile >= 0)
            {
              close(SoundInstance.FdFile);
              SoundInstance.FdFile = -1;
            }
            if (SoundInstance.FdSound >= 0)
            {
              close(SoundInstance.FdSound);
              SoundInstance.FdSound = -1;
            }
          }
        }
        else
        {
          SoundInstance.Packet[0] = CMD_SAMPLES;

          if (SoundInstance.Format == FORMAT_ADPCM)
          {
            Count = (SoundInstance.BytesLeft < 0x7D)
                    ? SoundInstance.BytesLeft : 0x7D;

            if (SoundInstance.FdFile >= 0)
            {
              Got = read(SoundInstance.FdFile, Chunk, Count);

              for (i = 0; i < Got; i++)
              {
                SoundInstance.Packet[1 + i * 2] =
                    (unsigned char)cSoundGetAdPcmValue(Chunk[i] >> 4);
                SoundInstance.Packet[2 + i * 2] =
                    (unsigned char)cSoundGetAdPcmValue(Chunk[i] & 0x0F);
              }

              SoundInstance.Pending = (unsigned char)(Got * 2 + 1);
            }
          }
          else
          {
            Count = (SoundInstance.BytesLeft < 0xFA)
                    ? SoundInstance.BytesLeft : 0xFA;

            if (SoundInstance.FdFile >= 0)
            {
              Got = read(SoundInstance.FdFile, SoundInstance.Packet + 1, Count);
              SoundInstance.Pending = (unsigned char)(Got + 1);
            }
          }

          /*  Send what was prepared.  */
          SoundInstance.FdSound = open("/dev/lms_sound", O_WRONLY);

          if (SoundInstance.FdSound < 0)
          {
            SoundInstance.State = SOUND_IDLE;

            if (SoundInstance.FdFile >= 0)
            {
              close(SoundInstance.FdFile);
              SoundInstance.FdFile = -1;
            }
          }
          else
          {
            Sent = (unsigned char)write(SoundInstance.FdSound,
                                        SoundInstance.Packet,
                                        SoundInstance.Pending);
            close(SoundInstance.FdSound);
            SoundInstance.FdSound = -1;

            Result = 0;

            if (Sent > 1)
            {
              if (SoundInstance.Format == FORMAT_ADPCM)
              {
                SoundInstance.BytesLeft -= (unsigned short)(Sent >> 1);
              }
              else
              {
                SoundInstance.BytesLeft -= (unsigned short)Sent;
              }

              SoundInstance.Pending += (unsigned char)~Sent;
            }
          }
        }
      }
      else
      {
        /*  Data already prepared, only flush it.  */
        SoundInstance.FdSound = open("/dev/lms_sound", O_WRONLY);

        if (SoundInstance.FdSound < 0)
        {
          SoundInstance.State = SOUND_IDLE;

          if (SoundInstance.FdFile >= 0)
          {
            close(SoundInstance.FdFile);
            SoundInstance.FdFile = -1;
          }
        }
        else
        {
          Sent = (unsigned char)write(SoundInstance.FdSound,
                                      SoundInstance.Packet,
                                      SoundInstance.Pending);
          close(SoundInstance.FdSound);
          SoundInstance.FdSound = -1;

          Result = 0;

          if (Sent > 1)
          {
            if (SoundInstance.Format == FORMAT_ADPCM)
            {
              SoundInstance.BytesLeft -= (unsigned short)(Sent >> 1);
            }
            else
            {
              SoundInstance.BytesLeft -= (unsigned short)Sent;
            }

            SoundInstance.Pending += (unsigned char)~Sent;
          }
        }
      }
      break;

    case SOUND_RAW:
      if (*(unsigned char *)SoundInstance.PlayingFlag == 0)
      {
        SoundInstance.State = SOUND_IDLE;

        if (SoundInstance.FdSound >= 0)
        {
          close(SoundInstance.FdSound);
          SoundInstance.FdSound = -1;
        }
        if (SoundInstance.FdFile >= 0)
        {
          close(SoundInstance.FdFile);
          SoundInstance.FdFile = -1;
        }

        Result = 0;
      }
      break;

    default:
      break;
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  IMA ADPCM decoder                                                  */
/* ------------------------------------------------------------------ */

void cSoundInitAdPcm(void)
{
  SoundInstance.AdpcmSample = 0x7F;      /* silence, 8 bit unsigned      */
  SoundInstance.AdpcmIndex  = 0x14;      /* step 0x32 = StepSizeTable[20] */
}


unsigned short cSoundGetAdPcmValue(unsigned char Nibble)
{
  short  Step = StepSizeTable[SoundInstance.AdpcmIndex];
  short  Delta;

  SoundInstance.AdpcmIndex += IndexTable[Nibble];

  if (SoundInstance.AdpcmIndex < 0)
  {
    SoundInstance.AdpcmIndex = 0;
  }
  else if (SoundInstance.AdpcmIndex > 0x58)
  {
    SoundInstance.AdpcmIndex = 0x58;
  }

  Delta = Step >> 3;

  if (Nibble & 4) Delta += Step;
  if (Nibble & 2) Delta += Step >> 1;
  if (Nibble & 1) Delta += Step >> 2;
  if (Nibble & 8) Delta = -Delta;

  SoundInstance.AdpcmSample += Delta;

  if (SoundInstance.AdpcmSample < 0)
  {
    SoundInstance.AdpcmSample = 0;
  }
  else if (SoundInstance.AdpcmSample > 0xFF)
  {
    SoundInstance.AdpcmSample = 0xFF;
  }

  return (unsigned short)(unsigned char)SoundInstance.AdpcmSample;
}
