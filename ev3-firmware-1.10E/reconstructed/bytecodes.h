/*
 *  bytecodes.h  --  LMS2012 bytecode definitions
 *
 *  Reconstructed from validate.o (arrays OpCodes / SubCodes) and from
 *  PrimDispatchTabel in lms2012.o.  Names are the ones stored in the
 *  binary; the packing of Params is described at the bottom.
 */

#ifndef BYTECODES_H
#define BYTECODES_H

typedef struct
{
  unsigned int  Params;      /* nibble-packed parameter types */
  char         *Name;        /* "op..."                       */
} OPCODE;

#define   OPCODES        256
#define   SUBCODE_GROUPS 17
#define   SUBCODES       33

/* ------------------------------------------------------------------ */
/*  Opcodes                                                            */
/* ------------------------------------------------------------------ */

enum OpCodes
{
  ERROR                        = 0x00,   /* Params 0x00000000 */
  NOP                          = 0x01,   /* Params 0x00000000 */
  PROGRAM_STOP                 = 0x02,   /* Params 0x00000009 */
  PROGRAM_START                = 0x03,   /* Params 0x00008AA9 */
  OBJECT_STOP                  = 0x04,   /* Params 0x00000009 */
  OBJECT_START                 = 0x05,   /* Params 0x00000009 */
  OBJECT_TRIG                  = 0x06,   /* Params 0x00000009 */
  OBJECT_WAIT                  = 0x07,   /* Params 0x00000009 */
  RETURN                       = 0x08,   /* Params 0x00000000 */
  CALL                         = 0x09,   /* Params 0x00000029 */
  OBJECT_END                   = 0x0A,   /* Params 0x00000000 */
  SLEEP                        = 0x0B,   /* Params 0x00000000 */
  PROGRAM_INFO                 = 0x0C,   /* Params 0x00000518 */
  LABEL                        = 0x0D,   /* Params 0x00000003 */
  PROBE                        = 0x0E,   /* Params 0x0000AA99 */
  DO                           = 0x0F,   /* Params 0x00000AA9 */
  ADD8                         = 0x10,   /* Params 0x00000888 */
  ADD16                        = 0x11,   /* Params 0x00000999 */
  ADD32                        = 0x12,   /* Params 0x00000AAA */
  ADDF                         = 0x13,   /* Params 0x00000BBB */
  SUB8                         = 0x14,   /* Params 0x00000888 */
  SUB16                        = 0x15,   /* Params 0x00000999 */
  SUB32                        = 0x16,   /* Params 0x00000AAA */
  SUBF                         = 0x17,   /* Params 0x00000BBB */
  MUL8                         = 0x18,   /* Params 0x00000888 */
  MUL16                        = 0x19,   /* Params 0x00000999 */
  MUL32                        = 0x1A,   /* Params 0x00000AAA */
  MULF                         = 0x1B,   /* Params 0x00000BBB */
  DIV8                         = 0x1C,   /* Params 0x00000888 */
  DIV16                        = 0x1D,   /* Params 0x00000999 */
  DIV32                        = 0x1E,   /* Params 0x00000AAA */
  DIVF                         = 0x1F,   /* Params 0x00000BBB */
  OR8                          = 0x20,   /* Params 0x00000888 */
  OR16                         = 0x21,   /* Params 0x00000999 */
  OR32                         = 0x22,   /* Params 0x00000AAA */
  AND8                         = 0x24,   /* Params 0x00000888 */
  AND16                        = 0x25,   /* Params 0x00000999 */
  AND32                        = 0x26,   /* Params 0x00000AAA */
  XOR8                         = 0x28,   /* Params 0x00000888 */
  XOR16                        = 0x29,   /* Params 0x00000999 */
  XOR32                        = 0x2A,   /* Params 0x00000AAA */
  RL8                          = 0x2C,   /* Params 0x00000888 */
  RL16                         = 0x2D,   /* Params 0x00000999 */
  RL32                         = 0x2E,   /* Params 0x00000AAA */
  INIT_BYTES                   = 0x2F,   /* Params 0x000084A8 */
  MOVE8_8                      = 0x30,   /* Params 0x00000088 */
  MOVE8_16                     = 0x31,   /* Params 0x00000098 */
  MOVE8_32                     = 0x32,   /* Params 0x000000A8 */
  MOVE8_F                      = 0x33,   /* Params 0x000000B8 */
  MOVE16_8                     = 0x34,   /* Params 0x00000089 */
  MOVE16_16                    = 0x35,   /* Params 0x00000099 */
  MOVE16_32                    = 0x36,   /* Params 0x000000A9 */
  MOVE16_F                     = 0x37,   /* Params 0x000000B9 */
  MOVE32_8                     = 0x38,   /* Params 0x0000008A */
  MOVE32_16                    = 0x39,   /* Params 0x0000009A */
  MOVE32_32                    = 0x3A,   /* Params 0x000000AA */
  MOVE32_F                     = 0x3B,   /* Params 0x000000BA */
  MOVEF_8                      = 0x3C,   /* Params 0x0000008B */
  MOVEF_16                     = 0x3D,   /* Params 0x0000009B */
  MOVEF_32                     = 0x3E,   /* Params 0x000000AB */
  MOVEF_F                      = 0x3F,   /* Params 0x000000BB */
  JR                           = 0x40,   /* Params 0x0000000A */
  JR_FALSE                     = 0x41,   /* Params 0x000000A8 */
  JR_TRUE                      = 0x42,   /* Params 0x000000A8 */
  JR_NAN                       = 0x43,   /* Params 0x000000AB */
  CP_LT8                       = 0x44,   /* Params 0x00000888 */
  CP_LT16                      = 0x45,   /* Params 0x00000899 */
  CP_LT32                      = 0x46,   /* Params 0x000008AA */
  CP_LTF                       = 0x47,   /* Params 0x000008BB */
  CP_GT8                       = 0x48,   /* Params 0x00000888 */
  CP_GT16                      = 0x49,   /* Params 0x00000899 */
  CP_GT32                      = 0x4A,   /* Params 0x000008AA */
  CP_GTF                       = 0x4B,   /* Params 0x000008BB */
  CP_EQ8                       = 0x4C,   /* Params 0x00000888 */
  CP_EQ16                      = 0x4D,   /* Params 0x00000899 */
  CP_EQ32                      = 0x4E,   /* Params 0x000008AA */
  CP_EQF                       = 0x4F,   /* Params 0x000008BB */
  CP_NEQ8                      = 0x50,   /* Params 0x00000888 */
  CP_NEQ16                     = 0x51,   /* Params 0x00000899 */
  CP_NEQ32                     = 0x52,   /* Params 0x000008AA */
  CP_NEQF                      = 0x53,   /* Params 0x000008BB */
  CP_LTEQ8                     = 0x54,   /* Params 0x00000888 */
  CP_LTEQ16                    = 0x55,   /* Params 0x00000899 */
  CP_LTEQ32                    = 0x56,   /* Params 0x000008AA */
  CP_LTEQF                     = 0x57,   /* Params 0x000008BB */
  CP_GTEQ8                     = 0x58,   /* Params 0x00000888 */
  CP_GTEQ16                    = 0x59,   /* Params 0x00000899 */
  CP_GTEQ32                    = 0x5A,   /* Params 0x000008AA */
  CP_GTEQF                     = 0x5B,   /* Params 0x000008BB */
  SELECT8                      = 0x5C,   /* Params 0x00008888 */
  SELECT16                     = 0x5D,   /* Params 0x00009998 */
  SELECT32                     = 0x5E,   /* Params 0x0000AAA8 */
  SELECTF                      = 0x5F,   /* Params 0x0000BBB8 */
  SYSTEM                       = 0x60,   /* Params 0x000000A8 */
  PORT_CNV_OUTPUT              = 0x61,   /* Params 0x0000888A */
  PORT_CNV_INPUT               = 0x62,   /* Params 0x0000088A */
  NOTE_TO_FREQ                 = 0x63,   /* Params 0x00000098 */
  JR_LT8                       = 0x64,   /* Params 0x00000A88 */
  JR_LT16                      = 0x65,   /* Params 0x00000A99 */
  JR_LT32                      = 0x66,   /* Params 0x00000AAA */
  JR_LTF                       = 0x67,   /* Params 0x00000ABB */
  JR_GT8                       = 0x68,   /* Params 0x00000A88 */
  JR_GT16                      = 0x69,   /* Params 0x00000A99 */
  JR_GT32                      = 0x6A,   /* Params 0x00000AAA */
  JR_GTF                       = 0x6B,   /* Params 0x00000ABB */
  JR_EQ8                       = 0x6C,   /* Params 0x00000A88 */
  JR_EQ16                      = 0x6D,   /* Params 0x00000A99 */
  JR_EQ32                      = 0x6E,   /* Params 0x00000AAA */
  JR_EQF                       = 0x6F,   /* Params 0x00000ABB */
  JR_NEQ8                      = 0x70,   /* Params 0x00000A88 */
  JR_NEQ16                     = 0x71,   /* Params 0x00000A99 */
  JR_NEQ32                     = 0x72,   /* Params 0x00000AAA */
  JR_NEQF                      = 0x73,   /* Params 0x00000ABB */
  JR_LTEQ8                     = 0x74,   /* Params 0x00000A88 */
  JR_LTEQ16                    = 0x75,   /* Params 0x00000A99 */
  JR_LTEQ32                    = 0x76,   /* Params 0x00000AAA */
  JR_LTEQF                     = 0x77,   /* Params 0x00000ABB */
  JR_GTEQ8                     = 0x78,   /* Params 0x00000A88 */
  JR_GTEQ16                    = 0x79,   /* Params 0x00000A99 */
  JR_GTEQ32                    = 0x7A,   /* Params 0x00000AAA */
  JR_GTEQF                     = 0x7B,   /* Params 0x00000ABB */
  INFO                         = 0x7C,   /* Params 0x00000618 */
  STRINGS                      = 0x7D,   /* Params 0x00000718 */
  MEMORY_WRITE                 = 0x7E,   /* Params 0x0008AA99 */
  MEMORY_READ                  = 0x7F,   /* Params 0x0008AA99 */
  UI_FLUSH                     = 0x80,   /* Params 0x00000000 */
  UI_READ                      = 0x81,   /* Params 0x00000018 */
  UI_WRITE                     = 0x82,   /* Params 0x00000118 */
  UI_BUTTON                    = 0x83,   /* Params 0x00000318 */
  UI_DRAW                      = 0x84,   /* Params 0x00000218 */
  TIMER_WAIT                   = 0x85,   /* Params 0x000000AA */
  TIMER_READY                  = 0x86,   /* Params 0x0000000A */
  TIMER_READ                   = 0x87,   /* Params 0x0000000A */
  BP0                          = 0x88,   /* Params 0x00000000 */
  BP1                          = 0x89,   /* Params 0x00000000 */
  BP2                          = 0x8A,   /* Params 0x00000000 */
  BP3                          = 0x8B,   /* Params 0x00000000 */
  BP_SET                       = 0x8C,   /* Params 0x00000A89 */
  MATH                         = 0x8D,   /* Params 0x00000D18 */
  RANDOM                       = 0x8E,   /* Params 0x00000999 */
  TIMER_READ_US                = 0x8F,   /* Params 0x0000000A */
  KEEP_ALIVE                   = 0x90,   /* Params 0x00000008 */
  COM_READ                     = 0x91,   /* Params 0x00000818 */
  COM_WRITE                    = 0x92,   /* Params 0x00000918 */
  SOUND                        = 0x94,   /* Params 0x00000A18 */
  SOUND_TEST                   = 0x95,   /* Params 0x00000008 */
  SOUND_READY                  = 0x96,   /* Params 0x00000000 */
  INPUT_SAMPLE                 = 0x97,   /* Params 0xB888899A */
  INPUT_DEVICE_LIST            = 0x98,   /* Params 0x00000888 */
  INPUT_DEVICE                 = 0x99,   /* Params 0x00000B18 */
  INPUT_READ                   = 0x9A,   /* Params 0x00088888 */
  INPUT_TEST                   = 0x9B,   /* Params 0x00000888 */
  INPUT_READY                  = 0x9C,   /* Params 0x00000088 */
  INPUT_READSI                 = 0x9D,   /* Params 0x000B8888 */
  INPUT_READEXT                = 0x9E,   /* Params 0x00288888 */
  INPUT_WRITE                  = 0x9F,   /* Params 0x00008888 */
  OUTPUT_SET_TYPE              = 0xA1,   /* Params 0x00000888 */
  OUTPUT_RESET                 = 0xA2,   /* Params 0x00000088 */
  OUTPUT_STOP                  = 0xA3,   /* Params 0x00000888 */
  OUTPUT_POWER                 = 0xA4,   /* Params 0x00000888 */
  OUTPUT_SPEED                 = 0xA5,   /* Params 0x00000888 */
  OUTPUT_START                 = 0xA6,   /* Params 0x00000088 */
  OUTPUT_POLARITY              = 0xA7,   /* Params 0x00000888 */
  OUTPUT_READ                  = 0xA8,   /* Params 0x0000A888 */
  OUTPUT_TEST                  = 0xA9,   /* Params 0x00000888 */
  OUTPUT_READY                 = 0xAA,   /* Params 0x00000088 */
  OUTPUT_STEP_POWER            = 0xAC,   /* Params 0x08AAA888 */
  OUTPUT_TIME_POWER            = 0xAD,   /* Params 0x08AAA888 */
  OUTPUT_STEP_SPEED            = 0xAE,   /* Params 0x08AAA888 */
  OUTPUT_TIME_SPEED            = 0xAF,   /* Params 0x08AAA888 */
  OUTPUT_STEP_SYNC             = 0xB0,   /* Params 0x008A9888 */
  OUTPUT_TIME_SYNC             = 0xB1,   /* Params 0x008A9888 */
  OUTPUT_CLR_COUNT             = 0xB2,   /* Params 0x00000088 */
  OUTPUT_GET_COUNT             = 0xB3,   /* Params 0x00000A88 */
  OUTPUT_PRG_STOP              = 0xB4,   /* Params 0x00000000 */
  FILE                         = 0xC0,   /* Params 0x00000418 */
  ARRAY                        = 0xC1,   /* Params 0x00000C18 */
  ARRAY_WRITE                  = 0xC2,   /* Params 0x00000FA9 */
  ARRAY_READ                   = 0xC3,   /* Params 0x00000FA9 */
  ARRAY_APPEND                 = 0xC4,   /* Params 0x000000F9 */
  MEMORY_USAGE                 = 0xC5,   /* Params 0x000000AA */
  FILENAME                     = 0xC6,   /* Params 0x00000C18 */
  READ8                        = 0xC8,   /* Params 0x00000888 */
  READ16                       = 0xC9,   /* Params 0x00000989 */
  READ32                       = 0xCA,   /* Params 0x00000A8A */
  READF                        = 0xCB,   /* Params 0x00000B8B */
  WRITE8                       = 0xCC,   /* Params 0x00000888 */
  WRITE16                      = 0xCD,   /* Params 0x00000989 */
  WRITE32                      = 0xCE,   /* Params 0x00000A8A */
  WRITEF                       = 0xCF,   /* Params 0x00000B8B */
  COM_READY                    = 0xD0,   /* Params 0x00000088 */
  COM_READDATA                 = 0xD1,   /* Params 0x00008988 */
  COM_WRITEDATA                = 0xD2,   /* Params 0x00008988 */
  COM_GET                      = 0xD3,   /* Params 0x00000E18 */
  COM_SET                      = 0xD4,   /* Params 0x00000F18 */
  COM_TEST                     = 0xD5,   /* Params 0x00000888 */
  COM_REMOVE                   = 0xD6,   /* Params 0x00000088 */
  COM_WRITEFILE                = 0xD7,   /* Params 0x00008888 */
  MAILBOX_OPEN                 = 0xD8,   /* Params 0x00088888 */
  MAILBOX_WRITE                = 0xD9,   /* Params 0x00028888 */
  MAILBOX_READ                 = 0xDA,   /* Params 0x00000288 */
  MAILBOX_TEST                 = 0xDB,   /* Params 0x00000088 */
  MAILBOX_READY                = 0xDC,   /* Params 0x00000008 */
  MAILBOX_CLOSE                = 0xDD,   /* Params 0x00000008 */
  TST                          = 0xFF,   /* Params 0x00000618 */
};

