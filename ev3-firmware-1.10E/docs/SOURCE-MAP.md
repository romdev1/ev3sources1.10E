# Сверка с официальным исходником LEGO

Официальный код прошивки опубликован: `lego-mindstorms-ev3-firmware-source-code.bz2`
и зеркало `github.com/mindboards/ev3sources`. Дерево совпадает с путями из
`.d`-файлов, которые остались в образе (`/home/vagrant/projects/lms2012/...`).

**Версия официального дерева — bytecode 1.04** (`BYTECODE_VERSION 1.04` в
`bytecodes.h`). В образе — **1.10E** (версия в заголовке программы `0x6E` = 110).
Это разные версии, поэтому копировать исходник целиком нельзя.

## Что добавили в 1.10E: MakeCode

Главное отличие — поддержка MakeCode. Она целиком живёт в **`sys/uf2d`**
(14 771 байт) и в официальном дереве **отсутствует**: каталога `uf2d` там нет
вообще.

Что внутри:

| что | как выглядит |
|---|---|
| UF2-загрузчик | `UF2 Bootloader v0.1.0 F`, `Model: Mindstorms EV3`, `Board-ID: LEGO-EV3-v0` |
| страница для браузера | `index.html` с `location.replace("https://makecode.com/lego")` |
| файлы на «флешке» | `info_uf2.txt`, расширение `.uf2` |
| виртуальный FAT16 | папки `Projects`, `SD Card`, `USB Stick`, `Temporary Logs`, `Permanent Logs` |
| транспорт | NBD-сервер на `/dev/nbd0` |

Связка видна в `sys/init`:

```sh
${PWD}/uf2d&
insmod ${PWD}/mod/d_usbdev.ko `cat .../UsbInfo.dat` file=/dev/nbd0
```

То есть `uf2d` поднимает NBD-устройство, `d_usbdev` отдаёт его хосту как
USB-накопитель, а на накопителе лежит `index.html`, который уводит браузер
на MakeCode. Дальше MakeCode кладёт `.uf2` на эту «флешку».

**Правило: `uf2d` не трогать.** Он восстановлен из самого образа 1.10E и
официальному исходнику 1.04 не соответствует ничем.

## Что ещё изменилось между 1.04 и 1.10E

Сравнение списков символов (бинарник 1.10E против исходника 1.04).
«+N» — появилось в 1.10E, «−N» — было в 1.04 и убрано.

| модуль | + | − | что именно |
|---|---:|---:|---|
| `libc_ui` | 13 | 5 | **добавлены виджеты**: `cUiBrowser`, `cUiKeyboard`, `cUiQuestion`, `cUiIconQuestion`, `cUiDrawBar`, `cUiGraphSetup/Sample/Draw`, `cUiTextbox` и три `cUiTextbox*`. Убраны `cUiCheckPower`, `cUiInitTemp`, `cUiExitTemp` |
| `libc_com` | 69 | 12 | **переписан daisy chain**: `Daisy*` (счётчики, указатели слоёв, датчиков, буферы), `bacmp`/`bacpy` из Bluetooth-стека, `cComSystemReplyError` |
| `d_uart` | 51 | 31 | **переписан PRU**: `pru_load`, `pru_run`, `pru_enable/disable`, `pru_ram_read/write_data*`, `arm_to_pru_intr_init` |
| `d_usbdev` | 59 | 10 | **composite-gadget**: `composite_setup/bind/unbind`, `do_read/write`, `do_mode_sense`, `bulk_in/out_complete` |
| `libc_input` | 2 | 5 | `cInputChangeTypeData`, `cInputInsertTypeDataFile` |
| `libc_memory` | 1 | 3 | `cMemoryFree` (в 1.04 был `cMemoryMalloc`) |
| `d_power` | 5 | 2 | `Device1Ioctl`, `InitGpio`, `SetGpio` |
| `d_analog`, `d_bt`, `d_iic`, `d_pwm`, `d_sound`, `d_ui`, `d_usbhost` | 2–6 | 2–6 | в основном **переименование**: `Device1Init` → `init_module`, `Device1Exit` → `cleanup_module` |
| `libc_output`, `libc_sound` | 0 | 2 | только убраны аксессоры `getOutputInstance`/`setOutputInstance` — сам код тот же |
| `lms2012` | 0 | 0 | **набор функций не изменился** |

Убраны во всех модулях одинаково: `getXInstance` / `setXInstance` — в 1.04
это были отдельные функции, в 1.10E обращение к инстансу встроено.

## Сверка раскладки: всё подтвердилось

Официальный `lms2012.h` даёт настоящие структуры. Каждое смещение, которое
я выводил из декомпиляции, совпало:

