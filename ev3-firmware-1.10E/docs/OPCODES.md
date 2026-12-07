# LMS2012 bytecode: полный справочник инструкций

Восстановлено из `validate.o` (массивы `OpCodes` и `SubCodes`),
сверено с таблицей диспетчеризации `PrimDispatchTabel` из `lms2012.o`.

## Структура

```c
typedef struct
{
  unsigned int  Params;   /* nibble-упакованные типы параметров */
  char         *Name;     /* "op..."                            */
} OPCODE;

OPCODE  OpCodes[256];           /* по одному на опкод          */
OPCODE  SubCodes[17][33];      /* подкоды, группа из ниббла   */
char   *ParTypeNames[4] = { "DATA8", "DATA16", "DATA32", "DATAF" };
int     ParMin[3] = { -127, -32767, -2147483647 };
int     ParMax[3] = {  127,  32767,  2147483647 };
```

Ниббл `1` первым в `Params` означает «есть подкоды», следующий
ниббл — номер группы в `SubCodes`. Нибблы `0x28..0x2B` — глобальные
переменные (локальные это `0x08..0x0B`).

## Как параметр закодирован в потоке

Таблица выше говорит, *какого типа* параметр у инструкции. А вот как он
лежит в байткоде — это решает `PrimParPointer` из `lms2012`
(восстановлен в `reconstructed/lms2012.c`). Первый байт параметра —
префикс:

**Бит 7 сброшен — значение прямо в префиксе, байт один:**

```
0b0PPnnnnn    nnnnn — значение 0..31; если бит 5 стоит,
              значение знаковое -16..15
0b01PPnnnn    nnnn — смещение; бит 5 выбирает базу:
              сброшен = данные программы, стоит = данные объекта
```

**Бит 7 установлен — значение лежит отдельно, дальше адрес:**

```
бит 6 сброшен, бит 5 сброшен — константа:
    0b10000nnn + 1 байт    signed  8
    0b10001nnn + 2 байта   signed 16
    0b10010nnn + 2 байта   unsigned 16
    0b10011nnn + 4 байта   signed 32
    младшие 3 бита 0 или 4 — строка с NUL на конце

бит 6 сброшен, бит 5 стоит — «маленькая константа» как индекс:
    следующий байт — значение; если оно 1..31, результат —
    адрес переменной программы

бит 6 стоит — ссылка:
    младшие 3 бита дают ширину смещения (1, 2 или 3 -> 1, 2, 4 байта),
    бит 5 выбирает базу: сброшен = программа, стоит = объект
```

Два бита применяются после разбора, в любом случае:

* **бит 4** — параметр является хэндлом: возвращается указатель на
  полезную нагрузку хэндла (через таблицу хэндлов), а номер хэндла
  запоминается для вызывающего;
* **бит 3** — параметр косвенный: слово по вычисленному адресу само
  является значением.

### Перемещаемость образа

В ветке «маленькая константа как индекс» `PrimParPointer` возвращает не
абсолютный адрес переменной, а **смещение относительно указателя
инструкции**:

```c
Value = *(int *)(VMInstance + (Program * 0x45 + Index + 0x5E) * 4 + 4)
      + (ProgData - Ip);
```

То есть ни одна ссылка на переменную внутри образа не хранится
абсолютной — поэтому скомпилированный `.rbf` можно загрузить по любому
адресу. Это же объясняет, почему `cValidateProgram` проверяет только
границы и выравнивание, но не адреса.

## Опкоды