/* Sub-opcodes, group 0 (second nibble of Params == 0).  */
enum SubCodes0
{
  GET_VBATT                    = 1,
  GET_IBATT                    = 2,
  GET_OS_VERS                  = 3,
  GET_EVENT                    = 4,
  GET_TBATT                    = 5,
  GET_IINT                     = 6,
  GET_IMOTOR                   = 7,
  GET_STRING                   = 8,
  GET_HW_VERS                  = 9,
  GET_FW_VERS                  = 10,
  GET_FW_BUILD                 = 11,
  GET_OS_BUILD                 = 12,
  GET_ADDRESS                  = 13,
  GET_CODE                     = 14,
  KEY                          = 15,
  GET_SHUTDOWN                 = 16,
  GET_WARNING                  = 17,
  GET_LBATT                    = 18,
  TEXTBOX_READ                 = 21,
  GET_VERSION                  = 26,
  GET_IP                       = 27,
  GET_SDCARD                   = 30,
  GET_USBSTICK                 = 31,
};

/* Sub-opcodes, group 1 (second nibble of Params == 1).  */
enum SubCodes1
{
  WRITE_FLUSH                  = 1,
  FLOATVALUE                   = 2,
  STAMP                        = 3,
  PUT_STRING                   = 8,
  VALUE8                       = 9,
  VALUE16                      = 10,
  VALUE32                      = 11,
  VALUEF                       = 12,
  CODE                         = 14,
  DOWNLOAD_END                 = 15,
  SCREEN_BLOCK                 = 16,
  ALLOW_PULSE                  = 17,
  SET_PULSE                    = 18,
  TEXTBOX_APPEND               = 21,
  SET_BUSY                     = 22,
  SET_TESTPIN                  = 24,
  INIT_RUN                     = 25,
  UPDATE_RUN                   = 26,
  LED                          = 27,
  POWER                        = 29,
  GRAPH_SAMPLE                 = 30,
  TERMINAL                     = 31,
};

