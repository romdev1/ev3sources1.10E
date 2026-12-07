"""Rewrite the parameter types in reconstructed/ to the official ones.

The reconstruction widened every 8 and 16 bit value to int -- a habit of
the decompiler, which types a parameter by how it is used.  The official
text says UBYTE/UWORD, and narrowing back makes the reconstruction match
the binary and read like LEGO code.

Only parameter types are rewritten.  Return types are reported, not
changed: a function that the original declares as RESULT and the
reconstruction as void has no `return` statement, and silently making it
non-void would be undefined behaviour.

Only functions present in both trees are touched, only when the parameter
count matches, and struct/union/enum types are left alone.

Usage:
  python tools/fix_signatures.py --dry        # show what would change
  python tools/fix_signatures.py --write      # do it
  python tools/fix_signatures.py --write d_iic.c
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import compare_signatures as cs

REC = cs.REC
ORIG = cs.ORIG

#  Plain C spelling for the LEGO aliases, so the file stays self-contained.
SPELL = {
    "UBYTE": "unsigned char", "SBYTE": "signed char",
    "UWORD": "unsigned short", "SWORD": "signed short",
    "ULONG": "unsigned long", "SLONG": "signed long",
    "DATA8": "unsigned char", "SDATA8": "signed char",
    "DATA16": "unsigned short", "SDATA16": "signed short",
    "DATA32": "unsigned int", "SDATA32": "signed int",
    "RESULT": "int", "OP": "unsigned char", "DATAF": "float",
    "IMGDATA": "unsigned char", "IMINDEX": "unsigned int",
    "GBINDEX": "unsigned int", "LBINDEX": "unsigned int",
    "OBJID": "unsigned short", "PRGID": "unsigned short",
    "HANDLER": "unsigned short", "TRIGGER": "unsigned short",
    "IP": "unsigned int", "GP": "unsigned int", "LP": "unsigned int",
    "DSPSTAT": "unsigned int",
}

#  Types we refuse to touch: a struct or enum is not a width question.
SKIP = re.compile(r"\b(struct|union|enum|hrtimer|ktime_t|irqreturn_t|"
                  r"wait_queue|usb_|file\b|inode\b)\b")

DEF = re.compile(
    r"^([ \t]*(?:static[ \t]+|inline[ \t]+|extern[ \t]+)*"
    r"[A-Za-z_][\w \t\*]*?[ \t\*]+)"
    r"([A-Za-z_]\w*)([ \t]*\n?[ \t]*)\(([^;{]*)\)([ \t]*\n?[ \t]*\{)",
    re.M)


def split_params(text):
    out, depth, current = [], 0, ""
    for ch in text:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(current)
            current = ""
        else:
            current += ch
    if current.strip():
        out.append(current)
    return [p.strip() for p in out]


def name_and_type(item):
    """(name, type) of a parameter declaration."""
    item = item.strip()
    match = re.match(r"^(.*?)([A-Za-z_]\w*)\s*(\[[^\]]*\])?$", item, re.S)
    if not match:
        return None, item
    return match.group(2), (match.group(1) + (match.group(3) or "")).strip()


def render(type_text):
    """Expand LEGO aliases to plain C, keeping stars and qualifiers."""
    stars = type_text.count("*")
    words = type_text.replace("*", " ").split()
    text = " ".join(SPELL.get(word, word) for word in words)
    if stars:
        text += " " + "*" * stars
    return text


KNOWN_WORDS = set("""void char short int long float double unsigned signed
const volatile struct union enum""".split()) | set(SPELL)


def render(type_text):
    """Expand LEGO aliases to plain C, or None if a word is unknown.

    None means "do not touch this signature": inventing a spelling for a
    type this file has never heard of (IMOFFS, ERR) would only break it.
    """
    stars = type_text.count("*")
    words = type_text.replace("*", " ").split()
    for word in words:
        if word not in KNOWN_WORDS:
            return None
    text = " ".join(SPELL.get(word, word) for word in words)
    if stars:
        text += " " + "*" * stars
    return text


def type_only(declaration):
    """The type part of an official parameter, without its name.

    "UBYTE Port"      -> "UBYTE"
    "void * dev"      -> "void *"
    "char *ArgV[]"    -> "char *"          (an array parameter is a pointer)
    "unsigned char"   -> "unsigned char"   (no name to drop)
    """
    declaration = declaration.strip()
    match = re.match(r"^(.*?)\b([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)$",
                     declaration, re.S)
    if match:
        base, name, arrays = match.group(1), match.group(2), match.group(3)
        if base.strip() and name not in KNOWN_WORDS:
            stars = " " + "*" * arrays.count("[") if arrays else ""
            return base.strip() + stars
    return declaration


def raw_params(dirname):
    """name -> list of raw parameter declarations from the official text."""
    out = {}
    base = os.path.join(ORIG, dirname)
    if not os.path.isdir(base):
        return out
    for dirpath, _dirs, files in os.walk(base):
        for name in files:
            if not name.endswith(".c"):
                continue
            path = os.path.join(dirpath, name)
            text = cs.strip_comments(
                open(path, encoding="utf8", errors="replace").read()
                .replace("\r\n", "\n"))
            for match in DEF.finditer(text):
                fn = match.group(2)
                if fn in out:
                    continue
                args = split_params(match.group(4))
                if args and args[0] == "void":
                    args = []
                out[fn] = args
    return out


INTEGER = set(["int", "char", "short"])


def join_params(rebuilt, original):
    """Join parameters, keeping the original line wrapping when there was one."""
    if "\n" not in original:
        return ", ".join(rebuilt)

    match = re.search(r"\n([ \t]*)", original)
    indent = match.group(1) if match else "                 "
    prefix = original[:original.index("(") + 1] if "(" in original else ""
    lines, current = [], ""
    limit = 78 - len(indent)
    for item in rebuilt:
        piece = item if not current else current + ", " + item
        if current and len(piece) > limit:
            lines.append(current + ",")
            current = item
        else:
            current = piece
    if current:
        lines.append(current)
    return ("\n" + indent).join(lines)


def body_of(text, open_brace):
    """Text of a function body, from its opening brace to the match."""
    depth = 0
    i = open_brace
    while i < len(text):
        ch = text[i]
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                return text[open_brace:i + 1]
        i += 1
    return text[open_brace:]


def process(stem, write):
    dirname = cs.MODULES[stem]
    path = os.path.join(REC, stem + ".c")
    text = open(path, encoding="utf8").read()

    orig = cs.original_signatures(dirname)
    raw = raw_params(dirname)
    mine = cs.signatures(text)

    params_changed = []
    returns_differ = []
    returns_changed = []
    edits = []

    #  Collect every edit first.  Changing the text inside the loop would
    #  invalidate the offsets of the matches still to come.
    for match in DEF.finditer(text):
        fn = match.group(2)
        if fn not in orig or fn not in raw:
            continue
        oret, oargs = orig[fn]
        if oargs is None:
            continue
        if SKIP.search(" ".join(oargs)):
            continue

        mine_args = split_params(match.group(4))
        if mine_args and mine_args[0] == "void":
            mine_args = []
        if len(mine_args) != len(oargs):
            continue

        mret = mine.get(fn, (None, None))[0]

        #  Return type: only between two integer types, and only when the
        #  body actually returns something.  Making a void function
        #  non-void (or the other way round) is not a width question.
        if mret != oret:
            returns_differ.append((fn, oret, mret))
            if mret in INTEGER and oret in INTEGER:
                body = body_of(text, match.end() - 1)
                if "return" in body:
                    rendered = render(oret)
                    if rendered is not None:
                        head = match.group(1)
                        keep = [w for w in head.split()
                                if w in ("static", "inline", "extern")]
                        edits.append((match.start(1), match.end(1),
                                      " ".join(keep + [rendered]) + " "))
                        returns_changed.append(fn)

        rebuilt = []
        changed = False
        for item, want, want_raw in zip(mine_args, oargs, raw[fn]):
            name, ctype = name_and_type(item)
            if name is None:
                rebuilt.append(item)
                continue
            if cs.canonical_type(want) != cs.canonical_type(ctype):
                rendered = render(type_only(want_raw))
                if rendered is None:
                    rebuilt.append(item)      # unknown type, leave it alone
                    continue
                changed = True
                if rendered.endswith("*"):
                    rebuilt.append("%s%s" % (rendered, name))
                else:
                    rebuilt.append("%s %s" % (rendered, name))
            else:
                rebuilt.append(item)

        if changed:
            params_changed.append(fn)
            edits.append((match.start(4), match.end(4),
                          join_params(rebuilt, match.group(4))))

    #  Apply from the end so earlier offsets stay valid.
    for start, end, replacement in sorted(edits, reverse=True):
        text = text[:start] + replacement + text[end:]

    #  Forward declarations must agree with the definitions, or the file
    #  no longer compiles.  Rewrite them in a second pass, keeping the
    #  names each declaration uses.
    if params_changed:
        decl_edits = []
        for fn in params_changed:
            if fn not in raw:
                continue
            pattern = re.compile(
                r"^([ \t]*[A-Za-z_][\w \t\*]*?[ \t\*]+)" + re.escape(fn) +
                r"[ \t]*\(([^;{]*)\)[ \t]*;", re.M)
            for match in pattern.finditer(text):
                prefix = match.group(1)
                #  A call at the start of a line looks the same as a
                #  declaration; only a type prefix may be rewritten.
                if re.search(r"\b(return|if|else|while|for|switch|case)\b"
                             r"|[=(]", prefix):
                    continue
                items = split_params(match.group(2))
                if items and items[0] == "void":
                    items = []
                if len(items) != len(raw[fn]):
                    continue
                rebuilt = []
                for item, want_raw in zip(items, raw[fn]):
                    name, ctype = name_and_type(item)
                    if name is None:
                        rebuilt.append(item)
                        continue
                    #  Same rule as for the definition: only when the
                    #  canonical types differ, so the two never disagree.
                    rendered = render(type_only(want_raw))
                    if rendered is None or \
                            cs.canonical_type(rendered) == cs.canonical_type(ctype):
                        rebuilt.append(item)
                    elif rendered.endswith("*"):
                        rebuilt.append("%s%s" % (rendered, name))
                    else:
                        rebuilt.append("%s %s" % (rendered, name))
                decl_edits.append((match.start(2), match.end(2),
                                   ", ".join(rebuilt)))

        for start, end, replacement in sorted(decl_edits, reverse=True):
            text = text[:start] + replacement + text[end:]

    if write and edits:
        open(path, "w", encoding="utf8", newline="\n").write(text)

    return params_changed, returns_differ, returns_changed


def main():
    write = "--write" in sys.argv
    names = [a for a in sys.argv[1:] if not a.startswith("-")]

    total_params = 0
    total_returns = 0
    total_left = 0
    for stem in sorted(cs.MODULES):
        if names and (stem + ".c") not in names and stem not in names:
            continue
        if not os.path.exists(os.path.join(REC, stem + ".c")):
            continue
        params_changed, returns_differ, returns_changed = process(stem, write)
        total_params += len(params_changed)
        total_returns += len(returns_changed)
        left = [r for r in returns_differ if r[0] not in returns_changed]
        total_left += len(left)
        if params_changed or returns_changed or left:
            print("%-12s параметров %3d  возвратов %3d  осталось %3d"
                  % (stem, len(params_changed), len(returns_changed),
                     len(left)))
            if not write:
                for fn in params_changed[:4]:
                    print("      параметр: %s" % fn)
                for fn, oret, mret in returns_changed[:4]:
                    print("      возврат:  %s  %s -> %s" % (fn, mret, oret))
                for fn, oret, mret in left[:6]:
                    print("      осталось: %s  %s, а в оригинале %s"
                          % (fn, mret, oret))

    print()
    print("итого: параметров %d, возвратов %d, не тронуто %d%s"
          % (total_params, total_returns, total_left,
             "" if write else "  (--write чтобы записать)"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
