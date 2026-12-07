"""Verify packet layouts against the disassembly.

For every command the firmware builds a small packet on the stack, writes
the opcode byte into it and then calls write().  This script recovers the
byte offsets of those stores from the disassembly and compares them with
the layout used by the reconstruction.

Usage: python tools/check_packets.py
"""
import re
import sys

LIB = "decompiled/lib/libc_output_disasm.txt"
PWM = "decompiled/mod/d_pwm_disasm.txt"
C_SRC = "reconstructed/libc_output.c"

STORE = re.compile(r"(strb|strh|str)\s+(r\d+),\[r11,#-(0x[0-9a-f]+)\]")
MOVI = re.compile(r"mov\s+(r\d+),#(0x[0-9a-f]+)")
MVNI = re.compile(r"mvn\s+(r\d+),#(0x[0-9a-f]+)")


def func_range(lines, name):
    start = None
    for i, line in enumerate(lines):
        if line.startswith(name + " @ "):
            start = i
            break
    if start is None:
        return None
    for j in range(start + 1, len(lines)):
        if re.match(r"^\w+ @ [0-9a-f]+$", lines[j]):
            return start, j
    return start, len(lines)


def packet_stores(lines, name, opcode, size):
    """Recover {offset: kind} for the packet of one function.

    The base is the stack slot that receives the opcode constant; only
    stores inside [base, base+size) are part of the packet.
    """
    r = func_range(lines, name)
    if r is None:
        return None
    body = lines[r[0]:r[1]]

    # register that holds the opcode, and the slot it is stored into.
    # The compiler sometimes emits `mvn rX,#~opcode` for the byte value.
    reg = None
    base = None
    for line in body:
        m = MOVI.search(line)
        if m and (int(m.group(2), 16) & 0xFF) == opcode:
            reg = m.group(1)
            continue
        m = MVNI.search(line)
        if m and ((~int(m.group(2), 16)) & 0xFF) == opcode:
            reg = m.group(1)
            continue
        if reg:
            s = STORE.search(line)
            if s and s.group(2) == reg:
                base = -int(s.group(3), 16)
                break

    if base is None:
        return None

    out = {}
    for line in body:
        s = STORE.search(line)
        if not s:
            continue
        off = -int(s.group(3), 16) - base
        if 0 <= off < size:
            out[off] = s.group(1)
    return out


def main():
    lib = open(LIB, encoding="utf8").read().splitlines()
    src = open(C_SRC, encoding="utf8").read()

    #  name, opcode, packet size, expected layout
    cases = [
        ("cOutputStop",      0xA3, 3,  {0: "strb", 1: "strb", 2: "strb"}),
        ("cOutputPower",     0xA4, 3,  {0: "strb", 1: "strb", 2: "strb"}),
        ("cOutputSpeed",     0xA5, 3,  {0: "strb", 1: "strb", 2: "strb"}),
        ("cOutputPolarity",  0xA7, 3,  {0: "strb", 1: "strb", 2: "strb"}),
        ("cOutputStart",     0xA6, 2,  {0: "strb", 1: "strb"}),
        ("cOutputClrCount",  0xB2, 2,  {0: "strb", 1: "strb"}),
        ("cOutputStepPower", 0xAC, 20, {0: "strb", 1: "strb", 2: "strb",
                                        4: "str", 8: "str", 12: "str", 16: "strb"}),
        ("cOutputTimePower", 0xAD, 20, {0: "strb", 1: "strb", 2: "strb",
                                        4: "str", 8: "str", 12: "str", 16: "strb"}),
        ("cOutputStepSpeed", 0xAE, 20, {0: "strb", 1: "strb", 2: "strb",
                                        4: "str", 8: "str", 12: "str", 16: "strb"}),
        ("cOutputTimeSpeed", 0xAF, 20, {0: "strb", 1: "strb", 2: "strb",
                                        4: "str", 8: "str", 12: "str", 16: "strb"}),
        ("cOutputStepSync",  0xB0, 16, {0: "strb", 1: "strb", 2: "strb",
                                        4: "strh", 8: "str", 12: "strb"}),
        ("cOutputTimeSync",  0xB1, 16, {0: "strb", 1: "strb", 2: "strb",
                                        4: "strh", 8: "str", 12: "strb"}),
    ]

    ok_all = True
    print("packet layout recovered from libc_output.so\n")
    for name, opcode, size, want in cases:
        got = packet_stores(lib, name, opcode, size)
        if got is None:
            print("  %-18s could not locate the packet" % name)
            ok_all = False
            continue
        bad = []
        for off in sorted(want):
            if got.get(off) != want[off]:
                bad.append("+%d %s!=%s" % (off, got.get(off, "-"), want[off]))
        if bad:
            ok_all = False
            print("  %-18s MISMATCH  %s" % (name, ", ".join(bad)))
        else:
            print("  %-18s ok   %s" % (name, " ".join(
                "+%d:%s" % (o, want[o]) for o in sorted(want))))

    print("\nC source writer offsets")
    checks = [
        ("Send20 step1",  r"memcpy\(Command \+ (\d+),\s*&Step1", "4"),
        ("Send20 step2",  r"memcpy\(Command \+ (\d+),\s*&Step2", "8"),
        ("Send20 step3",  r"memcpy\(Command \+ (\d+),\s*&Step3", "12"),
        ("Send20 brake",  r"Command\[(\d+)\] = Brake",           "16"),
        ("Send16 turn",   r"memcpy\(Command \+ (\d+), &Turn",    "4"),
        ("Send16 amount", r"memcpy\(Command \+ (\d+), &Amount",  "8"),
    ]
    for label, pat, want in checks:
        m = re.search(pat, src)
        val = m.group(1) if m else "?"
        ok = val == want
        ok_all = ok_all and ok
        print("  %-14s %-3s expected %-3s %s"
              % (label, val, want, "ok" if ok else "MISMATCH"))

    # d_pwm must read the same 20-byte layout: brake at +16, steps at +4/8/12
    print("\nd_pwm reader (0xAC handler)")
    pwm = open(PWM, encoding="utf8").read().splitlines()
    r = func_range(pwm, "Device1Write")
    body = pwm[r[0]:r[1]]
    start = None
    for i, line in enumerate(body):
        if line.startswith("0001212c"):
            start = i
            break
    if start is None:
        print("  handler not found")
        ok_all = False
    else:
        chunk = body[start:start + 200]
        offs = set()
        for line in chunk:
            m = re.search(r"ldr[sb]?h?\s+r\d+,\[r11,#-(0x[0-9a-f]+)\]", line)
            if m:
                offs.add(int(m.group(1), 16))
        # the handler copies the 20 byte packet from -0x40 to -0x54 and
        # then works on the copy, so the fields are read relative to -0x54
        expect = {0x53: "nos", 0x52: "value",
                  0x50: "step1", 0x4c: "step2", 0x48: "step3", 0x44: "brake"}
        for off, label in sorted(expect.items(), reverse=True):
            hit = off in offs
            ok_all = ok_all and hit
            print("  %-6s at -0x%02x  %s" % (label, off, "ok" if hit else "not seen"))

    print("\nRESULT:", "OK" if ok_all else "FAILED")
    return 0 if ok_all else 1


if __name__ == "__main__":
    sys.exit(main())