| опкод | имя | параметры |
|---|---|---|
| `0x00` | `opERROR` | — |
| `0x01` | `opNOP` | — |
| `0x02` | `opPROGRAM_STOP` | DATA16 |
| `0x03` | `opPROGRAM_START` | DATA16, DATA32, DATA32, DATA8 |
| `0x04` | `opOBJECT_STOP` | DATA16 |
| `0x05` | `opOBJECT_START` | DATA16 |
| `0x06` | `opOBJECT_TRIG` | DATA16 |
| `0x07` | `opOBJECT_WAIT` | DATA16 |
| `0x08` | `opRETURN` | — |
| `0x09` | `opCALL` | DATA16, CONST16 |
| `0x0A` | `opOBJECT_END` | — |
| `0x0B` | `opSLEEP` | — |
| `0x0C` | `opPROGRAM_INFO` | DATA8, CONST8, LABEL8 |
| `0x0D` | `opLABEL` | CONST32 |
| `0x0E` | `opPROBE` | DATA16, DATA16, DATA32, DATA32 |
| `0x0F` | `opDO` | DATA16, DATA32, DATA32 |
| `0x10` | `opADD8` | DATA8, DATA8, DATA8 |
| `0x11` | `opADD16` | DATA16, DATA16, DATA16 |
| `0x12` | `opADD32` | DATA32, DATA32, DATA32 |
| `0x13` | `opADDF` | DATAF, DATAF, DATAF |
| `0x14` | `opSUB8` | DATA8, DATA8, DATA8 |
| `0x15` | `opSUB16` | DATA16, DATA16, DATA16 |
| `0x16` | `opSUB32` | DATA32, DATA32, DATA32 |
| `0x17` | `opSUBF` | DATAF, DATAF, DATAF |
| `0x18` | `opMUL8` | DATA8, DATA8, DATA8 |
| `0x19` | `opMUL16` | DATA16, DATA16, DATA16 |
| `0x1A` | `opMUL32` | DATA32, DATA32, DATA32 |
| `0x1B` | `opMULF` | DATAF, DATAF, DATAF |
| `0x1C` | `opDIV8` | DATA8, DATA8, DATA8 |
| `0x1D` | `opDIV16` | DATA16, DATA16, DATA16 |
| `0x1E` | `opDIV32` | DATA32, DATA32, DATA32 |
| `0x1F` | `opDIVF` | DATAF, DATAF, DATAF |
| `0x20` | `opOR8` | DATA8, DATA8, DATA8 |
| `0x21` | `opOR16` | DATA16, DATA16, DATA16 |
| `0x22` | `opOR32` | DATA32, DATA32, DATA32 |
| `0x24` | `opAND8` | DATA8, DATA8, DATA8 |
| `0x25` | `opAND16` | DATA16, DATA16, DATA16 |
| `0x26` | `opAND32` | DATA32, DATA32, DATA32 |
| `0x28` | `opXOR8` | DATA8, DATA8, DATA8 |
| `0x29` | `opXOR16` | DATA16, DATA16, DATA16 |
| `0x2A` | `opXOR32` | DATA32, DATA32, DATA32 |
| `0x2C` | `opRL8` | DATA8, DATA8, DATA8 |
| `0x2D` | `opRL16` | DATA16, DATA16, DATA16 |
| `0x2E` | `opRL32` | DATA32, DATA32, DATA32 |
| `0x2F` | `opINIT_BYTES` | DATA8, DATA32, CHAR, DATA8 |
| `0x30` | `opMOVE8_8` | DATA8, DATA8 |
| `0x31` | `opMOVE8_16` | DATA8, DATA16 |
| `0x32` | `opMOVE8_32` | DATA8, DATA32 |
| `0x33` | `opMOVE8_F` | DATA8, DATAF |
| `0x34` | `opMOVE16_8` | DATA16, DATA8 |
| `0x35` | `opMOVE16_16` | DATA16, DATA16 |
| `0x36` | `opMOVE16_32` | DATA16, DATA32 |
| `0x37` | `opMOVE16_F` | DATA16, DATAF |
| `0x38` | `opMOVE32_8` | DATA32, DATA8 |
| `0x39` | `opMOVE32_16` | DATA32, DATA16 |
| `0x3A` | `opMOVE32_32` | DATA32, DATA32 |
| `0x3B` | `opMOVE32_F` | DATA32, DATAF |
| `0x3C` | `opMOVEF_8` | DATAF, DATA8 |
| `0x3D` | `opMOVEF_16` | DATAF, DATA16 |
| `0x3E` | `opMOVEF_32` | DATAF, DATA32 |
| `0x3F` | `opMOVEF_F` | DATAF, DATAF |
| `0x40` | `opJR` | DATA32 |
| `0x41` | `opJR_FALSE` | DATA8, DATA32 |
| `0x42` | `opJR_TRUE` | DATA8, DATA32 |
| `0x43` | `opJR_NAN` | DATAF, DATA32 |
| `0x44` | `opCP_LT8` | DATA8, DATA8, DATA8 |
| `0x45` | `opCP_LT16` | DATA16, DATA16, DATA8 |
| `0x46` | `opCP_LT32` | DATA32, DATA32, DATA8 |
| `0x47` | `opCP_LTF` | DATAF, DATAF, DATA8 |
| `0x48` | `opCP_GT8` | DATA8, DATA8, DATA8 |
| `0x49` | `opCP_GT16` | DATA16, DATA16, DATA8 |
| `0x4A` | `opCP_GT32` | DATA32, DATA32, DATA8 |
| `0x4B` | `opCP_GTF` | DATAF, DATAF, DATA8 |
| `0x4C` | `opCP_EQ8` | DATA8, DATA8, DATA8 |
| `0x4D` | `opCP_EQ16` | DATA16, DATA16, DATA8 |
| `0x4E` | `opCP_EQ32` | DATA32, DATA32, DATA8 |
| `0x4F` | `opCP_EQF` | DATAF, DATAF, DATA8 |
| `0x50` | `opCP_NEQ8` | DATA8, DATA8, DATA8 |
| `0x51` | `opCP_NEQ16` | DATA16, DATA16, DATA8 |
| `0x52` | `opCP_NEQ32` | DATA32, DATA32, DATA8 |
| `0x53` | `opCP_NEQF` | DATAF, DATAF, DATA8 |
| `0x54` | `opCP_LTEQ8` | DATA8, DATA8, DATA8 |
| `0x55` | `opCP_LTEQ16` | DATA16, DATA16, DATA8 |
| `0x56` | `opCP_LTEQ32` | DATA32, DATA32, DATA8 |
| `0x57` | `opCP_LTEQF` | DATAF, DATAF, DATA8 |
| `0x58` | `opCP_GTEQ8` | DATA8, DATA8, DATA8 |
| `0x59` | `opCP_GTEQ16` | DATA16, DATA16, DATA8 |
| `0x5A` | `opCP_GTEQ32` | DATA32, DATA32, DATA8 |
| `0x5B` | `opCP_GTEQF` | DATAF, DATAF, DATA8 |
| `0x5C` | `opSELECT8` | DATA8, DATA8, DATA8, DATA8 |
| `0x5D` | `opSELECT16` | DATA8, DATA16, DATA16, DATA16 |
| `0x5E` | `opSELECT32` | DATA8, DATA32, DATA32, DATA32 |
| `0x5F` | `opSELECTF` | DATA8, DATAF, DATAF, DATAF |
| `0x60` | `opSYSTEM` | DATA8, DATA32 |
| `0x61` | `opPORT_CNV_OUTPUT` | DATA32, DATA8, DATA8, DATA8 |
| `0x62` | `opPORT_CNV_INPUT` | DATA32, DATA8, DATA8 |
| `0x63` | `opNOTE_TO_FREQ` | DATA8, DATA16 |
| `0x64` | `opJR_LT8` | DATA8, DATA8, DATA32 |
| `0x65` | `opJR_LT16` | DATA16, DATA16, DATA32 |
| `0x66` | `opJR_LT32` | DATA32, DATA32, DATA32 |
| `0x67` | `opJR_LTF` | DATAF, DATAF, DATA32 |
| `0x68` | `opJR_GT8` | DATA8, DATA8, DATA32 |
| `0x69` | `opJR_GT16` | DATA16, DATA16, DATA32 |
| `0x6A` | `opJR_GT32` | DATA32, DATA32, DATA32 |
| `0x6B` | `opJR_GTF` | DATAF, DATAF, DATA32 |
| `0x6C` | `opJR_EQ8` | DATA8, DATA8, DATA32 |
| `0x6D` | `opJR_EQ16` | DATA16, DATA16, DATA32 |
| `0x6E` | `opJR_EQ32` | DATA32, DATA32, DATA32 |
| `0x6F` | `opJR_EQF` | DATAF, DATAF, DATA32 |
| `0x70` | `opJR_NEQ8` | DATA8, DATA8, DATA32 |
| `0x71` | `opJR_NEQ16` | DATA16, DATA16, DATA32 |
| `0x72` | `opJR_NEQ32` | DATA32, DATA32, DATA32 |
| `0x73` | `opJR_NEQF` | DATAF, DATAF, DATA32 |
| `0x74` | `opJR_LTEQ8` | DATA8, DATA8, DATA32 |
| `0x75` | `opJR_LTEQ16` | DATA16, DATA16, DATA32 |
| `0x76` | `opJR_LTEQ32` | DATA32, DATA32, DATA32 |
| `0x77` | `opJR_LTEQF` | DATAF, DATAF, DATA32 |
| `0x78` | `opJR_GTEQ8` | DATA8, DATA8, DATA32 |
| `0x79` | `opJR_GTEQ16` | DATA16, DATA16, DATA32 |
| `0x7A` | `opJR_GTEQ32` | DATA32, DATA32, DATA32 |
| `0x7B` | `opJR_GTEQF` | DATAF, DATAF, DATA32 |
| `0x7C` | `opINFO` | DATA8, CONST8, LABEL16 |
| `0x7D` | `opSTRINGS` | DATA8, CONST8, LABEL32 |
| `0x7E` | `opMEMORY_WRITE` | DATA16, DATA16, DATA32, DATA32, DATA8 |
| `0x7F` | `opMEMORY_READ` | DATA16, DATA16, DATA32, DATA32, DATA8 |
| `0x80` | `opUI_FLUSH` | — |
| `0x81` | `opUI_READ` | DATA8, CONST8 |
| `0x82` | `opUI_WRITE` | DATA8, CONST8, CONST8 |
| `0x83` | `opUI_BUTTON` | DATA8, CONST8, CONST32 |
| `0x84` | `opUI_DRAW` | DATA8, CONST8, CONST16 |
| `0x85` | `opTIMER_WAIT` | DATA32, DATA32 |
| `0x86` | `opTIMER_READY` | DATA32 |
| `0x87` | `opTIMER_READ` | DATA32 |
| `0x88` | `opBP0` | — |
| `0x89` | `opBP1` | — |
| `0x8A` | `opBP2` | — |
| `0x8B` | `opBP3` | — |
| `0x8C` | `opBP_SET` | DATA16, DATA8, DATA32 |
| `0x8D` | `opMATH` | DATA8, CONST8, PD |
| `0x8E` | `opRANDOM` | DATA16, DATA16, DATA16 |
| `0x8F` | `opTIMER_READ_US` | DATA32 |
| `0x90` | `opKEEP_ALIVE` | DATA8 |
| `0x91` | `opCOM_READ` | DATA8, CONST8, DATA8 |
| `0x92` | `opCOM_WRITE` | DATA8, CONST8, DATA16 |
| `0x94` | `opSOUND` | DATA8, CONST8, DATA32 |
| `0x95` | `opSOUND_TEST` | DATA8 |
| `0x96` | `opSOUND_READY` | — |
| `0x97` | `opINPUT_SAMPLE` | DATA32, DATA16, DATA16, DATA8, DATA8, DATA8, DATA8, DATAF |
| `0x98` | `opINPUT_DEVICE_LIST` | DATA8, DATA8, DATA8 |
| `0x99` | `opINPUT_DEVICE` | DATA8, CONST8, DATAF |
| `0x9A` | `opINPUT_READ` | DATA8, DATA8, DATA8, DATA8, DATA8 |
| `0x9B` | `opINPUT_TEST` | DATA8, DATA8, DATA8 |
| `0x9C` | `opINPUT_READY` | DATA8, DATA8 |
| `0x9D` | `opINPUT_READSI` | DATA8, DATA8, DATA8, DATA8, DATAF |
| `0x9E` | `opINPUT_READEXT` | DATA8, DATA8, DATA8, DATA8, DATA8, CONST16 |
| `0x9F` | `opINPUT_WRITE` | DATA8, DATA8, DATA8, DATA8 |
| `0xA1` | `opOUTPUT_SET_TYPE` | DATA8, DATA8, DATA8 |
| `0xA2` | `opOUTPUT_RESET` | DATA8, DATA8 |
| `0xA3` | `opOUTPUT_STOP` | DATA8, DATA8, DATA8 |
| `0xA4` | `opOUTPUT_POWER` | DATA8, DATA8, DATA8 |
| `0xA5` | `opOUTPUT_SPEED` | DATA8, DATA8, DATA8 |
| `0xA6` | `opOUTPUT_START` | DATA8, DATA8 |
| `0xA7` | `opOUTPUT_POLARITY` | DATA8, DATA8, DATA8 |
| `0xA8` | `opOUTPUT_READ` | DATA8, DATA8, DATA8, DATA32 |
| `0xA9` | `opOUTPUT_TEST` | DATA8, DATA8, DATA8 |
| `0xAA` | `opOUTPUT_READY` | DATA8, DATA8 |
| `0xAC` | `opOUTPUT_STEP_POWER` | DATA8, DATA8, DATA8, DATA32, DATA32, DATA32, DATA8 |
| `0xAD` | `opOUTPUT_TIME_POWER` | DATA8, DATA8, DATA8, DATA32, DATA32, DATA32, DATA8 |
| `0xAE` | `opOUTPUT_STEP_SPEED` | DATA8, DATA8, DATA8, DATA32, DATA32, DATA32, DATA8 |
| `0xAF` | `opOUTPUT_TIME_SPEED` | DATA8, DATA8, DATA8, DATA32, DATA32, DATA32, DATA8 |
| `0xB0` | `opOUTPUT_STEP_SYNC` | DATA8, DATA8, DATA8, DATA16, DATA32, DATA8 |
| `0xB1` | `opOUTPUT_TIME_SYNC` | DATA8, DATA8, DATA8, DATA16, DATA32, DATA8 |
| `0xB2` | `opOUTPUT_CLR_COUNT` | DATA8, DATA8 |
| `0xB3` | `opOUTPUT_GET_COUNT` | DATA8, DATA8, DATA32 |
| `0xB4` | `opOUTPUT_PRG_STOP` | — |
| `0xC0` | `opFILE` | DATA8, CONST8, CHAR |
| `0xC1` | `opARRAY` | DATA8, CONST8, PC |
| `0xC2` | `opARRAY_WRITE` | DATA16, DATA32, PF |
| `0xC3` | `opARRAY_READ` | DATA16, DATA32, PF |
| `0xC4` | `opARRAY_APPEND` | DATA16, PF |
| `0xC5` | `opMEMORY_USAGE` | DATA32, DATA32 |
| `0xC6` | `opFILENAME` | DATA8, CONST8, PC |
| `0xC8` | `opREAD8` | DATA8, DATA8, DATA8 |
| `0xC9` | `opREAD16` | DATA16, DATA8, DATA16 |
| `0xCA` | `opREAD32` | DATA32, DATA8, DATA32 |
| `0xCB` | `opREADF` | DATAF, DATA8, DATAF |
| `0xCC` | `opWRITE8` | DATA8, DATA8, DATA8 |
| `0xCD` | `opWRITE16` | DATA16, DATA8, DATA16 |
| `0xCE` | `opWRITE32` | DATA32, DATA8, DATA32 |
| `0xCF` | `opWRITEF` | DATAF, DATA8, DATAF |
| `0xD0` | `opCOM_READY` | DATA8, DATA8 |
| `0xD1` | `opCOM_READDATA` | DATA8, DATA8, DATA16, DATA8 |
| `0xD2` | `opCOM_WRITEDATA` | DATA8, DATA8, DATA16, DATA8 |
| `0xD3` | `opCOM_GET` | DATA8, CONST8, PE |
| `0xD4` | `opCOM_SET` | DATA8, CONST8, PF |
| `0xD5` | `opCOM_TEST` | DATA8, DATA8, DATA8 |
| `0xD6` | `opCOM_REMOVE` | DATA8, DATA8 |
| `0xD7` | `opCOM_WRITEFILE` | DATA8, DATA8, DATA8, DATA8 |
| `0xD8` | `opMAILBOX_OPEN` | DATA8, DATA8, DATA8, DATA8, DATA8 |
| `0xD9` | `opMAILBOX_WRITE` | DATA8, DATA8, DATA8, DATA8, CONST16 |
| `0xDA` | `opMAILBOX_READ` | DATA8, DATA8, CONST16 |
| `0xDB` | `opMAILBOX_TEST` | DATA8, DATA8 |
| `0xDC` | `opMAILBOX_READY` | DATA8 |
| `0xDD` | `opMAILBOX_CLOSE` | DATA8 |
| `0xFF` | `opTST` | DATA8, CONST8, LABEL16 |

