#!/usr/bin/env python3
"""EV3 1.10E cramfs reader (little-endian inodes, block end-pointer table)."""
import os
import struct
import sys
import zlib

BLK = 4096
MAGIC = 0x28CD3D45


class Cramfs:
    def __init__(self, data: bytes, base: int):
        self.d = data
        self.base = base
        magic, size, flags, future = struct.unpack_from("<IIII", data, base)
        if magic != MAGIC:
            raise ValueError("bad magic %08x" % magic)
        self.size = size
        self.name = data[base + 0x30:base + 0x40].split(b"\0")[0].decode("latin1")
        self.crc, self.edition, self.blocks, self.files = struct.unpack_from("<IIII", data, base + 0x20)
        # The root inode follows the 0x40-byte superblock directly.
        self.root = base + 0x40

    def inode(self, off):
        w0, w1, w2 = struct.unpack_from("<III", self.d, off)
        nwords = w2 & 0x3F
        doff = ((w2 >> 6) & 0x3FFFFFF) * 4
        raw = self.d[off + 12: off + 12 + nwords * 4]
        name = raw.split(b"\0")[0].decode("latin1")
        return dict(mode=w0 & 0xFFFF, uid=w0 >> 16, size=w1 & 0xFFFFFF,
                    gid=w1 >> 24, nwords=nwords, off=doff, name=name,
                    inode_off=off)

    def children(self, ino):
        o = self.base + ino["off"]
        end = o + ino["size"]
        while o < end:
            e = self.inode(o)
            if e["nwords"] == 0:
                break
            yield e
            o += 12 + e["nwords"] * 4

    def read(self, ino):
        size = ino["size"]
        if size == 0:
            return b""
        nblocks = (size + BLK - 1) // BLK
        start = self.base + ino["off"]
        ends = struct.unpack_from("<%dI" % nblocks, self.d, start)
        out = bytearray()
        pos = start + 4 * nblocks
        for i in range(nblocks):
            end = self.base + ends[i]
            if end <= pos or end > self.base + self.size:
                raise ValueError("bad block ptr %x" % ends[i])
            raw = self.d[pos:end]
            try:
                out += zlib.decompress(raw)
            except zlib.error:
                out += raw
            pos = end
        return bytes(out[:size])

    def walk(self, ino=None, path=""):
        if ino is None:
            ino = self.inode(self.root)
        yield path or "/", ino
        if ino["mode"] & 0o170000 == 0o040000:
            for c in self.children(ino):
                yield from self.walk(c, path + "/" + c["name"])


def main():
    img = sys.argv[1]
    base = int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x250000
    outdir = sys.argv[3] if len(sys.argv) > 3 else "rootfs"
    fs = Cramfs(open(img, "rb").read(), base)
    print(f"fs name={fs.name!r} size={fs.size} blocks={fs.blocks} files={fs.files}")
    for path, ino in fs.walk():
        kind = ino["mode"] & 0o170000
        isdir = kind == 0o040000
        if isdir:
            continue
        if kind not in (0o100000, 0o120000):
            print(f"node {path} mode {ino['mode']:o} rdev {ino['size']}")
            continue
        dest = os.path.join(outdir, path.lstrip("/"))
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        try:
            data = fs.read(ino)
        except Exception as e:
            print("FAIL", path, e)
            continue
        if kind == 0o120000:
            print(f"link {path} -> {data.decode('latin1')}")
            continue
        with open(dest, "wb") as f:
            f.write(data)
        print(f"file {path} {len(data)}")


if __name__ == "__main__":
    main()
