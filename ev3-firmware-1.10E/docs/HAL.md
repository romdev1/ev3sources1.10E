# lms2012: архитектура, HAL и протоколы

Всё восстановлено из прошивки 1.10E. Имена — из таблиц символов,
номера протоколов — из декомпилированного кода и таблиц данных.

## Слои

```
   .rbf / .lmsp  (байткод LEGO)
          │
          ▼
   lms2012  ── виртуальная машина, планировщик, валидатор
          │        (opcode 0x00..0xFF, см. docs/OPCODES.md)
          │  вызовы через PLT
          ▼
   libc_output  libc_input  libc_sound  libc_ui  libc_memory  libc_com
          │         │           │          │         │            │
          │         │           │          │         │            └── USB, BT, WiFi,
          │         │           │          │         │                I2C-PIC, daisy
          │         │           │          │         └── файлы, программы, иконки
          │         │           │          └── меню, кнопки, LED, LCD (dLcd*)
          │         │           └── тон и сэмплы (8 бит)
          │         └── сенсоры: analog, dcm, iic, uart
          └── моторы: pwm, motor
          │
          ▼
   /dev/lms_*   (символьные устройства)
          │
          ▼
   d_*.ko  ── драйверы ядра, прямой доступ к регистрам SoC
          │
          ▼
   AM1808: eHRPWM, eCAP, SPI, UART, GPIO, EDMA
```

## Кто какой узел использует

| устройство | библиотека | драйвер | что это |
|---|---|---|---|
| `/dev/lms_pwm` | libc_output | d_pwm | команды моторам |
| `/dev/lms_motor` | libc_output | d_pwm | mmap тахо-данных, busy-флаги |
| `/dev/lms_analog` | libc_input, libc_ui | d_analog | АЦП сенсоров, питание |
| `/dev/lms_dcm` | libc_input | d_analog | тестовый режим портов |
| `/dev/lms_iic` | libc_input | d_iic | I2C-сенсоры |
| `/dev/lms_uart` | libc_input | d_uart | UART-сенсоры |
| `/dev/lms_sound` | libc_sound | d_sound | динамик |
| `/dev/lms_ui` | libc_ui | d_ui | кнопки и 4 LED |
| `/dev/lms_power` | libc_ui | d_power | напряжение батареи, выключение |
| `/dev/lms_bt` | libc_com | d_bt | пины Bluetooth-модуля |
| `/dev/lms_update` | libc_com, lms2012 | d_bt | **вход в режим прошивки** |
| `/dev/lms_usbdev` | libc_com, uf2d | d_usbdev | USB gadget |
| `/dev/lms_tst` | lms2012 | — | производственный тест |
| `/dev/fb0` | libc_ui | (ядро) | LCD 178×128 |

### Два модуля в образе не используются

`sys/init` загружает только десять драйверов. В образе лежат, но
**никогда не загружаются**:

* `d_display.ko` — SPI-драйвер ST7586 (LCD). На 1.10E экран идёт через
  `/dev/fb0`, а этот модуль остался от более ранней ревизии.
* `d_ppboard.ko` — заглушка производственной платы.

## Протоколы

### `/dev/lms_pwm` — моторы

Пакеты переменной длины, первый байт — команда (совпадает с опкодами):

| байт | длина | команда | поля |
|---|---|---|---|
| `0x02` | 1 | prg stop | |
| `0x03` | 1 | open | |
| `0xA1` | 5 | set types | `t0 t1 t2 t3` |
| `0xA2` | 3 | set type | `port type` |
| `0xA3` | 3 | stop/reset | `portmask brake` |
| `0xA4` | 3 | power | `port power` |
| `0xA5` | 3 | speed | `port speed` |
| `0xA6` | 2 | start | `portmask` |
| `0xA7` | 3 | polarity | `port polarity` |
| `0xA8` | 3 | read | `port ...` |
| `0xAC` | 20 | step power | `nos power step1:4 step2:4 step3:4 brake` |
| `0xAD` | 20 | time power | `nos power time1:4 time2:4 time3:4 brake` |
| `0xAE` | 20 | step speed | то же |
| `0xAF` | 20 | time speed | то же |
| `0xB0` | 16 | step sync | `nos speed turn step:4 brake` |
| `0xB1` | 16 | time sync | `nos speed turn time:4 brake` |
| `0xB2` | 2 | clr count | `portmask` |
| `0xB3` | — | get count | |
| `0xB4` | 1 | prg stop | |