## Подкоды

### Группа 0

| # | имя | параметры |
|---|---|---|
| 1 | `GET_VBATT` | DATAF |
| 2 | `GET_IBATT` | DATAF |
| 3 | `GET_OS_VERS` | DATA8, DATA8 |
| 4 | `GET_EVENT` | DATA8 |
| 5 | `GET_TBATT` | DATAF |
| 6 | `GET_IINT` | DATAF |
| 7 | `GET_IMOTOR` | DATAF |
| 8 | `GET_STRING` | DATA8, DATA8 |
| 9 | `GET_HW_VERS` | DATA8, DATA8 |
| 10 | `GET_FW_VERS` | DATA8, DATA8 |
| 11 | `GET_FW_BUILD` | DATA8, DATA8 |
| 12 | `GET_OS_BUILD` | DATA8, DATA8 |
| 13 | `GET_ADDRESS` | DATA32 |
| 14 | `GET_CODE` | DATA32, DATA32, DATA32, DATA8 |
| 15 | `KEY` | DATA8 |
| 16 | `GET_SHUTDOWN` | DATA8 |
| 17 | `GET_WARNING` | DATA8 |
| 18 | `GET_LBATT` | DATA8 |
| 21 | `TEXTBOX_READ` | DATA8, DATA32, DATA8, DATA8, DATA16, DATA8 |
| 26 | `GET_VERSION` | DATA8, DATA8 |
| 27 | `GET_IP` | DATA8, DATA8 |
| 30 | `GET_SDCARD` | DATA8, DATA32, DATA32 |
| 31 | `GET_USBSTICK` | DATA8, DATA32, DATA32 |

