# Восстановление исходников из .ko

## Почему это вообще возможно

Все 12 драйверов в `sys/mod/d_*.ko` собраны **без strip** и с `-g`-подобной
информацией в таблице символов. В `.symtab` сохранились:

* имена функций: `Device1Read`, `SetGpio`, `InitGpio`, `ModuleInit`, ...
* имена глобалов: `FINAL_PowerPin`, `EP2_PowerPin`, `pPowerPin`, `MuxRegMap`,
  `PowerOffFlag`, `GpioBase`, `Hw`, `HwId`, ...
* имена статических функций и их размеры;
* `.modinfo`: `description=power_module`, `author=The LEGO Group`,
  `parmtype=HwId:charp`, `vermagic=2.6.33-rc4 ...`;
* `.rodata.str1.1` — все строки, включая опечатки (`PowerPin tabel broken!`).

То есть восстанавливается не «угадывание», а почти дословный исходник:
имена берутся из бинарника, содержимое таблиц — из `.data` с применёнными
релокациями, тела функций — из дизассемблера.

## Конвейер

```
ko_info.py        ->  символы, секции, .modinfo, глобалы, релокации, строки
DisasmAll.java    ->  дизассемблер всех функций (Ghidra headless)
DecompileAll.java ->  декомпилятор всех функций (для сверки логики)
check_recon.py    ->  сверка восстановленных таблиц с бинарником
```

```powershell
python tools\ko_info.py rootfs\home\root\lms2012\sys\mod\d_power.ko --data --strings

# дизассемблер/декомпилятор
analyzeHeadless.bat <proj> ev3proj -import <d_power.ko> -overwrite `
    -scriptPath tools\ghidra_scripts -postScript DisasmAll.java out.txt

# проверка
python tools\check_recon.py rootfs\...\d_power.ko reconstructed\d_power.c
```

## Соглашения в восстановленном коде

* `[sym]` — имя взято из таблицы символов как есть.
* `[inferred]` — имя придумано по смыслу (например `MUXREG`, `GPIO_DIR`).
* Смещения регистров GPIO (0x10 DIR, 0x18 SET, 0x1C CLR, 0x20 IN)
  взяты из TRM AM1808/DA8xx, а не из бинарника — в бинарнике это `+0x10`,
  `+0x8`, `+0xC`, `+0x10` от указателя на DIR.
* Если компилятор что-то схлопнул (например два `str` в mux-регистр),
  в коде оставлен читаемый вариант, а точная последовательность описана
  в комментарии.
* Странности сохраняются, а не «причёсываются»: опечатка `tabel`,
  `memcpy` + `memcmp` подряд, бесконечный цикл в `ModuleExit`.

## Статус

| модуль | функций | глобалов | описание | автор |
|---|---:|---:|---|---|
| d_analog.ko | 29 | 33 | analog_module | The LEGO Group |
| d_bt.ko | 10 | 8 | bluetooth_module | The LEGO Group |
| d_display.ko | 15 | 7 | display_module | Tommy Christian Pedersen |
| d_iic.ko | 14 | 14 | iic_module | The LEGO Group |
| **d_power.ko** | **9** | **9** | **power_module** | **The LEGO Group** |
| d_ppboard.ko | 4 | 1 | ppboard_module | Tommy Christian Pedersen |
| d_pwm.ko | 54 | 9 | pwm_module | The LEGO Group |
| d_sound.ko | 14 | 5 | sound_module | The LEGO Group |
| d_uart.ko | 114 | 32 | uart_module | The LEGO Group |
| d_ui.ko | 11 | 20 | ui_module | The LEGO Group |
| d_usbdev.ko | 99 | 16 | usbdev_module | The LEGO Group |
| d_usbhost.ko | 6 | 2 | usbhost_module | The LEGO Group |

Восстановлено:

* `d_power.ko` -> `reconstructed/d_power.c` (сверено: MuxRegMap 129 записей,
  3 таблицы пинов, все строки — совпадают с бинарником).

## Что проверяет check_recon.py

Разбирает восстановленный `.c`, вытаскивает из него `MuxRegMap` и таблицы
`*_PowerPin`, и сравнивает с `.data` оригинального `.ko`:

```
MuxRegMap: 129 entries OK
EP2_PowerPin     ['0x65', '0x6b', '0x88', '0x62'] OK
FINALB_PowerPin  ['0x65', '0x6b', '0x88', '0x27'] OK
FINAL_PowerPin   ['0x65', '0x6b', '0x88', '0x27'] OK
```

## Сборка

Восстановленные `.c` **не собираются как есть** — нет заголовков ядра
2.6.33 и нет остальной части модуля (макросы `MODULE_NAME`, `INPIN` и т.п.
приходят из общего `lms2012`-заголовка, которого в прошивке нет).
Это читаемая реконструкция логики и данных, а не готовый к сборке проект.
Если нужна именно сборка — надо поднимать `linux-2.6.33-rc4` + davinci
и переносить код туда.
