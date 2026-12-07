#!/usr/bin/env python3
"""Verify a bootable EV3 SD image without trusting the tool that built it.

This parses the image from scratch: MBR, FAT16 boot sector, root
directory, cluster chain, and compares what it finds with the stock
firmware.  Nothing is imported from mksdimage.py, so a mistake shared by
writer and reader cannot hide.

What is checked:

  * the MBR has two partitions, FAT16 first and Linux second;
  * the FAT16 boot sector is coherent: 512 byte sectors, both FAT copies
    identical, root directory inside the partition;
  * the root directory holds `uImage`, reachable by its long name and by
    its 8.3 name, with a cluster chain that ends and does not loop;
  * the file bytes are the stock kernel, byte for byte, header CRC
    included;
  * partition 2 starts exactly where the MBR says, holds a cramfs, and
    that cramfs reads.

Usage:  python tools/verify_sdimage.py [image.img]
"""
import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

STOCK = os.path.join(ROOT, "firmware", "ev3-image-1.10e.bin")
UIMAGE_OFF = 0x50000
UIMAGE_LEN = 64 + 0x1DE850

SECTOR = 512


def fail(message):
    print("ОШИБКА: " + message)
    return 1


def parse_mbr(image):
    if image[510:512] != b"\x55\xAA":
        raise ValueError("нет сигнатуры 55AA")
    parts = []
    for i in range(4):
        base = 0x1BE + i * 16
        ptype = image[base + 4]
        start, count = struct.unpack_from("<II", image, base + 8)
        if ptype and count:
            parts.append((ptype, start, count))
    return parts


def fat16_root(image, part_off):
    """Return (entries, geometry) for a FAT16 partition at <part_off>."""
    boot = image[part_off:part_off + SECTOR]
    if boot[510:512] != b"\x55\xAA":
        raise ValueError("boot sector без 55AA")

    bytes_per = struct.unpack_from("<H", boot, 11)[0]
    per_cluster = boot[13]
    reserved = struct.unpack_from("<H", boot, 14)[0]
    fats = boot[16]
    root_entries = struct.unpack_from("<H", boot, 17)[0]
    fat_size = struct.unpack_from("<H", boot, 22)[0]
    total = struct.unpack_from("<I", boot, 32)[0] or \
        struct.unpack_from("<H", boot, 19)[0]

    if bytes_per != SECTOR:
        raise ValueError("сектор %d байт, а не 512" % bytes_per)

    fat_off = part_off + reserved * bytes_per
    root_off = part_off + (reserved + fats * fat_size) * bytes_per
    data_off = root_off + root_entries * 32

    if root_off + root_entries * 32 > part_off + total * bytes_per:
        raise ValueError("корневой каталог вне раздела")

    #  Both FAT copies must be identical.
    first = image[fat_off:fat_off + fat_size * bytes_per]
    for i in range(1, fats):
        other = image[fat_off + i * fat_size * bytes_per:
                      fat_off + (i + 1) * fat_size * bytes_per]
        if other != first:
            raise ValueError("копии FAT различаются")

    entries = []
    for i in range(root_entries):
        entry = image[root_off + i * 32:root_off + (i + 1) * 32]
        if entry[0] == 0x00:
            break
        entries.append(entry)

    geometry = dict(fat_off=fat_off, root_off=root_off, data_off=data_off,
                    per_cluster=per_cluster, fat_size=fat_size,
                    root_entries=root_entries, bytes_per=bytes_per)
    return entries, geometry