### Группа 1

| # | имя | параметры |
|---|---|---|
| 1 | `WRITE_FLUSH` | — |
| 2 | `FLOATVALUE` | DATAF, DATA8, DATA8 |
| 3 | `STAMP` | DATA8 |
| 8 | `PUT_STRING` | DATA8 |
| 9 | `VALUE8` | DATA8 |
| 10 | `VALUE16` | DATA16 |
| 11 | `VALUE32` | DATA32 |
| 12 | `VALUEF` | DATAF |
| 14 | `CODE` | DATA8, DATA32 |
| 15 | `DOWNLOAD_END` | — |
| 16 | `SCREEN_BLOCK` | DATA8 |
| 17 | `ALLOW_PULSE` | DATA8 |
| 18 | `SET_PULSE` | DATA8 |
| 21 | `TEXTBOX_APPEND` | DATA8, DATA32, DATA8, DATA8 |
| 22 | `SET_BUSY` | DATA8 |
| 24 | `SET_TESTPIN` | DATA8 |
| 25 | `INIT_RUN` | — |
| 26 | `UPDATE_RUN` | — |
| 27 | `LED` | DATA8 |
| 29 | `POWER` | DATA8 |
| 30 | `GRAPH_SAMPLE` | — |
| 31 | `TERMINAL` | DATA8 |

