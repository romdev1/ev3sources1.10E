# Драйверы lms2012: декомпиляция и восстановление

Все 12 модулей из `sys/mod/` декомпилированы и восстановлены в исходники.

## Что где лежит

```
decompiled/mod/<name>_decompiled.c   — декомпилятор Ghidra, как есть
decompiled/mod/<name>_disasm.txt     — дизассемблер всех функций
decompiled/modinfo/<name>.txt        — символы, секции, .modinfo, .data, строки
reconstructed/<name>.c               — восстановленный исходник
```

Инструменты:

```
tools/ko_info.py           — дамп символов/секций/данных/строк модуля
tools/check_pins.py        — сверка всех GPx_y(...) с .data модуля
tools/check_recon.py       — сверка MuxRegMap и таблиц пинов (для d_power)
tools/decompile_mods.ps1   — пакетный прогон Ghidra headless по всем модулям
tools/ghidra_scripts/      — DecompileAll.java, DisasmAll.java
```

## Соглашения

* `[sym]` — имя взято из таблицы символов как есть.
* Имена без пометки — восстановлены по смыслу и подтверждены данными.
* Смещения регистров, которых нет в бинарнике (например `GPIO_DIR`,
  `GPIO_SET_DATA`), взяты из TRM AM1808/DA8xx.
* Где компилятор развернул цикл или схлопнул запись, в коде оставлен
  читаемый вариант, а точная последовательность описана комментарием.
* Опечатки LEGO сохранены: `tabel`, `Peripheal`, `lms_uart` и т.п.

## Статус по модулям

| модуль | строк | что восстановлено | что сокращено |
|---|---:|---|---|
| `d_power` | 563 | всё | — |
| `d_bt` | 433 | всё | — |
| `d_ppboard` | 34 | всё (заглушка) | — |
| `d_usbhost` | 119 | всё | MuxRegMap свёрнут |
| `d_display` | 681 | всё, включая таблицы команд ST7586 | — |
| `d_ui` | 573 | всё, таблицы светодиодных узоров | — |
| `d_sound` | 633 | всё, таблицы eHRPWM | — |
| `d_iic` | 1203 | всё, таблицы пинов, структура порта | FIQ-битбанг в ядре |
| `d_analog` | 1517 | таблицы, порты, SPI, ioctl, чтение | `Device3TimerInterrupt1` — состояния по именам, без побитовых деталей NXT-протокола |
| `d_pwm` | 1080 | таблицы, регулятор, шаги, ioctl-диспетчер | `Device1Write` (5008 б) — по командам, `Device1TimerInterrupt1` (3904 б) — каркас |
| `d_uart` | 866 | таблицы, порты, ioctl, протокол | `Device1TimerInterrupt1` (7268 б) — состояния без развёрнутых 4 портов |
| `d_usbdev` | 281 | дескрипторы, параметры, точка входа | 99 функций gadget'а — индекс с размерами |

## Что проверено

`tools/check_pins.py` прогоняет все `GPx_y(x,y)` из восстановленных
файлов и сверяет с содержимым `.data`/`.rodata`/`.bss` оригинала:

```
d_power.ko     129 pins, 0 not found
d_bt.ko          6 pins, 0 not found
d_display.ko     7 pins, 0 not found
d_iic.ko        18 pins, 0 not found
d_ui.ko         14 pins, 0 not found
d_analog.ko     42 pins, 0 not found
d_pwm.ko        26 pins, 0 not found
d_uart.ko       10 pins, 0 not found
d_sound.ko       4 pins, 0 not found
```

Для `d_power` дополнительно `tools/check_recon.py` сверяет `MuxRegMap`
(129 записей) и три таблицы пинов — совпадение полное.

## Ключевые находки

**d_power** — `memcpy` + `memcmp` подряд в `InitGpio` (так в бинарнике),
бесконечный цикл в `ModuleExit` при `PowerOffFlag` (счётчики крутятся до
`0xFFFFFFFF`, питание уже снято).

**d_bt** — два устройства: `lms_bt` (пины сброса/пробуждения модуля BT)
и `lms_update`. Запись в `lms_update` кладёт `0x5555AAAA` по адресу
`0xFFFF1FFA+2` — это scratch-слово загрузчика, после чего следующий
сброс входит в режим прошивки, а не в Linux.

**d_display** — ST7586-совместимый контроллер, 178x128. Пользователь
пишет 2944 байта (128 строк по 23), драйвер раздувает каждый пиксель в
два бита и упаковывает по три в байт → 7680 байт кадра. Инициализация —
6-шаговый автомат на hrtimer 1 мс.

**d_iic** — 4 порта, по 100 байт состояния; 2 мс таймер гоняет 23
состояния (`IDLE`, `INIT`, `RESTART`, `ENABLE`, `IIC_NXT_TEMP_*`,
`MANUFACTURER_*`, `TYPE_*`, `SETUP_*`, `WAITING`, `WRITING`, `READING`,
`REPEAT`, `ERROR`, `EXIT`). Бит-банг вынесен в FIQ в ядре
(`iic_fiq_start_transfer`), обмен идёт через общую страницу 0xB000.

**d_analog** — один внешний АЦП на девять каналов, опрашивается через
SPI0 двумя последовательностями (`MuxSetup1/Reading1` для NXT-режима,
`MuxSetup2/Reading2` для EV3). Выходные порты эмулируют NXT-мотор
программно; имена состояний — `DCM_INIT`, `DCM_FOR_PIN5_LOW`,
`DCM_WAITING_FOR_PIN6_LOW`, `DCM_NXT_COLOR_INIT`, `DCM_COLOR_BUSY`,
`DCM_CONNECTED_WAITING_FOR_PIN2_HIGH`, `DCM_FOR_PIN1_TO_FLOAT`,
`DCM_PIN5_LOW`, `DCM_WAITING_FOR_PORT_OPEN`.

**d_pwm** — eHRPWM1 (4 канала), eCAP0/1 (тахо), TIMER64P3 (тик 1 мс).
Константы: `TimerSteps = {16,108,200,292}` мкс на шаг скорости,
`CountsPerPulse = 12800`, `AVG_COUNTS = 25600`. Регулятор — PID с
ограничением интеграла.

**d_uart** — порты 1-2 это настоящие UART1/UART2 (`0x01D0C000`,
`0x01C42000`), порты 3-4 — программные UART на PRU, поэтому в модуле
есть `omapl_pru_suart_probe` и драйвер `serial_omapl_pru_driver`.

**d_usbdev** — составной gadget: `f_mass_storage` (диск для ПК) плюс
вендорный интерфейс «rudolf» с двумя bulk-эндпоинтами, через который
lms2012 получает прошивку и кормит `/dev/nbd0`.

## Сборка

Файлы — читаемая реконструкция, не проект под сборку: нет заголовков
ядра 2.6.33 и общего `lms2012.h`, откуда приходят `INPIN`, `MODULE_NAME`
и т.п. Чтобы собрать, нужен `linux-2.6.33-rc4` с поддержкой davinci и
перенос кода туда.
