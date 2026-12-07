#!/usr/bin/env python3
"""Build a bootable EV3 SD card image: MBR + FAT16 with uImage + cramfs.

The EV3 bootloader tries three things in this order:

  1. boot.scr on the card  -> runs our flashing script
  2. uImage on the card    -> boots THAT kernel, with
                              root=/dev/mmcblk0p2 rw rootwait
  3. otherwise             -> boots the internal SPI flash

Path 2 is what this image is for: the brick boots entirely from the card
and never writes anything to its own flash.  If the image is wrong, you
pull the card out and the brick is exactly as it was.

Layout, matching the loader's expectations (`fatload mmc 0` reads the
first partition, `root=/dev/mmcblk0p2` is the second):

    sector 0            MBR
    2048..              partition 1, FAT16, contains uImage
    +8 MiB..            partition 2, raw cramfs, our filesystem

Partition 2 is a bare cramfs with no ext3 on top, because the stock
firmware already boots cramfs as its root (`root=/dev/ram0 rw
rootfstype=cramfs`), so the kernel is known to handle it; the `rw` flag
is ignored because cramfs forces read-only, exactly as it does in stock.

The kernel is not rebuilt: the uImage is copied out of the stock firmware
byte for byte, so its CRC still verifies.

Usage:
  python tools/mksdimage.py <cramfs.bin> <out.img> [--stock IMAGE]
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

STOCK = os.path.join(ROOT, "firmware", "ev3-image-1.10e.bin")
UIMAGE_OFF = 0x50000
UIMAGE_LEN = 64 + 0x1DE850          # header + payload of the stock kernel

SECTOR = 512
P1_START = 2048                     # 1 MiB alignment
P1_SECTORS = 16384                  # 8 MiB, plenty for a 1.87 MiB kernel
P2_START = P1_START + P1_SECTORS

CLUSTER = 1                         # sectors per cluster
RESERVED = 1
FATS = 2
ROOT_ENTRIES = 512


# ----------------------------------------------------------------------
#  FAT16
# ----------------------------------------------------------------------

def lfn_checksum(short_name):
    """The checksum a long-name entry carries for its 8.3 record."""
    total = 0
    for byte in short_name:
        total = (((total & 1) << 7) + (total >> 1) + byte) & 0xFF
    return total


def short_entry(name8, ext3, attr, cluster, size):
    """One 32 byte directory record."""
    raw = (name8.ljust(8)[:8] + ext3.ljust(3)[:3]).encode("ascii")
    entry = bytearray(32)
    entry[0:11] = raw
    entry[11] = attr
    struct.pack_into("<H", entry, 26, cluster)
    struct.pack_into("<I", entry, 28, size)
    return bytes(entry)


def lfn_entries(long_name, short_name):
    """The VFAT long-name records that precede a short entry."""
    chars = [ord(c) for c in long_name] + [0x0000]
    while len(chars) % 13:
        chars.append(0xFFFF)

    checksum = lfn_checksum(short_name)
    pieces = [chars[i:i + 13] for i in range(0, len(chars), 13)]

    out = []
    for index in range(len(pieces) - 1, -1, -1):
        piece = pieces[index]
        entry = bytearray(32)
        entry[0] = index + 1
        if index == len(pieces) - 1:
            entry[0] |= 0x40                     # last, first on disk
        entry[11] = 0x0F                          # long name
        entry[12] = 0
        entry[13] = checksum
        struct.pack_into("<5H", entry, 1, *piece[0:5])
        struct.pack_into("<6H", entry, 14, *piece[5:11])
        struct.pack_into("<2H", entry, 28, *piece[11:13])
        out.append(bytes(entry))
    return b"".join(out)


def build_fat16(files, sectors):
    """A FAT16 partition of <sectors> sectors holding {name: bytes}."""
    root_sectors = (ROOT_ENTRIES * 32 + SECTOR - 1) // SECTOR

    #  FAT size depends on the cluster count, which depends on the FAT
    #  size.  Two passes settle it, as the specification suggests.
    fat_size = 1
    for _ in range(8):
        data = sectors - RESERVED - FATS * fat_size - root_sectors
        clusters = data // CLUSTER
        needed = ((clusters + 2) * 2 + SECTOR - 1) // SECTOR
        if needed <= fat_size:
            break
        fat_size = needed

    data_sectors = sectors - RESERVED - FATS * fat_size - root_sectors
    clusters = data_sectors // CLUSTER
    if clusters < 4085:
        raise SystemExit("слишком мало кластеров для FAT16: %d" % clusters)

    image = bytearray(sectors * SECTOR)

    #  ---- boot sector ----
    boot = bytearray(SECTOR)
    boot[0:3] = b"\xEB\x3C\x90"
    boot[3:11] = b"MSDOS5.0"
    struct.pack_into("<H", boot, 11, SECTOR)
    boot[13] = CLUSTER
    struct.pack_into("<H", boot, 14, RESERVED)
    boot[16] = FATS
    struct.pack_into("<H", boot, 17, ROOT_ENTRIES)
    struct.pack_into("<H", boot, 19, sectors if sectors < 0x10000 else 0)
    boot[21] = 0xF8
    struct.pack_into("<H", boot, 22, fat_size)
    struct.pack_into("<H", boot, 24, 63)
    struct.pack_into("<H", boot, 26, 255)
    struct.pack_into("<I", boot, 28, P1_START)
    struct.pack_into("<I", boot, 32, sectors if sectors >= 0x10000 else 0)
    boot[36] = 0x80
    boot[38] = 0x29
    struct.pack_into("<I", boot, 39, 0x45563331)          # "EV31"
    boot[43:54] = b"EV3        "
    boot[54:62] = b"FAT16   "
    boot[510] = 0x55
    boot[511] = 0xAA
    image[0:SECTOR] = boot

    #  ---- FAT ----
    fat = bytearray(fat_size * SECTOR)
    struct.pack_into("<H", fat, 0, 0xFFF8)                # media
    struct.pack_into("<H", fat, 2, 0xFFFF)                # end of chain

    next_cluster = 2
    directory = bytearray()
    data_area = bytearray()

    for name, payload in files.items():
        base, _, ext = name.partition(".")
        short = (base.upper().ljust(8)[:8] + ext.upper().ljust(3)[:3]).encode()
        directory += lfn_entries(name, short)

        count = max(1, (len(payload) + CLUSTER * SECTOR - 1) //
                    (CLUSTER * SECTOR))
        first = next_cluster
        for i in range(count):
            struct.pack_into("<H", fat, (first + i) * 2,
                             first + i + 1 if i < count - 1 else 0xFFFF)
        next_cluster += count

        directory += short_entry(base.upper(), ext.upper(), 0x20, first,
                                 len(payload))

        chunk = payload + b"\x00" * (count * CLUSTER * SECTOR - len(payload))
        data_area += chunk

    if next_cluster > clusters + 2:
        raise SystemExit("файлы не влезают: нужно %d кластеров, есть %d"
                         % (next_cluster - 2, clusters))

    #  Both FAT copies.
    fat_off = RESERVED * SECTOR
    for i in range(FATS):
        start = fat_off + i * fat_size * SECTOR
        image[start:start + len(fat)] = fat

    #  Root directory.
    root_off = (RESERVED + FATS * fat_size) * SECTOR
    if len(directory) > ROOT_ENTRIES * 32:
        raise SystemExit("корневой каталог переполнен")
    image[root_off:root_off + len(directory)] = directory

    #  Data area.
    data_off = (RESERVED + FATS * fat_size + root_sectors) * SECTOR
    image[data_off:data_off + len(data_area)] = data_area

    return bytes(image), dict(fat_size=fat_size, clusters=clusters,
                              data_off=data_off, root_off=root_off)


# ----------------------------------------------------------------------
#  MBR
# ----------------------------------------------------------------------

def build_mbr(parts):
    """MBR with the given [(start, sectors, type)] partitions."""
    mbr = bytearray(SECTOR)

    for index, (start, count, ptype) in enumerate(parts):
        entry = 0x1BE + index * 16
        mbr[entry + 0] = 0x00
        mbr[entry + 1:entry + 4] = b"\xFF\xFF\xFF"       # CHS: unused
        mbr[entry + 4] = ptype
        mbr[entry + 5:entry + 8] = b"\xFF\xFF\xFF"
        struct.pack_into("<I", mbr, entry + 8, start)
        struct.pack_into("<I", mbr, entry + 12, count)

    mbr[510] = 0x55
    mbr[511] = 0xAA
    return bytes(mbr)


# ----------------------------------------------------------------------
#  Reading back, so the writer is checked by a reader that shares no code
# ----------------------------------------------------------------------

def read_file_from_fat16(partition, name):
    """Return the bytes of <name> from a FAT16 partition image."""
    boot = partition[:SECTOR]
    bytes_per = struct.unpack_from("<H", boot, 11)[0]
    per_cluster = boot[13]
    reserved = struct.unpack_from("<H", boot, 14)[0]
    fats = boot[16]
    root_entries = struct.unpack_from("<H", boot, 17)[0]
    fat_size = struct.unpack_from("<H", boot, 22)[0]

    fat_off = reserved * bytes_per
    root_off = (reserved + fats * fat_size) * bytes_per
    data_off = root_off + root_entries * 32

    def chain(start):
        out, cluster = [], start
        while 2 <= cluster < 0xFFF8:
            out.append(cluster)
            cluster = struct.unpack_from("<H", partition,
                                         fat_off + cluster * 2)[0]
            if len(out) > 70000:
                raise SystemExit("цепочка кластеров зациклилась")
        return out

    long_name = []
    for index in range(root_entries):
        entry = partition[root_off + index * 32:root_off + (index + 1) * 32]
        if entry[0] == 0x00:
            break
        if entry[0] == 0xE5:
            continue
        if entry[11] == 0x0F:
            piece = (struct.unpack_from("<5H", entry, 1) +
                     struct.unpack_from("<6H", entry, 14) +
                     struct.unpack_from("<2H", entry, 28))
            long_name.insert(0, "".join(chr(c) for c in piece
                                        if c not in (0x0000, 0xFFFF)))
            continue

        base = entry[0:8].decode("ascii").rstrip()
        ext = entry[8:11].decode("ascii").rstrip()
        short = base + ("." + ext if ext else "")
        found = "".join(long_name) or short
        long_name = []

        if found.lower() != name.lower():
            continue

        first = struct.unpack_from("<H", entry, 26)[0]
        size = struct.unpack_from("<I", entry, 28)[0]
        blob = b"".join(partition[data_off + (c - 2) * per_cluster * bytes_per:
                                  data_off + (c - 1) * per_cluster * bytes_per]
                        for c in chain(first))
        return blob[:size]

    return None


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 2:
        sys.exit("usage: mksdimage.py <cramfs.bin> <out.img> [--stock IMAGE]")

    cramfs_path, out_path = args
    stock = STOCK
    if "--stock" in sys.argv:
        stock = sys.argv[sys.argv.index("--stock") + 1]

    with open(stock, "rb") as handle:
        handle.seek(UIMAGE_OFF)
        uimage = handle.read(UIMAGE_LEN)

    with open(cramfs_path, "rb") as handle:
        cramfs = handle.read()

    if uimage[:4] != b"\x27\x05\x19\x56":
        raise SystemExit("uImage: неверная сигнатура")
    if cramfs[0:4] != b"\x45\x3d\xcd\x28":
        raise SystemExit("cramfs: неверная сигнатура")

    p2_sectors = (len(cramfs) + SECTOR - 1) // SECTOR

    fat_part, info = build_fat16({"uImage": uimage}, P1_SECTORS)
    mbr = build_mbr([
        (P1_START, P1_SECTORS, 0x06),        # FAT16
        (P2_START, p2_sectors, 0x83),        # Linux
    ])

    total = (P2_START + p2_sectors) * SECTOR
    image = bytearray(total)
    image[0:SECTOR] = mbr
    image[P1_START * SECTOR:P1_START * SECTOR + len(fat_part)] = fat_part
    image[P2_START * SECTOR:P2_START * SECTOR + len(cramfs)] = cramfs

    #  Read the whole thing back before writing it.
    got = read_file_from_fat16(fat_part, "uImage")
    if got != uimage:
        raise SystemExit("самопроверка: uImage читается обратно неверно")

    with open(out_path, "wb") as handle:
        handle.write(image)

    print("%s" % out_path)
    print("  MBR: p1 FAT16 @%d сектор (%d КиБ), p2 cramfs @%d сектор (%d байт)"
          % (P1_START, P1_SECTORS // 2, P2_START, len(cramfs)))
    print("  FAT16: %d кластеров, FAT %d секторов, каталог @%#x"
          % (info["clusters"], info["fat_size"], info["root_off"]))
    print("  uImage: %d байт, читается обратно верно" % len(uimage))
    print("  размер образа: %d байт (%.1f МБ)" % (total, total / 1048576))
    return 0


if __name__ == "__main__":
    sys.exit(main())