/* Sub-opcodes, group 2 (second nibble of Params == 2).  */
enum SubCodes2
{
  UPDATE                       = 0,
  CLEAN                        = 1,
  PIXEL                        = 2,
  LINE                         = 3,
  CIRCLE                       = 4,
  TEXT                         = 5,
  ICON                         = 6,
  PICTURE                      = 7,
  VALUE                        = 8,
  FILLRECT                     = 9,
  RECT                         = 10,
  NOTIFICATION                 = 11,
  QUESTION                     = 12,
  KEYBOARD                     = 13,
  BROWSE                       = 14,
  VERTBAR                      = 15,
  INVERSERECT                  = 16,
  SELECT_FONT                  = 17,
  TOPLINE                      = 18,
  FILLWINDOW                   = 19,
  SCROLL                       = 20,
  DOTLINE                      = 21,
  VIEW_VALUE                   = 22,
  VIEW_UNIT                    = 23,
  FILLCIRCLE                   = 24,
  STORE                        = 25,
  RESTORE                      = 26,
  ICON_QUESTION                = 27,
  BMPFILE                      = 28,
  POPUP                        = 29,
  GRAPH_SETUP                  = 30,
  GRAPH_DRAW                   = 31,
  TEXTBOX                      = 32,
};

/* Sub-opcodes, group 3 (second nibble of Params == 3).  */
enum SubCodes3
{
  SHORTPRESS                   = 1,
  LONGPRESS                    = 2,
  WAIT_FOR_PRESS               = 3,
  FLUSH                        = 4,
  PRESS                        = 5,
  RELEASE                      = 6,
  GET_HORZ                     = 7,
  GET_VERT                     = 8,
  PRESSED                      = 9,
  SET_BACK_BLOCK               = 10,
  GET_BACK_BLOCK               = 11,
  TESTSHORTPRESS               = 12,
  TESTLONGPRESS                = 13,
  GET_BUMBED                   = 14,
  GET_CLICK                    = 15,
};

