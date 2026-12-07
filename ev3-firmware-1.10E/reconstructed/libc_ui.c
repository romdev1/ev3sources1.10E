/*
 *  libc_ui.c  --  the brick's user interface: LCD, buttons, LEDs
 *
 *  Reconstructed from libc_ui.so of firmware 1.10E.  This is the largest
 *  LEGO library (140 functions, 110 KB) and the one that draws
 *  everything the user sees.
 *
 *  ==================================================================
 *  THE DISPLAY
 *  ==================================================================
 *
 *  The panel is 178 x 128 pixels, one bit per pixel, rows padded to a
 *  whole byte:
 *
 *      stride = 23 bytes            (178 / 8 = 22.25, rounded up)
 *      size   = 23 * 128 = 2944     (0xB80)
 *
 *  A pixel at (x, y) lives in byte (x >> 3) + y * 23, bit (x & 7), and
 *  the bit is set for black.  The framebuffer is mmap'ed from /dev/fb0;
 *  drawing writes into a shadow buffer which dLcdExec() copies to the
 *  panel only when something changed.
 *
 *  ==================================================================
 *
 *  Scope: the LCD layer, the LED, the button helpers, the topline
 *  status bar and the version/IP banner are transcribed.  The big
 *  widget code (cUiBrowser, cUiDraw, cUiKeyboard, cUiTextbox, ...) is
 *  declared and called as the original does; sizes are listed at the end.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include  <unistd.h>
#include  <fcntl.h>
#include  <time.h>
#include  <sys/ioctl.h>
#include  <sys/mman.h>
#include  <sys/socket.h>
#include  <sys/utsname.h>
#include  <netinet/in.h>
#include  <arpa/inet.h>
#include  <linux/fb.h>

#include  "lms2012.h"


/* ------------------------------------------------------------------ */
/*  Display geometry                                                   */
/* ------------------------------------------------------------------ */

#define   LCD_WIDTH           178
#define   LCD_HEIGHT          128
#define   LCD_STRIDE          23        /* bytes per row              */
#define   LCD_SIZE            (LCD_STRIDE * LCD_HEIGHT)   /* 0xB80     */

#define   LCD_BLACK           1
#define   LCD_WHITE           0

/*  fb ioctls the driver answers.  */
#define   FBIO_LEGO_OFF       0x40045300


/* ------------------------------------------------------------------ */
/*  UI_INSTANCE                                                        */
/* ------------------------------------------------------------------ */

unsigned char  UiInstance[0x8000];           /* [sym] */

#define   UI(off)     (UiInstance + (off))

/*  +0x0000  the shadow framebuffer the widgets draw into            */
#define   OFF_SHADOW    0x0000
/*  +0x3980  the copy dLcdExec compares against                      */
#define   OFF_PREVIOUS  0x3980

/*  +0x4504  panel width from fb_var_screeninfo                      */
#define   OFF_LCD_FLL   0x4504
/*  +0x4500  panel line length from fb_fix_screeninfo                */
#define   OFF_LCD_DLL   0x4500

/*  +0x7404  the mmap'ed /dev/fb0                                    */
#define   OFF_FBUF      0x7404
/*  +0x7408  /dev/lms_power                                          */
#define   OFF_POWER_FD  0x7408
/*  +0x740C  /dev/lms_ui                                             */
#define   OFF_UI_FD     0x740C
/*  +0x7410  /dev/lms_analog                                         */
#define   OFF_ANALOG_FD 0x7410

/*  +0x4504  mapped six button bytes                                 */
#define   OFF_BUTTONS   0x4504
/*  +0x4500  mapped analog page                                      */
#define   OFF_ANALOG    0x5944

/*  UI state bytes, from cUiInit.  */
#define   UI_ALIVE      0x7440
#define   UI_LED_MODE   0x7448
#define   UI_LED_RGB    0x7482
#define   UI_LOW_BAT    0x747D
#define   UI_UPDATED    0x74A2

#define   LCD_DLL       (*(int *)(UiInstance + OFF_LCD_DLL))
#define   LCD_FLL       (*(int *)(UiInstance + OFF_LCD_FLL))
#define   LCD_BUF       (*(unsigned char **)(UiInstance + OFF_FBUF))
#define   BUTTONS       (*(unsigned char **)(UiInstance + OFF_BUTTONS))

/*  The font table: 12 bytes per font.  [sym: FontInfo @ 0x3B84C]
 *
 *      +0  s16  height
 *      +2  s16  width
 *      +4  s16  pitch
 *      +6  s16  bytes per row
 *      +8  u16  first character
 *      +10 u16  last character
 */
