#!/usr/bin/env python3
"""Verify a reconstructed .c against the original .ko.

Currently understands the table forms used by reconstructed/d_power.c:
  { GPx_y(a, b), 0xRRR, 0, 0xAND, 0xOR },
  { GPx_y(a, b), NULL, 0 },

Usage:
  check_recon.py <module.ko> <reconstructed.c>
"""
import re
import struct
import sys


def load_ko(path):
    d = open(path, "rb").read()
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * 40) for i in range(shnum)]
    strtab = d[sh[shstrndx][4]:sh[shstrndx][4] + sh[shstrndx][5]]
    names = [strtab[s[0]:].split(b"\0")[0].decode() for s in sh]

    symtab = symstr = None
    for i, n in enumerate(names):
        if n == ".symtab":
            symtab, symstr = sh[i], sh[i + 1]
    syms = {}
    for i in range(symtab[5] // 16):
        nm, val, sz, info, other, shndx = struct.unpack_from(
            "<IIIBBH", d, symtab[4] + i * 16)
        name = d[symstr[4] + nm:].split(b"\0")[0].decode("latin1")
        if name:
            syms[name] = (val, sz, shndx, names[shndx] if shndx < len(names) else "?")
    return d, sh, names, syms


def section_data(d, sh, names, sec):
    i = names.index(sec)
    return d[sh[i][4]:sh[i][4] + sh[i][5]]


def main():
    ko, cfile = sys.argv[1], sys.argv[2]
    d, sh, names, syms = load_ko(ko)
    data = section_data(d, sh, names, ".data")
    text = open(cfile, encoding="utf8").read()

    ok = True

    # ---- MuxRegMap -----------------------------------------------------
    base = syms["MuxRegMap"][0]
    mux_re = re.compile(
        r"\{\s*GPx_y\((\d+),\s*(\d+)\)\s*,\s*0x([0-9A-Fa-f]+)\s*,\s*0\s*,"
        r"\s*0x([0-9A-Fa-f]+)\s*,\s*0x([0-9A-Fa-f]+)\s*\}")
    c_mux = [(int(a) * 16 + int(b), int(r, 16), int(x, 16), int(y, 16))
             for a, b, r, x, y in mux_re.findall(text)]

    b_mux = []
    for i in range(len(c_mux)):
        pin, reg, pad, ande, orr = struct.unpack_from("<IHHII", data, base + i * 16)
        b_mux.append((pin, reg, ande, orr))

    if len(c_mux) != len(b_mux):
        print("MuxRegMap: %d entries in C, %d in binary" % (len(c_mux), len(b_mux)))
        ok = False
    bad = [i for i in range(min(len(c_mux), len(b_mux))) if c_mux[i] != b_mux[i]]
    if bad:
        print("MuxRegMap: %d mismatches, first at %d" % (len(bad), bad[0]))
        for i in bad[:5]:
            print("   [%d] C=%r  bin=%r" % (i, c_mux[i], b_mux[i]))
        ok = False
    else:
        print("MuxRegMap: %d entries OK" % len(c_mux))

    # ---- pin tables ----------------------------------------------------
    pin_re = re.compile(r"\{\s*GPx_y\((\d+),\s*(\d+)\)\s*,\s*NULL\s*,\s*0\s*\}")
    c_pins = [int(a) * 16 + int(b) for a, b in pin_re.findall(text)]

    for name in ("EP2_PowerPin", "FINALB_PowerPin", "FINAL_PowerPin"):
        if name not in syms:
            continue
        off, size, shndx, sec = syms[name]
        b = [struct.unpack_from("<I", data, off + i * 12)[0] for i in range(size // 12)]
        n = len(b)
        # the C file lists the three tables in order; take the next n values
        c = c_pins[:n]
        c_pins = c_pins[n:]
        if c == b:
            print("%-16s %s" % (name, [hex(x) for x in b]), "OK")
        else:
            print("%-16s MISMATCH  C=%r bin=%r" % (name, c, b))
            ok = False

    # ---- strings -------------------------------------------------------
    for s in ("power_module", "lms_power", '"%c\\r"',
              "*   GP%d_%-2d  ********* ERROR not found *********\\n",
              "%s PowerPin tabel broken!\\n",
              "  %s device register failed\\n"):
        if s not in text:
            print("missing string in C: %r" % s)
            ok = False

    print("\nRESULT:", "OK" if ok else "FAILED")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
