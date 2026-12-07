# Официальные исходники LEGO

Здесь лежит код, опубликованный LEGO для прошивки EV3, — **дословно, без
изменений**. Это источник истины для тех модулей, которые между версиями
1.04 и 1.10E не менялись.

## Откуда

```
https://education.lego.com/en-us/product-resources/mindstorms-ev3/downloads/developer-kits/
  lego-mindstorms-ev3-firmware-source-code.bz2

зеркало: https://github.com/mindboards/ev3sources
```

Лицензия — GPL v2 (заголовок каждого файла это подтверждает). Код
принадлежит The LEGO Group, 2010–2013.

Версия дерева: **bytecode 1.04** (`BYTECODE_VERSION 1.04` в
`bytecodes.h`). Образ в проекте — **1.10E**. Поэтому сюда попали только
те модули, которые в 1.10E не изменились.

## Что здесь

| каталог | модуль | почему включён |
|---|---|---|
| `lms2012/` | `lms2012` (VM) + `bytecodes` + `validate` + `c_*.c` | набор функций совпал 1:1, размеры функций совпали |
| `c_output/` | `libc_output` | отличается только удалёнными `get/setOutputInstance` |
| `c_sound/` | `libc_sound` | отличается только удалёнными `get/setSoundInstance` |

Проверка совпадения — в `docs/SOURCE-MAP.md` и `tools/verify_original.py`.

## Чего здесь нет и почему

В 1.10E добавили поддержку **MakeCode**, и она целиком живёт в
`sys/uf2d` — каталога `uf2d` в официальном дереве нет вообще. Кроме
того, переписаны:

| модуль | что изменилось |
|---|---|
| `libc_ui` | +13 виджетов: `cUiBrowser`, `cUiKeyboard`, `cUiQuestion`, `cUiIconQuestion`, `cUiDrawBar`, `cUiGraph*`, `cUiTextbox*` |
| `libc_com` | переписан daisy chain (`Daisy*`) |
| `d_uart` | переписан PRU (`pru_load/run/enable`, `pru_ram_*`) |
| `d_usbdev` | composite-gadget (`composite_setup/bind/unbind`, `do_*`) |
| `libc_input` | `cInputChangeTypeData`, `cInputInsertTypeDataFile` |
| `libc_memory` | `cMemoryFree` вместо `cMemoryMalloc` |

Для этих модулей официальный код **не подходит** — он от 1.04. Их
описание остаётся в `reconstructed/`, снятое с самого образа 1.10E.

## Как этим пользоваться

`lms2012/` содержит `lms2012.c`, `bytecodes.c`, `validate.c`, `c_*.c` и
заголовки — то есть весь модуль VM целиком, включая таблицы опкодов
(`bytecodes.c`, 62 КБ). Это то, что нужно для сборки.

Заголовки `lms2012.h`, `lmstypes.h`, `bytecodes.h` дают настоящие
структуры (`GLOBALS`, `PRG`, `OBJ`, `OBJHEAD`, `IMGHEAD`) и настоящие
имена констант (`RUNNING`/`WAITING`/`STOPPED`/`HALTED`,
`PRIMPAR_*`). Именно по ним сверялась реконструкция.

## Важно про `uf2d`

`sys/uf2d` — это и есть поддержка MakeCode, и он восстановлен из
образа 1.10E. Никогда не заменять его официальным кодом: официального
`uf2d` не существует.
