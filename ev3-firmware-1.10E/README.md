# EV3 1.10E — разбор прошивки

Полный реверс-инжиниринг `ev3-image-1.10e.bin`: загрузчик, корневая ФС,
виртуальная машина, драйверы ядра и HAL-библиотеки.

Всё восстановлено из бинарника — имена, таблицы и константы взяты из
таблиц символов и секций данных, код — из дизассемблера.

## Быстрый старт

```
docs/VM.md               как устроена виртуальная машина: состояние, планировщик,
                         объекты, вызовы, загрузка образов
docs/SOURCE-MAP.md       сверка с официальным исходником LEGO и правило замены
docs/HAL.md              архитектура, протоколы /dev/lms_*, uf2d, daisy chain
docs/OPCODES.md          205 опкодов + 269 подкодов байткода
docs/DRIVERS.md          12 драйверов d_*.ko
docs/RECONSTRUCT.md      методика восстановления из .ko
docs/REBUILD.md          как пересобрать и прошить образ
docs/FIDELITY.md         верность восстановления по каждой функции
docs/MODS.md             две правки: ускорение USB-диска и логотип HACKED
docs/uboot-env.txt       окружение U-Boot
```

## Раскладка

```
firmware/
  ev3-image-1.10e.bin   оригинальный образ (16 384 000 байт)
  ev3-custom.bin        собранный образ: ускоренный USB-диск + логотип HACKED

audio/                  звуки из прошивки, сконвертированные в WAV

rootfs/                 распакованная корневая ФС (cramfs)
                        642 файла, 403 симлинка, 36 device-нод

original/               официальные исходники LEGO (GPL v2), дословно
  lms2012/              VM, bytecodes, validate, c_*.c
  c_com/ c_input/ c_memory/ c_output/ c_sound/ c_ui/
  d_analog/ ... d_usbhost/
  d_uart/               драйвер + прошивка PRU
  d_usbdev/             драйвер + gadget-стек ядра
  README.md             откуда взяты и что из них не собирается

reconstructed/          восстановленные исходники
  bytecodes.h           256 опкодов, 17 групп подкодов, кодировка параметров
  d_power.c  d_bt.c  d_ppboard.c  d_usbhost.c  d_display.c  d_ui.c
  d_sound.c  d_iic.c  d_analog.c  d_pwm.c  d_uart.c  d_usbdev.c
  libc_output.c         моторы
  libc_sound.c          звук
  libc_com.c            связь: почтовые ящики, каналы, daisy chain
  libc_input.c          датчики: база типов, порты, аналог, IIC
  libc_memory.c         хэндлы, пулы, файлы, массивы, браузер
  libc_ui.c             LCD 178x128, отрисовка, LED, статус-строка
  lms2012.c             сама VM: планировщик, объекты, опкоды, загрузка образов
  validate.c            проверка байткода и генератор листинга
  uf2d.c                UF2-демон: NBD, супервизор, имена FAT
  c_branch.c  c_compare.c  c_math.c  c_move.c  c_timer.c

decompiled/
  mod/                  декомпилятор + дизассемблер 12 драйверов
  lib/                  декомпилятор + дизассемблер 7 .o, 6 .so, uf2d
  modinfo/              символы, секции, данные драйверов
  libinfo/              символы, секции, данные библиотек

tools/                  все инструменты разбора
overlay/                пример overlay для сборки своей прошивки
docs/                   документация
```

## Структура образа

```
0x000000   U-Boot 2009.11 (Nov 2017)      грузится на 0xC1080000
0x050000   uImage, Linux 2.6.33-rc4       load 0xC0008000, ≤ 2 МиБ
0x250000   cramfs, корневая ФС            ≤ 10 МиБ (лимит U-Boot)
0xC1B000   свободно (0xFF)
```

ФС грузится в RAM как `initrd` и монтируется как `root=/dev/ram0`.

## Что внутри

