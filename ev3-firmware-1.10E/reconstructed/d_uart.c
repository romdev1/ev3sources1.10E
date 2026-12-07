/*
 *  d_uart.c  --  /dev/lms_uart, the four UART sensor ports
 *
 *  Reconstructed from d_uart.ko of firmware 1.10E.
 *
 *  EV3 sensor ports 1 and 2 are plain UARTs (UART1 at 0x01D0C000,
 *  UART2 at 0x01C42000).  Ports 3 and 4 are driven by the PRU
 *  (programmable real-time unit) as software UARTs, which is why this
 *  module also registers a platform driver called
 *  serial_omapl_pru_driver.
 *
 *  Every port runs the same five state machine steps:
 *
 *      IDLE -> FLUSH -> CMD -> ACK_WAIT -> TERMINAL
 *
 *  (see UartStateText[]).  The high level protocol is the NXT/EV3 sensor
 *  protocol: 0x02 <type> <cmd> <data...> with a checksum, answered by
 *  0x02 <type> <cmd> <data...> <cksum>.
 *
 *  All names, tables and constants come from the binary.  The 7268 byte
 *  Device1TimerInterrupt1 is summarised; the rest is reconstructed.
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
  #include <linux/platform_device.h>
#include  <asm/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("The LEGO Group");
MODULE_DESCRIPTION(MODULE_NAME);
MODULE_SUPPORTED_DEVICE(DEVICE1_NAME);

module_init(ModuleInit);
module_exit(ModuleExit);


extern char                  *da8xx_syscfg0_base;
extern void                  *mem_map;
extern void                  *davinci_ioremap(unsigned long phys, unsigned int size, int flags);
extern void                   davinci_iounmap(void *addr);


#define   MODULE_NAME         "uart_module"
#define   DEVICE1_NAME        "lms_uart"
#define   DEVICE2_NAME        "lms_tst_uart"

#define   PORTS               4
#define   PINS_PER_PORT       5
#define   UART_PORT_SIZE      176
#define   UART_TYPE_SIZE      448
#define   BUFFER_SIZE         256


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

/*  The five pins of one sensor port, in the order they appear in the
 *  initialiser tables.  Only entries 0 and 1 are ever used by the
 *  driver: entry 0 is switched in UartPortEnable / UartPortDisable and
 *  entry 1 has its pin mux set to the UART function.  Entries 2..4 are
 *  configured once by InitGpio() and never referenced again, so their
 *  function cannot be observed from the code.
 */
enum      UartPins
{
  UART_PWR,     /* +0  power switch                            */
  UART_RX,      /* +1  pin muxed to the UART function          */
  UART_TX,      /* +2                                          */
  UART_GND,     /* +3                                          */
  UART_DET      /* +4  sensor detect                           */
};


/* ------------------------------------------------------------------ */
/*  Tables                                                             */
/* ------------------------------------------------------------------ */

/*  Sensor port wires.  [sym]  */
/*  Pin numbers, straight out of the .data initialisers.  Reg and Mask
 *  are filled in by InitGpio().  -1 means "not connected".
 */
INPIN     FINAL_InputUartPin[PORTS][PINS_PER_PORT] =
{
  { { GPx_y(8, 11) , NULL, 0 }, { GPx_y(9, 3) , NULL, 0 }, { GPx_y(9, 4) , NULL, 0 }, { GPx_y(0, 2) , NULL, 0 }, { GPx_y(0, 15) , NULL, 0 } },
  { { GPx_y(8, 14) , NULL, 0 }, { GPx_y(9, 1) , NULL, 0 }, { GPx_y(9, 2) , NULL, 0 }, { GPx_y(0, 14), NULL, 0 }, { GPx_y(0, 13) , NULL, 0 } },
  { { GPx_y(7, 9)  , NULL, 0 }, { -1          , NULL, 0 }, { -1          , NULL, 0 }, { GPx_y(0, 12), NULL, 0 }, { GPx_y(1, 14) , NULL, 0 } },
  { { GPx_y(7, 10) , NULL, 0 }, { -1          , NULL, 0 }, { -1          , NULL, 0 }, { GPx_y(1, 13), NULL, 0 }, { GPx_y(1, 15) , NULL, 0 } }
};

INPIN     FINALB_InputUartPin[PORTS][PINS_PER_PORT] =
{
  { { GPx_y(8, 11) , NULL, 0 }, { GPx_y(9, 3) , NULL, 0 }, { GPx_y(9, 4) , NULL, 0 }, { GPx_y(0, 2) , NULL, 0 }, { GPx_y(0, 15) , NULL, 0 } },
  { { GPx_y(8, 14) , NULL, 0 }, { GPx_y(9, 1) , NULL, 0 }, { GPx_y(9, 2) , NULL, 0 }, { GPx_y(0, 14), NULL, 0 }, { GPx_y(0, 13) , NULL, 0 } },
  { { GPx_y(7, 9)  , NULL, 0 }, { GPx_y(10, 3), NULL, 0 }, { -1          , NULL, 0 }, { GPx_y(0, 12), NULL, 0 }, { GPx_y(1, 14) , NULL, 0 } },
  { { GPx_y(7, 10) , NULL, 0 }, { GPx_y(10, 2), NULL, 0 }, { -1          , NULL, 0 }, { GPx_y(1, 13), NULL, 0 }, { GPx_y(1, 15) , NULL, 0 } }
};

INPIN     EP2_InputUartPin[PORTS][PINS_PER_PORT] =
{
  { { GPx_y(8, 11) , NULL, 0 }, { GPx_y(9, 3) , NULL, 0 }, { GPx_y(9, 4) , NULL, 0 }, { GPx_y(0, 2) , NULL, 0 }, { GPx_y(0, 15) , NULL, 0 } },
  { { GPx_y(8, 14) , NULL, 0 }, { GPx_y(9, 1) , NULL, 0 }, { GPx_y(9, 2) , NULL, 0 }, { GPx_y(0, 14), NULL, 0 }, { GPx_y(0, 13) , NULL, 0 } },
  { { GPx_y(7, 9)  , NULL, 0 }, { GPx_y(10, 3), NULL, 0 }, { -1          , NULL, 0 }, { GPx_y(0, 12), NULL, 0 }, { GPx_y(1, 14) , NULL, 0 } },
  { { GPx_y(7, 10) , NULL, 0 }, { GPx_y(10, 2), NULL, 0 }, { -1          , NULL, 0 }, { GPx_y(0, 1) , NULL, 0 }, { GPx_y(1, 15) , NULL, 0 } }
};

INPIN     *pInputUartPin[] =
{
  [FINAL]     =   FINAL_InputUartPin,
  [FINALB]    =   FINALB_InputUartPin,
  [EP2]       =   EP2_InputUartPin,
};

INPIN     InputUartPin[PORTS][PINS_PER_PORT];

/*  Production test pin: GP2_7 on every hardware revision.  [sym]  */
INPIN     FINAL_TestPin[1]  = { { GPx_y(2, 7), NULL, 0 } };
INPIN     FINALB_TestPin[1] = { { GPx_y(2, 7), NULL, 0 } };
INPIN     EP2_TestPin[1]    = { { GPx_y(2, 7), NULL, 0 } };
INPIN     *pTestPin[]       = { [FINAL] = FINAL_TestPin, [FINALB] = FINALB_TestPin, [EP2] = EP2_TestPin };
INPIN     TestPin[1];

MUXREG    MuxRegMap[] =
{
  { GPx_y(0, 1)  , 0x001, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(0, 2)  , 0x001, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(0, 3)  , 0x001, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(0, 4)  , 0x001, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(0, 5)  , 0x001, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(0, 6)  , 0x001, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(0, 7)  , 0x001, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(0, 11) , 0x000, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(0, 12) , 0x000, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(0, 13) , 0x000, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(0, 14) , 0x000, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(0, 15) , 0x000, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(1, 0)  , 0x004, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(1, 8)  , 0x003, 0, 0xFFFFFFF0, 0x00000004 },
  { GPx_y(1, 9)  , 0x002, 0, 0xF0FFFFFF, 0x04000000 },
  { GPx_y(1, 10) , 0x002, 0, 0xFF0FFFFF, 0x00400000 },
  { GPx_y(1, 11) , 0x002, 0, 0xFFF0FFFF, 0x00040000 },
  { GPx_y(1, 12) , 0x002, 0, 0xFFFF0FFF, 0x00004000 },
  { GPx_y(1, 13) , 0x002, 0, 0xFFFFF0FF, 0x00000400 },
  { GPx_y(1, 14) , 0x002, 0, 0xFFFFFF0F, 0x00000040 },
  { GPx_y(1, 15) , 0x002, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(2, 0)  , 0x006, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(2, 1)  , 0x006, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(2, 2)  , 0x006, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(2, 3)  , 0x006, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(2, 4)  , 0x006, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(2, 5)  , 0x006, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(2, 6)  , 0x006, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(2, 7)  , 0x006, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(2, 8)  , 0x005, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(2, 9)  , 0x005, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(2, 10) , 0x005, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(2, 11) , 0x005, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(2, 12) , 0x005, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(2, 13) , 0x005, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(3, 0)  , 0x008, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(3, 1)  , 0x008, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(3, 2)  , 0x008, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(3, 3)  , 0x008, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(3, 4)  , 0x008, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(3, 5)  , 0x008, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(3, 6)  , 0x008, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(3, 7)  , 0x008, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(3, 8)  , 0x007, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(3, 9)  , 0x007, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(3, 10) , 0x007, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(3, 11) , 0x007, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(3, 12) , 0x007, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(3, 13) , 0x007, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(3, 14) , 0x007, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(3, 15) , 0x007, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(4, 1)  , 0x00a, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(4, 8)  , 0x009, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(4, 9)  , 0x009, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(4, 10) , 0x009, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(4, 12) , 0x009, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(4, 14) , 0x009, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(5, 0)  , 0x00c, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(5, 1)  , 0x00c, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(5, 2)  , 0x00c, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(5, 3)  , 0x00c, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(5, 4)  , 0x00c, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(5, 5)  , 0x00c, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(5, 6)  , 0x00c, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(5, 7)  , 0x00c, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(5, 8)  , 0x00b, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(5, 9)  , 0x00b, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(5, 10) , 0x00b, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(5, 11) , 0x00b, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(5, 12) , 0x00b, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(5, 13) , 0x00b, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(5, 14) , 0x00b, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(5, 15) , 0x00b, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(6, 0)  , 0x013, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(6, 1)  , 0x013, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(6, 2)  , 0x013, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(6, 3)  , 0x013, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(6, 4)  , 0x013, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(6, 5)  , 0x010, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(6, 6)  , 0x00e, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(6, 7)  , 0x00e, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(6, 8)  , 0x00d, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(6, 9)  , 0x00d, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(6, 10) , 0x00d, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(6, 11) , 0x00d, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(6, 12) , 0x00d, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(6, 13) , 0x00d, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(6, 14) , 0x00d, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(6, 15) , 0x00d, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(7, 4)  , 0x011, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(7, 8)  , 0x011, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(7, 9)  , 0x011, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(7, 10) , 0x010, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(7, 11) , 0x010, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(7, 12) , 0x010, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(7, 13) , 0x010, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(7, 14) , 0x010, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(7, 15) , 0x010, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(8, 2)  , 0x003, 0, 0xF0FFFFFF, 0x04000000 },
  { GPx_y(8, 3)  , 0x003, 0, 0xFF0FFFFF, 0x00400000 },
  { GPx_y(8, 5)  , 0x003, 0, 0xFFFF0FFF, 0x00004000 },
  { GPx_y(8, 6)  , 0x003, 0, 0xFFFFF0FF, 0x00000400 },
  { GPx_y(8, 8)  , 0x013, 0, 0xFFFFFF0F, 0x00000080 },
  { GPx_y(8, 9)  , 0x013, 0, 0xFFFFFFF0, 0x00000008 },
  { GPx_y(8, 10) , 0x012, 0, 0x0FFFFFFF, 0x80000000 },
  { GPx_y(8, 11) , 0x012, 0, 0xF0FFFFFF, 0x08000000 },
  { GPx_y(8, 12) , 0x012, 0, 0xFF0FFFFF, 0x00800000 },
  { GPx_y(8, 13) , 0x012, 0, 0xFFF0FFFF, 0x00080000 },
  { GPx_y(8, 14) , 0x012, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(8, 15) , 0x012, 0, 0xFFFFF0FF, 0x00000800 },
  { GPx_y(9, 1)  , 0x003, 0, 0xFF0FFFFF, 0x00200000 },
  { GPx_y(9, 2)  , 0x003, 0, 0xFFF0FFFF, 0x00020000 },
  { GPx_y(9, 3)  , 0x004, 0, 0x0FFFFFFF, 0x20000000 },
  { GPx_y(9, 4)  , 0x004, 0, 0xF0FFFFFF, 0x02000000 },
  { GPx_y(9, 5)  , 0x003, 0, 0xFFFF0FFF, 0x00001000 },
  { GPx_y(9, 6)  , 0x003, 0, 0xFFFFF0FF, 0x00000100 },
  { GPx_y(9, 7)  , 0x003, 0, 0xFFFFFFF0, 0x00000001 },
  { GPx_y(9, 8)  , 0x003, 0, 0xF0FFFFFF, 0x01000000 },
  { GPx_y(9, 9)  , 0x005, 0, 0xFF0FFFFF, 0x00100000 },
  { GPx_y(9, 10) , 0x005, 0, 0xFFF0FFFF, 0x00010000 },
  { GPx_y(9, 11) , 0x005, 0, 0xFFFFF0FF, 0x00000100 },
  { GPx_y(9, 12) , 0x005, 0, 0xFFFF0FFF, 0x00008000 },
  { GPx_y(9, 13) , 0x005, 0, 0xFFFFFFF0, 0x00000002 },
  { GPx_y(9, 14) , 0x005, 0, 0xFFFFFF0F, 0x00000020 },
  { GPx_y(9, 15) , 0x002, 0, 0x0FFFFFFF, 0x20000000 },
  { GPx_y(10, 0) , 0x001, 0, 0x0FFFFFFF, 0x40000000 },
  { GPx_y(10, 1) , 0x003, 0, 0xFFFFFF0F, 0x00000020 },
  { GPx_y(10, 2) , 0x002, 0, 0xFFF0FFFF, 0x00010000 },
  { GPx_y(10, 3) , 0x002, 0, 0xFFFF0FFF, 0x00001000 },
  { 0xFFFFFFFF, 0, 0, 0, 0 }
};

/*  UART base addresses: UART1 and UART2 are real, 3 and 4 are the PRU.  */
unsigned int  UartBaseAddr[4] = { 0x01D0C000, 0x01C42000, 0, 0 };

/*  Interrupt numbers.  [sym: UartIntr]  */
unsigned short UartIntr[4] = { 53, 25, 0, 0 };

/*  PRU baud rate tables, 52 entries each: for 8x and 16x oversampling.  */
unsigned int  lt_tx_baud_rate[52];
unsigned int  lt_rx_8x_baud_rate[52];
unsigned int  lt_rx_16x_baud_rate[52];

unsigned int  suart_timeout = 10;       /* [sym] ms, module parameter */

/*  State names, one 40 byte slot each.  [sym: UartStateText]  */
enum      UartStates
{
  UART_IDLE = 0,
  UART_FLUSH = 5,
  UART_CMD = 10,
  UART_ACK_WAIT = 15,
  UART_TERMINAL = 20,
  UART_STATES = 25
};

char      UartStateText[UART_STATES][40] =
{
  "IDLE\n", "", "", "", "",
  "FLUSH", "", "", "", "",
  "CMD", "", "", "", "",
  "ACK_WAIT", "", "", "", "",
  "TERMINAL"
};


/* ------------------------------------------------------------------ */
/*  Port state                                                         */
/* ------------------------------------------------------------------ */

/*  One UART port, 176 bytes (0xB0).  The field offsets are the ones the
 *  code uses; the same structure describes the real UARTs and the PRU
 *  ports.
 */
typedef struct
{
  unsigned int   Flags;          /* +0x00  bit flags, see UART_F_*     */
  unsigned int   Baud;           /* +0x04  baud rate                   */
  unsigned int   Value;          /* +0x08  raw 32 bit sensor value     */
  unsigned short Timer;          /* +0x0C  state timer                 */
  unsigned short Timer2;         /* +0x0E  second state timer          */
  unsigned short Detect;         /* +0x10  detect edge counter         */
  unsigned char  Mode;           /* +0x12                              */
  unsigned char  Changed;        /* +0x13                              */
  unsigned char  State;          /* +0x14  UartStates                  */
  unsigned char  Pad15;          /* +0x15                              */
  unsigned char  Pad16;          /* +0x16                              */
  unsigned char  TypeFlags;      /* +0x17                              */
  unsigned char  SubType;        /* +0x18                              */
  unsigned char  LastByte;       /* +0x19                              */
  unsigned char  Retry;          /* +0x1A                              */
  unsigned char  Retry2;         /* +0x1B                              */
  unsigned char  Type;           /* +0x1C                              */
  unsigned char  Device;         /* +0x1D  device type byte            */
  unsigned char  Sent;           /* +0x1E                              */
  unsigned char  Timeout;        /* +0x1F                              */
  char           Name[12];       /* +0x20                              */
  unsigned char  Length;         /* +0x2C                              */
  unsigned char  Index;          /* +0x2D                              */
  unsigned char  TxLength;       /* +0x2E                              */
  unsigned char  TxIndex;        /* +0x2F                              */
  unsigned char  Buffer[0x40];   /* +0x30  message payload             */
  unsigned char  TxBuffer[0x40]; /* +0x70  message being transmitted   */
} UartPortT;

UartPortT     UartPort[PORTS];         /* [sym] */

/*  Template copied over a port to reset it.  Both 0x960 words are
 *  2400 baud, the power-on speed.  0x7D in Device is the "nothing
 *  attached" marker that Device1TimerInterrupt1 compares against.
 */
UartPortT     UartPortDefault =
{
  .Flags  = 0,
  .Baud   = 2400,
  .Value  = 2400,
  .Pad15  = 0xFF,
  .Device = 0x7D,
};

unsigned char UartConfigured[PORTS];   /* [sym] */
unsigned char TypeData[PORTS][UART_TYPE_SIZE];  /* [sym] */
unsigned char Changed[32];             /* [sym] */

