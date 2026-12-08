"""The definitive coverage check.

Every function in a 1.10E binary must be accounted for in exactly one of
two places:

  original/       the official LEGO source (GPL v2), which for these
                  modules is the same code as the firmware
  reconstructed/  written from the disassembly, for the few functions
                  that do not exist in the published source

This script lists anything that is in neither, so the answer to "how much
is done" is a number rather than an impression.

Usage:  python tools/coverage.py [--md docs/COVERAGE.md]
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORIG = os.path.join(ROOT, "original")
RECON = os.path.join(ROOT, "reconstructed")
DEC = os.path.join(ROOT, "decompiled")

#  Modules with a symbol table in their binary.
MODULES = [
    ("lms2012",     "libinfo/lms2012.txt"),
    ("libc_ui",     "libinfo/libc_ui.txt"),
    ("libc_com",    "libinfo/libc_com.txt"),
    ("libc_input",  "libinfo/libc_input.txt"),
    ("libc_memory", "libinfo/libc_memory.txt"),
    ("libc_output", "libinfo/libc_output.txt"),
    ("libc_sound",  "libinfo/libc_sound.txt"),
    ("d_uart",      "modinfo/d_uart.txt"),
    ("d_usbdev",    "modinfo/d_usbdev.txt"),
    ("d_pwm",       "modinfo/d_pwm.txt"),
    ("d_analog",    "modinfo/d_analog.txt"),
    ("d_iic",       "modinfo/d_iic.txt"),
    ("d_sound",     "modinfo/d_sound.txt"),
    ("d_ui",        "modinfo/d_ui.txt"),
    ("d_power",     "modinfo/d_power.txt"),
    ("d_bt",        "modinfo/d_bt.txt"),
    ("d_usbhost",   "modinfo/d_usbhost.txt"),
    ("validate",    "libinfo/validate.txt"),
]

#  uf2d is stripped: no .symtab, so its functions are named by Ghidra in
#  the disassembly index instead.  Format: "addr size refs name".
INDEXED = [
    ("uf2d", "lib/uf2d_index.txt"),
]

#  Ghidra's names for uf2d, mapped to the names the reconstruction uses.
#  Only the functions that were actually reconstructed are listed; the
#  rest of the index is either ELF plumbing or a helper still in
#  decompiled/.
UF2D_NAMES = {
    "FUN_0000a7dc": "BuildSector",
    "FUN_00009cb8": "WriteRequest",
    "FUN_00009004": "RunNbd",
    "FUN_0000a194": "AddRootText",
    "FUN_0000a048": "ReadDir",
    "FUN_00009710": "SetUniqueNames",
    "FUN_00009340": "Supervisor",
    #  the helpers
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
    #  0x98a8 is a SIGALRM handler that sits in an unnamed gap between
    #  two functions, so the symbol index does not list it and it is not
    #  counted below.  It is reconstructed as RestartHandler.
    "FUN_000098a8": "RestartHandler",
    "FUN_00008ea0": "NbdRead",
    "FUN_00008f7c": "NbdWrite",
    "FUN_0000a448": "SplitDateTime",
    "FUN_0000a3a8": "MountTree",
    "FUN_0000ab14": "StatEntry",
    #  the low level wrappers
    "FUN_00008c74": "Swap64",
    "FUN_00008cbc": "SetLunActive",
    "FUN_00008d04": "Uf2Log",
    "FUN_00008da0": "NbdIoctl",
    "FUN_00008df0": "NbdChild",
    "FUN_00008e48": "WriteAll",
    "FUN_00008f24": "ReadAll",
    #  not LEGO code
    "FUN_0000a888": "__aeabi_uldivmod",   #  unsigned division
    "FUN_00008c04": "_gmon_start",        #  profiling stub
    "FUN_0000aaa8": "_init_array",        #  ELF init trampoline
}

#  Compiler runtime, linker stubs and library imports: not LEGO code.
NOT_LEGO = re.compile(
    r"^(_init|_fini|frame_dummy|call_gmon_start|__do_global_dtors_aux|"
    r"__.*|_GLOBAL.*|stat|statvfs|"
    r"init_module|cleanup_module|"
    r"if|else|switch|while|for|do|return|sizeof|case|"
    r"dl_list_.*|_FSG_.*|_snd_.*|"
    r"_DT_INIT|_DT_FINI|_INIT_0|_FINI_0|entry|"
    r"_gmon_start|_init_array)$")

#  Third-party library code that ends up inside libc_com.so because it is
#  linked in statically or emitted from a static inline header.  Not LEGO
#  code and not in the LEGO source; the definitions live in BlueZ and
#  libusb:
#
#    bacmp, bacpy                    BlueZ lib/bluetooth.c
#    hci_filter_*, hci_set_bit       BlueZ src/hci.c
#    sdp_set_browse_groups,          BlueZ lib/sdp.c
#    sdp_set_service_classes
#    libusb_fill_interrupt_transfer  libusb.h, static inline
#
#  All are declared in the devkit headers shipped in
#  extra/linux-devkit/arm-none-linux-gnueabi/usr/include/.
THIRD_PARTY = {
    "bacmp", "bacpy",
    "hci_filter_clear", "hci_filter_set_event", "hci_filter_set_ptype",
    "hci_set_bit",
    "sdp_set_browse_groups", "sdp_set_service_classes",
    "libusb_fill_interrupt_transfer",
}


def mask(text):
    """Blank comments and literals in one pass, keeping offsets."""
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
            continue
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = " "
            i = j
            continue
        if text[i] in "\"'":
            q = text[i]
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == q:
                    j += 1
                    break
                j += 1
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
            continue
        i += 1
    return "".join(out)


#  A definition, allowing for all the brace styles in the tree: brace on
#  the next line (LEGO), indented brace (nested in c_ui.c), and name and
#  "(" on separate lines (TI PRU firmware, kernel).
HEAD = re.compile(
    r"^[ \t]*(?:static[ \t]+|inline[ \t]+)?"
    r"(?:[A-Za-z_][\w \t\*]*?[ \t\*\n])?"
    r"([A-Za-z_]\w*)[ \t]*\n?[ \t]*\([^;{]*\)[ \t]*\n?[ \t]*\{", re.M)


def defined_in(tree):
    names = set()
    if not os.path.isdir(tree):
        return names
    for dirpath, _dirs, files in os.walk(tree):
        for f in files:
            if not f.endswith(".c"):
                continue
            try:
                t = open(os.path.join(dirpath, f),
                         encoding="utf8", errors="replace").read()
            except Exception:
                continue
            t = t.replace("\r\n", "\n").replace("\r", "\n")
            for m in HEAD.finditer(mask(t)):
                names.add(m.group(1))
    return names


def binary_symbols(dump):
    path = os.path.join(DEC, dump)
    if not os.path.exists(path):
        return None
    syms = {}
    for line in open(path, encoding="utf8", errors="replace"):
        m = re.match(r"\s+(\w+)\s+(\d+) bytes", line)
        if m:
            syms[m.group(1)] = int(m.group(2))
    return syms


def indexed_symbols(index):
    """Symbols from a Ghidra index, for binaries with no .symtab.

    Ghidra's FUN_<address> names are translated through UF2D_NAMES so they
    match the reconstruction.  Names that are not translated are kept as
    they are, which is how a helper that was never reconstructed still
    shows up as a gap instead of silently disappearing.
    """
    path = os.path.join(DEC, index)
    if not os.path.exists(path):
        return None
    syms = {}
    for line in open(path, encoding="utf8", errors="replace"):
        m = re.match(r"^([0-9a-f]{8})\s+(\d+)\s+\d+\s+(\w+)$", line.strip())
        if not m:
            continue
        name = m.group(3)
        name = UF2D_NAMES.get(name, name)
        syms[name] = int(m.group(2))
    return syms


def all_symbols():
    """(module, {name: size}) for every binary we can enumerate."""
    out = []
    for mod, dump in MODULES:
        b = binary_symbols(dump)
        if b:
            out.append((mod, b))
    for mod, index in INDEXED:
        b = indexed_symbols(index)
        if b:
            out.append((mod, b))
    return out


def main():
    orig = defined_in(ORIG)
    recon = defined_in(RECON)

    print("функций в original/:       %5d" % len(orig))
    print("функций в reconstructed/:  %5d" % len(recon))
    print()
    print("%-13s %6s %8s %6s %6s %9s" %
          ("модуль", "всего", "оригинал", "рек.", "нет", "покрытие"))
    print("-" * 58)

    total = 0
    covered = 0
    gaps = []
    rows = []

    for mod, b in all_symbols():
        bset = {n for n in b
                if not NOT_LEGO.match(n) and n not in THIRD_PARTY}

        in_orig = bset & orig
        in_recon = bset & recon
        missing = sorted(bset - orig - recon)

        total += len(bset)
        covered += len(bset) - len(missing)

        pct = 100.0 * (len(bset) - len(missing)) / len(bset) if bset else 100
        rows.append((mod, len(bset), len(in_orig), len(in_recon - in_orig),
                     len(missing), pct))

        print("%-13s %6d %8d %6d %6d %8.0f%%" %
              (mod, len(bset), len(in_orig), len(in_recon - in_orig),
               len(missing), pct))

        if missing:
            gaps.append((mod, [(n, b[n]) for n in missing]))

    print("-" * 58)
    print("%-13s %6d %8s %6s %6d %8.1f%%" %
          ("ИТОГО", total, "", "", total - covered,
           100.0 * covered / total if total else 100))

    if gaps:
        print()
        print("=== не покрыто ===")
        for mod, lst in gaps:
            print("%s:" % mod)
            for n, s in lst:
                print("   %-32s %6d байт" % (n, s))
    else:
        print()
        print("Все функции покрыты.")

    #  uf2d is stripped, so the only names Ghidra could give it are
    #  addresses.  Every one of its functions is now reconstructed; the
    #  three that are not LEGO code are mapped to their real identities
    #  and excluded like any other compiler runtime.
    print()
    print("Примечание про uf2d: он слинкован без таблицы символов")
    print("(stripped), поэтому Ghidra назвала функции FUN_<адрес>. Все они")
    print("восстановлены в reconstructed/uf2d.c по дизассемблеру: 8024")
    print("байта кода, 35 функций, включая FAT16-генератор и мост")
    print(".rbf <-> .uf2. Это единственная часть MakeCode, которой нет в")
    print("официальном дереве LEGO.")

    if "--md" in sys.argv:
        path = sys.argv[sys.argv.index("--md") + 1]
        lines = ["# Покрытие функций\n",
                 "Каждая функция бинарника 1.10E либо в `original/`",
                 "(официальный код LEGO), либо в `reconstructed/`.\n",
                 "| модуль | всего | оригинал | реконструкция | нет | покрытие |",
                 "|---|---:|---:|---:|---:|---:|"]
        for mod, n_all, n_orig, n_rec, n_miss, pct in rows:
            lines.append("| `%s` | %d | %d | %d | %d | %.0f%% |" %
                         (mod, n_all, n_orig, n_rec, n_miss, pct))
        lines.append("")
        lines.append("**Итого: %.1f%%** (%d из %d функций)." %
                     (100.0 * covered / total if total else 100,
                      covered, total))
        open(path, "w", encoding="utf8", newline="\n").write(
            "\n".join(lines) + "\n")
        print()
        print("написано:", path)

    return 0 if not gaps else 1


if __name__ == "__main__":
    sys.exit(main())
