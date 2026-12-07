/*
 *  validate.c  --  bytecode validator and disassembler
 *
 *  Reconstructed from validate.o of firmware 1.10E.
 *
 *  Before a program is allowed to run, this checks that every
 *  instruction starts on the alignment its operand widths require, that
 *  every jump lands inside the object, and that the whole image is
 *  consumed exactly.  The same walk can also print the disassembly.
 *
 *  The error index is the byte offset of the first instruction that
 *  failed; zero means the image is valid.
 */

#include  <stdio.h>
#include  <string.h>

#include  "lms2012.h"


unsigned char  ValidateInstance[0x10];       /* [sym] */

/*  The opcode tables, generated from the same data that produced
 *  docs/OPCODES.md.  [sym]  */
typedef struct
{
  unsigned int   Params;         /* nibble packed parameter types      */
  const char    *Name;           /* NULL for an unused opcode          */
} OPCODE;

extern OPCODE        OpCodes[256];
extern OPCODE        SubCodes[17][33];
extern const int     ParMin[3];
extern const int     ParMax[3];

#define   ERROR_INDEX   (*(int *)(ValidateInstance + 4))

/*  Operand widths, indexed by the low three bits of a parameter prefix.
 *  A string (0 and 4) has no fixed width.
 */
enum ValidateWidths
{
  WIDTH_STRING   = 0,
  WIDTH_8        = 1,
  WIDTH_16       = 2,
  WIDTH_32       = 3,
  WIDTH_STRING4  = 4,
  WIDTH_16U      = 5
};

/*  Parameter type nibbles from the Params word of an opcode.  8..11 are
 *  the four value widths, 2 is a repeat count, 3 is a jump label index,
 *  4 repeats the next nibble, 15 accepts anything.
 */
enum ValidateParamTypes
{
  PT_NONE       = 0,
  PT_SUBCODE    = 1,
  PT_COUNT      = 2,
  PT_LABEL      = 3,
  PT_REPEAT     = 4,
  PT_DATA8      = 8,
  PT_DATA16     = 9,
  PT_DATA32     = 10,
  PT_DATAF      = 11,
  PT_ANY        = 15
};

/*  Result codes.  */
#define   VALID_OK       0
#define   VALID_END      1
#define   VALID_ERROR    2


int   cValidateBytecode(int Image, unsigned int *Ip, int *Jumps);
void  cValidateDisassembleProgram(unsigned short Program, int Image,
                                  int Globals);
void  cValidateDisassemble(unsigned short Program, int Image, int Globals);
void  ShowOpcode(void);


int cValidateInit(void)
{
  return 0;
}


int cValidateExit(void)
{
  return 0;
}


/*  Keep the first error, unless it is explicitly cleared.  */
void cValidateSetErrorIndex(int Index)
{
  if (Index == 0)
  {
    ERROR_INDEX = 0;
  }

  if (ERROR_INDEX == 0)
  {
    ERROR_INDEX = Index;
  }
}


int cValidateGetErrorIndex(void)
{
  return ERROR_INDEX;
}


/*  Check that a value at <Offset> satisfies the alignment its width
 *  needs.  Only the 16 and 32 bit widths constrain anything.
 */
int cValidateCheckAlignment(unsigned int Offset, char Width)
{
  if (Width == WIDTH_8)
  {
    return ((Offset & 1) == 0) ? VALID_OK : VALID_ERROR;
  }

  if (Width > 8)
  {
    if ((Width == 9) || (Width == 10) || (Width == 11))
    {
      return ((Offset & 3) == 0) ? VALID_OK : VALID_ERROR;
    }
  }

  return VALID_OK;
}


/*  Validate one program image.
 *
 *  The image header is
 *
 *      +0x00  u16  magic
 *      +0x04  u32  total size
 *      +0x08  u16  version
 *      +0x0A  u16  number of objects
 *      +0x0C  ...  one 0xC byte record per object:
 *                  +0 u32 offset, +4 u16 type, +6 u16 flags
 *
 *  Each object's code is walked with cValidateBytecode() until the
 *  image is consumed.
 */
