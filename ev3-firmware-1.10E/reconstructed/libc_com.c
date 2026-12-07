/*
 *  libc_com.c  --  the VM's communication layer
 *
 *  Reconstructed from libc_com.so of firmware 1.10E.  This is the
 *  largest LEGO library (378 functions, 148 KB of code) and it is the
 *  one lms2012 uses for everything that leaves the brick:
 *
 *    cCom*    the bytecode interface: mailboxes, direct commands,
 *             system commands, file download
 *    cBt*     Bluetooth: channels, pairing, HID-ish framing
 *    cWiFi*   WiFi: wpa_supplicant control socket, AP tables, TCP
 *    cDaisy*  the daisy chain: up to four bricks in a ring
 *    I2c*     the sensor-port I2C bridge to the PIC
 *
 *  Scope of this file: the cCom core is transcribed in full - the
 *  instance layout, init/exit, the eleven channel objects, the
 *  thirty mailboxes, the handle table and the USB transport.  The
 *  cBt/cWiFi/cDaisy layers are declared and called exactly as the
 *  original does, but their bodies are not reproduced yet; the sizes
 *  are listed at the end.
 *
 *  Everything below is derived from the offsets that appear in the
 *  decompiled code.  Where a field's meaning is not obvious from the
 *  code it is named after its role and the offset is in the comment.
 *  ЭТОТ ФАЙЛ НУЖЕН: часть функций этого модуля отсутствует в
 *  официальном исходнике LEGO, и здесь они восстановлены по образу.
 */

#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <unistd.h>
#include  <fcntl.h>
#include  <dirent.h>
#include  <sys/select.h>
#include  <sys/time.h>
#include  <sys/stat.h>
#include  <sys/types.h>

#include  "lms2012.h"


/* ------------------------------------------------------------------ */
/*  Sizes                                                              */
/* ------------------------------------------------------------------ */

#define   CHANNELS            11        /* 0 = USB, 1 unused,        */
                                        /* 2..9 = BT, 10 = WiFi      */
#define   MAILBOXES           0x1E      /* 30 bytecode mailboxes     */
#define   HANDLES             0x40      /* open file handles         */

#define   CH_TX_SIZE          0x498
#define   CH_RX_SIZE          0x414
#define   MAILBOX_SIZE        0x138
#define   HANDLE_SIZE         0x90

#define   CH_TX_BASE          0x2C78
#define   CH_RX_BASE          0x5F00
#define   MAILBOX_BASE        0x8BDC
#define   HANDLE_BASE         0x0878

#define   CH_READ_TABLE       0x0820    /* 11 function pointers      */
#define   CH_WRITE_TABLE      0x084C    /* 11 function pointers      */

#define   COM_BUFSIZE         0x400
#define   MAILBOX_DATASIZE    0xFA      /* 250 bytes                 */
#define   MAILBOX_NAME        0x32      /* 50 bytes                  */
#define   NAME_MAX_LEN        0x78

/*  Channel states, at +0x411 of the RX object.  */
#define   CH_STATE_IDLE       6
#define   CH_STATE_BUSY       7

/*  Mailbox states, at +0x0E of the mailbox object.  */
#define   MAILBOX_OPEN        0
#define   MAILBOX_READY       1
#define   MAILBOX_CLOSED      2

/*  Mailbox value types, at +0x10.  */
enum MailboxTypes
{
  MB_BYTE   = 0,
  MB_SHORT  = 1,
  MB_INT    = 2,
  MB_FLOAT  = 3,
  MB_STRING = 4,
  MB_HANDLE = 5
};

/*  Dispatch codes handed back to the VM.  */
#define   DISPATCH_OK         0x8000
#define   DISPATCH_BUSY       0x100
#define   DISPATCH_WAIT       0x1000


/* ------------------------------------------------------------------ */
/*  COM_INSTANCE                                                       */
/*                                                                     */
/*  One global, 0xB0EC bytes.  The layout is the one the code indexes: */
/*  the field comments give the absolute offset.                       */
/* ------------------------------------------------------------------ */

/*  One of the eleven channel objects, 0x498 bytes.  [sym: ComInstance
 *  + 0x2C78 + n*0x498]
 *
 *  The upper half doubles as the download state machine: a file, a
 *  directory listing or a chunk of raw data is read into the same
 *  buffer and pushed out frame by frame.
 */
typedef struct
{
  unsigned short  Length;        /* +0x000  bytes used in the frame   */
  unsigned short  Sequence;      /* +0x002  frame counter             */
  unsigned char   Command;       /* +0x004  frame type                */
  unsigned char   Payload[0x3FB];/* +0x005                            */
  unsigned int    DownloadTotal; /* +0x400  bytes to send in total    */
  unsigned int    FrameLength;   /* +0x404  length of the next frame  */
  unsigned int    DownloadSent;  /* +0x408  bytes already sent        */
  unsigned int    BufferSize;    /* +0x40C  0x400                     */
  void           *Handle;        /* +0x410  COM_HANDLE of the source  */
  unsigned char   HandleIndex;   /* +0x414                            */
  unsigned char   Pad415;
  unsigned char   DownloadMode;  /* +0x416  1 file, 2 raw, 3 listing  */
  unsigned char   DownloadPhase; /* +0x417                            */
  unsigned char   InFlight;      /* +0x418  frame waiting for the ack */
  unsigned char   Pad419[3];
  void           *Dir;           /* +0x41C  directory being listed    */
  char            Path[0x78];    /* +0x420  target path of the downl. */
} COM_CHANNEL_TX;

/*  The receive side of one channel, 0x414 bytes.  [sym: ComInstance +
 *  0x5F00 + n*0x414]
 *
 *  The upper half mirrors the transmit side but the offsets differ by
 *  one word: the receive path keeps the amount still to consume and the
 *  amount already consumed, the transmit path keeps the total, the
 *  frame length and the amount already sent.
 */
typedef struct
{
  unsigned short  Length;        /* +0x000                            */
  unsigned short  Sequence;      /* +0x002                            */
  unsigned char   Command;       /* +0x004                            */
  unsigned char   Payload[0x3FB];/* +0x005                            */
  unsigned int    WritePos;      /* +0x400  bytes still to consume    */
  unsigned int    DonePos;       /* +0x404  bytes consumed            */
  unsigned int    DownloadTotal; /* +0x408                            */
  void           *Handle;        /* +0x40C  COM_HANDLE in use         */
  unsigned char   HandleIndex;   /* +0x410                            */
  unsigned char   State;         /* +0x411  6 idle, 7 busy            */
  unsigned char   Pad412[4];
  unsigned char   DownloadMode;  /* +0x416                            */
  unsigned char   Pad417;
  unsigned char   InFlight;      /* +0x418                            */
  unsigned char   Pad419[3];
} COM_CHANNEL_RX;

/*  One bytecode mailbox, 0x138 bytes.  [sym: ComInstance + 0x8BDC +
 *  n*0x138]
 */
typedef struct
{
  unsigned char   Name[MAILBOX_NAME];  /* +0x000                     */
  unsigned char   Pad032[0x00];        /* name is at +0x000 here;    */
} COM_MAILBOX_HEAD;

/*  The mailbox as the code addresses it.  The name starts at +0x00 of
 *  the mailbox object, the state at +0x0E.
 */
typedef struct
{
  char            Name[0x32];    /* +0x00  up to 50 chars             */
  unsigned char   Pad32[0x0C];
  unsigned char   State;         /* +0x0E  0 open, 1 ready, 2 closed  */
  unsigned char   Type;          /* +0x0F  MailboxTypes               */
  unsigned char   ValueType;     /* +0x10  MailboxTypes of the data   */
  unsigned char   Pad11[1];
  unsigned short  DataSize;      /* +0x12  size for string/handle     */
  unsigned short  ReadIndex;     /* +0x14                             */
  unsigned short  WriteIndex;    /* +0x16                             */
  unsigned char   Data[MAILBOX_DATASIZE];  /* +0x18                   */
  unsigned char   Pad112[0x26];
} COM_MAILBOX;

/*  One open file handle, 0x90 bytes.  [sym: ComInstance + 0x878 +
 *  n*0x90]
 */
typedef struct
{
  char            Path[0x78];    /* +0x00  file or directory name     */
  char          **Names;         /* +0x78  directory listing          */
  unsigned int    Total;         /* +0x7C  bytes to send              */
  int             File;          /* +0x80  fd, -1 when closed         */
  unsigned int    NameOffset;    /* +0x84  offset inside Names[..]    */
  unsigned int    Sent;          /* +0x88  bytes already sent         */
  unsigned short  Pad8C;
  unsigned short  Pad8E;
} COM_HANDLE;

typedef struct
{
  /*  +0x000  USB frame, filled by cComDirectCommand  */
  unsigned char   UsbMagic[4];   /* "lego"                            */
  unsigned short  UsbLength;     /* +0x004                            */
  unsigned char   UsbPad06[2];
  unsigned short  UsbId;         /* +0x008  0x006E                    */
  unsigned short  UsbSeq;        /* +0x00A                            */
  unsigned short  UsbPayload;    /* +0x00C                            */
  unsigned short  UsbPad0E;
  unsigned int    UsbType;       /* +0x010  1                         */
  unsigned int    UsbDataLen;    /* +0x014                            */
  unsigned int    UsbReplyLen;   /* +0x018  0x1C                      */
  unsigned short  UsbCounter;    /* +0x01C                            */
  unsigned short  UsbCounter2;   /* +0x01E                            */
  unsigned int    UsbPort;       /* +0x020                            */
  unsigned char   UsbData[0x1E4];/* +0x024                            */

  /*  +0x208  read function pointers, one per channel  */
  int           (*Read[CHANNELS])(void *Buffer, unsigned short MaxLen);

  /*  +0x234 .. +0x81D  unused  */
  unsigned char   Pad234[0x5E9];

  /*  +0x81D  result of the last direct command  */
  unsigned char   DirectResult;

  /*  +0x24C  write function pointers  */
  int           (*Write[CHANNELS])(void *Buffer);

  /*  +0x278 .. +0x878  unused gap  */
  unsigned char   Pad278[0x600];

  /*  +0x878  open file handles  */
  COM_HANDLE      Handle[HANDLES];

  /*  +0x2C78  transmit channels  */
  COM_CHANNEL_TX  Tx[CHANNELS];

  /*  +0x5F00  receive channels  */
  COM_CHANNEL_RX  Rx[CHANNELS];

  /*  +0x8BDC  mailboxes  */
  COM_MAILBOX     Mailbox[MAILBOXES];

  /*  +0xB070  global state  */
  unsigned char   Running;       /* +0xB070  1 while cComUpdate runs  */
  unsigned char   DownloadBusy;  /* +0xB071  0 idle, 1 busy, 2 error  */
  unsigned char   ActiveChannel; /* +0xB072  channel being served    */
  unsigned char   Pending;       /* +0xB073  bitmask of the op       */
  char            BrickName[NAME_MAX_LEN];   /* +0xB074              */
} COM_INSTANCE;

COM_INSTANCE  ComInstance;                 /* [sym] */

/*  USB transport.  [sym]  */
int           ComUsbFile = -1;             /* +0xB06C of ComInstance */
unsigned int  UsbConUpdate = 0;            /* [sym] */
unsigned char cComUsbDeviceConnected = 0;  /* [sym] */

/*  The brick name as the user set it.  [sym: 0x62F84]  */
char          cComBrickName[NAME_MAX_LEN];


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

int   cComReadBuffer(unsigned char *Buffer, unsigned short MaxLen);
int   cComWriteBuffer(void *Buffer);

int   cBtReadCh0(void *Buffer, unsigned short MaxLen);
int   cBtReadCh1(void *Buffer, unsigned short MaxLen);
int   cBtReadCh2(void *Buffer, unsigned short MaxLen);
int   cBtReadCh3(void *Buffer, unsigned short MaxLen);
int   cBtReadCh4(void *Buffer, unsigned short MaxLen);
int   cBtReadCh5(void *Buffer, unsigned short MaxLen);
int   cBtReadCh6(void *Buffer, unsigned short MaxLen);
int   cBtReadCh7(void *Buffer, unsigned short MaxLen);
int   cWiFiReadTcp(void *Buffer, unsigned short MaxLen);

int   cBtDevWriteBuf(void *Buffer);
int   cBtDevWriteBuf1(void *Buffer);
int   cBtDevWriteBuf2(void *Buffer);
int   cBtDevWriteBuf3(void *Buffer);
int   cBtDevWriteBuf4(void *Buffer);
int   cBtDevWriteBuf5(void *Buffer);
int   cBtDevWriteBuf6(void *Buffer);
int   cBtDevWriteBuf7(void *Buffer);
int   cWiFiWriteTcp(void *Buffer);

void  cComUpdate(void);
void  cComTxUpdate(unsigned char Channel);
unsigned char cComDirectCommand(unsigned char *Rx, unsigned char *Tx);
void  cComSystemCommand(unsigned short *Rx, unsigned short *Tx);
void  cComSystemReply(unsigned short *Rx, COM_CHANNEL_RX *Ch);
void  cComSystemReplyError(unsigned short *Rx, COM_CHANNEL_RX *Ch);
void  cComCreateBeginDl(COM_CHANNEL_RX *Ch, char *Name);
void  cComCreateContinueDl(unsigned short *Rx, COM_CHANNEL_RX *Ch);
int   cComGetNxtFile(DIR *Dir, char *Name);
void  cComCloseFileHandle(int *File);
unsigned char cComFreeHandle(char Handle);
int   cComGetHandle(char *Path);
unsigned char cComCheckForSpace(char *Path, unsigned int Size);

void  cDaisyInit(void);
void  cDaisyControl(void);
void  cDaisyCmd(void);
int   cDaisySetDeviceInfo(unsigned char Index, unsigned char *Info);
int   cDaisyGetDeviceInfo(int Index, unsigned int Info);
int   cDaisySetDeviceType(int Index, int Type, int Mode, int Value);
int   cDaisyGetDownstreamData(unsigned char Index, unsigned char Type, unsigned char Mode, unsigned char *A, unsigned char *B, unsigned char *C);
char  cDaisyGetUsbUpStreamSpeed(void);
void  cDaisySetOwnLayer(unsigned char Layer);
unsigned int cDaisyGetOwnLayer(void);
void  cDaisySetBusyFlags(unsigned int Layer, unsigned char Index, char Flags);
int   cDaisyChained(void);
void  SetDaisyPushCounter(int Value);
void  DaisyZeroTheBuffers(void);
int   cDaisyCreateSpeedInfo(void);
int   cDaisyGetMaxPacketSize(void *Device);
void  cDaisySetTimeout(int Ms);
void  cDaisyOpen(void);
int   cDaisyWriteUnlockToSlave(void);
int   cDaisyWriteDone(void);
void  cDaisyStartReadUnlockAnswer(void);
int   cDaisyUnlockOk(void);
void  SetSlaveUnlocked(int Value);
int   GetUnlocked(void);
void  cDaisyFlagFail(int Layer, int Sensor);
void  cDaisyFlagDisconnected(int Layer);
void  cDaisyPollFromDownStream(void);
int   cDaisyCheckForAttachedSlave(void);
unsigned int GetTimeUS(void);
void  cDaisyResetBusyTiming(void);
void  cDaisySetupMagicCookies(unsigned int Length, char Layer, unsigned char Flags);
void  cDaisyFlagBusy(int Layer, int Sensor);
void  SetUnlocked(int Value);
unsigned short cDaisyReplyNumber(void);
unsigned char cMotorGetBusyFlags(void);
int   cInputGetDeviceData(int Layer, int Sensor, int Mask,
                          int A, int B, int C);
void  cInputStartTypeDataUpload(void);
void  cInputSetChainedDeviceType(int Layer, int Type, int Mode, int Value);
void  cDaisyIncrementMasterCookie(int Index);
int   md5_file(char *Path, int Flags, unsigned char *Digest);
int   cMemoryCheckOpenWrite(char *Path);
void  SetUiUpdate(void);
int   cBtSetTrustedDev(char *Name, char *Id, int Length);
int   cBtSetBundleId(char *Id);
int   cBtSetBundleSeedId(char *Id);
int   I2cReadCts(void);
int   I2cReadStatus(unsigned char *Status);
void  I2cSetPIC_EN(void);
void  I2cClearPIC_EN(void);
void  I2cSetPIC_RST(void);
void  I2cClearPIC_RST(void);
void  DecodeMode1(int Channel);
int   cBtI2cBufReady(void);
void  cBtI2cToBtBuf(unsigned char *Data, unsigned short Length);
void  cBtDiscChNo(int Channel);
void  LogErrorNumber(int Number);
void  cDaisyAsyncWriteCallBack(void *Transfer);
void  cDaisyAsyncReadCallBack(void *Transfer);

/*  Settings, see cComSet().  */
int   BtSetOnOff(char On);
int   BtSetVisibility(char Visible);
int   BtStopScan(void);
int   BtStartScan(void);
int   BtSetPin(char *Pin);
int   BtSetPasskey(unsigned char Passkey);
int   BtSetMode2(char Mode);
int   BtSetName(char *Name, int Length);
int   cBtDisconnect(char *Name);
int   cBtConnect(char *Name);
int   cWiFiTurnOn(void);
int   cWiFiTurnOff(void);
int   cWiFiScanForAPs(void);
int   cWiFiMakePsk(char *Name, char *Passphrase, int Index);
int   cWiFiConnectToAp(int Index);
int   cWiFiMoveUpInList(int Index);
int   cWiFiMoveDownInList(int Index);
unsigned char cWiFiGetApListSize(void);
void  cWiFiIncApListSize(void);
void  cWiFiSetName(char *Name, unsigned char Index);
void  cWiFiSetEncryptToNone(unsigned char Index);
void  cWiFiSetEncryptToWpa2(unsigned char Index);
int   ValidateString(char *Text, int AllowSpace);

/*  Queries, see cComGet().  */
int   BtGetOnOff(unsigned char *On);
int   BtGetVisibility(void);
int   BtGetMode2(unsigned char *Mode);
unsigned char cBtGetNoOfSearchListEntries(void);
unsigned char cBtGetNoOfDevListEntries(void);
unsigned char cBtGetNoOfConnListEntries(void);
int   cBtGetSearchListEntry(char Index, unsigned char *Pair,
                            unsigned char *Type, unsigned char *Connected,
                            char *Name, int MaxLen);
int   cBtGetDevListEntry(char Index, unsigned char *Pair,
                         unsigned char *Type, char *Name, int MaxLen);
int   cBtGetConnListEntry(char Index, char *Name, int MaxLen,
                          unsigned char *Connected);
int   cBtGetId(char *Id, int MaxLen);
int   cBtGetIncoming(char *Name, unsigned char *Pair, int MaxLen);
char  cWiFiGetStatus(void);
int   cWiFiKnownDongleAttached(void);
void  cWiFiGetMyMacAddr(char *Address);
int   cWiFiGetName(char *Name, int Index, int MaxLen);
int   GetDaisyPushCounter(void);
void  ResetDaisyPushCounter(void);
void  DecrementDaisyPushCounter(void);
short cDaisyData(unsigned char **Buffer);
void  cDaisyPrepareNext(void);
void  cDaisyPushUpStream(void);
int   cComGetNameFromScandirList(void *Entry, void *Buffer,
                                 unsigned int *Length, void *Tail);

void  BtInit(char *Name);
void  BtExit(void);
void  BtUpdate(void);
int   cBtGetStatus(void);
char  cBtGetEvent(void);
char  cBtGetHciBusyFlag(void);
unsigned char cBtGetChNo(char *Name, char *Channels);
void  cBtDeleteFavourItem(char *Name);

void  cWiFiInit(void);
void  cWiFiExit(void);
void  cWiFiControl(void);
int   cWiFiGetOnStatus(void);
unsigned char cWiFiGetFlags(int Index);
int   cWiFiGetIpAddr(void *Address);
int   cWiFiGetIndexFromName(char *Name, unsigned char *Index);
void  cWiFiDeleteAsKnown(unsigned char Index);

void  ResetDelayCounter(unsigned char Mask);
void  cMotorSetBusyFlags(unsigned char Mask);
int   cMemoryGetPointer(short ProgramId, short Handle, void **Pointer);
int   cMemoryCheckFilename(char *Name, int A, int B, int C);
void  cMemoryGetUsage(void *A, unsigned int *Free, int Units);
char  CheckSdcard(void *A, void *B, unsigned int *Free, int Units);
char  CheckUsbstick(void *A, void *B, unsigned int *Free, int Units);


/* ------------------------------------------------------------------ */
/*  Mailboxes                                                          */
/* ------------------------------------------------------------------ */

/*  Open mailbox <name> of <type>.  The slot must still be in the closed
 *  state; opening clears the buffer and resets both indices.
 */
void cComOpenMailBox(void)
{
  unsigned int    Status = DISPATCH_OK;
  char           *Slot;
  char           *Name;
  unsigned char  *Type;
  unsigned char   ValueType;

  Slot      = (char *)PrimParPointer();
  Name      = (char *)PrimParPointer();
  Type      = (unsigned char *)PrimParPointer();
  ValueType = *Type;

  PrimParPointer();                 /* max size, unused by the 1.10E code */
  PrimParPointer();                 /* reserved                           */

  if (ComInstance.Mailbox[(unsigned char)*Slot].State != MAILBOX_CLOSED)
  {
    snprintf(ComInstance.Mailbox[(unsigned char)*Slot].Name,
             MAILBOX_NAME, "%s", Name);

    memset(ComInstance.Mailbox[(unsigned char)*Slot].Data,
           0, MAILBOX_DATASIZE);

    ComInstance.Mailbox[(unsigned char)*Slot].ValueType = ValueType;
    ComInstance.Mailbox[(unsigned char)*Slot].State     = MAILBOX_OPEN;

    ComInstance.Mailbox[(unsigned char)*Slot].ReadIndex  = 0;
    ComInstance.Mailbox[(unsigned char)*Slot].WriteIndex = 0;

    Status = DISPATCH_BUSY;
  }

  SetDispatchStatus(Status);
}


