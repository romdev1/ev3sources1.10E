"""Verify that a firmware image still supports MakeCode.

MakeCode support in 1.10E is not one feature but three things that must
all be present, and it is easy to lose one while rebuilding:

  1. sys/uf2d         - UF2 bootloader + virtual FAT16 + NBD server
  2. sys/init         - starts uf2d and binds /dev/nbd0 to d_usbdev
  3. sys/mod/d_usbdev.ko - mass-storage gadget with the "file" parameter

Run this against an image or against the extracted rootfs before flashing.

Usage:
    python tools/check_makecode.py firmware/ev3-custom.bin
    python tools/check_makecode.py --rootfs
"""
import os, sys, subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

#  What must be found, and where.
CHECKS = [
    ("sys/uf2d",             b"makecode.com/lego",        "редирект на MakeCode"),
    ("sys/uf2d",             b"UF2 Bootloader",           "загрузчик UF2"),
    ("sys/uf2d",             b"Board-ID: LEGO-EV3-v0",    "идентификатор платы"),
    ("sys/uf2d",             b"info_uf2.txt",             "описание накопителя"),
    ("sys/uf2d",             b"/dev/nbd0",                "NBD-устройство"),
    ("sys/init",             b"uf2d",                     "запуск uf2d"),
    ("sys/init",             b"file=/dev/nbd0",           "привязка NBD к usbdev"),
    ("sys/mod/d_usbdev.ko",  b"parm=file:names of backing files", "параметр file"),
]

CUSTOM = os.path.join(ROOT, "firmware", "ev3-custom.bin")
ORIGINAL = os.path.join(ROOT, "firmware", "ev3-image-1.10e.bin")
ROOTFS = os.path.join(ROOT, "rootfs")

#  Inside the extracted filesystem the brick's own files live here.
BRICK = os.path.join("home", "root", "lms2012")


def extract_rootfs(image, dest):
    """Unpack the cramfs part of the image with the project's own tool."""
    tool = os.path.join(ROOT, "tools", "cramfs.py")
    if not os.path.exists(tool):
        return False
    try:
        subprocess.run([sys.executable, tool, image, "0x250000", dest],
                       check=True, capture_output=True)
        return True
    except Exception:
        return False


def check_dir(base):
    """<base> is the extracted filesystem root; the brick files sit under
    home/root/lms2012 inside it.  A direct path to that directory also
    works, which is what --rootfs uses.
    """
    if os.path.isdir(os.path.join(base, BRICK)):
        base = os.path.join(base, BRICK)

    ok = 0
    print("%-24s %-34s %s" % ("файл", "что ищем", "результат"))
    print("-" * 76)
    for rel, needle, what in CHECKS:
        path = os.path.join(base, rel.replace("/", os.sep))
        if not os.path.exists(path):
            print("%-24s %-34s НЕТ ФАЙЛА" % (rel, what))
            continue
        data = open(path, "rb").read()
        found = needle in data
        if found:
            ok += 1
        print("%-24s %-34s %s" % (rel, what, "есть" if found else "НЕТ"))
    print()
    print("найдено %d из %d" % (ok, len(CHECKS)))
    return ok == len(CHECKS)


def main():
    if "--rootfs" in sys.argv:
        return 0 if check_dir(ROOTFS) else 1

    image = CUSTOM
    for arg in sys.argv[1:]:
        if not arg.startswith("-"):
            image = arg
            break

    if not os.path.exists(image):
        print("нет файла:", image)
        return 2

    #  Check the image by unpacking its cramfs to a temporary directory.
    import tempfile
    tmp = os.path.join(tempfile.gettempdir(), "ev3-makecode-check")
    if os.path.isdir(tmp):
        import shutil
        shutil.rmtree(tmp)

    print("образ:", image)
    print()
    if not extract_rootfs(image, tmp):
        print("не удалось распаковать cramfs")
        return 2

    good = check_dir(tmp)
    print()
    print("MakeCode в образе:", "СОХРАНЕН" if good else "ПОТЕРЯН")
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main())