### Группа 2

| # | имя | параметры |
|---|---|---|
| 0 | `UPDATE` | — |
| 1 | `CLEAN` | — |
| 2 | `PIXEL` | DATA8, DATA16, DATA16 |
| 3 | `LINE` | DATA8, DATA16, DATA16, DATA16, DATA16 |
| 4 | `CIRCLE` | DATA8, DATA16, DATA16, DATA16 |
| 5 | `TEXT` | DATA8, DATA16, DATA16, DATA8 |
| 6 | `ICON` | DATA8, DATA16, DATA16, DATA8, DATA8 |
| 7 | `PICTURE` | DATA8, DATA16, DATA16, DATA32 |
| 8 | `VALUE` | DATA8, DATA16, DATA16, DATAF, DATA8, DATA8 |
| 9 | `FILLRECT` | DATA8, DATA16, DATA16, DATA16, DATA16 |
| 10 | `RECT` | DATA8, DATA16, DATA16, DATA16, DATA16 |
| 11 | `NOTIFICATION` | DATA8, DATA16, DATA16, DATA8, DATA8, DATA8, DATA8, DATA8 |
| 12 | `QUESTION` | DATA8, DATA16, DATA16, DATA8, DATA8, DATA8, DATA8, DATA8 |
| 13 | `KEYBOARD` | DATA8, DATA16, DATA16, DATA8, DATA8, DATA8, DATA8, DATA8 |
| 14 | `BROWSE` | DATA8, DATA16, DATA16, DATA16, DATA16, DATA8, DATA8, DATA8 |
| 15 | `VERTBAR` | DATA8, DATA16, DATA16, DATA16, DATA16, DATA16, DATA16, DATA16 |
| 16 | `INVERSERECT` | DATA16, DATA16, DATA16, DATA16 |
| 17 | `SELECT_FONT` | DATA8 |
| 18 | `TOPLINE` | DATA8 |
| 19 | `FILLWINDOW` | DATA8, DATA16, DATA16 |
| 20 | `SCROLL` | DATA16 |
| 21 | `DOTLINE` | DATA8, DATA16, DATA16, DATA16, DATA16, DATA16, DATA16 |
| 22 | `VIEW_VALUE` | DATA8, DATA16, DATA16, DATAF, DATA8, DATA8 |
| 23 | `VIEW_UNIT` | DATA8, DATA16, DATA16, DATAF, DATA8, DATA8, DATA8, DATA8 |
| 24 | `FILLCIRCLE` | DATA8, DATA16, DATA16, DATA16 |
| 25 | `STORE` | DATA8 |
| 26 | `RESTORE` | DATA8 |
| 27 | `ICON_QUESTION` | DATA8, DATA16, DATA16, DATA8, DATA32 |
| 28 | `BMPFILE` | DATA8, DATA16, DATA16, DATA8 |
| 29 | `POPUP` | DATA8 |
| 30 | `GRAPH_SETUP` | DATA16, DATA16, DATA16, DATA16, DATA8, DATA16, DATA16, DATA16 |
| 31 | `GRAPH_DRAW` | DATA8, DATAF, DATAF, DATAF, DATAF |
| 32 | `TEXTBOX` | DATA16, DATA16, DATA16, DATA16, DATA8, DATA32, DATA8, DATA8 |