/* Sub-opcodes, group 4 (second nibble of Params == 4).  */
enum SubCodes4
{
  OPEN_APPEND                  = 0,
  OPEN_READ                    = 1,
  OPEN_WRITE                   = 2,
  READ_VALUE                   = 3,
  WRITE_VALUE                  = 4,
  READ_TEXT                    = 5,
  WRITE_TEXT                   = 6,
  CLOSE                        = 7,
  LOAD_IMAGE                   = 8,
  GET_HANDLE                   = 9,
  MAKE_FOLDER                  = 10,
  GET_POOL                     = 11,
  SET_LOG_SYNC_TIME            = 12,
  GET_FOLDERS                  = 13,
  GET_LOG_SYNC_TIME            = 14,
  GET_SUBFOLDER_NAME           = 15,
  WRITE_LOG                    = 16,
  CLOSE_LOG                    = 17,
  GET_IMAGE                    = 18,
  GET_ITEM                     = 19,
  GET_CACHE_FILES              = 20,
  PUT_CACHE_FILE               = 21,
  GET_CACHE_FILE               = 22,
  DEL_CACHE_FILE               = 23,
  DEL_SUBFOLDER                = 24,
  GET_LOG_NAME                 = 25,
  OPEN_LOG                     = 27,
  READ_BYTES                   = 28,
  WRITE_BYTES                  = 29,
  REMOVE                       = 30,
  MOVE                         = 31,
};

