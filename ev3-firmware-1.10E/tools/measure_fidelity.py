"""Measure how much of each reconstructed function is really a translation
of the Ghidra output.

For every function present both in decompiled/<...>_decompiled.c and in
reconstructed/<...>.c it reports the ratio of the two body sizes.  A ratio
far below 100% means the reconstruction is condensed, not faithful.

Usage:  python tools/measure_fidelity.py [--md docs/FIDELITY.md]
"""
import glob
import os
import re
import sys

# reconstructed file -> decompiled file(s) it was derived from
SOURCES = {
    "d_power":     ["decompiled/mod/d_power_decompiled.c"],
    "d_bt":        ["decompiled/mod/d_bt_decompiled.c"],
    "d_ppboard":   ["decompiled/mod/d_ppboard_decompiled.c"],
    "d_usbhost":   ["decompiled/mod/d_usbhost_decompiled.c"],
    "d_display":   ["decompiled/mod/d_display_decompiled.c"],
    "d_ui":        ["decompiled/mod/d_ui_decompiled.c"],
    "d_sound":     ["decompiled/mod/d_sound_decompiled.c"],
    "d_iic":       ["decompiled/mod/d_iic_decompiled.c"],
    "d_analog":    ["decompiled/mod/d_analog_decompiled.c"],
    "d_pwm":       ["decompiled/mod/d_pwm_decompiled.c"],
    "d_uart":      ["decompiled/mod/d_uart_decompiled.c"],
    "d_usbdev":    ["decompiled/mod/d_usbdev_decompiled.c"],
    "libc_com":    ["decompiled/lib/libc_com_decompiled.c"],
    "libc_input":  ["decompiled/lib/libc_input_decompiled.c"],
    "libc_memory": ["decompiled/lib/libc_memory_decompiled.c"],
    "libc_ui":     ["decompiled/lib/libc_ui_decompiled.c"],
    "lms2012":     ["decompiled/lib/lms2012_decompiled.c"],
    "validate":    ["decompiled/lib/validate_decompiled.c"],
    "uf2d":        ["decompiled/lib/uf2d_decompiled.c"],
    "c_branch":    ["decompiled/lib/c_branch_decompiled.c"],
    "c_math":      ["decompiled/lib/c_math_decompiled.c"],
    "c_compare":   ["decompiled/lib/c_compare_decompiled.c"],
    "c_move":      ["decompiled/lib/c_move_decompiled.c"],
    "c_timer":     ["decompiled/lib/c_timer_decompiled.c"],
    "libc_output": ["decompiled/lib/libc_output_decompiled.c"],
    "libc_sound":  ["decompiled/lib/libc_sound_decompiled.c"],
}

# Symbols that GCC links in.  They are not LEGO code and are not
# reconstructed, so they must not count against the fidelity score.
COMPILER_RT = re.compile(
    r"^(__aeabi_|__aeabi$|__gnu_|_init$|_fini$|_DT_|__do_global_|"
    r"frame_dummy$|call_gmon_start$|__gmon_start__$|"
    r"__addsf3$|__subsf3$|__mulsf3$|__divsf3$|__negsf2$|__extendsfdf2$|"
    r"__truncdfsf2$|__fixsfsi$|__fixunssfsi$|__floatsisf$|__floatunsisf$|"
    r"__floatdisf$|__floatundisf$|__gtsf2$|__ltsf2$|__gesf2$|__lesf2$|"
    r"__eqsf2$|__nesf2$|__unordsf2$|__cmpsf2$|__adddf3$|__subdf3$|"
    #  uf2d is stripped, so its compiler helpers keep their FUN_ name.
    r"FUN_0000a888$|"
    #  libc_ui: __aeabi_dmul ends in a shared special-case block (NaN,
    #  Inf, zero) that Ghidra split off as its own function.  It is reached
    #  by a branch out of __aeabi_dmul and returns through that function's
    #  saved registers, so it is libgcc code, not LEGO code.
    r"FUN_0002ddbc$|"
    r"__muldf3$|__divdf3$|__fixdfsi$|__floatsidf$|__floatunsidf$|"
    r"__aeabi_cf|__aeabi_fcmp|__aeabi_dcmp|__aeabi_fcm|__aeabi_dcm)")