/*  Contents of one TypeData slot after a reset.  [sym]  */
unsigned char TypeDefaultUart[0x38] =
{
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7D, 0x6F, 0x00, 0x01,
  0x01, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xC0, 0x7F, 0x44, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xC0, 0x7F, 0x44, 0x0A, 0x00, 0x00, 0x00,
  0x2D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/*  TypeData slot used once a port falls back to terminal mode.  It is
 *  the second entry of the three-entry TypeDefaultUart table in .data.
 */
unsigned char TerminalTypeData[0x38] =
{
  0x54, 0x45, 0x52, 0x4D, 0x49, 0x4E, 0x41, 0x4C,
  0x00, 0x00, 0x00, 0x00, 0x7C, 0x7A, 0x00, 0x00,
  0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xF0, 0x7F, 0x45, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x7A, 0x44, 0x00, 0x00, 0x00, 0x00,
  0x2D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

unsigned int  Uart1Base = 0;           /* [sym] */
unsigned int  Uart2Base = 0;           /* [sym] */

/*  One receive ring and one message assembler per port.  Ports 0 and 1
 *  are fed by their interrupt handlers, 2 and 3 by the PRU.
 */
unsigned short Uart1RecBufIn = 0;      /* [sym] */
unsigned short Uart1RecBufOut = 0;     /* [sym] */
unsigned char  Uart1RecMesIn = 0;      /* [sym] */
unsigned char  Uart1RecMesLng = 0;     /* [sym] */
unsigned char  Uart1RecMes[0x41];      /* [sym] */
unsigned char  Uart1RecBuf[BUFFER_SIZE];   /* [sym] */

unsigned short Uart2RecBufIn = 0;      /* [sym] */
unsigned short Uart2RecBufOut = 0;     /* [sym] */
unsigned char  Uart2RecMesIn = 0;      /* [sym] */
unsigned char  Uart2RecMesLng = 0;     /* [sym] */
unsigned char  Uart2RecMes[0x41];      /* [sym] */
unsigned char  Uart2RecBuf[BUFFER_SIZE];   /* [sym] */

unsigned short Uart3RecBufIn = 0;      /* [sym] */
unsigned short Uart3RecBufOut = 0;     /* [sym] */
unsigned char  Uart3RecMesIn = 0;      /* [sym] */
unsigned char  Uart3RecMesLng = 0;     /* [sym] */
unsigned char  Uart3RecMes[0x41];      /* [sym] */
unsigned char  Uart3RecBuf[BUFFER_SIZE];   /* [sym] */

unsigned short Uart4RecBufIn = 0;      /* [sym] */
unsigned short Uart4RecBufOut = 0;     /* [sym] */
unsigned char  Uart4RecMesIn = 0;      /* [sym] */
unsigned char  Uart4RecMesLng = 0;     /* [sym] */
unsigned char  Uart4RecMes[0x41];      /* [sym] */
unsigned char  Uart4RecBuf[BUFFER_SIZE];   /* [sym] */

unsigned char WriteRequest[PORTS];     /* [sym] */

/*  Names handed to the interrupt subsystem, one per real UART, and the
 *  PRU port array.  [sym]
 */
char         *soft_uart = 0;
unsigned int  dma_phys_addr = 0;       /* [sym] */
unsigned int  dma_vaddr_buff = 0;      /* [sym] */
char          Uart1Name[0x14];
char          Uart2Name[0x14];
unsigned char IntSuccess[4];
unsigned int  Base[4];
struct hrtimer Uart1ReceiveTimer;
unsigned char TestMode = 0;            /* [sym] */
char         *HwId = "03";             /* [sym] */
int           Hw = 0;                  /* [sym] */
unsigned int  GpioBase = 0;            /* [sym] */
unsigned int  kmalloc_ptr = 0;         /* [sym] */
char         *pUart = 0;               /* [sym] */

ktime_t       Uart1ReceiveTime;        /* [sym] */
ktime_t       Device1Time;
struct hrtimer Device1Timer;

module_param(HwId, charp, 0);
module_param(suart_timeout, int, 0);


/*  Function index (names and sizes from .symtab)                      */
/* ------------------------------------------------------------------ */

/*
 *  UART1 / UART2 (the two real 16550-like blocks)
 *    Uart1Interrupt             128      drain the FIFO into the ring
 *    Uart1Read                  100
 *    Uart1Flush                  52
 *    Uart1Exit                   80      hrtimer_cancel + free_irq + iounmap
 *    Uart2Interrupt             136
 *    Uart2Read                   96
 *    Uart2Flush                  56
 *    Uart2Exit                   84
 *    Uart1ReceiveInterruptFake  144      timer fallback for UART1
 *
 *  PRU soft UART (ports 3 and 4, 8 hardware ports)
 *    omapl_pru_suart_probe     2248      platform driver probe
 *    omapl_pru_suart_remove     380
 *    omapl_pru_suart_interrupt  724      shared IRQ handler
 *    pru_suart_startup          420
 *    pru_suart_shutdown         116
 *    pru_suart_set_termios      548
 *    pru_suart_stop_tx          132
 *    pru_suart_start_tx          72
 *    pru_suart_stop_rx          112
 *    pru_suart_tx_empty          60
 *    pru_suart_break_ctl        180
 *    pru_suart_release_port      92
 *    pru_suart_request_port     464
 *    pru_suart_config_port       44
 *    pru_suart_get_mctrl         20
 *    pru_suart_set_mctrl         16
 *    pru_suart_enable_ms         24
 *    Uart3Read / Uart4Read       40
 *    Uart3Exit / Uart4Exit       24
 *
 *  PRU port register layer
 *    pru_softuart_init          412      map, load and start the PRU
 *    pru_softuart_deinit        100
 *    pru_softuart_open          492
 *    pru_softuart_close         120
 *    pru_softuart_getconfig     316
 *    pru_softuart_setconfig     564
 *    pru_softuart_setdatabits   304
 *    pru_softuart_setbaud       316
 *    pru_softuart_read_data     424
 *    pru_softuart_read          272
 *    pru_softuart_write         248
 *    pru_softuart_stopReceive   212
 *    pru_softuart_clrRxFifo     228
 *    pru_softuart_clrRxStatus   168
 *    pru_softuart_clrTxStatus   120
 *    pru_softuart_getRxStatus    88
 *    pru_softuart_getTxStatus    88
 *    pru_softuart_get_isrstatus 220
 *    pru_intr_clr_isrstatus     104
 *    suart_intr_getmask         148
 *    suart_intr_setmask         580
 *    suart_intr_clrmask         596
 *    suart_pru_to_host_intr_enable  76
 *    suart_arm_to_pru_intr       96
 *    pru_set_fifo_timeout        40
 *    pru_ram_read_data           60
 *    pru_ram_write_data          60
 *    pru_ram_read_data_4byte     80
 *    pru_ram_write_data_4byte    80
 *
 *  McASP / PRU control
 *    suart_mcasp_config         344
 *    suart_mcasp_rx_baud_set    312
 *    suart_mcasp_tx_baud_set    116
 *    suart_mcasp_reset           48
 *    suart_mcasp_tx_serialzier_set 36
 *    suart_mcasp_psc_enable     100
 *    suart_mcasp_psc_disable    100
 *    suart_asp_serializer_deactivate 44
 *    pru_enable                 148
 *    pru_disable                144
 *    pru_load                   108
 *    pru_run                     80
 *    pru_set_ram_data           892
 *    arm_to_pru_intr_init       948
 *    pru_mcasp_deinit            28
 *
 *  LEGO ring helpers
 *    lego_pru_read_bytes        240
 *    lego_pru_write_bytes       192
 *    omapl_pru_tx_chars         300
 *    lego_pru_uart_init          84
 *    lego_pru_uart_activate     172
 *    lego_pru_uart_deactivate   144
 *    lego_pru_uart_exit         136
 *    lego_pru_set_baudrate      112
 *
 *  Port logic
 *    UartPortEnable             120
 *    UartPortDisable            100
 *    UartPortSetup              248
 *    UartPortFlush              104
 *    UartPortReceive             80
 *    UartPortSend               132
 *    Device1TimerInterrupt1    7040      the protocol state machine
 *
 *  Module plumbing
 *    Device1Write               240
 *    Device1Read                140
 *    Device1Ioctl               612
 *    Device1Mmap                 88
 *    Device2Write / Device2Read  20 / 20
 *    Device2Ioctl               784
 *    SetGpio / InitGpio    200 / 348
 *    ModuleInit / ModuleExit   888 / 304
 */


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

struct uart_port;
struct ktermios;
struct platform_device;

/*  Defined in the PRU section below.  */
typedef struct PRU_IOMAP    PRU_IOMAP;
typedef struct SUART_PORT   SUART_PORT;

/*  PRU loader interface.  [sym]  */
int   pru_enable(int Core, unsigned int *Regions);
void  pru_disable(unsigned int *Regions);
int   pru_load(int Core, unsigned int Firmware, unsigned int Words,
               unsigned int *Regions);
int   pru_run(int Core, unsigned int *Regions);
void  suart_mcasp_psc_enable(unsigned int Base);
void  suart_mcasp_psc_disable(unsigned int Base);

void      InitGpio(void);
void      SetGpio(int Pin);
void      UartPortEnable(unsigned char Port);
void      UartPortDisable(unsigned char Port);
void      UartPortSetup(unsigned char Port, int Baud);
void      UartPortFlush(unsigned char Port);
int       UartPortReceive(unsigned char Port, unsigned char *Byte);
int       UartPortSend(unsigned char Port, unsigned char Byte);
void      Uart1Flush(void);
void      Uart2Flush(void);
int       Uart1Read(unsigned char *Byte);
int       Uart2Read(unsigned char *Byte);

int       ModuleInit(void);
void      ModuleExit(void);
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer);

int       Device1Ioctl(struct inode *inode, struct file *file,
                       unsigned int cmd, unsigned long arg);
int       Device1Mmap(struct file *file, struct vm_area_struct *vma);
ssize_t   Device1Read(struct file *file, char *buffer, size_t length, loff_t *offset);
ssize_t   Device1Write(struct file *file, const char *buffer, size_t length, loff_t *offset);
int       Device2Ioctl(struct inode *inode, struct file *file,
                       unsigned int cmd, unsigned long arg);
ssize_t   Device2Read(struct file *file, char *buffer, size_t length, loff_t *offset);
ssize_t   Device2Write(struct file *file, const char *buffer, size_t length, loff_t *offset);

/*  PRU soft UART  */
int       pru_softuart_init(unsigned int A, unsigned int B, unsigned int C, unsigned char *Firmware, unsigned int FirmwareSize, unsigned int *Regions);
int       pru_softuart_open(SUART_PORT *Port);
int       pru_softuart_close(SUART_PORT *Port);
int       pru_softuart_getconfig(unsigned short *Port, unsigned char *Config);
int       pru_softuart_setconfig(unsigned short *Port, unsigned char *Config);
int       pru_softuart_setdatabits(unsigned short *Port, unsigned short TxBits, unsigned short RxBits);
int       pru_softuart_setbaud(unsigned short *Port, unsigned short TxBaud, unsigned short RxBaud);
int       pru_softuart_read_data(unsigned short *Port, int Buffer,
                                 unsigned int MaxLen, unsigned int *Got);
int       pru_softuart_read(unsigned short *Port, unsigned int *Address, short Length);
int       pru_softuart_write(unsigned short *Port, unsigned int *Address, short Length);
int       pru_softuart_stopReceive(unsigned short *Port);
int       pru_softuart_clrRxFifo(unsigned short *Port);
int       pru_softuart_clrRxStatus(unsigned short *Port);
int       pru_softuart_clrTxStatus(unsigned short *Port);
int       pru_softuart_getRxStatus(unsigned short *Port);
int       pru_softuart_getTxStatus(unsigned short *Port);
int       pru_softuart_get_isrstatus(unsigned short Port, unsigned short *Status);
int       suart_intr_getmask(unsigned short Port, int Direction, int Mode);
int       suart_intr_setmask(unsigned short Port, int Direction, unsigned int Flags);
int       suart_intr_clrmask(unsigned short Port, int Direction, unsigned int Flags);
int       suart_pru_to_host_intr_enable(unsigned short Port, int Direction, int Enable);
int       suart_arm_to_pru_intr(unsigned short Port);
void      pru_intr_clr_isrstatus(unsigned int Port);
void      pru_set_fifo_timeout(unsigned int Timeout);
void      pru_ram_read_data(unsigned int Offset, void *Dst, unsigned int Len,
                            PRU_IOMAP *Map);
void      pru_ram_write_data(unsigned int Offset, const void *Src,
                             unsigned int Len, PRU_IOMAP *Map);
void      pru_ram_read_data_4byte(unsigned int Offset, unsigned int *Dst, short Count);
int       pru_ram_write_data_4byte(unsigned int Offset, const unsigned int *Src, short Count);
void      suart_mcasp_config(unsigned int Base, unsigned int TxBaud,
                             unsigned int RxBaud, unsigned int Mode, int Context);
int       suart_mcasp_rx_baud_set(unsigned int Baud, int Mode, int Context);
void      suart_mcasp_tx_baud_set(unsigned int Baud, int Context);
void      suart_mcasp_reset(int Context);
void      suart_mcasp_tx_serialzier_set(unsigned int Serializer, int Context);
int       suart_asp_serializer_deactivate(unsigned short Serializer, PRU_IOMAP *Map);
void      pru_set_ram_data(unsigned int *Regions);
int       arm_to_pru_intr_init(void);
int       pru_softuart_deinit(void);
void      pru_mcasp_deinit(void);

unsigned int lego_pru_read_bytes(int Port, unsigned char *Buffer, unsigned int MaxLen);
unsigned int lego_pru_write_bytes(int Port, unsigned char *Src, unsigned int Len);
void      omapl_pru_tx_chars(int Context, int Port);
void      lego_pru_uart_init(int Port);
int       lego_pru_uart_activate(int Port);
void      lego_pru_uart_deactivate(int Port);
void      lego_pru_uart_exit(int Port);
void      lego_pru_set_baudrate(int Port, int Baud);

int       pru_suart_request_port(struct uart_port *Uart);
int       pru_suart_startup(struct uart_port *Uart, int IrqShare);
void      pru_suart_shutdown(struct uart_port *Uart, int IrqShare);
void      pru_suart_set_termios(struct uart_port *Uart, struct ktermios *Termios,
                                struct ktermios *Old, unsigned int Baud);
void      pru_suart_stop_tx(struct uart_port *Uart);
void      pru_suart_start_tx(struct uart_port *Uart);
void      pru_suart_stop_rx(struct uart_port *Uart);
unsigned int pru_suart_tx_empty(struct uart_port *Uart);
void      pru_suart_break_ctl(struct uart_port *Uart, int Break);
void      pru_suart_release_port(struct uart_port *Uart);
void      pru_suart_config_port(struct uart_port *Port, int Flags);
void      pru_suart_init(void);
void      lego_pru_suart_init(void);
void      lego_pru_suart_exit(void);

int       omapl_pru_suart_probe(struct platform_device *Pdev);
int       omapl_pru_suart_remove(struct platform_device *Pdev);
irqreturn_t omapl_pru_suart_interrupt(int Irq, void *Dev);

irqreturn_t Uart1Interrupt(int Irq, void *Dev);
irqreturn_t Uart2Interrupt(int Irq, void *Dev);
enum hrtimer_restart Uart1ReceiveInterruptFake(struct hrtimer *Timer);
int       Uart3Read(unsigned char *Byte);
int       Uart4Read(unsigned char *Byte);
void      Uart1Exit(void);
void      Uart2Exit(void);
void      Uart3Exit(void);
void      Uart4Exit(void);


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

static struct miscdevice Device1 = { .minor = MISC_DYNAMIC_MINOR, .name = DEVICE1_NAME, .fops = &Device1Entries };
static struct miscdevice Device2 = { .minor = MISC_DYNAMIC_MINOR, .name = DEVICE2_NAME, .fops = &Device2Entries };


/* ------------------------------------------------------------------ */
/*  Port primitives                                                    */
/* ------------------------------------------------------------------ */

/*  Power the sensor and hook the interrupt for a real UART port.  */
/*  Power the sensor and put the pin mux into UART mode.  */
void UartPortEnable(unsigned char Port)
{
  SetGpio(InputUartPin[Port][UART_RX].Pin);

  InputUartPin[Port][UART_PWR].Reg[GPIO_CLR_DATA] = InputUartPin[Port][UART_PWR].Mask;
  InputUartPin[Port][UART_PWR].Reg[GPIO_DIR] &= ~InputUartPin[Port][UART_PWR].Mask;

  switch (Port)
  {
    case 0:
      Uart1Flush();
      break;

    case 1:
      Uart2Flush();
      break;

    case 2:
      lego_pru_uart_activate(1);
      break;

    case 3:
      lego_pru_uart_activate(0);
      break;
  }
}


void UartPortDisable(unsigned char Port)
{
  if (Port == 2)
  {
    lego_pru_uart_deactivate(1);
  }
  else if (Port == 3)
  {
    lego_pru_uart_deactivate(0);
  }

  InputUartPin[Port][UART_PWR].Reg[GPIO_SET_DATA] = InputUartPin[Port][UART_PWR].Mask;
  InputUartPin[Port][UART_PWR].Reg[GPIO_DIR] &= ~InputUartPin[Port][UART_PWR].Mask;
}


/*  Baud rate divisor: 48 MHz / (16 * baud) for the real UARTs.  */
/*  Baud rate divisor and frame format.  Ports 0 and 1 are the real
 *  UARTs, 2 and 3 hand the rate to the PRU firmware.
 */
void UartPortSetup(unsigned char Port, int Baud)
{
  unsigned int   Divisor;

  switch (Port)
  {
    case 0:
      Divisor = 132000000 / ((unsigned int)Baud << 4);
      *(volatile unsigned int *)(Uart1Base + 0x0C) = 3;
      *(volatile unsigned int *)(Uart1Base + 0x34) = 0;
      *(volatile unsigned int *)(Uart1Base + 0x20) = Divisor & 0xFF;
      *(volatile unsigned int *)(Uart1Base + 0x24) = (Divisor >> 8) & 0xFF;
      *(volatile unsigned int *)(Uart1Base + 0x08) = 1;
      *(volatile unsigned int *)(Uart1Base + 0x10) = 0;
      *(volatile unsigned int *)(Uart1Base + 0x04) = 0;
      break;

    case 1:
      Divisor = 150000000 / ((unsigned int)Baud << 4);
      *(volatile unsigned int *)(Uart2Base + 0x0C) = 3;
      *(volatile unsigned int *)(Uart2Base + 0x34) = 0;
      *(volatile unsigned int *)(Uart2Base + 0x20) = Divisor & 0xFF;
      *(volatile unsigned int *)(Uart2Base + 0x24) = (Divisor >> 8) & 0xFF;
      *(volatile unsigned int *)(Uart2Base + 0x08) = 1;
      *(volatile unsigned int *)(Uart2Base + 0x10) = 0;
      *(volatile unsigned int *)(Uart2Base + 0x04) = 1;
      break;

    case 2:
      lego_pru_set_baudrate(1, Baud);
      break;

    case 3:
      lego_pru_set_baudrate(0, Baud);
      break;
  }
}


void UartPortFlush(unsigned char Port)
{
  unsigned char  Dummy;

  switch (Port)
  {
    case 0:
      Uart1Flush();
      break;

    case 1:
      Uart2Flush();
      break;

    case 2:
      while (Uart3Read(&Dummy))
      {
      }
      Uart3RecMesIn = 0;
      break;

    case 3:
      while (Uart4Read(&Dummy))
      {
      }
      Uart4RecMesIn = 0;
      break;
  }
}


char UartPortReceive(unsigned char Port, unsigned char *Byte)
{
  switch (Port)
  {
    case 0:
      return Uart1Read(Byte);

    case 1:
      return Uart2Read(Byte);

    case 2:
      return Uart3Read(Byte);

    case 3:
      return Uart4Read(Byte);
  }

  return 0;
}


char UartPortSend(unsigned char Port, unsigned char Byte)
{
  volatile unsigned int *Base;

  switch (Port)
  {
    case 0:
      Base = (volatile unsigned int *)Uart1Base;
      break;

    case 1:
      Base = (volatile unsigned int *)Uart2Base;
      break;

    case 2:
      return (lego_pru_write_bytes(1, &Byte, 1) != 0) ? 1 : 0;

    case 3:
      return (lego_pru_write_bytes(0, &Byte, 1) != 0) ? 1 : 0;

    default:
      return 1;
  }

  /*  LSR bit 5: transmit holding register empty.  */
  if ((Base[5] & 0x20) == 0)
  {
    return 0;
  }

  *Base = Byte;

  return 1;
}


void Uart1Flush(void)
{
  *(volatile unsigned int *)(Uart1Base + 0x08) = 7;   /* reset the FIFO */
  Uart1RecBufOut = 0;
  Uart1RecMesIn  = 0;
  Uart1RecBufIn  = 0;
}


void Uart2Flush(void)
{
  *(volatile unsigned int *)(Uart2Base + 0x08) = 7;   /* reset the FIFO */
  Uart2RecMesIn  = 0;
  Uart2RecBufOut = 0;
  Uart2RecBufIn  = 0;
}


char Uart1Read(unsigned char *Byte)
{
  unsigned int  Out = Uart1RecBufOut;

  if (Uart1RecBufIn == Out)
  {
    return 0;
  }

  *Byte = Uart1RecBuf[Out];
  Uart1RecBufOut = (unsigned short)(Out + 1);

  if (((Out + 1) & 0xFFFF) > 0xFF)
  {
    Uart1RecBufOut = 0;
  }

  return 1;
}


char Uart2Read(unsigned char *Byte)
{
  unsigned int  Out = Uart2RecBufOut;

  if (Uart2RecBufIn == Out)
  {
    return 0;
  }

  *Byte = Uart2RecBuf[Out];
  Uart2RecBufOut = (unsigned short)(Out + 1);

  if (((Out + 1) & 0xFFFF) > 0xFF)
  {
    Uart2RecBufOut = 0;
  }

  return 1;
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_uart                                                      */
/* ------------------------------------------------------------------ */

/*  "P<port> <state> <type> <speed>\r" for the four ports.  */
/*  The four port states, two digits each, the last one terminated with
 *  CR instead of a space.
 */
ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  int            Done  = 0;
  UartPortT     *Port  = UartPort;
  size_t         Size  = 5;
  int            Index = 0;
  size_t         Max;
  const char    *Format;
  unsigned char  State;

  for (;;)
  {
    Max    = 4;
    Format = "%2u ";

    if ((Index > 3) || (length <= Size))
    {
      break;
    }

    if (Index == 3)
    {
      Max    = 5;
      Format = "%2u\r";
      State  = UartPort[3].State;
    }
    else
    {
      State = Port->State;
    }

    Size = (size_t)snprintf(buffer + Done, Max, Format, (unsigned int)State);

    Index++;
    Done   += (int)Size;
    length -= Size;
    Port++;
  }

  return Done;
}


/*  Text command protocol, one command per write:
 *      "<port> <command> <value>\n"
 */
/*  "<port><data...>" - the first byte selects the port, the rest is
 *  queued for transmission.  At most 33 bytes.
 */
ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  unsigned char  Data[0x22];
  unsigned int   i;
  int            Port;
  char          *Dst;

  if (length < 0x22)
  {
    if (access_ok(VERIFY_READ, (void *)buffer, length))
    {
      __copy_from_user(Data, buffer, length);
    }
    else if (length != 0)
    {
      __memzero(Data, length);
    }

    Port = (int)Data[0];

    if (Port < PORTS)
    {
      Dst = pUart + Port * 0x20 + 0xA674;

      for (i = 1; i < length; i++)
      {
        *Dst++ = Data[i];
      }

      *(char *)(pUart + Port + 0xA6F4) = (char)i - 1;
      pUart[Port + 0xA670] |= 0x10;
      WriteRequest[Port] = 1;

      return (ssize_t)i;
    }
  }

  return 0;
}


/*  ioctl: configure one port (type, speed, mode) or read its state.  */
/*  Configuration ioctls.  The argument is a 0x3A byte structure; only
 *  0x38 (port), 0x39 (mode) and, for 0xC00C7500, the 12 byte header
 *  are read.
 */
/*  Configuration ioctls.  The argument points at a 0x3A byte structure;
 *  the port is at +0x38 and the mode at +0x39.
 *
 *      0xC03C7501  copy one TypeData slot out, clear its "changed" flag
 *      0xC00C7500  apply a 12 byte port mask: 'z' enables a port
 *      0xC03C7502  set the "changed" flag of one slot
 *      0xC03C7503  clear bit 0 of the port's status byte
 */
int Device1Ioctl(struct inode *inode, struct file *file,
                 unsigned int cmd, unsigned long arg)
{
  unsigned char *Data = (unsigned char *)arg;
  unsigned char  Local[12];
  int            Port;
  int            Mode;
  int            i;

  if (cmd == 0xC03C7501)
  {
    Mode = (signed char)Data[0x39];
    Port = (signed char)Data[0x38];

    if ((Mode > 7) || (Port > 3))
    {
      return 0;
    }

    if (access_ok(VERIFY_WRITE, (void *)arg, 0x38))
    {
      __copy_to_user(Data,
                     (unsigned char *)TypeData + Port * 0x1C0 + Mode * 0x38,
                     0x38);
    }

    if (Changed[Port * 8 + Mode] == 0)
    {
      Data[0] = 0;
    }

    Changed[Port * 8 + Mode] = 0;

    return 0;
  }

  if (cmd < 0xC03C7501)
  {
    if (cmd != 0xC00C7500)
    {
      return 0;
    }

    if (access_ok(VERIFY_READ, (void *)arg, 12))
    {
      __copy_from_user(Local, Data, 12);
    }
    else
    {
      __memzero(Local, 12);
    }

    for (i = 0; i < PORTS; i++)
    {
      if (Local[i] == 'z')
      {
        if (UartConfigured[i] == 0)
        {
          UartConfigured[i]  = 1;
          UartPort[i].State  = 1;
        }
        else if ((UartPort[i].Mode != 0) && (UartPort[i].Type != Local[8 + i]))
        {
          UartPort[i].Type    = Local[8 + i];
          UartPort[i].Changed = 1;
          pUart[i + 0xA670]  &= 0xF7;
        }
      }
      else
      {
        pUart[i + 0xA670] &= 0xF7;

        if (UartConfigured[i] != 0)
        {
          UartConfigured[i] = 0;
          UartPort[i].State = 0x13;
        }
      }
    }

    return 0;
  }

  if (cmd != 0xC03C7502)
  {
    if (cmd == 0xC03C7503)
    {
      pUart[(signed char)Data[0x38] + 0xA670] &= 0xFE;
    }

    return 0;
  }

  Mode = (signed char)Data[0x39];
  Port = (signed char)Data[0x38];

  if ((Mode > 7) || (Port > 3))
  {
    return 0;
  }

  Changed[Port * 8 + Mode] = 1;

  return 0;
}


int Device1Mmap(struct file *file, struct vm_area_struct *vma)
{
  if (remap_pfn_range(vma, vma->vm_start, (unsigned long)pUart >> 12,
                      vma->vm_end - vma->vm_start, vma->vm_page_prot | 0x180) != 0)
  {
    return -11;
  }
  return 0;
}


/* ------------------------------------------------------------------ */
/*  /dev/lms_tst_uart  (production test)                               */
/* ------------------------------------------------------------------ */

ssize_t Device2Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  return 0;
}


ssize_t Device2Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  return 0;
}


/*  Production test interface.  The argument is 0x48 bytes:
 *      +0  u32  baud rate
 *      +4  u8   port
 *      +5  u8   length
 *      +6  ...  payload
 */
/*  Production test interface.  The argument is 0x48 bytes:
 *      +0  u32  baud rate
 *      +4  u8   port
 *      +5  u8   length
 *      +6  ...  payload
 */