| смещение | поле в `GLOBALS` |
|---:|---|
| 0x0000 | `NonVol` (громкость, минуты сна) |
| 0x0002 | `FirstProgram[MAX_FILENAME_SIZE]` |
| 0x0079 | `PrintBuffer[PRINTBUFFERSIZE+1]` |
| 0x011A | `TerminalEnabled` |
| 0x011E | `ProgramId` |
| 0x0120 | `Program[0]` |
| 0x0684 | `InstrCnt` |
| 0x0688 | `pImage` |
| 0x068C | `pGlobal` |
| 0x0690 | `pObjHead` |
| 0x0694 | `pObjList` |
| 0x0698 | `ObjectIp` |
| 0x069C | `ObjectLocal` |
| 0x06A0 | `Objects` |
| 0x06A2 | `ObjectId` |
| 0x06A4 | `ObjIpSave` |
| 0x06B0 | `DispatchStatusSave` |
| 0x06C0 | `Debug` |
| 0x06C2 | `Test` |
| 0x06C4 | `RefCount` |
| 0x06CC | `OldTime1` |
| 0x06D0 | `OldTime2` |
| 0x06D4 | `NewTime` |
| 0x06D8 | `DispatchStatus` |
| 0x06DC | `Priority` |
| 0x06E0 | `Value` |
| 0x06E4 | `Handle` |
| 0x06E8 | `Errors[8]` |
| 0x0708 | `ErrorIn` |
| 0x0709 | `ErrorOut` |
| 0x0718 | `SdcardSize` |
| 0x071C | `SdcardFree` |
| 0x0720 | `SdcardTimer` |
| 0x0724 | `SdcardOk` |

Структура `PRG` (0x114 байт), тоже совпала:

| смещение | поле |
|---:|---|
| +0x00 | `InstrCnt` |
| +0x04 | `InstrTime` |
| +0x08 | `StartTime` |
| +0x0C | `RunTime` |
| +0x10 | `pImage` |
| +0x14 | `pData` |
| +0x18 | `pGlobal` |
| +0x1C | `pObjHead` |
| +0x20 | `pObjList` |
| +0x24 | `ObjectIp` |
| +0x28 | `ObjectLocal` |
| +0x2C | `Objects` |
| +0x2E | `ObjectId` |
| +0x30 | `Status` |
| +0x34 | `StatusChange` |
| +0x38 | `Result` |
| +0x3C | `Brkp[4]` (по 8 байт) |
| **+0x5C** | **`Label[32]`** |
| далее | `Debug`, `Name[]` |

`+0x5C` — это тот самый `0x17C`, который в декомпиляции выглядел как
`0x1A17C`: `0x120 + 0x5C = 0x17C`, а `0x1A000` была несвёрнутой GOT-базой.
`cValidateProgram` получает именно таблицу меток.

## Статусы: значения были верны, имена — нет

Официальный `OBJSTAT` (`bytecodes.h`):

```c
RUNNING = 0x0010,   // выполняется
WAITING = 0x0020,   // ждёт последнего срабатывания
STOPPED = 0x0040,   // остановлен или ещё не запускался
HALTED  = 0x0080,   // приостановлен, идёт вызов
```

Один и тот же перечислитель служит и объектам, и программам. В
`reconstructed/lms2012.c` имена приведены к официальным; значения не
менялись, потому что были выведены верно.

Отсюда же понятно странное место в `ProgramEnd`: там пишется `STOPPED`
(0x40), а не «RUNNING», как можно решить по названию.

## Как заменять: правило

1. **`uf2d` — никогда.** Его нет в исходнике 1.04, он и есть MakeCode.
2. **`lms2012`, `validate`, `bytecodes`** — набор функций не изменился,
   раскладка подтверждена, поэтому официальный текст применим. Это
   первоочередная замена: VM станет дословной.
3. **`libc_output`, `libc_sound`** — отличаются только удалёнными
   аксессорами, код тот же; применимо.
4. **`libc_ui`** — 13 виджетов добавлены в 1.10E. Заменять только те
   функции, что есть в обеих версиях; `cUiBrowser`, `cUiKeyboard`,
   `cUiTextbox*`, `cUiGraph*`, `cUiQuestion`, `cUiDrawBar` брать из
   образа.
5. **`libc_com`** — daisy chain переписан. Из исходника брать только
   `cCom*` и I2C, `Daisy*` — из образа.
6. **`d_uart`, `d_usbdev`** — переписаны (PRU и composite-gadget).
   Сверять пофункционально.
7. **Остальные `d_*`** — разница сводится к переименованию
   `Device1Init` → `init_module`; применимо почти целиком.

## Проверка перед заменой

Для каждой функции: сравнить размер в бинарнике 1.10E
(`decompiled/libinfo/*.txt`, `decompiled/modinfo/*.txt`) с тем, что даёт
официальный исходник. Совпал набор символов модуля — модуль не менялся.
Разошёлся — смотреть пофункционально.
