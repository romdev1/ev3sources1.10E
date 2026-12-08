#!/usr/bin/env python3
"""Find code that an unclosed comment has swallowed.

syntax.py strips comments before parsing, which is correct for parsing but
hides one specific mistake: if a comment is never closed, the code that
follows it silently disappears, and the file still "parses clean".  That
is how a missing `*/` in d_usbdev.c removed eleven #include/#define lines
without a single check complaining.

This tool looks for the opposite: it walks each file, tracks comment
state, and reports any line that looks like code (`#include`, `#define`,
a function definition) while the scanner is inside a comment.

Usage:  python tools/check_comments.py [file.c ...]
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "reconstructed")

CODE_LINE = re.compile(
    r"^\s*(#\s*(include|define|if|ifdef|ifndef|endif|else|elif)\b"
    r"|[A-Za-z_][\w \t\*]*\([^;{]*\)\s*\{?\s*$)")


def scan(path):
    """Return [(line, text, reason)] for code found inside a comment."""
    text = open(path, encoding="utf8", errors="replace").read()
    text = text.replace("\r\n", "\n").replace("\r", "\n")

    problems = []
    state = "code"
    start = 0
    line_no = 1

    for raw in text.split("\n"):
        inside = state == "comment"

        #  A line that looks like code while inside a comment is suspect,
        #  unless it is a normal comment continuation (starts with '*').
        stripped = raw.strip()
        if inside and stripped and not stripped.startswith("*") \
                and not stripped.startswith("/*") \
                and CODE_LINE.match(raw):
            problems.append((line_no, raw.rstrip(), start))

        #  Walk the line character by character to update state.
        i, n = 0, len(raw)
        while i < n:
            if state == "code":
                if raw.startswith("/*", i):
                    state = "comment"
                    start = line_no
                    i += 2
                    continue
                if raw.startswith("//", i):
                    break
                if raw[i] in "\"'":
                    quote = raw[i]
                    i += 1
                    while i < n:
                        if raw[i] == "\\":
                            i += 2
                            continue
                        if raw[i] == quote:
                            i += 1
                            break
                        i += 1
                    continue
                i += 1
                continue
            if state == "comment":
                if raw.startswith("*/", i):
                    state = "code"
                    i += 2
                    continue
                i += 1
                continue

        line_no += 1

    if state == "comment":
        problems.append((line_no, "<конец файла>", start))

    return problems


def main():
    targets = sys.argv[1:]
    if not targets:
        targets = sorted(os.path.join(SRC, f)
                         for f in os.listdir(SRC) if f.endswith(".c"))

    bad = 0
    for path in targets:
        problems = scan(path)
        name = os.path.basename(path)
        if not problems:
            print("%-18s ок" % name)
            continue
        bad += 1
        print("%-18s ПРОБЛЕМА" % name)
        for line, text, start in problems:
            print("      строка %d (комментарий открыт с %d): %s"
                  % (line, start, text.strip()[:70]))

    print()
    print("файлов с проблемой: %d из %d" % (bad, len(targets)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