int Device2Ioctl(struct inode *inode, struct file *file,
                 unsigned int cmd, unsigned long arg)
{
  unsigned char *Data = (unsigned char *)arg;
  unsigned char  Local[0x48];
  int            Port;
  int            i;
  signed char    Index;

  if (access_ok(VERIFY_READ, (void *)arg, 0x48))
  {
    __copy_from_user(Local, Data, 0x48);
  }
  else
  {
    __memzero(Local, 0x48);
  }

  Port = Local[4];

  switch (cmd)
  {
    case 0xC0487405:
      TestMode = 1;

      UartPortDisable(0);
      memcpy(&UartPort[0], &UartPortDefault, 0xB0);
      pUart[0 + 0xA670] = 0;
      UartPort[0].State = 0;

      UartPortDisable(1);
      memcpy(&UartPort[1], &UartPortDefault, 0xB0);
      pUart[1 + 0xA670] = 0;
      UartPort[1].State = 0;

      UartPortDisable(2);
      memcpy(&UartPort[2], &UartPortDefault, 0xB0);
      pUart[2 + 0xA670] = 0;
      UartPort[2].State = 0;

      UartPortDisable(3);
      memcpy(&UartPort[3], &UartPortDefault, 0xB0);
      pUart[3 + 0xA670] = 0;
      UartPort[3].State = 0;
      break;

    case 0xC0487406:
      pUart[0 + 0xA670] &= 0xF7;
      UartPort[0].State = 0x13;
      pUart[1 + 0xA670] &= 0xF7;
      UartPort[1].State = 0x13;
      pUart[2 + 0xA670] &= 0xF7;
      UartPort[2].State = 0x13;
      pUart[3 + 0xA670] &= 0xF7;
      TestMode = 0;
      UartPort[3].State = 0x13;
      break;

    case 0xC0487407:
      for (i = 0; i < PORTS; i++)
      {
        memcpy(&UartPort[i], &UartPortDefault, 0xB0);
        UartPort[i].Baud  = *(unsigned int *)&Local[0];
        UartPort[i].State = 1;
      }
      break;

    case 0xC0487408:
      pUart[0 + 0xA670] &= 0xF7;
      UartPort[0].State = 0x13;
      pUart[1 + 0xA670] &= 0xF7;
      UartPort[1].State = 0x13;
      pUart[2 + 0xA670] &= 0xF7;
      UartPort[2].State = 0x13;
      pUart[3 + 0xA670] &= 0xF7;
      UartPort[3].State = 0x13;
      break;

    case 0xC0487409:
      Index = 0;

      while (Index < (signed char)UartPort[Port].Index)
      {
        if ((Index > 0x3F) || (Index >= (signed char)Local[5]))
        {
          break;
        }

        Local[6 + Index] = UartPort[Port].Buffer[Index];
        Index++;
      }

      if (access_ok(VERIFY_WRITE, (void *)arg, 0x48))
      {
        __copy_to_user(Data, Local, 0x48);
      }

      UartPort[Port].Index = 0;
      break;

    case 0xC048740A:
      Index = 0;

      while ((Index <= 0x3F) && ((signed char)Local[5] > Index))
      {
        UartPort[Port].TxBuffer[(unsigned char)Index] = Local[6 + Index];
        Index++;
      }

      UartPort[Port].TxLength = (unsigned char)Index;
      UartPort[Port].TxIndex  = 0;
      break;
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  PRU soft-UART register layer                                       */
/*                                                                     */
/*  Ports 5..8 are the PRU driven UARTs.  Their registers live in the   */
/*  PRU data RAM and are reached through pru_arm_iomap.                */
/*                                                                     */
/*  Layout derived from the accessors themselves:                      */
/*      base(port) = (port >= 5) ? 0x2000 : 0x0000                     */
/*      idx(port)  = (port - 1) & 3                                    */
/*      stride     = 0x20                                              */
/*                                                                     */
/*  Per port, relative to base(port) + idx*0x20:                       */
/*      +0x04  TX data length   (bits 8..9)                            */
/*      +0x06  TX status                                               */
/*      +0x14  RX data length   (bits 8..9)                            */
/*      +0x16  RX status                                               */
/*                                                                     */
/*  Interrupt mask registers:  0x80 + idx  (ports 1..4)                */
/*                             0x2080 + idx (ports 5..8)               */
/*  ISR status:                0x4284, bit (4<<idx) RX, (8<<idx) TX    */
/*  ISR acknowledge:           0x4024, value idx+0x22 / idx+0x23       */
/* ------------------------------------------------------------------ */

#define   PRU_RAM             (&pru_arm_iomap)

/*  The eight regions the PRU loader maps, in the order pru_softuart_init
 *  stores them.  Region[0] is the PRU data RAM window.
 */
typedef struct PRU_IOMAP
{
  unsigned int   Region[8];
} PRU_IOMAP;

PRU_IOMAP     pru_arm_iomap;

/*  PRU internal registers, offsets into the PRU RAM window.  */
#define   PRU_ISR_STATUS      0x4284
#define   PRU_ISR_ACK         0x4024
#define   PRU_CTRL            0x4000

/*  One port descriptor, 10 bytes.  It lives inside the uart_port private
 *  area; the four ports are indexed with a stride of 10.
 */
typedef struct SUART_PORT
{
  unsigned short  Port;          /* +0  PRU port number 1..8            */
  unsigned short  TxMode;        /* +2                                  */
  unsigned short  RxMode;        /* +4                                  */
  unsigned short  Type;          /* +6  mode word                       */
  unsigned short  Open;          /* +8                                  */
} SUART_PORT;

/*  One byte per port, set while it is open.  [sym: gUartStatuTable]  */
unsigned char  gUartStatusTable[8];


static unsigned int PortBase(unsigned short Port)
{
  return (Port < 5) ? 0x0000 : 0x2000;
}

static unsigned int PortIndex(unsigned short Port)
{
  return ((unsigned int)(Port - 1)) & 3;
}


/*  PRU data RAM access.  The 2.6.33 PRU loader exposes a byte window at
 *  pru_arm_iomap; the helpers below are the same ones the original calls.
 */
void pru_ram_read_data(unsigned int Offset, void *Dst, unsigned int Len,
                       PRU_IOMAP *Map)
{
  const volatile unsigned char *src =
      (const volatile unsigned char *)(Map->Region[0] + Offset);
  unsigned char *d = (unsigned char *)Dst;
  unsigned int i;

  for (i = 0; i < Len; i++)
  {
    d[i] = src[i];
  }
}

void pru_ram_write_data(unsigned int Offset, const void *Src,
                        unsigned int Len, PRU_IOMAP *Map)
{
  volatile unsigned char *dst =
      (volatile unsigned char *)(Map->Region[0] + Offset);
  const unsigned char *s = (const unsigned char *)Src;
  unsigned int i;

  for (i = 0; i < Len; i++)
  {
    dst[i] = s[i];
  }
}

void pru_ram_read_data_4byte(unsigned int Offset, unsigned int *Dst,
                             short Count)
{
  const volatile unsigned int *src = (const volatile unsigned int *)Offset;

  while (Count--)
  {
    *Dst++ = *src++;
  }
}

short pru_ram_write_data_4byte(unsigned int Offset, const unsigned int *Src,
                             short Count)
{
  volatile unsigned int *dst = (volatile unsigned int *)Offset;

  while (Count--)
  {
    *dst++ = *Src++;
  }

  return 0;
}


/*  RX status byte of one port.  */
short pru_softuart_getRxStatus(unsigned short *Port)
{
  unsigned short  Value = 0;

  if (Port == NULL)
  {
    return 4;
  }

  pru_ram_read_data(PortBase(*Port) + 0x16 + PortIndex(*Port) * 0x20,
                    &Value, 1, PRU_RAM);

  return Value;
}


/*  TX status byte of one port.  */
short pru_softuart_getTxStatus(unsigned short *Port)
{
  unsigned short  Value = 0;

  if (Port == NULL)
  {
    return 4;
  }

  pru_ram_read_data(PortBase(*Port) + 0x06 + PortIndex(*Port) * 0x20,
                    &Value, 1, PRU_RAM);

  return Value;
}


/*  Number of bytes waiting in the RX FIFO, 0..3.  */
unsigned short pru_softuart_getRxDataLen(unsigned short *Port)
{
  unsigned short  Value = 0;

  if (Port == NULL)
  {
    return 4;
  }

  pru_ram_read_data(PortBase(*Port) + 0x14 + PortIndex(*Port) * 0x20,
                    &Value, 2, PRU_RAM);

  return (unsigned short)((Value >> 8) & 3);
}


unsigned short pru_softuart_getTxDataLen(unsigned short *Port)
{
  unsigned short  Value = 0;

  if (Port == NULL)
  {
    return 4;
  }

  pru_ram_read_data(PortBase(*Port) + 0x04 + PortIndex(*Port) * 0x20,
                    &Value, 2, PRU_RAM);

  return (unsigned short)((Value >> 8) & 3);
}


/*  Interrupt mask of one port.
 *      Direction 2 = RX, anything else = TX.
 *      Mode 0: return "not set", mode 1: "fully set", else 0.
 */
int suart_intr_getmask(unsigned short Port, int Direction, int Mode)
{
  unsigned int   Bit;
  unsigned int   Reg;
  unsigned short Mask = 0;
  unsigned int   Set;
  int            Result;

  if ((Port - 1) * 0x10000u < 0x30001u)      /* 1..4 */
  {
    Reg = 0x80;
    Bit = (unsigned int)(Port - 1);
  }
  else
  {
    if (Port < 5 || Port > 8)
    {
      return 0x13;
    }
    Reg = 0x2080;
    Bit = (unsigned int)(Port - 5);
  }

  if (Direction == 2)
  {
    Bit++;
  }

  Set = (unsigned int)(1u << Bit);

  pru_ram_read_data(Reg, &Mask, 2, PRU_RAM);

  Set &= Mask;

  if (Mode == 0)
  {
    Result = (Set < 1) ? 1 : 0;
  }
  else if (Mode == 1)
  {
    Result = (Set == (unsigned int)(1u << Bit)) ? 1 : 0;
  }
  else
  {
    Result = 0;
  }

  return Result;
}


/*  Acknowledge the pending interrupt of one port.  */
void pru_intr_clr_isrstatus(unsigned int Port)
{
  unsigned int   Reg = (Port < 5) ? 0x83 : 0x2083;
  unsigned short Value = 0;

  pru_ram_read_data(Reg, &Value, 1, PRU_RAM);
  Value &= 0xFFFD;                           /* clear bit 1 */
  pru_ram_write_data(Reg, &Value, 1, PRU_RAM);
}


/*  Collect the pending RX/TX interrupts of one port.
 *  Returns a mask: 1 = RX pending, 2 = TX pending.
 */
short pru_softuart_get_isrstatus(unsigned short Port, unsigned short *Status)
{
  unsigned int   Idx = (unsigned int)(Port - 1) * 2;
  unsigned int   Value = 0;
  unsigned int   Ack;

  *Status = 0;

  pru_ram_read_data_4byte(pru_arm_iomap.Region[0] | PRU_ISR_STATUS, &Value, 1);

  if ((Value & (4u << Idx)) != 0)
  {
    Ack = Idx + 0x22;
    *Status |= 1;
    pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | PRU_ISR_ACK, &Ack, 1);
  }

  pru_ram_read_data_4byte(pru_arm_iomap.Region[0] | PRU_ISR_STATUS, &Value, 1);

  if ((Value & (8u << Idx)) != 0)
  {
    Ack = Idx + 0x23;
    *Status |= 2;
    pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | PRU_ISR_ACK, &Ack, 1);
  }

  return 0;
}


/*  Close one port: clear the DMA flag and mark it free.  */
short pru_softuart_close(SUART_PORT *Port)
{
  if (Port == NULL)
  {
    return 4;
  }

  *(unsigned char *)((unsigned char *)&dma_phys_addr + Port->Port + 3) = 0;
  Port->Open = 0;
  Port->Port = 9;

  return 0;
}


int pru_softuart_pending_tx_request(void)
{
  return 0;
}


/*  Enable or disable the interrupts of one port.
 *      Flag 0x002  enable the RX/TX bit
 *      Flag 0x200  enable the FIFO timeout interrupt
 *      Flags 0x1000..0x8000 enable the per-port error interrupts
 */
int suart_intr_setmask(unsigned short Port, int Direction, unsigned int Flags)
{
  unsigned int   Bit;
  unsigned int   Reg;
  unsigned int   Base = 0;
  unsigned int   Mask;
  unsigned short Value;

  if ((Port - 1) * 0x10000u < 0x30001u)      /* 1..4 */
  {
    Reg = 0x80;
    Bit = (unsigned int)(Port - 1);
  }
  else
  {
    if (Port < 5 || Port > 8)
    {
      return 0x13;
    }
    Reg  = 0x2080;
    Base = 0x2000;
    Bit  = (unsigned int)(Port - 5);
  }

  if (Direction == 2)
  {
    Bit++;
  }

  Mask = 1u << Bit;

  if (Flags & 0x002)
  {
    pru_ram_read_data(Reg, &Value, 2, PRU_RAM);
    Value = (unsigned short)((Value & ~Mask) | Mask);
    pru_ram_write_data(Reg, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x200)
  {
    Value = 0;
    pru_ram_read_data(Reg, &Value, 2, PRU_RAM);
    Value |= 0x200;
    pru_ram_write_data(Reg, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x1000)
  {
    unsigned int  Off = Base + 2 + Bit * 0x10;

    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value |= 0x1000;
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x2000)
  {
    unsigned int  Off = Base + 2 + Bit * 0x10;

    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value |= 0x2000;
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x4000)
  {
    unsigned int  Off = Base + 2 + Bit * 0x10;

    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value |= 0x4000;
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x8000)
  {
    unsigned int  Off = Base + 2 + Bit * 0x10;

    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value |= 0x8000;
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  return 0;
}


/*  Clear the RX error/status bits of one port.  */
short pru_softuart_clrRxStatus(unsigned short *Port)
{
  unsigned short  Value = 0;
  unsigned int    Off;

  if (Port == NULL)
  {
    return 4;
  }

  Off = PortBase(*Port) + 0x16 + PortIndex(*Port) * 0x20;

  pru_ram_read_data(Off, &Value, 1, PRU_RAM);
  Value &= 0xFFC3;
  pru_ram_write_data(Off, &Value, 1, PRU_RAM);

  return (short)Value;
}


short pru_softuart_clrTxStatus(unsigned short *Port)
{
  unsigned short  Value = 0;
  unsigned int    Off;

  if (Port == NULL)
  {
    return 4;
  }

  Off = PortBase(*Port) + 0x06 + PortIndex(*Port) * 0x20;

  pru_ram_read_data(Off, &Value, 1, PRU_RAM);
  Value &= 0xFFFD;
  pru_ram_write_data(Off, &Value, 1, PRU_RAM);

  return (short)Value;
}


/*  The FIFO timeout lives at a single register for all ports.  */
void pru_set_fifo_timeout(unsigned int Timeout)
{
  unsigned short  Value = (unsigned short)Timeout;

  pru_ram_write_data(0x88, &Value, 2, PRU_RAM);
}


/*  Route a port interrupt from the PRU to the host.  */
int suart_pru_to_host_intr_enable(unsigned short Port, int Direction, int Enable)
{
  unsigned int  Idx;
  unsigned int  Reg;
  int           Value;
  int           Result;

  if (Port >= 9)
  {
    return 0x13;
  }

  Idx = (Port - 1) * 2;
  if (Direction == 2)
  {
    Idx++;
  }
  Idx += 0x22;

  Reg = pru_arm_iomap.Region[0] | (Enable == 1 ? 0x4028 : 0x402C);

  Value = (int)Idx;
  pru_ram_write_data_4byte(Reg, (unsigned int *)&Value, 1);

  Result = 0;
  return Result;
}


/*  Kick the PRU for one port.  */
short suart_arm_to_pru_intr(unsigned short Port)
{
  unsigned int  Value;
  int           Result;

  if ((Port - 1) * 0x10000u < 0x30001u)
  {
    Value = 0x20;
  }
  else
  {
    if (Port < 5 || Port > 8)
    {
      return 0x13;
    }
    Value = 0x21;
  }

  pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4020, &Value, 1);
  Result = 0;

  return Result;
}


/*  Drop everything in the RX FIFO and restart reception.  */
short pru_softuart_clrRxFifo(unsigned short *Port)
{
  unsigned short  Value;
  unsigned int    Off;
  unsigned int    Base;

  if (Port == NULL)
  {
    return 4;
  }

  Base = PortBase(*Port);
  Off  = Base + PortIndex(*Port) * 0x20 + 0x10;

  pru_ram_read_data(Off + 0x0C, &Value, 1, PRU_RAM);
  Value = 0;
  pru_ram_write_data(Off + 0x0C, &Value, 1, PRU_RAM);

  pru_ram_read_data(Off, &Value, 2, PRU_RAM);
  Value = (unsigned short)((Value & 0xFFF8) | 6);
  pru_ram_write_data(Off, &Value, 2, PRU_RAM);

  suart_intr_setmask(*Port, 2, 0x4000);
  suart_arm_to_pru_intr(*Port);

  return 0;
}


/*  Stop the RX side: clear the enable bit and release the serializer.  */
/*  Stop the receiver: clear the enable bit and release the McASP
 *  serializer the port was using.
 */
short pru_softuart_stopReceive(unsigned short *Port)
{
  unsigned short  Value;
  unsigned int    Index;
  unsigned int    Off;
  unsigned int    Base;

  if (Port == NULL)
  {
    return 4;
  }

  Index = (unsigned int)(*Port - 1) * 2;

  if (*Port > 4)
  {
    Index -= 8;
  }

  Base = (*Port < 5) ? 0 : 0x2000;
  Off  = Base + (unsigned int)(unsigned short)(Index + 1) * 0x10;

  pru_ram_read_data(Off + 6, &Value, 1, PRU_RAM);
  Value &= 0xFFFE;
  pru_ram_write_data(Off + 6, &Value, 1, PRU_RAM);

  pru_ram_read_data(Off, &Value, 2, PRU_RAM);

  return suart_asp_serializer_deactivate((Value & 0x0F00) >> 8, PRU_RAM);
}


/*  Shut the PRU down and clear both interrupt status registers.  */
short pru_softuart_deinit(void)
{
  unsigned int  Value;

  pru_disable(&pru_arm_iomap.Region[0]);

  Value = 0xFFFFFFFF;
  pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4284, &Value, 1);

  Value = 0xFFFFFFFF;
  pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4280, &Value, 1);

  return 0;
}


/* ------------------------------------------------------------------ */
/*  McBSP / McASP serializer                                           */
/* ------------------------------------------------------------------ */

/*  The PRU soft UART borrows the McASP serializers to shift the bits in
 *  and out.  `pru_arm_iomap` holds a pointer to the McASP register block
 *  at +4.
 */
void suart_mcasp_reset(int Context)
{
  unsigned int  Base = *(unsigned int *)(Context + 4);

  *(volatile unsigned int *)(Base + 0x44) = 0;
  *(volatile unsigned int *)(Base + 0x60) = 0;
  *(volatile unsigned int *)(Base + 0xA0) = 0;
  *(volatile unsigned int *)(Base + 0xC0) = 0xFFFF;
  *(volatile unsigned int *)(Base + 0x80) = 0xFFFF;
}


void suart_mcasp_tx_serialzier_set(unsigned int Serializer, int Context)
{
  unsigned int  Base = *(unsigned int *)(Context + 4);

  *(volatile unsigned int *)(Base + 0x10) |= 1u << (Serializer & 0xFF);
}


/* ------------------------------------------------------------------ */
/*  Port configuration                                                 */
/*                                                                     */
/*  The config block handed to setconfig/getconfig is 9 bytes:         */
/*      +0  u8   TX mode      0x10 = leave untouched                   */
/*      +1  u8   RX mode      0x10 = leave untouched                   */
/*      +2  u16  TX baud divisor  (< 0x181)                            */
/*      +4  u16  RX baud divisor  (< 0x181)                            */
/*      +6  u8   TX data bits     (8..14)                              */
/*      +7  u8   RX data bits     (8..14)                              */
/*      +8  u8   RX stop bits (0 or 1)                                 */
/* ------------------------------------------------------------------ */

/*  Power/clock-control of the two PRU cores.  Each waits for the MStandby
 *  bit to clear, checks the MDSTATUS field and only then reprograms it.
 */
void suart_mcasp_psc_enable(unsigned int Base)
{
  while ((*(volatile unsigned int *)(Base + 0x128) & 1) != 0)
  {
  }

  if ((*(volatile unsigned int *)(Base + 0x81C) & 0x3F) == 3)
  {
    return;
  }

  *(volatile unsigned int *)(Base + 0xA1C) =
      (*(volatile unsigned int *)(Base + 0xA1C) & 0xFFFFFFE0) | 3;
  *(volatile unsigned int *)(Base + 0x120) |= 1;

  while ((*(volatile unsigned int *)(Base + 0x128) & 1) != 0)
  {
  }

  while ((*(volatile unsigned int *)(Base + 0x81C) & 0x3F) != 3)
  {
  }
}


void suart_mcasp_psc_disable(unsigned int Base)
{
  while ((*(volatile unsigned int *)(Base + 0x128) & 1) != 0)
  {
  }

  if ((*(volatile unsigned int *)(Base + 0x81C) & 0x3F) == 1)
  {
    return;
  }

  *(volatile unsigned int *)(Base + 0xA1C) =
      (*(volatile unsigned int *)(Base + 0xA1C) & 0xFFFFFFE0) | 1;
  *(volatile unsigned int *)(Base + 0x120) |= 1;

  while ((*(volatile unsigned int *)(Base + 0x128) & 1) != 0)
  {
  }

  while ((*(volatile unsigned int *)(Base + 0x81C) & 0x3F) != 1)
  {
  }
}


int pru_run(int Core, unsigned int *Regions)
{
  volatile unsigned int *Ctrl;

  if (Core == 0)
  {
    Ctrl = (volatile unsigned int *)(Regions[0] + 0x7000);
  }
  else if (Core == 1)
  {
    Ctrl = (volatile unsigned int *)(Regions[0] + 0x7800);
  }
  else
  {
    return 1;
  }

  *Ctrl |= 8;
  *Ctrl |= 2;

  return 0;
}


void pru_disable(unsigned int *Regions)
{
  volatile unsigned int *Ctrl;
  int                   i;

  Ctrl = (volatile unsigned int *)(Regions[0] + 0x7000);
  *Ctrl &= 0xFFFFFFF7;

  for (i = 0x10000; i != 0; i--)
  {
    *Ctrl &= 0xFFFFFFFD;
  }

  for (i = 0x10000; i != 0; i--)
  {
    *Ctrl = 0;
  }

  Ctrl = (volatile unsigned int *)(Regions[0] + 0x7800);
  *Ctrl &= 0xFFFFFFF7;

  for (i = 0x10000; i != 0; i--)
  {
    *Ctrl &= 0xFFFFFFFD;
  }

  for (i = 0x10000; i != 0; i--)
  {
    *Ctrl = 0;
  }
}