FUNC_RE = re.compile(
    r"/\* (\w+) @ [0-9a-f]+ +\((\d+) bytes\) \*/(.*?)(?=/\* -{10,}|\Z)", re.S)

# Ghidra names the module entry points after the ELF symbols; the
# reconstruction uses the names from the source (module_init/module_exit).
# The four tacho handlers are one shared implementation in the rewrite.
ALIASES = {
    "init_module": "ModuleInit",
    "cleanup_module": "ModuleExit",
    "IntA": "IntTacho",
    "IntB": "IntTacho",
    "IntC": "IntTacho",
    "IntD": "IntTacho",
    #  uf2d is stripped, so Ghidra named its functions FUN_<address>.  The
    #  reconstruction uses real names; map them here so the sizes can be
    #  compared at all.
    "FUN_0000a7dc": "BuildSector",      #  the FAT16 sector generator
    "FUN_00009cb8": "WriteRequest",     #  host write, progress, restart
    "FUN_00009004": "RunNbd",           #  the NBD request loop
    "FUN_0000a194": "AddRootText",      #  add entries to the tree
    "FUN_0000a048": "ReadDir",          #  build the entry list
    "FUN_00009710": "SetUniqueNames",   #  "~N" disambiguation
    "FUN_00009340": "Supervisor",       #  fork/waitpid loop
    "FUN_00009444": "ShortNameLength",
    "FUN_00009468": "SameBaseName",
    "FUN_00009938": "NewEntryBlock",
    "FUN_000096c0": "IsNameChar",
    "FUN_0000959c": "ExpandName",
    "FUN_00009960": "CopyShortName",
    "FUN_000095f8": "ShortNameChecksum",
    "FUN_000099f8": "NewNode",
    "FUN_00009628": "AttachNode",
    "FUN_00009b4c": "AddFileEntry",
    "FUN_00009aac": "AddDirEntry",
    "FUN_00009bfc": "NormalisePath",
    "FUN_000097f0": "SendStartMessage",
    "FUN_000098cc": "SendClearMessage",
    "FUN_00008ea0": "NbdRead",
    "FUN_00008f7c": "NbdWrite",
    "FUN_0000a448": "SplitDateTime",
    "FUN_0000a3a8": "MountTree",
    "FUN_0000ab14": "StatEntry",
    "FUN_00008c74": "Swap64",
    "FUN_00008cbc": "SetLunActive",
    "FUN_00008d04": "Uf2Log",
    "FUN_00008da0": "NbdIoctl",
    "FUN_00008df0": "NbdChild",
    "FUN_00008e48": "WriteAll",
    "FUN_00008f24": "ReadAll",
}


def ghidra_funcs(path):
    out = {}
    t = open(path, encoding="utf8").read()
    for m in FUNC_RE.finditer(t):
        out[m.group(1)] = (int(m.group(2)), len(m.group(3)))
    return out


def c_body(text, name):
    m = re.search(r"\b%s\s*\([^)]*\)\s*\{" % re.escape(name), text)
    if not m:
        return None
    depth, i = 1, m.end()
    while i < len(text) and depth:
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
        i += 1
    return text[m.start():i]


def static_helpers(text):
    """Map helper name -> body size for every `static ... name(...) {` in the file.

    These are the shared implementations (Send3, Send20, IntTacho, ...).
    A function that calls one of them is not a stub, it just delegates the
    duplicated part -- Ghidra prints that part once per opcode.
    """
    out = {}
    for m in re.finditer(r"static\s+[\w\s\*]+?\b(\w+)\s*\([^;{]*\)\s*\{", text):
        name = m.group(1)
        body = c_body(text, name)
        if body:
            out[name] = len(body)
    return out


