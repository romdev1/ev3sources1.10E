#!/usr/bin/env python3
"""Show what is genuinely left, as opposed to what is only not rewritten.

There are two different kinds of gap, and only one of them matters:

  A. a function that is in original/  -> nothing to do: the build takes the
     official text, reconstructed/ is only a cross check;
  B. a function that is NOT in original/ -> reconstructed/ is the only
     source, so a low fidelity here is a real gap.

Two kinds of name are never a gap, because no source file contains them:

  * init_module / cleanup_module, which the kernel generates from the
    module_init() / module_exit() macros;
  * the compiler's own helpers (__aeabi_*, __udivsi3, ...).

Usage:  python tools/gaps.py
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FID = os.path.join(ROOT, "docs", "FIDELITY.md")
ORIG = os.path.join(ROOT, "original")

HEAD = re.compile(
    r"^[ \t]*(?:static[ \t]+|inline[ \t]+)?"
    r"(?:[A-Za-z_][\w \t\*]*?[ \t\*])?"
    r"([A-Za-z_]\w*)[ \t]*\n?[ \t]*\([^;{]*\)[ \t]*\n?[ \t]*\{", re.M)

#  Names that no C source contains, because something else produces them.
GENERATED = re.compile(
    r"^(init_module|cleanup_module|_init|_fini|frame_dummy|"
    r"call_gmon_start|__.*|_GLOBAL.*)$")


def strip_comments(text):
    """Remove comments, keeping strings and line numbers intact.

    A regex is not enough: the official sources put a trailing comment
    between the parameter list and the opening brace,

        RESULT cWiFiMakePsk(char *ApSsid, ...)   // Make the pre-shared key
        {

    and a naive pattern then misses the definition entirely.
    """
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


def official_names():
    """Every function name defined in a .c under original/."""
    names = set()
    for dirpath, _dirs, files in os.walk(ORIG):
        for name in files:
            if not name.endswith(".c"):
                continue
            path = os.path.join(dirpath, name)
            text = open(path, encoding="utf8",
                        errors="replace").read().replace("\r\n", "\n")
            for match in HEAD.finditer(strip_comments(text)):
                names.add(match.group(1))
    return names


def fidelity_rows():
    text = open(FID, encoding="utf8").read()
    rows = []
    for line in text.splitlines():
        if not line.startswith("| ") or "`" not in line:
            continue
        cells = [c.strip() for c in line.strip("|").split("|")]
        if len(cells) < 6:
            continue
        match = re.match(r"`([^`]+)`", cells[1])
        if not match:
            continue
        try:
            ratio = int(cells[4].rstrip("%"))
            size = int(cells[2])
            glen = int(cells[3])
        except ValueError:
            continue
        rows.append((cells[0], match.group(1), size, glen, ratio, cells[5]))
    return rows


def main():
    official = official_names()
    rows = fidelity_rows()

    gap = []
    helper = []
    done = 0
    generated = 0
    for mod, fn, size, glen, ratio, status in rows:
        if GENERATED.match(fn):
            generated += 1
            continue
        if fn in official:
            continue
        if status.startswith("через"):
            #  The logic is there, factored into a shared helper.  Ghidra
            #  prints the inlined copy in each caller, so the raw ratio
            #  understates it; this is not a gap.
            helper.append((size, mod, fn, glen, ratio, status))
            continue
        if ratio >= 70:
            done += 1
            continue
        gap.append((size, mod, fn, glen, ratio, status))

    gap.sort(reverse=True)
    helper.sort(reverse=True)

    print("функции, которых нет в original/ (reconstructed/ — единственный")
    print("источник):")
    print()
    print("  закрыто, верность >= 70%%   %d" % done)
    print("  закрыто через хелпер       %d" % len(helper))
    print("  ОСТАЛОСЬ                   %d" % len(gap))
    print("  имена от компилятора       %d" % generated)
    print()

    if helper:
        print("через хелперы (логика есть, вынесена в общую функцию):")
        for size, mod, fn, glen, ratio, status in helper:
            print("  %-10s %-30s %6d  %3d%%  %s"
                  % (mod, fn, size, ratio, status))
        print()

    if not gap:
        print("Незакрытых нет.")
        return 0

    print("%-10s %-30s %6s %7s %5s  %s"
          % ("модуль", "функция", "байт", "ghidra", "верн.", "статус"))
    total = 0
    for size, mod, fn, glen, ratio, status in gap:
        total += size
        print("%-10s %-30s %6d %7d %4d%%  %s"
              % (mod, fn, size, glen, ratio, status))

    print()
    print("итого байт: %d" % total)
    return 1


if __name__ == "__main__":
    sys.exit(main())