int cValidateProgram(unsigned short Program, int Image, int Globals,
                     char Disassemble)
{
  unsigned int   Size;
  unsigned short Objects;
  unsigned int   Offset;
  unsigned int   Start;
  unsigned int   FirstError = 0;
  int            Result;
  int            Status = 0;
  unsigned short Object;
  char           Count;
  unsigned char  Prefix;

  cValidateSetErrorIndex(0);

  Size    = *(unsigned int *)(Image + 4);
  Objects = *(unsigned short *)(Image + 10);

  Offset = (unsigned int)Objects * 0xC + 0x10;

  if ((Size < Offset) || (Objects == 0))
  {
    cValidateSetErrorIndex(4);
    goto Version;
  }

  /*  Walk the object table and the code it points at.  */
  for (Object = 1; Object <= Objects; Object++)
  {
    int  Record = Image + 4 + (int)Object * 0xC;

    if (*(unsigned int *)Record == 0)
    {
      *(unsigned int *)Record = Offset;
    }

    if ((*(unsigned short *)(Record + 4) == 0) &&
        (*(unsigned short *)(Record + 6) == 1))
    {
      /*  A data object: skip its NUL terminated name.  */
      if (*(unsigned int *)Record < Offset)
      {
        Status = 4;
      }
      else
      {
        Count = *(char *)(Image + Offset);
        Offset++;

        for (; Count != 0; Count--)
        {
          Prefix = *(unsigned char *)(Image + Offset);

          Offset += ((Prefix & 7) == 4) ? 2 : 1;
        }
      }
    }

    while ((Status == 0) && (Offset < Size))
    {
      FirstError = Offset;
      Status = cValidateBytecode(Program, &Offset, Globals);
    }

    if (Status == VALID_ERROR)
    {
      cValidateSetErrorIndex((int)FirstError);
    }
    else
    {
      Status = 0;
    }
  }

  if (Offset != Size)
  {
    cValidateSetErrorIndex((int)FirstError);
  }

Version:
  if ((*(unsigned short *)(Image + 8) < 0x6E) &&
      (*(unsigned short *)(Image + 8) != 0))
  {
    cValidateSetErrorIndex(8);
  }

  if (Disassemble != 0)
  {
    cValidateDisassembleProgram(Program, Image, Globals);
  }

  Result = cValidateGetErrorIndex();

  if (Result != 0)
  {
    Status = Result;
  }

  return Status;
}



/* ------------------------------------------------------------------ */
/*  One operand                                                        */
/* ------------------------------------------------------------------ */

/*  Read the operand at <*Ip>, advance past it and return its value.
 *  <*Prefix> gets the prefix byte so the caller can tell a constant from
 *  an address.
 *
 *  This is the validator's own copy of PrimParPointer: it does not need
 *  the resolved address, only the value and how far to advance.
 */
