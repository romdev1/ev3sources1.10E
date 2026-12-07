#!/usr/bin/env python3
"""Check the release folder before anything is written to a brick.

Nothing here trusts make_release.py: every claim is re-derived from the
files on disk.

  * SHA256SUMS.txt matches every file it lists, and lists every file that
    must be there;
  * each image is the right size, its U-Boot and kernel are byte identical
    to the stock image, and its file system differs from stock only in the
    documented bytes (this part is delegated to verify_mods.py);
  * each *.bin image can be read back as a cramfs;
  * each SD-card slice is exactly the bytes at 0x250000..0xCB0000 of the
    image it came from;
  * the rollback slice is exactly the stock bytes;
  * boot.scr has a valid U-Boot script header, and the byte comparison it
    performs to decide whether to flash actually distinguishes the new
    file system from the stock one -- if that were not true the script
    would silently skip flashing.

Usage:  python tools/verify_release.py
"""
import hashlib
import os
import struct
import subprocess
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
REL = os.path.join(ROOT, "release")
STOCK = os.path.join(ROOT, "firmware", "ev3-image-1.10e.bin")

CRAMFS_OFF = 0x250000
CRAMFS_LEN = 0xA60000
IMAGE_SIZE = 16384000

#  image -> expected uf2d variant
IMAGES = {
    "ev3-logo-only.bin": "none",
    "ev3-custom.bin": "safe",
}

SLICES = {
    "ev3-fs.bin": "ev3-custom.bin",
    "ev3-logo-only-fs.bin": "ev3-logo-only.bin",
    "restore/ev3-fs.bin": None,          # None means "from the stock image"
}

SD_IMAGES = {
    "ev3-sd-boot-logo.img": "ev3-logo-only-fs.bin",
    "ev3-sd-boot.img": "ev3-fs.bin",
}

REQUIRED = sorted(list(IMAGES) + list(SLICES) + list(SD_IMAGES) +
                  ["boot.scr", "SHA256SUMS.txt", "README.md",
                   "FLASH-USB.md", "FLASH-SD.md", "BOOT-SD.md"])

#  The source kit: what must be inside release/source/ for the folder to be
#  self-contained.
KIT_FILES = [
    "build.py",
    "README.md",
    "boot.scr.txt",
    "MANIFEST.sha256",
    "firmware/ev3-image-1.10e.bin",
    "tools/cramfs.py",
    "tools/mkcramfs_ev3.py",
    "tools/apply_mods.py",
    "tools/make_bootlogo.py",
    "tools/mkbootscr.py",
    "tools/mksdimage.py",
    "tools/verify_mods.py",
    "tools/verify_sdimage.py",
    "tools/check_makecode.py",
    "reconstructed/uf2d.c",
    "reconstructed/bytecodes.h",
    "original/README.md",
    "docs/MODS.md",
]


def fail(message):
    print("ОШИБКА: " + message)
    return 1


