"""Search the WHOLE official tree for every function the 1.10E binaries
export.  Modules that looked 'rewritten' may simply pull in other files
(the PRU firmware for d_uart, the gadget stack for d_usbdev).
"""
import os, re, sys

TREE = r"C:\Users\romdev\AppData\Local\Temp\ev3sources"
DEC = "decompiled"

MODULES = [
    ("libc_ui",     "libinfo/libc_ui.txt"),
    ("libc_com",    "libinfo/libc_com.txt"),
    ("libc_input",  "libinfo/libc_input.txt"),
    ("libc_memory", "libinfo/libc_memory.txt"),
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


NAME = re.compile(r"\b([A-Za-z_]\w{2,})\s*\(")


def collect(paths, names):
    """Add every identifier followed by '(' that looks like a definition."""
    for p in paths:
        try:
            t = open(p, encoding="utf8", errors="replace").read()
        except Exception:
            continue
        if "(" not in t:
            continue
        t = t.replace("\r\n", "\n").replace("\r", "\n")
        c = mask(t)
        for m in NAME.finditer(c):
            names.add(m.group(1))


def main():
    names = set()
    files = []
    for dirpath, _d, fs in os.walk(TREE):
        for f in fs:
            if f.endswith((".c", ".h")):
                files.append(os.path.join(dirpath, f))

    print("файлов .c/.h в дереве: %d" % len(files))
    collect(files, names)
    print("идентификаторов-вызовов собрано: %d" % len(names))
    print()

    print("%-12s %6s %8s %8s" % ("модуль", "bin", "в дереве", "нет"))
    print("-" * 40)
    total_missing = 0
    detail = []

    for mod, dump in MODULES:
        path = os.path.join(DEC, dump)
        if not os.path.exists(path):
            continue
        syms = {}
        for line in open(path, encoding="utf8", errors="replace"):
            m = re.match(r"\s+(\w+)\s+(\d+) bytes", line)
            if m:
                syms[m.group(1)] = int(m.group(2))
        bset = {n for n in syms if not STUB.match(n)}
        missing = sorted(bset - names)
        total_missing += len(missing)
        print("%-12s %6d %8d %8d" %
              (mod, len(bset), len(bset) - len(missing), len(missing)))
        if missing:
            detail.append((mod, [(n, syms[n]) for n in missing]))

    print()
    print("всего не найдено в дереве: %d функций, %d байт" %
          (total_missing, sum(s for _m, lst in detail for _n, s in lst)))
    print()
    for mod, lst in detail:
        print("== %s ==" % mod)
        for n, s in lst:
            print("   %-32s %6d" % (n, s))
    return 0


if __name__ == "__main__":
    sys.exit(main())