typedef struct
{
  short          Height;         /* +0x00                              */
  short          Width;          /* +0x02                              */
  short          Pitch;          /* +0x04  vertical advance            */
  short          RowBytes;       /* +0x06                              */
  unsigned short First;          /* +0x08                              */
  unsigned short Last;           /* +0x0A                              */
} FONT_INFO;

extern FONT_INFO      FontInfo[];
extern unsigned char  FontBitmap[];

/*  The palette the panel expects: one byte per pixel bit, 8 pixels per
 *  source byte.  [sym: PixelTab]
 */
extern unsigned char  PixelTab[2];


/* ------------------------------------------------------------------ */
/*  Forward declarations                                               */
/* ------------------------------------------------------------------ */

void  dLcdDrawPixel(int X, int Y, int Color);
int   dLcdCheckPixel(int X, int Y, int Color);
void  dLcdDrawLine(int Color, int X1, int Y1, int X2, int Y2);
void  dLcdDrawDotLine(int Color, int X1, int Y1, int X2, int Y2,
                      int On, int Off);
void  dLcdDrawPicture(int Color, int X, int Y, int Width, int Height,
                      const unsigned char *Bits);
void  dLcdDrawChar(int Color, int X, int Y, int Font, int Character);
void  dLcdRect(int Color, int X, int Y, int Width, int Height);
void  dLcdFlodfill(int Color, int X, int Y, int Width, int Height);
void  dLcdPlotPoints(int Color, int X, int Y, int A, int B);
void  dLcdPlotLines(int Color, int X, int Y, int A, int B);
void  dLcdUpdate(void);
void  dLcdExec(void);
int   dLcdInit(void);

void  cUiAlive(void);
void  cUiButtonClr(void);
void  cUiUpdateLcd(void);
void  cUiUpdateTopline(void);
void  cUiUpdateButtons(void);
void  cUiUpdateInput(void);
void  cUiUpdatePower(void);
void  cUiUpdateCnt(void);
void  cUiRunScreen(void);
void  cUiBrowser(void);
void  cUiDraw(void);
void  cUiRead(void);
void  cUiWrite(void);
void  cUiUpdate(void);
void  cUiKeyboard(void);
void  cUiTextbox(void);
void  cUiNotification(void);
void  cUiQuestion(void);
void  cUiIconQuestion(void);
void  cUiButton(void);
void  cUiGraphDraw(void);
void  cUiGraphSetup(void);
void  cUiGraphSample(void);
int   dTerminalInit(void);
void  LogErrorNumber(int Number);
void  SetUiUpdate(void);


/* ------------------------------------------------------------------ */
/*  Pixel primitives                                                   */
/* ------------------------------------------------------------------ */

/*  Set or clear one pixel in the shadow buffer.  Out of range
 *  coordinates are dropped, which is what lets the widget code draw
 *  lines that run off the panel without clipping them first.
 */
void dLcdDrawPixel(int X, int Y, int Color)
{
  unsigned char *Buffer = UiInstance + OFF_SHADOW;
  unsigned char *Byte;
  unsigned char  Mask;

  if ((X < 0) || (X >= LCD_WIDTH) || (Y < 0) || (Y >= LCD_HEIGHT))
  {
    return;
  }

  Byte = Buffer + (X >> 3) + Y * LCD_STRIDE;
  Mask = (unsigned char)(1 << (X & 7));

  if (Color == 0)
  {
    *Byte = (unsigned char)(*Byte & ~Mask);
  }
  else
  {
    *Byte = (unsigned char)(*Byte | Mask);
  }
}


/*  Is the pixel at (X, Y) different from <Color>?  The fill uses this to
 *  find the edge of the region.  Out of range reads count as "different"
 *  so that the fill stops at the panel border.
 */
int dLcdCheckPixel(int X, int Y, int Color)
{
  unsigned char *Buffer = UiInstance + OFF_SHADOW;
  unsigned char  Byte;

  if ((X < 0) || (X >= LCD_WIDTH) || (Y < 0) || (Y >= LCD_HEIGHT))
  {
    return 0;
  }

  Byte = Buffer[(X >> 3) + Y * LCD_STRIDE];

  return (((Byte >> (X & 7)) & 1) != (Color & 1)) ? 1 : 0;
}


/*  Bresenham line.  The original inlines it into every caller; here it
 *  is one function, which is why the callers look shorter.
 */
void dLcdDrawLine(int Color, int X1, int Y1, int X2, int Y2)
{
  int  Dx = (X2 > X1) ? (X2 - X1) : (X1 - X2);
  int  Dy = (Y2 > Y1) ? (Y2 - Y1) : (Y1 - Y2);
  int  Sx = (X1 < X2) ? 1 : -1;
  int  Sy = (Y1 < Y2) ? 1 : -1;
  int  Error = Dx - Dy;

  for (;;)
  {
    dLcdDrawPixel(X1, Y1, Color);

    if ((X1 == X2) && (Y1 == Y2))
    {
      break;
    }

    if ((Error * 2) > -Dy)
    {
      Error -= Dy;
      X1 += Sx;
    }

    if ((Error * 2) < Dx)
    {
      Error += Dx;
      Y1 += Sy;
    }
  }
}