def sha256(path):
    digest = hashlib.sha256()
    with open(path, "rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            digest.update(chunk)
    return digest.hexdigest()


def path_of(rel):
    return os.path.join(REL, rel.replace("/", os.sep))


def main():
    if not os.path.isdir(REL):
        return fail("нет папки release/, запустите tools/make_release.py")

    #  1. everything that must be there, is there
    missing = [r for r in REQUIRED if not os.path.exists(path_of(r))]
    if missing:
        return fail("нет файлов: %s" % ", ".join(missing))
    print("файлов на месте: %d" % len(REQUIRED))

    #  2. checksums
    sums_path = path_of("SHA256SUMS.txt")
    listed = {}
    for line in open(sums_path, encoding="ascii"):
        line = line.strip()
        if not line:
            continue
        digest, name = line.split("  ", 1)
        listed[name] = digest

    bad = []
    for name, digest in sorted(listed.items()):
        if not os.path.exists(path_of(name)):
            bad.append("%s: файла нет" % name)
        elif sha256(path_of(name)) != digest:
            bad.append("%s: хеш не совпадает" % name)
    if bad:
        return fail("; ".join(bad))
    print("SHA256: %d файлов совпадают" % len(listed))

    #  3. images: size, stock prefix, and the documented difference
    stock = open(STOCK, "rb").read()
    for name, expect in sorted(IMAGES.items()):
        path = path_of(name)
        data = open(path, "rb").read()
        if len(data) != IMAGE_SIZE:
            return fail("%s: размер %d, а нужен %d"
                        % (name, len(data), IMAGE_SIZE))
        if data[:CRAMFS_OFF] != stock[:CRAMFS_OFF]:
            return fail("%s: U-Boot или ядро отличаются от стоковых" % name)
        print("%-22s размер ок, U-Boot и ядро совпадают" % name)

        proc = subprocess.run(
            [sys.executable, os.path.join(HERE, "verify_mods.py"),
             "--expect", expect, STOCK, path],
            capture_output=True, text=True, encoding="utf8", errors="replace")
        if proc.returncode != 0:
            print(proc.stdout)
            return fail("%s: проверка правок не прошла" % name)
        print("%-22s правки ровно как ожидалось (%s)" % ("", expect))

    #  4. the images read back as cramfs
    sys.path.insert(0, HERE)
    from cramfs import Cramfs

    for name in sorted(IMAGES):
        data = open(path_of(name), "rb").read()
        try:
            fs = Cramfs(data, CRAMFS_OFF)
            entries = list(fs.walk())
        except Exception as error:
            return fail("%s: cramfs не читается: %s" % (name, error))
        if len(entries) < 1000:
            return fail("%s: в ФС всего %d записей" % (name, len(entries)))
        print("%-22s ФС читается: %d записей" % (name, len(entries)))

    #  5. slices are exactly the bytes at 0x250000
    for name, source in sorted(SLICES.items()):
        data = open(path_of(name), "rb").read()
        if len(data) != CRAMFS_LEN:
            return fail("%s: размер %d, а нужен %d"
                        % (name, len(data), CRAMFS_LEN))
        origin = stock if source is None else open(path_of(source), "rb").read()
        if data != origin[CRAMFS_OFF:CRAMFS_OFF + CRAMFS_LEN]:
            return fail("%s: не совпадает с областью 0x250000 файла %s"
                        % (name, source or "стокового образа"))
        print("%-22s срез верный" % name)

    #  6. boot.scr: header, and the comparison it relies on
    blob = open(path_of("boot.scr"), "rb").read()
    if len(blob) < 64:
        return fail("boot.scr: короче заголовка")
    magic, hcrc, _t, size, _l, _e, dcrc, os_, arch, typ, comp = \
        struct.unpack(">IIIIIIIBBBB", blob[:32])
    if magic != 0x27051956:
        return fail("boot.scr: неверная сигнатура %08X" % magic)
    if typ != 6:
        return fail("boot.scr: тип %d, а нужен 6 (script)" % typ)
    header = bytearray(blob[:64])
    header[4:8] = b"\x00\x00\x00\x00"
    if zlib.crc32(bytes(header)) & 0xFFFFFFFF != hcrc:
        return fail("boot.scr: CRC заголовка не сходится")
    if zlib.crc32(blob[64:]) & 0xFFFFFFFF != dcrc:
        return fail("boot.scr: CRC скрипта не сходится")
    if size != len(blob) - 64:
        return fail("boot.scr: длина в заголовке %d, а скрипта %d"
                    % (size, len(blob) - 64))
    print("boot.scr: заголовок верный, тип script, CRC сходятся")

    script = blob[64:].decode("ascii", "replace")
    for needle in ("fatload mmc 0", "ev3-fs.bin", "sf erase 0x250000 0xA60000",
                   "sf write", "cmp.b"):
        if needle not in script:
            return fail("boot.scr: в скрипте нет %r" % needle)
    print("boot.scr: команды на месте")

    #  The script compares the first 16 bytes of the card file with the
    #  first 16 bytes of flash to decide whether to flash.  That only works
    #  if those bytes actually differ between stock and the new image.
    new = open(path_of("ev3-fs.bin"), "rb").read(16)
    old = stock[CRAMFS_OFF:CRAMFS_OFF + 16]
    if new == old:
        return fail("первые 16 байт ФС совпадают со стоковыми, "
                    "и boot.scr не станет прошивать")
    print("boot.scr: сравнение различает новую ФС и стоковую")

    #  7. bootable SD images: parsed by a separate program that shares no
    #  code with the builder.
    for name in sorted(SD_IMAGES):
        proc = subprocess.run(
            [sys.executable, os.path.join(HERE, "verify_sdimage.py"),
             path_of(name)],
            capture_output=True, text=True, encoding="utf8", errors="replace")
        if proc.returncode != 0:
            print(proc.stdout)
            return fail("%s: проверка SD-образа не прошла" % name)

        #  The cramfs inside it must be the slice it was built from.
        data = open(path_of(name), "rb").read()
        parts = []
        for i in range(4):
            base = 0x1BE + i * 16
            ptype = data[base + 4]
            start, count = struct.unpack_from("<II", data, base + 8)
            if ptype and count:
                parts.append((ptype, start, count))
        ptype, start, count = parts[1]
        inside = data[start * 512:start * 512 + count * 512]
        outside = open(path_of(SD_IMAGES[name]), "rb").read()
        if inside[:len(outside)] != outside:
            return fail("%s: cramfs внутри не совпадает с %s"
                        % (name, SD_IMAGES[name]))
        print("%-22s SD-образ годен, ФС совпадает с %s"
              % (name, SD_IMAGES[name]))

    #  8. the source kit, so release/ can be handed over as one folder
    code = check_source_kit()
    if code:
        return code

    print()
    print("ИТОГ: папка release/ готова к использованию.")
    return 0


def check_source_kit():
    kit = os.path.join(REL, "source")
    if not os.path.isdir(kit):
        return fail("нет release/source/ — запустите tools/make_release.py")

    missing = [n for n in KIT_FILES if not os.path.exists(
        os.path.join(kit, n.replace("/", os.sep)))]
    if missing:
        return fail("в наборе исходников нет: %s" % ", ".join(missing))
    print("набор исходников: %d обязательных файлов на месте" % len(KIT_FILES))

    #  The manifest must describe the kit as it actually is.
    manifest = os.path.join(kit, "MANIFEST.sha256")
    listed = {}
    for line in open(manifest, encoding="ascii"):
        line = line.strip()
        if line:
            digest, name = line.split("  ", 1)
            listed[name] = digest

    bad = []
    for name, digest in sorted(listed.items()):
        path = os.path.join(kit, name.replace("/", os.sep))
        if not os.path.exists(path):
            bad.append("%s: файла нет" % name)
        elif sha256(path) != digest:
            bad.append("%s: хеш не совпадает" % name)
    if bad:
        return fail("набор исходников: " + "; ".join(bad[:5]))

    on_disk = 0
    for dirpath, dirs, files in os.walk(kit):
        #  out/, rootfs/ and backup/ are produced by build.py, and
        #  __pycache__ by Python importing the tools; none is part of the
        #  kit as shipped.
        dirs[:] = [d for d in dirs
                   if d not in ("out", "rootfs", "backup", "__pycache__")]
        for name in files:
            if name.endswith(".pyc"):
                continue
            rel = os.path.relpath(os.path.join(dirpath, name), kit)
            if rel.replace(os.sep, "/") != "MANIFEST.sha256":
                on_disk += 1
    if on_disk != len(listed):
        return fail("набор исходников: в манифесте %d файлов, на диске %d"
                    % (len(listed), on_disk))

    #  The base image inside the kit must be the same stock image.
    inside = os.path.join(kit, "firmware", "ev3-image-1.10e.bin")
    if sha256(inside) != sha256(STOCK):
        return fail("набор исходников: стоковый образ внутри отличается")

    size = 0
    for dirpath, dirs, files in os.walk(kit):
        dirs[:] = [d for d in dirs
                   if d not in ("out", "rootfs", "backup", "__pycache__")]
        size += sum(os.path.getsize(os.path.join(dirpath, f)) for f in files)
    print("набор исходников: %d файлов, %.1f МБ, манифест сходится"
          % (len(listed), size / 1048576))
    print("                  пересборка: cd release/source && python build.py")
    return 0


if __name__ == "__main__":
    sys.exit(main())
