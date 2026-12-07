#!/usr/bin/env python3
"""Rebuild firmware/ev3-custom.bin from the stock image and prove it.

The whole chain in one command:

  1. extract rootfs/ from the stock image, if it is not there yet;
  2. apply the two modifications to that tree (the patch is idempotent,
     so running this again does not double patch);
  3. rebuild the cramfs and write the full 16 384 000 byte image;
  4. verify that the result differs from the stock image only in the
     documented bytes.

Every step is a separate tool; this script only orders them and stops at
the first failure.

Usage:  python tools/rebuild.py [--extract]
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

STOCK = os.path.join(ROOT, "firmware", "ev3-image-1.10e.bin")
CUSTOM = os.path.join(ROOT, "firmware", "ev3-custom.bin")
ROOTFS = os.path.join(ROOT, "rootfs")
OFFSET = "0x250000"


def run(title, args):
    print()
    print("== %s ==" % title)
    proc = subprocess.run([sys.executable] + args, cwd=ROOT,
                          capture_output=True, text=True,
                          encoding="utf8", errors="replace")
    out = (proc.stdout or "") + (proc.stderr or "")
    for line in out.splitlines():
        if line.strip():
            print("   " + line)
    if proc.returncode != 0:
        print()
        print("ОСТАНОВ: шаг завершился с кодом %d" % proc.returncode)
        sys.exit(proc.returncode)


def main():
    if not os.path.exists(STOCK):
        sys.exit("нет стокового образа: %s" % STOCK)

    tool = lambda name: os.path.join(HERE, name)

    if not os.path.isdir(ROOTFS) or not os.listdir(ROOTFS) or \
            "--extract" in sys.argv:
        run("распаковка ФС",
            [tool("cramfs.py"), STOCK, OFFSET, ROOTFS])
    else:
        print("== распаковка ФС ==")
        print("   rootfs/ уже есть, беру его (--extract чтобы пересоздать)")

    run("правки", [tool("apply_mods.py")])
    run("сборка образа",
        [tool("mkcramfs_ev3.py"), STOCK, OFFSET, CUSTOM, ROOTFS, "--full"])
    run("проверка образа", [tool("verify_mods.py")])

    print()
    print("ГОТОВО: %s" % CUSTOM)
    return 0


if __name__ == "__main__":
    sys.exit(main())