/*  Find the mailbox called <Name>.  Returns 1 and the slot number when
 *  found.
 */
bool cComFindMailbox(char *Name, unsigned char *Slot)
{
  unsigned char  Index;

  for (Index = 0;
       (strcmp(Name, ComInstance.Mailbox[Index].Name) != 0) &&
       (Index < MAILBOXES);
       Index++)
  {
  }

  if (Index < MAILBOXES)
  {
    *Slot = Index;
  }

  return Index < MAILBOXES;
}


/*  Close a mailbox: the slot stays allocated but reads and writes are
 *  refused from now on.
 */
void cComCloseMailBox(void)
{
  char  *Slot = (char *)PrimParPointer();

  ComInstance.Mailbox[(unsigned char)*Slot].State = MAILBOX_CLOSED;

  SetDispatchStatus(DISPATCH_BUSY);
}


/*  Write <count> values of the mailbox's value type into the mailbox.
 *  This is the bytecode "mailbox write" that any program uses to send
 *  data to another program on the same brick.
 */
void cComWriteMailBox(void)
{
  unsigned int    Status = DISPATCH_OK;
  unsigned short  Total = 0;
  unsigned int    Queue;
  unsigned char  *SlotPtr;
  unsigned char   Slot;
  unsigned char  *NamePtr;
  char           *Name;
  unsigned char  *TypePtr;
  unsigned char   Type;
  char           *CountPtr;
  unsigned char   Count;
  unsigned char   i;
  unsigned char   Channel;
  unsigned char   ChannelCount;
  unsigned char   Channels[8];
  unsigned char   Data[MAILBOX_DATASIZE];
  unsigned int    Handle;
  unsigned short  HandleIndex;
  short           ProgramId;
  void           *Pointer;
  unsigned short  *Length;
  unsigned char  *Dst;
  unsigned char   Value[4];

  SlotPtr  = (unsigned char *)PrimParPointer();   /* mailbox number   */
  Slot     = *SlotPtr;
  NamePtr  = (unsigned char *)PrimParPointer();   /* name             */
  Name     = (char *)NamePtr;
  TypePtr  = (unsigned char *)PrimParPointer();   /* value type       */
  Type     = *TypePtr;
  CountPtr = (char *)PrimParPointer();            /* number of values */
  Count    = *CountPtr;

  for (i = 0; i < Count; i++)
  {
    switch (Type)
    {
      case MB_BYTE:
        Data[i] = *(unsigned char *)PrimParPointer();
        Total += 1;
        break;

      case MB_SHORT:
        *(unsigned short *)(Data + i * 2) = *(unsigned short *)PrimParPointer();
        Total += 2;
        break;

      case MB_INT:
      case MB_FLOAT:
        *(unsigned int *)(Data + i * 4) = *(unsigned int *)PrimParPointer();
        Total += 4;
        break;

      case MB_STRING:
        Handle = PrimParPointer();
        Total  = (unsigned short)snprintf((char *)Data, MAILBOX_DATASIZE,
                                          "%s", (char *)Handle) + 1;
        break;

      case MB_HANDLE:
        ProgramId   = CurrentProgramId();
        HandleIndex = *(short *)PrimParPointer();

        if (cMemoryGetPointer(ProgramId, (short)HandleIndex, &Pointer) == 0)
        {
          Length = (unsigned short *)Pointer;
          Total  = *Length;
        }
        else
        {
          Total = 0;
        }

        if (Total > MAILBOX_DATASIZE)
        {
          Total = MAILBOX_DATASIZE;
        }

        /*  The handle header is three words, the data follows it.  */
        memcpy(Data, (unsigned char *)Pointer + 0xC, Total);
        break;
    }
  }

  /*  Deliver to every channel this program is attached to.  */
  ChannelCount = cBtGetChNo(Name, (char *)Channels);

  for (i = 0; i < ChannelCount; i++)
  {
    COM_CHANNEL_TX  *Ch;
    unsigned short  *Len;

    Channel = Channels[i] + 2;
    Ch      = &ComInstance.Tx[Channel];

    if ((Ch->InFlight != 0) || (Ch->Busy != 0))
    {
      continue;
    }

    Ch->Length   = 5;
    Ch->Sequence = 1;
    Ch->Command  = 0x81;                    /* mailbox write           */
    Ch->Payload[0] = 0x9E;                  /* ... to this brick       */

    Ch->Payload[1] = (unsigned char)strlen(Name) + 1;
    snprintf((char *)&Ch->Payload[2], Ch->Payload[1], "%s", Name);

    Ch->Length += Ch->Payload[1];

    Dst = (unsigned char *)&Ch->Payload[Ch->Length - 5 + 3];
    Dst[0] = (unsigned char)Total;
    Dst[1] = (unsigned char)(Total >> 8);
    memcpy(Dst + 2, Data, Total);

    Ch->Length += Total + 2;
    Ch->FrameLength = Ch->Length + 2;
    Ch->InFlight    = 1;

    (void)Len;
  }

  SetDispatchStatus(DISPATCH_BUSY);
}


/*  Read <count> values out of a mailbox into the bytecode's variables.  */
void cComReadMailBox(void)
{
  unsigned char  *SlotPtr;
  unsigned char   Slot;
  unsigned char  *CountPtr;
  unsigned char   Count;
  unsigned char   i;
  COM_MAILBOX    *Mb;
  unsigned char   Type;

  SlotPtr  = (unsigned char *)PrimParPointer();
  Slot     = *SlotPtr;

  PrimParPointer();                 /* reserved */

  CountPtr = (unsigned char *)PrimParPointer();
  Count    = *CountPtr;

  Mb = &ComInstance.Mailbox[Slot];

  if (Mb->State != MAILBOX_CLOSED)
  {
    for (i = 0; i < Count; i++)
    {
      switch (Mb->ValueType)
      {
        case MB_BYTE:
          *(unsigned char *)PrimParPointer() = Mb->Data[i];
          break;

        case MB_SHORT:
          *(unsigned short *)PrimParPointer() =
              *(unsigned short *)(Mb->Data + i * 2);
          break;

        case MB_INT:
        case MB_FLOAT:
          *(unsigned int *)PrimParPointer() =
              *(unsigned int *)(Mb->Data + i * 4);
          break;

        case MB_STRING:
        {
          char  *Dst = (char *)PrimParPointer();

          if (Mb->DataSize != 0)
          {
            Dst = (char *)VmMemoryResize(CurrentProgramId(), Mb->DataSize);
          }

          if (Dst != NULL)
          {
            snprintf(Dst, MAILBOX_DATASIZE, "%s", (char *)Mb->Data);
          }
          break;
        }

        case MB_HANDLE:
        {
          short  Handle = *(short *)PrimParPointer();
          void  *Dst    = NULL;
          Type = Mb->ValueType;

          if (Mb->DataSize != 0)
          {
            Dst = (void *)VmMemoryResize(Handle, Mb->DataSize);
          }

          if (Dst != NULL)
          {
            memcpy(Dst, Mb->Data + i, Mb->DataSize);
          }

          Mb->DataSize = 0;
          break;
        }
      }
    }

    if (Mb->WriteIndex != Mb->ReadIndex)
    {
      Mb->ReadIndex++;
    }
  }

  SetDispatchStatus(DISPATCH_BUSY);
}


/*  Returns 1 when the mailbox is empty.  */
void cComTestMailBox(void)
{
  char   *SlotPtr = (char *)PrimParPointer();
  short   Write   = ComInstance.Mailbox[(unsigned char)*SlotPtr].WriteIndex;
  short   Read    = ComInstance.Mailbox[(unsigned char)*SlotPtr].ReadIndex;
  bool   *Result  = (bool *)PrimParPointer();

  *Result = (Write == Read);

  SetDispatchStatus(DISPATCH_BUSY);
}


/*  Block until the mailbox has data: the VM re-runs the instruction
 *  until the indices differ.
 */