Чтение из `/dev/lms_pwm` возвращает текст `"<ready> <busy>"`.

`/dev/lms_motor` mmap 0x30 байт = 4 записи по 12 байт:
`+0` счётчик тахо, `+4` состояние, `+8` счётчик на момент сброса.

### `/dev/lms_sound` — динамик

| байт | длина | команда |
|---|---|---|
| `0` | 1 | стоп |
| `1` | 6 | тон: `level freq:2 dur:2` |
| `2` | 2 | играть файл |
| `4` | n | сырые сэмплы, 8 бит без знака, 0x80 = тишина |

Уровень квантуется в 13 ступеней цепочкой сравнений — так в бинарнике.

### Формат `.rsf`

```
+0  u8   формат      1
+1  u8   резерв      0
+2  u16  длина данных, big endian
+4  u32  маркер      0x0000401F во всех файлах 1.10E
+8  ...  сырой PCM, 8 бит без знака, 0x80 = тишина
```

Это **не ADPCM**. В `libc_sound` есть ветка ADPCM
(`cSoundGetAdPcmValue`), но она включается, когда слово формата равно
`0x0101`; в `.rsf` там `0x0001`, поэтому данные идут напрямую в драйвер.
Если декодировать их как ADPCM, 47% сэмплов упираются в 0 и 255 — так
это и проверяется.

Частота — 8000 Гц: `d_sound` взводит таймер на `0x1E848` нс = 125 мкс.

Конвертер: `tools/rsf2wav.py` (кладёт WAV в `audio/`).

### `/dev/lms_analog` — сенсоры

Чтение: строка `"01110 00110 ..."` (по 10 бит на порт: 5 входов +
5 выходов) плюс 16 значений АЦП в формате `%04u`, обрамлённые
ANSI-последовательностями `ESC[B` и `ESC[A`.

Один внешний АЦП на девять каналов, опрос через SPI0 двумя
последовательностями:

* `MuxSetup1/Reading1` — режим NXT (9 каналов)
* `MuxSetup2/Reading2` — режим EV3 (11 каналов + handshake NXT Color)

### `/dev/lms_ui` — кнопки и LED

* чтение: `"V<major>.<minor>0"`
* запись: один ASCII-символ `'0'..'9'` — выбор узора LED
* mmap 6 байт: состояние шести кнопок, обновляется таймером 10 мс

### `/dev/lms_update` — режим прошивки

Запись любого байта кладёт `0x5555AAAA` в `0xFFFF1FFA+2` — scratch-слово
загрузчика. Следующий сброс уходит в режим обновления, а не в Linux.

### `/dev/lms_uart` — сенсорные порты

Четыре порта, из них 1 и 2 — настоящие UART (0x01D0C000, 0x01C42000),
а 3 и 4 — **программные UART на PRU**. Драйвер один, `d_uart.ko`.

`/dev/lms_uart` — строковый протокол, по 8 байт на операцию:

| ioctl | что делает |
|---|---|
| `0xC0087501` | `port, type, mode, speed` — включить порт, скорость в шагах по 2400 |
| `0xC0087502` | выключить порт |
| `0xC0087503` | сбросить буферы |
| `0xC0087504` | прочитать `state, type, mode, speed` |

Чтение возвращает `"%2u "` на порт и `"%2u\r"` на последний — только
состояния. Запись — `"<port><data…>"`: первый байт выбирает порт (0..3),
остальное (до 33 байт) уходит в очередь передачи.

Второе устройство, `/dev/lms_tst_uart`, — заводской тест. Его ioctl
`0xC04874xx` работают с блоком из 0x48 байт: `+0 u32` скорость,
`+4 u8` порт, `+5 u8` длина, `+6` данные. `…05`/`…06` включают и
выключают тестовый режим (все четыре порта сбрасываются в шаблон,
скорость 2400), `…09` вычитывает принятое, `…0A` загружает передаваемое.

#### Протокол сенсоров

Таймер `Device1TimerInterrupt1` тикает раз в 1 мс и ведёт конечный
автомат на каждый порт. Состояния (`UartPort[i].State`):