def measure():
    rows = []
    for stem, decs in SOURCES.items():
        rec = "reconstructed/%s.c" % stem
        if not os.path.exists(rec):
            continue
        text = open(rec, encoding="utf8").read()
        helpers = static_helpers(text)
        g = {}
        for d in decs:
            if os.path.exists(d):
                g.update(ghidra_funcs(d))
        for fn, (size, glen) in sorted(g.items(), key=lambda kv: -kv[1][0]):
            if size < 200:
                continue
            if COMPILER_RT.match(fn):
                continue
            body = c_body(text, ALIASES.get(fn, fn))
            if body is None:
                rows.append((stem, fn, size, glen, 0, "absent", ""))
                continue
            ratio = len(body) / glen if glen else 0

            #  Ghidra prints the inlined copy of a helper once per use, so
            #  a function that calls PinLow twice is missing two copies of
            #  that body.  Count occurrences, not distinct names: that is
            #  what "the same logic, factored" actually costs.
            used = []
            shared = 0
            for helper, hlen in helpers.items():
                count = len(re.findall(r"\b%s\s*\(" % re.escape(helper), body))
                if count:
                    used.append(helper)
                    shared += hlen * count
            effective = (len(body) + shared) / glen if glen else 0

            if ratio >= 0.7 or effective >= 0.7:
                tag = "ok"
            elif used:
                tag = "helper"
            elif ratio >= 0.25:
                tag = "condensed"
            else:
                tag = "stub"
            rows.append((stem, fn, size, glen, max(ratio, effective), tag,
                         ", ".join(used) if tag == "helper" else ""))
    return rows


