"""Check that every reconstructed file has balanced braces and parentheses.

A simple regex cannot do this: comments contain apostrophes ("the object's
locals"), and printf formats contain comment markers ("/* %4u */").  This
walks the text the way a C lexer does, so strings, character literals and
comments are all skipped correctly.
"""
import glob
import os


def scan(text):
    """Return (open, close, paren_delta, first_negative_line)."""
    braces = 0
    parens = 0
    opened = 0
    closed = 0
    depth = 0
    line = 1
    first_negative = None
    i = 0
    n = len(text)

    while i < n:
        c = text[i]

        if c == "\n":
            line += 1
            i += 1
            continue

        #  Block comment.
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            if j < 0:
                j = n
            else:
                j += 2
            line += text.count("\n", i, j)
            i = j
            continue

        #  Line comment.
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue

        #  String or character literal.
        if c in "\"'":
            quote = c
            i += 1
            while i < n:
                if text[i] == "\\":
                    i += 2
                    continue
                if text[i] == quote:
                    i += 1
                    break
                if text[i] == "\n":
                    line += 1
                i += 1
            continue

        if c == "{":
            opened += 1
            depth += 1
        elif c == "}":
            closed += 1
            depth -= 1
            if depth < 0 and first_negative is None:
                first_negative = line
        elif c == "(":
            parens += 1
        elif c == ")":
            parens -= 1

        i += 1

    return opened, closed, parens, first_negative


bad = 0

for path in sorted(glob.glob("reconstructed/*.c")):
    o, c, par, neg = scan(open(path, encoding="utf8").read())
    flag = "" if (o == c and par == 0 and neg is None) else "  <-- CHECK"
    if flag:
        bad += 1
    print("%-20s braces %d/%d  parens %+d%s" %
          (os.path.basename(path), o, c, par, flag))

print()
print("files needing review:", bad)