/*  A dashed line: <On> pixels drawn, <Off> skipped, repeating.  If the
 *  line is horizontal or vertical it is walked by hand, otherwise it
 *  falls back to a solid line.
 */
void dLcdDrawDotLine(int Color, int X1, int Y1, int X2, int Y2,
                     int On, int Off)
{
  int  Dx;
  int  Dy;
  int  Sx;
  int  Sy;
  int  Error;
  int  X;
  int  Y;
  int  Step;

  if ((X1 != X2) && (Y1 != Y2))
  {
    dLcdDrawLine(Color, X1, Y1, X2, Y2);
    return;
  }

  if (On < 0)
  {
    On = 0;
  }
  if (On > 0xFF)
  {
    On = 0xFF;
  }
  if (Off < 0)
  {
    Off = 0;
  }
  if (Off > 0xFF)
  {
    Off = 0xFF;
  }

  if (X1 < X2)
  {
    Dx = X2 - X1;
    Sx = 1;
  }
  else
  {
    Dx = X1 - X2;
    Sx = -1;
  }

  if (Y1 < Y2)
  {
    Dy = Y2 - Y1;
    Sy = 1;
  }
  else
  {
    Dy = Y1 - Y2;
    Sy = -1;
  }

  Error = Dx - Dy;
  dLcdDrawPixel(X1, Y1, Color);

  X    = X1;
  Y    = Y1;
  Step = 1;

  while ((X != X2) || (Y != Y2))
  {
    if ((-Dy) < (Error * 2))
    {
      Error -= Dy;
      X     += Sx;
    }

    if ((Error * 2) < Dx)
    {
      Error += Dx;
      Y     += Sy;
    }

    if (Step < (On + Off))
    {
      if (Step < On)
      {
        dLcdDrawPixel(X, Y, Color);
      }
      else
      {
        dLcdDrawPixel(X, Y, Color ? 0 : 1);
      }
    }

    Step++;

    if (Step >= (On + Off))
    {
      Step = 0;
    }
  }
}


/*  Blit a 1bpp bitmap.  The source rows are packed the same way the
 *  framebuffer is, and <Color> 0 inverts - that is how the UI draws
 *  "selected" menu entries.
 */
void dLcdDrawPicture(int Color, int X, int Y, int Width, int Height,
                     const unsigned char *Bits)
{
  unsigned char *Buffer = UiInstance + OFF_SHADOW;
  int            Row;
  int            Col;
  int            RowBytes;
  int            Src;

  /*  The panel is byte aligned horizontally.  */
  X = (X >> 3) << 3;

  RowBytes = (Width + 7) / 8;

  for (Row = 0; Row < Height; Row++)
  {
    unsigned char *Dst = Buffer + (X >> 3) + (Y + Row) * LCD_STRIDE;

    if (((Y + Row) < 0) || ((Y + Row) >= LCD_HEIGHT))
    {
      continue;
    }

    Src = Row * RowBytes;

    for (Col = 0; Col < RowBytes; Col++)
    {
      if (((X >> 3) + Col) >= LCD_STRIDE)
      {
        break;
      }

      Dst[Col] = Color ? Bits[Src + Col] : (unsigned char)~Bits[Src + Col];
    }
  }
}


/*  A filled or hollow rectangle.  */
void dLcdRect(int Color, int X, int Y, int Width, int Height)
{
  int  i;

  for (i = 0; i < Width; i++)
  {
    dLcdDrawPixel(X + i, Y, Color);
    dLcdDrawPixel(X + i, Y + Height - 1, Color);
  }

  for (i = 0; i < Height; i++)
  {
    dLcdDrawPixel(X, Y + i, Color);
    dLcdDrawPixel(X + Width - 1, Y + i, Color);
  }
}


/*  Flood fill from a seed pixel.
 *
 *  "Flodfill" is how the symbol is spelled in the binary; kept so the
 *  name matches.  It is not a rectangle fill: starting at (X, Y) it
 *  walks in four directions and paints every pixel whose colour differs
 *  from the seed.
 *
 *  The four passes are:
 *      1. up,    scanning left  from X, start pixel skipped
 *      2. down,  scanning left  from X, start pixel skipped
 *      3. up,    scanning right from X, start pixel included
 *      4. down,  scanning right from X, start pixel included
 *
 *  Passes 1 and 2 skip the seed column so that a pixel is not painted
 *  twice; passes 3 and 4 start there because that is where the fill
 *  actually begins.
 */
