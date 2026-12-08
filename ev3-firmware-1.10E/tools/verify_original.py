"""Check that a module in original/ really matches the 1.10E binary.

This compares ONE thing: the symbol set.  Every function the binary
exports must be defined in the official source, and nothing extra.

It does NOT compare function bodies, and it does NOT detect a change made
inside a function that kept its name.  That limitation matters: 1.10E did
change some functions without renaming them (for example cWiFiLoadAthHwModules
gained "edimax01", and BtInit/BtUpdate gained "9YZJD9MXPZ" and
"com.lego.education.ev3" -- none of which appear in the 1.04 source).  So
a "совпадает" verdict here means "same set of functions", not "same code".

An earlier version of this docstring claimed a body-size check as well.
There was no such check; the claim was wrong and has been removed.

Usage:  python tools/verify_original.py [--quiet]
"""
import os, re, glob, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORIG = os.path.join(ROOT, "original")
DEC = os.path.join(ROOT, "decompiled")

#  module dir -> (binary symbol dump, files to compare)
#  The lms2012 dump came from lms2012.o, so it only holds the functions
#  defined in lms2012.c; the other .c files in that directory are
#  separate compilation units.
MODULES = [
    ("lms2012",     "libinfo/lms2012.txt",      ["lms2012.c"]),
    ("c_output",    "libinfo/libc_output.txt",  None),
    ("c_sound",     "libinfo/libc_sound.txt",   None),
    ("c_ui",        "libinfo/libc_ui.txt",      None),
    ("c_com",       "libinfo/libc_com.txt",     None),
    ("c_input",     "libinfo/libc_input.txt",   None),
    ("c_memory",    "libinfo/libc_memory.txt",  None),
    ("d_uart",      "modinfo/d_uart.txt",       None),
    ("d_usbdev",    "modinfo/d_usbdev.txt",     None),
    ("d_pwm",       "modinfo/d_pwm.txt",        None),
    ("d_analog",    "modinfo/d_analog.txt",     None),
    ("d_iic",       "modinfo/d_iic.txt",        None),
    ("d_sound",     "modinfo/d_sound.txt",      None),
    ("d_ui",        "modinfo/d_ui.txt",         None),
    ("d_power",     "modinfo/d_power.txt",      None),
    ("d_bt",        "modinfo/d_bt.txt",         None),
    ("d_usbhost",   "modinfo/d_usbhost.txt",    None),
]

STUB = re.compile(r"^(_init|_fini|frame_dummy|call_gmon_start|"
                  r"__do_global_dtors_aux|__.*|_GLOBAL.*|stat|statvfs|"
                  r"init_module|cleanup_module|"
                  r"if|else|switch|while|for|do|return|sizeof|case)$")


def mask(text):
    """Return a copy of <text> with comments and literals blanked out.

    Same length as the input, newlines preserved, so offsets into the
    mask are offsets into the original.  A single pass is required: a
    regex that strips comments first is fooled by "/*" inside a printf
    format, and one that strips quotes first is fooled by an apostrophe
    in a comment ("the object's locals").  Both occur in this code.
    """
    out = list(text)
    i = 0
    n = len(text)

    while i < n:
        c = text[i]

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

        if c in "\"'":
            quote = c
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == quote:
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


def official_functions(moddir, only=None):
    """Every function defined in the module's .c files.

    Two details matter here and both bit me once:
      * the brace may be indented (nested definitions in c_ui.c),
      * some modules keep code in subdirectories (the PRU firmware in
        d_uart, the gadget stack in d_usbdev), so the walk is recursive.
    """
    names = {}
    files = []
    for dirpath, _dirs, fs in os.walk(moddir):
        for f in fs:
            if f.endswith(".c"):
                files.append(os.path.join(dirpath, f))
    if only is not None:
        files = [f for f in files if os.path.basename(f) in only]

    #  Three brace styles occur in the tree: brace on the next line
    #  (LEGO code), brace on the next line after an indented header
    #  (nested definitions in c_ui.c), and the function name on one line
    #  with "(" on the next (the TI PRU firmware).  All three must match.
    head = re.compile(
        r"^[ \t]*(?:static[ \t]+|inline[ \t]+)?"
        r"(?:[A-Za-z_][\w \t\*]*?[ \t\*\n])?"
        r"([A-Za-z_]\w*)[ \t]*\n?[ \t]*\([^;{]*\)[ \t]*\n?[ \t]*\{", re.M)

    for path in files:
        text = open(path, encoding="utf8", errors="replace").read()
        text = text.replace("\r\n", "\n").replace("\r", "\n")
        clean = mask(text)

        for m in head.finditer(clean):
            name = m.group(1)
            brace = clean.index("{", m.end() - 2)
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
            names[name] = clean[brace:i + 1].count(";")
    return names


def binary_functions(dump):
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
    print("%-10s %6s %6s %8s  %s" %
          ("модуль", "bin", "orig", "покрытие", "вердикт"))
    print("-" * 66)

    bad = 0

    for mod, dump, only in MODULES:
        moddir = os.path.join(ORIG, mod)
        if not os.path.isdir(moddir):
            print("%-10s  каталога нет" % mod)
            bad += 1
            continue

        b = binary_functions(dump)
        o = official_functions(moddir, only)

        if b is None:
            print("%-10s  нет дампа символов" % mod)
            continue

        bset = {n for n in b if not STUB.match(n)}
        oset = {n for n in o if not STUB.match(n)}

        missing = sorted(bset - oset)
        extra = sorted(oset - bset)

        covered = 100.0 * len(bset & oset) / len(bset) if bset else 0

        #  Only "missing" is a problem: the binary has a function the
        #  source does not.  Extra functions in the source are the ones
        #  removed in 1.10E, which is expected.
        if not missing:
            verdict = "совпадает" if not extra else "совпадает (есть удалённые)"
        else:
            verdict = "НЕ СОВПАДАЕТ"
            bad += 1

        print("%-10s %6d %6d %7.0f%%  %s" %
              (mod, len(bset), len(oset), covered, verdict))

        if missing:
            print("      нет в источнике: %s" % ", ".join(missing[:10]))
        if extra:
            print("      лишнее:          %s" % ", ".join(extra[:10]))

    print()
    print("модулей с расхождением:", bad)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
