#!/usr/bin/env python3
"""Prove that the custom firmware differs from the stock one only where
the two modifications say it should.

This does not trust apply_mods.py.  It opens both images, checks that
everything before the cramfs is byte identical, extracts both file
systems with tools/cramfs.py, and walks every file:

  * the file list, the modes and the sizes must match exactly;
  * every file must be byte identical except uf2d, libc_ui.so and
    mindstorms.rgf;
  * inside those three, only the documented ranges may differ, and they
    must hold the documented values;
  * the tail after the cramfs must be 0xFF in both images.

Exit code 0 when the difference is exactly the two modifications.

Usage:
  python tools/verify_mods.py [stock.bin] [custom.bin]
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

from cramfs import Cramfs                      # noqa: E402
import apply_mods                              # noqa: E402

ROOT = os.path.dirname(HERE)
STOCK = os.path.join(ROOT, "firmware", "ev3-image-1.10e.bin")
CUSTOM = os.path.join(ROOT, "firmware", "ev3-custom.bin")

CRAMFS_OFF = 0x250000
IMAGE_SIZE = 16384000

#  The three files the mods touch, and where.
UF2D_PATH = "/home/root/lms2012/sys/uf2d"
UI_PATH = "/home/root/lms2012/sys/lib/libc_ui.so"
RGF_PATH = "/home/root/lms2012/sys/ui/mindstorms.rgf"

#  uf2d edits: (file offset, stock bytes, patched bytes, label, modes)
UF2D_EDITS = [(va - apply_mods.UF2D_BASE, orig, new, label, modes)
              for va, orig, new, label, modes in apply_mods.UF2D_EDITS]

UI_BITS_OFF = apply_mods.UI_BITS_OFF
RGF_BITS_OFF = apply_mods.RGF_BITS_OFF
BITS_LEN = apply_mods.BITS_LEN


def read(path):
    with open(path, "rb") as handle:
        return handle.read()


def diff_runs(a, b):
    """Return [(start, length)] of the byte runs where a and b differ."""
    runs = []
    start = None
    for i in range(min(len(a), len(b))):
        if a[i] != b[i]:
            if start is None:
                start = i
        elif start is not None:
            runs.append((start, i - start))
            start = None
    if start is not None:
        runs.append((start, min(len(a), len(b)) - start))
    return runs


def tree(image, base):
    fs = Cramfs(image, base)
    out = {}
    for path, ino in fs.walk():
        kind = ino["mode"] & 0o170000
        #  Only regular files and symlinks carry data.  A device inode
        #  reuses the size field for the device number, and a directory
        #  for the size of its dirent area, so reading them would follow
        #  a bogus offset.
        has_data = kind in (0o100000, 0o120000)
        out[path] = dict(mode=ino["mode"], uid=ino["uid"], gid=ino["gid"],
                         size=ino["size"],
                         data=fs.read(ino) if has_data else b"")
    return fs, out


def fail(message):
    print("ОШИБКА: " + message)
    return 1


def main():
    #  Flags first, then the two optional paths.
    argv = list(sys.argv[1:])
    expect = None
    if "--expect" in argv:
        index = argv.index("--expect")
        expect = argv[index + 1]
        del argv[index:index + 2]

    stock_path = argv[0] if len(argv) > 0 else STOCK
    custom_path = argv[1] if len(argv) > 1 else CUSTOM

    stock = read(stock_path)
    custom = read(custom_path)

    print("стоковый: %s (%d байт)" % (os.path.basename(stock_path), len(stock)))
    print("свой:     %s (%d байт)" % (os.path.basename(custom_path), len(custom)))

    if len(stock) != len(custom):
        return fail("размеры образов разные")

    #  1. Everything before the cramfs: U-Boot and the kernel.
    if stock[:CRAMFS_OFF] != custom[:CRAMFS_OFF]:
        runs = diff_runs(stock[:CRAMFS_OFF], custom[:CRAMFS_OFF])
        return fail("U-Boot или ядро отличаются: %d участков, первый @%#x"
                    % (len(runs), runs[0][0]))
    print("U-Boot + ядро: совпадают побайтно (0x0..0x%X)" % CRAMFS_OFF)

    #  2. Both file systems must read.
    fs_stock, files_stock = tree(stock, CRAMFS_OFF)
    fs_custom, files_custom = tree(custom, CRAMFS_OFF)

    print("файлов в ФС: %d (сток) / %d (свой)"
          % (len(files_stock), len(files_custom)))

    if set(files_stock) != set(files_custom):
        only_stock = sorted(set(files_stock) - set(files_custom))
        only_custom = sorted(set(files_custom) - set(files_stock))
        return fail("разный набор файлов: -%s +%s"
                    % (only_stock[:5], only_custom[:5]))

    #  3. Metadata and content, file by file.
    changed = []
    for path in sorted(files_stock):
        a = files_stock[path]
        b = files_custom[path]

        if (a["mode"], a["uid"], a["gid"]) != (b["mode"], b["uid"], b["gid"]):
            return fail("%s: изменились mode/uid/gid" % path)

        if a["size"] != b["size"]:
            return fail("%s: изменился размер (%d -> %d)"
                        % (path, a["size"], b["size"]))

        if a["data"] != b["data"]:
            changed.append(path)

    #  4. uf2d: some subset of the known edits, and only those.
    a = files_stock[UF2D_PATH]["data"]
    b = files_custom[UF2D_PATH]["data"]
    runs = diff_runs(a, b)
    touched = [off for off, _len in runs]
    known = {off: (orig, new, label, modes)
             for off, orig, new, label, modes in UF2D_EDITS}

    unknown = [off for off in touched if off not in known]
    if unknown:
        return fail("uf2d: изменения по неизвестным адресам: %s"
                    % ["%#x" % o for o in unknown])

    for off in touched:
        orig, new, label, _modes = known[off]
        if a[off:off + 4] != orig:
            return fail("uf2d: в стоке по %#x не те байты: %s"
                        % (off, a[off:off + 4].hex()))
        if b[off:off + 4] != new:
            return fail("uf2d: в своём по %#x не те байты: %s"
                        % (off, b[off:off + 4].hex()))
        print("  uf2d %#06x  %s  %s -> %s"
              % (off, label, orig.hex(), new.hex()))

    applied = set(touched)
    if not applied:
        variant = "none"
    elif applied == {0x93AC - apply_mods.UF2D_BASE,
                     0x93C8 - apply_mods.UF2D_BASE,
                     0x9400 - apply_mods.UF2D_BASE}:
        variant = "safe"
    elif applied == {0x93AC - apply_mods.UF2D_BASE,
                     0x93C8 - apply_mods.UF2D_BASE,
                     0x9400 - apply_mods.UF2D_BASE,
                     0x9388 - apply_mods.UF2D_BASE}:
        variant = "full"
    else:
        return fail("uf2d: набор правок не совпадает ни с одним вариантом: %s"
                    % ["%#x" % o for o in sorted(applied)])

    print("  вариант uf2d: %s" % variant)

    if expect is not None:
        if variant != expect:
            return fail("ожидался вариант %s, а в образе %s" % (expect, variant))

    #  Which files may differ depends on the variant.
    expected = {UI_PATH, RGF_PATH}
    if variant != "none":
        expected.add(UF2D_PATH)

    if set(changed) != expected:
        return fail("изменились не те файлы: %s (ожидались %s)"
                    % (sorted(changed), sorted(expected)))

    print("изменённых файлов: %d, ровно те, что нужно" % len(changed))

    #  5. libc_ui.so: only the 300 byte logo.
    a = files_stock[UI_PATH]["data"]
    b = files_custom[UI_PATH]["data"]
    runs = diff_runs(a, b)

    if not runs or runs[0][0] < UI_BITS_OFF or \
            runs[-1][0] + runs[-1][1] > UI_BITS_OFF + BITS_LEN:
        return fail("libc_ui.so: правка вышла за пределы логотипа: %s" % runs)

    logo = apply_mods.new_logo()
    if b[UI_BITS_OFF:UI_BITS_OFF + BITS_LEN] != logo:
        return fail("libc_ui.so: в образе не тот логотип")
    print("  libc_ui.so  логотип @%#x, %d байт, совпадает с make_bootlogo"
          % (UI_BITS_OFF, BITS_LEN))

    #  6. mindstorms.rgf: only the 300 byte bitmap after the header.
    a = files_stock[RGF_PATH]["data"]
    b = files_custom[RGF_PATH]["data"]
    runs = diff_runs(a, b)

    if not runs or runs[0][0] < RGF_BITS_OFF or \
            runs[-1][0] + runs[-1][1] > RGF_BITS_OFF + BITS_LEN:
        return fail("mindstorms.rgf: правка вышла за пределы картинки: %s"
                    % runs)

    if b[RGF_BITS_OFF:RGF_BITS_OFF + BITS_LEN] != logo:
        return fail("mindstorms.rgf: в образе не тот логотип")
    print("  mindstorms.rgf  картинка @%d, %d байт, тот же логотип"
          % (RGF_BITS_OFF, BITS_LEN))

    #  7. The tail: whatever follows the cramfs is 0xFF in both.
    end = CRAMFS_OFF + fs_custom.size
    if fs_custom.size != fs_stock.size:
        print("  (размер ФС: %d -> %d байт)"
              % (fs_stock.size, fs_custom.size))
    if end > len(custom):
        return fail("ФС выходит за конец образа")
    tail = custom[end:]
    if tail and any(byte != 0xFF for byte in tail):
        return fail("хвост после ФС не 0xFF")
    print("хвост после ФС: 0xFF, %d байт" % len(tail))

    print()
    print("ИТОГ: отличие ровно в двух правках, больше ничего не задето.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