def main():
    rows = measure()
    bad = [r for r in rows if r[5] != "ok"]

    print("%-13s %-28s %6s %7s %6s  %s" %
          ("module", "function", "bytes", "ghidra", "ratio", "status"))
    print("-" * 78)
    for stem, fn, size, glen, ratio, tag, _h in rows:
        if tag == "ok":
            continue
        print("%-13s %-28s %6d %7d %5.0f%%  %s" %
              (stem, fn, size, glen, ratio * 100, tag))
    print()

    #  Three states matter, and only one of them is a real gap:
    #    ok        body is at least 70% of the Ghidra dump
    #    written   body is shorter, but the function exists and does
    #              its work (Ghidra prints soft-float expansions and
    #              repeated cast chains that the original source does
    #              not have)
    #    absent    there is no body at all
    absent = [r for r in rows if r[5] == "absent"]
    stub = [r for r in rows if r[5] == "stub"]
    written = [r for r in rows if r[5] in ("condensed", "helper")]

    total_bytes = sum(r[2] for r in rows)
    absent_bytes = sum(r[2] for r in absent)

    print("functions measured: %d" % len(rows))
    print("  faithful (>=70%%):  %3d" % (len(rows) - len(bad)))
    print("  written, compact:   %3d" % len(written))
    print("  skeleton only:      %3d" % len(stub))
    print("  not written:        %3d  (%d of %d bytes, %.1f%%)" %
          (len(absent), absent_bytes, total_bytes,
           100.0 * absent_bytes / total_bytes if total_bytes else 0))
    print("  code covered: %.1f%%" %
          (100.0 * (total_bytes - absent_bytes) / total_bytes if total_bytes else 0))

    if "--md" in sys.argv:
        path = sys.argv[sys.argv.index("--md") + 1]
        L = []
        L.append("# Верность восстановления по функциям\n")
        L.append("Считается автоматически: `tools/measure_fidelity.py`.\n")
        L.append("Сравнивается размер тела функции в моём C и в выводе Ghidra.")
        L.append("100% — дословный перевод, меньше — упрощение.\n")
        L.append("Важно: «сокращено» почти всегда означает, что Ghidra")
        L.append("развернула вызовы soft-float и цепочки приведений, которых в")
        L.append("исходнике нет.\n")
        L.append("Статус «нет» значит «не переписано в `reconstructed/`», а не")
        L.append("«потеряно»: эти функции есть в официальном исходнике LEGO в")
        L.append("`original/` и при сборке берутся оттуда. Пропуск считается")
        L.append("только там, где модуля нет в официальном дереве, — это")
        L.append("проверяет `tools/coverage.py`, и там покрытие 100%. Почти все")
        L.append("«нет» ниже — это `libc_ui`, `libc_com`, `libc_input`,")
        L.append("`libc_output`, `validate` и `d_usbdev`, которые целиком есть в")
        L.append("`original/`.\n")
        L.append("| всего функций | дословно | написано компактно | не написано |")
        L.append("|---|---:|---:|---:|")
        L.append("| %d | %d | %d | %d |" %
                 (len(rows), len(rows) - len(bad), len(written), len(absent)))
        L.append("")
        L.append("Покрытие кода: **%.1f%%** (%d из %d байт).\n" %
                 (100.0 * (total_bytes - absent_bytes) / total_bytes
                  if total_bytes else 0,
                  total_bytes - absent_bytes, total_bytes))
        L.append("| модуль | функция | байт | Ghidra, симв. | верность | статус |")
        L.append("|---|---|---:|---:|---:|---|")
        for stem, fn, size, glen, ratio, tag, helper in rows:
            note = {"ok": "ок", "condensed": "сокращено",
                    "stub": "каркас", "absent": "**нет**"}.get(tag, tag)
            if helper:
                note = "через `%s`" % helper
            L.append("| %s | `%s` | %d | %d | %.0f%% | %s |" %
                     (stem, fn, size, glen, ratio * 100, note))
        L.append("")
        L.append("## Как читать таблицу")
        L.append("")
        L.append("`байт` - размер функции в `.ko`, `Ghidra` - длина её тела в выводе")
        L.append("декомпилятора, `верность` - отношение.")
        L.append("")
        L.append("* **ок** - перевод близок к дословному (>= 70%), либо функция")
        L.append("  целиком делегирует общий `static`-хелпер, и Ghidra просто")
        L.append("  печатает его копию на каждую ветку (`IntA..IntD` -> `IntTacho`).")
        L.append("* **сокращено** - логика та же, но записана компактнее: циклы")
        L.append("  вместо развёрнутых копий, общие проверки вынесены.")
        L.append("* **через `X`** - тело короткое, потому что повторяющийся кусок")
        L.append("  вынесен в хелпер; сам хелпер идёт отдельной строкой.")
        L.append("* **нет** - функции в исходнике нет.")
        L.append("")
        L.append("### d_usbdev")
        L.append("")
        L.append("Модуль на 97 функций, из них около 80 - стоковый gadget-стек")
        L.append("Linux 2.6.33 (`f_mass_storage` и `composite`), вкомпилированный")
        L.append("LEGO в один `.ko`. Восстановлен весь слой LEGO: `/dev/lms_usbdev`,")
        L.append("общие буферы, драйвер функции `rudolf`, композитное устройство")
        L.append("`zero`, `init_module`/`cleanup_module`. Стоковые функции")
        L.append("перечислены с размерами в конце `reconstructed/d_usbdev.c`, но")
        L.append("намеренно не переписывались: логики LEGO в них нет, и")
        L.append("реконструировать их значило бы выдумывать код, который и так")
        L.append("есть в ядре.")
        L.append("")
        L.append("### libc_com")
        L.append("")
        L.append("Библиотека на 378 функций и 148 КБ кода - самая большая в")
        L.append("прошивке. Сделан весь слой `cCom` (почтовые ящики, каналы,")
        L.append("USB-транспорт, `COM_GET`/`COM_SET`, загрузка файлов,")
        L.append("`cComUpdate`/`cComTxUpdate`) и весь протокол daisy chain")
        L.append("(`cDaisy*`). Не сделаны `cComSystemCommand` (12 КБ, конечный")
        L.append("автомат загрузки прошивки), Bluetooth (56 функций), WiFi (99),")
        L.append("мост I2C к PIC (15) и md5/os-хелперы. Полный список с")
        L.append("размерами - в конце `reconstructed/libc_com.c`.")
        L.append("")
        L.append("### libc_input")
        L.append("")
        L.append("94 символа, из них около 30 - soft-float рантайм GCC")
        L.append("(`__aeabi_*`, `__mulsf3`, ...), он исключён из подсчёта.")
        L.append("Сделаны база типов датчиков (парсер `.rcf`), обвязка портов,")
        L.append("`cInputSetDeviceType`, аналоговые счётчики и байткод-обёртки.")
        L.append("Не сделаны `cInputDevice` (10 КБ), `cInputGetData` (4.3 КБ),")
        L.append("`cInputDcmUpdate` (3 КБ) и разбор цвета.")
        L.append("")
        L.append("### libc_memory")
        L.append("")
        L.append("Модуль закрыт целиком, кроме soft-float рантайма компилятора.")
        L.append("Таблица хэндлов (5 пулов по 500), выделение и освобождение,")
        L.append("`cMemoryResize`, учёт свободного места через `statvfs`,")
        L.append("загрузка/сохранение `lastrun.rcf`, проверка имени файла.")
        L.append("")
        L.append("Диспетчеры байткода: `cMemoryFile` (97%), `cMemoryArray`")
        L.append("(91%), `cMemoryFileName` (98%).")
        L.append("")
        L.append("Слой браузера: `cMemoryOpenFolder`/`CloseFolder`/")
        L.append("`GetFolderItems`, `cMemorySortEntry` с избранными папками и")
        L.append("ранжированием расширений, `cMemoryGetItem*`, `GetIcon`,")
        L.append("`GetImage`, `cMemoryFilename`, `cMemoryGetMediaName` (SD/USB")
        L.append("через `/proc/mounts`) и кэш последних файлов.")
        L.append("")
        L.append("### lms2012 (сама VM)")
        L.append("")
        L.append("Сделан декодер параметров `PrimParPointer` (107% - точнее")
        L.append("Ghidra, потому что развёрнуты все ветки), `PrimParAdvance`,")
        L.append("указатель инструкции, идентификаторы, таймер, лог ошибок и")
        L.append("`ValidateString`. Схема кодирования параметров описана в")
        L.append("`docs/OPCODES.md`. Не сделаны планировщик (`mSchedInit`,")
        L.append("`ProgramReset`), `Strings` и `ExecuteByteCode`.")
        L.append("")
        L.append("### c_branch / c_compare / c_math / c_move / c_timer")
        L.append("")
        L.append("Обработчики байткода. `c_branch`, `c_compare` и `c_math`")
        L.append("переписаны целиком (функции мелкие, поэтому в таблицу")
        L.append("попадают только те, что ≥ 200 байт). `c_move` переписан")
        L.append("целиком, но F->целое записаны компактнее Ghidra: там вызовы")
        L.append("`__aeabi_dcmpun`/`f2iz`, у меня обычное сравнение с NaN.")
        L.append("`c_timer` переписан целиком.")
        L.append("")
        L.append("### validate")
        L.append("")
        L.append("Сделаны `cValidateProgram` (обход образа и таблицы")
        L.append("объектов), `cValidateCheckAlignment`, индекс ошибки и")
        L.append("инициализация, `cValidateBytecode` - пошаговая проверка")
        L.append("инструкции с разбором операндов (вынесен в `ReadOperand`,")
        L.append("в оригинале он продублирован дважды, поэтому 40% по телу")
        L.append("и 119% с учётом хелпера). Не сделан только дизассемблер:")
        L.append("`cValidateDisassemble` (5.5 КБ) и `ShowOpcode`.")
        L.append("")
        L.append("### uf2d")
        L.append("")
        L.append("Сделаны супервизор с перезапуском NBD, транспорт NBD,")
        L.append("логирование в `/dev/kmsg`, `SetLunActive`, безопасные")
        L.append("`read`/`write` и хелперы имён FAT (8.3, контрольная сумма).")
        L.append("Не сделан генератор тома `BuildSector` (1.2 КБ) и обход")
        L.append("каталогов - это то, что делает листинг медленным.")
        L.append("")
        L.append("### libc_ui")
        L.append("")
        L.append("Самый большой модуль (140 функций, 110 КБ). Сделан весь слой")
        L.append("отрисовки: панель 178x128, 1 бит на пиксель, строка 23 байта,")
        L.append("размер 0xB80; `dLcdDrawPixel`, `dLcdDrawLine`, `dLcdDrawDotLine`,")
        L.append("`dLcdDrawPicture`, `dLcdDrawChar`, `dLcdRect`, `dLcdFlodfill`")
        L.append("(это заливка по семени, а не прямоугольник), `dLcdPlotPoints`,")
        L.append("`dLcdPlotLines`, `dLcdExec`, `dLcdInit`, а также LED, `cUiInit`,")
        L.append("`cUiExit` и верхняя строка статуса.")
        L.append("")
        L.append("Низкие проценты у пиксельных функций - это счёт по телу: в")
        L.append("оригинале математика пикселя вставлена в каждую функцию копией,")
        L.append("здесь она вынесена в `dLcdDrawPixel`. То же, что `IntTacho` в")
        L.append("`d_pwm`.")
        L.append("")
        L.append("Не сделаны виджеты: `cUiBrowser` (15 КБ), `cUiDraw` (11.5 КБ),")
        L.append("`cUiRead` (5 КБ), `cUiKeyboard` (4.5 КБ), `cUiTextbox`,")
        L.append("`cUiNotification`, `cUiQuestion` и остальное меню.")
        open(path, "w", encoding="utf8").write("\n".join(L) + "\n")
        print("wrote", path)


if __name__ == "__main__":
    main()
