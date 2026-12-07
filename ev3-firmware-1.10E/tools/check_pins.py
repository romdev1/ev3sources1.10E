#!/usr/bin/env python3
"""Sanity check: every GPx_y(a,b) used in a reconstructed file must exist
as a pin number somewhere in the original module's .data."""
import re
import struct
import sys

sys.path.insert(0, "tools")
from ko_info import Ko


def main():
    mod, cfile = sys.argv[1], sys.argv[2]
    ko = Ko(mod)
    data = b""
    for s in (".data", ".rodata", ".bss"):
        if s in ko.names:
            data += ko.sec(s)
    present = set()
    for i in range(0, len(data) - 3):
        present.add(struct.unpack_from("<I", data, i)[0])
        present.add(struct.unpack_from("<H", data, i)[0])
        present.add(data[i])

    text = open(cfile, encoding="utf8").read()
    pins = set()
    for a, b in re.findall(r"GPx_y\(\s*(\d+)\s*,\s*(\d+)\s*\)", text):
        pins.add(int(a) * 16 + int(b))

    missing = sorted(p for p in pins if p not in present)
    print("%-14s %2d distinct pins, %d not found in .data"
          % (mod.split("/")[-1], len(pins), len(missing)))
    if missing:
        print("   missing:", [hex(m) for m in missing])
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