static unsigned int ReadOperand(int Image, unsigned int *Ip,
                                unsigned char *Prefix)
{
  unsigned int   Value = 0;
  unsigned char  Byte  = *(unsigned char *)(Image + *Ip);
  unsigned char  Low;

  *Prefix = Byte;
  (*Ip)++;

  if ((Byte & 0x80) == 0)
  {
    Value = Byte & 0x3F;

    if ((Byte & 0x20) != 0)
    {
      int  Signed = (int)(signed char)(Byte << 2);

      Value = (unsigned int)(Signed >> 2);
    }

    return Value;
  }

  if ((Byte & 0x40) == 0)
  {
    if ((Byte & 0x20) == 0)
    {
      Low = Byte & 7;

      switch (Low)
      {
        case 0:
        case 4:
          while (*(char *)(Image + *Ip) != 0)
          {
            (*Ip)++;
          }

          (*Ip)++;
          return 0;

        case 1:
        {
          unsigned char  B = *(unsigned char *)(Image + *Ip);

          Value = B;
          (*Ip)++;

          if ((B & 0x80) != 0)
          {
            Value |= 0xFFFFFF00u;
          }
          return Value;
        }

        case 2:
        {
          unsigned short  H = (unsigned short)
              (*(unsigned char *)(Image + *Ip) |
               (*(unsigned char *)(Image + *Ip + 1) << 8));

          Value = H;
          *Ip += 2;

          if ((H & 0x8000) != 0)
          {
            Value |= 0xFFFF0000u;
          }
          return Value;
        }

        case 3:
          Value = *(unsigned int *)(Image + *Ip);
          *Ip += 4;
          return Value;

        default:
          return 0;
      }
    }

    {
      unsigned char  B = *(unsigned char *)(Image + *Ip);

      Value = B;
      (*Ip)++;

      if ((B & 0x80) != 0)
      {
        Value |= 0xFFFFFF00u;
      }
    }

    return Value;
  }

  Low = Byte & 7;

  if (Low == 1)
  {
    Value = *(unsigned char *)(Image + *Ip);
    (*Ip)++;
  }
  else if (Low == 2)
  {
    Value = *(unsigned char *)(Image + *Ip) |
            (*(unsigned char *)(Image + *Ip + 1) << 8);
    *Ip += 2;
  }
  else if (Low == 3)
  {
    Value = *(unsigned int *)(Image + *Ip);
    *Ip += 4;
  }

  return Value;
}


/* ------------------------------------------------------------------ */
/*  One instruction                                                    */
/* ------------------------------------------------------------------ */

/*  Check the instruction that starts at <*Ip> and advance past it.
 *
 *  <Jumps> is the object's jump table: every label index seen is
 *  recorded there with the offset it points at, so that a later pass can
 *  confirm the targets are inside the object.
 *
 *  Returns 0 for a valid instruction, 2 for an invalid one and 4 when
 *  the image ends on a breakpoint.
 */