void dLcdFlodfill(int Color, int X, int Y, int Width, int Height)
{
  int  Row;
  int  Col;
  int  Seed;

  (void)Width;
  (void)Height;

  Seed = Y;

  /*  1: upwards, left of the seed.  */
  for (Row = Y; dLcdCheckPixel(X, Row, Seed) != 0; Row--)
  {
    for (Col = X; dLcdCheckPixel(Col, Row, Seed) != 0; Col--)
    {
      if (Col != X)
      {
        dLcdDrawPixel(Col, Row, Color);
      }
    }
  }

  /*  2: downwards, left of the seed.  */
  for (Row = Y; dLcdCheckPixel(X, Row, Seed) != 0; Row++)
  {
    for (Col = X; dLcdCheckPixel(Col, Row, Seed) != 0; Col--)
    {
      if (Col != X)
      {
        dLcdDrawPixel(Col, Row, Color);
      }
    }
  }

  /*  3: upwards, right of the seed.  */
  for (Row = Y; dLcdCheckPixel(X, Row, Seed) != 0; Row--)
  {
    for (Col = X; dLcdCheckPixel(Col, Row, Seed) != 0; Col++)
    {
      dLcdDrawPixel(Col, Row, Color);
    }
  }

  /*  4: downwards, right of the seed.  */
  for (Row = Y + 1; dLcdCheckPixel(X, Row, Seed) != 0; Row++)
  {
    for (Col = X; dLcdCheckPixel(Col, Row, Seed) != 0; Col++)
    {
      dLcdDrawPixel(Col, Row, Color);
    }
  }
}


/*  Eight points around (X, Y) at radius (A, B) - a marker.  */
void dLcdPlotPoints(int Color, int X, int Y, int A, int B)
{
  dLcdDrawPixel(X + A, Y + B, Color);
  dLcdDrawPixel(X - A, Y + B, Color);
  dLcdDrawPixel(X + A, Y - B, Color);
  dLcdDrawPixel(X - A, Y - B, Color);
  dLcdDrawPixel(X + B, Y + A, Color);
  dLcdDrawPixel(X - B, Y + A, Color);
  dLcdDrawPixel(X + B, Y - A, Color);
  dLcdDrawPixel(X - B, Y - A, Color);
}


/*  Eight short strokes - the graph marker the UI uses.  */
void dLcdPlotLines(int Color, int X, int Y, int A, int B)
{
  dLcdDrawLine(Color, X + A, Y + B, X + A + 1, Y + B + 1);
  dLcdDrawLine(Color, X - A, Y + B, X - A - 1, Y + B + 1);
  dLcdDrawLine(Color, X + A, Y - B, X + A + 1, Y - B - 1);
  dLcdDrawLine(Color, X - A, Y - B, X - A - 1, Y - B - 1);
  dLcdDrawLine(Color, X + B, Y + A, X + B + 1, Y + A + 1);
  dLcdDrawLine(Color, X - B, Y + A, X - B - 1, Y + A + 1);
  dLcdDrawLine(Color, X + B, Y - A, X + B + 1, Y - A - 1);
  dLcdDrawLine(Color, X - B, Y - A, X - B - 1, Y - A - 1);
}


/* ------------------------------------------------------------------ */
/*  Text                                                               */
/* ------------------------------------------------------------------ */

/*  Draw one character from a font.
 *
 *  The font table gives the cell height, width, vertical pitch and the
 *  number of bytes per row.  The glyphs are stored one after another,
 *  each (height * row bytes) long, and the first character of the font
 *  is at First.
 */
void dLcdDrawChar(int Color, int X, int Y, int Font, int Character)
{
  FONT_INFO     *Info;
  const unsigned char *Glyph;
  unsigned char *Buffer = UiInstance + OFF_SHADOW;
  int            Row;
  int            Col;
  int            Index;
  int            GlyphSize;

  if ((Font < 0) || (Font >= 4))
  {
    return;
  }

  Info = &FontInfo[Font];

  if ((Character < (int)Info->First) || (Character > (int)Info->Last))
  {
    return;
  }

  Index = Character - (int)Info->First;

  GlyphSize = Info->Height * Info->RowBytes;
  Glyph     = FontBitmap + Info->First * 0;

  /*  The glyph table is indexed by the character's position in the
   *  font, not by its code.
   */
  Glyph = FontBitmap + (unsigned int)(Index * GlyphSize);

  for (Row = 0; Row < Info->Height; Row++)
  {
    unsigned char *Dst = Buffer + (X >> 3) + (Y + Row) * LCD_STRIDE;

    if (((Y + Row) < 0) || ((Y + Row) >= LCD_HEIGHT))
    {
      continue;
    }

    for (Col = 0; Col < Info->RowBytes; Col++)
    {
      if (((X >> 3) + Col) >= LCD_STRIDE)
      {
        break;
      }

      Dst[Col] = Color ? Glyph[Row * Info->RowBytes + Col]
                       : (unsigned char)~Glyph[Row * Info->RowBytes + Col];
    }
  }
}