void cComReadyMailBox(void)
{
  unsigned int  Status = DISPATCH_BUSY;
  int           Ip     = GetObjectIp();
  char         *SlotPtr = (char *)PrimParPointer();
  unsigned char Slot    = (unsigned char)*SlotPtr;

  if (ComInstance.Mailbox[Slot].WriteIndex ==
      ComInstance.Mailbox[Slot].ReadIndex)
  {
    Status = DISPATCH_WAIT;
  }

  if (Status == DISPATCH_WAIT)
  {
    SetObjectIp(Ip - 1);
  }

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  USB transport                                                      */
/* ------------------------------------------------------------------ */

/*  Tell the OMAP USB controller to act as a peripheral.  */
void cComSetMusbHdrcMode(void)
{
  char  Command[64];

  memcpy(Command, "echo otg > /sys/devices/platform/musb_hdrc/mode", 0x30);
  system(Command);
}


/*  1 when the cable is plugged and the controller switched to
 *  peripheral mode.
 */
unsigned char cComCheckUsbCable(void)
{
  unsigned char  Connected = 0;
  char           Mode[21];
  FILE          *File;

  File = fopen("/sys/devices/platform/musb_hdrc/mode", "r");

  if (File != NULL)
  {
    fread(Mode, 0x14, 1, File);
    fclose(File);
  }

  if (strstr(Mode, "b_peripheral") != NULL)
  {
    Connected = 1;
  }

  return Connected;
}


/*  Non-blocking read of one USB frame.  */
unsigned short cComReadBuffer(unsigned char *Buffer, unsigned short MaxLen)
{
  unsigned short  Got = 0;
  fd_set          Set;
  struct timeval  Timeout;
  unsigned int    i;
  int             Result;

  Timeout.tv_sec  = 0;
  Timeout.tv_usec = 0;

  for (i = 0; i < 0x20; i++)
  {
    Set.fds_bits[i] = 0;
  }

  Set.fds_bits[ComUsbFile >> 5] |= 1 << (ComUsbFile & 0x1F);

  Result = select(ComUsbFile + 1, &Set, NULL, NULL, &Timeout);

  if (Result != 0)
  {
    Got = (unsigned short)read(ComUsbFile, Buffer, MaxLen);
  }

  return Got;
}


/*  One USB frame out.  64 bytes at full speed, 1024 at high speed - the
 *  daisy chain reports which one is in use.
 */
unsigned short cComWriteBuffer(void *Buffer)
{
  unsigned short  Written;

  if (cDaisyGetUsbUpStreamSpeed() == 0)
  {
    Written = (unsigned short)write(ComUsbFile, Buffer, 0x40);
  }
  else
  {
    Written = (unsigned short)write(ComUsbFile, Buffer, 0x400);
  }

  return Written;
}


char cComGetUsbStatus(void)
{
  return (int)cComUsbDeviceConnected;
}


/* ------------------------------------------------------------------ */
/*  File handles                                                       */
/* ------------------------------------------------------------------ */

void cComCloseFileHandle(int *File)
{
  if (*File > 2)
  {
    close(*File);
    *File = -1;
  }
}


unsigned char cComFreeHandle(char Handle)
{
  unsigned char  Freed = 0;

  if ((ComInstance.Handle[(unsigned char)Handle].Path[0] != 0) &&
      (Handle >= 0) && (Handle < HANDLES))
  {
    ComInstance.Handle[(unsigned char)Handle].Path[0] = 0;
    Freed = 1;
  }

  return Freed;
}


char cComGetHandle(char *Path)
{
  char   Index;
  int    Result;

  for (Index = 0;
       (ComInstance.Handle[(unsigned char)Index].Path[0] != 0) &&
       (Index < HANDLES);
       Index++)
  {
  }

  if (Index < HANDLES)
  {
    if (cMemoryCheckFilename(Path, 0, 0, 0) == 0)
    {
      strcpy(ComInstance.Handle[(unsigned char)Index].Path, Path);
    }
    else
    {
      Index = -1;
    }
  }
  else
  {
    Index = -1;
  }

  return (int)Index;
}


/*  Next regular file in a directory listing; closes the directory at the
 *  end.
 */
bool cComGetNxtFile(DIR *Dir, char *Name)
{
  struct dirent  *Entry;

  Entry = readdir(Dir);

  while ((Entry != NULL) && (Entry->d_type != DT_REG))
  {
    Entry = readdir(Dir);
  }

  if (Entry == NULL)
  {
    closedir(Dir);
  }
  else
  {
    snprintf(Name, 0x34, "%s", Entry->d_name);
  }

  return Entry != NULL;
}


/*  Refuse a download when the target volume has less than Size bytes
 *  free.  Returns 0 when there is room.
 */
unsigned char cComCheckForSpace(char *Path, unsigned int Size)
{
  unsigned char   Result = 2;
  unsigned int    Blocks;
  unsigned int    Free;
  unsigned char   Scratch[7];

  if ((Size & 0x3FF) == 0)
  {
    Blocks = Size >> 10;
  }
  else
  {
    Blocks = (Size >> 10) + 1;
  }

  if (strstr(Path, "../prjs/SD_Card") != NULL)
  {
    if ((CheckSdcard(Scratch, Scratch, &Free, 1) != 0) && (Blocks <= Free))
    {
      Result = 0;
    }
  }
  else if (strstr(Path, "../prjs/USB_Stick") != NULL)
  {
    if ((CheckUsbstick(Scratch, Scratch, &Free, 1) != 0) && (Blocks <= Free))
    {
      Result = 0;
    }
  }
  else
  {
    cMemoryGetUsage(Scratch, &Free, 1);

    if (Blocks <= Free)
    {
      Result = 0;
    }
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  Bytecode commands                                                  */
/* ------------------------------------------------------------------ */

/*  Build one USB frame from a direct command and hand it to the host.
 *  The frame is the "lego" message the PC software understands.
 */
unsigned char cComDirectCommand(unsigned char *Rx, unsigned char *Tx)
{
  unsigned char   Sent = 0;
  unsigned short  Length;
  unsigned short  Header;
  unsigned short  PayloadLen;
  unsigned short  Type;
  unsigned short  DataLen;

  ComInstance.Running = 0;

  Length  = *Rx;
  Header  = (unsigned short)((unsigned char *)Rx + 5 - (unsigned char *)Rx);

  *Tx      = 3;
  Tx[1]    = Rx[1];
  *(unsigned char *)(Tx + 2) = 4;

  if ((Header < Length) && ((unsigned int)Length - Header < 0x3FE))
  {
    DataLen = *(unsigned short *)((unsigned char *)Rx + 5);
    Type    = DataLen & 0x3FF;
    PayloadLen = DataLen >> 10;

    if ((PayloadLen < 0x41) && (Type < 0x3FE))
    {
      ComInstance.UsbMagic[0] = 'l';
      ComInstance.UsbMagic[1] = 'e';
      ComInstance.UsbMagic[2] = 'g';
      ComInstance.UsbMagic[3] = 'o';

      ComInstance.UsbId       = 0x6E;
      ComInstance.UsbType     = 1;
      ComInstance.UsbPayload  = Type;
      ComInstance.UsbReplyLen = 0x1C;
      ComInstance.UsbCounter  = 0;
      ComInstance.UsbCounter2 = 0;
      ComInstance.UsbPort     = PayloadLen;

      memcpy(ComInstance.UsbData,
             (unsigned char *)Rx + 7,
             (unsigned short)(Length - Header));

      Length = (Length - Header) + 0x1C;
      *((unsigned char *)&ComInstance + Length) = 10;
      ComInstance.UsbLength = Length;

      Sent = 1;
    }
  }

  return Sent;
}


/*  Bytecode "COM READ": hand the last direct-command reply to the VM.  */
void cComRead(void)
{
  unsigned char  *Mode = (unsigned char *)PrimParPointer();

  if (*Mode == 0x0E)
  {
    unsigned char  Pending;

    PrimParPointer();

    Pending = ComInstance.Pending;
    ComInstance.Pending = 0;

    *(unsigned int *)PrimParPointer() = (unsigned int)&ComInstance;
    *(unsigned int *)PrimParPointer() = 0x58330;

    *(unsigned char *)PrimParPointer() = Pending;
  }
}


/*  Bytecode "COM WRITE": send a buffer out on the channel that is
 *  currently being served.
 */
void cComWrite(void)
{
  unsigned char  *Mode = (unsigned char *)PrimParPointer();

  if (*Mode == 0x0E)
  {
    int             Handle;
    void           *Source;
    unsigned char  *FlagPtr;
    unsigned char   Flag;
    COM_CHANNEL_TX *Ch;
    unsigned char   Channel;

    ComInstance.Running = 1;

    Handle  = *(int *)PrimParPointer();
    Source  = *(void **)PrimParPointer();
    FlagPtr = (unsigned char *)PrimParPointer();
    Flag    = *FlagPtr;

    if ((ComInstance.Pending & 1) != 0)
    {
      Channel = ComInstance.ActiveChannel;
      Ch      = &ComInstance.Tx[Channel];

      Ch->Length += (unsigned short)*(unsigned int *)(Handle + 0x0C);

      if (Flag == 0)
      {
        Ch->Command = 2;
      }
      else
      {
        Ch->Command = 4;
      }

      memcpy(Ch->Payload, Source, *(size_t *)(Handle + 0x0C));

      Ch->InFlight    = 1;
      Ch->FrameLength = Ch->Length + 2;
    }

    ComInstance.Pending = 0;
  }
}


/*  Wait for a channel to become free, or for a download to finish.  */
void cComReady(void)
{
  unsigned int  Status = DISPATCH_BUSY;
  int           Ip     = GetObjectIp();
  unsigned char *NamePtr = (unsigned char *)PrimParPointer();
  char          *Name    = (char *)NamePtr;
  char          *ChPtr   = (char *)PrimParPointer();
  char           Channel;
  char           Busy;
  unsigned char  Count;
  unsigned char  Channels[9];

  if (*ChPtr == 0)
  {
    if (ComInstance.DownloadBusy == 0)
    {
      Busy = cBtGetHciBusyFlag();
    }
    else
    {
      Busy = ComInstance.DownloadBusy;
    }

    if (Busy == 1)
    {
      Status = DISPATCH_WAIT;
    }
  }
  else
  {
    Count = cBtGetChNo(ChPtr, (char *)(Channels + 1));

    if ((Count != 0) &&
        (ComInstance.Tx[Channels[Count] + 2].InFlight == 1))
    {
      Status = DISPATCH_WAIT;
    }
  }

  if (Status == DISPATCH_WAIT)
  {
    SetObjectIp(Ip - 1);
  }

  SetDispatchStatus(Status);
}


/*  Non-blocking variant of cComReady: writes the busy flag into a
 *  variable instead of blocking.
 */
void cComTest(void)
{
  unsigned int   Status = DISPATCH_OK;
  unsigned char  Busy   = 0;
  unsigned char *NamePtr = (unsigned char *)PrimParPointer();
  char          *Name    = (char *)NamePtr;
  char          *ChPtr   = (char *)PrimParPointer();
  unsigned char  Count;
  unsigned char  Channels[8];

  if (*ChPtr == 0)
  {
    if (ComInstance.DownloadBusy == 0)
    {
      Busy = (cBtGetHciBusyFlag() == 1);
    }
    else
    {
      Busy = (ComInstance.DownloadBusy == 1);
    }
  }
  else
  {
    Count = cBtGetChNo(ChPtr, (char *)Channels);

    if ((Count != 0) &&
        (ComInstance.Tx[Channels[Count - 1] + 2].InFlight == 1))
    {
      Busy = 1;
    }
  }

  *(unsigned char *)PrimParPointer() = Busy;

  SetDispatchStatus(DISPATCH_BUSY);
}


/*  Bytecode "COM REMOVE": forget a paired device or a known access
 *  point.
 */
void cComRemove(void)
{
  char          *KindPtr = (char *)PrimParPointer();
  char           Kind    = *KindPtr;
  char          *Name    = (char *)PrimParPointer();
  unsigned char  Index;

  if (Kind == 2)
  {
    cBtDeleteFavourItem(Name);
  }
  else if (Kind == 3)
  {
    cWiFiGetIndexFromName(Name, &Index);
    cWiFiDeleteAsKnown(Index);
  }
}


/* ------------------------------------------------------------------ */
/*  Channel housekeeping                                               */
/* ------------------------------------------------------------------ */

/*  Push whatever is queued on one channel and, when the channel is
 *  serving a download, refill the buffer from the file or directory it
 *  came from.
 *
 *  Channel 0 is special: when the brick is part of a daisy chain the
 *  frame has to travel up the ring first, and the push counter decides
 *  whether this brick may put it on the wire now.
 */
void cComTxUpdate(unsigned char Channel)
{
  COM_CHANNEL_TX *Ch = &ComInstance.Tx[Channel];
  void           *DaisyBuf;
  short           DaisyLen;

  if ((cDaisyChained() == 0) && (Channel == 0))
  {
    if (GetDaisyPushCounter() == 0x55)
    {
      /*  We are the master: send immediately.  */
      if ((Ch->InFlight != 0) &&
          (ComInstance.Write[0] != NULL) &&
          (ComInstance.Write[0](Ch, Ch->FrameLength & 0xFFFF) != 0))
      {
        Ch->InFlight = 0;
        ResetDaisyPushCounter();
      }
    }
    else if (GetDaisyPushCounter() == 0)
    {
      if (Ch->InFlight == 0)
      {
        ResetDaisyPushCounter();
      }
      else if ((ComInstance.Write[0] != NULL) &&
               (ComInstance.Write[0](Ch, Ch->FrameLength & 0xFFFF) != 0))
      {
        Ch->InFlight = 0;
        ResetDaisyPushCounter();
      }
    }
    else if (ComInstance.Write[0] != NULL)
    {
      /*  A frame from a brick further up the ring is waiting.  */
      DaisyLen = cDaisyData(&DaisyBuf);

      if ((DaisyLen != 0) &&
          (ComInstance.Write[0](DaisyBuf, DaisyLen) != 0))
      {
        DecrementDaisyPushCounter();
        cDaisyPushUpStream();
        cDaisyPrepareNext();
      }
    }
  }
  else if ((Ch->InFlight != 0) &&
           (ComInstance.Write[Channel] != NULL) &&
           (ComInstance.Write[Channel](Ch, Ch->FrameLength & 0xFFFF) != 0))
  {
    Ch->InFlight = 0;
  }

  if (Ch->InFlight != 0)
  {
    return;
  }

  switch (Ch->DownloadMode)
  {
    /*  Mode 2: read a fixed amount of raw data.  */
    case 2:
    {
      unsigned int  Wanted = Ch->DownloadTotal - Ch->DownloadSent;
      COM_HANDLE   *H      = (COM_HANDLE *)Ch->Handle;
      ssize_t       Got;

      if (Ch->BufferSize < Wanted)
      {
        Got = read(H->File, Ch, Ch->BufferSize);
        H->Sent        += Got;
        Ch->DownloadSent += Got;
        Ch->DownloadMode = 2;
      }
      else
      {
        Got = read(H->File, Ch, Wanted);
        H->Sent        += Got;
        Ch->DownloadSent += Got;

        if (Ch->DownloadTotal == Ch->DownloadSent)
        {
          Ch->DownloadMode = 0;
        }
      }

      if (Got != 0)
      {
        Ch->InFlight = 1;
      }
      break;
    }

    /*  Mode 3: send a directory listing, one name at a time.  */
    case 3:
    {
      COM_HANDLE   *H      = (COM_HANDLE *)Ch->Handle;
      unsigned int  Index  = H->File;
      unsigned int  Offset = 0;
      char          Buffer[0x78];
      unsigned int  Length;
      int           More = 1;
      unsigned int  Room;

      if (Ch->BufferSize < (Ch->DownloadTotal - Ch->DownloadSent))
      {
        Room = Ch->BufferSize;
        Ch->DownloadMode = 3;
      }
      else
      {
        Room = Ch->DownloadTotal - Ch->DownloadSent;
        Ch->DownloadMode = 0;
      }

      Ch->FrameLength = Room;

      if (H->NameOffset != 0)
      {
        cComGetNameFromScandirList(H->Names[Index], Buffer, &Length,
                                   Ch->Payload + 0x20);

        if (Room < (Length - H->NameOffset))
        {
          memcpy((char *)Ch + Offset, Buffer + H->NameOffset, Room);
          Offset += Room;
          H->File        = Index;
          H->NameOffset += Offset;
          More = 0;
        }
        else
        {
          memcpy((char *)Ch + Offset, Buffer + H->NameOffset,
                 Length - H->NameOffset);
          Offset += Length - H->NameOffset;

          free(H->Names[Index]);

          if ((Length - H->NameOffset) == Room)
          {
            More = 0;
            H->NameOffset = 0;
          }
          else
          {
            More = 1;
          }
        }
      }

      while (More != 0)
      {
        Index--;

        cComGetNameFromScandirList(H->Names[Index], Buffer, &Length,
                                   Ch->Payload + 0x20);

        if (Room < (Length + Offset))
        {
          unsigned int  Part = Room - Offset;

          memcpy((char *)Ch + Offset, Buffer, Part);
          Offset += Part;
          H->NameOffset = Part;
          H->File       = Index;
          More = 0;
        }
        else
        {
          memcpy((char *)Ch + Offset, Buffer, Length);
          Offset += Length;

          free(H->Names[Index]);

          if (Room == Offset)
          {
            H->NameOffset = 0;
            H->File       = Index;
            More = 0;
          }
        }
      }

      H->Sent          += Offset;
      Ch->DownloadSent += Offset;

      if (H->Sent == H->Total)
      {
        free(H->Names);
        cComFreeHandle((char)Ch->HandleIndex);
      }

      Ch->InFlight = 1;
      break;
    }

    /*  Mode 1: stream a file out in buffer-sized chunks.  */
    case 1:
    {
      unsigned int  Wanted = Ch->DownloadTotal - Ch->DownloadSent;
      COM_HANDLE   *H      = (COM_HANDLE *)Ch->Handle;
      ssize_t       Got;

      if (Ch->BufferSize < Wanted)
      {
        Got = read(H->File, Ch, Ch->BufferSize);
        H->Sent          += Got;
        Ch->DownloadSent += Got;
        Ch->DownloadMode  = 1;
      }
      else
      {
        Got = read(H->File, Ch, Wanted);
        H->Sent          += Got;
        Ch->DownloadSent += Got;

        if (Ch->DownloadTotal == Ch->DownloadSent)
        {
          Ch->DownloadMode = 0;

          if (H->Total <= H->Sent)
          {
            cComCloseFileHandle(&H->File);
            cComFreeHandle((char)Ch->HandleIndex);
          }
        }
      }

      if (Got != 0)
      {
        Ch->InFlight = 1;
      }
      break;
    }
  }
}


/*  One pass of the whole communication layer.  Called from the VM's
 *  main loop; it walks the eleven channels, dispatches whatever arrived
 *  on each and then lets Bluetooth and WiFi do their own housekeeping.
 */
void cComUpdate(void)
{
  unsigned char  Channel;
  unsigned short Local;

  cDaisyControl();

  for (Channel = 0; Channel < CHANNELS; Channel++)
  {
    COM_CHANNEL_TX  *Tx = &ComInstance.Tx[Channel];
    COM_CHANNEL_RX  *Rx = &ComInstance.Rx[Channel];
    unsigned short  *RxLen = (unsigned short *)Rx;
    unsigned short   Got   = 0;

    if (Tx->InFlight == 0)
    {
      if ((ComInstance.Read[Channel] != NULL) && (ComInstance.Running == 1))
      {
        Got = (unsigned short)ComInstance.Read[Channel](Rx, Rx->BufferSize);
      }

      if (Got != 0)
      {
        ComInstance.ActiveChannel = Channel;

        if (Rx->State == CH_STATE_IDLE)
        {
          memset(Tx, 0, 0x400);

          if (*RxLen == 0)
          {
            /*  Empty frame: acknowledge it and echo our own header.  */
            *RxLen        = (unsigned short)(*(unsigned short *)
                                ((char *)&ComInstance + 0x0C) + 1);
            Tx->Command   = 2;
            memcpy(Tx->Payload, (char *)&ComInstance + 0x420,
                   *(unsigned int *)((char *)&ComInstance + 0x0C));
            Tx->InFlight  = 1;
          }
          else
          {
            switch (Rx->Command)
            {
              case 0x00:
                if (ComInstance.Pending == 0)
                {
                  ComInstance.Pending = 1;
                  ComInstance.DirectResult =
                      cComDirectCommand(RxLen, (unsigned short *)Tx);

                  if (ComInstance.DirectResult == 0)
                  {
                    Tx->InFlight = 1;
                    ComInstance.Pending = 0;
                  }
                }
                else if ((ComInstance.Pending & 2) != 0)
                {
                  *RxLen          = 3;
                  Tx->Sequence    = Rx->Sequence;
                  Tx->Command     = 4;
                  Tx->InFlight    = 1;
                }
                break;

              case 0x01:
                if (ComInstance.Pending == 0)
                {
                  ComInstance.Pending = 4;
                  cComSystemCommand(RxLen, (unsigned short *)Tx);

                  if (Rx->State != CH_STATE_BUSY)
                  {
                    Tx->InFlight = 1;
                    ComInstance.Pending = 0;
                  }
                }
                break;

              case 0x03:
                cComSystemReply(RxLen, Rx);
                break;

              case 0x05:
                cComSystemReplyError(RxLen, Rx);
                break;

              case 0x0A:
              case 0x8A:
                if (Channel == 0)
                {
                  cDaisyCmd();
                }
                break;

              case 0x80:
                if (ComInstance.Pending == 0)
                {
                  ComInstance.Pending = 2;
                  ComInstance.DirectResult =
                      cComDirectCommand(RxLen, (unsigned short *)Tx);
                }
                break;

              case 0x81:
                if (ComInstance.Pending == 0)
                {
                  ComInstance.Pending = 8;
                  cComSystemCommand(RxLen, (unsigned short *)Tx);

                  if (Rx->State != CH_STATE_BUSY)
                  {
                    ComInstance.Pending = 0;
                  }
                }
                break;

              case 0x8F:
              {
                /*  Busy-flags frame from the daisy chain: the last four
                 *  bytes carry one bit per downstream brick.
                 */
                unsigned int  i;
                unsigned char Layer = 0;
                unsigned char Index = 0;
                unsigned char Mask  = 1;
                unsigned char Busy  = 0;

                for (i = *RxLen - 7; i < *RxLen - 3; i++)
                {
                  Layer |= Rx->Payload[i - 5] & 3;
                }

                cDaisySetOwnLayer(Layer);

                for (i = *RxLen - 7; i < *RxLen - 3; i++)
                {
                  char  Flags = (char)Rx->Payload[i - 5];

                  if (Flags < 0)
                  {
                    Busy |= Mask;
                  }

                  Mask <<= 1;
                  cDaisySetBusyFlags(cDaisyGetOwnLayer(), Index, Flags);
                  Index++;
                }

                ResetDelayCounter(Busy);
                cMotorSetBusyFlags(Busy);

                *RxLen = (unsigned short)(*RxLen - 4);
                ComInstance.DirectResult =
                    cComDirectCommand(RxLen, (unsigned short *)Tx);
                break;
              }
            }
          }
        }
        else
        {
          /*  Channel is busy: feed the open download target.  */
          unsigned int  Wanted = Rx->WritePos - Rx->DonePos;
          unsigned int  Chunk;
          COM_HANDLE   *H = (COM_HANDLE *)Rx->Handle;

          if (Rx->BufferSize < Wanted)
          {
            Chunk = Rx->BufferSize;
          }
          else
          {
            Chunk = Wanted;

            if ((ComInstance.Pending & 4) != 0)
            {
              Tx->InFlight = 1;
            }

            Rx->State           = CH_STATE_IDLE;
            ComInstance.Pending = 0;
          }

          write(H->File, Rx, Chunk);
          H->Sent  += Chunk;
          Rx->DonePos += Chunk;

          if (H->Total <= H->Sent)
          {
            cComCloseFileHandle(&H->File);
            chmod(H->Path, 0777);
            cComFreeHandle((char)Rx->HandleIndex);
          }
        }
      }
    }

    cComTxUpdate(Channel);

    UsbConUpdate++;

    if (UsbConUpdate > 14999)
    {
      UsbConUpdate = 0;
      cComUsbDeviceConnected = cComCheckUsbCable();
    }
  }

  BtUpdate();
  cWiFiControl();
}


/* ------------------------------------------------------------------ */
/*  Daisy chain                                                        */
/*                                                                     */
/*  Up to four bricks can be joined into a ring: every brick has an    */
/*  upstream port (the PC side, channel 0) and a downstream port.  The */
/*  downstream port is an ordinary USB host interface, so the chain is */
/*  built with libusb: this brick enumerates the next one as a LEGO     */
/*  device (VID 0x0694, PID 0x0005) and talks to it with interrupt     */
/*  transfers.                                                         */
/*                                                                     */
/*  Frames travel up the ring one brick at a time.  DaisyPushCounter   */
/*  is the number of hops a frame still has to make; 0x55 marks the    */
/*  brick that owns the PC connection, it pushes frames out directly.  */
/* ------------------------------------------------------------------ */

int            IsDaisyChained = 0;          /* [sym] */
int            DaisyPushCounter = 0x55;     /* [sym] */
int            DaisyUpstreamDataReady = 0;  /* [sym] */
int            DownConnectionState = 0;     /* [sym] */
int            WriteState = 0;              /* [sym] */
int            ReadState = 0;               /* [sym] */
int            MaxLowerLayer = 0;           /* [sym] */
int            DaisyMsgCounter = 0;         /* [sym] */
int            OldDaisyCounter = 0;         /* [sym] */
int            BusyTimer = 0;               /* [sym] */
int            TimeOld_6778 = 0;            /* [sym] */
int            PlugAndPlay = 0;             /* [sym] */
int            MaxInterruptPacketSize = 0;  /* [sym] */
int            BytesWritten = 0;            /* [sym] */
int            ReadLength = 0;              /* [sym] */
int            LastWriteResult = 0;         /* [sym] */
int            Unlocked = 0;                /* [sym] */
int            SlaveUnlocked = 0;           /* [sym] */
int            DaisyReadyState = 0;         /* [sym] */
int            PushState = 0;               /* [sym] */
int            PushPriorityCounter = 0;     /* [sym] */

unsigned char  ReadLayerPointer = 0;        /* [sym] */
unsigned char  ReadSensorPointer = 0;       /* [sym] */
unsigned char  DaisyInfo = 0;               /* [sym] */
unsigned char  DaisyTempTypeLayer = 0;      /* [sym] */
unsigned char  DaisyTempDownLayer = 0;      /* [sym] */
unsigned char  DaisyTempTypeSensor = 0;     /* [sym] */
unsigned char  cDaisyOwnLayer = 0;          /* [sym] */
unsigned char  UpStreamConnection = 0;      /* [sym] */

void          *DeviceHandle = NULL;         /* [sym] */
void          *ReadTransfer = NULL;         /* [sym] */
void          *WriteTransfer = NULL;        /* [sym] */
struct timeval TV;                          /* [sym] */

unsigned char  DaisyUpstreamDataBuffer[64]; /* [sym] */
unsigned char  DaisyInfoBuffer[64];         /* [sym] */
unsigned char  DaisyBusyFlags[16];          /* [sym] */
unsigned char  DaisyBuffers[2048];          /* [sym] */

/*  The frame being pushed downstream, and the one read from upstream.  */
unsigned char  DataOut[64];                 /* [sym] */
unsigned char  DataIn[64];                  /* [sym] */

/*  One rolling cookie per downstream layer and sensor; the high bits are
 *  what the master sends, the low bits what the slave answers.
 */
unsigned char  cDaisyMasterCookieArray[16];  /* [sym] */

unsigned char *pUsbSpeed = NULL;             /* [sym] */

/*  The I2C bridge to the PIC.  [sym]  */
int            I2cFile = -1;                 /* [sym] */
int            BtFile  = -1;                 /* [sym] */
int            ThreadRunState = 0;           /* [sym] */
unsigned char  Status = 0;                   /* [sym] */

void          *pReadBuf          = NULL;     /* [sym] */
void          *pMode2WriteBuf    = NULL;     /* [sym] */
char          *pBundleIdString   = NULL;     /* [sym] */
char          *pBundleSeedIdString = NULL;   /* [sym] */

unsigned char  Mode2InBuf[1028];             /* [sym] */
unsigned char  TmpBuf[151];                  /* [sym] */

struct i2c_msg
{
  unsigned short  Addr;          /* +0x00 */
  unsigned short  Flags;         /* +0x02 */
  unsigned short  Length;        /* +0x04 */
  unsigned char  *Buffer;        /* +0x08 */
};

struct i2c_rdwr_ioctl_data
{
  struct i2c_msg  *Msgs;         /* +0x00 */
  unsigned int     Count;        /* +0x04 */
};

struct i2c_msg              i2cmsg;          /* [sym] */
struct i2c_rdwr_ioctl_data  msg_rdwr;        /* [sym] */


/*  The frame waiting to be pushed upstream, and its length.  */
short cDaisyData(unsigned char **Buffer)
{
  *Buffer = DaisyUpstreamDataBuffer;
  return 0x40;
}


int GetDaisyPushCounter(void)
{
  return DaisyPushCounter;
}


void SetDaisyPushCounter(int Value)
{
  DaisyPushCounter = Value;
}


/*  A frame was delivered: give the next one three hops.  */
void ResetDaisyPushCounter(void)
{
  SetDaisyPushCounter(3);
}


void DecrementDaisyPushCounter(void)
{
  if (DaisyPushCounter != 0)
  {
    DaisyPushCounter--;
  }
}


int cDaisyChained(void)
{
  return IsDaisyChained;
}


/*  Walk to the next (layer, sensor) slot in the round-robin poll.  */
void cDaisyPrepareNext(void)
{
  ReadSensorPointer++;

  if (ReadSensorPointer > 7)
  {
    ReadSensorPointer = 0;
    ReadLayerPointer++;

    if (ReadLayerPointer > 3)
    {
      ReadLayerPointer = 0;
    }
  }
}


/*  Open the downstream port.  The chain is only built when a LEGO USB
 *  device answers on the downstream connector.
 */
int cDaisyInit(void)
{
  int  Result;

  DownConnectionState     = 0;
  WriteState              = -4;
  ReadState               = 3;
  DaisyMsgCounter         = 0;
  ReadLayerPointer        = 0;
  ReadSensorPointer       = 0;
  MaxLowerLayer           = 0;
  DaisyInfo               = 0;
  DaisyUpstreamDataReady  = 0;
  DaisyPushCounter        = 0x55;
  OldDaisyCounter         = 0;

  DaisyZeroTheBuffers();

  Result = cDaisyCreateSpeedInfo();

  if (Result != 0)
  {
    return Result;
  }

  UpStreamConnection = (*pUsbSpeed == 1);

  if (libusb_init(NULL) < 0)
  {
    return 2;
  }

  DeviceHandle = libusb_open_device_with_vid_pid(NULL, 0x0694, 0x0005);

  if (DeviceHandle == NULL)
  {
    return Result;
  }

  libusb_detach_kernel_driver(DeviceHandle, 0);

  if (libusb_claim_interface(DeviceHandle, 0) < 0)
  {
    return 2;
  }

  MaxInterruptPacketSize = cDaisyGetMaxPacketSize(DeviceHandle);
  cDaisySetTimeout(1000);

  DownConnectionState = 1;
  WriteState          = 2;
  ReadState           = 0;

  ReadTransfer  = libusb_alloc_transfer(0);
  WriteTransfer = libusb_alloc_transfer(0);

  BytesWritten = 0;
  ReadLength   = 0;

  return 0;
}


/*  The downstream state machine, called once per cComUpdate().
 *
 *      0  waiting for a slave to appear
 *      1  writing the unlock handshake
 *      2  unlock written, waiting for it to drain
 *      3  reading the answer
 *      4  unlocked: poll the sensors of the downstream bricks
 *      5  pushing a type frame
 *      6  pushing a down-layer frame
 */
void cDaisyControl(void)
{
  unsigned int  Now = GetTimeUS();
  int           Result;

  if (TimeOld_6778 == 0)
  {
    TimeOld_6778 = Now;
  }

  if (Now - TimeOld_6778 < (unsigned int)BusyTimer)
  {
    BusyTimer -= (Now - TimeOld_6778);
  }
  else
  {
    BusyTimer = 0;
  }

  TimeOld_6778 = Now;

  libusb_handle_events_timeout(NULL, &TV);

  switch (DownConnectionState)
  {
    case 0:
      PlugAndPlay--;

      if (PlugAndPlay < 1)
      {
        if (cDaisyCheckForAttachedSlave() == 0)
        {
          cDaisyOpen();
        }
        else
        {
          PlugAndPlay = 2000;
          DaisyZeroTheBuffers();
        }
      }
      break;

    case 1:
      if (cDaisyWriteUnlockToSlave() == -6)
      {
        DownConnectionState = 2;
      }
      break;

    case 2:
      Result = cDaisyWriteDone();

      if (Result == -99)
      {
        DownConnectionState = 1;
      }
      else
      {
        cDaisyStartReadUnlockAnswer();
        DownConnectionState = 3;
      }
      break;

    case 3:
      if (ReadState == 2)
      {
        if (cDaisyUnlockOk() == 0)
        {
          SetSlaveUnlocked(1);
          DownConnectionState = 4;
        }
        else
        {
          DownConnectionState = 1;
        }
      }
      else if (ReadState == 5)
      {
        DownConnectionState = 1;
      }
      break;

    case 4:
      cDaisyPollFromDownStream();
      break;

    case 5:
      Result = cDaisyWriteDone();

      if (Result != -6)
      {
        if (Result < -5)
        {
          if (Result == -99)
          {
            cDaisyFlagFail((int)DaisyTempTypeLayer, (int)DaisyTempTypeSensor);
          }
        }
        else if (Result == -4)
        {
          DownConnectionState = 0;
          cDaisyFlagDisconnected((int)DaisyTempTypeLayer);
        }
        else if (Result == 2)
        {
          DownConnectionState = 4;

          if (GetUnlocked() == 1)
          {
            cDaisyPollFromDownStream();
          }
        }
      }
      break;

    case 6:
      Result = cDaisyWriteDone();

      if (Result == -4)
      {
        DownConnectionState = 0;
        cDaisyFlagDisconnected((int)DaisyTempDownLayer);
      }
      else if (Result == 2)
      {
        DownConnectionState = 4;

        if (GetUnlocked() == 1)
        {
          cDaisyPollFromDownStream();
        }
      }
      break;
  }
}


/*  Hand one 64 byte frame to the downstream port.  Returns -6 when the
 *  transfer is under way, -4 when the link went away.
 */
int cDaisyWrite(void)
{
  int  Result = -99;
  int  Submitted;

  if (WriteState != 2)
  {
    return Result;
  }

  libusb_fill_interrupt_transfer(WriteTransfer, DeviceHandle, 1,
                                 DataOut, 0x40,
                                 DaisyAsyncWriteCallBack, 0, TimeOutMs);

  Submitted = libusb_submit_transfer(WriteTransfer);

  if (Submitted == -4)
  {
    Result              = -4;
    LastWriteResult     = -4;
    DownConnectionState = 0;
    WriteState          = 2;
  }
  else if ((Submitted == 0) || (Submitted == -6))
  {
    Result          = -6;
    LastWriteResult = -6;
    WriteState      = 3;
  }

  return Result;
}


/*  Collect the result of the last asynchronous write.  */
int cDaisyWriteDone(void)
{
  libusb_handle_events_timeout(NULL, &TV);

  switch (LastWriteResult)
  {
    case 2:
      DaisyReadyState = 0;
      return 2;

    case 4:
      DaisyReadyState = 0;
      LastWriteResult = 2;
      WriteState      = 2;
      return BytesWritten;

    case -6:
      DaisyReadyState = 0;
      return -6;

    case -4:
      DaisyReadyState = 2;
      WriteState      = 2;
      return -4;

    default:
      break;
  }

  WriteState      = 2;
  DaisyReadyState = 2;

  return -99;
}


/*  Queue a frame downstream and follow the resulting connection state.  */
int cDaisyTxDownStream(void)
{
  int  Result;
  int  Return;

  if (DownConnectionState == 0)
  {
    return 0;
  }

  Result = cDaisyWrite();

  if (Result == -6)
  {
    DownConnectionState = 6;
    Return          = 0;
    DaisyReadyState = 0;
  }
  else if (Result == -4)
  {
    DownConnectionState = 0;
    cDaisyFlagDisconnected((int)DaisyTempDownLayer);
    Return          = 2;
    DaisyReadyState = 2;
  }
  else
  {
    DownConnectionState = 4;
    DaisyReadyState     = 2;
    Return              = 2;
  }

  return Return;
}


/*  The busy bit of one sensor of one downstream layer, masked to the
 *  sensors this brick actually drives.
 */
unsigned char cDaisyCheckBusyBit(unsigned char Layer, unsigned char Mask)
{
  unsigned char  Busy  = 0;
  unsigned char  Bit   = 1;
  unsigned char  Index;

  for (Index = Layer * 4; Index < Layer * 4 + 4; Index++)
  {
    if (((signed char)DaisyBusyFlags[Index] < 0) && ((Mask & Bit) != 0))
    {
      Busy |= Bit;
    }

    Bit <<= 1;
  }

  return Busy;
}


/*  Send a motor frame to a downstream brick.  Layer 1 means "the brick
 *  right behind me", layer 2 and up are wrapped in a routing header.
 */
int cDaisyMotorDownStream(unsigned char *Buffer, char Length, char Layer,
                          unsigned char Flags)
{
  int  Result;

  if (DownConnectionState == 0)
  {
    return 0;
  }

  DaisyTempDownLayer = Layer - 1;

  cDaisyResetBusyTiming();

  if (Layer < 2)
  {
    DataOut[0] = Length + 7;
    DataOut[1] = 0;
    DataOut[2] = 0;
    DataOut[3] = 0;
    DataOut[4] = 0x8F;

    memcpy(DataOut + 5, Buffer, (int)Length);

    cDaisySetupMagicCookies(Length + 5, Layer, Flags);
  }
  else
  {
    DataOut[0] = Length + 9;
    DataOut[1] = 0;
    DataOut[2] = 0;
    DataOut[3] = 0;
    DataOut[4] = 0x8A;
    DataOut[5] = 0xA5;
    DataOut[6] = DaisyTempDownLayer;

    memcpy(DataOut + 7, Buffer, (int)Length);

    cDaisySetupMagicCookies(Length + 7, Layer, Flags);
  }

  Result = cDaisyTxDownStream();

  return Result;
}


/*  Send a plain command frame downstream (no busy tracking).  */
int cDaisyDownStreamCmd(unsigned char *Buffer, char Length, char Layer)
{
  int  Result;

  if (DownConnectionState == 0)
  {
    return 0;
  }

  DaisyTempDownLayer = Layer - 1;

  cDaisyResetBusyTiming();

  if (Layer < 2)
  {
    DataOut[0] = Length + 3;
    DataOut[1] = 0;
    DataOut[2] = 0;
    DataOut[3] = 0;
    DataOut[4] = 0x80;

    memcpy(DataOut + 5, Buffer, (int)Length);
  }
  else
  {
    DataOut[0] = Length + 5;
    DataOut[1] = 0;
    DataOut[2] = 0;
    DataOut[3] = 0;
    DataOut[4] = 0x8A;
    DataOut[5] = 0xA0;
    DataOut[6] = DaisyTempDownLayer;

    memcpy(DataOut + 7, Buffer, (int)Length);
  }

  Result = cDaisyTxDownStream();

  return Result;
}


/*  Send the type record of one sensor downstream, so that the brick
 *  behind us knows what is plugged into our port.
 */
int cDaisyWriteTypeDownstream(unsigned char Layer, unsigned char Type,
                              unsigned char Mode, unsigned char Value)
{
  int  Result;

  cDaisyResetBusyTiming();

  DataOut[0] = 8;
  DataOut[1] = 0;
  DataOut[2] = 1;
  DataOut[3] = 0;
  DataOut[4] = 0x8A;
  DataOut[5] = 0xA4;
  DataOut[6] = Layer;
  DataOut[7] = Type;
  DataOut[8] = Mode;
  DataOut[9] = Value;

  Result = cDaisyWrite();

  if (Result == -6)
  {
    DownConnectionState = 5;
    cDaisyFlagBusy((int)DaisyTempTypeLayer, (int)DaisyTempTypeSensor);
    Result          = 0;
    DaisyReadyState = 0;
  }
  else if (Result == -4)
  {
    DownConnectionState = 0;
    cDaisyFlagDisconnected((int)DaisyTempTypeLayer);
    Result          = 2;
    DaisyReadyState = 2;
  }
  else
  {
    DownConnectionState = 4;
    cDaisyFlagBusy((int)DaisyTempTypeLayer, (int)DaisyTempTypeSensor);
    Result          = 2;
    DaisyReadyState = 2;
  }

  return Result;
}


/*  Build the 64 byte frame that travels up the ring: either the sensor
 *  snapshot of the slot the round robin points at, or the type record
 *  when a brick announced itself.
 */
void cDaisyPushUpStream(void)
{
  unsigned char  BusyMask;
  unsigned char  Bit;
  unsigned int   Index;
  unsigned int   Layer;
  char           Sensor;

  DaisyUpstreamDataBuffer[4] = 8;
  *(unsigned short *)(DaisyUpstreamDataBuffer + 2) = cDaisyReplyNumber();

  if ((DaisyInfo == 1) && (PushState == 1))
  {
    *(unsigned short *)DaisyUpstreamDataBuffer = 0x3E;
    DaisyUpstreamDataBuffer[5] = 0xA2;

    memcpy(DaisyUpstreamDataBuffer + 6, DaisyInfoBuffer, 0x3A);

    DaisyInfo = 0;
  }
  else
  {
    *(unsigned short *)DaisyUpstreamDataBuffer = 0x3A;
    DaisyUpstreamDataBuffer[5] = 0xA1;
    DaisyUpstreamDataBuffer[6] = ReadLayerPointer;

    if (ReadSensorPointer < 4)
    {
      Sensor = (char)ReadSensorPointer;
    }
    else
    {
      Sensor = (char)(ReadSensorPointer + 12);
    }

    DaisyUpstreamDataBuffer[7] = (unsigned char)Sensor;

    if (ReadLayerPointer == 0)
    {
      DaisyUpstreamDataBuffer[8] =
          (unsigned char)cInputGetDeviceData(0, (int)Sensor, 0x20,
                                             0x6300D, 0x6300E, 0x6300F);
    }
    else
    {
      memcpy(DaisyUpstreamDataBuffer + 8,
             DaisyBuffers +
                 ((1 - ReadLayerPointer) * -8 + (int)ReadSensorPointer) * 0x40,
             0x24);
    }

    BusyMask = cMotorGetBusyFlags();
    Bit      = 1;
    Layer    = (unsigned int)cDaisyGetOwnLayer();

    for (Index = Layer * 4; Index < Layer * 4 + 4; Index++)
    {
      if ((Bit & BusyMask) == 0)
      {
        DaisyBusyFlags[Index] &= 0x7F;
      }
      else
      {
        DaisyBusyFlags[Index] |= 0x80;
      }

      Bit <<= 1;
    }

    memcpy(DaisyUpstreamDataBuffer + 0x2C, DaisyBusyFlags, 0x10);
  }

  DaisyUpstreamDataReady = 1;
}


/*  Handle a command that arrived from upstream and has to be relayed or
 *  answered.  The frame lives in receive channel 0.
 */
void cDaisyCmd(void)
{
  unsigned char *Rx = (unsigned char *)&ComInstance.Rx[0];
  COM_CHANNEL_TX *Tx = &ComInstance.Tx[0];

  switch (Rx[5])
  {
    case 0xA0:
      if (Rx[6] == 1)
      {
        Rx[4] = 0x80;
        *(unsigned short *)Rx -= 2;

        memcpy(DataOut, Rx, 5);
        memcpy(DataOut + 5, Rx + 7, *(unsigned short *)Rx - 3);
      }
      else
      {
        Rx[6]--;
        memcpy(DataOut, Rx, *(unsigned short *)Rx + 2);
      }

      cDaisyTxDownStream();
      break;

    case 0xA1:
    case 0xA2:
      break;

    case 0xA3:
      Tx->Length     = 5;
      Tx->Sequence   = ComInstance.Rx[0].Sequence;
      Tx->Command    = 8;
      Tx->Payload[0] = 0xA3;
      Tx->Payload[1] = 0;
      Tx->FrameLength = 0x3E;
      Tx->BufferSize  = 0x40;
      Tx->InFlight    = 1;

      SetDaisyPushCounter(0x55);
      PushState = 1;
      SetUnlocked(1);

      cInputStartTypeDataUpload();
      usleep(0x5DC);
      cDaisyPushUpStream();
      cDaisyPrepareNext();
      usleep(0x5DC);
      break;

    case 0xA4:
      if (Rx[6] == 0)
      {
        cInputSetChainedDeviceType(0, (int)Rx[7], (int)Rx[8], (int)Rx[9]);
      }
      else
      {
        Rx[6]--;

        memcpy(DataOut, Rx, *(unsigned short *)Rx + 2);
        cDaisyTxDownStream();
      }
      break;

    case 0xA5:
    {
      unsigned char  Layer = 0;
      char           Slot  = 0;
      int            i;

      for (i = 3; i >= 0; i--)
      {
        unsigned char  Byte = Rx[*(unsigned short *)Rx - i + 1];

        Layer |= Byte & 3;
        cDaisySetBusyFlags(Byte & 3, Slot, (char)Byte);
        Slot++;
      }

      cDaisySetOwnLayer((unsigned char)(Layer - Rx[6]));

      if (Rx[6] == 1)
      {
        Rx[4] = 0x8F;
        *(unsigned short *)Rx -= 2;

        memcpy(DataOut, Rx, 5);
        memcpy(DataOut + 5, Rx + 7, *(unsigned short *)Rx - 3);
      }
      else
      {
        Rx[6]--;

        memcpy(DataOut, Rx, *(unsigned short *)Rx + 2);
      }

      cDaisyTxDownStream();
      break;
    }
  }
}


/*  Fill the four busy-cookie bytes that follow a motor frame.  Sensors
 *  that this brick does not drive get a zero, the rest get the rolling
 *  cookie of that (layer, sensor) slot.
 */
void cDaisySetupMagicCookies(int Offset, unsigned char Layer,
                             unsigned char Flags)
{
  unsigned char  Bit = 1;
  int            Pos = Offset;
  unsigned int   i;

  for (i = 0; i < 4; i++)
  {
    if ((Flags & Bit) == 0)
    {
      DataOut[Pos] = 0;
    }
    else
    {
      int            Slot = (int)Layer * 4 + (int)i;
      unsigned char  Cookie;

      cDaisyIncrementMasterCookie(Slot);

      /*  The binary builds the byte with a rotate-and-mask sequence;
       *  the value itself is opaque here - it is only echoed back by
       *  the brick behind us.
       */
      Cookie = (unsigned char)(((cDaisyMasterCookieArray[Slot] & 0x1F) << 2) |
                               (Layer & 3));

      DataOut[Pos]        = Cookie;
      DaisyBusyFlags[Slot] = Cookie;
    }

    Pos++;
    Bit <<= 1;
  }
}


/*  Completion of the asynchronous read from the downstream port.  The
 *  libusb status codes decide what the state machine does next.
 */
void cDaisyAsyncReadCallBack(void *Transfer)
{
  unsigned char *T      = (unsigned char *)Transfer;
  int            Status = *(int *)(T + 0x0C);

  if (Status == 2)
  {
    ReadState = 4;
  }
  else if (Status == 5)
  {
    ReadState           = 3;
    DownConnectionState = 0;
  }
  else if (Status == 0)
  {
    ReadLength = *(unsigned int *)(T + 0x14);
    ReadState  = 2;
  }
  else
  {
    ReadState = 5;
  }
}


/*  Completion of the asynchronous write.  */
void cDaisyAsyncWriteCallBack(void *Transfer)
{
  unsigned char *T      = (unsigned char *)Transfer;
  int            Status = *(int *)(T + 0x0C);

  BytesWritten = 0;

  if (Status == 0)
  {
    LastWriteResult = 4;
    BytesWritten    = *(unsigned int *)(T + 0x14);
    DaisyReadyState = 0;
  }
  else if (Status == 2)
  {
    LastWriteResult = -7;
    DaisyReadyState = 2;
  }
  else if (Status == 5)
  {
    DownConnectionState = 0;
    LastWriteResult     = -4;
    DaisyReadyState     = 2;
  }
  else
  {
    LastWriteResult = -99;
    DaisyReadyState = 2;
  }

  WriteState = 2;
}


/*  Start reading the unlock answer from the downstream brick.  */
void cDaisyStartReadUnlockAnswer(void)
{
  int  Result;

  libusb_fill_interrupt_transfer(ReadTransfer, DeviceHandle, 0x81,
                                 DataIn, 0x40,
                                 cDaisyAsyncReadCallBack, 0, TimeOutMs);

  Result = libusb_submit_transfer(ReadTransfer);

  if (Result == -4)
  {
    ReadState           = 0;
    DownConnectionState = 0;
  }
  else if (Result == 0)
  {
    ReadState  = 1;
    ReadLength = 0;
  }
  else
  {
    ReadState = 0;
  }
}


/*  Map the two byte speed page that d_usbdev exposes.  Bit 0 tells the
 *  rest of the library whether the upstream link is high speed.
 */
int cDaisyCreateSpeedInfo(void)
{
  int    Result = 2;
  int    File;
  void  *Page;

  File = open("/dev/lms_usbdev", O_RDWR);

  if (File >= 0)
  {
    Page = mmap(NULL, 2, PROT_READ | PROT_WRITE, MAP_SHARED, File, 0);

    if (Page == MAP_FAILED)
    {
      LogErrorNumber(0x20);
    }
    else
    {
      Result    = 0;
      pUsbSpeed = (unsigned char *)Page;
    }

    close(File);
  }

  return Result;
}


/*  Tell the brick behind us what is plugged into one of our ports.  */
int cDaisySetDeviceType(char Layer, char Sensor, char Type, char Mode)
{
  int   Result = 2;
  char  Slot;

  if (Layer > 0)
  {
    DaisyTempTypeLayer = Layer - 1;

    if (Sensor < 4)
    {
      Slot = Sensor;
    }
    else
    {
      Slot = Sensor - 12;
    }

    DaisyTempTypeSensor = (unsigned char)Slot;

    cDaisyFlagBusy((int)DaisyTempTypeLayer, (int)Slot);

    Result = cDaisyWriteTypeDownstream((unsigned char)DaisyTempTypeLayer,
                                       (unsigned char)Sensor,
                                       (unsigned char)Type,
                                       (unsigned char)Mode);
  }

  return Result;
}


/*  Clear the cached snapshots of every layer from <From> downwards.  */
void DaisyResetTheBuffers(int From)
{
  int  Layer;
  int  Sensor;

  for (Layer = From; Layer < 4; Layer++)
  {
    for (Sensor = 0; Sensor < 8; Sensor++)
    {
      memset(DaisyBuffers + (Layer * 8 + Sensor) * 0x40, 0, 0x40);
      DaisyBuffers[(Layer * 8 + Sensor) * 0x40] = 2;
    }
  }
}


/*  Hand the device info of this brick to the frame that goes upstream.  */
int cDaisySetDeviceInfo(char Length, unsigned char *Info)
{
  int   Result = 1;
  char  Copy;

  if (PushState == 1)
  {
    if (DaisyInfo == 0)
    {
      Copy = Length;

      if (Length > '6')
      {
        Copy = '6';
      }

      memcpy(DaisyInfoBuffer, Info, (int)Copy);

      cDaisyResetBusyTiming();

      DaisyInfo = 1;
      Result    = 0;
    }
  }
  else
  {
    Result = 2;
  }

  return Result;
}


/*  Read the cached snapshot of one downstream sensor.  Returns the type
 *  byte and fills in the mode, the value and up to <Max> bytes of the
 *  device record.
 */
int cDaisyGetDownstreamData(char Layer, char Sensor, char Max,
                            unsigned char *Mode, unsigned char *Value,
                            unsigned char *Data)
{
  int   Result = 2;
  char  Slot;
  int   Index;

  if (Layer > 0)
  {
    Layer--;

    if (Sensor < 0x10)
    {
      Slot = Sensor;
    }
    else
    {
      Slot = Sensor - 12;
    }

    Index = (Layer * 8 + (int)Slot) * 0x40;

    Result = (int)(signed char)DaisyBuffers[Index];

    *Value = DaisyBuffers[Index + 2];
    *Mode  = DaisyBuffers[Index + 1];

    if (Max > ' ')
    {
      Max = ' ';
    }

    memcpy(Data, DaisyBuffers + Index + 3, (int)Max);
  }

  return Result;
}


/*  Is there a LEGO brick on the downstream connector?  The kernel tells
 *  us by exposing it as a USB device with the LEGO vendor and product
 *  ids.
 */
int cDaisyCheckForAttachedSlave(void)
{
  char   VendorId[64];
  char   ProductId[64];
  FILE  *VendorFile  = NULL;
  FILE  *ProductFile = NULL;
  int    Result      = 2;

  VendorFile  = fopen("/sys/bus/usb/devices/1-1/idVendor", "r");
  ProductFile = fopen("/sys/bus/usb/devices/1-1/idProduct", "r");

  if ((VendorFile != NULL) && (ProductFile != NULL))
  {
    if ((fgets(VendorId, 0x40, VendorFile) != NULL) &&
        (fgets(ProductId, 0x40, ProductFile) != NULL) &&
        (strstr(ProductId, "0005") != NULL) &&
        (strstr(VendorId, "0694") != NULL))
    {
      Result = 0;
    }
  }

  if (VendorFile != NULL)
  {
    fclose(VendorFile);
  }

  if (ProductFile != NULL)
  {
    fclose(ProductFile);
  }

  return Result;
}


int cDaisyExit(void)
{
  if (ReadTransfer != NULL)
  {
    libusb_free_transfer(ReadTransfer);
  }

  if (WriteTransfer != NULL)
  {
    libusb_free_transfer(WriteTransfer);
  }

  libusb_release_interface(DeviceHandle, 0);
  libusb_close(DeviceHandle);
  libusb_exit(NULL);

  DeviceHandle = NULL;

  return 0;
}


/* ------------------------------------------------------------------ */
/*  Bytecode COM_SET                                                   */
/*                                                                     */
/*  One function per group of settings; the first parameter selects the */
/*  group, the second the transport (2 = Bluetooth, 3 = WiFi).  Every   */
/*  branch reports whether the setting was applied: 0x8000 when the VM  */
/*  should continue, 0x100 when the instruction has to be retried.      */
/* ------------------------------------------------------------------ */

void cComSet(void)
{
  unsigned int   Status = DISPATCH_OK;
  unsigned char *Group;
  unsigned char  Setting;
  unsigned char *TransportPtr;
  char           Transport;
  char          *Name;
  char          *ValuePtr;
  unsigned char  Value;
  int            Result;
  unsigned char  Length;
  char           NewLine = 10;
  FILE          *File;

  Group     = (unsigned char *)PrimParPointer();
  Setting   = *Group;

  switch (Setting)
  {
    /*  1: power on/off of the radio.  */
    case 1:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      ValuePtr     = (char *)PrimParPointer();
      Value        = (unsigned char)*ValuePtr;

      if (Transport == 2)
      {
        if (BtSetOnOff((char)Value) != 2)
        {
          Status = DISPATCH_BUSY;
        }
      }
      else if (Transport == 3)
      {
        if (Value == 0)
        {
          if (cWiFiTurnOff() != 2)
          {
            Status = DISPATCH_BUSY;
          }
        }
        else
        {
          if (cWiFiTurnOn() != 2)
          {
            Status = DISPATCH_BUSY;
          }
        }
      }
      break;

    /*  2: visibility.  */
    case 2:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();
      Value        = *Group;

      Status = DISPATCH_BUSY;

      if ((Transport != 1) && (Transport == 2) &&
          (BtSetVisibility((char)Value) != 2))
      {
        Status = DISPATCH_BUSY;
      }
      break;

    /*  3: start or stop scanning.  */
    case 3:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      ValuePtr     = (char *)PrimParPointer();
      Value        = (unsigned char)*ValuePtr;

      if (Transport == 2)
      {
        if (Value == 0)
        {
          if (BtStopScan() != 2)
          {
            Status = DISPATCH_BUSY;
          }
        }
        else
        {
          if (BtStartScan() != 2)
          {
            Status = DISPATCH_BUSY;
          }
        }
      }
      else if ((Transport == 3) && (Value != 0) && (cWiFiScanForAPs() != 2))
      {
        Status = DISPATCH_BUSY;
      }
      break;

    /*  4: reserved.  */
    case 4:
      break;

    /*  5: PIN code or WiFi passphrase.  */
    case 5:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Name         = (char *)PrimParPointer();
      ValuePtr     = (char *)PrimParPointer();

      if (Transport == 2)
      {
        if (cBtSetPin((char *)ValuePtr) != 2)
        {
          Status = DISPATCH_BUSY;
        }
      }
      else if ((Transport == 3) &&
               (cWiFiGetIndexFromName(Name, (unsigned char *)&Value) == 0))
      {
        cWiFiMakePsk(Name, (char *)ValuePtr, (int)Value);
        Status = DISPATCH_BUSY;
      }
      break;

    /*  6: passkey.  */
    case 6:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();
      Value        = *Group;

      if ((Transport == 2) && (cBtSetPasskey(Value) != 2))
      {
        Status = DISPATCH_BUSY;
      }
      break;

    /*  7: connect or disconnect.  */
    case 7:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Name         = (char *)PrimParPointer();
      ValuePtr     = (char *)PrimParPointer();
      Value        = (unsigned char)*ValuePtr;

      if (Transport == 2)
      {
        if (Value == 0)
        {
          if (cBtDisconnect(Name) != 2)
          {
            Status = DISPATCH_BUSY;
          }
        }
        else
        {
          if (cBtConnect(Name) != 2)
          {
            Status = DISPATCH_BUSY;
          }
        }
      }
      else if ((Transport == 3) && (Value != 0) &&
               (cWiFiGetIndexFromName(Name, (unsigned char *)&Value) == 0))
      {
        cWiFiConnectToAp((int)Value);
        Status = DISPATCH_BUSY;
      }
      break;

    /*  8: the brick name.  Also written to settings/ and to the kernel. */
    case 8:
      Name   = (char *)PrimParPointer();
      Length = (unsigned char)strlen(Name);

      if ((ValidateString(Name, 1) == 0) &&
          (strlen(Name) < 0x77) &&
          (BtSetName(Name, Length + 1) != 2))
      {
        File = fopen("./settings/BrickName", "w");

        if (File != NULL)
        {
          fwrite(Name, 1, Length + 1, File);
          fwrite(&NewLine, 1, 1, File);
          fclose(File);
        }

        snprintf(ComInstance.BrickName, NAME_MAX_LEN, "%s", Name);
        sethostname(Name, Length + 1);

        Status = DISPATCH_BUSY;
      }
      break;

    /*  9: move an access point up in the list.  */
    case 9:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      ValuePtr     = (char *)PrimParPointer();

      if ((Transport != 2) && (Transport == 3))
      {
        cWiFiMoveUpInList((int)*ValuePtr);
        Status = DISPATCH_BUSY;
      }
      break;

    /*  10: move an access point down in the list.  */
    case 10:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      ValuePtr     = (char *)PrimParPointer();

      if ((Transport != 2) && (Transport == 3))
      {
        cWiFiMoveDownInList((int)*ValuePtr);
        Status = DISPATCH_BUSY;
      }
      break;

    /*  11: encryption of an access point.  */
    case 0x0B:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Name         = (char *)PrimParPointer();
      ValuePtr     = (char *)PrimParPointer();

      if ((Transport != 2) && (Transport == 3))
      {
        if (*ValuePtr == 0)
        {
          cWiFiSetEncryptToNone(cWiFiGetApListSize());
        }
        else
        {
          unsigned char  Index = 0;

          cWiFiGetIndexFromName(Name, &Index);
          cWiFiSetEncryptToWpa2(Index);
        }

        Status = DISPATCH_BUSY;
      }
      break;

    /*  12: add a name to the access point list.  */
    case 0x0C:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Name         = (char *)PrimParPointer();

      if ((Transport != 2) && (Transport == 3))
      {
        cWiFiSetName(Name, cWiFiGetApListSize());
        cWiFiIncApListSize();
        Status = DISPATCH_BUSY;
      }
      break;

    /*  13: Bluetooth mode 2.  */
    case 0x0D:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();

      if ((Transport == 2) && (BtSetMode2((char)*Group) != 2))
      {
        Status = DISPATCH_BUSY;
      }
      break;

    default:
      break;
  }

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  Bytecode COM_GET                                                   */
/*                                                                     */
/*  Mirror image of cComSet: the first parameter selects the query, the */
/*  transport selects the source, and the results are written back into */
/*  the bytecode's variables.
 * ------------------------------------------------------------------ */

void cComGet(void)
{
  unsigned int   Status = DISPATCH_OK;
  unsigned char *Group;
  unsigned char  Query;
  unsigned char *TransportPtr;
  char           Transport;
  unsigned char  Value   = 0;
  unsigned char  Value2  = 0;
  unsigned char  Value3  = 0;
  unsigned char  Flag    = 0;
  char          *Name;
  char          *Buffer;
  char           MaxLen;
  unsigned char  Connected = 0;
  unsigned char  Paired    = 0;
  unsigned char  Type      = 0;
  unsigned char  Flags;
  short          ProgramId = CurrentProgramId();
  int            Result;

  Group = (unsigned char *)PrimParPointer();
  Query = *Group;

  switch (Query)
  {
    /*  1: is the radio on?  */
    case 1:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;

      if (Transport == 2)
      {
        if (BtGetOnOff(&Value) != 2)
        {
          Status = DISPATCH_BUSY;
        }
      }
      else if (Transport == 3)
      {
        if (cWiFiGetOnStatus() == 0)
        {
          Value = 1;
        }

        Status = DISPATCH_BUSY;
      }

      *(unsigned char *)PrimParPointer() = Value;
      break;

    /*  2: visibility.  */
    case 2:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;

      if (Transport < 4)
      {
        Value  = (unsigned char)BtGetVisibility();
        Status = DISPATCH_BUSY;
      }

      *(unsigned char *)PrimParPointer() = Value;
      break;

    /*  3: reserved.  */
    case 3:
      break;

    /*  4: connection status.  */
    case 4:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();

      if (Transport == 2)
      {
        if (ComInstance.DownloadBusy == 0)
        {
          Value = (unsigned char)cBtGetHciBusyFlag();
        }
        else
        {
          Value = ComInstance.DownloadBusy;
        }

        Status = DISPATCH_BUSY;
      }
      else if (Transport == 3)
      {
        Value  = (unsigned char)cWiFiGetStatus();
        Status = DISPATCH_BUSY;
      }

      *(unsigned char *)PrimParPointer() = Value;
      break;

    /*  5: the default PIN code.  */
    case 5:
      PrimParPointer();                      /* transport, ignored */
      Name   = (char *)PrimParPointer();
      Group  = (unsigned char *)PrimParPointer();
      MaxLen = (char)*Group;
      Buffer = (char *)PrimParPointer();

      snprintf(Buffer, (int)MaxLen, "%s", "1234");

      Status = DISPATCH_BUSY;
      break;

    /*  6, 7: reserved.  */
    case 6:
    case 7:
      break;

    /*  8: number of discovered devices.  */
    case 8:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;

      if (Transport == 2)
      {
        Value  = cBtGetNoOfSearchListEntries();
        Status = DISPATCH_BUSY;
      }
      else if (Transport == 3)
      {
        Value  = cWiFiGetApListSize();
        Status = DISPATCH_BUSY;
      }

      *(unsigned char *)PrimParPointer() = Value;
      break;

    /*  9: one discovered device.  */
    case 9:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();
      {
        char  Index = (char)*Group;

        Group  = (unsigned char *)PrimParPointer();
        MaxLen = (char)*Group;
        Buffer = (char *)PrimParPointer();

        if (ProgramId >= 0)
        {
          if (MaxLen == -1)
          {
            MaxLen = 'x';
          }

          Buffer = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
        }

        if (Transport == 2)
        {
          Paired    = 0;
          Connected = 0;
          Type      = 6;
          Flag      = 1;

          if (Buffer != NULL)
          {
            cBtGetSearchListEntry(Index, &Connected, &Type, &Paired,
                                  Buffer, (int)MaxLen);
          }

          Status = DISPATCH_BUSY;
        }
        else if (Transport == 3)
        {
          Paired    = 0;
          Connected = 0;
          Type      = 0;
          Flag      = 0;

          if (Buffer != NULL)
          {
            cWiFiGetName(Buffer, (int)Index, MaxLen);

            Flags = cWiFiGetFlags((int)Index);

            if ((Flags & 1) != 0)
            {
              Flag = 1;
            }
            if ((Flags & 2) != 0)
            {
              Connected = 1;
            }
            if ((Flags & 8) != 0)
            {
              Paired = 1;
            }
            if ((Flags & 4) != 0)
            {
              Type = 1;
            }
          }

          Status = DISPATCH_BUSY;
        }
      }

      *(unsigned char *)PrimParPointer() = Paired;
      *(unsigned char *)PrimParPointer() = Connected;
      *(unsigned char *)PrimParPointer() = Type;
      *(unsigned char *)PrimParPointer() = Flag;
      break;

    /*  10: number of paired devices.  */
    case 10:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;

      if ((Transport != 1) && (Transport == 2))
      {
        Value  = cBtGetNoOfDevListEntries();
        Status = DISPATCH_BUSY;
      }

      *(unsigned char *)PrimParPointer() = Value;
      break;

    /*  11: one paired device.  */
    case 0x0B:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();
      {
        char  Index = (char)*Group;

        Group  = (unsigned char *)PrimParPointer();
        MaxLen = (char)*Group;
        Buffer = (char *)PrimParPointer();

        if (ProgramId >= 0)
        {
          if (MaxLen == -1)
          {
            MaxLen = 'x';
          }

          Buffer = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
        }

        if (Transport == 2)
        {
          Paired    = 1;
          Connected = 0;
          Type      = 6;

          if (Buffer != NULL)
          {
            cBtGetDevListEntry(Index, &Connected, &Type, Buffer, (int)MaxLen);
          }

          Status = DISPATCH_BUSY;
        }
        else if (Transport == 3)
        {
          Paired    = 0;
          Connected = 0;
          Type      = 0;

          if (Buffer != NULL)
          {
            cWiFiGetName(Buffer, (int)Index, MaxLen);

            Flags = cWiFiGetFlags((int)Index);

            if ((Flags & 2) != 0)
            {
              Connected = 1;
            }
            if ((Flags & 8) != 0)
            {
              Paired = 1;
            }
            if ((Flags & 4) != 0)
            {
              Type = 1;
            }
          }

          Status = DISPATCH_BUSY;
        }
      }

      *(unsigned char *)PrimParPointer() = Paired;
      *(unsigned char *)PrimParPointer() = Connected;
      *(unsigned char *)PrimParPointer() = Type;
      break;

    /*  12: the Bluetooth address of this brick.  */
    case 0x0C:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();
      MaxLen       = (char)*Group;
      Buffer       = (char *)PrimParPointer();

      if ((Transport != 1) && (Transport == 2))
      {
        if (ProgramId >= 0)
        {
          if (MaxLen == -1)
          {
            MaxLen = 13;
          }

          Buffer = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
        }

        if (Buffer != NULL)
        {
          cBtGetId(Buffer, MaxLen);
        }

        Status = DISPATCH_BUSY;
      }
      break;

    /*  13: the brick name.  */
    case 0x0D:
      Group  = (unsigned char *)PrimParPointer();
      MaxLen = (char)*Group;
      Buffer = (char *)PrimParPointer();

      if (ProgramId >= 0)
      {
        if (MaxLen == -1)
        {
          MaxLen = 'x';
        }

        Buffer = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
      }

      if (Buffer != NULL)
      {
        snprintf(Buffer, (int)MaxLen, "%s", cComBrickName);
      }

      Status = DISPATCH_BUSY;
      break;

    /*  14: WiFi SSID, MAC and IP.  */
    case 0x0E:
    {
      char  *Ssid;
      char  *Mac;
      char  *Ip;

      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();
      MaxLen       = (char)*Group;
      Ssid         = (char *)PrimParPointer();

      if (ProgramId >= 0)
      {
        if (MaxLen == -1)
        {
          MaxLen = 'x';
        }

        Ssid = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
      }

      Mac = (char *)PrimParPointer();

      if (ProgramId >= 0)
      {
        if (MaxLen == -1)
        {
          MaxLen = 'x';
        }

        Mac = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
      }

      Ip = (char *)PrimParPointer();

      if (ProgramId >= 0)
      {
        if (MaxLen == -1)
        {
          MaxLen = 'x';
        }

        Ip = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
      }

      if ((Transport != 2) && (Transport == 3) &&
          (Ssid != NULL) && (Mac != NULL) && (Ip != NULL))
      {
        if (cWiFiGetOnStatus() == 0)
        {
          Flags = cWiFiGetFlags(0);

          if ((Flags & 2) == 0)
          {
            cWiFiGetMyMacAddr(Mac);
            snprintf(Ssid, (int)MaxLen, "%s", "NONE");
            snprintf(Ip, 3, "%s", "??");
          }
          else
          {
            cWiFiGetIpAddr(Ip);
            cWiFiGetMyMacAddr(Mac);
            cWiFiGetName(Ssid, 0, MaxLen);
          }
        }
        else
        {
          snprintf(Mac, 3, "%s", "??");
          snprintf(Ssid, (int)MaxLen, "%s", "NONE");
          snprintf(Ip, 3, "%s", "??");
        }
      }

      Status = DISPATCH_BUSY;
      break;
    }

    /*  15: is the radio hardware present?  */
    case 0x0F:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;

      if (Transport == 2)
      {
        Value = 1;
      }
      else if (Transport == 3)
      {
        if (cWiFiKnownDongleAttached() == 0)
        {
          Value = 1;
        }
      }
      else if (Transport == 1)
      {
        Value = 1;
      }

      *(unsigned char *)PrimParPointer() = Value;
      Status = DISPATCH_BUSY;
      break;

    /*  16: reserved.  */
    case 0x10:
      PrimParPointer();
      PrimParPointer();

      if ((Transport != 2) && (Transport == 3))
      {
        Status = DISPATCH_BUSY;
      }

      *(unsigned char *)PrimParPointer() = Value3;
      break;

    /*  17: number of active connections.  */
    case 0x11:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;

      if (Transport == 2)
      {
        Value  = cBtGetNoOfConnListEntries();
        Status = DISPATCH_BUSY;
      }
      else if ((Transport == 3) || (Transport == 1))
      {
        Status = DISPATCH_BUSY;
      }

      *(unsigned char *)PrimParPointer() = Value;
      break;

    /*  18: one active connection.  */
    case 0x12:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();
      {
        char  Index = (char)*Group;

        Group  = (unsigned char *)PrimParPointer();
        MaxLen = (char)*Group;
        Buffer = (char *)PrimParPointer();

        if (ProgramId >= 0)
        {
          if (MaxLen == -1)
          {
            MaxLen = 'x';
          }

          Buffer = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
        }

        if (Transport == 2)
        {
          if (Buffer != NULL)
          {
            cBtGetConnListEntry(Index, Buffer, (int)MaxLen, &Connected);
            *(unsigned char *)PrimParPointer() = Connected;
          }

          Status = DISPATCH_BUSY;
        }
        else if ((Transport == 3) || (Transport == 1))
        {
          Status = DISPATCH_BUSY;
        }
      }
      break;

    /*  19: the incoming pairing request.  */
    case 0x13:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;
      Group        = (unsigned char *)PrimParPointer();
      MaxLen       = (char)*Group;
      Buffer       = (char *)PrimParPointer();

      if (ProgramId >= 0)
      {
        if (MaxLen == -1)
        {
          MaxLen = 'x';
        }

        Buffer = (char *)VmMemoryResize((int)ProgramId, (int)MaxLen);
      }

      if ((Transport != 1) && (Transport == 2))
      {
        if (Buffer != NULL)
        {
          cBtGetIncoming(Buffer, &Paired, MaxLen);
        }

        *(unsigned char *)PrimParPointer() = Paired;
        Status = DISPATCH_BUSY;
      }
      break;

    /*  20: Bluetooth mode 2.  */
    case 0x14:
      TransportPtr = (unsigned char *)PrimParPointer();
      Transport    = (char)*TransportPtr;

      if ((Transport == 2) && (BtGetMode2(&Value2) != 2))
      {
        Status = DISPATCH_BUSY;
      }

      *(unsigned char *)PrimParPointer() = Value2;
      break;

    default:
      break;
  }

  (void)Result;
  (void)Name;
  (void)Value3;

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  Bytecode COM SYSTEM COMMAND                                        */
/*                                                                     */
/*  The file transfer protocol between lms2012 and whatever is on the  */
/*  other end of a channel - the PC over USB, the PC over Bluetooth,   */
/*  or another brick down the daisy chain.  It is the largest single   */
/*  function in the firmware (12 KB) because it is a 17-way switch     */
/*  over the command byte, each branch doing its own framing.          */
/*                                                                     */
/*  Command   Direction   Meaning                                     */
/*   0x92    PC -> brick  open a file for writing                     */
/*   0x93    PC -> brick  continue writing                            */
/*   0x94    brick -> PC  open a file for reading (size limited)      */
/*   0x95    brick -> PC  continue reading                            */
/*   0x96    PC -> brick  open a file, wait for the memory subsystem   */
/*   0x97    PC -> brick  continue, seek to the written offset first   */
/*   0x98    either       close a file                                */
/*   0x99    brick -> PC  list a directory                            */
/*   0x9A    brick -> PC  continue listing                            */
/*   0x9B    either       create a directory                          */
/*   0x9C    either       remove a file or directory                  */
/*   0x9D    brick -> PC  which file handles are open                 */
/*   0x9E    brick -> us  a mailbox write relayed from downstream     */
/*   0x9F    PC -> brick  register a trusted Bluetooth device         */
/*   0xA0    PC -> brick  enter firmware update mode and reboot       */
/*   0xA1    PC -> brick  set the bundle id                           */
/*   0xA2    PC -> brick  set the bundle seed id                      */
/*                                                                     */
/*  The reply always has the same first four bytes: length, sequence,  */
/*  3 (reply), then the command byte back at +5 and the status at +6.  */
/* ------------------------------------------------------------------ */

/*  Receive-side words, addressed the way the original does.  */
#define   RX_WRITEPOS   (*(unsigned int  *)((unsigned char *)Rx + 0x400))
#define   RX_DONEPOS    (*(unsigned int  *)((unsigned char *)Rx + 0x404))
#define   RX_TOTAL      (*(unsigned int  *)((unsigned char *)Rx + 0x408))
#define   RX_HANDLE     (*(COM_HANDLE   **)((unsigned char *)Rx + 0x40C))
#define   RX_HANDLEIDX  (*(unsigned char *)((unsigned char *)Rx + 0x410))
#define   RX_STATE      (*(unsigned char *)((unsigned char *)Rx + 0x411))
#define   RX_MODE       (*(unsigned char *)((unsigned char *)Rx + 0x416))

/*  Transmit-side words.  */
#define   TX_DOWNLOADTOTAL (*(unsigned int  *)((unsigned char *)Tx + 0x400))
#define   TX_FRAMELEN      (*(unsigned int  *)((unsigned char *)Tx + 0x404))
#define   TX_DOWNLOADSENT  (*(unsigned int  *)((unsigned char *)Tx + 0x408))
#define   TX_BUFFERSIZE    (*(unsigned int  *)((unsigned char *)Tx + 0x40C))
#define   TX_HANDLE        (*(COM_HANDLE   **)((unsigned char *)Tx + 0x410))
#define   TX_HANDLEIDX     (*(unsigned char *)((unsigned char *)Tx + 0x414))
#define   TX_MODE          (*(unsigned char *)((unsigned char *)Tx + 0x416))
#define   TX_PHASE         (*(unsigned char *)((unsigned char *)Tx + 0x417))
#define   TX_INFLIGHT      (*(unsigned char *)((unsigned char *)Tx + 0x418))

#define   TX_STATUS        (*(unsigned char *)((unsigned char *)Tx + 6))

/*  Start a reply: length, sequence, "reply", command, status 0.  */
#define   REPLY_HEAD(Len, Cmd)                          \
  do {                                                  \
    Tx->Length   = (Len);                               \
    Tx->Sequence = Rx->Sequence;                        \
    Tx->Command  = 3;                                   \
    ((unsigned char *)Tx)[5] = (Cmd);                   \
    TX_STATUS = 0;                                      \
  } while (0)

#define   REPLY_FAIL(Cmd, Code)                         \
  do {                                                  \
    Tx->Command = 5;                                    \
    TX_STATUS   = (Code);                               \
  } while (0)


void cComSystemCommand(unsigned short *RxRaw, unsigned short *TxRaw)
{
  COM_CHANNEL_RX *Rx = (COM_CHANNEL_RX *)RxRaw;
  COM_CHANNEL_TX *Tx = (COM_CHANNEL_TX *)TxRaw;
  COM_HANDLE     *H;
  unsigned char  *Req = (unsigned char *)Rx;
  char            Command;
  char            Handle;
  unsigned int    Chunk;
  unsigned int    Want;
  unsigned int    Header;
  unsigned int    Offset;
  unsigned int    Total;
  unsigned int    i;
  unsigned int    j;
  int             Got;
  char            Buffer[0x162];
  char            Path[0x78];
  char            Entry[0x77];
  unsigned int    Length;
  unsigned char   Slot;
  char            More;

  Command = (char)Req[5];

  switch (Command)
  {
    /* ------------------------------------------------------------ */
    /*  0x92  open a file for writing                               */
    /* ------------------------------------------------------------ */
    case 0x92:
      Handle = (char)cComGetHandle((char *)Req + 10);

      RX_HANDLE = &ComInstance.Handle[(unsigned char)Handle];

      REPLY_HEAD(6, 0x92);
      ((unsigned char *)Tx)[7] = (unsigned char)Handle;

      if (Handle < 0)
      {
        REPLY_FAIL(0x92, 4);
        ((unsigned char *)Tx)[7] = 0xFF;
        TX_FRAMELEN = 8;
        TX_BUFFERSIZE = 0;
        break;
      }

      H = RX_HANDLE;

      H->Total = (unsigned int)Req[6]
               | ((unsigned int)Req[7] << 8)
               | ((unsigned int)Req[8] << 16)
               | ((unsigned int)Req[9] << 24);

      if (cComCheckForSpace(H->Path, H->Total) != 0)
      {
        cComFreeHandle((char)Handle);
        REPLY_FAIL(0x92, 9);
        ((unsigned char *)Tx)[7] = 0xFF;
        TX_FRAMELEN = 8;
        TX_BUFFERSIZE = 0;
        break;
      }

      H->NameOffset = 0;
      H->Sent       = 0;

      /*  Create every directory on the way.  */
      for (i = 0; (H->Path[i] != 0) && (i < 0x76); i++)
      {
        Path[i] = H->Path[i];

        if (Path[i] == '/')
        {
          Path[i + 1] = 0;

          if ((strcmp("~/", Path) != 0) &&
              (strcmp("../", Path) != 0) &&
              (mkdir(Path, 0777) == 0))
          {
            chmod(Path, 0777);
          }
        }
      }

      H->File = open(H->Path, O_WRONLY | O_CREAT | O_TRUNC | O_LARGEFILE, 0666);

      if (H->File < 0)
      {
        cComFreeHandle((char)Handle);
        REPLY_FAIL(0x92, 1);
        ((unsigned char *)Tx)[7] = 0xFF;
        TX_FRAMELEN = 8;
        TX_BUFFERSIZE = 0;
        break;
      }

      Header = (unsigned int)strlen((char *)Req + 10) + 11;

      RX_WRITEPOS = (unsigned int)(*RxRaw - Header) + 2;

      if ((RX->DownloadTotal - 2) < (unsigned int)*RxRaw)
      {
        Chunk   = RX->DownloadTotal - Header;
        RX_STATE = 7;
      }
      else
      {
        Chunk   = RX_WRITEPOS;
        RX_STATE = 6;
      }

      TX_FRAMELEN   = 8;
      TX_BUFFERSIZE = 0;

      if (H->Total < Chunk)
      {
        TX_STATUS = 9;
        Chunk     = H->Total;
      }

      write(H->File, Req + Header, Chunk);

      /*  The first chunk resets the per-chunk counter at +0x88 and adds
       *  to the running offset at +0x84; the continue handlers only add
       *  to +0x88.
       */
      H->NameOffset += Chunk;
      H->Sent        = Chunk;
      RX_DONEPOS     = Chunk;

      if (H->Total <= H->Sent)
      {
        cComCloseFileHandle(&H->File);
        chmod(H->Path, 0777);
        cComFreeHandle((char)Handle);
        TX_STATUS = 8;
        RX_STATE  = 6;
      }
      break;

    /* ------------------------------------------------------------ */
    /*  0x93  continue writing                                      */
    /* ------------------------------------------------------------ */
    case 0x93:
      Handle = (char)Req[6];

      REPLY_HEAD(6, 0x93);
      ((unsigned char *)Tx)[7] = (unsigned char)Handle;

      if ((Handle < 0) || (ComInstance.Handle[(unsigned char)Handle].Path[0] == 0))
      {
        REPLY_FAIL(0x93, 1);
        ((unsigned char *)Tx)[7] = 0xFF;
        TX_FRAMELEN = 8;
        TX_BUFFERSIZE = 0;
        break;
      }

      RX_HANDLEIDX = (unsigned char)Handle;
      RX_HANDLE    = &ComInstance.Handle[(unsigned char)Handle];
      H            = RX_HANDLE;

      if (H->File < 0)
      {
        REPLY_FAIL(0x93, 10);
        ((unsigned char *)Tx)[7] = 0xFF;
        TX_FRAMELEN = 8;
        TX_BUFFERSIZE = 0;
        cComFreeHandle((char)Handle);
        break;
      }

      RX_WRITEPOS = *RxRaw - 5;
      RX_DONEPOS  = 0;

      if ((RX->DownloadTotal - 2) < (unsigned int)*RxRaw)
      {
        Chunk    = RX->DownloadTotal - 7;
        RX_STATE = 7;
      }
      else
      {
        Chunk    = RX_WRITEPOS;
        RX_STATE = 6;
      }

      TX_FRAMELEN   = 8;
      TX_BUFFERSIZE = 0;

      if (H->Total < (H->Sent + RX_WRITEPOS))
      {
        Chunk = H->Total - H->Sent;
      }

      write(H->File, Req + 7, Chunk);
      H->Sent     += Chunk;
      RX_DONEPOS   = Chunk;

      if (H->Total <= H->Sent)
      {
        cComCloseFileHandle(&H->File);
        chmod(H->Path, 0777);
        cComFreeHandle((char)Handle);
        TX_STATUS = 8;
      }
      break;

    /* ------------------------------------------------------------ */
    /*  0x94  open a file for reading                               */
    /* ------------------------------------------------------------ */
    case 0x94:
      Handle = (char)cComGetHandle((char *)Req + 8);

      TX_HANDLE    = &ComInstance.Handle[(unsigned char)Handle];
      TX_HANDLEIDX = (unsigned char)Handle;

      REPLY_HEAD(10, 0x94);
      ((unsigned char *)Tx)[11] = (unsigned char)Handle;

      if (Handle < 0)
      {
        REPLY_FAIL(0x94, 4);
        ((unsigned char *)Tx)[11] = 0xFF;
        TX_FRAMELEN = 0x0C;
        TX_BUFFERSIZE = 0;
        break;
      }

      Want = (unsigned int)Req[6];
      H    = TX_HANDLE;

      H->File = open(H->Path, O_RDONLY, 0444);

      if (H->File < 0)
      {
        REPLY_FAIL(0x94, 1);
        ((unsigned char *)Tx)[11] = 0xFF;
        TX_FRAMELEN = 0x0C;
        TX_BUFFERSIZE = 0;
        cComFreeHandle((char)Handle);
        break;
      }

      H->Total = (unsigned int)lseek(H->File, 0, SEEK_END);
      lseek(H->File, 0, SEEK_SET);

      TX_DOWNLOADTOTAL = Want;

      if (H->Total < Want)
      {
        TX_DOWNLOADTOTAL = H->Total;
      }

      if (TX_BUFFERSIZE < (TX_DOWNLOADTOTAL + 0x0C))
      {
        Got       = (int)read(H->File, (unsigned char *)Tx + 0x0C,
                              TX_BUFFERSIZE - 0x0C);
        TX_DONEPOS = TX_BUFFERSIZE - 0x0C;
        TX_MODE    = 1;
      }
      else
      {
        Got        = (int)read(H->File, (unsigned char *)Tx + 0x0C,
                               TX_DOWNLOADTOTAL);
        TX_DONEPOS = TX_DOWNLOADTOTAL + 0x0C;
        TX_MODE    = 0;
      }

      TX_DOWNLOADSENT = (unsigned int)Got;
      H->Sent         = (unsigned int)Got;

      Tx->Length += (unsigned short)TX_DOWNLOADTOTAL;

      ((unsigned char *)Tx)[7]  = (unsigned char)H->Total;
      ((unsigned char *)Tx)[8]  = (unsigned char)(H->Total >> 8);
      ((unsigned char *)Tx)[9]  = (unsigned char)(H->Total >> 16);
      ((unsigned char *)Tx)[10] = (unsigned char)(H->Total >> 24);

      if (H->Total <= H->Sent)
      {
        TX_STATUS = 8;
        cComCloseFileHandle(&H->File);
        cComFreeHandle((char)Handle);
      }
      break;

    /* ------------------------------------------------------------ */
    /*  0x95  continue reading                                      */
    /* ------------------------------------------------------------ */
    case 0x95:
      Handle = (char)Req[6];

      REPLY_HEAD(6, 0x95);
      ((unsigned char *)Tx)[7] = (unsigned char)Handle;

      if ((Handle < 0) || (TX_HANDLE->Path[0] == 0))
      {
        REPLY_FAIL(0x95, 1);
        ((unsigned char *)Tx)[7] = 0xFF;
        TX_FRAMELEN = 8;
        TX_BUFFERSIZE = 0;
        break;
      }

      H = TX_HANDLE;

      if (H->File < 0)
      {
        REPLY_FAIL(0x95, 2);
        ((unsigned char *)Tx)[7] = 0xFF;
        TX_FRAMELEN = 8;
        TX_BUFFERSIZE = 0;
        cComFreeHandle((char)Handle);
        break;
      }

      Want = (unsigned int)*(unsigned short *)(Req + 7);

      if (Want < (H->Total - H->Sent))
      {
        TX_DOWNLOADTOTAL = Want;
      }
      else
      {
        TX_DOWNLOADTOTAL = H->Total - H->Sent;
        Want             = TX_DOWNLOADTOTAL;
      }

      if (TX_BUFFERSIZE < (Want + 8))
      {
        Got        = (int)read(H->File, (unsigned char *)Tx + 8,
                               TX_BUFFERSIZE - 8);
        TX_DONEPOS = TX_BUFFERSIZE - 8;
        TX_MODE    = 1;
      }
      else
      {
        Got        = (int)read(H->File, (unsigned char *)Tx + 8, Want);
        TX_DONEPOS = Want + 8;
        TX_MODE    = 0;
      }

      TX_DOWNLOADSENT = (unsigned int)Got;
      H->Sent        += (unsigned int)Got;

      Tx->Length += (unsigned short)TX_DOWNLOADTOTAL;

      if (H->Total <= H->Sent)
      {
        TX_STATUS = 8;
        cComCloseFileHandle(&H->File);
        cComFreeHandle((char)Handle);
      }
      break;

    /* ------------------------------------------------------------ */
    /*  0x96  open a file, waiting for the memory subsystem         */
    /* ------------------------------------------------------------ */
    case 0x96:
      Handle = (char)cComGetHandle((char *)Req + 8);

      TX_HANDLE    = &ComInstance.Handle[(unsigned char)Handle];
      TX_HANDLEIDX = (unsigned char)Handle;

      REPLY_HEAD(10, 0x96);
      ((unsigned char *)Tx)[11] = (unsigned char)Handle;

      if (Handle < 0)
      {
        REPLY_FAIL(0x96, 1);
        ((unsigned char *)Tx)[11] = 0xFF;
        TX_FRAMELEN = 0x0C;
        TX_BUFFERSIZE = 0;
        break;
      }

      Want = (unsigned int)Req[6];
      H    = TX_HANDLE;

      H->File = open(H->Path, O_RDONLY, 0444);

      if (H->File < 0)
      {
        REPLY_FAIL(0x96, 2);
        ((unsigned char *)Tx)[11] = 0xFF;
        TX_FRAMELEN = 0x0C;
        TX_BUFFERSIZE = 0;
        cComFreeHandle((char)Handle);
        break;
      }

      H->Total = (unsigned int)lseek(H->File, 0, SEEK_END);
      lseek(H->File, 0, SEEK_SET);

      TX_DOWNLOADTOTAL = Want;

      if (H->Total < Want)
      {
        TX_DOWNLOADTOTAL = H->Total;
      }

      if (TX_BUFFERSIZE < (TX_DOWNLOADTOTAL + 0x0C))
      {
        Got        = (int)read(H->File, (unsigned char *)Tx + 0x0C,
                               TX_BUFFERSIZE - 0x0C);
        TX_DONEPOS = TX_BUFFERSIZE - 0x0C;
        TX_MODE    = 2;
      }
      else
      {
        Got        = (int)read(H->File, (unsigned char *)Tx + 0x0C,
                               TX_DOWNLOADTOTAL);
        TX_DONEPOS = TX_DOWNLOADTOTAL + 0x0C;
        TX_MODE    = 0;
      }

      TX_DOWNLOADSENT = (unsigned int)Got;
      H->Sent         = (unsigned int)Got;

      Tx->Length += (unsigned short)TX_DOWNLOADTOTAL;

      ((unsigned char *)Tx)[7]  = (unsigned char)H->Total;
      ((unsigned char *)Tx)[8]  = (unsigned char)(H->Total >> 8);
      ((unsigned char *)Tx)[9]  = (unsigned char)(H->Total >> 16);
      ((unsigned char *)Tx)[10] = (unsigned char)(H->Total >> 24);

      if ((H->Total <= H->Sent) &&
          (cMemoryCheckOpenWrite(H->Path) == 2))
      {
        TX_STATUS = 8;
        cComCloseFileHandle(&H->File);
        cComFreeHandle((char)Handle);
      }
      break;

    /* ------------------------------------------------------------ */
    /*  0x97  continue reading after seeking to the sent offset     */
    /* ------------------------------------------------------------ */
    case 0x97:
      Handle = (char)Req[6];

      REPLY_HEAD(10, 0x97);
      ((unsigned char *)Tx)[11] = (unsigned char)Handle;

      if ((Handle < 0) || (TX_HANDLE->Path[0] == 0))
      {
        REPLY_FAIL(0x97, 1);
        ((unsigned char *)Tx)[11] = 0xFF;
        TX_FRAMELEN = 0x0C;
        TX_BUFFERSIZE = 0;
        break;
      }

      H = TX_HANDLE;

      if (H->File < 0)
      {
        REPLY_FAIL(0x97, 2);
        ((unsigned char *)Tx)[11] = 0xFF;
        TX_FRAMELEN = 0x0C;
        TX_BUFFERSIZE = 0;
        cComFreeHandle((char)Handle);
        break;
      }

      Want = (unsigned int)*(unsigned short *)(Req + 7);

      lseek(H->File, 0, SEEK_SET);
      H->Total = (unsigned int)lseek(H->File, 0, SEEK_END);
      lseek(H->File, (off_t)H->Sent, SEEK_SET);

      if (Want < (H->Total - H->Sent))
      {
        TX_DOWNLOADTOTAL = Want;
      }
      else
      {
        TX_DOWNLOADTOTAL = H->Total - H->Sent;
        Want             = TX_DOWNLOADTOTAL;
      }

      if (TX_BUFFERSIZE < (Want + 0x0C))
      {
        Got        = (int)read(H->File, (unsigned char *)Tx + 0x0C,
                               TX_BUFFERSIZE - 0x0C);
        TX_DONEPOS = Got + 0x0C;
        TX_MODE    = 2;
      }
      else
      {
        Got        = (int)read(H->File, (unsigned char *)Tx + 0x0C, Want);
        TX_DONEPOS = Got + 0x0C;
        TX_MODE    = 0;
      }

      TX_DOWNLOADSENT = (unsigned int)Got;
      H->Sent        += (unsigned int)Got;

      Tx->Length += (unsigned short)TX_DOWNLOADTOTAL;

      ((unsigned char *)Tx)[7]  = (unsigned char)H->Total;
      ((unsigned char *)Tx)[8]  = (unsigned char)(H->Total >> 8);
      ((unsigned char *)Tx)[9]  = (unsigned char)(H->Total >> 16);
      ((unsigned char *)Tx)[10] = (unsigned char)(H->Total >> 24);

      if ((H->Total <= H->Sent) &&
          (cMemoryCheckOpenWrite(H->Path) == 2))
      {
        TX_STATUS = 8;
        cComCloseFileHandle(&H->File);
        cComFreeHandle((char)Handle);
      }
      break;

    /* ------------------------------------------------------------ */
    /*  0x98  close a file                                          */
    /* ------------------------------------------------------------ */
    case 0x98:
      Handle = (char)Req[6];

      REPLY_HEAD(6, 0x98);
      ((unsigned char *)Tx)[7] = (unsigned char)Handle;

      if (cComFreeHandle(Handle) == 1)
      {
        cComCloseFileHandle(&ComInstance.Handle[(unsigned char)Handle].File);
      }
      else
      {
        REPLY_FAIL(0x98, 1);
      }

      TX_FRAMELEN   = 8;
      TX_BUFFERSIZE = 0;
      break;

    /* ------------------------------------------------------------ */
    /*  0x99  list a directory                                      */
    /* ------------------------------------------------------------ */
    case 0x99:
      Handle = (char)cComGetHandle("ListFileHandle");

      TX_HANDLE    = &ComInstance.Handle[(unsigned char)Handle];
      TX_HANDLEIDX = (unsigned char)Handle;

      REPLY_HEAD(10, 0x99);
      ((unsigned char *)Tx)[11] = (unsigned char)Handle;

      TX_DOWNLOADTOTAL = 0;
      TX_DONEPOS       = 0;

      if (Handle < 0)
      {
        REPLY_FAIL(0x99, 10);
        ((unsigned char *)Tx)[7]  = 0;
        ((unsigned char *)Tx)[8]  = 0;
        ((unsigned char *)Tx)[9]  = 0;
        ((unsigned char *)Tx)[10] = 0;
        ((unsigned char *)Tx)[11] = 0xFF;
        TX_FRAMELEN   = 0x0C;
        TX_BUFFERSIZE = 0;
        break;
      }

      Want = (unsigned int)Req[6];
      H    = TX_HANDLE;

      snprintf(Tx->Path, 0x78, "%s", (char *)Req + 8);

      Got      = scandir(Tx->Path, (struct dirent ***)&H->Names, NULL, NULL);
      H->File  = Got;

      if (Got < 1)
      {
        if (Got == 0)
        {
          ((unsigned char *)Tx)[7]  = 0;
          ((unsigned char *)Tx)[8]  = 0;
          ((unsigned char *)Tx)[9]  = 0;
          ((unsigned char *)Tx)[10] = 0;
        }
        else
        {
          REPLY_FAIL(0x99, 10);
          ((unsigned char *)Tx)[7]  = 0;
          ((unsigned char *)Tx)[8]  = 0;
          ((unsigned char *)Tx)[9]  = 0;
          ((unsigned char *)Tx)[10] = 0;
        }

        ((unsigned char *)Tx)[11] = 0xFF;
        TX_FRAMELEN   = 0x0C;
        TX_BUFFERSIZE = 0;
        cComFreeHandle((char)Handle);
        break;
      }

      /*  Total size of the listing: files carry an md5 and a size,
       *  directories just their name.
       */
      Total = 0;

      for (i = (unsigned int)H->File; i != 0; i--)
      {
        unsigned char *D = (unsigned char *)H->Names[i - 1];

        if ((D[10] == 8) || (D[10] == 4) || (D[10] == '\n'))
        {
          unsigned int  NameLen = (unsigned int)strlen((char *)D + 11);

          if (D[10] == 8)
          {
            Total += NameLen + 0x2A;
          }
          else
          {
            Total += NameLen + 1;
          }

          Total += 1;
        }
      }

      H->Total = Total;

      ((unsigned char *)Tx)[7]  = (unsigned char)Total;
      ((unsigned char *)Tx)[8]  = (unsigned char)(Total >> 8);
      ((unsigned char *)Tx)[9]  = (unsigned char)(Total >> 16);
      ((unsigned char *)Tx)[10] = (unsigned char)(Total >> 24);

      TX_DOWNLOADTOTAL = Want;
      TX_DONEPOS       = 0;
      H->Sent          = 0;
      H->NameOffset    = 0;

      if (Total < Want)
      {
        TX_DOWNLOADTOTAL = Total;
        TX_STATUS        = 8;
      }

      i = (unsigned int)H->File;

      if (TX_BUFFERSIZE < (TX_DOWNLOADTOTAL + 0x0C))
      {
        Chunk      = TX_BUFFERSIZE - 0x0C;
        TX_DONEPOS = TX_BUFFERSIZE;
        TX_MODE    = 3;
      }
      else
      {
        Chunk      = TX_DOWNLOADTOTAL;
        TX_DONEPOS = TX_DOWNLOADTOTAL + 0x0C;
        TX_MODE    = 0;
      }

      More   = 1;
      Offset = 0;

      while (More != 0)
      {
        unsigned char *Dst = (unsigned char *)Tx + 0x0C + Offset;

        i--;

        cComGetNameFromScandirList(H->Names[i], Buffer, &Length, Tx->Path);

        if (Length != 0)
        {
          if (Chunk < (Length + Offset))
          {
            H->NameOffset = Chunk - Offset;

            memcpy(Dst, Buffer, H->NameOffset);

            Offset       += H->NameOffset;
            H->File       = (int)i;
            More          = 0;
          }
          else
          {
            memcpy(Dst, Buffer, Length);

            Offset += Length;
            free(H->Names[i]);

            if (Chunk == Offset)
            {
              H->NameOffset = 0;
              H->File       = (int)i;
              More          = 0;
            }
          }
        }
      }

      TX_DONEPOS = Offset;
      H->Sent    = Offset;

      if (H->Total <= H->Sent)
      {
        TX_STATUS = 8;
        cComFreeHandle((char)Handle);
      }

      Tx->Length += (unsigned short)TX_DOWNLOADTOTAL;
      break;

    /* ------------------------------------------------------------ */
    /*  0x9A  continue listing                                      */
    /* ------------------------------------------------------------ */
    case 0x9A:
      Handle = (char)Req[6];

      REPLY_HEAD(6, 0x9A);
      ((unsigned char *)Tx)[7] = (unsigned char)Handle;

      Want = (unsigned int)*(unsigned short *)(Req + 7);

      if (TX_HANDLE->File < 0)
      {
        REPLY_FAIL(0x9A, 10);
        ((unsigned char *)Tx)[7] = 0xFF;
        TX_DOWNLOADTOTAL = 0;
        TX_DONEPOS       = 0;
        TX_FRAMELEN      = 8;
        TX_BUFFERSIZE    = 0;
        cComFreeHandle((char)Handle);
        break;
      }

      H = TX_HANDLE;
      j = (unsigned int)H->File;

      TX_DOWNLOADTOTAL = Want;
      TX_DONEPOS       = 0;

      if ((H->Total - H->Sent) <= Want)
      {
        TX_DOWNLOADTOTAL = H->Total - H->Sent;
        TX_STATUS        = 8;
      }

      if (TX_BUFFERSIZE < (TX_DOWNLOADTOTAL + 8))
      {
        Chunk      = TX_BUFFERSIZE - 8;
        TX_DONEPOS = TX_BUFFERSIZE;
        TX_MODE    = 3;
      }
      else
      {
        Chunk      = TX_DOWNLOADTOTAL;
        TX_DONEPOS = TX_DOWNLOADTOTAL + 8;
        TX_MODE    = 0;
      }

      Offset = 0;
      More   = 1;

      if ((H->NameOffset != 0) &&
          (cComGetNameFromScandirList(H->Names[j], Buffer, &Length,
                                      Tx->Path), Length != 0))
      {
        unsigned int  Left = Length - H->NameOffset;

        if (Chunk < Left)
        {
          memcpy((unsigned char *)Tx + 8 + Offset,
                 Buffer + H->NameOffset, Chunk);

          Offset       += Chunk;
          H->File       = (int)j;
          H->NameOffset += Offset;
          More          = 0;
        }
        else
        {
          memcpy((unsigned char *)Tx + 8 + Offset,
                 Buffer + H->NameOffset, Left);

          Offset += Left;
          free(H->Names[j]);

          if (Left == Chunk)
          {
            More          = 0;
            H->NameOffset = 0;
          }
          else
          {
            More = 1;
          }
        }
      }

      while ((j != 0) && (More != 0))
      {
        j--;

        cComGetNameFromScandirList(H->Names[j], Buffer, &Length, Tx->Path);

        if (Chunk < (Length + Offset))
        {
          H->NameOffset = Chunk - Offset;

          memcpy((unsigned char *)Tx + 8 + Offset, Buffer, H->NameOffset);

          Offset += H->NameOffset;
          H->File = (int)j;
          More    = 0;
        }
        else
        {
          memcpy((unsigned char *)Tx + 8 + Offset, Buffer, Length);

          Offset += Length;
          free(H->Names[j]);

          if (Chunk == Offset)
          {
            H->NameOffset = 0;
            H->File       = (int)j;
            More          = 0;
          }
        }
      }

      TX_DONEPOS = Offset;
      H->Sent   += Offset;

      if (H->Total <= H->Sent)
      {
        TX_STATUS = 8;
        cComFreeHandle((char)Handle);
      }

      Tx->Length += (unsigned short)TX_DOWNLOADTOTAL;
      break;

    /* ------------------------------------------------------------ */
    /*  0x9B  create a directory                                    */
    /* ------------------------------------------------------------ */
    case 0x9B:
      REPLY_HEAD(5, 0x9B);

      snprintf(Path, 0x78, "%s", (char *)Req + 6);

      if (mkdir(Path, 0777) == 0)
      {
        chmod(Path, 0777);
        SetUiUpdate();
      }
      else
      {
        REPLY_FAIL(0x9B, 5);
      }

      TX_FRAMELEN   = 7;
      TX_BUFFERSIZE = 0;
      break;

    /* ------------------------------------------------------------ */
    /*  0x9C  remove a file or directory                            */
    /* ------------------------------------------------------------ */
    case 0x9C:
      REPLY_HEAD(5, 0x9C);

      snprintf(Path, 0x3C, "%s", (char *)Req + 6);

      if (remove(Path) == 0)
      {
        SetUiUpdate();
      }
      else
      {
        REPLY_FAIL(0x9C, 5);
      }

      TX_FRAMELEN   = 7;
      TX_BUFFERSIZE = 0;
      break;

    /* ------------------------------------------------------------ */
    /*  0x9D  which file handles are open                           */
    /* ------------------------------------------------------------ */
    case 0x9D:
      REPLY_HEAD(5, 0x9D);

      for (i = 0; i < 9; i++)
      {
        ((unsigned char *)Tx)[9 + i] = 0;

        for (j = 0; j < 8; j++)
        {
          if (ComInstance.Handle[i * 8 + j].Pad8C != 0)
          {
            ((unsigned char *)Tx)[9 + i] |= (unsigned char)(1 << j);
          }
        }
      }

      Tx->Length += 9;
      TX_FRAMELEN = 9 + 7;
      break;

    /* ------------------------------------------------------------ */
    /*  0x9E  a mailbox write relayed from downstream               */
    /* ------------------------------------------------------------ */
    case 0x9E:
      if (cComFindMailbox((char *)Req + 7, &Slot) == 1)
      {
        unsigned char *Src = Req + (unsigned char)Req[6] + 7;

        Length = *(unsigned short *)Src;

        memcpy(ComInstance.Mailbox[Slot].Data, Src + 2, Length);

        ComInstance.Mailbox[Slot].DataSize = (unsigned short)Length;
        ComInstance.Mailbox[Slot].WriteIndex++;
      }
      break;

    /* ------------------------------------------------------------ */
    /*  0x9F  register a trusted Bluetooth device                   */
    /* ------------------------------------------------------------ */
    case 0x9F:
    {
      char  Name[0x0D];
      char  Id[0x0D];
      unsigned char  IdLen;

      snprintf(Name, (unsigned int)(unsigned char)Req[6], "%s",
               (char *)Req + 7);

      IdLen = Req[10];
      snprintf(Id, (unsigned int)IdLen, "%s", (char *)Req + 0x15);

      if (ComInstance.ActiveChannel == 0)
      {
        cBtSetTrustedDev(Name, Id, IdLen);
        TX_STATUS = 0;
      }
      else
      {
        TX_STATUS = 0x0C;
      }

      Tx->Length    = 0;
      Tx->Sequence  = Rx->Sequence;
      Tx->Command   = 3;
      ((unsigned char *)Tx)[5]  = 0x9F;
      ((unsigned char *)Tx)[7]  = 0x0D;

      cBtGetId((char *)Tx + 8, 0x0D);

      ((unsigned char *)Tx)[0x15] = IdLen;
      memcpy((char *)Tx + 0x0B, (char *)Req + 0x15, IdLen);

      Tx->Length = (unsigned short)(((unsigned char *)Tx)[7] +
                                    ((unsigned char *)Tx)[0x15] + 7);
      TX_FRAMELEN = Tx->Length + 2;
      break;
    }

    /* ------------------------------------------------------------ */
    /*  0xA0  enter firmware update mode and reboot                 */
    /* ------------------------------------------------------------ */
    case 0xA0:
      if (ComInstance.ActiveChannel == 0)
      {
        unsigned char  Dummy = 0;
        int            File;

        File = open("/dev/lms_update", O_RDWR);
        write(File, &Dummy, 1);
        close(File);

        system("reboot -d -f -i");
      }
      break;

    /* ------------------------------------------------------------ */
    /*  0xA1  set the bundle id                                     */
    /* ------------------------------------------------------------ */
    case 0xA1:
      REPLY_HEAD(5, 0xA1);

      if (cBtSetBundleId((char *)Req + 6) == 1)
      {
        TX_STATUS = 0;
      }
      else
      {
        REPLY_FAIL(0xA1, 9);
      }

      TX_FRAMELEN   = 7;
      TX_BUFFERSIZE = 0;
      break;

    /* ------------------------------------------------------------ */
    /*  0xA2  set the bundle seed id                                */
    /* ------------------------------------------------------------ */
    case 0xA2:
      REPLY_HEAD(5, 0xA2);

      if (cBtSetBundleSeedId((char *)Req + 6) == 1)
      {
        TX_STATUS = 0;
      }
      else
      {
        REPLY_FAIL(0xA2, 9);
      }

      TX_FRAMELEN   = 7;
      TX_BUFFERSIZE = 0;
      break;

    default:
      break;
  }
}


/* ------------------------------------------------------------------ */
/*  The I2C bridge to the PIC                                          */
/*                                                                     */
/*  The PIC is the small microcontroller behind the sensor ports.  The */
/*  main processor talks to it over /dev/i2c-1 with plain I2C_RDWR     */
/*  transfers: one register address, then a length and the payload.    */
/*                                                                     */
/*  I2cCtrl is a thread that owns that link: it resets the PIC, waits  */
/*  for it to raise CTS, then serves a request/response protocol where */
/*  the PIC's status byte selects what to do.                          */
/* ------------------------------------------------------------------ */

#define   I2C_RDWR            0x0707
#define   I2C_SLAVE           0x0703

/*  Registers on the PIC side.  */
#define   PIC_REG_STATUS      0x2A
#define   PIC_REG_DATA        0x2B

/*  Status codes the PIC reports.  */
#define   PIC_CTS             0x41      /* clear to send, data follows  */
#define   PIC_GET_BUNDLE      0x42      /* wants the bundle id          */
#define   PIC_TX_MODE2        0x49      /* mode-2 byte stream           */
#define   PIC_RX_MODE1        0x52      /* mode-1 frame ready           */
#define   PIC_HANDSHAKE_FAIL  0x53      /* pairing failed               */
#define   PIC_RX_MODE2        0x57      /* mode-2 data to forward       */

#define   MODE2_SIZE          1024


/*  Open the device and remember the four shared buffers.  The fd it
 *  keeps is not the one I2cRead/I2cWrite use - those take the fd from
 *  their caller - so it is only closed again in I2cExit.
 */
int I2cInit(void *ReadBuf, void *Mode2WriteBuf,
            char *BundleId, char *BundleSeedId)
{
  int  Result = 2;

  BtFile = open("/dev/lms_bt", O_RDWR);

  if (BtFile >= 0)
  {
    Result = 0;
  }

  pReadBuf            = ReadBuf;
  pMode2WriteBuf      = Mode2WriteBuf;
  pBundleIdString     = BundleId;
  pBundleSeedIdString = BundleSeedId;

  return Result;
}


int I2cExit(void)
{
  if (BtFile >= 0)
  {
    close(BtFile);
    BtFile = -1;
  }

  return 0;
}


/*  Read <Length> bytes from register <Reg>.  Returns -1 on failure.  */
int I2cRead(int File, unsigned int Reg, char *Buffer, unsigned char Length)
{
  int  Result;

  if (Length >= 0x97)
  {
    Status = 2;
    return -1;
  }

  msg_rdwr.Msgs  = &i2cmsg;
  msg_rdwr.Count = 1;

  i2cmsg.Addr   = Reg;
  i2cmsg.Flags  = 1;                  /* I2C_M_RD */
  i2cmsg.Length = Length;
  i2cmsg.Buffer = (unsigned char *)Buffer;

  Result = ioctl(File, I2C_RDWR, &msg_rdwr);

  if (Result < 0)
  {
    Status = 2;
    return -1;
  }

  return 0;
}


/*  Write <Length> bytes to register <Reg>.  Returns the byte count.  */
int I2cWrite(int File, unsigned int Reg, char *Buffer, unsigned char Length)
{
  int  Result;

  msg_rdwr.Msgs  = &i2cmsg;
  msg_rdwr.Count = 1;

  i2cmsg.Addr   = Reg;
  i2cmsg.Flags  = 0;
  i2cmsg.Length = Length;
  i2cmsg.Buffer = (unsigned char *)Buffer;

  Result = ioctl(File, I2C_RDWR, &msg_rdwr);

  if (Result < 0)
  {
    Status = 2;
    return -1;
  }

  return (int)Length;
}


/*  The PIC service thread.  It holds the link open for as long as the
 *  Bluetooth channel is up and shuttles frames between the two.
 */
void I2cCtrl(void)
{
  unsigned short  Wait;
  unsigned short  Count;
  unsigned short  Length;
  unsigned short  i;
  unsigned char   Report[2];
  unsigned char   LengthByte;
  char            Id[45];
  int             Result;

  I2cFile = -1;

  /*  Hardware reset of the PIC: enable low, reset pulse, enable high.  */
  I2cClearPIC_EN();
  I2cSetPIC_RST();
  usleep(1000);
  I2cClearPIC_RST();
  usleep(1000);
  I2cSetPIC_EN();

  Mode2InBuf[1024] = 0;
  Mode2InBuf[1026] = 0;

  I2cFile = open("/dev/i2c-1", O_RDWR);

  if (I2cFile >= 0)
  {
    ioctl(I2cFile, I2C_SLAVE, 0);
  }

  /*  Wait for the PIC to raise CTS, at most half a second.  */
  Wait = 1;

  while (Wait != 0)
  {
    if (I2cReadCts() == 0)
    {
      if (Wait < 500)
      {
        usleep(1000);
        Wait++;
      }
      else
      {
        Wait   = 0;
        Status = 2;
      }
    }
    else
    {
      Wait = 0;
    }
  }

  Wait = 0;

  for (;;)
  {
    if (ThreadRunState == 0)
    {
      if (I2cFile > 2)
      {
        close(I2cFile);
        I2cFile = -1;
      }

      I2cClearPIC_EN();
      pthread_exit(&RtnMsg);
    }

    if (Wait > 1000)
    {
      cBtDiscChNo(0);
      ThreadRunState = 0;
      goto Next;
    }

    Wait++;

    if (I2cReadCts() == 0)
    {
      goto Next;
    }

    Wait = 0;

    I2cReadStatus(Report);

    switch (Report[0])
    {
      /*  Data from the PIC is waiting.  */
      case PIC_CTS:
        if ((cBtI2cBufReady() != 0) && (Report[1] != 0))
        {
          I2cRead(I2cFile, PIC_REG_DATA, Report, Report[1]);
          cBtI2cToBtBuf(Report, Report[1]);
        }
        break;

      /*  The PIC asks for the bundle id.  */
      case PIC_GET_BUNDLE:
        strcpy(Id, pBundleSeedIdString);
        strcat(Id, pBundleIdString);

        LengthByte = (unsigned char)strlen(Id);

        Result = I2cWrite(I2cFile, PIC_REG_STATUS, &LengthByte,
                          (unsigned char)(strlen(Id) + 1));

        if ((Result >= 0) && (Status == 1))
        {
          Status = 0;
        }
        break;

      /*  Mode 2: forward the byte stream in both directions.  */
      case PIC_TX_MODE2:
        Count = (unsigned short)((Mode2InBuf[1024] - Mode2InBuf[1026]) & 0x3FF);

        if (Count < 6)
        {
          Length = (unsigned short)(*(short *)((unsigned char *)pMode2WriteBuf + 0x400) -
                                    *(short *)((unsigned char *)pMode2WriteBuf + 0x402));

          if (Length != 0)
          {
            if (Length > 0x95)
            {
              Length = 0x95;
            }

            TmpBuf[0] = (unsigned char)Length;

            memcpy(TmpBuf + 1,
                   (unsigned char *)pMode2WriteBuf +
                       *(unsigned short *)((unsigned char *)pMode2WriteBuf + 0x402),
                   Length);

            *(unsigned short *)((unsigned char *)pMode2WriteBuf + 0x402) =
                (unsigned short)(*(short *)((unsigned char *)pMode2WriteBuf + 0x402) +
                                Length);

            if (*(short *)((unsigned char *)pMode2WriteBuf + 0x402) ==
                *(short *)((unsigned char *)pMode2WriteBuf + 0x400))
            {
              *(unsigned short *)((unsigned char *)pMode2WriteBuf + 0x400) = 0;
              *(unsigned short *)((unsigned char *)pMode2WriteBuf + 0x402) = 0;
            }

            Result = I2cWrite(I2cFile, PIC_REG_DATA, TmpBuf,
                              (unsigned char)(Length + 1));

            if (Result < 0)
            {
              cBtDiscChNo(0);
              ThreadRunState = 0;
            }
          }
        }
        else
        {
          /*  Buffer is full: drain six bytes back to the PIC.  */
          TmpBuf[0] = 0xFF;

          for (i = 0; i < 6; i++)
          {
            TmpBuf[i + 1] = Mode2InBuf[Mode2InBuf[1026]];
            Mode2InBuf[1026] = (unsigned char)((Mode2InBuf[1026] + 1) & 0xFF);
          }

          Result = I2cWrite(I2cFile, PIC_REG_STATUS, TmpBuf, 7);

          if (Result < 0)
          {
            cBtDiscChNo(0);
            ThreadRunState = 0;
          }
        }
        break;

      /*  A mode-1 frame is ready: read it and hand it to the decoder.  */
      case PIC_RX_MODE1:
        if (*(short *)((unsigned char *)pReadBuf + 0x404) == 0)
        {
          Length = Report[1];

          if (I2cRead(I2cFile, PIC_REG_DATA, pReadBuf, (unsigned char)Length) >= 0)
          {
            *(unsigned short *)((unsigned char *)pReadBuf + 0x402) = 0;
            *(unsigned short *)((unsigned char *)pReadBuf + 0x400) = Length;
            *(unsigned short *)((unsigned char *)pReadBuf + 0x404) = 1;

            DecodeMode1(0);
          }
        }
        else
        {
          DecodeMode1(0);
        }
        break;

      /*  The handshake failed: drop the channel.  */
      case PIC_HANDSHAKE_FAIL:
        if (Report[1] == 0)
        {
          Status = 2;
          cBtDiscChNo(0);
          ThreadRunState = 0;
        }
        break;

      /*  Mode 2 data from the PIC: push it into the ring.  */
      case PIC_RX_MODE2:
        Count = (unsigned short)((Mode2InBuf[1024] - Mode2InBuf[1026]) & 0x3FF);

        if (Count != 0)
        {
          if (Report[1] < Count)
          {
            Count = Report[1];
          }

          for (i = 0; i < Count; i++)
          {
            TmpBuf[i] = Mode2InBuf[Mode2InBuf[1026]];
            Mode2InBuf[1026] = (unsigned char)((Mode2InBuf[1026] + 1) & 0xFF);
          }

          I2cWrite(I2cFile, PIC_REG_STATUS, TmpBuf, (unsigned char)Count);
        }
        break;

      default:
        Status = 2;
        break;
    }

  Next:
    usleep(1000);
  }
}


/* ------------------------------------------------------------------ */
/*  Download: opening a file and streaming it                          */
/* ------------------------------------------------------------------ */

/*  Turn one directory entry into the line the host expects.
 *
 *  A directory gets "name/\n"; a regular file gets the md5 sum, the size
 *  as eight hex digits and the name, which is what the LEGO software
 *  shows in its file browser.
 */
void cComGetNameFromScandirList(void *Entry, char *Buffer,
                                unsigned int *Length, void *Tail)
{
  unsigned char *E    = (unsigned char *)Entry;
  unsigned char  Type = E[10];
  char          *Name = (char *)E + 11;

  *Length = 0;

  if ((Type == '\n') || (Type == 4))
  {
    strncpy(Buffer, Name, 0x78);

    *Length = strlen(Name);

    strcat(Buffer, "/");
    (*Length)++;
    strcat(Buffer, "\n");
    (*Length)++;
  }
  else if (Type == 8)
  {
    char          Full[157];
    struct stat   Info;
    unsigned char Digest[16];
    int           Written;

    strcpy(Full, (char *)Tail);
    strcat(Full, "/");
    strcat(Full, Name);

    md5_file(Full, 0, Digest);

    Written = sprintf(Buffer,
                      "%02X%02X%02X%02X%02X%02X%02X%02X"
                      "%02X%02X%02X%02X%02X%02X%02X%02X ",
                      Digest[0],  Digest[1],  Digest[2],  Digest[3],
                      Digest[4],  Digest[5],  Digest[6],  Digest[7],
                      Digest[8],  Digest[9],  Digest[10], Digest[11],
                      Digest[12], Digest[13], Digest[14], Digest[15]);

    *Length = Written;

    stat(Full, &Info);

    Written = sprintf(Buffer + 0x21, "%08X ", (unsigned int)Info.st_size);
    *Length += Written;

    strcat(Buffer, Name);
    *Length += strlen(Name);

    strcat(Buffer, "\n");
    (*Length)++;
  }
}


/*  Prepare the first frame of a download.  <Name> is appended to the
 *  path the channel is pointed at; the file size goes into the frame
 *  header so the host knows how much to expect.
 */
void cComCreateBeginDl(COM_CHANNEL_TX *Ch, char *Name)
{
  char           Full[120];
  unsigned char  Handle = 0xFF;
  unsigned short Header;
  unsigned short Read;
  int            File;
  unsigned int   Got;

  if ((strlen(Ch->Path) + strlen(Name) + 1) < 0x79)
  {
    strcpy(Full, Ch->Path);
    strcat(Full, Name);

    Handle = (unsigned char)cComGetHandle(Full);
  }

  if (Handle == 0xFF)
  {
    return;
  }

  Ch->Handle = &ComInstance.Handle[Handle];

  File = open(Ch->Handle->Path, O_RDONLY, 0444);
  Ch->Handle->File = File;

  Ch->HandleIndex = Handle;

  Ch->Handle->Total = (unsigned int)lseek(Ch->Handle->File, 0, SEEK_END);
  lseek(Ch->Handle->File, 0, SEEK_SET);

  Ch->Length     = 0;
  Ch->Sequence   = 0;
  Ch->Command    = 1;
  Ch->Payload[0] = 0x92;

  Ch->Payload[1] = (unsigned char)(Ch->Handle->Total);
  Ch->Payload[2] = (unsigned char)(Ch->Handle->Total >> 8);
  Ch->Payload[3] = (unsigned char)(Ch->Handle->Total >> 16);
  Ch->Payload[4] = (unsigned char)(Ch->Handle->Total >> 24);

  Header = (unsigned short)strlen(Ch->Handle->Path) + 1;

  snprintf((char *)Ch->Payload + 5, Header, "%s", Ch->Handle->Path);

  Header += 10;

  if ((0x400 - Header) < Ch->Handle->Total)
  {
    /*  The file does not fit in one frame: mark it as continued.  */
    Ch->Length     = 0xFE;
    Ch->Sequence   = 3;

    Got = (unsigned int)read(Ch->Handle->File,
                             (unsigned char *)Ch + Header,
                             Ch->BufferSize - Header);

    Ch->FrameLength    = Ch->BufferSize;
    Ch->DownloadPhase  = 1;
    Ch->DownloadSent   = Got & 0xFFFF;
    Ch->Handle->Sent   = Got & 0xFFFF;
    Ch->DownloadTotal  = ((unsigned int)Ch->Length - Header) + 2;
    Ch->InFlight       = 1;
  }
  else
  {
    Ch->Length   = (unsigned char)(Ch->Handle->Total + Header - 2);
    Ch->Sequence = (unsigned short)((Ch->Handle->Total + Header - 2) >> 8);

    if ((Ch->BufferSize - Header) < Ch->Handle->Total)
    {
      Read = (unsigned short)read(Ch->Handle->File,
                                  (unsigned char *)Ch + Header,
                                  Ch->BufferSize - Header);

      Ch->FrameLength = Ch->BufferSize;
    }
    else
    {
      Read = (unsigned short)read(Ch->Handle->File,
                                  (unsigned char *)Ch + Header,
                                  Ch->Handle->Total);

      Ch->FrameLength = Ch->Handle->Total + Header;

      cComCloseFileHandle(&Ch->Handle->File);
      cComFreeHandle((char)Ch->HandleIndex);
    }

    Ch->DownloadPhase = 2;
    Ch->DownloadSent  = Read;
    Ch->Handle->Sent  = Read;
    Ch->DownloadTotal = ((unsigned int)Ch->Length - Header) + 2;
    Ch->InFlight      = 1;
  }
}


/*  Next chunk of an ongoing download.  The phase byte says whether the
 *  file still has more than one frame to go.
 */
void cComCreateContinueDl(unsigned short *Rx, COM_CHANNEL_TX *Ch)
{
  unsigned short  Read;
  unsigned int    Got;
  unsigned int    Left;

  Ch->Length     = 5;
  Ch->Sequence   = Rx[1];
  Rx[1]          = (unsigned short)(Rx[1] + 1);

  Ch->Command    = 1;
  Ch->Payload[0] = 0x93;
  Ch->Payload[1] = Ch->HandleIndex;

  Left = Ch->Handle->Total - Ch->Handle->Sent;

  if (Left < 0x3FA)
  {
    if ((Ch->BufferSize - 7) < Left)
    {
      Read = (unsigned short)read(Ch->Handle->File,
                                  (unsigned char *)Ch + 7,
                                  Ch->BufferSize - 7);
    }
    else
    {
      Read = (unsigned short)read(Ch->Handle->File,
                                  (unsigned char *)Ch + 7, Left);

      cComCloseFileHandle(&Ch->Handle->File);
      cComFreeHandle((char)Ch->HandleIndex);
    }

    Ch->FrameLength   = Read + 7;
    Ch->Length       += Read;
    Ch->DownloadPhase = 2;
    Ch->DownloadSent  = Read;
    Ch->Handle->Sent += Read;
    Ch->DownloadTotal = Ch->Length - 5;
    Ch->InFlight      = 1;
  }
  else
  {
    Got = (unsigned int)read(Ch->Handle->File,
                             (unsigned char *)Ch + 7,
                             Ch->BufferSize - 7);

    Ch->FrameLength    = Ch->BufferSize;
    Ch->Length        += (unsigned short)Got;
    Ch->DownloadPhase  = 1;
    Ch->DownloadSent   = Got & 0xFFFF;
    Ch->Handle->Sent  += (Got & 0xFFFF);
    Ch->DownloadTotal  = Ch->Length - 5;
    Ch->InFlight       = 1;
  }
}


/*  Bytecode COM_WRITE_FILE: ask the host to send us a file, or to send
 *  us the listing of a directory.
 */
void cComWriteFile(void)
{
  unsigned int   Status = DISPATCH_OK;
  unsigned char *ModePtr = (unsigned char *)PrimParPointer();
  char           Mode    = (char)*ModePtr;
  char          *Name    = (char *)PrimParPointer();
  char          *Path    = (char *)PrimParPointer();
  unsigned char *FlagPtr = (unsigned char *)PrimParPointer();
  unsigned char  Flags   = *FlagPtr;
  unsigned char  Channels[8];
  unsigned char  Channel;
  COM_CHANNEL_TX *Ch;

  if ((Mode != 1) && (Mode == 2))
  {
    cBtGetChNo(Name, (char *)Channels);

    Channel = Channels[0] + 2;
    Ch      = &ComInstance.Tx[Channel];

    if ((Flags & 0x0F) == 1)
    {
      /*  Directory listing.  */
      Ch->DownloadMode = 4;

      snprintf(Ch->Path, 0x77, "%s", Path);
      strcat(Ch->Path, "/");

      Ch->Dir = opendir(Path);

      {
        char  Entry[0x77];

        if (cComGetNxtFile((DIR *)Ch->Dir, Entry) == 0)
        {
          ComInstance.DownloadBusy = 0;
        }
        else
        {
          ComInstance.DownloadBusy = 1;
          cComCreateBeginDl(Ch, Entry);
        }
      }

      Status = DISPATCH_BUSY;
    }
    else
    {
      /*  Single file.  */
      Ch->DownloadMode = 5;
      Ch->Path[0]      = 0;
      ComInstance.DownloadBusy = 1;

      cComCreateBeginDl(Ch, Path);

      Status = DISPATCH_BUSY;
    }
  }

  SetDispatchStatus(Status);
}


/* ------------------------------------------------------------------ */
/*  Download bookkeeping                                               */
/* ------------------------------------------------------------------ */

/*  A system reply arrived.  Track the state machine that pulls files off
 *  the host one after another.
 */
void cComSystemReply(unsigned short *Rx, COM_CHANNEL_RX *Ch)
{
  unsigned char  *Command = (unsigned char *)Rx + 5;

  if ((*Command == 0x92) || (*Command == 0x93))
  {
    if ((*((unsigned char *)Rx + 6) == 0) || (*((unsigned char *)Rx + 6) == 8))
    {
      Ch->HandleIndex = *((unsigned char *)Rx + 7);

      if (Ch->State == 1)
      {
        cComCreateContinueDl(Rx, Ch);
      }
      else if (Ch->State == 2)
      {
        if (Ch->HandleIndex == 4)
        {
          char  Name[0x77];

          if (cComGetNxtFile((DIR *)Ch->Handle, Name) == 0)
          {
            Ch->HandleIndex     = 0;
            Ch->State           = 0;
            ComInstance.DownloadBusy = 0;
          }
          else
          {
            cComCreateBeginDl(Ch, Name);
          }
        }
        else
        {
          Ch->HandleIndex     = 0;
          Ch->State           = 0;
          ComInstance.DownloadBusy = 0;
        }
      }
    }
  }
}


void cComSystemReplyError(unsigned short *Rx, COM_CHANNEL_RX *Ch)
{
  if (*((unsigned char *)Rx + 5) == 0x92)
  {
    if (Ch->State == 1)
    {
      cComCloseFileHandle((int *)((char *)Ch->Handle + 0x80));
      cComFreeHandle((char)Ch->HandleIndex);
    }

    Ch->HandleIndex = 0;
    Ch->State       = 0;
    ComInstance.DownloadBusy = 2;
  }
}


/* ------------------------------------------------------------------ */
/*  Device info pass-through (daisy chain)                             */
/* ------------------------------------------------------------------ */

int cComSetDeviceInfo(char Index, unsigned char *Info)
{
  return cDaisySetDeviceInfo((int)Index, Info);
}


int cComGetDeviceInfo(char Index, unsigned char *Info)
{
  return cDaisyGetDeviceInfo((int)Index, Info);
}


int cComSetDeviceType(char Index, char Type, char Mode, char Value)
{
  return cDaisySetDeviceType((int)Index, (int)Type, (int)Mode, (int)Value);
}


int cComGetDeviceData(char Index, char Type, char Mode, unsigned char *A,
                      unsigned char *B, unsigned char *C)
{
  return cDaisyGetDownstreamData((int)Index, (int)Type, (int)Mode, A, B, C);
}


/* ------------------------------------------------------------------ */
/*  Status queries                                                     */
/* ------------------------------------------------------------------ */

char cComGetBtStatus(void)
{
  return cBtGetStatus();
}


char cComGetEvent(void)
{
  return (int)cBtGetEvent();
}


/*  Bit 0/1: WiFi is on, bit 2: an IP address has been obtained.  */
unsigned char cComGetWifiStatus(void)
{
  unsigned char  Status = 0;
  unsigned char  Flags;
  unsigned char  Address[16];

  if (cWiFiGetOnStatus() == 0)
  {
    Status |= 3;

    Flags = cWiFiGetFlags(0);

    if (((Flags & 2) != 0) && (cWiFiGetIpAddr(Address) == 0))
    {
      Status |= 4;
    }
  }

  return Status;
}


void cComGetBrickName(char MaxLen, char *Name)
{
  snprintf(Name, (int)MaxLen, "%s", cComBrickName);
}


/* ------------------------------------------------------------------ */
/*  Module entry points                                                */
/* ------------------------------------------------------------------ */

int cComInit(void)
{
  int            Result = 2;
  unsigned short i;
  unsigned char  c;

  ComInstance.Pending = 0;

  ComUsbFile = open("/dev/lms_usbdev", O_RDWR, 0666);

  if (ComUsbFile >= 0)
  {
    memset(&ComInstance.Tx[0], 0, 0x400);
    Result = 0;
  }

  for (i = 0; i < HANDLES; i++)
  {
    ComInstance.Handle[i].Pad8C = 0;
    ComInstance.Handle[i].Path[0] = 0;
    ComInstance.Handle[i].File = -1;
  }

  for (c = 0; c < CHANNELS; c++)
  {
    ComInstance.Tx[c].BufferSize = COM_BUFSIZE;
    ComInstance.Tx[c].InFlight   = 0;
    ComInstance.Rx[c].BufferSize = COM_BUFSIZE;
    ComInstance.Rx[c].State      = CH_STATE_IDLE;
  }

  ComInstance.Read[0]  = cComReadBuffer;
  ComInstance.Read[1]  = NULL;
  ComInstance.Read[2]  = cBtReadCh0;
  ComInstance.Read[3]  = cBtReadCh1;
  ComInstance.Read[4]  = cBtReadCh2;
  ComInstance.Read[5]  = cBtReadCh3;
  ComInstance.Read[6]  = cBtReadCh4;
  ComInstance.Read[7]  = cBtReadCh5;
  ComInstance.Read[8]  = cBtReadCh6;
  ComInstance.Read[9]  = cBtReadCh7;
  ComInstance.Read[10] = cWiFiReadTcp;

  ComInstance.Write[0]  = cComWriteBuffer;
  ComInstance.Write[1]  = NULL;
  ComInstance.Write[2]  = cBtDevWriteBuf;
  ComInstance.Write[3]  = cBtDevWriteBuf1;
  ComInstance.Write[4]  = cBtDevWriteBuf2;
  ComInstance.Write[5]  = cBtDevWriteBuf3;
  ComInstance.Write[6]  = cBtDevWriteBuf4;
  ComInstance.Write[7]  = cBtDevWriteBuf5;
  ComInstance.Write[8]  = cBtDevWriteBuf6;
  ComInstance.Write[9]  = cBtDevWriteBuf7;
  ComInstance.Write[10] = cWiFiWriteTcp;

  for (c = 0; c < MAILBOXES; c++)
  {
    ComInstance.Mailbox[c].State     = MAILBOX_CLOSED;
    ComInstance.Mailbox[c].DataSize  = 0;
    ComInstance.Mailbox[c].ReadIndex = 0;
    ComInstance.Mailbox[c].WriteIndex = 0;
    ComInstance.Mailbox[c].Name[0]   = 0;
  }

  ComInstance.DownloadBusy = 0;
  ComInstance.BrickName[0] = 0;

  {
    FILE  *File = fopen("./settings/BrickName", "r");

    if (File != NULL)
    {
      fgets(ComInstance.BrickName, NAME_MAX_LEN, File);
      fclose(File);
    }
  }

  UsbConUpdate           = 0;
  cComUsbDeviceConnected = 0;

  cComSetMusbHdrcMode();

  BtInit(cComBrickName);
  cDaisyInit();
  cWiFiInit();

  ComInstance.Running = 1;
  ComInstance.Pending = 0;

  return Result;
}


int cComExit(void)
{
  close(ComUsbFile);

  cWiFiExit();
  BtExit();

  return 0;
}


int cComOpen(void)
{
  return 0;
}


int cComClose(void)
{
  unsigned char  c;

  for (c = 0; c < MAILBOXES; c++)
  {
    ComInstance.Mailbox[c].State      = MAILBOX_CLOSED;
    ComInstance.Mailbox[c].DataSize   = 0;
    ComInstance.Mailbox[c].ReadIndex  = 0;
    ComInstance.Mailbox[c].WriteIndex = 0;
    ComInstance.Mailbox[c].Name[0]    = 0;
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  WiFi: the access point table and the discovery beacon              */
/* ------------------------------------------------------------------ */

/*  The AP table holds records of 0x183 bytes.  The last byte of a record
 *  (offset 0x182) is a flag byte; bit 1 means "connected".
 *  cWiFiClearAll and cWiFiClearConnectFlags both clear it on every
 *  record, which is why their bodies are identical.
 */
#define   AP_RECORD_SIZE      0x183
#define   AP_FLAG_OFFSET      0x182
#define   AP_FLAG_CONNECTED   0x02

extern int            ApTableSize;            /* [sym]                 */
extern unsigned char  ApTable[];              /* [sym]                 */

void cWiFiClearAll(void)
{
  int  i;

  if (ApTableSize > 1)
  {
    for (i = 0; i < ApTableSize; i++)
    {
      ApTable[i * AP_RECORD_SIZE + AP_FLAG_OFFSET] &= ~AP_FLAG_CONNECTED;
    }
  }
}


/*  Kept as a separate entry point because the UI calls it when the user
 *  leaves the network screen.
 */
void cWiFiClearConnectFlags(void)
{
  int  i;

  if (ApTableSize > 1)
  {
    for (i = 0; i < ApTableSize; i++)
    {
      ApTable[i * AP_RECORD_SIZE + AP_FLAG_OFFSET] &= ~AP_FLAG_CONNECTED;
    }
  }
}


/*  The discovery beacon.
 *
 *  Once a second the brick multicasts a small text block on UDP port
 *  3015 so the PC software can find it without knowing its address.  The
 *  block is four plain-text lines, CRLF terminated:
 *
 *      Serial-Number: 1234567890
 *      Port: 5555
 *      Name: EV3
 *      Protocol: EV3
 *
 *  5555 (0x15B3) is the TCP port the brick listens on for the command
 *  protocol; the beacon goes to the broadcast address on 3015 (0x0BC7).
 *  Both numbers are fixed by the PC side.
 *
 *  Any send error closes the socket, so the next attempt re-opens it.
 */
extern int             UdpSocketDescriptor;   /* [sym]                 */
extern int             UdpTxCount;            /* [sym]                 */
extern char            MyBroadCastAdr[];      /* [sym]                 */
extern char            BtSerialNo[];          /* [sym]                 */
extern char            BrickName[];           /* [sym]                 */
extern char            Buffer[];              /* [sym]                 */
extern char            ServerAddr[];          /* [sym]  sockaddr_in    */

extern void            cWiFiSetBtSerialNo(void);
extern void            cWiFiSetBrickName(void);
extern void            cWiFiUdpClientClose(void);
extern int             sendto(int Sock, const void *Buf, unsigned int Len,
                               int Flags, const void *Addr, int AddrLen);
extern unsigned short  htons(unsigned short Value);
extern unsigned int    inet_addr(const char *Text);

#define   BEACON_PORT         3015            /*  0x0BC7               */
#define   COMMAND_PORT        5555            /*  0x15B3               */

int cWiFiTransmitBeacon(void)
{
  int  Result = 2;
  int  Sent;

  /*  The destination is rebuilt every time because the broadcast
   *  address changes when the interface is reconfigured.
   */
  *(unsigned short *)(ServerAddr + 2) = htons(BEACON_PORT);
  *(unsigned int *)(ServerAddr + 4)   = inet_addr(MyBroadCastAdr);

  cWiFiSetBtSerialNo();
  cWiFiSetBrickName();

  sprintf(Buffer,
          "Serial-Number: %s\r\nPort: %d\r\nName: %s\r\nProtocol: EV3\r\n",
          BtSerialNo, COMMAND_PORT, BrickName);

  Sent = sendto(UdpSocketDescriptor, Buffer, strlen(Buffer), 0,
                ServerAddr, 16);

  UdpTxCount = Sent;

  if (Sent < 0)
  {
    cWiFiUdpClientClose();
  }
  else
  {
    Result = 0;
  }

  return Result;
}


/* ------------------------------------------------------------------ */
/*  What is here and what is not                                       */
/*                                                                     */
/*  Transcribed in this file:                                          */
/*                                                                     */
/*    Mailboxes                                                        */
/*      cComOpenMailBox         612   cComReadyMailBox        220      */
/*      cComWriteMailBox       1476   cComTestMailBox         216      */
/*      cComReadMailBox        1472   cComCloseMailBox        116      */
/*      cComFindMailbox         212                                    */
/*                                                                     */
/*    Instance and transport                                           */
/*      cComInit               1884   cComExit                 84      */
/*      cComOpen                 48   cComClose               404      */
/*      cComReadBuffer          364   cComWriteBuffer         180      */
/*      cComCheckUsbCable       192   cComSetMusbHdrcMode      68      */
/*      cComGetUsbStatus         52                                    */
/*                                                                     */
/*    File handles and downloads                                       */
/*      cComGetHandle           276   cComFreeHandle          208      */
/*      cComCloseFileHandle      68   cComGetNxtFile          200      */
/*      cComCheckForSpace       408   cComWriteFile           572      */
/*      cComCreateBeginDl      1284   cComCreateContinueDl    740      */
/*      cComGetNameFromScandirList 904                                 */
/*                                                                     */
/*    Bytecode interface                                               */
/*      cComDirectCommand       668   cComSystemReply         660      */
/*      cComSystemReplyError    204   cComRead                220      */
/*      cComWrite               592   cComReady               380      */
/*      cComTest                376   cComRemove              176      */
/*      cComGet                4428   cComSet                2056      */
/*      cComUpdate             2496   cComTxUpdate           2632      */
/*      cComSystemCommand     12276                                    */
/*                                                                     */
/*    Pass-through and status                                          */
/*      cComSetDeviceInfo        56   cComGetDeviceInfo         56      */
/*      cComSetDeviceType       100   cComGetDeviceData        100      */
/*      cComGetBtStatus          24   cComGetWifiStatus        132      */
/*      cComGetBrickName         88   cComGetEvent              32      */
/*      cComReadData / cComWriteData  76 / 76  (parameter stubs)       */
/*                                                                     */
/*    Daisy chain (all of it)                                          */
/*      cDaisyInit              780   cDaisyExit              232      */
/*      cDaisyControl          1112   cDaisyCmd              1160      */
/*      cDaisyWrite             448   cDaisyWriteDone         412      */
/*      cDaisyTxDownStream      328   cDaisyDownStreamCmd     576      */
/*      cDaisyMotorDownStream   652   cDaisyWriteTypeDownst.  668      */
/*      cDaisyPushUpStream      920   cDaisyPrepareNext       236      */
/*      cDaisyCheckBusyBit      232   cDaisySetupMagicCookies 344      */
/*      cDaisySetDeviceType     324   cDaisySetDeviceInfo     208      */
/*      cDaisyGetDownstreamData 376   cDaisyCheckForAttached  376      */
/*      cDaisyStartReadUnlock   360   cDaisyCreateSpeedInfo   204      */
/*      DaisyAsyncWriteCallBack 360   DaisyAsyncReadCallBack  232      */
/*      DaisyResetTheBuffers    208   cDaisyData               76      */
/*      the push-counter accessors, cDaisyChained                     */
/*                                                                     */
/*    I2C bridge to the PIC                                            */
/*      I2cCtrl                2816   I2cRead                 332      */
/*      I2cWrite                288   I2cInit                 228      */
/*                                                                     */
/*    WiFi: table flags and the discovery beacon                       */
/*      cWiFiClearAll           236   cWiFiClearConnectFlags  236      */
/*      cWiFiTransmitBeacon     308                                    */
/*                                                                     */
/*  Not transcribed - declared and called exactly as the original      */
/*  does, but their bodies are still only in decompiled/lib/:          */
/*                                                                     */
/*    Bluetooth (56 functions, 22 KB)                                  */
/*      cBtHandleHCI            7112   cBtConnect             1036     */
/*      BtTurnOnSeq             3800   BtUpdate               2448     */
/*      DecodeMode1             3200   BtInit                 1048     */
/*      cBtDeleteFavourItem     1352   BtSetup                 876     */
/*      create_paired_device_reply 756  BtClearChBuf           820     */
/*      BtTxMsgs                 744   RemoveDevice            736     */
/*      plus the dbus and sdp glue                                     */
/*                                                                     */
/*    WiFi (99 functions, 45 KB)                                       */
/*      cWiFiStoreActualApList  1916   cWiFiReadTcp           1780     */
/*      cWiFiControl            1508   cWiFiMergeActualAndKnown 980     */
/*      cWiFiMakeConnectionToAp  816   cWiFiFindIpAddr          732     */
/*      plus the wpa_supplicant control socket wrapper                 */
/*                                                                     */
/*    crypto and OS helpers                                            */
/*      md5_process_block       6252   md5_file                400     */
/*      os_mktime                456   os_get_random           224     */
/*      os_daemonize             216   os_strlcpy              264     */
/*                                                                     */
/*  The full list with byte sizes is in decompiled/libinfo/libc_com.txt */