/* Sub-opcodes, group 5 (second nibble of Params == 5).  */
enum SubCodes5
{
  OBJ_STOP                     = 0,
  OBJ_START                    = 4,
  GET_STATUS                   = 22,
  GET_SPEED                    = 23,
  GET_PRGRESULT                = 24,
  SET_INSTR                    = 25,
};

/* Sub-opcodes, group 6 (second nibble of Params == 6).  */
enum SubCodes6
{
  SET_ERROR                    = 1,
  GET_ERROR                    = 2,
  ERRORTEXT                    = 3,
  GET_VOLUME                   = 4,
  SET_VOLUME                   = 5,
  GET_MINUTES                  = 6,
  SET_MINUTES                  = 7,
  TST_OPEN                     = 10,
  TST_CLOSE                    = 11,
  TST_READ_PINS                = 12,
  TST_WRITE_PINS               = 13,
  TST_READ_ADC                 = 14,
  TST_WRITE_UART               = 15,
  TST_READ_UART                = 16,
  TST_ENABLE_UART              = 17,
  TST_DISABLE_UART             = 18,
  TST_ACCU_SWITCH              = 19,
  TST_BOOT_MODE2               = 20,
  TST_POLL_MODE2               = 21,
  TST_CLOSE_MODE2              = 22,
  TST_RAM_CHECK                = 23,
};