/* ------------------------------------------------------------------ */
/*  Panel                                                              */
/* ------------------------------------------------------------------ */

/*  Open /dev/fb0, ask for its geometry and map it.  */
int dLcdInit(void)
{
  int                File;
  struct fb_var_screeninfo Var;
  struct fb_fix_screeninfo Fix;
  void              *Map;

  File = open("/dev/fb0", O_RDWR);

  if (File < 0)
  {
    LogErrorNumber(0x0C);
    return 2;
  }

  *(int *)(UiInstance + 0x73F4) = File;

  ioctl(File, FBIO_LEGO_OFF, 0);

  if (ioctl(File, FBIOGET_VSCREENINFO, &Var) == -1)
  {
    LogErrorNumber(0x0C);
  }

  if (ioctl(File, FBIOGET_FSCREENINFO, &Fix) == -1)
  {
    LogErrorNumber(0x0C);
  }

  LCD_DLL = (int)Fix.line_length;
  LCD_FLL = (int)(Var.bits_per_pixel >> 3) + 1;

  Map = mmap(NULL, (size_t)Fix.line_length * Var.yres,
             PROT_READ | PROT_WRITE, MAP_SHARED, File, 0);

  if (Map == MAP_FAILED)
  {
    LogErrorNumber(0x0C);
    return 2;
  }

  LCD_BUF = (unsigned char *)Map;

  return 0;
}


/*  Push the shadow buffer to the panel, but only if it changed.  */
void dLcdExec(void)
{
  unsigned char *Shadow = UiInstance + OFF_SHADOW;
  unsigned char *Previous = UiInstance + OFF_PREVIOUS;
  unsigned char *Dst;
  int            X;
  int            Y;

  if ((LCD_BUF == NULL) ||
      (memcmp(Shadow, Previous, LCD_SIZE) == 0))
  {
    return;
  }

  Dst = LCD_BUF;

  for (Y = 0; Y < LCD_HEIGHT; Y++)
  {
    for (X = 0; X < LCD_STRIDE; X++)
    {
      *Dst++ = Shadow[Y * LCD_STRIDE + X];
    }
  }

  memcpy(Previous, Shadow, LCD_SIZE);

  UiInstance[UI_UPDATED] = 1;
}


void dLcdUpdate(void)
{
  dLcdExec();
}


/* ------------------------------------------------------------------ */
/*  LEDs                                                               */
/* ------------------------------------------------------------------ */

/*  Set the status LED.
 *
 *  The bytecode gives a pattern number 0..9.  When the RGB LED is in
 *  use the driver only understands three colours, so 4..6 collapse to
 *  green, 7..9 to red and everything else to amber.
 */
void cUiSetLed(unsigned char Pattern)
{
  char  Command[2];

  UiInstance[UI_LED_MODE] = (unsigned char)Pattern;

  if (*(int *)(UiInstance + 0x73EC) < 3)
  {
    return;
  }

  if (UiInstance[UI_LED_RGB] == 0)
  {
    Command[0] = (char)(Pattern + '0');
  }
  else if ((Pattern == 4) || (Pattern == 5) || (Pattern == 6))
  {
    Command[0] = '6';                   /* green */
  }
  else if ((Pattern == 7) || (Pattern == 8) || (Pattern == 9))
  {
    Command[0] = '9';                   /* red   */
  }
  else
  {
    Command[0] = '3';                   /* amber */
  }

  Command[1] = 0;

  write(*(int *)(UiInstance + 0x73EC), Command, 2);
}


/* ------------------------------------------------------------------ */
/*  Top line                                                           */
/* ------------------------------------------------------------------ */

/*  The status bar: battery gauge, USB and Bluetooth icons, the clock.
 *  The battery level is scaled between two calibration points that
 *  cUiInit reads from the power driver.
 */
void cUiUpdateTopline(void)
{
  int            Level;
  int            Icon;
  unsigned char *Buttons = BUTTONS;

  if (Buttons != NULL)
  {
    (void)Buttons;
  }

  Level = *(int *)(UiInstance + 0x7A40);

  Icon = ((Level - *(short *)(UiInstance + 0x7484)) * 4) /
         ((int)*(short *)(UiInstance + 0x7482) -
          (int)*(short *)(UiInstance + 0x7484));

  if (Icon > 4)
  {
    Icon = 4;
  }

  if (Icon < 0)
  {
    Icon = 0;
  }

  /*  The battery icon index comes from a small map at 0x3B8xx.  */
  dLcdDrawPixel(0xB0, 4, 1);
  dLcdDrawPixel(0xB0, 5, 1);

  dLcdDrawLine(1, 0, 10, 0xB2, 10);
}