| состояние | смысл |
|---|---|
| 0 | порт выключен |
| 1 | питание подано |
| 3 | сброс и включение |
| 5 | ждём тип: три байта `0x40 len chk`, `chk = ~len` |
| 6 | ждём байт команды |
| 7 | принимаем данные переменной длины |
| 8 | принимаем данные фиксированной длины |
| 9 | принимаем TypeData |
| 10 | рабочий режим, кадры `0xC0|len` |
| 12 | проба: послать `0x04` |
| 13 | пауза 10 мс, затем скорость из ответа |
| 16 | терминальный режим (115200) |
| 17/18 | сдаться, ждать сброса |
| 19 | полный сброс порта |

Кадр в рабочем режиме: первый байт `0xC0 | (log2(len-2) << 3)`, затем
данные, последний байт — XOR всех предыдущих. Проверка:
`(UartPort.TypeFlags & 7) == 4` и `Device == 0x1D` — это NXT-цвет,
для него кадр принимается без проверки контрольной суммы.

Данные складываются в кольцевой буфер в разделяемой памяти, которую
`/dev/lms_uart` отдаёт через `mmap` (`Device1Mmap`, `remap_pfn_range`).
Кольцо на порт: 300 записей по 0x20 байт, плюс счётчик переполнений.

#### PRU

PRU-порты — это отдельный platform-драйвер `ti_omapl_pru_suart`.
`omapl_pru_suart_probe` берёт пять регионов памяти (PRU RAM, McASP,
PSC0, PSC1, общий DMA-буфер), грузит прошивку `PRU_SUART.bin`
и поднимает два ядра:

* регистры портов лежат в PRU data RAM: база `0x0000` для портов 1..4
  и `0x2000` для 5..8, шаг 0x20;
* в каждом порту `+4` длина/статус передачи, `+0x14` длина/статус
  приёма, `+0x10` управление;
* маски прерываний — `0x80 + idx`, статус — `0x4284`, подтверждение —
  `0x4024`;
* приём и передача идут через сериализаторы McASP, по одному на порт.

Верхний уровень (`lego_pru_read_bytes` / `lego_pru_write_bytes`) держит
свои кольца по 0x400 байт на порт в общей памяти и синхронизируется
с PRU через семафор в `soft_uart + port*0xC + 0x140`.

Скорости: `pru_suart_set_termios` считает делитель как
`0x1C200 / baud` (таблицы `lt_tx_baud_rate` и `lt_rx_*x_baud_rate`
содержат 13 стандартных значений).

## uf2d — UF2-загрузчик

`uf2d` (14 771 байт) — не часть lms2012, а отдельный демон, который
`sys/init` запускает **до** загрузки драйверов:

```
sys/init:  ${PWD}/uf2d &
```

Что он делает (по строкам и импортам):

* поднимает **NBD-сервер** (`runNBD`, `/dev/nbd0`) — ПК видит флеш брика
  как блочное устройство;
* следит за `/sys/devices/platform/musb_hdrc/gadget/lun0/active` —
  активностью USB mass-storage LUN;
* пишет `INFO_UF2.TXT`:
  ```
  UF2 Bootloader v0.1.0 F
  Model: Mindstorms EV3
  Board-ID: LEGO-EV3-v0
  ```
* логирует в `/dev/kmsg`.

То есть обновление прошивки на EV3 идёт по схеме **UF2 + NBD**: ПК
копирует файл, uf2d отдаёт его через nbd0, а `d_usbdev` публикует диск
наружу.

## Daisy chain

В `libc_com` и `libc_output`/`libc_input` есть целый слой `cDaisy*` —
**объединение до четырёх бриков в цепочку**. Каждый опкод проверяет
параметр `LAYER`:

* `LAYER == 0` — команда локальному драйверу;
* `LAYER != 0` — команда пакуется в `DaisyBuf` и уходит вниз по цепочке
  через `cDaisyDownStreamCmd()`.

Упаковка параметров (`cOutputPackParam`) — переменная длина:

| значение | байт | формат |
|---|---|---|
| −31..31 | 1 | `v & 0x3F` |
| −126..126 | 2 | `0x81 v` |
| −32766..32766 | 3 | `0x82 lo hi` |
| иначе | 5 | `0x83 b0 b1 b2 b3` |

В `libc_com` — 50 функций `cDaisy*`, все восстановлены в
`reconstructed/libc_com.c`.

### Как физически устроена цепочка

Не отдельным проводом, а **через libusb**: downstream-порт брика — это
обычный USB-хост, и следующий брик виден на нём как USB-устройство
LEGO. Отсюда в коде:

```c
libusb_init(NULL);
DeviceHandle = libusb_open_device_with_vid_pid(NULL, 0x0694, 0x0005);
libusb_detach_kernel_driver(DeviceHandle, 0);
libusb_claim_interface(DeviceHandle, 0);
```

`0x0694` — VID LEGO, `0x0005` — PID. Наличие соседа проверяется ещё и
через sysfs: `/sys/bus/usb/devices/1-1/idVendor` и `idProduct`
(`cDaisyCheckForAttachedSlave`).

Обмен — interrupt-трансферы по 64 байта: endpoint `0x01` вниз,
`0x81` вверх, таймаут 1000 мс.

### Кадры

Кадр вниз: `len, 0, 0, 0, cmd, ...`, где `cmd`:

| cmd | что |
|---|---|
| `0x80` | обычная команда соседу |
| `0x8A` | заголовок маршрутизации: `0x8A layer ...` |
| `0x8F` | моторный кадр (с busy-cookie) |
| `0xA0` | команда дальше по цепочке |
| `0xA4` | тип устройства |
| `0xA5` | моторный кадр с маршрутом |

Кадр вверх: `len, seq, 0, 0, 0, cmd, ...` с `cmd = 0xA1` (снимок
датчика) или `0xA2` (информация о брике).

### Состояния соединения

`cDaisyControl` крутит автомат `DownConnectionState`:

| состояние | смысл |
|---|---|
| 0 | ждём соседа, `PlugAndPlay` тикает вниз |
| 1 | пишем unlock-рукопожатие |
| 2 | запись ушла, ждём слива |
| 3 | читаем ответ |
| 4 | сосед разблокирован, опрашиваем его датчики |
| 5 | проталкиваем кадр типа |
| 6 | проталкиваем кадр слоя |

### Продвижение кадров

`DaisyPushCounter` — сколько прыжков осталось кадру. `0x55` означает
«я владею подключением к ПК, отправляю сразу». Каждый брик, принявший
кадр сверху, уменьшает счётчик и пушит дальше (`DecrementDaisyPushCounter`,
`cDaisyPushUpStream`, `cDaisyPrepareNext`).

Снимки датчиков соседей кэшируются в `DaisyBuffers` (4 слоя × 8
датчиков × 0x40 байт) и отдаются через `cDaisyGetDownstreamData`.

## I2C к PIC

Мост к PIC восстановлен в `reconstructed/libc_com.c` (`I2cInit`,
`I2cRead`, `I2cWrite`, `I2cCtrl`).

Транспорт — обычный `I2C_RDWR` (`ioctl 0x707`) на `/dev/i2c-1`, без
обёртки: один `i2c_msg` — адрес регистра, затем длина и данные.

| регистр PIC | что |
|---|---|
| `0x2A` | статус и управление |
| `0x2B` | данные |

`I2cCtrl` — отдельный поток, который держит линк, пока поднят
Bluetooth-канал. Он сбрасывает PIC по GPIO (`PIC_EN`, `PIC_RST`),
ждёт подъёма CTS (до 500 мс), затем крутит цикл с паузой 1 мс. Код
состояния от PIC выбирает ветку:

| код | что значит |
|---|---|
| `0x41` | есть данные от PIC |
| `0x42` | PIC просит bundle id (seed + id) |
| `0x49` | поток mode 2, по 6 байт в обе стороны |
| `0x52` | готов кадр mode 1, отдать в `DecodeMode1` |
| `0x53` | рукопожатие не удалось, канал рвётся |
| `0x57` | данные mode 2 от PIC |

1000 итераций подряд без CTS — разрыв канала (`cBtDiscChNo(0)`,
`ThreadRunState = 0`).

Одна честная оговорка: `I2cInit` открывает `/dev/lms_bt`, а не
`/dev/i2c-1`. В библиотеке есть обе строки, и Ghidra разрешает символ
именно в `BtFile`, тогда как сам `I2cCtrl` открывает `/dev/i2c-1` в
`I2cFile`. Похоже на наследие копипасты в оригинале — оставил как в
бинарнике.

### Остальные функции I2C

