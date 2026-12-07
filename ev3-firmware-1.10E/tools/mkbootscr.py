#!/usr/bin/env python3
"""Build a U-Boot script image (boot.scr) from a plain text script.

The EV3 bootloader runs one before anything else if it finds it on an SD
card:

    bootcmd=if mmc rescan 0; then
              if run loadbootscr; then run bootscript; ...
    loadbootscr=fatload mmc 0 ${bootscraddr} boot.scr
    bootscript=source ${bootscraddr}

`source` expects a legacy U-Boot image header (the same 64 byte header a
uImage has) with type IH_TYPE_SCRIPT.  mkimage is not available here, so
the header is built by hand.  Its layout was checked against the kernel
uImage in the stock firmware, which carries the same magic and passes the
same CRC checks:

    0x00  magic      0x27051956
    0x04  hcrc       crc32 of this header with hcrc zeroed
    0x08  time       timestamp, 0
    0x0C  size       length of the script
    0x10  load       0 for a script
    0x14  ep         0 for a script
    0x18  dcrc       crc32 of the script
    0x1C  os         0 (invalid) -- `source` only looks at the type
    0x1D  arch       0 (invalid)
    0x1E  type       6 = IH_TYPE_SCRIPT
    0x1F  comp       0 = none
    0x20  name[32]   free text, NUL padded

All fields are big endian.

Usage:
  python tools/mkbootscr.py <script.txt> <boot.scr>
"""
import struct
import sys
import zlib

MAGIC = 0x27051956
IH_TYPE_SCRIPT = 6
IH_COMP_NONE = 0
HEADER = 64


def build(script, name="ev3 flash"):
    """Return the boot.scr bytes for a script given as bytes or str."""
    if isinstance(script, str):
        script = script.encode("ascii")

    data_crc = zlib.crc32(script) & 0xFFFFFFFF

    header = struct.pack(
        ">IIIIIIIBBBB32s",
        MAGIC,
        0,                      # hcrc, filled in below
        0,                      # timestamp: keep the image reproducible
        len(script),
        0,                      # load address
        0,                      # entry point
        data_crc,
        0,                      # os: invalid
        0,                      # arch: invalid
        IH_TYPE_SCRIPT,
        IH_COMP_NONE,
        name.encode("ascii")[:31],
    )

    header_crc = zlib.crc32(header) & 0xFFFFFFFF
    header = header[:4] + struct.pack(">I", header_crc) + header[8:]
    return header + script


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: mkbootscr.py <script.txt> <boot.scr>")

    with open(sys.argv[1], "rb") as handle:
        script = handle.read()
    script = script.replace(b"\r\n", b"\n")

    image = build(script)
    with open(sys.argv[2], "wb") as handle:
        handle.write(image)

    print("%s: %d байт скрипта, %d байт образа"
          % (sys.argv[2], len(script), len(image)))


if __name__ == "__main__":
    main()
