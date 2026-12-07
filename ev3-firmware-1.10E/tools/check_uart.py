#!/usr/bin/env python3
"""Verify reconstructed/d_uart.c against d_uart.ko.

Checks, byte for byte against the .ko sections:

  * MuxRegMap (129 entries, 16 bytes each)
  * the three InputUartPin tables (4 ports x 5 pins, 12 bytes per pin)
  * the three TestPin tables
  * UartPortDefault (176 bytes)
  * TypeDefaultUart and TerminalTypeData (56 bytes each)

Usage:
  check_uart.py [d_uart.ko] [d_uart.c]
"""
import re
import struct
import sys

KO = sys.argv[1] if len(sys.argv) > 1 else \
    r"rootfs/home/root/lms2012/sys/mod/d_uart.ko"
CFILE = sys.argv[2] if len(sys.argv) > 2 else "reconstructed/d_uart.c"

d = open(KO, "rb").read()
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

data = d[sh[names.index(".data")][4]:sh[names.index(".data")][4] +
         sh[names.index(".data")][5]]
text = open(CFILE, encoding="utf8").read()

ok = True


def fail(msg):
    global ok
    ok = False
    print(msg)


# ---- MuxRegMap -------------------------------------------------------
base = syms["MuxRegMap"][0]
rx = re.compile(r"\{\s*GPx_y\((\d+),\s*(\d+)\)\s*,\s*0x([0-9A-Fa-f]+)\s*,\s*0"
                r"\s*,\s*0x([0-9A-Fa-f]+)\s*,\s*0x([0-9A-Fa-f]+)\s*\}")
c_mux = [(int(a) * 16 + int(b), int(r, 16), int(x, 16), int(y, 16))
         for a, b, r, x, y in rx.findall(text)]
b_mux = []
for i in range(len(c_mux)):
    pin, reg, _pad, ande, orr = struct.unpack_from("<IHHII", data, base + i * 16)
    b_mux.append((pin, reg, ande, orr))
if c_mux != b_mux:
    fail("MuxRegMap: %d entries, %d differ" %
         (len(c_mux), sum(1 for a, b in zip(c_mux, b_mux) if a != b)))
    for i, (a, b) in enumerate(zip(c_mux, b_mux)):
        if a != b:
            print("   [%d] C=%r bin=%r" % (i, a, b))
else:
    print("MuxRegMap           OK (%d entries)" % len(c_mux))

# ---- InputUartPin ----------------------------------------------------
for tname in ("FINAL_InputUartPin", "FINALB_InputUartPin", "EP2_InputUartPin"):
    base = syms[tname][0]
    m = re.search(r"%s\[PORTS\]\[PINS_PER_PORT\]\s*=\s*\{(.*?)\n\};" % tname,
                  text, re.S)
    if not m:
        fail("%s: not found in C" % tname)
        continue
    cvals = []
    for mm in re.finditer(r"GPx_y\((\d+),\s*(\d+)\)|(?<![\w-])-1(?![\w])",
                          m.group(1)):
        if mm.group(1) is not None:
            cvals.append(int(mm.group(1)) * 16 + int(mm.group(2)))
        else:
            cvals.append(0xFFFFFFFF)
    bvals = [struct.unpack_from("<I", data, base + i * 12)[0] for i in range(20)]
    if cvals != bvals:
        fail("%s: mismatch" % tname)
        for i in range(20):
            cv = cvals[i] if i < len(cvals) else None
            if cv != bvals[i]:
                print("   [%d] C=%s bin=%s" %
                      (i, hex(cv) if cv is not None else None, hex(bvals[i])))
    else:
        print("%-19s OK (20 pins)" % tname)

# ---- TestPin ---------------------------------------------------------
for tname in ("FINAL_TestPin", "FINALB_TestPin", "EP2_TestPin"):
    bv = struct.unpack_from("<I", data, syms[tname][0])[0]
    m = re.search(r"%s\[1\]\s*=\s*\{\s*\{\s*GPx_y\((\d+),\s*(\d+)\)" % tname,
                  text)
    cv = int(m.group(1)) * 16 + int(m.group(2)) if m else None
    if cv != bv:
        fail("%s: C=%s bin=%s" % (tname, cv, hex(bv)))
    else:
        print("%-19s OK (GP%d_%d)" % (tname, cv >> 4, cv & 15))

# ---- UartPortDefault -------------------------------------------------
m = re.search(r"UartPortDefault\s*=\s*\{(.*?)\n\};", text, re.S)
buf = bytearray(176)
offsets = {"Flags": 0, "Baud": 4, "Value": 8, "Timer": 12, "Timer2": 14,
           "Detect": 16, "Mode": 18, "Changed": 19, "State": 20,
           "Pad15": 21, "Pad16": 22, "TypeFlags": 23, "SubType": 24,
           "LastByte": 25, "Retry": 26, "Retry2": 27, "Type": 28,
           "Device": 29, "Sent": 30, "Timeout": 31}
for fld, val in re.findall(r"\.(\w+)\s*=\s*([^,\n]+)", m.group(1)):
    off = offsets[fld]
    v = int(val.strip(), 0)
    buf[off] = v & 0xFF
    if fld in ("Baud", "Value"):
        for k in range(1, 4):
            buf[off + k] = (v >> (8 * k)) & 0xFF
bb = d[sh[names.index(".data")][4] + syms["UartPortDefault"][0]:][:176]
if bytes(buf) != bb:
    fail("UartPortDefault: mismatch")
    for i in range(176):
        if buf[i] != bb[i]:
            print("   +0x%02x C=%02x bin=%02x" % (i, buf[i], bb[i]))
else:
    print("UartPortDefault     OK (176 bytes)")

# ---- TypeDefaultUart -------------------------------------------------
m = re.search(r"TypeDefaultUart\[0x38\]\s*=\s*\{(.*?)\n\};", text, re.S)
cb = bytes(int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]{2})", m.group(1)))
bb = d[sh[names.index(".data")][4] + syms["TypeDefaultUart"][0]:][:0x38]
if cb != bb:
    fail("TypeDefaultUart: mismatch")
else:
    print("TypeDefaultUart     OK (56 bytes)")

# ---- TerminalTypeData ------------------------------------------------
m = re.search(r"TerminalTypeData\[0x38\]\s*=\s*\{(.*?)\n\};", text, re.S)
cb = bytes(int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]{2})", m.group(1)))
# The template sits right after TypeDefaultUart in .data and starts with
# the literal "TERMINAL".
bb = d[d.find(b"TERMINAL", sh[names.index(".data")][4]):][:0x38]
if cb != bb:
    fail("TerminalTypeData: mismatch")
else:
    print("TerminalTypeData    OK (56 bytes)")

print()
print("RESULT:", "OK" if ok else "FAILED")
sys.exit(0 if ok else 1)