### Группа 3

| # | имя | параметры |
|---|---|---|
| 1 | `SHORTPRESS` | DATA8, DATA8 |
| 2 | `LONGPRESS` | DATA8, DATA8 |
| 3 | `WAIT_FOR_PRESS` | — |
| 4 | `FLUSH` | — |
| 5 | `PRESS` | DATA8 |
| 6 | `RELEASE` | DATA8 |
| 7 | `GET_HORZ` | DATA16 |
| 8 | `GET_VERT` | DATA16 |
| 9 | `PRESSED` | DATA8, DATA8 |
| 10 | `SET_BACK_BLOCK` | DATA8 |
| 11 | `GET_BACK_BLOCK` | DATA8 |
| 12 | `TESTSHORTPRESS` | DATA8, DATA8 |
| 13 | `TESTLONGPRESS` | DATA8, DATA8 |
| 14 | `GET_BUMBED` | DATA8, DATA8 |
| 15 | `GET_CLICK` | DATA8 |

### Группа 4

| # | имя | параметры |
|---|---|---|
| 0 | `OPEN_APPEND` | DATA8, DATA16 |
| 1 | `OPEN_READ` | DATA8, DATA16, DATA32 |
| 2 | `OPEN_WRITE` | DATA8, DATA16 |
| 3 | `READ_VALUE` | DATA16, DATA8, DATAF |
| 4 | `WRITE_VALUE` | DATA16, DATA8, DATAF, DATA8, DATA8 |
| 5 | `READ_TEXT` | DATA16, DATA8, DATA16, DATA8 |
| 6 | `WRITE_TEXT` | DATA16, DATA8, DATA8 |
| 7 | `CLOSE` | DATA16 |
| 8 | `LOAD_IMAGE` | DATA16, DATA8, DATA32, DATA32 |
| 9 | `GET_HANDLE` | DATA8, DATA16, DATA8 |
| 10 | `MAKE_FOLDER` | DATA8, DATA8 |
| 11 | `GET_POOL` | DATA32, DATA16, DATA32 |
| 12 | `SET_LOG_SYNC_TIME` | DATA32, DATA32 |
| 13 | `GET_FOLDERS` | DATA8, DATA8 |
| 14 | `GET_LOG_SYNC_TIME` | DATA32, DATA32 |
| 15 | `GET_SUBFOLDER_NAME` | DATA8, DATA8, DATA8, DATA8 |
| 16 | `WRITE_LOG` | DATA16, DATA32, DATA8, DATAF |
| 17 | `CLOSE_LOG` | DATA16, DATA8 |
| 18 | `GET_IMAGE` | DATA8, DATA16, DATA8, DATA32 |
| 19 | `GET_ITEM` | DATA8, DATA8, DATA8 |
| 20 | `GET_CACHE_FILES` | DATA8 |
| 21 | `PUT_CACHE_FILE` | DATA8 |
| 22 | `GET_CACHE_FILE` | DATA8, DATA8, DATA8 |
| 23 | `DEL_CACHE_FILE` | DATA8 |
| 24 | `DEL_SUBFOLDER` | DATA8, DATA8 |
| 25 | `GET_LOG_NAME` | DATA8, DATA8 |
| 27 | `OPEN_LOG` | DATA8, DATA32, DATA32, DATA32, DATA32, DATA32, DATA8, DATA16 |
| 28 | `READ_BYTES` | DATA16, DATA16, DATA8 |
| 29 | `WRITE_BYTES` | DATA16, DATA16, DATA8 |
| 30 | `REMOVE` | DATA8 |
| 31 | `MOVE` | DATA8, DATA8 |

### Группа 5

| # | имя | параметры |
|---|---|---|
| 0 | `OBJ_STOP` | DATA16, DATA16 |
| 4 | `OBJ_START` | DATA16, DATA16 |
| 22 | `GET_STATUS` | DATA16, DATA8 |
| 23 | `GET_SPEED` | DATA16, DATA32 |
| 24 | `GET_PRGRESULT` | DATA16, DATA8 |
| 25 | `SET_INSTR` | DATA16 |

### Группа 6