def find_file(image, entries, geometry, wanted):
    """(long_name, short_name, size, bytes) for <wanted>, or None."""
    long_parts = []
    for entry in entries:
        if entry[11] == 0x0F:
            chunk = (struct.unpack_from("<5H", entry, 1) +
                     struct.unpack_from("<6H", entry, 14) +
                     struct.unpack_from("<2H", entry, 28))
            long_parts.insert(0, "".join(chr(c) for c in chunk
                                         if c not in (0x0000, 0xFFFF)))
            continue

        base = entry[0:8].decode("ascii", "replace").rstrip()
        ext = entry[8:11].decode("ascii", "replace").rstrip()
        short = base + ("." + ext if ext else "")
        long_name = "".join(long_parts)
        long_parts = []

        if long_name.lower() != wanted.lower() and short.lower() != wanted.lower():
            continue

        first = struct.unpack_from("<H", entry, 26)[0]
        size = struct.unpack_from("<I", entry, 28)[0]

        fat_off = geometry["fat_off"]
        per = geometry["per_cluster"] * geometry["bytes_per"]
        data_off = geometry["data_off"]

        clusters, cluster = [], first
        while 2 <= cluster < 0xFFF8:
            clusters.append(cluster)
            cluster = struct.unpack_from("<H", image, fat_off + cluster * 2)[0]
            if len(clusters) > 65524:
                raise ValueError("цепочка кластеров зациклилась")

        blob = b"".join(
            image[data_off + (c - 2) * per:data_off + (c - 1) * per]
            for c in clusters)
        return long_name, short, size, blob[:size]

    return None


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
        ROOT, "release", "ev3-sd-boot.img")

    if not os.path.exists(path):
        return fail("нет файла: %s" % path)

    image = open(path, "rb").read()
    print("образ: %s (%d байт, %.1f МБ)"
          % (os.path.basename(path), len(image), len(image) / 1048576))

    #  ---- MBR ----
    parts = parse_mbr(image)
    if len(parts) != 2:
        return fail("в MBR %d разделов, а нужно 2" % len(parts))
    (t1, s1, n1), (t2, s2, n2) = parts
    if t1 not in (0x04, 0x06, 0x0E):
        return fail("первый раздел типа %#x, а нужен FAT16" % t1)
    if t2 != 0x83:
        return fail("второй раздел типа %#x, а нужен Linux (0x83)" % t2)
    if s1 + n1 > s2:
        return fail("разделы пересекаются")
    if (s2 + n2) * SECTOR > len(image):
        return fail("второй раздел выходит за конец файла")
    print("MBR: p1 FAT16 @%d+%d, p2 Linux @%d+%d"
          % (s1, n1, s2, n2))

    #  ---- FAT16 ----
    entries, geometry = fat16_root(image, s1 * SECTOR)
    print("FAT16: %d записей в каталоге, FAT %d секторов, данные @%#x"
          % (len(entries), geometry["fat_size"], geometry["data_off"]))

    found = find_file(image, entries, geometry, "uImage")
    if not found:
        return fail("в корне нет uImage")
    long_name, short, size, blob = found
    print("uImage: длинное имя %r, короткое %r, %d байт"
          % (long_name, short, size))

    if long_name.lower() != "uimage":
        return fail("длинное имя %r, а загрузчик ищет uImage" % long_name)

    #  ---- the kernel must be the stock one ----
    stock = open(STOCK, "rb").read()
    want = stock[UIMAGE_OFF:UIMAGE_OFF + UIMAGE_LEN]
    if blob != want:
        return fail("содержимое uImage не совпадает со стоковым ядром")

    magic, hcrc, _t, ksize, _l, _e, dcrc = struct.unpack_from(
        ">IIIIIII", blob, 0)
    if magic != 0x27051956:
        return fail("uImage: неверная сигнатура")
    header = bytearray(blob[:64])
    header[4:8] = b"\x00\x00\x00\x00"
    if zlib.crc32(bytes(header)) & 0xFFFFFFFF != hcrc:
        return fail("uImage: CRC заголовка не сходится")
    if zlib.crc32(blob[64:64 + ksize]) & 0xFFFFFFFF != dcrc:
        return fail("uImage: CRC ядра не сходится")
    print("uImage: это стоковое ядро, CRC заголовка и данных сходятся")

    #  ---- partition 2: cramfs ----
    blob2 = image[s2 * SECTOR:s2 * SECTOR + n2 * SECTOR]
    if blob2[0:4] != b"\x45\x3d\xcd\x28":
        return fail("второй раздел не cramfs")

    from cramfs import Cramfs
    fs = Cramfs(blob2, 0)
    tree = list(fs.walk())
    print("cramfs: %d записей, размер ФС %d байт" % (len(tree), fs.size))
    if len(tree) < 1000:
        return fail("в cramfs всего %d записей" % len(tree))

    #  The filesystem must actually fit inside the partition.
    if fs.size > len(blob2):
        return fail("ФС (%d) больше раздела (%d)" % (fs.size, len(blob2)))

    print()
    print("ИТОГ: образ SD пригоден для загрузки без записи во флеш.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
