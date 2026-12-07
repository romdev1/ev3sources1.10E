#!/usr/bin/env python3
"""Compare function signatures between reconstructed/ and original/.

Bodies cannot be compared automatically: the reconstruction comes from
optimised code, the official text is the source it was built from, and any
textual diff drowns in renamed locals.  Signatures are different: they are
exact, and a wrong one is a real bug -- a parameter in the wrong order, a
missing argument, a pointer where there should be a value.

Only modules that exist in both trees are compared.  Types are folded
through the LEGO aliases first, so `RESULT` and `int` are the same thing
and `UBYTE *` and `unsigned char *` are the same thing.

Usage:
  python tools/compare_signatures.py          # summary
  python tools/compare_signatures.py -v       # every function
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REC = os.path.join(ROOT, "reconstructed")
ORIG = os.path.join(ROOT, "original")

MODULES = {
    "lms2012": "lms2012", "libc_ui": "c_ui", "libc_com": "c_com",
    "libc_input": "c_input", "libc_memory": "c_memory",
    "libc_output": "c_output", "libc_sound": "c_sound",
    "c_branch": "lms2012", "c_compare": "lms2012", "c_math": "lms2012",
    "c_move": "lms2012", "c_timer": "lms2012", "validate": "lms2012",
    "d_uart": "d_uart", "d_usbdev": "d_usbdev", "d_pwm": "d_pwm",
    "d_analog": "d_analog", "d_iic": "d_iic", "d_sound": "d_sound",
    "d_ui": "d_ui", "d_power": "d_power", "d_bt": "d_bt",
    "d_usbhost": "d_usbhost", "d_display": "d_display",
    "d_ppboard": "d_ppboard",
}

ALIAS = {
    "RESULT": "int", "DATA8": "char", "DATA16": "short",
    "DATA32": "int", "DATAF": "float", "SDATA8": "char",
    "SDATA16": "short", "SDATA32": "int", "UBYTE": "char",
    "SBYTE": "char", "UWORD": "short", "SWORD": "short",
    "ULONG": "int", "SLONG": "int", "IMGDATA": "char",
    "IMINDEX": "int", "GBINDEX": "int", "LBINDEX": "int",
    "OBJID": "short", "PRGID": "short", "HANDLER": "short",
    "TRIGGER": "short", "OP": "char", "IP": "int", "GP": "int",
    "LP": "int", "DSPSTAT": "int",
    #  Widths that the ARM EABI makes indistinguishable.  Everything
    #  narrower than a register is passed and returned in r0..r3, plain
    #  char is unsigned on ARM, and long, size_t, ssize_t and an enum all
    #  occupy one word.  Folding them keeps the report on the differences
    #  that actually matter: a value that is truncated somewhere.
    "long": "int", "unsigned long": "int", "size_t": "int",
    "ssize_t": "int", "off_t": "int", "u32": "int", "s32": "int",
    "unsigned": "int",
}

KEYWORDS = set("""auto break case char const continue default do double
else enum extern float for goto if inline int long register restrict
return short signed sizeof static struct switch typedef union unsigned
void volatile while""".split())

HEAD = re.compile(
    r"^[ \t]*(?:static[ \t]+|inline[ \t]+|extern[ \t]+)*"
    r"([A-Za-z_][\w \t\*]*?)[ \t\*]+"
    r"([A-Za-z_]\w*)[ \t]*\n?[ \t]*\(([^;{]*)\)[ \t]*\n?[ \t]*\{", re.M)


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


def canonical_type(text):
    """Fold a type expression to a short canonical form."""
    text = " ".join(text.split())
    text = re.sub(r"\b(const|volatile|register|static|extern|inline)\b", "", text)
    text = " ".join(text.split())
    stars = text.count("*")
    words = text.replace("*", " ").split()
    #  A multi-word integer type: fold "unsigned char" and friends before
    #  looking the parts up, so signedness does not create noise on ARM.
    joined = " ".join(words)
    for name in ("unsigned char", "signed char", "unsigned short",
                 "signed short", "unsigned int", "signed int",
                 "unsigned long", "signed long", "long long"):
        if joined == name:
            joined = {"unsigned char": "char", "signed char": "char",
                      "unsigned short": "short", "signed short": "short",
                      "unsigned int": "int", "signed int": "int",
                      "unsigned long": "int", "signed long": "int",
                      "long long": "int"}[name]
            words = [joined]
            break
    words = [ALIAS.get(w, w) for w in words]
    words = [w for w in words if w and w != "void"]
    if not words:
        return "*" * stars if stars else "void"
    base = words[-1] if len(words) == 1 else " ".join(words)
    return base + "*" * stars


TYPE_WORDS = set("""const volatile unsigned signed long short int char float
double void struct union enum register""".split())


def strip_name(item):
    """Drop the parameter name from a declaration.

    "struct file filp *" -> "struct file *"
    "unsigned char Buffer" -> "unsigned char"
    "struct file *" -> "struct file *"   (no name to drop)
    "char *argv[]" -> "char **"          (an array parameter is a pointer)
    """
    arrays = item.count("[")
    item = re.sub(r"\[[^\]]*\]", "", item)
    tokens = re.findall(r"[A-Za-z_]\w*|\*", item)

    #  A tag right after struct/union/enum is a type, not a name.
    tags = set()
    for i, token in enumerate(tokens):
        if token in ("struct", "union", "enum") and i + 1 < len(tokens):
            tags.add(i + 1)

    names = [i for i, token in enumerate(tokens)
             if re.match(r"^[A-Za-z_]\w*$", token)
             and token not in TYPE_WORDS and i not in tags]

    if names:
        del tokens[names[-1]]
    return " ".join(tokens + ["*"] * arrays)


def params(text):
    """Canonical parameter list, or None for a non-prototype."""
    text = text.strip()
    if text in ("", "void"):
        return []
    if "..." in text:
        return None
    out = []
    for item in text.split(","):
        item = item.strip()
        if not item:
            continue
        out.append(canonical_type(strip_name(item)))
    return out


def signatures(text):
    """name -> (return type, parameter list)."""
    out = {}
    clean = strip_comments(text.replace("\r\n", "\n"))
    for match in HEAD.finditer(clean):
        ret, name, args = match.group(1), match.group(2), match.group(3)
        if name in KEYWORDS:
            continue
        sig = (canonical_type(ret), params(args))
        if sig[1] is None:
            continue
        out.setdefault(name, sig)
    return out


def original_signatures(dirname):
    out = {}
    base = os.path.join(ORIG, dirname)
    if not os.path.isdir(base):
        return out
    for dirpath, _dirs, files in os.walk(base):
        for name in files:
            if not name.endswith(".c"):
                continue
            text = open(os.path.join(dirpath, name), encoding="utf8",
                        errors="replace").read()
            for fn, sig in signatures(text).items():
                out.setdefault(fn, sig)
    return out


def main():
    verbose = "-v" in sys.argv
    only = [a for a in sys.argv[1:] if not a.startswith("-")]

    total = same = 0
    rows = []

    for stem, dirname in sorted(MODULES.items()):
        if only and stem not in only:
            continue
        path = os.path.join(REC, stem + ".c")
        if not os.path.exists(path):
            continue
        rec = signatures(open(path, encoding="utf8",
                              errors="replace").read())
        orig = original_signatures(dirname)
        for fn in sorted(set(rec) & set(orig)):
            total += 1
            if rec[fn] == orig[fn]:
                same += 1
            else:
                rows.append((stem, fn, rec[fn], orig[fn]))

    print("сверено сигнатур: %d" % total)
    print("  совпадают:   %d" % same)
    print("  расходятся:  %d" % len(rows))
    print()

    for stem, fn, mine, theirs in rows:
        print("%-12s %-28s" % (stem, fn))
        print("    реконструкция: %s(%s)" % (mine[0], ", ".join(mine[1])))
        print("    оригинал:      %s(%s)" % (theirs[0], ", ".join(theirs[1])))

    return 0 if not rows else 1


if __name__ == "__main__":
    sys.exit(main())