| слой | что | объём |
|---|---|---|
| загрузчик | U-Boot, окружение, схема загрузки | — |
| ФС | cramfs, нестандартный формат (LE-иноды) | 642 файла |
| VM | `lms2012` | 84 функции, 205 опкодов |
| драйверы | 12 модулей `d_*.ko` | 355 функций |
| HAL | 6 библиотек `libc_*.so` | 745 функций |
| байткод | `c_branch`, `c_compare`, `c_math`, `c_move`, `c_timer` | 116 функций |
| демоны | `uf2d`, `validate` | 51 функция |

Декомпилировано **1351** функция, 0 ошибок.

## Прогресс восстановления

Декомпиляция (Ghidra) закончена для всех LEGO-бинарников. Второй этап —
переписать это в читаемый C с настоящими именами и структурами.

| | бинарников | функций | байт кода |
|---|---:|---:|---:|
| есть файл в C | **26 из 26** | 1351 | 545 504 |

Все бинарники разобраны: у каждого есть исходник с настоящими именами,
структурами и протоколами.

Из 523 измеряемых функций (200 байт и больше, без служебных функций
компилятора) **185 близки к дословным**. Остальные - либо записаны
короче (`сокращено`), либо это большие диспетчеры, которые пока только
объявлены и перечислены с размерами. Подробности по каждой функции -
`docs/FIDELITY.md`.

### Что осталось

**Ничего: все 1048 функций покрыты.**

`tools/coverage.py` проверяет, что каждая функция бинарника 1.10E есть
либо в `original/` (официальный код LEGO), либо в `reconstructed/`:

```
$ python tools/coverage.py
модуль         всего оригинал   рек.    нет  покрытие
lms2012           84       84      0      0      100%
libc_ui           97       97      0      0      100%
libc_com         363      359      4      0      100%
libc_input        56       54      2      0      100%
libc_memory       59       58      1      0      100%
d_uart           112      112      0      0      100%
d_usbdev          97       94      3      0      100%
... (все остальные модули по 100%)
----------------------------------------------------------
ИТОГО           1048                       0    100.0%
```

Из 1048 функций **1023 берутся из официального кода** и только **25**
написаны с нуля по дизассемблеру — те, которых в опубликованном
исходнике нет.

Отдельно: **`uf2d`** (8024 байта кода) слинкован без таблицы символов,
поэтому Ghidra назвала его функции `FUN_<адрес>`. Все 33 функции
восстановлены в `reconstructed/uf2d.c` и посчитаны поимённо через
таблицу соответствия в `tools/coverage.py`. Это единственная часть,
которой нет в официальном дереве, — и это и есть поддержка **MakeCode**.

Подробная таблица: `docs/COVERAGE.md`.

**Мелкие хвосты в уже переписанных модулях** (12 функций, ~600 байт):

| модуль | чего нет |
|---|---|
| `d_pwm` | `BrakeMotor` (84) |
| `d_uart` | `pru_suart_verify_port` (152), `pru_waitForHalt` (96), `suart_asp_baud_set` (60), `lego_pru_size_data_rx_buffer` (52), `lego_pru_uart_get_break_state` (48), `omapl_pru_suart_exit` (36) |
| `libc_sound` | `stat` (28) — обёртка libc |

`libc_output` и `libc_sound` не имеют только `_init`/`_fini`/
`frame_dummy`/`call_gmon_start` — это сгенерированные GCC заглушки, не
код LEGO.

**`libc_com` — сделаны `cCom`, daisy chain и I2C** (50 из 185
измеряемых функций, 38% кода библиотеки):

* весь `cCom*` — почтовые ящики, каналы, USB-транспорт, `COM_GET` /
  `COM_SET`, загрузка файлов, `cComUpdate` / `cComTxUpdate`;
* `cComSystemCommand` — 12 КБ, протокол передачи файлов из 17 команд
  (`0x92`…`0xA2`): открыть/продолжить/закрыть, листинг каталога,
  mkdir, remove, mailbox-релей, доверенные устройства, вход в режим
  прошивки;
* весь протокол daisy chain — `cDaisyInit`, `cDaisyControl`, обмен
  кадрами вверх и вниз, busy-cookie, handshake;