`libc_com` содержит драйвер I2C-обмена с PIC-контроллером питания:
`I2cInit`, `I2cStart`, `I2cStop`, `I2cRead`, `I2cWrite`, `I2cCtrl`,
`I2cReadStatus`, `I2cReadCts`, `I2cGetBootStatus`, `I2cSetPIC_EN`,
`I2cSetPIC_RST`. Именно через него читается HwId из EEPROM (см.
`ev3init.sh` → `eeprog /dev/i2c-1 0x50`).

## Библиотеки: что экспортируют

| библиотека | функций | назначение |
|---|---:|---|
| `libc_com.so` | 354 | USB (`cCom*`), Bluetooth (`cBt*`, `Bt*`), WiFi (`cWiFi*`, `wpa_ctrl*`), I2C (`I2c*`), daisy (`cDaisy*`) |
| `libc_ui.so` | 99 | UI (`cUi*`), графика (`dLcd*`), терминал (`dTerminal*`) |
| `libc_input.so` | 58 | сенсоры (`cInput*`) |
| `libc_memory.so` | 61 | файлы и программы (`cMemory*`) |
| `libc_output.so` | 31 | моторы (`cOutput*`) — **восстановлен полностью** |
| `libc_sound.so` | 12 | звук (`cSound*`) — **восстановлен полностью** |

Полные списки — в `decompiled/libinfo/<lib>.txt`.

### libc_ui: графика

`dLcd*` — полный набор примитивов для 178×128:

```
dLcdInit      dLcdUpdate    dLcdDrawPixel   dLcdReadPixel
dLcdDrawLine  dLcdDrawRect  dLcdFillRect    dLcdInverseRect
dLcdDrawCircle dLcdDrawFilledCircle        dLcdDrawDotLine
dLcdDrawText  dLcdDrawChar  dLcdDrawBitmap  dLcdDrawIcon
dLcdDrawPicture dLcdScroll  dLcdFlodfill    dLcdPlotLines
dLcdPlotPoints dLcdGraphSample dLcdGetIconBits dLcdGetFontWidth
```

`cUi*` — меню и кнопки: `cUiInit`, `cUiUpdate`, `cUiButton`,
`cUiGetPress`, `cUiGetShortPress`, `cUiGetLongPress`, `cUiNotification`,
`cUiQuestion`, `cUiKeyboard`, `cUiTextbox*`, `cUiBrowser`, `cUiRunScreen`.

## Ключевые структуры

Полностью восстановлены в:

* `reconstructed/bytecodes.h` — опкоды, подкоды, кодировка параметров
* `reconstructed/libc_output.c` — `OUTPUT_INSTANCE`, протокол pwm
* `reconstructed/libc_sound.c` — `SOUND_INSTANCE`, IMA ADPCM
* `reconstructed/d_*.c` — структуры портов и регистров драйверов

## Инструменты

```
tools/gen_opcodes.py       docs/OPCODES.md  из validate.o
tools/gen_bytecodes_h.py   reconstructed/bytecodes.h
tools/ko_info.py           символы/секции/данные любого ELF
tools/decompile_lib.ps1    пакетный прогон Ghidra по библиотекам
```

## Что осталось не восстановленным построчно

| файл | функций | почему |
|---|---:|---|
| `libc_com.so` | 354 | слишком велик; API и назначение задокументированы, декомпилят полный |
| `libc_ui.so` | 99 | то же |
| `libc_input.so` | 58 | то же |
| `libc_memory.so` | 61 | то же |

Декомпилированный код всех 748 функций лежит в `decompiled/lib/`.

## Звуки из прошивки

`tools/rsf2wav.py` конвертирует `sys/ui/*.rsf` в WAV (`audio/`).

Формат оказался **не ADPCM**, а сырым 8-битным PCM: `u8 fmt=1, u8 pad,
u16 BE длина, u32 маркер 0x401F, данные`. Если декодировать как ADPCM,
47% сэмплов упираются в 0 и 255 — это и есть быстрая проверка.
Частота 8000 Гц (таймер `d_sound` = `0x1E848` нс).

| файл | длина | что это |
|---|---|---|
| `Click.wav` | 0.02 с | щелчок |
| `Startup.wav` | 0.39 с | звук включения |
| `DownloadSucces.wav` | 0.82 с | успешная загрузка |
| `GeneralAlarm.wav` | 0.91 с | **тревога / ошибка** |
| `PowerDown.wav` | 0.99 с | выключение |
| `OverpowerAlert.wav` | 1.07 с | перегрузка по току |
