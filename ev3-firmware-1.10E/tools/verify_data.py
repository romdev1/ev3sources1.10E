#!/usr/bin/env python3
"""Compare the numeric tables in original/ with the bytes in the binary.

This is the data counterpart of verify_original.py, which only compares
function names.  A table that changed between 1.04 and 1.10E would make a
build from original/ silently wrong, so every table that can be read
unambiguously is checked byte for byte.

Only plain tables are checked:

    unsigned int   Table[12] = { 1, 2, 0x30, ... };
    unsigned char  Mask[4]   = { 0xFF, 0x0F, 0x00, 0x00 };

A table whose initialiser mentions anything but numbers and character
literals (a macro, GPx_y(), NULL, an enum name, a nested brace) is skipped
and counted, not guessed: an unclear comparison is worse than none.

The binary side comes from the ELF symbol table: the symbol gives the
address and the size, the section gives the bytes.

Usage:
  python tools/verify_data.py             # all modules
  python tools/verify_data.py d_pwm       # one module
  python tools/verify_data.py -v          # list every table
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORIG = os.path.join(ROOT, "original")
SYS = os.path.join(ROOT, "rootfs", "home", "root", "lms2012", "sys")

#  module -> (directory under original/, binary)
MODULES = {
    "lms2012": ("lms2012", "lms2012"),
    "c_com": ("c_com", "lib/libc_com.so"),
    "c_input": ("c_input", "lib/libc_input.so"),
    "c_memory": ("c_memory", "lib/libc_memory.so"),
    "c_output": ("c_output", "lib/libc_output.so"),
    "c_sound": ("c_sound", "lib/libc_sound.so"),
    "c_ui": ("c_ui", "lib/libc_ui.so"),
    "d_analog": ("d_analog", "mod/d_analog.ko"),
    "d_bt": ("d_bt", "mod/d_bt.ko"),
    "d_display": ("d_display", "mod/d_display.ko"),
    "d_iic": ("d_iic", "mod/d_iic.ko"),
    "d_power": ("d_power", "mod/d_power.ko"),
    "d_ppboard": ("d_ppboard", "mod/d_ppboard.ko"),
    "d_pwm": ("d_pwm", "mod/d_pwm.ko"),
    "d_sound": ("d_sound", "mod/d_sound.ko"),
    "d_uart": ("d_uart", "mod/d_uart.ko"),
    "d_ui": ("d_ui", "mod/d_ui.ko"),
    "d_usbdev": ("d_usbdev", "mod/d_usbdev.ko"),
    "d_usbhost": ("d_usbhost", "mod/d_usbhost.ko"),
    "validate": ("lms2012", "lms2012"),
}

#  Declared element type -> width in bytes, and how to pack it.
WIDTH = {
    "unsigned char": (1, "<B"), "signed char": (1, "<b"),
    "char": (1, "<b"), "UBYTE": (1, "<B"), "SBYTE": (1, "<b"),
    "DATA8": (1, "<B"), "SDATA8": (1, "<b"), "IMGDATA": (1, "<B"),
    "unsigned short": (2, "<H"), "signed short": (2, "<h"),
    "short": (2, "<h"), "UWORD": (2, "<H"), "SWORD": (2, "<h"),
    "DATA16": (2, "<H"), "SDATA16": (2, "<h"),
    "unsigned int": (4, "<I"), "signed int": (4, "<i"),
    "int": (4, "<i"), "unsigned long": (4, "<I"), "long": (4, "<i"),
    "ULONG": (4, "<I"), "SLONG": (4, "<i"), "DATA32": (4, "<I"),
    "SDATA32": (4, "<i"), "float": (4, "<f"), "DATAF": (4, "<f"),
    "unsigned": (4, "<I"),
}

ARRAY = re.compile(
    r"^[ \t]*(?:static[ \t]+|const[ \t]+)*"
    r"([A-Za-z_][\w \t]*?)[ \t]+"
    r"([A-Za-z_]\w*)[ \t]*\[[^\]]*\][ \t]*=[ \t]*\{([^{}]*)\}[ \t]*;",
    re.M)

NUMBER = re.compile(r"^[-+]?(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*$")
CHARLIT = re.compile(r"^'(?:\\.|[^'\\])'$")


def elf(path):
    """Return (bytes, sections, symbols) of an ELF32 little-endian file."""
    data = open(path, "rb").read()
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    sh = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize)
          for i in range(shnum)]
    strtab = data[sh[shstrndx][4]:sh[shstrndx][4] + sh[shstrndx][5]]
    names = [strtab[s[0]:].split(b"\0")[0].decode("latin1") for s in sh]

    sections = {}
    types = {}
    for i, name in enumerate(names):
        types[name] = sh[i][1]
        if sh[i][1] == 8:            # SHT_NOBITS: .bss, no bytes in the file
            sections[name] = None
            continue
        sections[name] = data[sh[i][4]:sh[i][4] + sh[i][5]]

    symbols = {}
    symtab = symstr = None
    for i, name in enumerate(names):
        if name == ".symtab":
            symtab, symstr = sh[i], sh[i + 1]
    if symtab is None:
        return data, sections, symbols

    for i in range(symtab[5] // 16):
        nm, val, size, info, other, shndx = struct.unpack_from(
            "<IIIBBH", data, symtab[4] + i * 16)
        name = data[symstr[4] + nm:].split(b"\0")[0].decode("latin1")
        if not name or shndx == 0 or shndx >= len(names):
            continue
        symbols[name] = (val, size, names[shndx])
    return data, sections, symbols


def strip_comments(text):
    out = []
    i, n = 0, len(text)
    while i < n:
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append("".join("\n" if c == "\n" else " " for c in text[i:j]))
            i = j
            continue
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if text[i] in "\"'":
            quote = text[i]
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == quote:
                    j += 1
                    break
                j += 1
            out.append(text[i:j])
            i = j
            continue
        out.append(text[i])
        i += 1
    return "".join(out)


def tables(text):
    """[(name, type, [values])] for the plain tables in <text>."""
    clean = strip_comments(text.replace("\r\n", "\n"))
    out = []
    for match in ARRAY.finditer(clean):
        ctype = " ".join(match.group(1).split())
        name = match.group(2)
        body = match.group(3).strip()
        if not body:
            continue
        if "{" in body or "}" in body:
            continue
        values = []
        ok = True
        for item in body.split(","):
            item = item.strip()
            if not item:
                continue
            if NUMBER.match(item):
                values.append(int(item.rstrip("uUlL"), 0))
            elif CHARLIT.match(item):
                inner = item[1:-1]
                if inner.startswith("\\"):
                    table = {"n": 10, "t": 9, "r": 13, "0": 0, "\\": 92,
                             "'": 39, '"': 34}
                    values.append(table.get(inner[1], 0))
                else:
                    values.append(ord(inner))
            else:
                ok = False
                break
        if ok and values:
            out.append((name, ctype, values))
    return out


def pack(ctype, values):
    spec = WIDTH.get(ctype)
    if spec is None:
        return None
    width, code = spec
    try:
        return b"".join(struct.pack(code, v) for v in values)
    except struct.error:
        return None


def compare(module, verbose):
    dirname, binary = MODULES[module]
    binary_path = os.path.join(SYS, binary.replace("/", os.sep))
    if not os.path.exists(binary_path):
        return None, "нет бинарника"

    _data, sections, symbols = elf(binary_path)
    base = os.path.join(ORIG, dirname)

    checked = 0
    skipped = 0
    bad = []

    for dirpath, _dirs, files in os.walk(base):
        for name in files:
            if not name.endswith(".c"):
                continue
            path = os.path.join(dirpath, name)
            text = open(path, encoding="utf8", errors="replace").read()
            for tname, ctype, values in tables(text):
                expected = pack(ctype, values)
                if expected is None:
                    skipped += 1
                    continue
                if tname not in symbols:
                    skipped += 1
                    continue
                address, size, section = symbols[tname]
                blob = sections.get(section, b"")
                if blob is None:
                    #  .bss: the bytes are not in the file.  A zero-filled
                    #  table belongs there; anything else would not.
                    if expected.strip(b"\0"):
                        bad.append((tname, ctype, len(values), 0,
                                    values[0], "в .bss, значит не в файле"))
                    else:
                        checked += 1
                        if verbose:
                            print("  ок        %-28s %3d x %d (.bss)" %
                                  (tname, len(values),
                                   len(expected) // len(values)))
                    continue
                if address + len(expected) > len(blob):
                    skipped += 1
                    continue
                actual = blob[address:address + len(expected)]
                if actual == expected:
                    checked += 1
                    if verbose:
                        print("  ок        %-28s %3d x %d" %
                              (tname, len(values), len(expected) // len(values)))
                else:
                    #  Where is the first difference, in elements?
                    width = len(expected) // len(values)
                    where = None
                    for k in range(len(values)):
                        piece = expected[k * width:(k + 1) * width]
                        if actual[k * width:(k + 1) * width] != piece:
                            where = k
                            break
                    bad.append((tname, ctype, len(values), where,
                                values[where] if where is not None else None,
                                int.from_bytes(
                                    actual[where * width:(where + 1) * width],
                                    "little") if where is not None else None))

    return (checked, skipped, bad), None


def main():
    verbose = "-v" in sys.argv
    only = [a for a in sys.argv[1:] if not a.startswith("-")]

    total_ok = 0
    total_skip = 0
    total_bad = 0
    unavailable = 0

    print("%-11s %6s %7s %6s  %s" %
          ("модуль", "сверено", "пропущ", "плохо", "итог"))
    print("-" * 58)

    for module in sorted(MODULES):
        if only and module not in only:
            continue
        result, error = compare(module, verbose)
        if result is None:
            #  A missing binary is not a pass: nothing was checked, so the
            #  run cannot claim success.  This used to return 0, which made
            #  "0 расхождений" mean "нечего сверять".
            unavailable += 1
            print("%-11s %6s %7s %6s  %s" % (module, "-", "-", "-", error))
            continue
        checked, skipped, bad = result
        total_ok += checked
        total_skip += skipped
        total_bad += len(bad)
        verdict = "ок" if not bad else "РАСХОЖДЕНИЕ"
        print("%-11s %6d %7d %6d  %s" %
              (module, checked, skipped, len(bad), verdict))
        for tname, ctype, count, where, mine, theirs in bad:
            print("      %s (%s, %d): элемент %d, в исходнике %r, в бинарнике %r"
                  % (tname, ctype, count, where, mine, theirs))

    print("-" * 58)
    print("сверено таблиц: %d, пропущено: %d, расхождений: %d"
          % (total_ok, total_skip, total_bad))

    if unavailable:
        print()
        print("НЕ ПРОВЕРЕНО: %d модулей — нет бинарников (нужен rootfs/)."
              % unavailable)
        print("Распакуйте ФС:  python tools/cramfs.py "
              "firmware/ev3-image-1.10e.bin 0x250000 rootfs")
        return 2

    return 1 if total_bad else 0


if __name__ == "__main__":
    sys.exit(main())