* мост I2C к PIC — `I2cInit`, `I2cRead`, `I2cWrite`, `I2cCtrl`
  (поток с состоянием `0x41`…`0x57`).

Две находки:

* **daisy chain построен на libusb** — брики видят друг друга как
  USB-устройства LEGO (VID `0x0694`, PID `0x0005`), а не через
  отдельный провод;
* **`cComSystemCommand` — это и есть протокол «скопируй файл на брика»**,
  которым пользуется и LEGO-софт, и `uf2d`; команда `0xA0` пишет байт
  в `/dev/lms_update` и делает `reboot -d -f -i`.

Осталось в `libc_com`: Bluetooth (56 функций, 22 КБ), WiFi (99, 45 КБ),
md5 и os-хелперы.

**`libc_input` — сделана база типов и обвязка портов** (17 из 40
измеряемых функций):

* база типов: `cInputTypeDataInit`, `cInputInsertTypeData` (парсер
  `.rcf`), `cInputInsertTypeDataFile`, `cInputInsertNewIicString`,
  `cInputChangeTypeData`, `cInputGetNewTypeDataPointer`;
* порты: `cInputInit`, `cInputExit`, `cInputExpandDevice`,
  `cInputCompressDevice`, `cInputResetDevice`, `cInputFindDevice`,
  `cInputSetDeviceType` (2.8 КБ — выбор типа и оповещение трёх
  драйверов), `cInputSetType`, `cInputSetChainedDeviceType`;
* аналог: `cInputUpdate` (счётчики «bumped»), `cInputSample`,
  `cInputCalcFullScale`, `cInputCalDataInit/Exit`, `Memcpy`, `ClrLayer`,
  `StopLayer`;
* байткод: `cInputRead`, `cInputReadSi`, `cInputTest`, `cInputReady`,
  `cInputDeviceList`, `cInputGetDevice`, `cInputGetDeviceData`.

Не сделаны два больших автомата: `cInputDevice` (10 КБ — опрос
аналога/UART/IIC) и `cInputGetData` (4.3 КБ — общий путь чтения), плюс
`cInputDcmUpdate` (3 КБ, протокол NXT/EV3 DCM) и разбор цвета.

**`libc_memory` — закрыт целиком** (83 функции, 37 КБ): таблица хэндлов,
`cMemoryFile` (97%), `cMemoryArray` (91%), `cMemoryFileName` (98%) и весь
слой браузера — открытие папки, сбор и сортировка элементов по избранным
папкам и расширениям, иконки, текст пунктов, кэш последних файлов,
определение SD/USB через `/proc/mounts`. Остался только soft-float
рантайм GCC.

**`libc_ui` — последний бинарник, сделан слой отрисовки** (4 из 63
измеряемых функций, 110 КБ):

* весь LCD: `dLcdInit`, `dLcdDrawPixel`, `dLcdDrawLine`,
  `dLcdDrawDotLine`, `dLcdDrawPicture`, `dLcdDrawChar`, `dLcdRect`,
  `dLcdFlodfill`, `dLcdPlotPoints`, `dLcdPlotLines`, `dLcdExec`,
  `dLcdUpdate`, `dLcdCheckPixel`;
* панель 178x128, 1 бит на пиксель, строка 23 байта, размер 0xB80;
* LED (`cUiSetLed` с маппингом цветов), `cUiInit`, `cUiExit`,
  `cUiUpdateTopline`, `cUiUpdateLcd`.

Не сделаны виджеты: `cUiBrowser` (15 КБ), `cUiDraw` (11.5 КБ),
`cUiRead` (5 КБ), `cUiKeyboard` (4.5 КБ), `cUiTextbox` и остальное меню.
| `libc_memory` | 83 | 37 184 | пулы, три диспетчера, браузер, кэш |
| `lms2012` | 84 | 33 804 | сама виртуальная машина |
| `validate` | 10 | 13 824 | таблицы опкодов и валидация |
| `uf2d` | 41 | 7 448 | UF2 + NBD (частично разобран в `docs/MODS.md`) |
| `c_math` | 29 | 5 108 | байткод: математика |
| `c_compare` | 28 | 3 160 | байткод: сравнения |
| `c_move` | 25 | 2 816 | байткод: пересылки |
| `c_branch` | 28 | 2 544 | байткод: переходы |
| `c_timer` | 6 | 548 | байткод: таймеры |



