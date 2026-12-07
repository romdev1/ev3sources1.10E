"""Decide, function by function, whether the official 1.04 source still
matches the 1.10E binary.

Method: every function has its own string literals (messages, file names,
format strings).  If all of a function's literals are still present in the
binary, that function almost certainly did not change; if some are gone,
it was rewritten.

This is far more reliable than comparing names, and it needs no compiler.
"""
import os, re, glob, sys, json

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORIGREF = os.path.join(ROOT, "original-1.04")
SYS = os.path.join(ROOT, "rootfs", "home", "root", "lms2012", "sys")

MODULES = [
    ("libc_com",    "c_com",    "lib/libc_com.so"),
    ("libc_input",  "c_input",  "lib/libc_input.so"),
    ("libc_memory", "c_memory", "lib/libc_memory.so"),
    ("libc_ui",     "c_ui",     "lib/libc_ui.so"),
    ("d_analog",    "d_analog", "mod/d_analog.ko"),
    ("d_bt",        "d_bt",     "mod/d_bt.ko"),
    ("d_iic",       "d_iic",    "mod/d_iic.ko"),
    ("d_power",     "d_power",  "mod/d_power.ko"),
    ("d_pwm",       "d_pwm",    "mod/d_pwm.ko"),
    ("d_sound",     "d_sound",  "mod/d_sound.ko"),
    ("d_uart",      "d_uart",   "mod/d_uart.ko"),
    ("d_ui",        "d_ui",     "mod/d_ui.ko"),
    ("d_usbdev",    "d_usbdev", "mod/d_usbdev.ko"),
    ("d_usbhost",   "d_usbhost","mod/d_usbhost.ko"),
]


def mask(text):
    """Blank comments and literals in one pass, preserving offsets."""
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


LIT = re.compile(r'"((?:\\.|[^"\\])*)"')
ESC = {"n": 10, "r": 13, "t": 9, "\\": 92, '"': 34, "'": 39, "0": 0,
       "a": 7, "b": 8, "f": 12, "v": 11}


def unescape(s):
    out = bytearray()
    i = 0
    while i < len(s):
        c = s[i]
        if c != "\\":
            out.extend(c.encode("latin1", "replace"))
            i += 1
            continue
        i += 1
        if i >= len(s):
            break
        c = s[i]
        if c in ESC:
            out.append(ESC[c])
            i += 1
        elif c == "x":
            j = i + 1
            while j < len(s) and s[j] in "0123456789abcdefABCDEF":
                j += 1
            out.append(int(s[i + 1:j] or "0", 16) & 0xFF)
            i = j
        elif c in "01234567":
            j = i
            while j < len(s) and j < i + 3 and s[j] in "01234567":
                j += 1
            out.append(int(s[i:j], 8) & 0xFF)
            i = j
        else:
            out.append(ord(c) & 0xFF)
            i += 1
    return bytes(out)


def functions(path):
    """name -> (body_text, literals)"""
    text = open(path, encoding="utf8", errors="replace").read()
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    clean = mask(text)

    head = re.compile(
        r"^[ \t]*(?:static[ \t]+)?[A-Za-z_][\w \t\*]*?[ \t\*]"
        r"([A-Za-z_]\w*)[ \t]*\([^;{]*\)[ \t]*\n\{", re.M)

    out = {}
    for m in head.finditer(clean):
        name = m.group(1)
        brace = m.end() - 1
        depth = 0
        i = brace
        while i < len(clean):
            if clean[i] == "{":
                depth += 1
            elif clean[i] == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        body = text[m.start():i + 1]
        lits = set()
        for lm in LIT.finditer(body):
            b = unescape(lm.group(1))
            if len(b) >= 5:
                lits.add(b)
        out[name] = (body, lits)
    return out


def main():
    if not os.path.isdir(ORIGREF):
        print("нет каталога original-1.04 — сначала запустите tools/import_reference.py")
        return 2

    report = {}

    for mod, dirname, rel in MODULES:
        binpath = os.path.join(SYS, rel)
        srcdir = os.path.join(ORIGREF, dirname)
        if not os.path.exists(binpath) or not os.path.isdir(srcdir):
            print("%-12s  пропущен (%s)" % (mod, "нет бинарника" if not
                  os.path.exists(binpath) else "нет исходника"))
            continue

        data = open(binpath, "rb").read()
        funcs = {}
        for path in glob.glob(os.path.join(srcdir, "*.c")):
            funcs.update(functions(path))

        same, changed, nolits = [], [], []
        for name, (body, lits) in funcs.items():
            if not lits:
                nolits.append(name)
                continue
            found = sum(1 for b in lits if b in data)
            if found == len(lits):
                same.append((name, len(lits)))
            else:
                changed.append((name, found, len(lits)))

        report[mod] = {
            "same": sorted(same),
            "changed": sorted(changed),
            "nolits": sorted(nolits),
        }

        print("%-12s совпадает %3d   изменено %3d   без строк %3d" %
              (mod, len(same), len(changed), len(nolits)))

    outpath = os.path.join(ROOT, "docs", "function-match.json")
    json.dump(report, open(outpath, "w"), indent=1, ensure_ascii=False)
    print()
    print("подробности:", outpath)
    return 0


if __name__ == "__main__":
    sys.exit(main())
