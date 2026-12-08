# Официальные исходники LEGO

Здесь лежит код, опубликованный LEGO для прошивки EV3, — **дословно, без
изменений**. Это и есть исходники 1.10E: после сверки по всему дереву
оказалось, что в 1.10E изменились буквально единицы функций, всё
остальное совпадает с публичным кодом.

## Откуда

```
https://education.lego.com/en-us/product-resources/mindstorms-ev3/downloads/developer-kits/
  lego-mindstorms-ev3-firmware-source-code.bz2

зеркало: https://github.com/mindboards/ev3sources
```

Лицензия — GPL v2, код принадлежит The LEGO Group, 2010–2013.

## Что здесь

| каталог | модуль |
|---|---|
| `lms2012/` | виртуальная машина, `bytecodes.c`, `validate.c`, `c_*.c`, заголовки |
| `c_com/` | `libc_com` — почтовые ящики, каналы, daisy chain, BT, WiFi |
| `c_input/` | `libc_input` — датчики |
| `c_memory/` | `libc_memory` — хэндлы, файлы, массивы |
| `c_output/` | `libc_output` — моторы |
| `c_sound/` | `libc_sound` — звук |
| `c_ui/` | `libc_ui` — интерфейс, LCD, виджеты |
| `d_analog/` … `d_usbhost/` | драйверы `d_*.ko` |
| `d_uart/` | драйвер UART **вместе с прошивкой PRU** |
| `d_usbdev/` | драйвер USB **вместе с gadget-стеком ядра** (`kernel-gadget/`) |

Для `d_usbdev` в `kernel-gadget/` лежат `composite.c`,
`f_mass_storage.c`, `storage_common.c`, `epautoconf.c` и остальное из
`drivers/usb/gadget` ядра 03.20.00.13 — именно из них собраны 59
«новых» функций 1.10E. То же для `d_uart`: PRU-код в
`pru-firmware-05-31-2011-1423-v3.0/`.

## Проверка

`tools/verify_original.py` сверяет набор функций в каждом каталоге с
таблицей символов соответствующего бинарника 1.10E:

```
модуль        bin   orig покрытие  вердикт
lms2012        84     90     100%  совпадает
c_output       29     32     100%  совпадает
c_sound        10     14     100%  совпадает
c_ui           97    105     100%  совпадает
c_com         372    374      97%
c_input        56     62      96%
c_memory       59     64      98%
d_uart        114    149      93%
d_usbdev       99   1459      94%
```

Строки «лишнее» — функции, которые в 1.04 были, а в 1.10E удалены
(`cUiInitTemp`, `cUiCheckPower`, `getXInstance` и т. п.), либо артефакты
разбора (`if`, `switch`, `while`). Ни одна из них не нужна.

## Данные: сверены с бинарником

Набор имён — не всё. Ошибка в таблице не роняет сборку и не видна в
логах, поэтому таблицы проверяются отдельно:

**Опкоды.** `tools/verify_opcodes.py` считает нибблы параметров из
`OC(...)`/`SC(...)` в `bytecodes.c` и сравнивает с `OpCodes[]` и
`SubCodes[][]` в `validate.o` по именам:

```
OpCodes: 205 из 205 совпадают, расхождений 0
SubCodes: 264 сверено, 5 субкодов есть в .o и НЕТ в этом тексте
```

Опкоды не изменились. **Субкоды — изменились:** в 1.10E добавлены
ALLOW_PULSE, SET_PULSE, INSERT_TYPE, SET_TYPEMODE, READY_IIC. Их
реализации в этом тексте нет, её надо брать по бинарнику.

То же и с телами функций: часть функций 1.10E изменила, не переименовав.
Например, в `libc_com.so` появились строки `edimax01` и `9YZJD9MXPZ`,
которых в этом тексте нет. Поэтому «набор имён совпал» не значит «код
совпал» — см. `tools/verify_original.py`.

**Числовые таблицы.** `tools/verify_data.py` сравнивает побайтно те
массивы из этих файлов, которые состоят только из чисел. Сейчас сверено
13, пропущено 12 (в них макросы и вложенные структуры), расхождений нет.

## Что действительно надо восстанавливать

Около 17 функций, которых в дереве нет:

| модуль | функции |
|---|---|
| `c_com` | `cComSystemReplyError`, `cWiFiClearAll`, `cWiFiClearConnectFlags`, `cWiFiTransmitBeacon` |
| `c_input` | `cInputChangeTypeData`, `cInputInsertTypeDataFile` |
| `c_memory` | `cMemoryFree` |
| `d_uart` | `pru_ram_read_data`, `pru_ram_write_data`, `pru_softuart_read`, `pru_softuart_write`, `pru_softuart_setbaud`, `pru_softuart_setdatabits` |
| `d_usbdev` | `Device1Ioctl`, `fsg_show_active`, `fsg_store_active`, `isActive` |

Они восстановлены в `reconstructed/` по самому образу.

`bacmp`, `bacpy`, `hci_*` — это не код LEGO, а BlueZ (libbluetooth);
`init_module` / `cleanup_module` — стандартные имена ядра, в которые
разворачиваются `module_init()` / `module_exit()` при сборке.

## Чего здесь нет и почему

`sys/uf2d`. Его в официальном дереве нет вообще: это добавленная в 1.10E
поддержка **MakeCode** (UF2-загрузчик, виртуальный FAT16, NBD-сервер,
редирект на `makecode.com/lego`). Восстановлен из образа, лежит в
`reconstructed/uf2d.c`. Никогда не заменять официальным кодом.