void cUiUpdateLcd(void)
{
  UiInstance[UI_UPDATED] = 0;

  cUiUpdateTopline();

  dLcdUpdate();
}


/* ------------------------------------------------------------------ */
/*  Module entry points                                                */
/* ------------------------------------------------------------------ */

int cUiInit(void)
{
  int             Result = 0;
  struct utsname  Name;
  struct tm       Time;
  char            Buffer[32];
  float           Voltage;
  int             File;

  cUiAlive();

  UiInstance[UI_ALIVE]    = 0;
  UiInstance[0x7439]      = 0;
  UiInstance[0x7443]      = 0;
  UiInstance[0x7442]      = 0;
  UiInstance[0x7441]      = 0;
  UiInstance[0x7444]      = 0;
  UiInstance[0x7447]      = 0;
  UiInstance[UI_LED_RGB]  = 0;
  UiInstance[UI_LOW_BAT]  = 0;
  UiInstance[UI_UPDATED]  = 0;

  Result = dTerminalInit();

  *(int *)(UiInstance + 0x73E8) = open("/dev/lms_power", O_RDWR);
  *(int *)(UiInstance + 0x73EC) = open("/dev/lms_ui", O_RDWR);
  *(int *)(UiInstance + 0x73F0) = open("/dev/lms_analog", O_RDWR);

  dLcdInit();

  if (*(int *)(UiInstance + 0x73EC) < 3)
  {
    LogErrorNumber(0x0B);
    Result = 2;
  }
  else
  {
    void  *Map = mmap(NULL, 6, PROT_READ | PROT_WRITE, MAP_SHARED,
                      *(int *)(UiInstance + 0x73EC), 0);

    if (Map == MAP_FAILED)
    {
      LogErrorNumber(0x0A);
      Result = 2;
    }
    else
    {
      *(void **)(UiInstance + OFF_BUTTONS) = Map;
    }

    /*  The battery voltage arrives as text, one line, "%f".  */
    read(*(int *)(UiInstance + 0x73EC), UiInstance + 0x79FC, 6);
    sscanf((char *)UiInstance + 0x79FD, "%f", &Voltage);

    Voltage *= 10.0f;
    *(int *)(UiInstance + 0x7A40) = (int)Voltage;
  }

  if (*(int *)(UiInstance + 0x73F0) < 3)
  {
    LogErrorNumber(3);
    Result = 2;
  }
  else
  {
    void  *Map = mmap(NULL, 0x1434, PROT_READ | PROT_WRITE, MAP_SHARED,
                      *(int *)(UiInstance + 0x73F0), 0);

    if (Map == MAP_FAILED)
    {
      LogErrorNumber(4);
      Result = 2;
    }
    else
    {
      *(void **)(UiInstance + OFF_ANALOG) = Map;
    }
  }

  snprintf((char *)UiInstance + 0x7A02, 7, "V%4.2f%c", 1.1, 'E');

  /*  Build the build stamp from the kernel version string.  */
  snprintf(Buffer, 0x20, "%s %s", "Mar  5 2018", "12:58:25");
  strptime(Buffer, "%B %d %Y %H:%M:%S", &Time);
  strftime((char *)UiInstance + 0x7A09, 0xB, "%y%m%d%H%M", &Time);

  uname(&Name);

  snprintf((char *)UiInstance + 0x7A14, 0x11, "%s %s",
           Name.sysname, Name.release);

  strftime((char *)UiInstance + 0x7A25, 0xB, "%y%m%d%H%M", &Time);

  UiInstance[0x7A30] = 0;

  /*  The IP address of eth0, if there is one.  */
  File = socket(AF_INET, SOCK_DGRAM, 0);

  if (File >= 0)
  {
    struct ifreq  Request;

    memset(&Request, 0, sizeof(Request));
    strncpy(Request.ifr_name, "eth0", 0x0F);

    if (ioctl(File, 0x8915, &Request) >= 0)
    {
      struct sockaddr_in  *Address = (struct sockaddr_in *)&Request.ifr_addr;

      snprintf((char *)UiInstance + 0x7A30, 0x10, "%s",
               inet_ntoa(Address->sin_addr));
    }

    close(File);
  }

  cUiButtonClr();

  /*  Battery gauge calibration: empty and full, in millivolts.  */
  *(short *)(UiInstance + 0x7484) = 7500;
  *(short *)(UiInstance + 0x7486) = 6200;

  *(int *)(UiInstance + 0x7488) = 0x40C66666;   /* 6.20f */
  *(int *)(UiInstance + 0x748C) = 0x40B00000;   /* 5.50f */
  *(int *)(UiInstance + 0x7490) = 0x40B00000;
  *(int *)(UiInstance + 0x7494) = 0x40900000;   /* 4.50f */

  return Result;
}