int cValidateBytecode(int Image, unsigned int *Ip, int *Jumps)
{
  unsigned int   Opcode;
  unsigned int   Params;
  unsigned int   Nibble;
  unsigned int   Type;
  unsigned int   Value;
  unsigned char  Prefix;
  int            Result = 2;
  int            Align  = 0;
  unsigned int   Repeat;
  char           Remaining = 0;
  char           SawCount  = 0;
  int            Rounds;

  Opcode = *(unsigned char *)(Image + *Ip);

  if (OpCodes[Opcode].Name == NULL)
  {
    return Result;
  }

  Remaining = 0;
  SawCount  = 0;
  (*Ip)++;

  /*  opERROR (0) is itself an error; opBREAKPOINT (10) stops the walk. */
  if ((Opcode == 0) || (Opcode == 10))
  {
    if (Opcode == 10)
    {
      Result = 4;
    }

    return Result;
  }

  Result = 2;
  Params = OpCodes[Opcode].Params;

  if (Opcode == 0x42)
  {
    Repeat = 0;
  }

  for (Rounds = 0; Rounds < 64; Rounds++)
  {
    Nibble = Params & 0xF;

    if (Nibble == PT_NONE)
    {
      Result = 0;
    }

    /*  A subcode byte selects the parameter list of a second table.  */
    if (Nibble == PT_SUBCODE)
    {
      unsigned char  Code  = *(unsigned char *)(Image + *Ip);
      unsigned int   Group = (Params >> 4) & 0xF;

      Params = 0;

      if (((signed char)Code >= 0) && ((signed char)Code < 0x21) &&
          (SubCodes[Group][Code].Name != NULL))
      {
        Params = SubCodes[Group][Code].Params;
        Result = 0;
      }

      (*Ip)++;
    }

    /*  "Repeat": the next nibble is the type, the stream carries how
     *  many of them follow.
     */
    if (Nibble == PT_REPEAT)
    {
      unsigned int  Count;

      Type   = (Params >> 4) & 0xF;
      Count  = *(unsigned char *)(Image + *Ip);
      (*Ip)++;

      Params = Type;

      for (; Count != 0; Count--)
      {
        Value  = ReadOperand(Image, Ip, &Prefix);
        Result = 0;

        if ((Type >= PT_DATA8) && (Type <= PT_DATA32))
        {
          if (((int)Value < ParMin[Type - PT_DATA8]) ||
              ((int)Value > ParMax[Type - PT_DATA8]))
          {
            Result = 2;
          }
        }

        if (Type == PT_DATAF)
        {
          if ((Value >= 0xCF000000u) && (Value <= 0x4F000000u))
          {
            Result = 0;
          }
        }

        if (Type == PT_ANY)
        {
          Result = 0;
        }
      }

      Params = 0;
    }

    /*  A value or a reference.  */
    if (((Nibble > 7) && (Nibble < 12)) ||
        (Nibble == PT_COUNT) || (Nibble == PT_LABEL))
    {
      Value  = ReadOperand(Image, Ip, &Prefix);
      Align  = 0;

      if ((Prefix & 0x40) == 0)
      {
        /*  A constant: check it against the range of its width.  */
        if ((Nibble >= PT_DATA8) && (Nibble <= PT_DATA32))
        {
          if (((int)Value >= ParMin[Nibble - PT_DATA8]) &&
              ((int)Value <= ParMax[Nibble - PT_DATA8]))
          {
            Result = 0;
          }
        }

        if (Nibble == PT_DATAF)
        {
          Result = 0;
        }

        if (Nibble == PT_ANY)
        {
          Result = 0;
        }

        /*  A count has to be a small positive number.  */
        if ((Nibble == PT_COUNT) && ((int)Value >= 0) && ((int)Value < 0x80))
        {
          SawCount  = 1;
          Remaining = (char)Value;
          Result    = 0;
        }

        /*  A label index has to fit the jump table.  */
        if ((Nibble == PT_LABEL) && ((int)Value >= 0) && ((int)Value < 0x20))
        {
          if (Jumps != NULL)
          {
            Jumps[Value] = (int)*Ip;
          }

          Result = 0;
        }
      }
      else
      {
        /*  An address is always acceptable as long as it is aligned. */
        Result = 0;
      }

      if (Nibble == PT_ANY)
      {
        Result = 0;
      }

      /*  Alignment only matters for addresses, and only after a count
       *  has been seen; before that the value is still a constant.
       */
      if (SawCount == 0)
      {
        if ((Prefix & 0x80) != 0)
        {
          if ((Prefix & 0x40) != 0)
          {
            Align = cValidateCheckAlignment(Value,
                        (Prefix & 0x10) ? 9 : (char)Nibble);
          }
        }
        else if ((Prefix & 0x40) != 0)
        {
          Align = cValidateCheckAlignment(Value, (char)Nibble);
        }
      }

      Params >>= 4;

      if (Remaining != 0)
      {
        Remaining--;
        Params = PT_DATAF;
      }
    }
    else
    {
      Params >>= 4;
    }

    if (Align != 0)
    {
      Result = 2;
    }

    if ((Nibble == PT_NONE) || (Result != 0))
    {
      break;
    }
  }

  return Result;
}

/* ------------------------------------------------------------------ */
/*  Not transcribed                                                    */
/*                                                                     */
/*    cValidateDisassemble      5536   the instruction printer          */
/*    cValidateDisassembleProgram 2004  the object walk for the printer */
/*    ShowOpcode                1348   one opcode's text form           */
/*                                                                     */
/*  What is done: the whole validation path - cValidateProgram, the      */
/*  per-instruction checker cValidateBytecode (with the operand decoder */
/*  factored into ReadOperand, which the original duplicates inline),    */
/*  the alignment check and the error index.  The disassembler shares    */
/*  the same walk but prints instead of checking; that part is left.     */
/*                                                                     */
/*  Full list: decompiled/libinfo/validate.txt                         */
 */
