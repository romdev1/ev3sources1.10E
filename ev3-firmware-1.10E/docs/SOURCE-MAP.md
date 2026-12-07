# Сверка с официальным исходником LEGO

Официальный код прошивки опубликован: `lego-mindstorms-ev3-firmware-source-code.bz2`
и зеркало `github.com/mindboards/ev3sources`. Дерево совпадает с путями из
`.d`-файлов, которые остались в образе (`/home/vagrant/projects/lms2012/...`).

**Версия официального дерева — bytecode 1.04** (`BYTECODE_VERSION 1.04` в
`bytecodes.h`). В образе — **1.10E** (версия в заголовке программы `0x6E` = 110).

## Итог сверки: изменилось почти ничего

Поиск по **всему дереву** (34 455 файлов `.c`/`.h`, включая ядро и
прошивку PRU) показал: из 523 функций, которые есть в бинарниках 1.10E,
в официальном коде отсутствуют **около 17**. Остальное — официальный код,
просто разложенный по другим файлам.

| модуль | функций в бинарнике | есть в дереве | восстанавливать |
|---|---:|---:|---:|
| `lms2012` | 84 | 84 | 0 |
| `libc_ui` | 97 | 97 | 0 |
| `libc_com` | 372 | 368 | 4 |
| `libc_input` | 56 | 54 | 2 |
| `libc_memory` | 59 | 58 | 1 |
| `d_uart` | 114 | 108 | 6 |
| `d_usbdev` | 99 | 95 | 4 |
| остальные `d_*` | 133 | 133 | 0 |

Проверка: `tools/verify_original.py` (по модулям) и
`tools/find_in_tree.py` (по всему дереву).

## Что добавили в 1.10E: MakeCode

Главное отличие — поддержка MakeCode. Она целиком живёт в **`sys/uf2d`**
(14 771 байт) и в официальном дереве **отсутствует**: каталога `uf2d`
там нет вообще.

| что | как выглядит |
|---|---|
| UF2-загрузчик | `UF2 Bootloader v0.1.0 F`, `Model: Mindstorms EV3`, `Board-ID: LEGO-EV3-v0` |
| страница для браузера | `index.html` с `location.replace("https://makecode.com/lego")` |
| файлы на «флешке» | `info_uf2.txt`, расширение `.uf2` |
| виртуальный FAT16 | `Projects`, `SD Card`, `USB Stick`, `Temporary Logs`, `Permanent Logs` |
| транспорт | NBD-сервер на `/dev/nbd0` |

Связка видна в `sys/init`:

```sh
${PWD}/uf2d&
insmod ${PWD}/mod/d_usbdev.ko `cat .../UsbInfo.dat` file=/dev/nbd0
```

`uf2d` поднимает NBD-устройство, `d_usbdev` отдаёт его хосту как
USB-накопитель, а на накопителе лежит `index.html`, который уводит браузер
на MakeCode. Дальше MakeCode кладёт `.uf2` на эту «флешку».

В официальном `sys/init` (1.04) нет ни `uf2d`, ни `file=/dev/nbd0`, а в
`d_usbdev` 1.04 нет параметра `file` — он появился в 1.10E
(`parm=file:names of backing files or devices`).

**Правило: `uf2d` не трогать.**

## Где «новые» функции на самом деле

Два модуля выглядели переписанными, пока не стало ясно, что они линкуют
файлы из других каталогов дерева:

* **`d_uart`** — 51 «новая» функция это прошивка PRU из
  `d_uart/Linuxmod_AM1808/pru-firmware-05-31-2011-1423-v3.0/`
  (`suart_api.c`, `lego_ti_omapl_pru_suart.c`).
* **`d_usbdev`** — 59 «новых» функций это gadget-стек ядра из
  `extra/linux-03.20.00.13/drivers/usb/gadget/` (`composite.c`,
  `f_mass_storage.c`, `storage_common.c`, `epautoconf.c`).

Оба каталога скопированы в `original/`.

## Что действительно изменилось

Сравнение по таблицам символов, без учёта переименований:

| изменение | где |
|---|---|
| добавлены `new_bat_temp`… нет, наоборот: **удалены** `cUiInitTemp`, `cUiCheckPower`, `cUiExitTemp` | `libc_ui` |
| удалены `getXInstance` / `setXInstance` (обращение к инстансу встроено) | все библиотеки |
| `cMemoryMalloc` → `cMemoryFree` | `libc_memory` |
| добавлены `cInputChangeTypeData`, `cInputInsertTypeDataFile` | `libc_input` |
| добавлены `cWiFiClearAll`, `cWiFiClearConnectFlags`, `cWiFiTransmitBeacon`, `cComSystemReplyError` | `libc_com` |
| `Device1Init`/`Device1Exit` → `init_module`/`cleanup_module` | все `d_*` |
| добавлен параметр `file=` для NBD | `d_usbdev` |
| добавлены `fsg_show_active`, `fsg_store_active`, `isActive` | `d_usbdev` |
| добавлены `pru_ram_read_data`, `pru_ram_write_data`, `pru_softuart_read/write/setbaud/setdatabits` | `d_uart` |
| **`uf2d` целиком** | MakeCode |