/* Sub-opcodes, group 7 (second nibble of Params == 7).  */
enum SubCodes7
{
  GET_SIZE                     = 1,
  ADD                          = 2,
  COMPARE                      = 3,
  DUPLICATE                    = 5,
  VALUE_TO_STRING              = 6,
  STRING_TO_VALUE              = 7,
  STRIP                        = 8,
  NUMBER_TO_STRING             = 9,
  SUB                          = 10,
  VALUE_FORMATTED              = 11,
  NUMBER_FORMATTED             = 12,
};

/* Sub-opcodes, group 8 (second nibble of Params == 8).  */
enum SubCodes8
{
  COMMAND                      = 14,
};

/* Sub-opcodes, group 9 (second nibble of Params == 9).  */
enum SubCodes9
{
  REPLY                        = 14,
};

/* Sub-opcodes, group 10 (second nibble of Params == 10).  */
enum SubCodes10
{
  BREAK                        = 0,
  TONE                         = 1,
  PLAY                         = 2,
  REPEAT                       = 3,
  SERVICE                      = 4,
};

/* Sub-opcodes, group 11 (second nibble of Params == 11).  */
enum SubCodes11
{
  INSERT_TYPE                  = 1,
  GET_FORMAT                   = 2,
  CAL_MINMAX                   = 3,
  CAL_DEFAULT                  = 4,
  GET_TYPEMODE                 = 5,
  GET_SYMBOL                   = 6,
  CAL_MIN                      = 7,
  CAL_MAX                      = 8,
  SETUP                        = 9,
  CLR_ALL                      = 10,
  GET_RAW                      = 11,
  GET_CONNECTION               = 12,
  STOP_ALL                     = 13,
  SET_TYPEMODE                 = 14,
  READY_IIC                    = 15,
  GET_NAME                     = 21,
  GET_MODENAME                 = 22,
  SET_RAW                      = 23,
  GET_FIGURES                  = 24,
  GET_CHANGES                  = 25,
  CLR_CHANGES                  = 26,
  READY_PCT                    = 27,
  READY_RAW                    = 28,
  READY_SI                     = 29,
  GET_MINMAX                   = 30,
  GET_BUMPS                    = 31,
};

