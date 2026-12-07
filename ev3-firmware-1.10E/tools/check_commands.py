import re
import struct
import sys

sys.path.insert(0, "tools")
from ko_info import Ko


def asm_commands(path):
    """Collect the constants compared against the first packet byte."""
    t = open(path, encoding="utf8").read()
    i = t.index("Device1Write @")
    body = t[i:i + 20000]
    return sorted({int(m, 16) for m in re.findall(r"cmp r3,#(0x[0-9a-f]+)", body)})


def c_commands(path):
    t = open(path, encoding="utf8").read()
    i = t.index("ssize_t Device1Write")
    j = t.index("/* -----", i + 40)
    body = t[i:j]
    return sorted({int(m, 16) for m in re.findall(r"case (0x[0-9A-F]{2}):", body)})


def main():
    asm = asm_commands("decompiled/mod/d_pwm_disasm.txt")
    c = c_commands("reconstructed/d_pwm.c")
    print("binary dispatch :", " ".join("%02X" % x for x in asm))
    print("my switch       :", " ".join("%02X" % x for x in c))

    # the binary compares some values that are not commands (0x0, 0x1, 0x64)
    # keep only plausible opcode values
    asm_cmd = [x for x in asm if 0x02 <= x <= 0xB2]
    missing = [x for x in asm_cmd if x not in c]
    extra = [x for x in c if x not in asm_cmd]
    print()
    print("commands in binary but not in my switch:", ["%02X" % x for x in missing] or "none")
    print("commands in my switch but not in binary:", ["%02X" % x for x in extra] or "none")


if __name__ == "__main__":
    main()