| # | имя | параметры |
|---|---|---|
| 1 | `SET_ERROR` | DATA8 |
| 2 | `GET_ERROR` | DATA8 |
| 3 | `ERRORTEXT` | DATA8, DATA8, DATA8 |
| 4 | `GET_VOLUME` | DATA8 |
| 5 | `SET_VOLUME` | DATA8 |
| 6 | `GET_MINUTES` | DATA8 |
| 7 | `SET_MINUTES` | DATA8 |
| 10 | `TST_OPEN` | — |
| 11 | `TST_CLOSE` | — |
| 12 | `TST_READ_PINS` | DATA8, DATA8, DATA8 |
| 13 | `TST_WRITE_PINS` | DATA8, DATA8, DATA8 |
| 14 | `TST_READ_ADC` | DATA8, DATA16 |
| 15 | `TST_WRITE_UART` | DATA8, DATA8, DATA8 |
| 16 | `TST_READ_UART` | DATA8, DATA8, DATA8 |
| 17 | `TST_ENABLE_UART` | DATA32 |
| 18 | `TST_DISABLE_UART` | — |
| 19 | `TST_ACCU_SWITCH` | DATA8 |
| 20 | `TST_BOOT_MODE2` | — |
| 21 | `TST_POLL_MODE2` | DATA8 |
| 22 | `TST_CLOSE_MODE2` | — |
| 23 | `TST_RAM_CHECK` | DATA8 |

### Группа 7

| # | имя | параметры |
|---|---|---|
| 1 | `GET_SIZE` | DATA8, DATA16 |
| 2 | `ADD` | DATA8, DATA8, DATA8 |
| 3 | `COMPARE` | DATA8, DATA8, DATA8 |
| 5 | `DUPLICATE` | DATA8, DATA8 |
| 6 | `VALUE_TO_STRING` | DATAF, DATA8, DATA8, DATA8 |
| 7 | `STRING_TO_VALUE` | DATA8, DATAF |
| 8 | `STRIP` | DATA8, DATA8 |
| 9 | `NUMBER_TO_STRING` | DATA16, DATA8, DATA8 |
| 10 | `SUB` | DATA8, DATA8, DATA8 |
| 11 | `VALUE_FORMATTED` | DATAF, DATA8, DATA8, DATA8 |
| 12 | `NUMBER_FORMATTED` | DATA32, DATA8, DATA8, DATA8 |

### Группа 8

| # | имя | параметры |
|---|---|---|
| 14 | `COMMAND` | DATA32, DATA32, DATA32, DATA8 |

### Группа 9

| # | имя | параметры |
|---|---|---|
| 14 | `REPLY` | DATA32, DATA32, DATA8 |

### Группа 10

| # | имя | параметры |
|---|---|---|
| 0 | `BREAK` | — |
| 1 | `TONE` | DATA8, DATA16, DATA16 |
| 2 | `PLAY` | DATA8, PC |
| 3 | `REPEAT` | DATA8, PC |
| 4 | `SERVICE` | — |

### Группа 11

| # | имя | параметры |
|---|---|---|
| 1 | `INSERT_TYPE` | DATA8, DATA8, DATA8 |
| 2 | `GET_FORMAT` | DATA8, DATA8, DATA8, DATA8, DATA8, DATA8 |
| 3 | `CAL_MINMAX` | DATA8, DATA8, DATA32, DATA32 |
| 4 | `CAL_DEFAULT` | DATA8, DATA8 |
| 5 | `GET_TYPEMODE` | DATA8, DATA8, DATA8, DATA8 |
| 6 | `GET_SYMBOL` | DATA8, DATA8, DATA8, DATA8 |
| 7 | `CAL_MIN` | DATA8, DATA8, DATA32 |
| 8 | `CAL_MAX` | DATA8, DATA8, DATA32 |
| 9 | `SETUP` | DATA8, DATA8, DATA8, DATA16, DATA8, DATA8, DATA8, DATA8 |
| 10 | `CLR_ALL` | DATA8 |
| 11 | `GET_RAW` | DATA8, DATA8, DATA32 |
| 12 | `GET_CONNECTION` | DATA8, DATA8, DATA8 |
| 13 | `STOP_ALL` | DATA8 |
| 14 | `SET_TYPEMODE` | DATA8, DATA8, DATA8, DATA8, DATA8 |
| 15 | `READY_IIC` | DATA8, DATA8, DATA8, DATA8, DATA8, DATA8, DATA8 |
| 21 | `GET_NAME` | DATA8, DATA8, DATA8, DATA8 |
| 22 | `GET_MODENAME` | DATA8, DATA8, DATA8, DATA8, DATA8 |
| 23 | `SET_RAW` | DATA8, DATA8, DATA8, DATA32 |
| 24 | `GET_FIGURES` | DATA8, DATA8, DATA8, DATA8 |
| 25 | `GET_CHANGES` | DATA8, DATA8, DATAF |
| 26 | `CLR_CHANGES` | DATA8, DATA8 |
| 27 | `READY_PCT` | DATA8, DATA8, DATA8, DATA8, CONST16 |
| 28 | `READY_RAW` | DATA8, DATA8, DATA8, DATA8, CONST16 |
| 29 | `READY_SI` | DATA8, DATA8, DATA8, DATA8, CONST16 |
| 30 | `GET_MINMAX` | DATA8, DATA8, DATAF, DATAF |
| 31 | `GET_BUMPS` | DATA8, DATA8, DATAF |

### Группа 12

