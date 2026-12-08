#!/usr/bin/env python3
"""Verify the bytecode tables in original/lms2012/bytecodes.c against the
opcode table compiled into validate.o.

This is the one table where a silent difference would break every program:
each entry carries the nibble-packed parameter types of one opcode, and
the VM uses them to decode operands.  If 1.10E changed a parameter nibble
-- and MakeCode support is exactly the kind of change that would -- then
building from the official 1.04 text would produce a VM that misreads
programs.

So both sides are read independently:

  * the source: every OC(name, p1..p8) and SC(format, sub, p1..p8) call,
    with the value computed the way the macro computes it,
  * the binary: the OPCODE arrays in validate.o, where each entry is
    { u32 Pars; char *Name; } and the name is resolved through the
    relocation to .rodata.

Entries are matched by name, not by index, so an opcode inserted in the
middle cannot hide a shift.

Usage:  python tools/verify_opcodes.py [-v]
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE = os.path.join(ROOT, "original", "lms2012", "bytecodes.c")
OBJECT = os.path.join(ROOT, "rootfs", "home", "root", "lms2012", "source",
                      "validate.o")

OC = re.compile(r"\bOC\s*\(\s*(\w+)\s*,([^)]*)\)", re.S)
SC = re.compile(r"\bSC\s*\(\s*(\w+)\s*,\s*(\w+)\s*,([^)]*)\)", re.S)


def elf(path):
    """sections, symbols and relocations of an ELF32 little-endian object."""
    data = open(path, "rb").read()
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    sh = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize)
          for i in range(shnum)]
    strtab = data[sh[shstrndx][4]:sh[shstrndx][4] + sh[shstrndx][5]]
    names = [strtab[s[0]:].split(b"\0")[0].decode("latin1") for s in sh]

    sections = {}
    for i, name in enumerate(names):
        if sh[i][1] == 8:                 # SHT_NOBITS
            sections[name] = b""
        else:
            sections[name] = data[sh[i][4]:sh[i][4] + sh[i][5]]

    symbols = {}
    for i, name in enumerate(names):
        if name != ".symtab":
            continue
        symstr = sh[i + 1]
        for k in range(sh[i][5] // 16):
            nm, val, size, info, other, shndx = struct.unpack_from(
                "<IIIBBH", data, sh[i][4] + k * 16)
            sname = data[symstr[4] + nm:].split(b"\0")[0].decode("latin1")
            if sname and shndx and shndx < len(names):
                symbols[sname] = (val, size, names[shndx])

    relocs = {}
    for i, name in enumerate(names):
        if not name.startswith(".rel."):
            continue
        target = name[5:]
        entries = []
        for k in range(sh[i][5] // 8):
            offset, info = struct.unpack_from("<II", data, sh[i][4] + k * 8)
            symidx = info >> 8
            entries.append((offset, symidx))
        #  Resolve symbol indexes through .symtab.
        table = []
        for offset, symidx in entries:
            table.append((offset, symidx))
        relocs[target] = table
    return data, sections, symbols, relocs, names, sh


def symbol_name(data, sh, names, symidx):
    """Name of .symtab entry <symidx>."""
    for i, name in enumerate(names):
        if name == ".symtab":
            symstr = sh[i + 1]
            nm = struct.unpack_from("<I", data, sh[i][4] + symidx * 16)[0]
            return data[symstr[4] + nm:].split(b"\0")[0].decode("latin1")
    return ""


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
        out.append(text[i])
        i += 1
    return "".join(out)


SAFE = re.compile(r"^[\d\s+\-*/%()<>&|~^xXa-fA-F]+$")


def tokenize(expr):
    """Split a constant expression into ('name'|'number'|'op', text)."""
    out = []
    i, n = 0, len(expr)
    while i < n:
        c = expr[i]
        if c.isalpha() or c == "_":
            j = i + 1
            while j < n and (expr[j].isalnum() or expr[j] == "_"):
                j += 1
            out.append(("name", expr[i:j]))
            i = j
            continue
        if c.isdigit():
            j = i + 1
            while j < n and (expr[j].isalnum() or expr[j] in "xX"):
                j += 1
            out.append(("number", expr[i:j]))
            i = j
            continue
        if c in " \t":
            i += 1
            continue
        out.append(("op", c))
        i += 1
    return out


def evaluate(expr, known):
    """Value of a simple constant expression, or None.

    Names are resolved with a tokenizer rather than a regex: "DATA_8" ends
    in a digit and "0x08" starts with one, so any pattern that treats
    digits and letters separately gets one of the two wrong.
    """
    pieces = tokenize(expr)
    out = []
    for kind, text in pieces:
        if kind == "name":
            if text not in known:
                return None
            out.append("(%d)" % known[text])
        elif kind == "number":
            try:
                out.append("(%d)" % int(text, 0))
            except ValueError:
                return None
        else:
            if text not in "+-*/%()<>&|~^":
                return None
            out.append(text)
    try:
        return int(eval(" ".join(out), {"__builtins__": {}}, {}))
    except Exception:
        return None


def constants():
    """Every object-like #define and enum constant in lms2012's headers.

    The two are kept apart on purpose.  bytecodes.c contains

        enum { ..., FILENAME_SUBP = 16, ... };
        #define FILENAME_SUBP   ARRAY_SUBP      // = 12

    so for the table entries the #define wins, exactly as the preprocessor
    makes it win.  Merging the two into one dict would keep the enum value
    and silently produce a wrong parameter nibble.
    """
    base = os.path.dirname(SOURCE)
    enum_vals = {}
    macros = {}

    texts = []
    for name in sorted(os.listdir(base)):
        if name.endswith((".h", ".c")):
            texts.append(strip_comments(
                open(os.path.join(base, name), encoding="utf8",
                     errors="replace").read()))

    #  Enums first: DATA_8 and friends live there.
    for text in texts:
        for block in re.finditer(r"\benum\b[^{;]*\{([^}]*)\}", text):
            value = -1
            for item in block.group(1).split(","):
                item = item.strip()
                if not item:
                    continue
                if "=" in item:
                    name, expr = item.split("=", 1)
                    got = evaluate(expr.strip(),
                                   {**enum_vals, **macros})
                    value = got
                else:
                    name = item
                    value = None if value is None else value + 1
                name = name.strip()
                if re.match(r"^[A-Za-z_]\w*$", name) and value is not None:
                    enum_vals[name] = value

    #  Then the object-like macros, a few passes so chains resolve.
    #  A function-like macro has the parenthesis directly after the name
    #  (#define OC(OpCode,...)), an object-like one has whitespace first
    #  (#define PAR8 (PAR + DATA_8)), so requiring the space is what tells
    #  them apart without a C preprocessor.
    for _ in range(6):
        view = {**enum_vals, **macros}
        for text in texts:
            for match in re.finditer(
                    r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+([^\n]+)$",
                    text, re.M):
                name, expr = match.group(1), match.group(2).strip()
                if name in macros:
                    continue
                got = evaluate(expr, view)
                if got is not None:
                    macros[name] = got
                    view[name] = got

    return {**enum_vals, **macros}


def parse_source():
    """name -> pars, for both tables."""
    text = open(SOURCE, encoding="utf8", errors="replace").read()
    text = strip_comments(text)
    known = constants()

    #  Drop the #define blocks, including their backslash continuations:
    #  the macro definition itself is "OC(OpCode,Par1,...)" and must not
    #  be read as a table entry.
    lines = []
    skipping = False
    for line in text.split("\n"):
        if skipping:
            skipping = line.rstrip().endswith("\\")
            lines.append("")
            continue
        if line.lstrip().startswith("#"):
            skipping = line.rstrip().endswith("\\")
            lines.append("")
            continue
        lines.append(line)
    text = "\n".join(lines)

    def pars(params):
        value = 0
        for i, p in enumerate(params[:8]):
            got = evaluate(p, known)
            if got is None:
                raise SystemExit("не разобрал параметр %r" % p)
            value |= (got & 0xF) << (4 * i)
        return value

    opcodes = {}
    for match in OC.finditer(text):
        params = [p.strip() for p in match.group(2).split(",")]
        opcodes[match.group(1)] = pars([p for p in params if p])

    subcodes = {}
    for match in SC.finditer(text):
        params = [p.strip() for p in match.group(3).split(",")]
        subcodes[(match.group(1), match.group(2))] = pars([p for p in params if p])

    return opcodes, subcodes


def binary_table(data, sections, symbols, relocs, names, sh, symbol,
                 count):
    """[(index, name, pars)] for an OPCODE array of <count> entries.

    The index is the slot in the array, so an empty slot in the middle
    cannot shift the comparison.  <name> is "" for an unused slot.
    """
    if symbol not in symbols:
        return None
    base, size, section = symbols[symbol]
    blob = sections[section]
    rel = dict(relocs.get(section, []))
    rodata = sections.get(".rodata", b"")

    out = []
    for i in range(count):
        offset = base + i * 8
        if offset + 8 > len(blob):
            break
        pars = struct.unpack_from("<I", blob, offset)[0]
        pointer = struct.unpack_from("<I", blob, offset + 4)[0]
        symidx = rel.get(offset + 4)
        name = ""
        if symidx is not None:
            name = symbol_name(data, sh, names, symidx)
        elif pointer:
            name = rodata[pointer:].split(b"\0")[0].decode("latin1")
        if name == "0":
            name = ""
        out.append((i, name, pars))
    return out


def main():
    verbose = "-v" in sys.argv

    if not os.path.exists(SOURCE):
        sys.exit("нет исходника: %s" % SOURCE)
    if not os.path.exists(OBJECT):
        sys.exit("нет объектного файла: %s" % OBJECT)

    src_op, src_sub = parse_source()
    data, sections, symbols, relocs, names, sh = elf(OBJECT)

    bin_op = binary_table(data, sections, symbols, relocs, names, sh,
                          "OpCodes", 256)
    if bin_op is None:
        sys.exit("в validate.o нет OpCodes")

    #  ---- opcodes ---------------------------------------------------
    print("OpCodes: в исходнике %d, в validate.o %d"
          % (len(src_op), len([e for e in bin_op if e[1]])))

    bad = []
    seen = set()
    for index, name, pars in bin_op:
        if not name:
            continue
        seen.add(name)
        if name not in src_op:
            bad.append((name, None, pars, "нет в исходнике"))
        elif src_op[name] != pars:
            bad.append((name, src_op[name], pars, "разные параметры"))

    missing = sorted(set(src_op) - seen)

    ok = len(seen) - len([b for b in bad if b[3] == "разные параметры"])
    print("  совпало по имени и параметрам: %d" % ok)
    print("  нет в исходнике:               %d"
          % len([b for b in bad if b[3] == "нет в исходнике"]))
    print("  различаются параметрами:       %d"
          % len([b for b in bad if b[3] == "разные параметры"]))
    print("  есть в исходнике, нет в .o:    %d" % len(missing))

    for name, mine, theirs, why in bad:
        if why == "нет в исходнике":
            print("    %-22s .o=0x%08X  %s" % (name, theirs, why))
        else:
            print("    %-22s исходник=0x%08X .o=0x%08X  %s"
                  % (name, mine, theirs, why))
    for name in missing[:20]:
        print("    %-22s только в исходнике" % name)

    #  ---- sub codes --------------------------------------------------
    #  A 2D array; the symbol size tells the number of formats.
    sub_size = symbols.get("SubCodes", (0, 0, ""))[1]
    nfmt = sub_size // (0x21 * 8) if sub_size else 0
    bin_sub = binary_table(data, sections, symbols, relocs, names, sh,
                           "SubCodes", nfmt * 0x21)

    sub_bad = []
    sub_missing = []          # in the binary, not in bytecodes.c
    if bin_sub is not None:
        known = constants()
        expected = [None] * (nfmt * 0x21)
        for (fmt, sub), pars in src_sub.items():
            if fmt not in known or sub not in known:
                continue
            index = known[fmt] * 0x21 + known[sub]
            if 0 <= index < len(expected):
                expected[index] = pars

        sub_ok = 0
        for index, name, pars in bin_sub:
            if index >= len(expected) or expected[index] is None:
                #  A named sub code in the binary with no SC(...) row in
                #  the 1.04 source is a sub code 1.10E ADDED.  Skipping it
                #  silently is how a "264 of 264" claim can be false, so it
                #  is reported and counted.
                if name:
                    sub_missing.append((index // 0x21, index % 0x21, name,
                                        pars))
                continue
            if expected[index] == pars:
                sub_ok += 1
            else:
                sub_bad.append((index // 0x21, index % 0x21,
                                expected[index], pars))

        print()
        print("SubCodes: в исходнике %d, форм %d x 0x21, сверено %d"
              % (len(src_sub), nfmt, sub_ok))
        print("  расхождений параметров: %d" % len(sub_bad))
        print("  есть в .o, НЕТ в исходнике: %d" % len(sub_missing))
        for fmt, sub, name, pars in sub_missing:
            print("    форма %d, субкод %2d  %-18s pars=0x%08X  (новый в 1.10E)"
                  % (fmt, sub, name, pars))
        for fmt, sub, mine, theirs in sub_bad[:10]:
            print("    форма %d, субкод %d: исходник=0x%08X .o=0x%08X"
                  % (fmt, sub, mine, theirs))

    problems = len(bad) + len(missing) + len(sub_bad) + len(sub_missing)
    print()
    if problems:
        print("ИТОГ: расхождений %d" % problems)
        if sub_missing:
            print("       из них %d субкодов 1.10E, которых нет в исходнике 1.04:"
                  % len(sub_missing))
            print("       %s" % ", ".join(n for _f, _s, n, _p in sub_missing))
        return 1
    print("ИТОГ: таблицы опкодов и субкодов совпадают полностью.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