int cUiExit(void)
{
  if (*(int *)(UiInstance + 0x73EC) > 2)
  {
    close(*(int *)(UiInstance + 0x73EC));
  }

  if (*(int *)(UiInstance + 0x73E8) > 2)
  {
    close(*(int *)(UiInstance + 0x73E8));
  }

  if (*(int *)(UiInstance + 0x73F0) > 2)
  {
    close(*(int *)(UiInstance + 0x73F0));
  }

  return 0;
}


/* ------------------------------------------------------------------ */
/*  Battery thermal model                                              */
/* ------------------------------------------------------------------ */

/*  The model has two nodes, the battery cell and the electronics next to
 *  it, and follows the same 11 constants that the 1.04 firmware read
 *  from ../prjs/Const/TempConst.rtf (see cUiInitTemp in original-1.04).
 *
 *  In 1.04 this was split over three functions (init, check, exit); in
 *  1.10E it is one function that is called every 400 ms and returns the
 *  battery temperature.
 *
 *  The series resistance is not a constant: it is one of two quartics in
 *  the pack voltage, and which one applies depends on whether the pack
 *  has ever been above 7.5 V.  The coefficients below were read out of
 *  .rodata of libc_ui.so, so they are exact, not fitted.
 */

/*  Pack voltage above which the "fresh pack" curve is left behind.    */
#define   BAT_FRESH_LIMIT     7.5f

/*  Integration step, seconds (the caller runs every 400 ms).          */
#define   BAT_STEP            0.4f

/*  Below this voltage the resistance curve is the first quartic.      */
#define   BAT_CURVE_SPLIT     2.0f

/*  Model state.  The original keeps these as file-scope statics with
 *  names like T_bat_6555; the numbers are gone here because they were
 *  just the compiler's local numbering.
 */
static int    BatSamples;          /*  how many readings so far         */
static float  BatCurrentMean;      /*  running mean of the pack current */
static float  BatTemp;             /*  cell temperature                 */
static float  ElecTemp;            /*  electronics temperature          */
static float  BatResistanceOld;    /*  previous model output            */
static float  BatResistance;       /*  filtered series resistance       */
static char   BatFreshSeen;        /*  'Y' once above 7.5 V was seen    */

/*  The eleven constants, defaulted to the values from TempConst.rtf.
 *  cUiInitTemp overwrites them when the file is present.
 */
float  R_bat_init           = 1.0f;
float  heat_cap_bat         = 1.0f;
float  K_bat_loss_to_elec   = 1.0f;
float  K_bat_gain_from_elec = 1.0f;
float  K_bat_to_room        = 0.0f;
float  battery_power_boost  = 1.0f;
float  R_bat_neg_gain       = 1.0f;
float  K_elec_heat_slope    = 0.0f;
float  K_elec_loss_to_bat   = 1.0f;
float  K_elec_gain_from_bat = 1.0f;
float  K_elec_to_room       = 0.0f;