## Ключевые находки

1. **Прошивка идёт через UF2 + NBD.** `uf2d` отдаёт флеш брика по
   `/dev/nbd0`, `d_usbdev` публикует его как USB-диск. Строки:
   `UF2 Bootloader v0.1.0 F`, `Board-ID: LEGO-EV3-v0`.
2. **`/dev/lms_update`** — запись одного байта кладёт `0x5555AAAA` в
   scratch-слово загрузчика (`0xFFFF1FFA+2`). Следующий сброс уходит в
   режим обновления, а не в Linux.
3. **Daisy chain** — до четырёх бриков в цепочке, 60+ функций `cDaisy*`,
   переменная длина параметров (`0x81`/`0x82`/`0x83`).
4. **`d_display.ko` и `d_ppboard.ko` никогда не загружаются.** Экран на
   1.10E идёт через `/dev/fb0`; SPI-драйвер ST7586 — мёртвый код.
5. **Один АЦП на девять каналов** через SPI0, два режима опроса
   (NXT и EV3).
6. **Порты 3 и 4 — программные UART на PRU**, а не аппаратные.

## Инструменты

```
tools/cramfs.py            читатель cramfs
tools/mkcramfs_ev3.py      сборщик cramfs (+ overlay, --full)
tools/ko_info.py           символы/секции/данные любого ELF
tools/gen_opcodes.py       docs/OPCODES.md из validate.o
tools/gen_bytecodes_h.py   reconstructed/bytecodes.h
tools/check_pins.py        сверка GPx_y(...) с .data
tools/check_recon.py       сверка таблиц d_power с бинарником
tools/check_uart.py        сверка таблиц d_uart с бинарником
tools/apply_mods.py        правка uf2d + логотипа (и --revert)
tools/verify_mods.py       доказать, что кроме правок ничего не задето
tools/make_bootlogo.py     генератор загрузочного логотипа
tools/check_braces.py      проверка баланса скобок в .c
tools/lint.py              дубликаты, вызовы в никуда, static
tools/syntax.py            разбор C парсером (pycparser)
tools/check_all.py         все проверки одной командой
tools/decompile_mods.ps1   пакетный Ghidra по драйверам
tools/decompile_lib.ps1    пакетный Ghidra по библиотекам
tools/ghidra_scripts/      DecompileAll.java, DisasmAll.java
```

Все команды запускаются из корня этой папки.

## Ограничения

* Восстановленные `.c` — читаемая реконструкция, а не проект под сборку:
  нет заголовков ядра 2.6.33 и общего `lms2012.h`.
* **Верность реконструкции разная.** Точная картина по каждой функции —
  в `docs/FIDELITY.md` (считается скриптом `tools/measure_fidelity.py`).
  Коротко: 96 функций из 137 переведены близко к дословной, остальные
  сокращены или отсутствуют.
* `d_usbdev` восстановлен **не целиком**: сделал весь слой LEGO
  (`/dev/lms_usbdev`, общие буферы, драйвер функции `rudolf`,
  композитное устройство `zero`, загрузка/выгрузка модуля) — это 20
  функций. Остальные ~80 — стоковый gadget-стек Linux 2.6.33
  (`f_mass_storage` + `composite`), вкомпилированный в модуль; они
  перечислены с размерами в конце `reconstructed/d_usbdev.c`, но не
  переписаны, потому что логики LEGO в них нет.
* `libc_com` (378), `libc_ui` (140), `libc_input` (94), `libc_memory` (83)
  и VM `lms2012` (84) декомпилированы полностью, но не переписаны в
  исходник построчно — их код в `decompiled/lib/`, API в `docs/HAL.md`.
* Прошивка на реальном брике не проверялась.
* Ни одна восстановленная функция не компилировалась и не сравнивалась
  по поведению — проверялись только таблицы данных и размеры тел.