int pru_enable(int Core, unsigned int *Regions)
{
  unsigned int  Base = Regions[2];

  while ((*(volatile unsigned int *)(Base + 0x128) & 1) != 0)
  {
  }

  if ((*(volatile unsigned int *)(Base + 0x834) & 0x3F) != 3)
  {
    *(volatile unsigned int *)(Base + 0xA34) =
        (*(volatile unsigned int *)(Base + 0xA34) & 0xFFFFFFE0) | 3;
    *(volatile unsigned int *)(Base + 0x120) |= 1;

    while ((*(volatile unsigned int *)(Base + 0x128) & 1) != 0)
    {
    }

    while ((*(volatile unsigned int *)(Base + 0x834) & 0x3F) != 3)
    {
    }
  }

  if (Core == 0)
  {
    *(volatile unsigned int *)(Regions[0] + 0x7000) = 0;
  }
  else if (Core == 1)
  {
    *(volatile unsigned int *)(Regions[0] + 0x7800) = 0;
  }

  return 0;
}


int pru_load(int Core, unsigned int Firmware, unsigned int Words,
             unsigned int *Regions)
{
  unsigned int  Dst;
  unsigned int  i;

  if (Core == 0)
  {
    Dst = Regions[0] + 0x8000;
  }
  else if (Core == 1)
  {
    Dst = Regions[0] + 0xC000;
  }
  else
  {
    return 1;
  }

  pru_enable(Core, Regions);

  for (i = 0; i < Words; i++)
  {
    *(volatile unsigned int *)(Dst + i * 4) =
        *(const unsigned int *)(Firmware + i * 4);
  }

  return 0;
}


/*  Program the four PRU event channels.  Every channel gets the same
 *  shape: a map register, a host map register and a system map register,
 *  plus a 16 bit status word.  The 0x01D0xxxx values are the ARM side
 *  addresses the PRU writes its event words to.
 */
void pru_set_ram_data(unsigned int *Regions)
{
  volatile unsigned int *Intc = (volatile unsigned int *)Regions[0];
  unsigned int          Base  = Regions[1];

  Intc[0] = (Intc[0] & 0xFFFFFFFD) | 1;
  Intc[0] = (Intc[0] & 0xFFFFF3FF) | 0x300;
  Intc[0] = (Intc[0] & 0xF7FFFFFF) | 0x04000000;
  Intc[1] = (Intc[1] & 0xFFFFFFF8) | 8;
  Intc[1] = Intc[1] | 0x80000000;
  *(unsigned int *)(Base + 0x18C) = 0x0D;
  Intc[3] = 1;
  Intc[0x2D] = 0x01D0020C;
  *(unsigned short *)(Intc + 0x2E) = 0x90;
  Intc[4] = (Intc[4] & 0xFFFFFFFE) | 2;
  Intc[0x2C] = 0x01D0018C;
  Intc[4] = (Intc[4] & 0xFFFFF1FF) | 0x100;
  Intc[4] = (Intc[4] & 0xF7FFFFFF) | 0x04000000;
  Intc[5] = (Intc[5] & 0xFFFFFFF8) | 8;
  Intc[5] = Intc[5] | 0x80000000;
  *(unsigned int *)(Base + 0x184) = 0x0E;
  Intc[6] = 0x1FC;
  Intc[7] = 0;
  Intc[0x30] = 0x01D00284;
  Intc[0x31] = 0x01D00184;
  Intc[8] = (Intc[8] & 0xFFFFFFFD) | 1;
  Intc[8] = (Intc[8] & 0xFFFFF4FF) | 0x400;
  Intc[8] = (Intc[8] & 0xF7FFFFFF) | 0x04000000;
  Intc[9] = (Intc[9] & 0xFFFFFFF8) | 8;
  Intc[9] = Intc[9] | 0x80000000;
  *(unsigned int *)(Base + 0x190) = 0x0D;
  Intc[0x0B] = 1;
  Intc[0x41] = 0x01D00210;
  *(unsigned short *)(Intc + 0x42) = 0xE0;
  Intc[0x40] = 0x01D00190;
  Intc[0x0C] = (Intc[0x0C] & 0xFFFFFFFE) | 2;
  Intc[0x0C] = (Intc[0x0C] & 0xFFFFF2FF) | 0x200;
  Intc[0x0C] = (Intc[0x0C] & 0xF7FFFFFF) | 0x04000000;
  Intc[0x0D] = (Intc[0x0D] & 0xFFFFFFF8) | 8;
  Intc[0x0D] = Intc[0x0D] | 0x80000000;
  *(unsigned int *)(Base + 0x188) = 0x0E;
  Intc[0x0E] = 0x1FC;
  Intc[0x0F] = 0;
  Intc[0x44] = 0x01D00288;
  Intc[0x45] = 0x01D00188;
  Intc[0x10] = (Intc[0x10] & 0xFFFFFFFD) | 1;
  Intc[0x10] = Intc[0x10] & 0xFFFFF0FF;
  Intc[0x10] = (Intc[0x10] & 0xF7FFFFFF) | 0x04000000;
  Intc[0x11] = (Intc[0x11] & 0xFFFFFFF8) | 8;
  Intc[0x11] = Intc[0x11] & 0x7FFFFFFF;
  Intc[0x13] = 1;
  *(unsigned short *)(Intc + 0x56) = 0x130;
  Intc[0x55] = 0x01D00240;
  Intc[0x54] = 0x01D001C0;
  Intc[0x14] = (Intc[0x14] & 0xFFFFFFFE) | 2;
  Intc[0x14] = Intc[0x14] & 0xFFFFF0FF;
  Intc[0x14] = (Intc[0x14] & 0xF7FFFFFF) | 0x04000000;
  Intc[0x15] = (Intc[0x15] & 0xFFFFFFF8) | 8;
  Intc[0x15] = Intc[0x15] & 0x7FFFFFFF;
  Intc[0x16] = 0x1FC;
  Intc[0x17] = 0;
  Intc[0x58] = 0x01D002C0;
  Intc[0x59] = 0x01D001C0;
  Intc[0x18] = (Intc[0x18] & 0xFFFFFFFD) | 1;
  Intc[0x18] = Intc[0x18] & 0xFFFFF0FF;
  Intc[0x18] = (Intc[0x18] & 0xF7FFFFFF) | 0x04000000;
  Intc[0x19] = (Intc[0x19] & 0xFFFFFFF8) | 8;
  Intc[0x19] = Intc[0x19] & 0x7FFFFFFF;
  Intc[0x1B] = 1;
  Intc[0x68] = 0x01D001C0;
  Intc[0x69] = 0x01D00240;
  *(unsigned short *)(Intc + 0x6A) = 0x180;
  Intc[0x1C] = (Intc[0x1C] & 0xFFFFFFFE) | 2;
  Intc[0x1C] = Intc[0x1C] & 0xFFFFF0FF;
  Intc[0x1C] = (Intc[0x1C] & 0xF7FFFFFF) | 0x04000000;
  Intc[0x1D] = (Intc[0x1D] & 0xFFFFFFF8) | 8;
  Intc[0x1D] = Intc[0x1D] & 0x7FFFFFFF;
  Intc[0x1E] = 0x1FC;
  Intc[0x1F] = 0;
  Intc[0x6D] = 0x01D001C0;
  Intc[0x6C] = 0x01D002C0;
}


/*  Route the PRU system events to the ARM interrupt controller.  Each
 *  write returns -1 when the PRU handshake failed, in which case the
 *  whole initialisation is aborted.
 */
short arm_to_pru_intr_init(void)
{
  unsigned int  Value;
  unsigned int  i;

  for (i = 0; i < 10; i++)
  {
    Value = i;
    if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4038,
                                 &Value, 1) == -1)
    {
      return -1;
    }
  }

  Value = 1;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4010,
                               &Value, 1) == -1)
  {
    return -1;
  }

  for (i = 0; i < 10; i++)
  {
    Value = i;
    if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4034,
                                 &Value, 1) == -1)
    {
      return -1;
    }
  }

  Value = 0x03020100;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4800,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x07060504;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4804,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x00000908;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4808,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x441C,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x02020100;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4420,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x04040303;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4424,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x06060505;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4428,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x08080707;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x442C,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x00010909;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4430,
                               &Value, 1) == -1)
  {
    return -1;
  }

  for (i = 0x20; i < 0x32; i++)
  {
    Value = i;
    if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4024,
                                 &Value, 1) == -1)
    {
      return -1;
    }
  }

  Value = 0x1F;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4028,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x20;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4028,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 0x21;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4028,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = i;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4028,
                               &Value, 1) == -1)
  {
    return -1;
  }

  Value = 1;
  if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4010,
                               &Value, 1) == -1)
  {
    return -1;
  }

  for (i = 0; i < 10; i++)
  {
    Value = i;
    if (pru_ram_write_data_4byte(pru_arm_iomap.Region[0] | 0x4034,
                                 &Value, 1) == -1)
    {
      return -1;
    }
  }

  return 0;
}


/*  Open one port: the table below maps the port number to its mode
 *  words and marks it busy.  Ports 1 and 2 are the real UARTs, 3..8 are
 *  the PRU soft UARTs.
 */
/*  Mark one PRU port as open and give it its mode words.  Ports 1 and 2
 *  are the two real UARTs, 3..8 the PRU soft UARTs.  Each port may only
 *  be opened once; the table is cleared by pru_softuart_init.
 */
/*  Mark one PRU port as open and give it its mode words.  Ports 1 and 2
 *  are the two real UARTs, 3..8 the PRU soft UARTs.  Each port may only
 *  be opened once; the table is cleared by pru_softuart_init.
 *
 *  The original is a plain switch with one case per port, all eight
 *  cases spelled out; the fields are written in the same order as in
 *  the binary (Type, TxMode, Open, RxMode).
 */
short pru_softuart_open(SUART_PORT *Port)
{
  switch (Port->Port)
  {
    case 1:
      if (gUartStatusTable[0] == 1)
      {
        return 0x11;
      }
      Port->Type   = 1;
      Port->Open   = 1;
      Port->TxMode = 3;
      Port->RxMode = 3;
      gUartStatusTable[0] = 1;
      break;

    case 2:
      if (gUartStatusTable[1] == 1)
      {
        return 0x11;
      }
      Port->Type   = 2;
      Port->TxMode = 3;
      Port->Open   = 1;
      Port->RxMode = 4;
      gUartStatusTable[1] = 1;
      break;

    case 3:
      if (gUartStatusTable[2] == 1)
      {
        return 0x11;
      }
      Port->Type   = 0x10;
      Port->TxMode = 0x0C;
      Port->Open   = 1;
      Port->RxMode = 0x10;
      gUartStatusTable[2] = 1;
      break;

    case 4:
      if (gUartStatusTable[3] == 1)
      {
        return 0x11;
      }
      Port->Type   = 0x10;
      Port->TxMode = 0x0C;
      Port->Open   = 1;
      Port->RxMode = 0x10;
      gUartStatusTable[3] = 1;
      break;

    case 5:
      if (gUartStatusTable[4] == 1)
      {
        return 0x11;
      }
      Port->Type   = 0x10;
      Port->TxMode = 0x0C;
      Port->Open   = 1;
      Port->RxMode = 0x10;
      gUartStatusTable[4] = 1;
      break;

    case 6:
      if (gUartStatusTable[5] == 1)
      {
        return 0x11;
      }
      Port->Type   = 0x10;
      Port->TxMode = 0x0C;
      Port->Open   = 1;
      Port->RxMode = 0x10;
      gUartStatusTable[5] = 1;
      break;

    case 7:
      if (gUartStatusTable[6] == 1)
      {
        return 0x11;
      }
      Port->Type   = 0x10;
      Port->TxMode = 0x0C;
      Port->Open   = 1;
      Port->RxMode = 0x10;
      gUartStatusTable[6] = 1;
      break;

    case 8:
      if (gUartStatusTable[7] == 1)
      {
        return 0x11;
      }
      Port->Type   = 0x10;
      Port->TxMode = 0x0C;
      Port->Open   = 1;
      Port->RxMode = 0x10;
      gUartStatusTable[7] = 1;
      break;

    default:
      return 0x13;
  }

  return 0;
}


/*  Read back the configuration of one port.  */
short pru_softuart_getconfig(unsigned short *Port, unsigned char *Config)
{
  unsigned short  Value;
  unsigned int    Base;
  unsigned int    Index;
  unsigned int    Off;

  if (Port == NULL)
  {
    return 4;
  }

  Base  = PortBase(*Port);
  Index = PortIndex(*Port);

  Off = Base + Index * 0x20;
  pru_ram_read_data(Off, &Value, 2, PRU_RAM);
  Config[0] = (unsigned char)((Value >> 8) & 0x0F);

  pru_ram_read_data(Off + 2, &Value, 2, PRU_RAM);
  *(unsigned short *)(Config + 2) = Value & 0x3FF;

  pru_ram_read_data(Off + 4, &Value, 2, PRU_RAM);
  Config[6] = (unsigned char)Value;

  Off = Base + (Index + 1) * 0x20;
  pru_ram_read_data(Off, &Value, 2, PRU_RAM);
  Config[1] = (unsigned char)((Value >> 8) & 0x0F);

  pru_ram_read_data(Off + 2, &Value, 2, PRU_RAM);
  *(unsigned short *)(Config + 4) = Value & 0x3FF;
  Config[8] = (unsigned char)((Value & 0xC00) >> 10);

  pru_ram_read_data(Off + 4, &Value, 2, PRU_RAM);
  Config[7] = (unsigned char)Value;

  return 0;
}


/*  Write a configuration block into one port.  */
short pru_softuart_setconfig(unsigned short *Port, unsigned char *Config)
{
  unsigned short  Value;
  unsigned int    Base;
  unsigned int    Index;
  unsigned int    Off;

  if (Port == NULL)
  {
    return 4;
  }

  if ((*(unsigned short *)(Config + 2) >= 0x181) ||
      (*(unsigned short *)(Config + 4) >= 0x181))
  {
    return 0x12;
  }

  if ((unsigned char)(Config[6] - 8) >= 7 || (unsigned char)(Config[7] - 8) >= 7)
  {
    return 5;
  }

  Base  = PortBase(*Port);
  Index = PortIndex(*Port);

  if (Config[0] != 0x10)
  {
    Off = Base + Index * 0x20;

    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value = (unsigned short)((unsigned short)Config[0] << 8);
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);

    pru_ram_read_data(Off + 2, &Value, 2, PRU_RAM);
    Value |= *(unsigned short *)(Config + 2);
    pru_ram_write_data(Off + 2, &Value, 2, PRU_RAM);

    pru_ram_read_data(Off + 4, &Value, 2, PRU_RAM);
    Value |= Config[6];
    pru_ram_write_data(Off + 4, &Value, 2, PRU_RAM);
  }

  if (Config[1] != 0x10)
  {
    Off = Base + (Index + 1) * 0x20;

    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value = (unsigned short)((unsigned short)Config[1] << 8);
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);

    pru_ram_read_data(Off + 2, &Value, 2, PRU_RAM);
    Value |= *(unsigned short *)(Config + 4);
    Value |= (unsigned short)((unsigned short)Config[8] << 10);
    pru_ram_write_data(Off + 2, &Value, 2, PRU_RAM);

    pru_ram_read_data(Off + 4, &Value, 2, PRU_RAM);
    Value |= Config[7];
    pru_ram_write_data(Off + 4, &Value, 2, PRU_RAM);
  }

  return 0;
}


/*  Data bits, 8..14 for both directions.  A value of 0 means "leave".  */
short pru_softuart_setdatabits(unsigned short *Port, unsigned short TxBits,
                             unsigned short RxBits)
{
  unsigned int    Base;
  unsigned int    Index;
  unsigned int    Off;
  unsigned int    Value;

  if (Port == NULL)
  {
    return 4;
  }

  if (!((TxBits - 8) * 0x10000u < 0x60001u &&
        (unsigned short)(RxBits - 8) < 7))
  {
    return 5;
  }

  Base  = PortBase(*Port);
  Index = PortIndex(*Port);

  if (TxBits != 0)
  {
    Off = Base + 4 + Index * 0x20;
    pru_ram_read_data(Off, &Value, 1, PRU_RAM);
    Value = TxBits | (Value & 0xFFFFFFF0u);
    pru_ram_write_data(Off, &Value, 1, PRU_RAM);
  }

  if (RxBits != 0)
  {
    Off = Base + 4 + (Index + 1) * 0x20;
    pru_ram_read_data(Off, &Value, 1, PRU_RAM);
    Value = (unsigned int)RxBits | (Value & 0xFFFFFFF0u);
    pru_ram_write_data(Off, &Value, 1, PRU_RAM);
  }

  return 0;
}


