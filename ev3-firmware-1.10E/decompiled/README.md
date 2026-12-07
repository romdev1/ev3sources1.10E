# EV3 1.10E — lms2012

## Что сделано

1. Образ `ev3-image-1.10e.bin` разобран:
   - `0x00000` — первая ступень загрузчика (raw, грузится на `0xC1080000`)
   - `0x50000` — uImage (ядро Linux)
   - `0x250000` — корневая ФС, **cramfs** (10 268 672 байт, 5836 блоков, 1233 файла)
2. cramfs распакован в `rootfs/` (`tools/cramfs.py`).
3. Из ФС извлечён `lms2012`:
   - `/home/root/lms2012/sys/lms2012` и `/home/root/lms2012/lms2012` — один и тот же файл,
     md5 `45df20aa793c753a48d3b935483a46f5`, 122 762 байта
   - ELF32 ARM, little-endian, entry `0x0000a8b8`, image base `0x8000`
   - **не стриплен**: `.symtab` содержит 280 именованных функций
4. Ghidra headless (`analyzeHeadless` + `tools/ghidra_scripts/DecompileAll.java`)
   декомпилировал программу: **256 функций, 0 ошибок**, 541 функция всего
   (остальные — thunk'и PLT и авто-найденные обёртки).

## Файлы

| файл | что |
|---|---|
| `decompiled/lms2012_decompiled.c` | весь декомпилированный код (10 761 строка) |
| `decompiled/lms2012_index.txt` | индекс: адрес, размер, число ссылок, имя |
| `rootfs/` | распакованная корневая ФС |
| `tools/cramfs.py` | читатель cramfs для этого образа |
| `tools/ghidra_scripts/DecompileAll.java` | скрипт пакетной декомпиляции |

## Структура lms2012

Это **демон VM** — интерпретатор байткода LEGO Mindstorms. `main` крутит
`mSchedInit` / `mSchedCtrl` / `mSchedExit`.

### Ядро VM
- `ExecuteByteCode` `0xe8f8` — главный цикл исполнения опкодов
- `PrimParPointer` `0xebbc` (528 ссылок) — разбор параметров опкода
- `PrimParAdvance` `0xf21c`, `CopyParsToLocals` `0xf458`, `CopyLocalsToPars` `0xf80c`
- `ProgramReset` `0xfe50` (3168 б), `ProgramInit` `0x10d7c`, `ProgramExec` `0x11004`,
  `ProgramEnd` `0x10ab8`, `ProgramStart` `0x12a78`, `ProgramStop` `0x129f4`
- `ObjectInit/Exec/Exit/Call/Return/Trig/Wait/Stop/Start` `0x11144`–`0x130b0`
- `ObjectEnQueue` `0x114e4`, `ObjectDeQueue` `0x115d8` — планировщик объектов
- `mSchedInit` `0x119fc` (1972 б), `mSchedCtrl` `0x12230` (1376 б), `mSchedExit` `0x127c4`

### Опкоды (по семействам, `0xa960`–`0xdf44`)
- `cBranchJr*` — 32 условных перехода (8/16/32/F, Lt/Gt/Eq/NEq/LtEq/GtEq, Nan, True/False)
- `cCompare*` — 28 операций сравнения + `cCompareSelect*`
- `cMathAdd/Sub/Mul/Div/Or/And/Xor/Rl` × (8/16/32/F) + большой `cMath` `0xc9e8` (2488 б)
- `cMove*` — пересылки между типами, `cMoveRead*` / `cMoveWrite*`, `cMoveInitBytes`
- `cTimer*` — `cTimerGetmS`, `cTimerGetuS`, `cTimerWait`, `cTimerReady`, `cTimerRead`

### Периферия и система
- `Monitor` `0x15908`, `System` `0x158b4`, `Info` `0x141b4`, `Strings` `0x14434` (2996 б)
- `MemoryRead` `0x1529c`, `MemoryWrite` `0x15038`, `VmMemoryResize` `0xe590`
- `PortCnvOutput` `0x15514`, `PortCnvInput` `0x156d0` — преобразование значений портов
- `NoteToFreq` `0x157ec`, `SetVolumePercent` `0xe5e0`, `SetSleepMinutes` `0xe63c`
- `CheckSdcard` `0x11668`, `CheckUsbstick` `0x11998`, `Random` `0x140f4`, `Sleep` `0x131c0`
- `LogErrorNumber` `0xe6c4`, `LogErrorGet` `0xe834`, `CleanLogErrors` `0xe8c8`

### Валидатор байткода
- `cValidateBytecode` `0x19024` (3588 б), `cValidateProgram` `0x19e68`
- `cValidateDisassemble` `0x170b4` (5536 б), `cValidateDisassembleProgram` `0x186fc`
- `ShowOpcode` `0x16a74`, `Tst` `0x16170`

### Внешние зависимости (PLT)
`libc_*.so` модули прошивки: `cInputWrite`, `cInputRead`, `cOutputStart/Read/Ready/Exit/Speed`,
`cSoundOpen`, `cMemoryArray/Resize`, `cComWrite/Update/CloseMailBox/ReadyMailBox`,
`I2cStart`, `uf2d` (дисплей), плюс libc: `open`, `sync`, `mkdir`, `syslog`, `abort` и т.д.