## Сверка раскладки: всё подтвердилось

Официальный `lms2012.h` даёт настоящие структуры. Каждое смещение,
выведенное из декомпиляции, совпало:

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

Структура `PRG` (0x114 байт):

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

Один и тот же перечислитель служит и объектам, и программам.

## Что дала сверка `lms2012` по тексту

Дамп Ghidra для `lms2012` был сделан **из объектного файла
`lms2012.o`**, а не из слинкованного бинарника: адрес `0x10784`
раскладывается как `0x10000 + (0x7b8 - 0x34)`, где `0x7b8` — смещение
функции в `.o`, а `0x34` — начало `.text`. В объектнике межмодульные
ссылки не разрешены, поэтому декомпилятор показал их как безымянные
константы:

| в декомпиляции | на самом деле |
|---|---|
| `0x1A17C` | `Program[].Label[]` (смещение `0x17C`) |
| `DAT_00023b53` | `UiInstance.ButtonState[IDX_BACK_BUTTON]`, бит `BUTTON_LONGPRESS` |
| `DAT_00023b87` | `UiInstance.Warning`, бит `WARNING_DSPSTAT` |
| `DAT_00023b8a` | `UiInstance.UiUpdate` |

Из этого вышли три настоящие ошибки в моей `ExecuteByteCode`, все
исправлены по официальному тексту:

1. **Результат читался до цикла, а не после.** `Result` — это статус,
   который оставил последний опкод; читать его нужно после выхода.
2. **Не выставлялся начальный `Priority = 1`.** Без него первый проход
   вообще не начинается.
3. **Условие выхода — не отладочный флаг, а долгое нажатие кнопки
   Back.**

И две в `mSchedCtrl`:

4. **Пропущена проверка вытеснения аналоговым драйвером.** Внутренний
   цикл крутится, пока `Priority` не ноль **и**
   `Analog.PreemptMilliSeconds < 2`.
5. **Флаг предупреждения пишется в `UiInstance.Warning`,** а не в
   собственную переменную модуля.

Ещё: `SetUiUpdate` пишет `UiInstance.UiUpdate` (смещение `0x7486`), а не
`ButtonState` — в декомпиляции эти байты стояли рядом.

## Как заменять: правило

1. **`uf2d` — никогда.** Его нет в исходнике, он и есть MakeCode.
2. **Всё остальное — из `original/`.** Набор функций совпадает с
   бинарниками 1.10E (см. таблицу выше).
3. **17 функций, которых нет в дереве,** берутся из `reconstructed/`.
   Список — в `original/README.md`.

## Проверка перед сборкой

```
python tools/check_all.py            # всё сразу, один итог
```

`check_all.py` запускает обязательные проверки (`syntax`, `lint`,
`check_braces`, `check_packets`, `check_uart`, `check_makecode`,
`coverage`, `verify_mods`) и печатает одну строку на каждую. Он же
показывает `verify_original.py` как справочную: её ненулевой код
ожидаем, это модули, где 1.10E добавила функции, которых нет в
официальном тексте.

По отдельности те же проверки:

```
python tools/verify_original.py      # набор функций по модулям
python tools/check_makecode.py --rootfs    # MakeCode на месте
python tools/check_braces.py         # реконструкции сбалансированы
python tools/lint.py                 # дубликаты, вызовы в никуда, static
python tools/syntax.py               # полный разбор C (pycparser)
python tools/coverage.py             # каждая функция где-то есть
python tools/verify_mods.py          # образ отличается только правками
```

`verify_original.py` возвращает 1 при расхождении, `check_makecode.py` —
если пропал хоть один из восьми признаков MakeCode.

`syntax.py` — единственная проверка, которая читает исходник как C, а не
считает символы. Компилятора под рукой нет, поэтому разбор делает
`pycparser`: комментарии и строки вырезаются настоящим сканером, а
неизвестные типы ядра (`ktime_t`, `loff_t`, `irqreturn_t`, `fd_set`,
`bool`) подставляются как `typedef int` по тому, где имя стоит в
объявлении. Всё остальное разбирается по-настоящему.

Первым же прогоном она нашла то, что не видели скобочные проверки:

* семь файлов кончались лишним ` */` — незакрытой половиной комментария;
* в шапке `d_usbdev.c` строка `fsg_*/usb_*` закрывала комментарий
  посередине фразы, и весь остаток шапки становился кодом;
* в `libc_memory.c` тип `HANDLE_HEADER` совпадал по имени с макросом
  размера `0x0C` — после подстановки получалось `} 0x0C;`; тип
  переименован в `MEMORY_HEADER`;
* в `d_analog.c` тип вывода назывался `OUTPUT_STATE`, а объявлен как
  `OutputPortT`;
* `lms2012.c` начинался с BOM.

Все пять — настоящие ошибки компиляции, а не придирки.