/* Sub-opcodes, group 12 (second nibble of Params == 12).  */
enum SubCodes12
{
  DELETE                       = 0,
  CREATE8                      = 1,
  CREATE16                     = 2,
  CREATE32                     = 3,
  CREATEF                      = 4,
  RESIZE                       = 5,
  FILL                         = 6,
  COPY                         = 7,
  INIT8                        = 8,
  INIT16                       = 9,
  INIT32                       = 10,
  INITF                        = 11,
  SIZE                         = 12,
  READ_CONTENT                 = 13,
  WRITE_CONTENT                = 14,
  READ_SIZE                    = 15,
  EXIST                        = 16,
  TOTALSIZE                    = 17,
  SPLIT                        = 18,
  MERGE                        = 19,
  CHECK                        = 20,
  PACK                         = 21,
  UNPACK                       = 22,
  GET_FOLDERNAME               = 23,
};

/* Sub-opcodes, group 13 (second nibble of Params == 13).  */
enum SubCodes13
{
  EXP                          = 1,
  MOD                          = 2,
  FLOOR                        = 3,
  CEIL                         = 4,
  ROUND                        = 5,
  ABS                          = 6,
  NEGATE                       = 7,
  SQRT                         = 8,
  LOG                          = 9,
  LN                           = 10,
  SIN                          = 11,
  COS                          = 12,
  TAN                          = 13,
  ASIN                         = 14,
  ACOS                         = 15,
  ATAN                         = 16,
  MOD8                         = 17,
  MOD16                        = 18,
  MOD32                        = 19,
  POW                          = 20,
  TRUNC                        = 21,
};

/* Sub-opcodes, group 14 (second nibble of Params == 14).  */
enum SubCodes14
{
  GET_ON_OFF                   = 1,
  GET_VISIBLE                  = 2,
  GET_RESULT                   = 4,
  GET_PIN                      = 5,
  SEARCH_ITEMS                 = 8,
  SEARCH_ITEM                  = 9,
  FAVOUR_ITEMS                 = 10,
  FAVOUR_ITEM                  = 11,
  GET_ID                       = 12,
  GET_BRICKNAME                = 13,
  GET_NETWORK                  = 14,
  GET_PRESENT                  = 15,
  GET_ENCRYPT                  = 16,
  CONNEC_ITEMS                 = 17,
  CONNEC_ITEM                  = 18,
  GET_INCOMING                 = 19,
  GET_MODE2                    = 20,
};

/* Sub-opcodes, group 15 (second nibble of Params == 15).  */
enum SubCodes15
{
  SET_ON_OFF                   = 1,
  SET_VISIBLE                  = 2,
  SET_SEARCH                   = 3,
  SET_PIN                      = 5,
  SET_PASSKEY                  = 6,
  SET_CONNECTION               = 7,
  SET_BRICKNAME                = 8,
  SET_MOVEUP                   = 9,
  SET_MOVEDOWN                 = 10,
  SET_ENCRYPT                  = 11,
  SET_SSID                     = 12,
  SET_MODE2                    = 13,
};

/* ------------------------------------------------------------------ */
/*  Params encoding                                                    */
/*                                                                     */
/*  Params is a sequence of nibbles, least significant first.  Each    */
/*  nibble is one parameter:                                          */
/*                                                                     */
/*    0x0, 0x4   literal byte, printed as a character                  */
/*    0x1        constant, 8 bit   (LC1)                               */
/*    0x2        constant, 16 bit  (LC2)                               */
/*    0x3        constant, 32 bit  (LC4)                               */
/*    0x5        label, 8 bit                                          */
/*    0x6        label, 16 bit                                         */
/*    0x7        label, 32 bit                                         */
/*    0x8..0xB   local variable, 8/16/32/float  (DATA8..DATAF)         */
/*    0x28..0x2B global variable, 8/16/32/float                        */
/*                                                                     */
/*  A leading nibble of 0x1 in OpCodes[] means "this opcode has        */
/*  sub-opcodes"; the next nibble selects the group in SubCodes[][].   */
/* ------------------------------------------------------------------ */

extern OPCODE   OpCodes[OPCODES];
extern OPCODE   SubCodes[SUBCODE_GROUPS][SUBCODES];
extern char    *ParTypeNames[4];
extern int      ParMin[3];
extern int      ParMax[3];

#endif /* BYTECODES_H */