/*  Baud rate divisor, 1..0x180 for both directions.  */
short pru_softuart_setbaud(unsigned short *Port, unsigned short TxBaud, unsigned short RxBaud)
{
  unsigned short  Value;
  unsigned int    Base;
  unsigned int    Index;
  unsigned int    Off;

  if (Port == NULL)
  {
    return 4;
  }

  if (!((TxBaud - 1) * 0x10000u < 0x1800001u &&
        (RxBaud - 1) * 0x10000u < 0x1800001u))
  {
    return 0x12;
  }

  Base  = PortBase(*Port);
  Index = PortIndex(*Port);

  if (TxBaud != 0)
  {
    Off = Base + 2 + Index * 0x20;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value = (unsigned short)(TxBaud | (Value & 0xFC00));
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  if (RxBaud != 0)
  {
    Off = Base + 2 + (Index + 1) * 0x20;
    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value = (unsigned short)(TxBaud | (Value & 0xFC00));
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  Data transfer                                                      */
/* ------------------------------------------------------------------ */

/*  Drain the RX FIFO of one port into Buffer.
 *
 *  The PRU keeps a read pointer and a write pointer into a shared ring
 *  buffer; the payload lives in PRU data RAM at the address the PRU
 *  stored in the port descriptor.
 */
short pru_softuart_read_data(unsigned short *Port, int Buffer,
                           unsigned int MaxLen, unsigned int *Got)
{
  unsigned int    Base;
  unsigned int    Index;
  unsigned int    Off;
  unsigned int    Ptr;
  unsigned int    Cfg;
  unsigned int    Available;
  unsigned int    Bytes;
  unsigned short  Status;
  unsigned int    Words;
  unsigned char  *Src;
  unsigned char  *Dst = (unsigned char *)Buffer;
  unsigned int    i;

  if (Port == NULL)
  {
    return 4;
  }

  Base  = PortBase(*Port);
  Index = PortIndex(*Port);
  Off   = Base + (Index + 1) * 0x20;

  pru_ram_read_data(Off + 8, &Ptr, 4, PRU_RAM);
  pru_ram_read_data(Off + 4, &Cfg, 2, PRU_RAM);

  Words     = (Cfg & 0x0F) - 2;
  Bytes     = ((Cfg & 0x0F00) >> 8) + 1;
  if (Words > 8)
  {
    Bytes *= 2;                              /* 16 bit FIFO entries */
  }

  pru_ram_read_data(Off + 6, &Status, 1, PRU_RAM);

  Src = (unsigned char *)Ptr;
  Available = 0;

  if ((Status & 0x40) == 0)
  {
    if ((Status & 2) != 0)
    {
      Src = (unsigned char *)Ptr;
    }
    else
    {
      Src = (unsigned char *)(unsigned int)Status;
    }
    Available = Bytes;
    if ((Status & 2) != 0)
    {
      Src += Bytes;
    }
  }
  else
  {
    /*  FIFO overflowed: report what is left and drop the rest.  */
    pru_ram_read_data(Off + 0x0C, &Available, 1, PRU_RAM);
    if (Words > 8)
    {
      Available <<= 1;
    }
    if (Bytes < Available)
    {
      Available -= Bytes;
      Src += Bytes;
    }
    pru_softuart_clrRxFifo(Port);
  }

  if (MaxLen < Available)
  {
    Available = MaxLen;
  }

  /*  Translate the PRU address into an ARM address.  */
  Src += (pru_arm_iomap.Region[6] - pru_arm_iomap.Region[5]);

  for (i = 0; i < Available; i++)
  {
    Dst[i] = Src[i];
  }

  *Got = Available;

  return 0;
}


/*  Hand a buffer to the PRU for transmission.  */
short pru_softuart_read(unsigned short *Port, unsigned int *Address, short Length)
{
  unsigned short  Value;
  unsigned int    Base;
  unsigned int    Index;
  unsigned int    Off;

  if (Port == NULL)
  {
    return 4;
  }

  Base  = PortBase(*Port);
  Index = PortIndex(*Port);
  Off   = Base + (Index + 1) * 0x20;

  pru_ram_read_data(Off + 4, &Value, 2, PRU_RAM);
  Value = (unsigned short)((Value & 0xF0FF) | (unsigned short)(Length << 8));
  pru_ram_write_data(Off + 4, &Value, 2, PRU_RAM);

  pru_ram_write_data(Off + 8, &Address, 4, PRU_RAM);

  pru_ram_read_data(Off, &Value, 2, PRU_RAM);
  Value = (unsigned short)((Value & 0xFFF8) | 6);
  pru_ram_write_data(Off, &Value, 2, PRU_RAM);

  suart_intr_setmask(*Port, 2, 0x4000);
  suart_arm_to_pru_intr(*Port);

  return 0;
}


short pru_softuart_write(unsigned short *Port, unsigned int *Address, short Length)
{
  unsigned short  Value;
  unsigned int    Base;
  unsigned int    Index;
  unsigned int    Off;

  if (Port == NULL)
  {
    return 4;
  }

  Base  = PortBase(*Port);
  Index = PortIndex(*Port);
  Off   = Base + Index * 0x20;

  pru_ram_read_data(Off + 4, &Value, 2, PRU_RAM);
  Value = (unsigned short)((Value & 0xF0FF) | (unsigned short)(Length << 8));
  pru_ram_write_data(Off + 4, &Value, 2, PRU_RAM);

  pru_ram_write_data(Off + 8, &Address, 4, PRU_RAM);

  pru_ram_read_data(Off, &Value, 2, PRU_RAM);
  Value = (unsigned short)((Value & 0xFFF8) | 5);
  pru_ram_write_data(Off, &Value, 2, PRU_RAM);

  suart_arm_to_pru_intr(*Port);

  return 0;
}


/*  Bring the PRU up: map the regions, load the firmware and run it.  */
short pru_softuart_init(unsigned int A, unsigned int B, unsigned int C,
                      unsigned char *Firmware, unsigned int FirmwareSize,
                      unsigned int *Regions)
{
  unsigned int   Address;
  unsigned int   i;
  unsigned int   Value;

  pru_arm_iomap.Region[3] = Regions[3];
  pru_arm_iomap.Region[1]  = Regions[1];
  pru_arm_iomap.Region[2]  = Regions[2];
  pru_arm_iomap.Region[4] = Regions[4];
  pru_arm_iomap.Region[5] = Regions[5];
  pru_arm_iomap.Region[6] = Regions[6];
  pru_arm_iomap.Region[7] = Regions[7];
  pru_arm_iomap.Region[0]  = Regions[0];

  suart_mcasp_psc_enable(Regions[3]);
  suart_mcasp_config(Regions[1], A, B, C, Regions);

  pru_enable(0, Regions);

  Address = Regions[0];
  for (i = 0; i < 0x200; i++)
  {
    *(volatile unsigned int *)(Address | i) = 0;
  }

  pru_load(0, Firmware, FirmwareSize >> 2, Regions);

  if (arm_to_pru_intr_init() != -1)
  {
    /*  The FIFO depth depends on the silicon revision.  */
    if ((pru_arm_iomap.Region[7] == 0xE4) || (pru_arm_iomap.Region[7] == 0xBA))
    {
      Value = 5;
    }
    else
    {
      Value = 3;
    }

    pru_ram_write_data(0x86, &Value, 1, PRU_RAM);

    Value &= 0xFFFF0000u;
    pru_ram_read_data(0x84, &Value, 1, PRU_RAM);
    Value &= 0xFFFF0000u;
    pru_ram_write_data(0x84, &Value, 1, PRU_RAM);

    Value = 3;
    pru_ram_write_data(0x85, &Value, 1, PRU_RAM);

    pru_set_ram_data(Regions);
    pru_run(0, Regions);

    for (i = 0; i < 8; i++)
    {
      gUartStatusTable[i] = 0;
    }
  }

  return 0;
}


/*  Clear interrupt mask bits of one port.  Mirror image of
 *  suart_intr_setmask.
 */
int suart_intr_clrmask(unsigned short Port, int Direction, unsigned int Flags)
{
  unsigned int   Bit;
  unsigned int   Reg;
  unsigned int   Base = 0;
  unsigned short Mask;
  unsigned short Value;

  if ((Port - 1) * 0x10000u < 0x30001u)      /* 1..4 */
  {
    Reg = 0x80;
    Bit = (unsigned int)(Port - 1);
  }
  else
  {
    if (Port < 5 || Port > 8)
    {
      return 0x13;
    }
    Reg  = 0x2080;
    Base = 0x2000;
    Bit  = (unsigned int)(Port - 5);
  }

  if (Direction == 2)
  {
    Bit++;
  }

  Mask = (unsigned short)(1u << Bit);

  if (Flags & 0x002)
  {
    pru_ram_read_data(Reg, &Value, 2, PRU_RAM);
    Value &= (unsigned short)~Mask;
    pru_ram_write_data(Reg, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x200)
  {
    Value = 0;
    pru_ram_read_data(Reg, &Value, 2, PRU_RAM);
    Value &= 0xFDFF;
    pru_ram_write_data(Reg, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x1000)
  {
    unsigned int  Off = Base + 2 + Bit * 0x10;

    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value &= 0xEFFF;
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x2000)
  {
    unsigned int  Off = Base + 2 + Bit * 0x10;

    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value &= 0xDFFF;
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x4000)
  {
    unsigned int  Off = Base + 2 + Bit * 0x10;

    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value &= 0xBFFF;
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  if (Flags & 0x8000)
  {
    unsigned int  Off = Base + 2 + Bit * 0x10;

    Value = 0;
    pru_ram_read_data(Off, &Value, 2, PRU_RAM);
    Value &= 0x7FFF;
    pru_ram_write_data(Off, &Value, 2, PRU_RAM);
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  McASP setup                                                        */
/* ------------------------------------------------------------------ */

/*  The baud rate tables are 13 entries of four 32 bit words each:
 *      +0  baud rate
 *      +4  unused
 *      +8  clock divider mask
 *      +12 clock divider value
 *  lt_tx_baud_rate and lt_rx_8x/16x_baud_rate are the three of them.
 */

void suart_mcasp_tx_baud_set(unsigned int Baud, int Context)
{
  unsigned int  Base = *(unsigned int *)(Context + 4);
  int           i;

  for (i = 0; i < 13; i++)
  {
    if (Baud == lt_tx_baud_rate[i * 4])
    {
      *(volatile unsigned int *)(Base + 0xB0) |= lt_tx_div[i * 4];
      *(volatile unsigned int *)(Base + 0xB4) |= lt_tx_div[i * 4 + 1];
      return;
    }
  }
}


short suart_mcasp_rx_baud_set(unsigned int Baud, int Mode, int Context)
{
  unsigned int  Base = *(unsigned int *)(Context + 4);
  int           i;

  if (Mode == 1)
  {
    for (i = 0; i < 13; i++)
    {
      if (Baud == lt_rx_8x_baud_rate[i * 4])
      {
        *(volatile unsigned int *)(Base + 0x70) |= lt_rx_8x_div[i * 4];
        *(volatile unsigned int *)(Base + 0x74) |= (lt_rx_8x_div[i * 4 + 1] - 1);
        return 0;
      }
    }
    return 0x10;
  }

  if (Mode == 2)
  {
    for (i = 0; i < 13; i++)
    {
      if (Baud == lt_rx_16x_baud_rate[i * 4])
      {
        *(volatile unsigned int *)(Base + 0x70) |= lt_rx_16x_div[i * 4];
        *(volatile unsigned int *)(Base + 0x74) |= (lt_rx_16x_div[i * 4 + 1] - 1);
        return 0;
      }
    }
    return 0x10;
  }

  if (Mode != 0)
  {
    return 0x0F;
  }

  for (i = 0; i < 13; i++)
  {
    if (Baud == lt_tx_baud_rate[i * 4])
    {
      *(volatile unsigned int *)(Base + 0x70) |= lt_tx_div[i * 4];
      *(volatile unsigned int *)(Base + 0x74) |= lt_tx_div[i * 4 + 1];
      return 0;
    }
  }

  return 0x10;
}


/*  Full McASP programming: receive on the first serializer, transmit on
 *  the second, one word per frame, 0x0C in every pin direction register.
 */
void suart_mcasp_config(unsigned int Base, unsigned int TxBaud,
                        unsigned int RxBaud, unsigned int Mode, int Context)
{
  *(volatile unsigned int *)(Base + 0x44) = 0;
  *(volatile unsigned int *)(Base + 0x60) = 0;
  *(volatile unsigned int *)(Base + 0xA0) = 0;

  if (Mode < 2)
  {
    *(volatile unsigned int *)(Base + 0x64) = 0x00FF;
    *(volatile unsigned int *)(Base + 0x68) = 0xA038;
  }
  if (Mode == 2)
  {
    *(volatile unsigned int *)(Base + 0x64) = 0xFFFF;
    *(volatile unsigned int *)(Base + 0x68) = 0xA078;
  }

  *(volatile unsigned int *)(Base + 0x6C) = 2;
  *(volatile unsigned int *)(Base + 0x70) = 0xA0;
  *(volatile unsigned int *)(Base + 0x74) = 0x8000;

  suart_mcasp_rx_baud_set(RxBaud, (int)Mode, Context);

  *(volatile unsigned int *)(Base + 0x78) = 1;
  *(volatile unsigned int *)(Base + 0x7C) = 2;
  *(volatile unsigned int *)(Base + 0x88) = 0xFF0008;
  *(volatile unsigned int *)(Base + 0xA4) = 0xFFFF;
  *(volatile unsigned int *)(Base + 0xA8) = 0x2078;
  *(volatile unsigned int *)(Base + 0xAC) = 2;
  *(volatile unsigned int *)(Base + 0xB0) = 0xE0;
  *(volatile unsigned int *)(Base + 0xB4) = 0x8000;

  suart_mcasp_tx_baud_set(TxBaud, Context);

  *(volatile unsigned int *)(Base + 0xB8) = 1;
  *(volatile unsigned int *)(Base + 0xBC) = 2;
  *(volatile unsigned int *)(Base + 0xC8) = 0xFF0008;

  {
    int  i;

    for (i = 0; i < 16; i++)
    {
      *(volatile unsigned int *)(Base + 0x180 + i * 4) = 0x0C;
    }
  }

  *(volatile unsigned int *)(Base + 0x10) = 0x10018;
  *(volatile unsigned int *)(Base + 0x18) = 0xFFFF;
  *(volatile unsigned int *)(Base + 0x14) = 0;
  *(volatile unsigned int *)(Base + 0x14) = 0xFC010018;
  *(volatile unsigned int *)(Base + 0x18) = 0xFFFF;

  *(volatile unsigned int *)(Base + 0x50) = 0;
  *(volatile unsigned int *)(Base + 0x4C) = 0;
  *(volatile unsigned int *)(Base + 0x48) = 0;
  *(volatile unsigned int *)(Base + 0xC0) = 0xFFFF;
  *(volatile unsigned int *)(Base + 0x80) = 0xFFFF;
}


/* ------------------------------------------------------------------ */
/*  LEGO ring buffer helpers                                           */
/* ------------------------------------------------------------------ */

/*  Copy out of the per-port ring buffer that the LEGO layer keeps on
 *  top of the PRU FIFO.  Reading stops early at an '@' terminator.
 */
unsigned int lego_pru_read_bytes(int Port, unsigned char *Buffer, unsigned int MaxLen)
{
  unsigned int   RingBase = soft_uart + Port * 0xC;
  unsigned int   Head = *(unsigned int *)(RingBase + 0x1A4);
  unsigned int   Tail = *(unsigned int *)(RingBase + 0x1A8);
  unsigned int   Available = (Head - Tail) & 0x3FF;
  unsigned int   Count = 0;
  unsigned char *Src;
  unsigned char *Dst = (unsigned char *)Buffer;

  while ((soft_uart[Port + 0x11E4] != 0) && (Available != 0))
  {
    RingBase = soft_uart + Port * 0xC;

    if (*(unsigned char *)(*(unsigned int *)(RingBase + 0x1A0) +
                           *(unsigned int *)(RingBase + 0x1A8)) == '@')
    {
      soft_uart[Port + 0x11E4] = 0;
      break;
    }

    *(unsigned int *)(RingBase + 0x1A8) =
        (*(unsigned int *)(RingBase + 0x1A8) + 1) & 0x3FF;
    Available--;
  }

  if (Available < MaxLen)
  {
    MaxLen = Available;
  }

  for (Count = 0; Count < MaxLen; Count++)
  {
    unsigned int  Ring = soft_uart + Port * 0xC;

    Src = (unsigned char *)(*(unsigned int *)(Ring + 0x1A0) +
                            *(unsigned int *)(Ring + 0x1A8));
    Dst[Count] = *Src;
    *(unsigned int *)(Ring + 0x1A8) =
        (*(unsigned int *)(Ring + 0x1A8) + 1) & 0x3FF;
  }

  return MaxLen;
}


/*  Move up to 16 bytes from the TX ring into the PRU FIFO.  */
void omapl_pru_tx_chars(int Context, int Port)
{
  unsigned int   Ring;
  unsigned int   Count;
  int            Lock;
  unsigned int   Value;
  unsigned int   Length;

  if ((*(unsigned short *)(Context + Port * 10 + 0x166) & 1) == 0)
  {
    return;
  }

  Lock = Context + Port * 0xC + 0x140;
  if (down_trylock(Lock) != 0)
  {
    return;
  }

  Ring = Context + Port * 0xC;

  if (*(unsigned int *)(Ring + 0x1BC) == *(unsigned int *)(Ring + 0x1C0))
  {
    pru_suart_stop_tx(Port * 0x90 + Context);
    up(Lock);
    return;
  }

  for (Value = 0; Value <= *(unsigned int *)(Context + 0x11E0); Value++)
  {
    unsigned int  R = Context + Port * 0xC;
    unsigned char *Dst = (unsigned char *)(*(unsigned int *)(Context + Port * 0x10 + 0x178) + Value);
    unsigned char *Src = (unsigned char *)(*(unsigned int *)(R + 0x1B8) +
                                           *(unsigned int *)(R + 0x1C0));

    *Dst = *Src;

    *(unsigned int *)(R + 0x1C0) = (*(unsigned int *)(R + 0x1C0) + 1) & 0x3FF;
    *(unsigned int *)(Context + Port * 0x90 + 0x44) += 1;

    if (*(unsigned int *)(R + 0x1BC) == *(unsigned int *)(R + 0x1C0))
    {
      break;
    }
  }

  if (Value == 0x10)
  {
    Value = 0x0F;
  }

  Length = Value & 0xFFFF;

  if (pru_softuart_write((unsigned short *)(Context + Port * 10 + 0x164),
                         Context + (Port + 0x18) * 0x10,
                         (short)Length) != 0)
  {
    printk("<3>suart_err: failed to tx data\n");
  }
}


/*  Program one port for the first time.  */
int pru_suart_request_port(struct uart_port *Uart)
{
  int            Context;
  int            Dev;
  unsigned short Port;
  unsigned char  Config[9];
  unsigned short Id;
  int            Result;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Dev     = (int)Uart->dev;

  if (Context == 0)
  {
    printk("<3>suart_err: soft_uart ptr failed\n");
    return -19;
  }

  Id = (unsigned short)(Uart->line * 10 + Context + 0x164);

  Result = pru_softuart_open((SUART_PORT *)&Id);
  if (Result != 0)
  {
    printk("<3>%s %s: failed to open suart: %d\n",
           dev_driver_string(Dev), *(char **)(Dev + 8), Result);
    return -19;
  }

  if (suart_timeout < 4)
  {
    printk("<3>suart_err: fifo timeout less than %d ms not supported\n", 4);
    suart_timeout = 4;
  }
  else if (suart_timeout > 500)
  {
    printk("<3>suart_err: fifo timeout more than %d ms not supported\n", 500);
    suart_timeout = 500;
  }

  pru_set_fifo_timeout((unsigned int)(suart_timeout * 0x1C200 / 1000));

  Id = *(unsigned short *)(Uart->line * 10 + Context + 0x164);

  if (Id == 1)
  {
    Config[0] = 3;
    Config[1] = 1;
  }
  else if (Id == 2)
  {
    Config[0] = 4;
    Config[1] = 2;
  }
  else if (Id >= 3 && Id <= 8)
  {
    Config[0] = 0x10;
    Config[1] = 0x10;
  }
  else
  {
    return 0xFFFFFDF4;
  }

  *(unsigned short *)(Config + 2) = 1;      /* tx baud divisor */
  *(unsigned short *)(Config + 4) = 1;      /* rx baud divisor */
  Config[6] = 10;                           /* tx data bits    */
  Config[7] = 10;                           /* rx data bits    */
  Config[8] = 1;                            /* rx stop bits    */

  if (pru_softuart_setconfig((unsigned short *)(Uart->line * 10 + Context + 0x164),
                             Config) != 0)
  {
    printk("<3>%s %s: pru_softuart_setconfig: failed to set config: %X\n",
           dev_driver_string(Dev), *(char **)(Dev + 8), 0);
  }

  return 0;
}


/*  Bring one PRU port up.  IrqShare is the flag the core passes for a
 *  shared interrupt line; when it is zero the handler is already
 *  installed and only the masks have to be programmed.
 */
int pru_suart_startup(struct uart_port *Uart, int IrqShare)
{
  int            Context;
  unsigned short *Id;
  unsigned int   Result;
  unsigned short Flags;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  suart_intr_clrmask(*Id, 1, 2);
  suart_intr_clrmask(*Id, 2, 0x7002);

  if (IrqShare != 0)
  {
    Result = request_threaded_irq(Uart->irq, omapl_pru_suart_interrupt, 0,
                                  Uart->irqflags, "suart_irq", Uart);

    if (Result != 0)
    {
      free_irq(Uart->irq, Uart);
      return (int)Result;
    }
  }

  suart_intr_setmask(*Id, 2, 0x200);
  suart_intr_setmask(*Id, 2, 0x4002);
  suart_intr_setmask(*Id, 1, 2);
  suart_intr_setmask(*Id, 2, 0x8000);

  Flags = *(unsigned short *)(Context + Uart->line * 10 + 0x166);

  if ((Flags & 1) != 0)
  {
    suart_pru_to_host_intr_enable(*Id, 1, 1);
  }

  Result = 0;

  if ((Flags & 2) != 0)
  {
    suart_pru_to_host_intr_enable(*Id, 2, 1);
    pru_softuart_read((unsigned short *)(Context + Uart->line * 10 + 0x164),
                      Context + Uart->line * 0x10 + 0x184, 0x0F);
  }

  return (int)Result;
}


void pru_suart_shutdown(struct uart_port *Uart, int IrqShare)
{
  int            Context;
  unsigned short *Id;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  suart_intr_clrmask(*Id, 1, 2);
  suart_intr_clrmask(*Id, 2, 0xF002);

  if (IrqShare != 0)
  {
    free_irq(Uart->irq, Uart);
  }
}


/*  Data bits, stop bits, baud and the interrupt masks.  The baud rate is
 *  passed in already decoded.
 */
void pru_suart_set_termios(struct uart_port *Uart, struct ktermios *Termios,
                           struct ktermios *Old, unsigned int Baud)
{
  int            Context;
  unsigned short *Id;
  unsigned int   CFlag;
  unsigned int   Bits;
  unsigned int   OldBits;
  unsigned int   DataBits;
  unsigned int   Divisor;
  unsigned int   Mask;

  preempt_disable();

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  OldBits = 0x30;

  if (Old != NULL)
  {
    OldBits = Old->c_cflag & 0x30;
  }

  CFlag = Termios->c_cflag;
  Bits  = CFlag & 0x30;

  Termios->c_cflag = (CFlag & 0x3FFFF8BF) | 0x800;

  if (Bits == 0x10)
  {
    DataBits = 8;
  }
  else if (Bits == 0x20)
  {
    DataBits = 9;
  }
  else
  {
    if (Bits == 0)
    {
      Termios->c_cflag = OldBits | (CFlag & 0x3FFFF88F) | 0x800;
    }
    DataBits = 10;
  }

  if (pru_softuart_setdatabits(Id, DataBits, (unsigned short)DataBits) != 0)
  {
    printk("<3>suart_err: failed to set data bits to: %d\n", DataBits);
  }

  Divisor = 0x1C200 / Baud;

  if (pru_softuart_setbaud(Id, (int)Divisor, (int)Divisor) != 0)
  {
    printk("<3>suart_err: failed to set baud to: %d\n", Baud);
  }

  Uart->read_status_mask = 0x0C;

  if ((Termios->c_iflag & 0x10) != 0)
  {
    Uart->read_status_mask = 0x1C;
    suart_intr_setmask(*Id, 2, 0x1000);
  }

  if ((Termios->c_iflag & 0x0A) != 0)
  {
    Uart->read_status_mask |= 0x20;
    suart_intr_setmask(*Id, 2, 0x2000);
  }

  Uart->ignore_status_mask = 0;

  if ((Termios->c_iflag & 4) != 0)
  {
    Uart->ignore_status_mask = 0x10;
  }

  if ((Termios->c_iflag & 1) != 0)
  {
    Mask = Uart->ignore_status_mask;
    Uart->ignore_status_mask = Mask | 0x20;

    if ((Termios->c_iflag & 4) != 0)
    {
      Uart->ignore_status_mask = Mask | 0x28;
    }
  }

  if ((Termios->c_cflag & 0x80) == 0)
  {
    Uart->ignore_status_mask |= 1;
    pru_suart_stop_rx(Uart);
  }

  uart_update_timeout(Uart, Termios->c_cflag, Baud);

  preempt_enable();
}


void pru_suart_stop_tx(struct uart_port *Uart)
{
  int            Context;
  unsigned short *Id;
  unsigned int   Count;
  unsigned int   Busy;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  Count = 0;
  Busy  = 1;

  while (Busy != 0)
  {
    if (Count > 9999)
    {
      Busy = 0;
    }

    Count++;

    if (Busy == 0)
    {
      break;
    }

    Busy = (unsigned int)pru_softuart_getTxStatus(Id) & 1;
  }

  suart_intr_clrmask(*Id, 1, 2);
  pru_softuart_clrTxStatus(Id);
}


void pru_suart_start_tx(struct uart_port *Uart)
{
  int            Context;
  unsigned short *Id;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  suart_intr_setmask(*Id, 1, 2);
  omapl_pru_tx_chars(Context, (int)Uart->line);
}


void pru_suart_stop_rx(struct uart_port *Uart)
{
  int            Context;
  unsigned short *Id;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  pru_softuart_stopReceive(Id);
  suart_intr_clrmask(*Id, 2, 0x7002);
  pru_softuart_clrRxFifo(Id);
  pru_softuart_clrRxStatus(Id);
}


unsigned int pru_suart_tx_empty(struct uart_port *Uart)
{
  int            Context;
  unsigned short *Id;
  unsigned int   Status;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  Status = (unsigned int)pru_softuart_getTxStatus(Id);

  return (Status & 0xFFFF ^ 1) & 1;
}


void pru_suart_break_ctl(struct uart_port *Uart, int Break)
{
  int            Context;
  unsigned short *Id;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  preempt_disable();

  if (Break == -1)
  {
    suart_intr_clrmask(*Id, 2, 0x2000);
  }
  else
  {
    suart_intr_setmask(*Id, 2, 0x2000);
  }

  preempt_enable();
}


void pru_suart_release_port(struct uart_port *Uart)
{
  int            Context;
  unsigned short *Id;
  int            Result;

  Context = (int)Uart - (int)Uart->line * 0x90;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  Result = pru_softuart_close((SUART_PORT *)Id);

  if (Result != 0)
  {
    printk("<3>%s %s: failed to close suart\n",
           dev_driver_string(Uart->dev), (char *)Uart->dev);
  }
}


/*  Bring up the two PRU driven ports at module load.  */
void lego_pru_uart_init(int Port)
{
  *(unsigned int *)(soft_uart + (Port + 0x474) * 4) = 1;
  pru_suart_config_port((struct uart_port *)(soft_uart + Port * 0x90), 1);
  pru_suart_startup((struct uart_port *)(soft_uart + Port * 0x90), 1);
}


int lego_pru_uart_activate(int Port)
{
  int   Result;
  char *Base = soft_uart;

  if (*(unsigned int *)(soft_uart + (Port + 0x474) * 4) == 0)
  {
    Result = pru_suart_startup((struct uart_port *)(Port * 0x90 + soft_uart), 0);

    *(unsigned int *)(soft_uart + (Port + 0x474) * 4) = 1;
    *(unsigned char *)(soft_uart + Port + 0x11E4) = 1;
    *(unsigned int *)(soft_uart + (Port + 0x66) * 4) = 0;
    *(unsigned char *)(soft_uart + Port + 0x11F0) = 0;
    pru_softuart_clrRxFifo((unsigned short *)(soft_uart + 0x164));

    Base += Port * 0xC;
    *(unsigned int *)(Base + 0x1A8) = 0;
    *(unsigned int *)(Base + 0x1A4) = 0;
  }
  else
  {
    Result = 0;
  }

  return Result;
}


void lego_pru_uart_deactivate(int Port)
{
  int   i;

  if (*(unsigned int *)(soft_uart + (Port + 0x474) * 4) == 0)
  {
    return;
  }

  pru_suart_stop_tx((struct uart_port *)(Port * 0x90 + soft_uart));

  do
  {
    i = (int)pru_suart_tx_empty((struct uart_port *)(soft_uart + Port * 0x90));
  }
  while (i == 0);

  pru_suart_stop_rx((struct uart_port *)(soft_uart + Port * 0x90));
  pru_suart_shutdown((struct uart_port *)(soft_uart + Port * 0x90), 0);

  *(unsigned int *)(soft_uart + (Port + 0x474) * 4) = 0;
}


void lego_pru_uart_exit(int Port)
{
  int   i;

  pru_suart_stop_tx((struct uart_port *)(Port * 0x90 + soft_uart));

  do
  {
    i = (int)pru_suart_tx_empty((struct uart_port *)(soft_uart + Port * 0x90));
  }
  while (i == 0);

  pru_suart_stop_rx((struct uart_port *)(soft_uart + Port * 0x90));

  do
  {
    i = (int)pru_suart_tx_empty((struct uart_port *)(soft_uart + Port * 0x90));
  }
  while (i == 0);

  pru_suart_shutdown((struct uart_port *)(soft_uart + Port * 0x90), 1);
}


void lego_pru_set_baudrate(int Port, int Baud)
{
  unsigned int  Termios[4];

  if (Baud != *(int *)(soft_uart + (Port + 0x47A) * 4))
  {
    *(int *)(soft_uart + (Port + 0x47A) * 4) = Baud;

    Termios[0] = 0;
    Termios[1] = 0;
    Termios[2] = 0xB0;
    Termios[3] = 0;

    pru_suart_set_termios((struct uart_port *)(Port * 0x90 + soft_uart),
                          (struct ktermios *)Termios, 0, (unsigned int)Baud);
  }
}


unsigned int lego_pru_write_bytes(int Port, unsigned char *Src, unsigned int Len)
{
  unsigned int   Available;
  unsigned int   Count;
  unsigned int   Ring;
  const unsigned char *s = (const unsigned char *)Src;

  Ring = Port * 0xC + (unsigned int)soft_uart;

  Available = (~*(unsigned int *)(Ring + 0x1BC) +
               *(unsigned int *)(Ring + 0x1C0)) & 0x3FF;

  if ((int)Len < (int)Available)
  {
    Available = Len;
  }

  for (Count = 0; Count < Available; Count++)
  {
    Ring = Port * 0xC + (unsigned int)soft_uart;
    *(unsigned char *)(*(unsigned int *)(Ring + 0x1B8) +
                       *(unsigned int *)(Ring + 0x1BC)) = s[Count];
    *(unsigned int *)(Ring + 0x1BC) =
        (*(unsigned int *)(Ring + 0x1BC) + 1) & 0x3FF;
  }

  pru_suart_start_tx((struct uart_port *)(Port * 0x90 + soft_uart));
  *(unsigned char *)(soft_uart + Port + 0x11F0) = 1;

  return Available;
}


short suart_asp_serializer_deactivate(unsigned short Serializer, PRU_IOMAP *Map)
{
  if (Serializer < 0x10)
  {
    *(volatile unsigned int *)(Map->Region[1] + 0x180 + Serializer * 4) = 0x0C;
    return 0;
  }

  return 0x14;
}


int omapl_pru_suart_remove(struct platform_device *Pdev)
{
  unsigned int    *Context;
  struct resource *Res[4];
  int              i;
  int              Result;
  char            *Name;

  Context = (unsigned int *)dev_get_drvdata(&Pdev->dev);

  if (Pdev->dev.platform_data == NULL)
  {
    Name = (char *)dev_driver_string(&Pdev->dev);
    printk("<3>%s %s: no platform data provided for pru!\n",
           Name, Pdev->name);
    return -19;
  }

  dev_set_drvdata(&Pdev->dev, 0);
  Result = 0;

  for (i = 0; i < 4; i++)
  {
    Res[i] = platform_get_resource(Pdev, IORESOURCE_MEM, i);

    if (Res[i] == NULL)
    {
      Name = (char *)dev_driver_string(&Pdev->dev);
      Result = -19;
      printk("<3>%s %s: unable to get pru memory resources!\n",
             Name, Pdev->name);
    }
  }

  release_firmware((void *)Context[0x160 / 4]);
  clk_put((void *)Context[0x15C / 4]);
  clk_put((void *)Context[0x158 / 4]);
  pru_mcasp_deinit();
  clk_disable((void *)Context[0x15C / 4]);
  pru_softuart_deinit();
  clk_disable((void *)Context[0x158 / 4]);
  davinci_iounmap((void *)Context[0x124 / 4]);
  davinci_iounmap((void *)Context[0x120 / 4]);
  davinci_iounmap((void *)Context[0x128 / 4]);
  davinci_iounmap((void *)Context[0x12C / 4]);

  for (i = 0; i < 4; i++)
  {
    __release_region(&iomem_resource, Res[i]->start,
                     (Res[i]->end + 1) - Res[i]->start);
  }

  kfree(Context);

  return Result;
}


/*  Interrupt handler shared by the PRU ports.  It drains the ISR status
 *  register, moves received bytes into the per-port ring and kicks the
 *  transmitter.
 */
irqreturn_t omapl_pru_suart_interrupt(int Irq, void *Dev)
{
  struct uart_port *Uart = (struct uart_port *)Dev;
  int               Context;
  unsigned int      PortNo;
  unsigned int      uVar3;
  unsigned char     Data[0x10];
  unsigned int      Got;
  unsigned short    Status[2];
  unsigned short   *Id;

  Context = (int)Uart - (int)Uart->line * 0x90;
  PortNo  = ((unsigned int)Uart->line + 1) & 0xFFFF;
  Id      = (unsigned short *)(Context + Uart->line * 10 + 0x164);

  for (;;)
  {
    if (pru_softuart_get_isrstatus((int)PortNo, Status) != 0)
    {
      printk("<3>suart_err: suart%d: failed to get interrupt, ret: 0x%X txrx_flag 0x%X\n",
             Uart->line, 0, 0);
      return 0;
    }

    if ((Status[0] & 2) != 0)
    {
      unsigned int  RxStatus;

      pru_intr_clr_isrstatus((unsigned int)PortNo);

      if ((*(unsigned int *)(Context + Uart->line * 0x90 + 0x28) & 1) == 0)
      {
        Got = 0;

        if ((*(unsigned short *)(Context + Uart->line * 10 + 0x166) & 2) != 0)
        {
          RxStatus = (unsigned int)pru_softuart_getRxStatus(Id);
          pru_softuart_read_data(Id, (int)Data, 0x10, &Got);

          if ((RxStatus & 4) == 0)
          {
            unsigned int  Ring = Context + Uart->line * 0xC;
            unsigned int  Space;

            Space = (~*(unsigned int *)(Ring + 0x1A4) +
                     *(unsigned int *)(Ring + 0x1A8)) & 0x3FF;

            if (Space < Got)
            {
              Got = Space;
              pru_suart_stop_rx(Uart);
            }

            for (uVar3 = 0; uVar3 < Got; uVar3++)
            {
              Ring = Context + Uart->line * 0xC;
              *(unsigned char *)(*(unsigned int *)(Ring + 0x1A0) +
                                 *(unsigned int *)(Ring + 0x1A4)) = Data[uVar3];
              *(unsigned int *)(Ring + 0x1A4) =
                  (*(unsigned int *)(Ring + 0x1A4) + 1) & 0x3FF;
            }
          }
          else
          {
            if (*(signed char *)(Context + Uart->line + 0x11F0) != 0)
            {
              pru_suart_stop_rx(Uart);
            }

            if ((RxStatus & 0x10) != 0)
            {
              *(unsigned int *)(Context + Uart->line * 0x90 + 0x48) += 1;
            }
            if ((RxStatus & 8) != 0)
            {
              *(unsigned int *)(Context + Uart->line * 0x90 + 0x4C) += 1;
            }
            if ((RxStatus & 0x20) != 0)
            {
              *(unsigned int *)(Context + Uart->line * 0x90 + 0x54) += 1;
              *(unsigned int *)(Context + (Uart->line + 0x66) * 4) = 1;
            }
          }
        }
        else
        {
          pru_softuart_clrRxStatus(Id);
        }
      }
    }

    if ((Status[0] & 1) != 0)
    {
      pru_intr_clr_isrstatus((unsigned int)PortNo);
      pru_softuart_clrTxStatus(Id);
      up((int *)(Context + Uart->line * 0xC + 0x140));
      omapl_pru_tx_chars(Context, (int)Uart->line);
    }

    if ((Status[0] & 3) == 0)
    {
      return 1;
    }
  }
}


/*  Platform probe.  Five memory resources are expected: PRU RAM, the
 *  McASP block, PSC0, PSC1 and the shared DMA window.  Everything is
 *  unwound in reverse order on failure.
 */
int omapl_pru_suart_probe(struct platform_device *Pdev)
{
  struct resource *Res[5];
  unsigned int    *Fw;
  void            *Firmware;
  char            *Ctx;
  unsigned int     Result;
  unsigned int     Offset;
  int              i;
  int              j;
  int              Port;
  unsigned short   Id;

  if (Pdev->dev.platform_data == NULL)
  {
    printk("<3>%s %s: no platform data provided for pru!\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    return -19;
  }

  soft_uart = kmem_cache_alloc((void *)0x26858, 0x80D0);

  if (soft_uart == 0)
  {
    return -12;
  }

  Ctx = soft_uart;

  for (i = 0; i < 5; i++)
  {
    Res[i] = platform_get_resource(Pdev, IORESOURCE_MEM, i);

    if (Res[i] == NULL)
    {
      printk("<3>%s %s: unable to get pru memory resources!\n",
             dev_driver_string(&Pdev->dev), Pdev->name);
      Result = (unsigned int)-19;
      goto FailAll;
    }
  }

  if (__request_region(&iomem_resource, Res[0]->start,
                       (Res[0]->end + 1) - Res[0]->start, Pdev->name, 0) == NULL)
  {
    printk("<3>%s %s: pru memory region already claimed!\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-16;
    goto FailAll;
  }

  if (__request_region(&iomem_resource, Res[1]->start,
                       (Res[1]->end + 1) - Res[1]->start, Pdev->name, 0) == NULL)
  {
    printk("<3>%s %s: mcasp memory region already claimed!\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-16;
    goto Fail0;
  }

  if (__request_region(&iomem_resource, Res[2]->start,
                       (Res[2]->end + 1) - Res[2]->start, Pdev->name, 0) == NULL)
  {
    printk("<3>%s %s: psc0 memory region already claimed!\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-16;
    goto Fail1;
  }

  if (__request_region(&iomem_resource, Res[3]->start,
                       (Res[3]->end + 1) - Res[3]->start, Pdev->name, 0) == NULL)
  {
    printk("<3>%s %s: psc1 memory region already claimed!\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-16;
    goto Fail2;
  }

  *(unsigned int *)(Ctx + 0x120) =
      (unsigned int)davinci_ioremap(Res[0]->start,
                                    (Res[0]->end + 1) - Res[0]->start, 0);

  if (*(unsigned int *)(Ctx + 0x120) == 0)
  {
    printk("<3>%s %s: ioremap failed\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-12;
    goto Fail3;
  }

  *(unsigned int *)(Ctx + 0x124) =
      (unsigned int)davinci_ioremap(Res[1]->start,
                                    (Res[1]->end + 1) - Res[1]->start, 0);

  if (*(unsigned int *)(Ctx + 0x124) == 0)
  {
    printk("<3>%s %s: ioremap failed\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-12;
    goto Fail120;
  }

  *(unsigned int *)(Ctx + 0x128) =
      (unsigned int)davinci_ioremap(Res[2]->start,
                                    (Res[2]->end + 1) - Res[2]->start, 0);

  if (*(unsigned int *)(Ctx + 0x128) == 0)
  {
    printk("<3>%s %s: ioremap failed\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-12;
    goto Fail124;
  }

  *(unsigned int *)(Ctx + 0x12C) =
      (unsigned int)davinci_ioremap(Res[3]->start,
                                    (Res[3]->end + 1) - Res[3]->start, 0);

  if (*(unsigned int *)(Ctx + 0x12C) == 0)
  {
    printk("<3>%s %s: ioremap failed\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-12;
    goto Fail128;
  }

  *(unsigned int *)(Ctx + 0x130) = 0xFEC14000;

  if (*(unsigned int *)(Ctx + 0x130) == 0)
  {
    printk("<3>%s %s: ioremap failed\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-12;
    goto Fail12C;
  }

  *(unsigned int *)(Ctx + 0x158) =
      (unsigned int)clk_get(&Pdev->dev, "pru_ck");

  if (*(unsigned int *)(Ctx + 0x158) > 0xFFFFF000)
  {
    printk("<3>%s %s: no clock available: pru_ck\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = *(unsigned int *)(Ctx + 0x158);
    *(unsigned int *)(Ctx + 0x158) = 0;
    goto Fail12C;
  }

  *(unsigned int *)(Ctx + 0x11D8) = (unsigned int)clk_get_rate();

  *(unsigned int *)(Ctx + 0x15C) =
      (unsigned int)clk_get(NULL, "mcasp_pru");

  if (*(unsigned int *)(Ctx + 0x15C) >= 0xFFFFF001)
  {
    printk("<3>%s %s: no clock available: mcasp\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = *(unsigned int *)(Ctx + 0x15C);
    *(unsigned int *)(Ctx + 0x15C) = 0;
    goto Fail158;
  }

  *(unsigned int *)(Ctx + 0x11DC) = (unsigned int)clk_get_rate();
  clk_enable((void *)*(unsigned int *)(Ctx + 0x15C));
  clk_enable((void *)*(unsigned int *)(Ctx + 0x158));

  Result = (unsigned int)request_firmware(
      (const struct firmware **)(Ctx + 0x160), "PRU_SUART.bin", &Pdev->dev);

  if (Result != 0)
  {
    printk("<3>%s %s: can't load firmware\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    Result = (unsigned int)-19;
    goto Fail15C;
  }

  Fw = *(unsigned int **)(Ctx + 0x160);
  Firmware = __kmalloc(Fw[0], 0xD0);
  memcpy(Firmware, (void *)Fw[1], Fw[0]);

  dma_phys_addr  = Res[4]->start;
  dma_vaddr_buff = (unsigned int)davinci_ioremap(
      Res[4]->start, (Res[4]->end + 1) - Res[4]->start, 0);

  if (dma_vaddr_buff == 0)
  {
    printk("<3>suart_err: Failed to allocate shared ram.\n");
    Result = (unsigned int)-14;
    goto FailFirmware;
  }

  *(unsigned int *)(Ctx + 0x134) = dma_phys_addr;
  *(unsigned int *)(Ctx + 0x138) = dma_vaddr_buff;
  *(unsigned int *)(Ctx + 0x13C) =
      *(unsigned int *)(Ctx + 0x11D8) / 1000000;

  Id = (unsigned short)pru_softuart_init(
      0x1C200, 0x1C200, 1, (unsigned int)Firmware, Fw[0],
      (unsigned int *)(Ctx + 0x120));

  if (Id != 0)
  {
    printk("<3>%s %s: pru init error\n",
           dev_driver_string(&Pdev->dev), Pdev->name);
    kfree(Firmware);
    Result = (unsigned int)-19;
    goto FailReleaseFirmware;
  }

  kfree(Firmware);

  Port   = 0;
  Offset = 0;
  Id     = 1;

  do
  {
    unsigned int  Base = (unsigned int)(Ctx + Port * 0x90);
    int           Index;

    *(unsigned char *)(Base + 0x22)  = 2;
    *(unsigned int *)(Base + 0x64)   = 0x90000000;
    *(unsigned int *)(Base + 0x80)   = Res[1]->start;
    *(unsigned int *)(Base + 0x04)   = (unsigned int)(Ctx + 0x120);
    *(unsigned int *)(Base + 0x70)   = 0x5B;

    *(unsigned int *)(Base + (Port * 9 + 1) * 0x10) =
        (unsigned int)platform_get_irq(Pdev, Port);
    *(unsigned int *)(Base + 0x84) = (unsigned int)&Pdev->dev;
    *(unsigned int *)(Base + (Port * 9 + 1) * 0x10 + 4) = 0x80;
    *(unsigned int *)(Base + 0x18) = *(unsigned int *)(Ctx + 0x11DC);
    *(unsigned int *)(Base + 0x1C) = 0x0F;

    *(unsigned int *)(Ctx + 0x11E0) = 0x0F;

    *(unsigned int *)(Base + 0x78) = 1;
    *(unsigned int *)(Base + 0x7C) = (unsigned int)Port;

    *(unsigned short *)(Ctx + Port * 10 + 0x164) = Id;

    Index = Port * 0x12 + 1;
    *(unsigned int *)(Ctx + Index * 8) = 0;
    *(unsigned int *)(Ctx + (Port + 0x66) * 4) = 0;
    *(unsigned int *)(Ctx + (Port + 0x47A) * 4) = 0;

    *(unsigned int *)(Ctx + Port * 0xC + 0x1A0) =
        (unsigned int)(Ctx + 0x1D0 + Offset);
    *(unsigned int *)(Ctx + Port * 0xC + 0x1B8) =
        (unsigned int)(Ctx + 0x9D0 + Offset);
    *(unsigned int *)(Ctx + Port * 0x10 + 0x178) = dma_vaddr_buff + Offset;
    *(unsigned int *)(Ctx + Port * 0x10 + 0x17C) = dma_vaddr_buff + Offset + 0x200;
    *(unsigned int *)(Ctx + (Port + 0x18) * 0x10) = Offset + dma_phys_addr;
    *(unsigned int *)(Ctx + (Port + 0x18) * 0x10 + 4) = Offset + 0x200 + dma_phys_addr;
    *(unsigned int *)(Ctx + Index * 8 + 4) = 0;

    {
      unsigned int  Ring = (unsigned int)(Ctx + Port * 0xC);

      memset((void *)(Ring + 0x140), 0, 0xC);
      *(unsigned int *)(Ring + 0x148) = Ring + 0x144;
      *(unsigned int *)(Ring + 0x140) = 1;
      *(unsigned int *)(Ring + 0x144) = Ring + 0x144;
    }

    Port++;
    Id++;
    Offset += 0x400;
  }
  while (Port != 2);

  dev_set_drvdata(&Pdev->dev, Ctx);

  return 0;

FailReleaseFirmware:
  release_firmware(*(void **)(Ctx + 0x160));
Fail15C:
  clk_put((void *)*(unsigned int *)(Ctx + 0x15C));
Fail158:
  clk_put((void *)*(unsigned int *)(Ctx + 0x158));
Fail12C:
  davinci_iounmap((void *)*(unsigned int *)(Ctx + 0x12C));
Fail128:
  davinci_iounmap((void *)*(unsigned int *)(Ctx + 0x128));
Fail124:
  davinci_iounmap((void *)*(unsigned int *)(Ctx + 0x124));
Fail120:
  davinci_iounmap((void *)*(unsigned int *)(Ctx + 0x120));
Fail3:
  __release_region(&iomem_resource, Res[3]->start,
                   (Res[3]->end + 1) - Res[3]->start);
Fail2:
  __release_region(&iomem_resource, Res[2]->start,
                   (Res[2]->end + 1) - Res[2]->start);
Fail1:
  __release_region(&iomem_resource, Res[1]->start,
                   (Res[1]->end + 1) - Res[1]->start);
Fail0:
  __release_region(&iomem_resource, Res[0]->start,
                   (Res[0]->end + 1) - Res[0]->start);
FailAll:
  kfree(soft_uart);
  return (int)Result;

FailFirmware:
  kfree(Firmware);
  release_firmware(*(void **)(Ctx + 0x160));
  goto Fail15C;
}


/* ------------------------------------------------------------------ */
/*  uart_ops                                                           */
/* ------------------------------------------------------------------ */

/*  The soft UART has no modem lines, so get_mctrl reports "all clear"
 *  and set_mctrl does nothing.
 */
unsigned int pru_suart_get_mctrl(void)
{
  return 0xFFFFFDF4;
}

void pru_suart_set_mctrl(void)
{
}

void pru_suart_enable_ms(void)
{
  printk("<3>suart_err: modem control timer not supported\n");
}

void pru_suart_config_port(struct uart_port *Port, int Flags)
{
  if ((Flags & 1) == 0)                      /* UART_CONFIG_TYPE */
  {
    return;
  }

  if (pru_suart_request_port(Port) == 0)
  {
    Port->type = 0x5B;                       /* PORT_16550A style id */
  }
}


/*  The LEGO module is registered as a platform driver; these two wrap
 *  the generic registration so that the driver shows up in the module
 *  init/exit path.
 */
void pru_suart_init(void)
{
  platform_driver_register(&serial_omapl_pru_driver);
}

void lego_pru_suart_init(void)
{
  pru_suart_init();
}

void lego_pru_suart_exit(void)
{
  omapl_pru_suart_exit();
}

void pru_mcasp_deinit(void)
{
  suart_mcasp_reset((int)&pru_arm_iomap);
}


/* ------------------------------------------------------------------ */
/*  Protocol engine                                                    */
/* ------------------------------------------------------------------ */

/*  Every tick each port advances one step.  A complete exchange is
 *      IDLE -> FLUSH -> CMD -> ACK_WAIT -> TERMINAL -> IDLE
 *  with a 5 ms timeout per step.  The real implementation is 7268 bytes
 *  of straight-line code because the compiler unrolled the four ports;
 *  here the same steps are expressed once per port.
 */
/*  The 1 ms housekeeping timer.  It walks the four ports and runs the
 *  sensor protocol state machine.  States:
 *
 *      0   idle, nothing configured
 *      1   power on, pins released
 *      2   disable
 *      3   reset and enable
 *      4   (reserved)
 *      5   wait for the type byte of a legacy 0x40 frame
 *      6   wait for a command byte
 *      7   collect a variable length payload
 *      8   collect a fixed length payload
 *      9   collect type data
 *      10  normal operation, framed messages
 *      12  probe: send 0x04
 *      13  probe: wait, then switch to the negotiated speed
 *      16  terminal mode
 *      17  error / give up
 *      18  give up, wait for reset
 *      19  reset the port
 */
enum hrtimer_restart Device1TimerInterrupt1(struct hrtimer *Timer)
{
  ktime_t        Now;
  int            PortNo;
  int            i;
  int            j;
  unsigned int   uVar7;
  unsigned int   uVar18;
  unsigned int   uVar22;
  unsigned int   uVar23;
  unsigned int   Value;
  unsigned char  Byte;
  unsigned char  Data[0x40];
  unsigned char  State;
  unsigned char  bVar4;
  unsigned char  bVar9;
  unsigned char  bVar15;
  unsigned char  Index;
  char          *Dst;

  Now = Timer->base->get_time();
  hrtimer_forward(Timer, Now, Device1Time);

  for (PortNo = 0; PortNo < PORTS; PortNo++)
  {
    /*  Detect a sensor that is plugged or unplugged.  The counter is
     *  only meaningful while the port is active and not in test mode.
     */
    if ((UartPort[PortNo].State > 3) && (TestMode == 0))
    {
      UartPort[PortNo].Detect++;

      if ((UartPort[PortNo].Detect > 99) &&
          ((InputUartPin[PortNo][UART_DET].Reg[GPIO_IN_DATA] &
            InputUartPin[PortNo][UART_DET].Mask) != 0))
      {
        UartPortDisable(PortNo);
        memcpy(&UartPort[PortNo], &UartPortDefault, 0xB0);
        UartPortEnable(PortNo);
        UartPortSetup(PortNo, UartPort[PortNo].Baud);

        for (i = 0; i < 8; i++)
        {
          memcpy((unsigned char *)TypeData + PortNo * 0x1C0 + i * 0x38,
                 TypeDefaultUart, 0x38);
          Changed[PortNo * 8 + i] = 0;
        }

        *(unsigned short *)(pUart + (PortNo + 0x5330) * 2) = 0;
        *(unsigned short *)(pUart + (PortNo + 0x5334) * 2) = 0;
        pUart[PortNo + 0xA670] = 0;

        UartPortFlush(PortNo);

        UartPort[PortNo].State = 5;
      }

      if ((InputUartPin[PortNo][UART_DET].Reg[GPIO_IN_DATA] &
           InputUartPin[PortNo][UART_DET].Mask) != 0)
      {
        UartPort[PortNo].Detect = 0;
      }
    }

    if (TestMode != 0)
    {
      State = UartPort[PortNo].State;

      if (State == 3)
      {
        UartPortEnable(PortNo);
        UartPortSetup(PortNo, UartPort[PortNo].Baud);
        pUart[PortNo + 0xA670] = 0;
        UartPortFlush(PortNo);
        UartPort[PortNo].Index = 0;
        UartPort[PortNo].State = 6;
      }
      else if (State == 6)
      {
        if ((UartPort[PortNo].TxIndex < UartPort[PortNo].TxLength) &&
            (UartPortSend(PortNo,
                          UartPort[PortNo].TxBuffer[UartPort[PortNo].TxIndex]) != 0))
        {
          UartPort[PortNo].TxIndex++;
        }

        if (UartPortReceive(PortNo, &Byte) != 0)
        {
          if (UartPort[PortNo].Index < 0x40)
          {
            UartPort[PortNo].Buffer[UartPort[PortNo].Index++] = Byte;
          }
        }
      }
      else if (State == 1)
      {
        UartPortDisable(PortNo);
        InputUartPin[PortNo][UART_GND].Reg[GPIO_DIR] |=
            InputUartPin[PortNo][UART_GND].Mask;
        InputUartPin[PortNo][UART_DET].Reg[GPIO_DIR] |=
            InputUartPin[PortNo][UART_DET].Mask;
        UartPort[PortNo].State = 3;
      }

      continue;
    }

    switch (UartPort[PortNo].State)
    {
      case 0:
        pUart[PortNo + 0xA670] &= 0xEF;
        pUart[PortNo + 0xA670] &= 0xF7;
        WriteRequest[PortNo] = 0;
        break;

      case 1:
        InputUartPin[PortNo][UART_GND].Reg[GPIO_DIR] |=
            InputUartPin[PortNo][UART_GND].Mask;
        InputUartPin[PortNo][UART_DET].Reg[GPIO_DIR] |=
            InputUartPin[PortNo][UART_DET].Mask;
        UartPort[PortNo].State = 3;
        break;

      case 2:
        UartPortDisable(PortNo);
        UartPort[PortNo].State = 3;
        break;

      case 3:
        memcpy(&UartPort[PortNo], &UartPortDefault, 0xB0);
        UartPortEnable(PortNo);
        UartPortSetup(PortNo, UartPort[PortNo].Baud);

        for (i = 0; i < 8; i++)
        {
          memcpy((unsigned char *)TypeData + PortNo * 0x1C0 + i * 0x38,
                 TypeDefaultUart, 0x38);
          Changed[PortNo * 8 + i] = 0;
        }

        *(unsigned short *)(pUart + (PortNo + 0x5330) * 2) = 0;
        *(unsigned short *)(pUart + (PortNo + 0x5334) * 2) = 0;
        pUart[PortNo + 0xA670] = 0;

        UartPortFlush(PortNo);

        UartPort[PortNo].State = 5;
        break;

      case 5:
        if (UartPortReceive(PortNo, &Byte) != 0)
        {
          bVar4 = UartPort[PortNo].Index;

          if (bVar4 < 3)
          {
            UartPort[PortNo].Buffer[bVar4] = Byte;
            UartPort[PortNo].Index = bVar4 + 1;
          }

          if (UartPort[PortNo].Index > 2)
          {
            bVar4  = UartPort[PortNo].Buffer[1];
            bVar15 = (unsigned char)(~UartPort[PortNo].Buffer[0] ^ bVar4);
            UartPort[PortNo].LastByte = bVar15;

            if ((UartPort[PortNo].Buffer[2] == bVar15) &&
                (UartPort[PortNo].Buffer[0] == 0x40) &&
                (bVar4 != 0) && (bVar4 < 0x66))
            {
              UartPort[PortNo].Flags |= 1;
              UartPort[PortNo].State  = 6;
              UartPort[PortNo].Device = bVar4;
            }
            else
            {
              UartPort[PortNo].Index--;
              UartPort[PortNo].Buffer[0] = UartPort[PortNo].Buffer[1];
              UartPort[PortNo].Buffer[1] = UartPort[PortNo].Buffer[2];
            }
          }
        }

        if (++UartPort[PortNo].Timer > 1999)
        {
          UartPort[PortNo].Baud = 0x1C200;
          UartPortSetup(PortNo, 0x1C200);

          memcpy((unsigned char *)TypeData + PortNo * 0x1C0,
                 TerminalTypeData, 0x38);

          UartPort[PortNo].State = 0x10;
          Changed[PortNo * 8]     = 1;
          pUart[PortNo + 0xA670] |= 1;
        }
        break;

      case 10:
      {
        unsigned char  Checksum;
        unsigned char  First;
        unsigned int   Len;

        switch (PortNo)
        {
          case 0:
            uVar18 = 0;
            bVar9  = 0xFF;

            do
            {
              for (;;)
              {
                if (Uart1Read(&Byte) == 0)
                {
                  goto MessageDone;
                }

                uVar7 = Uart1RecMesIn;

                if (uVar7 != 0)
                {
                  break;
                }

                if ((Byte & 0xC0) == 0xC0)
                {
                  uVar7 = (1u << ((Byte >> 3) & 7)) + 2;
                  Uart1RecMesLng = (unsigned char)uVar7;

                  if ((uVar7 & 0xFF) < 0x41)
                  {
                    Uart1RecMesIn = 1;
                    Uart1RecMes[0] = Byte;
                  }
                }
              }

              uVar23 = Uart1RecMesLng;
              Uart1RecMes[uVar7] = Byte;
              First = Uart1RecMes[0];
              Uart1RecMesIn = (unsigned char)(uVar7 + 1);
            }
            while (((uVar7 + 1) & 0xFF) < uVar23);

            UartPort[PortNo].TypeFlags = Uart1RecMes[0];
            First ^= 0xFF;

            for (; (int)uVar18 < (int)(Uart1RecMesLng - 2);
                 uVar18 = (uVar18 + 1) & 0xFF)
            {
              bVar9 = Uart1RecMes[uVar18 + 1];
              Data[uVar18] = bVar9;
              First ^= bVar9;
            }

            bVar9 = Uart1RecMes[uVar18 + 1] ^ First;
            UartPort[PortNo].LastByte = Uart1RecMes[uVar18 + 1];
            Uart1RecMesIn = 0;
            goto MessageDone;

          case 1:
            uVar18 = 0;
            bVar9  = 0xFF;

            do
            {
              for (;;)
              {
                if (Uart2Read(&Byte) == 0)
                {
                  goto MessageDone;
                }

                uVar7 = Uart2RecMesIn;

                if (uVar7 != 0)
                {
                  break;
                }

                if ((Byte & 0xC0) == 0xC0)
                {
                  uVar7 = (1u << ((Byte >> 3) & 7)) + 2;
                  Uart2RecMesLng = (unsigned char)uVar7;

                  if ((uVar7 & 0xFF) < 0x41)
                  {
                    Uart2RecMesIn = 1;
                    Uart2RecMes[0] = Byte;
                  }
                }
              }

              uVar23 = Uart2RecMesLng;
              Uart2RecMes[uVar7] = Byte;
              First = Uart2RecMes[0];
              Uart2RecMesIn = (unsigned char)(uVar7 + 1);
            }
            while (((uVar7 + 1) & 0xFF) < uVar23);

            UartPort[PortNo].TypeFlags = Uart2RecMes[0];
            First ^= 0xFF;

            for (; (int)uVar18 < (int)(Uart2RecMesLng - 2);
                 uVar18 = (uVar18 + 1) & 0xFF)
            {
              bVar9 = Uart2RecMes[uVar18 + 1];
              Data[uVar18] = bVar9;
              First ^= bVar9;
            }

            bVar9 = Uart2RecMes[uVar18 + 1] ^ First;
            UartPort[PortNo].LastByte = Uart2RecMes[uVar18 + 1];
            Uart2RecMesIn = 0;
            break;

          case 2:
            uVar18 = 0;
            bVar9  = 0xFF;

            do
            {
              for (;;)
              {
                if (Uart3Read(&Byte) == 0)
                {
                  goto MessageDone;
                }

                uVar7 = Uart3RecMesIn;

                if (uVar7 != 0)
                {
                  break;
                }

                if ((Byte & 0xC0) == 0xC0)
                {
                  uVar7 = (1u << ((Byte >> 3) & 7)) + 2;
                  Uart3RecMesLng = (unsigned char)uVar7;

                  if ((uVar7 & 0xFF) < 0x41)
                  {
                    Uart3RecMesIn = 1;
                    Uart3RecMes[0] = Byte;
                  }
                }
              }

              uVar23 = Uart3RecMesLng;
              Uart3RecMes[uVar7] = Byte;
              First = Uart3RecMes[0];
              Uart3RecMesIn = (unsigned char)(uVar7 + 1);
            }
            while (((uVar7 + 1) & 0xFF) < uVar23);

            UartPort[PortNo].TypeFlags = Uart3RecMes[0];
            First ^= 0xFF;

            for (; (int)uVar18 < (int)(Uart3RecMesLng - 2);
                 uVar18 = (uVar18 + 1) & 0xFF)
            {
              bVar9 = Uart3RecMes[uVar18 + 1];
              Data[uVar18] = bVar9;
              First ^= bVar9;
            }

            bVar9 = Uart3RecMes[uVar18 + 1] ^ First;
            UartPort[PortNo].LastByte = Uart3RecMes[uVar18 + 1];
            Uart3RecMesIn = 0;
            break;

          case 3:
            uVar18 = 0;
            bVar9  = 0xFF;

            do
            {
              for (;;)
              {
                if (Uart4Read(&Byte) == 0)
                {
                  goto MessageDone;
                }

                uVar7 = Uart4RecMesIn;

                if (uVar7 != 0)
                {
                  break;
                }

                if ((Byte & 0xC0) == 0xC0)
                {
                  uVar7 = (1u << ((Byte >> 3) & 7)) + 2;
                  Uart4RecMesLng = (unsigned char)uVar7;

                  if ((uVar7 & 0xFF) < 0x41)
                  {
                    Uart4RecMesIn = 1;
                    Uart4RecMes[0] = Byte;
                  }
                }
              }

              uVar23 = Uart4RecMesLng;
              Uart4RecMes[uVar7] = Byte;
              First = Uart4RecMes[0];
              Uart4RecMesIn = (unsigned char)(uVar7 + 1);
            }
            while (((uVar7 + 1) & 0xFF) < uVar23);

            UartPort[PortNo].TypeFlags = Uart4RecMes[0];
            First ^= 0xFF;

            for (; (int)uVar18 < (int)(Uart4RecMesLng - 2);
                 uVar18 = (uVar18 + 1) & 0xFF)
            {
              bVar9 = Uart4RecMes[uVar18 + 1];
              Data[uVar18] = bVar9;
              First ^= bVar9;
            }

            bVar9 = Uart4RecMes[uVar18 + 1] ^ First;
            UartPort[PortNo].LastByte = Uart4RecMes[uVar18 + 1];
            Uart4RecMesIn = 0;
            break;

          default:
            uVar18 = 0;
            bVar9  = 0;
            goto MessageDone;
        }

      MessageDone:
        Len = uVar18;
        UartPort[PortNo].Length = (unsigned char)Len;

        if (Len != 0)
        {
          if (((UartPort[PortNo].Device == 0x1D) &&
               ((UartPort[PortNo].TypeFlags & 7) == 4)) || (bVar9 == 0))
          {
            if (UartPort[PortNo].Mode == 0)
            {
              UartPort[PortNo].Mode = 1;
            }

            bVar4 = pUart[PortNo + 0xA670];

            if ((bVar4 & 1) == 0)
            {
              if (UartPort[PortNo].Type != (UartPort[PortNo].TypeFlags & 7))
              {
                UartPort[PortNo].Changed = 1;
                goto AfterMessage;
              }

              if ((bVar4 & 8) == 0)
              {
                pUart[PortNo + 0xA670] = bVar4 | 8;
              }

              i = (PortNo + 0x5334) * 2;
              memcpy(pUart + 0x1060 +
                     (*(unsigned short *)(pUart + i) + PortNo * 300) * 0x20,
                     Data, 0x20);

              j = (PortNo + 0x5330) * 2;
              *(unsigned short *)(pUart + j) = *(unsigned short *)(pUart + i);
              *(unsigned short *)(pUart + (PortNo * 300 +
                     *(unsigned short *)(pUart + j) + 0x380) * 2) = 0;

              {
                unsigned short  Head = *(unsigned short *)(pUart + i) + 1;
                *(unsigned short *)(pUart + i) = Head;

                if (Head > 299)
                {
                  *(unsigned short *)(pUart + i) = 0;
                }
              }

              if (UartPort[PortNo].Timeout != 0)
              {
                UartPort[PortNo].Timeout--;
              }

              UartPort[PortNo].Sent = 1;
            }
          }
          else
          {
            if (++UartPort[PortNo].Timeout > 5)
            {
              UartPort[PortNo].State = 0x11;
            }
          }
        }

      AfterMessage:
        if (UartPort[PortNo].Changed != 0)
        {
          if (UartPort[PortNo].TxLength <= UartPort[PortNo].TxIndex)
          {
            UartPort[PortNo].TxBuffer[0] = 0x43;
            bVar4  = UartPort[PortNo].TxBuffer[0];
            bVar15 = UartPort[PortNo].Type;
            UartPort[PortNo].TxLength = 3;
            UartPort[PortNo].Changed  = 0;
            UartPort[PortNo].TxBuffer[2] = (unsigned char)(bVar15 ^ ~bVar4);
            UartPort[PortNo].TypeFlags   = bVar15;
            UartPort[PortNo].TxBuffer[1] = bVar15;
            UartPort[PortNo].TxIndex     = 0;
          }

          pUart[PortNo + 0xA670] &= 0xF7;
        }

        if ((++UartPort[PortNo].Timer2 > 99) &&
            (UartPort[PortNo].TxLength <= UartPort[PortNo].TxIndex))
        {
          UartPort[PortNo].Timer2 = 0;

          if (UartPort[PortNo].Sent == 0)
          {
            if (++UartPort[PortNo].Timeout < 6)
            {
              UartPort[PortNo].Sent = 1;
            }
            else
            {
              UartPort[PortNo].State = 0x11;
            }
          }

          if (UartPort[PortNo].Sent != 0)
          {
            UartPort[PortNo].TxLength = 1;
            UartPort[PortNo].TxBuffer[0] = 2;
            UartPort[PortNo].TxIndex = 0;
            UartPort[PortNo].Sent = 0;
          }
        }

        if ((WriteRequest[PortNo] != 0) &&
            (UartPort[PortNo].TxLength <= UartPort[PortNo].TxIndex))
        {
          Byte = 0;
          uVar18 = 1;

          do
          {
            if ((int)*(signed char *)(pUart + PortNo + 0xA6F4) <= (int)uVar18)
            {
              break;
            }

            Byte++;
            uVar18 = (1u << (Byte & 7)) & 0xFF;
          }
          while (uVar18 < 0x20);

          bVar15 = (unsigned char)((Byte & 7) * 8 + 0x44);
          bVar4  = (unsigned char)~bVar15;

          UartPort[PortNo].TxBuffer[0] = bVar15;
          Dst = (char *)&UartPort[PortNo].TxBuffer[0];

          for (uVar7 = 0; (uVar7 & 0xFF) < uVar18; uVar7++)
          {
            unsigned char  Payload;

            if ((int)uVar7 < (int)*(signed char *)(pUart + PortNo + 0xA6F4))
            {
              Payload = *(unsigned char *)(pUart + PortNo * 0x20 + uVar7 + 0xA674);
            }
            else
            {
              Payload = 0;
            }

            Dst[1]  = (char)Payload;
            bVar4  ^= Payload;
            Dst++;
          }

          UartPort[PortNo].TxBuffer[uVar18 + 1] = bVar4;
          UartPort[PortNo].TxLength = (unsigned char)uVar18 + 2;
          UartPort[PortNo].TxIndex  = 0;
          WriteRequest[PortNo]      = 0;
          pUart[PortNo + 0xA670]   &= 0xEF;
        }

        i = (PortNo * 300 +
             *(unsigned short *)(pUart + (PortNo + 0x5330) * 2) + 0x380) * 2;
        *(short *)(pUart + i) = *(short *)(pUart + i) + 1;
        break;
      }

      case 0x0C:
        if (++UartPort[PortNo].Timer > 9)
        {
          pUart[PortNo + 0xA670] |= 1;
          UartPortSend(PortNo, 4);
          UartPort[PortNo].State = 0x0D;
          UartPort[PortNo].Timer = 0;
        }
        break;

      case 0x0D:
        if (++UartPort[PortNo].Timer > 9)
        {
          Value = UartPort[PortNo].Value;
          UartPort[PortNo].Type    = 0;
          UartPort[PortNo].Sent    = 1;
          UartPort[PortNo].Baud    = Value;
          UartPort[PortNo].Timeout = 0;
          UartPortSetup(PortNo, (int)Value);
          UartPort[PortNo].State  = 10;
          UartPort[PortNo].Timer2 = 100;
        }
        break;

      case 0x10:
      case 0x12:
        break;

      case 0x11:
        UartPort[PortNo].State = 0x12;
        break;

      case 0x13:
        UartPortDisable(PortNo);
        memcpy(&UartPort[PortNo], &UartPortDefault, 0xB0);

        for (i = 0; i < 8; i++)
        {
          ((unsigned char *)TypeData)[PortNo * 0x1C0 + i * 0x38]      = 0;
          ((unsigned char *)TypeData)[PortNo * 0x1C0 + i * 0x38 + 0xC] = 0;
          Changed[PortNo * 8 + i] = 0;
        }

        pUart[PortNo + 0xA670] = 0;
        UartPort[PortNo].State = 0;
        break;

      default:
      {
        unsigned char  Cmd;

        if (UartPortReceive(PortNo, &Byte) == 0)
        {
          break;
        }

        Cmd = Byte;

        switch (UartPort[PortNo].State)
        {
          case 6:
            bVar4 = Cmd & 0xC0;
            UartPort[PortNo].Pad16     = 0;
            UartPort[PortNo].Index     = 0;
            UartPort[PortNo].LastByte  = 0xFF;
            UartPort[PortNo].TypeFlags = Cmd;

            if (bVar4 == 0x80)
            {
              State = 9;
              UartPort[PortNo].Length = (unsigned char)(1u << ((Cmd >> 3) & 7));
            }
            else if (bVar4 == 0xC0)
            {
              break;
            }
            else if (bVar4 == 0x40)
            {
              State = 8;
              UartPort[PortNo].Length = (unsigned char)(1u << ((Cmd >> 3) & 7));
            }
            else if (Cmd == 2)
            {
              break;
            }
            else if (Cmd == 4)
            {
              if ((UartPort[PortNo].Retry == 0) &&
                  ((UartPort[PortNo].Flags & 0x2103) == 0x2103))
              {
                UartPort[PortNo].Timer = 0;
                State = 0x0C;
              }
              else
              {
                State = 0x0F;
              }
            }
            else if (Cmd == 0)
            {
              break;
            }
            else
            {
              State = 7;
              UartPort[PortNo].Length = (unsigned char)(1u << ((Cmd >> 3) & 7));
            }

            UartPort[PortNo].State = State;
            break;

          case 7:
            bVar4 = UartPort[PortNo].Index;

            if (bVar4 < UartPort[PortNo].Length)
            {
              UartPort[PortNo].Buffer[bVar4] = Cmd;
              UartPort[PortNo].Index = bVar4 + 1;
            }
            else
            {
              UartPort[PortNo].Buffer[bVar4] = 0;
              UartPort[PortNo].State = 6;
            }
            break;

          case 8:
            bVar4  = UartPort[PortNo].Index;
            uVar18 = UartPort[PortNo].Length;

            if (bVar4 < uVar18)
            {
              UartPort[PortNo].Buffer[bVar4] = Cmd;
              UartPort[PortNo].Index = bVar4 + 1;
            }
            else
            {
              bVar4 = UartPort[PortNo].LastByte;
              UartPort[PortNo].State = 6;
              UartPort[PortNo].Buffer[0] = 0;

              if (bVar4 == Cmd)
              {
                if ((UartPort[PortNo].TypeFlags & 7) == 1)
                {
                  if ((UartPort[PortNo].Buffer[0] > 7) ||
                      ((UartPort[PortNo].Flags & 2) != 0))
                  {
                    UartPort[PortNo].State = 0x0E;
                  }
                  else
                  {
                    bVar4 = UartPort[PortNo].Buffer[0] + 1;
                    UartPort[PortNo].Retry = bVar4;

                    if (uVar18 > 1)
                    {
                      bVar4 = UartPort[PortNo].Buffer[1] + 1;
                    }

                    UartPort[PortNo].Retry2 = bVar4;
                    UartPort[PortNo].Flags |= 2;
                  }
                }
                else if ((UartPort[PortNo].TypeFlags & 7) == 2)
                {
                  uVar23 = 0;

                  for (uVar7 = 0; uVar7 != uVar18 * 8; uVar7 += 8)
                  {
                    uVar23 |= (unsigned int)UartPort[PortNo].Buffer[uVar7 >> 3]
                              << (uVar7 & 0xFF);
                  }

                  if ((uVar23 - 0x960 > 0x6FEA0) ||
                      ((UartPort[PortNo].Flags & 4) != 0))
                  {
                    UartPort[PortNo].State = 0x0E;
                  }
                  else
                  {
                    if ((uVar23 < 0xE101) && (UartPort[PortNo].Baud != 0x960))
                    {
                      UartPort[PortNo].Value =
                          (UartPort[PortNo].Baud * uVar23) / 0x960;
                    }
                    else
                    {
                      UartPort[PortNo].Value = uVar23;
                    }

                    UartPort[PortNo].Flags |= 4;
                  }
                }
                else
                {
                  break;
                }
              }
              else
              {
                UartPort[PortNo].State = 0x0E;
              }
            }
            break;

          case 9:
            if (UartPort[PortNo].Pad16 == 0)
            {
              UartPort[PortNo].SubType = Cmd;

              if ((Cmd == 0x80) && (UartPort[PortNo].Length < 2))
              {
                UartPort[PortNo].State = 0x0F;
              }

              UartPort[PortNo].Pad16++;
            }
            else
            {
              bVar4  = UartPort[PortNo].Index;
              uVar18 = UartPort[PortNo].Length;

              if (bVar4 < uVar18)
              {
                UartPort[PortNo].Buffer[bVar4] = Cmd;
                UartPort[PortNo].Index = bVar4 + 1;
              }
              else
              {
                unsigned int  Mode;
                unsigned int  Value2;
                unsigned int  TypeIdx;

                bVar4 = UartPort[PortNo].LastByte;
                UartPort[PortNo].State = 6;
                UartPort[PortNo].Buffer[0] = 0;

                if (bVar4 != Cmd)
                {
                  UartPort[PortNo].State = 0x0F;
                  break;
                }

                Mode    = UartPort[PortNo].SubType;
                TypeIdx = UartPort[PortNo].TypeFlags & 7;

                if (Mode == 2)
                {
                  uVar22 = 0;

                  for (uVar23 = 0; (uVar23 < 4) && (uVar23 < uVar18); uVar23++)
                  {
                    uVar22 |= (unsigned int)UartPort[PortNo].Buffer[uVar23]
                              << ((uVar23 & 0x1F) << 3);
                  }

                  *(unsigned int *)((unsigned char *)TypeData + TypeIdx * 0x38 +
                                    PortNo * 0x1C0 + 0x1C) = uVar22;

                  Value2 = 0;

                  for (uVar7 = 0;
                       (uVar7 < 4) && ((int)uVar7 < (int)(uVar18 - 4));
                       uVar7++)
                  {
                    Value2 |= (unsigned int)UartPort[PortNo].Buffer[uVar7 + 4]
                              << ((uVar7 & 0x1F) << 3);
                  }

                  i = TypeIdx * 0x38 + PortNo * 0x1C0;
                  *(unsigned int *)((unsigned char *)TypeData + i + 0x20) = Value2;

                  if (((signed char)((unsigned char *)TypeData)[i + 0xE] ==
                       (UartPort[PortNo].TypeFlags & 7)) &&
                      ((UartPort[PortNo].Flags & 0x400) == 0))
                  {
                    UartPort[PortNo].Flags |= 0x400;
                    goto AfterType;
                  }

                  UartPort[PortNo].State = 0x0F;
                }
                else if (Mode < 3)
                {
                  if (Mode == 0)
                  {
                    UartPort[PortNo].Flags &= 0xFFFFC0FF;

                    if ((unsigned char)(UartPort[PortNo].Buffer[0] - 0x41) < 0x3A)
                    {
                      if (strlen((char *)UartPort[PortNo].Buffer) < 0xC)
                      {
                        snprintf(UartPort[PortNo].Name, 0xC, "%s",
                                 (char *)UartPort[PortNo].Buffer);
                        ((unsigned char *)TypeData)[TypeIdx * 0x38 +
                            PortNo * 0x1C0 + 0xE] = (unsigned char)TypeIdx;
                        UartPort[PortNo].Flags |= 0x100;
                        goto AfterType;
                      }
                    }

                    UartPort[PortNo].State = 0x0F;
                  }
                  else if (Mode == 1)
                  {
                    uVar22 = 0;

                    for (uVar23 = 0; (uVar23 < 4) && (uVar23 < uVar18); uVar23++)
                    {
                      uVar22 |= (unsigned int)UartPort[PortNo].Buffer[uVar23]
                                << ((uVar23 & 0x1F) << 3);
                    }

                    *(unsigned int *)((unsigned char *)TypeData + TypeIdx * 0x38 +
                                      PortNo * 0x1C0 + 0x14) = uVar22;

                    Value2 = 0;

                    for (uVar7 = 0;
                         (uVar7 < 4) && ((int)uVar7 < (int)(uVar18 - 4));
                         uVar7++)
                    {
                      Value2 |= (unsigned int)UartPort[PortNo].Buffer[uVar7 + 4]
                                << ((uVar7 & 0x1F) << 3);
                    }

                    i = TypeIdx * 0x38 + PortNo * 0x1C0;
                    *(unsigned int *)((unsigned char *)TypeData + i + 0x18) = Value2;

                    if (((signed char)((unsigned char *)TypeData)[i + 0xE] ==
                         (UartPort[PortNo].TypeFlags & 7)) &&
                        ((UartPort[PortNo].Flags & 0x200) == 0))
                    {
                      UartPort[PortNo].Flags |= 0x200;
                      goto AfterType;
                    }

                    UartPort[PortNo].State = 0x0F;
                  }
                }
                else if (Mode == 4)
                {
                  if ((UartPort[PortNo].Flags & 0x1000) != 0)
                  {
                    UartPort[PortNo].State = 0x0F;
                    break;
                  }

                  snprintf((char *)((unsigned char *)TypeData + TypeIdx * 0x38 +
                                    PortNo * 0x1C0 + 0x31), 5, "%s",
                           (char *)UartPort[PortNo].Buffer);
                  UartPort[PortNo].Flags |= 0x1000;
                }
                else
                {
                  if (Mode < 4)
                  {
                    uVar22 = 0;

                    for (uVar23 = 0; (uVar23 < 4) && (uVar23 < uVar18); uVar23++)
                    {
                      uVar22 |= (unsigned int)UartPort[PortNo].Buffer[uVar23]
                                << ((uVar23 & 0x1F) << 3);
                    }

                    *(unsigned int *)((unsigned char *)TypeData + TypeIdx * 0x38 +
                                      PortNo * 0x1C0 + 0x24) = uVar22;

                    Value2 = 0;

                    for (uVar7 = 0;
                         (uVar7 < 4) && ((int)uVar7 < (int)(uVar18 - 4));
                         uVar7++)
                    {
                      Value2 |= (unsigned int)UartPort[PortNo].Buffer[uVar7 + 4]
                                << ((uVar7 & 0x1F) << 3);
                    }

                    i = TypeIdx * 0x38 + PortNo * 0x1C0;
                    *(unsigned int *)((unsigned char *)TypeData + i + 0x28) = Value2;

                    if (((signed char)((unsigned char *)TypeData)[i + 0xE] ==
                         (UartPort[PortNo].TypeFlags & 7)) &&
                        ((UartPort[PortNo].Flags & 0x800) == 0))
                    {
                      UartPort[PortNo].Flags |= 0x800;
                      goto AfterType;
                    }

                    UartPort[PortNo].State = 0x0F;
                  }
                  else if (Mode == 0x80)
                  {
                    if ((UartPort[PortNo].Flags & 0x2000) != 0)
                    {
                      UartPort[PortNo].State = 0x0F;
                      break;
                    }

                    i = TypeIdx * 0x38 + PortNo * 0x1C0;
                    ((unsigned char *)TypeData)[i + 0xF]  = UartPort[PortNo].Buffer[0];
                    ((unsigned char *)TypeData)[i + 0x10] = UartPort[PortNo].Buffer[1];

                    if ((signed char)((unsigned char *)TypeData)[i + 0xF] < 1)
                    {
                      UartPort[PortNo].State = 0x0F;
                    }
                    else if (UartPort[PortNo].Retry != 0)
                    {
                      UartPort[PortNo].Retry--;

                      if (((signed char)((unsigned char *)TypeData)[i + 0xE] ==
                           (UartPort[PortNo].TypeFlags & 7)) &&
                          (UartPort[PortNo].Length > 3))
                      {
                        unsigned char  Old = UartPort[PortNo].Flags;

                        UartPort[PortNo].Flags |= 0x2000;

                        if (((Old & 0x2103) | 0x2000) == 0x2103)
                        {
                          int  Dev;

                          snprintf((char *)((unsigned char *)TypeData + i), 0xC,
                                   "%s", UartPort[PortNo].Name);
                          ((unsigned char *)TypeData)[i + 0xC]  =
                              UartPort[PortNo].Device;
                          ((unsigned char *)TypeData)[i + 0xD]  = 0x7A;

                          Dev = (signed char)((unsigned char *)TypeData)[i + 0xC];

                          ((unsigned char *)TypeData)[i + 0x13] =
                              UartPort[PortNo].Retry2;

                          ((unsigned char *)TypeData)[i + 0x11] =
                              UartPort[PortNo].Buffer[2];

                          if (Dev == 0x21)
                          {
                            Dev = 0x44C;
                          }

                          ((unsigned char *)TypeData)[i + 0x12] =
                              UartPort[PortNo].Buffer[3];

                          if (Dev == 0x44C)
                          {
                            *(short *)((unsigned char *)TypeData + i + 0x2C) =
                                (short)Dev;
                          }

                          Changed[PortNo * 8 + TypeIdx] = 1;
                        }
                        else
                        {
                          UartPort[PortNo].State = 0x0F;
                        }

                        goto AfterType;
                      }

                      UartPort[PortNo].State = 0x0F;
                    }
                    else
                    {
                      UartPort[PortNo].State = 0x0F;
                    }
                  }
                }
              }
            }

          AfterType:
            if (UartPort[PortNo].Device == UartPortDefault.Device)
            {
              UartPort[PortNo].State = 0x0F;
            }
            break;

          case 0x0E:
          case 0x0F:
            UartPort[PortNo].State = 0x12;
            break;

          default:
            UartPort[PortNo].State = 6;
            break;
        }

        UartPort[PortNo].LastByte ^= Cmd;
        break;
      }
    }

    /*  Push the next queued byte, if any.  */
    if ((UartPort[PortNo].TxIndex < UartPort[PortNo].TxLength) &&
        (UartPortSend(PortNo,
                      UartPort[PortNo].TxBuffer[UartPort[PortNo].TxIndex]) != 0))
    {
      UartPort[PortNo].TxIndex++;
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

  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x38) = 0x83E70B13;
  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x3C) = 0x95A4F1E0;

  for (i = 0; ; i++)
  {
    if (MuxRegMap[i].Pin == 0xFFFFFFFF)
    {
      printk("*   GP%d_%-2d  ********* ERROR not found *********\n",
             Pin >> 4, Pin & 0x0F);
      break;
    }
    if (MuxRegMap[i].Pin == (unsigned int)Pin)
    {
      Reg = (volatile unsigned int *)(da8xx_syscfg0_base + 0x120 + MuxRegMap[i].Reg * 4);
      *Reg = (*Reg & MuxRegMap[i].And) | MuxRegMap[i].Or;
      break;
    }
  }

  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x38) = 0;
  *(volatile unsigned int *)(da8xx_syscfg0_base + 0x3C) = 0;
}


void InitGpio(void)
{
  int   Port;
  int   Pin;

  memcpy(InputUartPin, pInputUartPin[Hw], sizeof(InputUartPin));
  if (memcmp(InputUartPin, pInputUartPin[Hw], sizeof(InputUartPin)) != 0)
  {
    printk("%s InputUartPin tabel broken!\n", MODULE_NAME);
  }

  for (Port = 0; Port < PORTS; Port++)
  {
    for (Pin = 0; Pin < PINS_PER_PORT; Pin++)
    {
      if (InputUartPin[Port][Pin].Pin >= 0)
      {
        InputUartPin[Port][Pin].Reg  = (volatile unsigned int *)
                                       (GpioBase + (InputUartPin[Port][Pin].Pin >> 5) * 0x28 + 0x10);
        InputUartPin[Port][Pin].Mask = 1 << (InputUartPin[Port][Pin].Pin & 0x1F);
        SetGpio(InputUartPin[Port][Pin].Pin);
      }
    }
  }

  memcpy(TestPin, pTestPin[Hw], sizeof(TestPin));
  TestPin[0].Reg  = (volatile unsigned int *)(GpioBase + (TestPin[0].Pin >> 5) * 0x28 + 0x10);
  TestPin[0].Mask = 1 << (TestPin[0].Pin & 0x1F);
  SetGpio(TestPin[0].Pin);
}


/*  UART1 receive interrupt.  It drains the FIFO while the line status
 *  register says there is still something to read.
 */
irqreturn_t Uart1Interrupt(int Irq, void *Dev)
{
  volatile unsigned int *Base = (volatile unsigned int *)Uart1Base;
  unsigned int           Status;
  unsigned int           In;
  unsigned int           Next;

  Status = Base[2];
  In     = Uart1RecBufIn;

  while ((Status & 1) == 0)
  {
    Next = In;

    if ((Status & 0xF) != 2)
    {
      if ((Status & 2) != 0)
      {
        Uart1RecBuf[In] = (unsigned char)Base[5];
      }

      if ((In + 1) * 0x10000 < 0xFF0001)
      {
        Next = (In + 1) & 0xFFFF;
      }
      else
      {
        Next = 0;
      }

      Uart1RecBuf[In] = (unsigned char)Base[0];
    }

    Status = Base[2];
    In     = Next;
  }

  Uart1RecBufIn = (unsigned short)In;

  return 1;
}


irqreturn_t Uart2Interrupt(int Irq, void *Dev)
{
  volatile unsigned int *Base = (volatile unsigned int *)Uart2Base;
  unsigned int           Status;
  unsigned int           In;
  unsigned int           Next;

  Status = Base[2];
  In     = Uart2RecBufIn;

  while ((Status & 1) == 0)
  {
    Next = In;

    if ((Status & 0xF) != 2)
    {
      if ((Status & 2) != 0)
      {
        Uart2RecBuf[In] = (unsigned char)Base[5];
      }

      if ((In + 1) * 0x10000 < 0xFF0001)
      {
        Next = (In + 1) & 0xFFFF;
      }
      else
      {
        Next = 0;
      }

      Uart2RecBuf[In] = (unsigned char)Base[0];
    }

    Status = Base[2];
    In     = Next;
  }

  Uart2RecBufIn = (unsigned short)In;

  return 1;
}


/*  Timer fallback for UART1 while the port has no interrupt assigned.  */
enum hrtimer_restart Uart1ReceiveInterruptFake(struct hrtimer *Timer)
{
  ktime_t                 Now;
  volatile unsigned int  *Base = (volatile unsigned int *)Uart1Base;
  unsigned int            In;

  Now = Timer->base->get_time();
  hrtimer_forward(Timer, Now, Uart1ReceiveTime);

  In = Uart1RecBufIn;

  while ((Base[5] & 1) != 0)
  {
    Uart1RecBuf[In] = (unsigned char)Base[0];

    if ((In + 1) * 0x10000 < 0xFF0001)
    {
      In = (In + 1) & 0xFFFF;
    }
    else
    {
      In = 0;
    }
  }

  Uart1RecBufIn = (unsigned short)In;

  return HRTIMER_RESTART;
}


char Uart3Read(unsigned char *Byte)
{
  return lego_pru_read_bytes(1, (int)Byte, 1) != 0;
}


char Uart4Read(unsigned char *Byte)
{
  return lego_pru_read_bytes(0, (int)Byte, 1) != 0;
}


void Uart1Exit(void)
{
  hrtimer_cancel(&Uart1ReceiveTimer);

  if (Uart1Base == 0)
  {
    return;
  }

  if (IntSuccess[0] != 0)
  {
    free_irq(UartIntr[0], Uart1Name);
  }

  davinci_iounmap((void *)Uart1Base);
}


void Uart2Exit(void)
{
  *(volatile unsigned int *)(Uart2Base + 4) = 0;

  if (Uart2Base == 0)
  {
    return;
  }

  if (IntSuccess[1] != 0)
  {
    free_irq(UartIntr[1], Uart2Name);
  }

  davinci_iounmap((void *)Uart2Base);
}


void Uart3Exit(void)
{
  lego_pru_uart_exit(1);
}


void Uart4Exit(void)
{
  lego_pru_uart_exit(0);
}



/*  Check the port structure the core hands us.  Every field has to
 *  match what the driver set up, otherwise the port is not ours.
 */
int pru_suart_verify_port(struct uart_port *Uart, struct serial_struct *Info)
{
  int            Context;
  int            Line;
  unsigned int   Result = 0;

  Line    = (int)Uart->line;
  Context = (int)Uart - Line * 0x90;

  if ((Info->type != 0) && (Info->type != 0x5B))
  {
    Result = (unsigned int)-22;
  }

  if (*(unsigned int *)(Context + (Line * 9 + 1) * 0x10) != Info->irq)
  {
    Result = (unsigned int)-22;
  }

  if (((unsigned char *)Info)[0x22] != 2)
  {
    Result = (unsigned int)-22;
  }

  if (Info->baud_base != (*(unsigned int *)(Context + Line * 0x90 + 0x18) >> 4))
  {
    Result = (unsigned int)-22;
  }

  if (Info->port != *(unsigned int *)(Context + Line * 0x90 + 0x80))
  {
    Result = (unsigned int)-22;
  }

  if (*(unsigned int *)(Context + Line * 0x90) != Info->flags)
  {
    Result = (unsigned int)-22;
  }

  return (int)Result;
}


/*  Did the line break since we last looked?  Reading clears it.  */
int lego_pru_uart_get_break_state(int Port)
{
  int   Broken = *(int *)(soft_uart + (Port + 0x66) * 4) != 0;

  if (Broken)
  {
    *(unsigned int *)(soft_uart + (Port + 0x66) * 4) = 0;
  }

  return Broken;
}


/*  Bytes waiting in the receive ring of one port.  */
unsigned int lego_pru_size_data_rx_buffer(int Port)
{
  unsigned int  Ring = Port * 0xC + (unsigned int)soft_uart;

  return (*(unsigned int *)(Ring + 0x1A4) -
          *(unsigned int *)(Ring + 0x1A8)) & 0x3FF;
}


void omapl_pru_suart_exit(void)
{
  platform_driver_unregister(&serial_omapl_pru_driver);
  davinci_iounmap((void *)dma_vaddr_buff);
}


/*  Set both McASP baud rates in one call.  */
short suart_asp_baud_set(unsigned int TxBaud, unsigned int RxBaud,
                       int Mode, int Context)
{
  suart_mcasp_tx_baud_set(TxBaud, Context);

  return suart_mcasp_rx_baud_set(RxBaud, Mode, Context);
}


/*  Wait for one PRU core to halt.  <Tries> counts down; zero means wait
 *  forever.  Returns 0 when halted, 2 on timeout, 1 for a bad core.
 */
int pru_waitForHalt(int Core, int Tries, unsigned int *Regions)
{
  volatile unsigned int  *Ctrl;

  if (Core == 0)
  {
    Ctrl = (volatile unsigned int *)(Regions[0] + 0x7000);
  }
  else if (Core == 1)
  {
    Ctrl = (volatile unsigned int *)(Regions[0] + 0x7800);
  }
  else
  {
    return 1;
  }

  for (;;)
  {
    if ((*Ctrl & 0x8000) == 0)
    {
      return 0;
    }

    if (Tries > 0)
    {
      Tries--;
    }

    if (Tries == 0)
    {
      return 2;
    }
  }
}

/* ------------------------------------------------------------------ */
/*  Module load / unload                                               */
/* ------------------------------------------------------------------ */

int ModuleInit(void)
{
  int            Result;
  unsigned int   Addr;
  unsigned int   Page;
  int            i;

  Hw = (unsigned int)HwId[0] * 10 + (unsigned int)HwId[1] - 0x210;

  if (Hw < FINAL)
  {
    Hw = FINAL;
  }
  if (Hw > EP2)
  {
    Hw = EP2;
  }

  __request_region(&iomem_resource, 0x01E26000, 0xD8, MODULE_NAME, 0);
  GpioBase = (unsigned int)davinci_ioremap(0x01E26000, 0xD8, 0);

  if (GpioBase == 0)
  {
    return 0;
  }

  InitGpio();
  lego_pru_suart_init();

  Result = misc_register(&Device1);

  if (Result == 0)
  {
    kmalloc_ptr = __get_free_pages(0x40D0, 4);

    if (kmalloc_ptr != 0)
    {
      pUart = (char *)((kmalloc_ptr + 0xFFF) & 0xFFFFF000);

      for (Addr = (unsigned int)pUart;
           Addr != (unsigned int)pUart + 0xB000;
           Addr += 0x1000)
      {
        Page = (Addr >> 12) - 0xC0000;
        ((unsigned int *)mem_map)[Page * 8] |= 0x400;
      }

      __memzero(pUart, 0xA6F8);

      Uart1Base   = 0;
      IntSuccess[0] = 0;

      if (UartBaseAddr[0] != 0)
      {
        snprintf(Uart1Name, 0x14, "%s.port%d", "lms_uart", 1);
        __request_region(&iomem_resource, UartBaseAddr[0], 0x38, MODULE_NAME, 0);
        Uart1Base = (unsigned int)davinci_ioremap(UartBaseAddr[0], 0x38, 0);
        Base[0]   = Uart1Base;

        if (Uart1Base != 0)
        {
          Uart1ReceiveTime = ktime_set(0, 500000);
          hrtimer_init(&Uart1ReceiveTimer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
          Uart1ReceiveTimer.function = Uart1ReceiveInterruptFake;
          hrtimer_start(&Uart1ReceiveTimer, Uart1ReceiveTime, HRTIMER_MODE_REL);

          Result = request_threaded_irq(UartIntr[0], Uart1Interrupt, 0, 0x80,
                                        Uart1Name, Uart1Name);

          if (Result >= 0)
          {
            IntSuccess[0] = 1;
          }
        }
      }

      Uart2Base   = 0;
      IntSuccess[1] = 0;

      if (UartBaseAddr[1] != 0)
      {
        snprintf(Uart2Name, 0x14, "%s.port%d", "lms_uart", 2);
        __request_region(&iomem_resource, UartBaseAddr[1], 0x38, MODULE_NAME, 0);
        Uart2Base = (unsigned int)davinci_ioremap(UartBaseAddr[1], 0x38, 0);
        Base[1]   = Uart2Base;

        if (Uart2Base != 0)
        {
          Result = request_threaded_irq(UartIntr[1], Uart2Interrupt, 0, 0x80,
                                        Uart2Name, Uart2Name);

          if (Result < 0)
          {
            printk("  %s request interrupt failed for UART2\n", "lms_uart");
          }
          else
          {
            IntSuccess[1] = 1;
          }
        }
      }

      lego_pru_uart_init(1);
      lego_pru_uart_init(0);

      for (i = 0; i < PORTS; i++)
      {
        memcpy(&UartPort[i], &UartPortDefault, 0xB0);
        UartConfigured[i] = 0;
        UartPortDisable(i);
      }

      Device1Time = ktime_set(0, 1000000);
      hrtimer_init(&Device1Timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
      Device1Timer.function = Device1TimerInterrupt1;
      hrtimer_start(&Device1Timer, Device1Time, HRTIMER_MODE_REL);
    }
  }
  else
  {
    printk("  %s device register failed\n", DEVICE1_NAME);
  }

  Result = misc_register(&Device2);

  if (Result != 0)
  {
    printk("  %s device register failed\n", DEVICE2_NAME);
  }

  return 0;
}


void ModuleExit(void)
{
  unsigned int   Addr;
  unsigned int   Page;
  int            i;

  misc_deregister(&Device2);
  hrtimer_cancel(&Device1Timer);

  Uart4Exit();
  Uart3Exit();
  Uart2Exit();
  Uart1Exit();

  memcpy(&UartPort[0], &UartPortDefault, 0xB0);
  UartPortDisable(0);
  memcpy(&UartPort[1], &UartPortDefault, 0xB0);
  UartPortDisable(1);
  memcpy(&UartPort[2], &UartPortDefault, 0xB0);
  UartPortDisable(2);
  memcpy(&UartPort[3], &UartPortDefault, 0xB0);
  UartPortDisable(3);

  UartPortEnable(0);

  for (Addr = (unsigned int)pUart;
       Addr != (unsigned int)pUart + 0xB000;
       Addr += 0x1000)
  {
    Page = (Addr >> 12) - 0xC0000;
    ((unsigned int *)mem_map)[Page * 8] &= 0xFFFFFBFF;
  }

  kfree((void *)kmalloc_ptr);

  misc_deregister(&Device1);

  for (i = 0; i < PORTS; i++)
  {
    if (Base[i] != 0)
    {
      davinci_iounmap((void *)Base[i]);
    }
  }

  lego_pru_suart_exit();
  davinci_iounmap((void *)GpioBase);
}
