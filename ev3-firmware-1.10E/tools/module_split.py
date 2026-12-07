"""Produce docs/MODULE-SPLIT.md: for every changed module, which
functions can be taken from the official 1.04 source and which must come
from the 1.10E reconstruction.

The decision uses the symbol tables of the binaries (reliable) rather than
string matching (misled by stripped debug prints).
"""
import os, re, glob, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REF = os.path.join(ROOT, "original-1.04")
DEC = os.path.join(ROOT, "decompiled")

MODULES = [
    ("libc_ui",     "c_ui",     "libinfo/libc_ui.txt"),
    ("libc_com",    "c_com",    "libinfo/libc_com.txt"),
    ("libc_input",  "c_input",  "libinfo/libc_input.txt"),
    ("libc_memory", "c_memory", "libinfo/libc_memory.txt"),
    ("d_uart",      "d_uart",   "modinfo/d_uart.txt"),
    ("d_usbdev",    "d_usbdev", "modinfo/d_usbdev.txt"),
    ("d_pwm",       "d_pwm",    "modinfo/d_pwm.txt"),
    ("d_analog",    "d_analog", "modinfo/d_analog.txt"),
    ("d_iic",       "d_iic",    "modinfo/d_iic.txt"),
    ("d_sound",     "d_sound",  "modinfo/d_sound.txt"),
    ("d_ui",        "d_ui",     "modinfo/d_ui.txt"),
    ("d_power",     "d_power",  "modinfo/d_power.txt"),
    ("d_bt",        "d_bt",     "modinfo/d_bt.txt"),
    ("d_usbhost",   "d_usbhost","modinfo/d_usbhost.txt"),
]

STUB = re.compile(r"^(_init|_fini|frame_dummy|call_gmon_start|"
                  r"__do_global_dtors_aux|__.*|_GLOBAL.*|stat|statvfs)$")


def mask(text):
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


def source_funcs(dirname):
    head = re.compile(
        r"^[ \t]*(?:static[ \t]+)?[A-Za-z_][\w \t\*]*?[ \t\*]"
        r"([A-Za-z_]\w*)[ \t]*\([^;{]*\)[ \t]*\n\{", re.M)
    names = set()
    for path in glob.glob(os.path.join(REF, dirname, "*.c")):
        text = open(path, encoding="utf8", errors="replace").read()
        text = text.replace("\r\n", "\n").replace("\r", "\n")
        for m in head.finditer(mask(text)):
            names.add(m.group(1))
    return names


def binary_funcs(dump):
    path = os.path.join(DEC, dump)
    if not os.path.exists(path):
        return None
    syms = {}
    for line in open(path, encoding="utf8", errors="replace"):
        m = re.match(r"\s+(\w+)\s+(\d+) bytes", line)
        if m:
            syms[m.group(1)] = int(m.group(2))
    return syms


def main():
    lines = []
    lines.append("# Что брать из официального кода, а что восстанавливать\n")
    lines.append("Разбивка по модулям, которые в 1.10E изменились. Решение "
                 "принято по\nтаблицам символов бинарников, а не по строкам: "
                 "отладочные `printk`\nв 1.10E вырезаны, и сверка по строкам "
                 "помечает изменённой почти\nкаждую функцию.\n")
    lines.append("| модуль | всего | из оригинала | только 1.10E | только 1.04 |")
    lines.append("|---|---:|---:|---:|---:|")

    details = []

    for mod, dirname, dump in MODULES:
        b = binary_funcs(dump)
        if b is None:
            continue
        s = source_funcs(dirname)

        bset = {n for n in b if not STUB.match(n)}
        sset = {n for n in s if not STUB.match(n)}

        both = bset & sset
        only_b = bset - sset
        only_s = sset - bset

        lines.append("| `%s` | %d | %d | %d | %d |" %
                     (mod, len(bset), len(both), len(only_b), len(only_s)))

        details.append((mod, sorted(only_b, key=lambda n: -b[n]),
                        sorted(only_s), both, b))

    lines.append("")
    lines.append("«из оригинала» — функция есть и в 1.04, и в 1.10E: "
                 "официальный текст\nгодится как спецификация (с поправкой на "
                 "снятые отладочные строки).\n")
    lines.append("«только 1.10E» — в официальном дереве отсутствует: это "
                 "надо брать из\n`reconstructed/`.\n")

    for mod, only_b, only_s, both, b in details:
        if not only_b and not only_s:
            continue
        lines.append("## `%s`\n" % mod)

        if only_b:
            total = sum(b[n] for n in only_b)
            lines.append("### Только в 1.10E — восстанавливать (%d функций, "
                         "%d байт)\n" % (len(only_b), total))
            lines.append("| функция | байт |")
            lines.append("|---|---:|")
            for n in only_b:
                lines.append("| `%s` | %d |" % (n, b[n]))
            lines.append("")

        if only_s:
            lines.append("### Только в 1.04 — в 1.10E удалено (%d)\n"
                         % len(only_s))
            lines.append(", ".join("`%s`" % n for n in only_s))
            lines.append("")

    path = os.path.join(ROOT, "docs", "MODULE-SPLIT.md")
    open(path, "w", encoding="utf8", newline="\n").write("\n".join(lines) + "\n")
    print("написано:", path)
    print()
    for mod, only_b, only_s, both, b in details:
        if only_b or only_s:
            print("%-12s из оригинала %3d, только 1.10E %3d (%d байт), "
                  "удалено %d" %
                  (mod, len(both), len(only_b),
                   sum(b[n] for n in only_b), len(only_s)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
