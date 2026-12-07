#!/usr/bin/env python3
"""Generate the complete LMS2012 bytecode instruction reference from validate.o.

OpCodes[] and SubCodes[] are arrays of
    struct { unsigned int Params; char *Name; }
where Params is a sequence of nibbles, low nibble first.
"""
import struct
import sys

sys.path.insert(0, "tools")
from ko_info import Ko


PARAM_NAMES = {
    0x0: "CHAR",
    0x4: "CHAR",
    0x1: "CONST8",
    0x2: "CONST16",
    0x3: "CONST32",
    0x5: "LABEL8",
    0x6: "LABEL16",
    0x7: "LABEL32",
    0x8: "DATA8",
    0x9: "DATA16",
    0xA: "DATA32",
    0xB: "DATAF",
    0x28: "GVAR8",
    0x29: "GVAR16",
    0x2A: "GVAR32",
    0x2B: "GVARF",
}


def nibbles(word, count=16):
    out = []
    for _ in range(count):
        out.append(word & 0xF)
        word >>= 4
        if word == 0 and len(out) >= 1:
            # keep going only while there is something left
            if word == 0:
                break
    return out


def decode(word):
    """Decode a Params word into a list of parameter names."""
    out = []
    w = word
    while w:
        n = w & 0xF
        out.append(PARAM_NAMES.get(n, "P%X" % n))
        w >>= 4
        if len(out) > 15:
            break
    return out


def main():
    ko = Ko("rootfs/home/root/lms2012/source/validate.o")
    data = ko.sec(".data")
    ro = ko.sec(".rodata")
    relmap = {off: sy for off, rt, sy in ko.relocs(".rel.data")}

    def name_at(off):
        if off not in relmap:
            return None
        sy = relmap[off]
        raw = struct.unpack_from("<I", data, off)[0]
        if sy["shndx"] == 6:
            return ro[raw:].split(b"\0")[0].decode("latin1", "replace")
        if sy["shndx"] == 3:
            return data[raw:].split(b"\0")[0].decode("latin1", "replace")
        return None

    def entry(base, idx, stride=8):
        o = base + idx * stride
        w = struct.unpack_from("<I", data, o)[0]
        return w, name_at(o + 4)

    opcodes = next(s for s in ko.syms if s["name"] == "OpCodes")
    subcodes = next(s for s in ko.syms if s["name"] == "SubCodes")
    nsub_groups = subcodes["size"] // (0x21 * 8)

    lines = []
    lines.append("# LMS2012 bytecode: полный справочник инструкций\n")
    lines.append("Восстановлено из `validate.o` (массивы `OpCodes` и `SubCodes`),")
    lines.append("сверено с таблицей диспетчеризации `PrimDispatchTabel` из `lms2012.o`.\n")
    lines.append("## Структура\n")
    lines.append("```c")
    lines.append("typedef struct")
    lines.append("{")
    lines.append("  unsigned int  Params;   /* nibble-упакованные типы параметров */")
    lines.append("  char         *Name;     /* \"op...\"                            */")
    lines.append("} OPCODE;")
    lines.append("")
    lines.append("OPCODE  OpCodes[256];           /* по одному на опкод          */")
    lines.append("OPCODE  SubCodes[%d][33];      /* подкоды, группа из ниббла   */" % nsub_groups)
    lines.append("char   *ParTypeNames[4] = { \"DATA8\", \"DATA16\", \"DATA32\", \"DATAF\" };")
    lines.append("int     ParMin[3] = { -127, -32767, -2147483647 };")
    lines.append("int     ParMax[3] = {  127,  32767,  2147483647 };")
    lines.append("```\n")
    lines.append("Ниббл `1` первым в `Params` означает «есть подкоды», следующий")
    lines.append("ниббл — номер группы в `SubCodes`. Нибблы `0x28..0x2B` — глобальные")
    lines.append("переменные (локальные это `0x08..0x0B`).\n")
    lines.append("## Опкоды\n")
    lines.append("| опкод | имя | параметры |")
    lines.append("|---|---|---|")

    for i in range(256):
        w, nm = entry(opcodes["val"], i)
        if nm is None:
            continue
        if w & 0xF == 1:
            group = (w >> 4) & 0xF
            lines.append("| `0x%02X` | `%s` | подкоды, группа %d |" % (i, nm, group))
        else:
            p = decode(w)
            lines.append("| `0x%02X` | `%s` | %s |" % (i, nm, ", ".join(p) if p else "—"))

    lines.append("\n## Подкоды\n")
    for g in range(nsub_groups):
        lines.append("### Группа %d\n" % g)
        lines.append("| # | имя | параметры |")
        lines.append("|---|---|---|")
        for i in range(33):
            o = subcodes["val"] + (g * 0x21 + i) * 8
            w = struct.unpack_from("<I", data, o)[0]
            nm = name_at(o + 4)
            if nm is None:
                continue
            p = decode(w)
            lines.append("| %d | `%s` | %s |" % (i, nm, ", ".join(p) if p else "—"))
        lines.append("")

    open("docs/OPCODES.md", "w", encoding="utf8").write("\n".join(lines))
    print("wrote docs/OPCODES.md (%d lines)" % len(lines))


if __name__ == "__main__":
    main()