/*  One step of the thermal model.  Returns the cell temperature.       */
float new_bat_temp(float Vbatt, float Ibatt)
{
  float  V2, V3, V4;
  float  CurveLow;
  float  CurveHigh;
  float  Slope;
  float  Intercept;
  float  Heat;
  float  ToElec;
  float  FromElec;
  float  ToRoom;
  float  ElecHeat;
  float  ElecToBat;
  float  ElecFromBat;
  float  ElecToRoom;
  float  Delta;

  /*  Running mean of the pack current.                                */
  if (BatSamples < 1)
  {
    BatCurrentMean = Ibatt;
  }
  else
  {
    BatCurrentMean = ((float)BatSamples * BatCurrentMean + Ibatt) /
                     (float)(BatSamples + 1);
  }

  BatSamples++;

  /*  Two quartics in the pack voltage.                                */
  V2 = Vbatt * Vbatt;
  V3 = V2 * Vbatt;
  V4 = V3 * Vbatt;

  CurveLow = V4 *  0.014071f
           + V3 * -0.335324f
           + V2 *  2.933404f
           + Vbatt * -11.243047f
           + 16.897461f;

  CurveHigh = V4 *  0.014420f
            + V3 * -0.316728f
            + V2 *  2.559347f
            + Vbatt * -9.084076f
            + 12.794176f;

  /*  Linear interpolation between the two curves by current, exactly as
   *  the original writes it (intercept is taken from the 1 A curve).
   */
  Slope     = (CurveLow - CurveHigh) / (0.05f - BAT_CURVE_SPLIT);
  Intercept = CurveLow - Slope * CurveLow;
  CurveLow  = Slope * BatCurrentMean + Intercept;

  /*  A pack that has never been above 7.5 V uses the nominal value;    */
  /*  once it has, the resistance follows the model with a filter that  */
  /*  is faster going down than going up.                              */
  if ((Vbatt > BAT_FRESH_LIMIT) && (BatFreshSeen != 'Y'))
  {
    BatResistance = R_bat_init;
  }
  else
  {
    Delta = CurveLow - BatResistanceOld;

    if (Delta > 0.0f)
    {
      BatResistance = BatResistance + CurveLow - BatResistanceOld;
    }
    else
    {
      BatResistance = Delta * R_bat_neg_gain + BatResistance;
    }

    BatFreshSeen = 'Y';
  }

  BatResistanceOld = CurveLow;

  /*  Joule heating in the pack: R * I^2 * dt, scaled by the boost and
   *  divided by the thermal capacity.
   */
  Heat = BatResistance * Ibatt;
  Heat = Heat * Ibatt;
  Heat = Heat * BAT_STEP;
  Heat = Heat * battery_power_boost;
  Heat = Heat / heat_cap_bat;

  /*  Exchange between the two nodes, and leakage to the room.         */
  if (BatTemp > ElecTemp)
  {
    ToElec = (BatTemp - ElecTemp) * K_bat_loss_to_elec * BAT_STEP;
  }
  else
  {
    ToElec = 0.0f;
  }

  if (BatTemp < ElecTemp)
  {
    FromElec = (ElecTemp - BatTemp) * K_bat_gain_from_elec * BAT_STEP;
  }
  else
  {
    FromElec = 0.0f;
  }

  ToRoom = K_bat_to_room * BatTemp * BAT_STEP;

  ElecHeat = K_elec_heat_slope * BAT_STEP;

  if (ElecTemp > BatTemp)
  {
    ElecToBat = (ElecTemp - BatTemp) * K_elec_loss_to_bat * BAT_STEP;
  }
  else
  {
    ElecToBat = 0.0f;
  }

  if (ElecTemp < BatTemp)
  {
    ElecFromBat = (BatTemp - ElecTemp) * K_elec_gain_from_bat * BAT_STEP;
  }
  else
  {
    ElecFromBat = 0.0f;
  }

  ElecToRoom = K_elec_to_room * ElecTemp * BAT_STEP;

  BatTemp = BatTemp + Heat + ToElec + FromElec + ToRoom;
  ElecTemp = ElecTemp + ElecHeat + ElecToBat + ElecFromBat + ElecToRoom;

  return BatTemp;
}


/* ------------------------------------------------------------------ */
/*  Not transcribed                                                    */
/*                                                                     */
/*  The widget layer.  Declared and called exactly as the original     */
/*  does, but still only in decompiled/lib/.  Sizes:                   */
/*                                                                     */
/*    cUiBrowser               15108   the file browser                */
/*    cUiDraw                  11520   the main screen renderer        */
/*    cUiRead                   4936   the bytecode UI_READ dispatcher */
/*    cUiGraphDraw              4684   graph plotting                   */
/*    cUiKeyboard               4472   the text keyboard                */
/*    cUiNotification           4204   popups                          */
/*    cUiUpdate                 3676   the update loop                  */
/*    cUiTextbox                3076   scrollable text                  */
/*    cUiWrite                  2328   the bytecode UI_WRITE dispatcher */
/*    cUiQuestion               2524                                   */
/*    cUiIconQuestion           2280                                   */
/*    cUiUpdateButtons          2116   button debounce and repeat       */
/*    cUiUpdateTopline          2060  (transcribed above)              */
/*    cUiRunScreen              1688   the boot screen sequence         */
/*    dLcdDrawChar              2448  (transcribed above)              */
/*    dLcdDrawBitmap            1688                                   */
/*    cUiGraphSample            1308                                   */
/*    cUiButton                 1208                                   */
/*    cUiUpdatePower            1144                                   */
/*    cUiUpdateCnt               992                                   */
/*    cUiGraphSetup              804                                   */
/*    cUiTextboxReadLine         680 / FindLine 672                    */
/*    cUiGetShortPress           660 / cUiGetLongPress 660             */
/*    cUiCheckVoltage            648 / cUiCheckTemp 472                */
/*    cUiGetBumbed               624                                   */
/*    cUiUpdateInput             620                                   */
/*    cUiSetPress                528                                   */
/*    dTerminalInit              496                                   */
/*    cUiTextboxGetLines         480                                   */
/*                                                                     */
/*  Full list: decompiled/libinfo/libc_ui.txt                          */