| # | имя | параметры |
|---|---|---|
| 0 | `DELETE` | DATA16 |
| 1 | `CREATE8` | DATA32, DATA16 |
| 2 | `CREATE16` | DATA32, DATA16 |
| 3 | `CREATE32` | DATA32, DATA16 |
| 4 | `CREATEF` | DATA32, DATA16 |
| 5 | `RESIZE` | DATA16, DATA32 |
| 6 | `FILL` | DATA16, PF |
| 7 | `COPY` | DATA16, DATA16 |
| 8 | `INIT8` | DATA16, DATA32, DATA32, CHAR, DATA8 |
| 9 | `INIT16` | DATA16, DATA32, DATA32, CHAR, DATA16 |
| 10 | `INIT32` | DATA16, DATA32, DATA32, CHAR, DATA32 |
| 11 | `INITF` | DATA16, DATA32, DATA32, CHAR, DATAF |
| 12 | `SIZE` | DATA16, DATA32 |
| 13 | `READ_CONTENT` | DATA16, DATA16, DATA32, DATA32, DATA8 |
| 14 | `WRITE_CONTENT` | DATA16, DATA16, DATA32, DATA32, DATA8 |
| 15 | `READ_SIZE` | DATA16, DATA16, DATA32 |
| 16 | `EXIST` | DATA8, DATA8 |
| 17 | `TOTALSIZE` | DATA8, DATA32, DATA32 |
| 18 | `SPLIT` | DATA8, DATA8, DATA8, DATA8, DATA8 |
| 19 | `MERGE` | DATA8, DATA8, DATA8, DATA8, DATA8 |
| 20 | `CHECK` | DATA8, DATA8 |
| 21 | `PACK` | DATA8 |
| 22 | `UNPACK` | DATA8 |
| 23 | `GET_FOLDERNAME` | DATA8, DATA8 |

### Группа 13

| # | имя | параметры |
|---|---|---|
| 1 | `EXP` | DATAF, DATAF |
| 2 | `MOD` | DATAF, DATAF, DATAF |
| 3 | `FLOOR` | DATAF, DATAF |
| 4 | `CEIL` | DATAF, DATAF |
| 5 | `ROUND` | DATAF, DATAF |
| 6 | `ABS` | DATAF, DATAF |
| 7 | `NEGATE` | DATAF, DATAF |
| 8 | `SQRT` | DATAF, DATAF |
| 9 | `LOG` | DATAF, DATAF |
| 10 | `LN` | DATAF, DATAF |
| 11 | `SIN` | DATAF, DATAF |
| 12 | `COS` | DATAF, DATAF |
| 13 | `TAN` | DATAF, DATAF |
| 14 | `ASIN` | DATAF, DATAF |
| 15 | `ACOS` | DATAF, DATAF |
| 16 | `ATAN` | DATAF, DATAF |
| 17 | `MOD8` | DATA8, DATA8, DATA8 |
| 18 | `MOD16` | DATA16, DATA16, DATA16 |
| 19 | `MOD32` | DATA32, DATA32, DATA32 |
| 20 | `POW` | DATAF, DATAF, DATAF |
| 21 | `TRUNC` | DATAF, DATA8, DATAF |

### Группа 14

| # | имя | параметры |
|---|---|---|
| 1 | `GET_ON_OFF` | DATA8, DATA8 |
| 2 | `GET_VISIBLE` | DATA8, DATA8 |
| 4 | `GET_RESULT` | DATA8, DATA8, DATA8 |
| 5 | `GET_PIN` | DATA8, DATA8, DATA8, DATA8 |
| 8 | `SEARCH_ITEMS` | DATA8, DATA8 |
| 9 | `SEARCH_ITEM` | DATA8, DATA8, DATA8, DATA8, DATA8, DATA8, DATA8, DATA8 |
| 10 | `FAVOUR_ITEMS` | DATA8, DATA8 |
| 11 | `FAVOUR_ITEM` | DATA8, DATA8, DATA8, DATA8, DATA8, DATA8, DATA8 |
| 12 | `GET_ID` | DATA8, DATA8, DATA8 |
| 13 | `GET_BRICKNAME` | DATA8, DATA8 |
| 14 | `GET_NETWORK` | DATA8, DATA8, DATA8, DATA8, DATA8 |
| 15 | `GET_PRESENT` | DATA8, DATA8 |
| 16 | `GET_ENCRYPT` | DATA8, DATA8, DATA8 |
| 17 | `CONNEC_ITEMS` | DATA8, DATA8 |
| 18 | `CONNEC_ITEM` | DATA8, DATA8, DATA8, DATA8, DATA8 |
| 19 | `GET_INCOMING` | DATA8, DATA8, DATA8, DATA8 |
| 20 | `GET_MODE2` | DATA8, DATA8 |

### Группа 15

| # | имя | параметры |
|---|---|---|
| 1 | `SET_ON_OFF` | DATA8, DATA8 |
| 2 | `SET_VISIBLE` | DATA8, DATA8 |
| 3 | `SET_SEARCH` | DATA8, DATA8 |
| 5 | `SET_PIN` | DATA8, DATA8, DATA8 |
| 6 | `SET_PASSKEY` | DATA8, DATA8 |
| 7 | `SET_CONNECTION` | DATA8, DATA8, DATA8 |
| 8 | `SET_BRICKNAME` | DATA8 |
| 9 | `SET_MOVEUP` | DATA8, DATA8 |
| 10 | `SET_MOVEDOWN` | DATA8, DATA8 |
| 11 | `SET_ENCRYPT` | DATA8, DATA8, DATA8 |
| 12 | `SET_SSID` | DATA8, DATA8 |
| 13 | `SET_MODE2` | DATA8, DATA8 |

### Группа 16

| # | имя | параметры |
|---|---|---|
