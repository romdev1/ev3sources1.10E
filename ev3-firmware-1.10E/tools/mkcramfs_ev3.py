#!/usr/bin/env python3
"""Rebuild the EV3 1.10E cramfs (LE inodes, word-counted names, shared data).

Usage:
  mkcramfs_ev3.py <firmware.bin> <cramfs_offset> <out.bin> [--verify]

Reads the tree + metadata from the original image, takes file contents from the
extracted rootfs/ directory, and writes a new cramfs.  With --verify it also
compares the result with the original bytes.
"""
import hashlib
import os
import struct
import sys
import zlib

BLK = 4096
SB = 0x40


class Node:
    __slots__ = ("name", "mode", "uid", "gid", "size", "off", "children",
                 "content", "data_off", "inode_off")

    def __init__(self, name, mode, uid, gid, size, off):
        self.name, self.mode, self.uid, self.gid = name, mode, uid, gid
        self.size, self.off = size, off
        self.children = []
        self.content = None
        self.data_off = None
        self.inode_off = None

    @property
    def isdir(self):
        return self.mode & 0o170000 == 0o040000

    @property
    def isreg(self):
        return self.mode & 0o170000 == 0o100000


class Image:
    def __init__(self, raw, base):
        self.raw, self.base = raw, base
        self.size = struct.unpack_from("<I", raw, base + 4)[0]

    def inode(self, off):
        w0, w1, w2 = struct.unpack_from("<III", self.raw, self.base + off)
        nw = w2 & 0x3F
        return Node(
            self.raw[self.base + off + 12:self.base + off + 12 + nw * 4].split(b"\0")[0].decode("latin1"),
            w0 & 0xFFFF, w0 >> 16, w1 >> 24, w1 & 0xFFFFFF,
            ((w2 >> 6) & 0x3FFFFFF) * 4,
        ), off, nw

    def parse(self):
        root, off, _ = self.inode(SB)
        root.inode_off = off
        self._fill(root, off)
        return root

    def _fill(self, node, inode_off):
        if not node.isdir or node.size == 0:
            return
        o = node.off
        end = o + node.size
        while o < end:
            child, _, nw = self.inode(o)
            if nw == 0:
                break
            child.inode_off = o
            node.children.append(child)
            self._fill(child, o)
            o += 12 + nw * 4

    def read_data(self, node):
        nblocks = (node.size + BLK - 1) // BLK
        if nblocks == 0:
            return b""
        start = self.base + node.off
        ends = struct.unpack_from("<%dI" % nblocks, self.raw, start)
        out = bytearray()
        pos = start + 4 * nblocks
        for i in range(nblocks):
            e = self.base + ends[i]
            out += zlib.decompress(self.raw[pos:e])
            pos = e
        return bytes(out[:node.size])


def load_contents(root, rootfs, img):
    """Attach file contents: prefer rootfs/ on disk, fall back to the image."""
    def walk(n, path):
        if n.isdir:
            for c in n.children:
                walk(c, path + "/" + c.name)
            return
        kind = n.mode & 0o170000
        if kind == 0o100000:            # regular file
            p = os.path.join(rootfs, path.lstrip("/"))
            if os.path.isfile(p):
                n.content = open(p, "rb").read()
            else:
                n.content = img.read_data(n)
        elif kind == 0o120000:          # symlink: payload is the target path
            n.content = img.read_data(n)
        else:                           # device / fifo / socket: size holds rdev
            n.content = b""
    walk(root, "")
    return root


def name_words(name):
    # EV3 variant: name is padded to a 4-byte boundary, NUL only if it fits
    if not name:
        return 0
    return (len(name) + 3) // 4


def build(root, orig_size, orig_flags=0, orig_name=b"Compressed"):
    # ---- pass 1: directory offsets (preorder, contiguous) ----
    cur = SB + 12          # after superblock + root inode

    def assign_dirs(n):
        nonlocal cur
        if not n.isdir:
            return
        if not n.children:
            n.off, n.size = 0, 0
            return
        n.off = cur
        n.size = sum(12 + name_words(c.name) * 4 for c in n.children)
        cur += n.size
        for c in n.children:
            assign_dirs(c)
    assign_dirs(root)

    # ---- pass 2: file data offsets, dedupe identical payloads ----
    shared = {}
    for_blocks = []

    def assign_data(n):
        nonlocal cur
        if n.isdir:
            for c in n.children:
                assign_data(c)
            return
        if n.mode & 0o170000 in (0o100000, 0o120000):
            n.size = len(n.content)
        if not n.size:
            n.off = n.data_off = 0
            return
        if n.mode & 0o170000 not in (0o100000, 0o120000):
            # device / fifo / socket: the size field is the rdev, no data
            n.off = n.data_off = 0
            return
        key = hashlib.md5(n.content).digest()
        if key in shared:
            n.off = n.data_off = shared[key]
            return
        n.off = n.data_off = cur
        shared[key] = cur
        nblocks = (len(n.content) + BLK - 1) // BLK
        ptr = 4 * nblocks
        body = bytearray()
        for i in range(nblocks):
            body += zlib.compress(n.content[i * BLK:(i + 1) * BLK], 9)
        total = ptr + len(body)
        total += (-total) % 4
        cur += total
    assign_data(root)
    data_end = cur

    # ---- pass 3: emit ----
    out = bytearray(data_end)

    def put_inode(n, at):
        nw = name_words(n.name)
        struct.pack_into("<III", out, at, (n.uid << 16) | n.mode,
                         (n.gid << 24) | (n.size & 0xFFFFFF),
                         (n.off // 4) << 6 | nw)
        nm = n.name.encode("latin1")
        nm = nm.ljust(nw * 4, b"\0")[:nw * 4]
        if nw:
            out[at + 12:at + 12 + nw * 4] = nm

    def emit_dirs(n):
        if not n.isdir or not n.children:
            return
        o = n.off
        for c in n.children:
            put_inode(c, o)
            o += 12 + name_words(c.name) * 4
        for c in n.children:
            emit_dirs(c)
    put_inode(root, SB)
    emit_dirs(root)

    def emit_data(n):
        if n.isdir:
            for c in n.children:
                emit_data(c)
            return
        if not n.size:
            return
        # already written by a twin?
        nblocks = (len(n.content) + BLK - 1) // BLK
        start = n.data_off
        if out[start:start + 4 * nblocks] != b"\0" * (4 * nblocks):
            return
        pos = start + 4 * nblocks
        for i in range(nblocks):
            comp = zlib.compress(n.content[i * BLK:(i + 1) * BLK], 9)
            out[pos:pos + len(comp)] = comp
            pos += len(comp)
            struct.pack_into("<I", out, start + 4 * i, pos)
    emit_data(root)

    # ---- superblock ----
    files = 0
    blocks = 0

    def count(n):
        nonlocal files, blocks
        files += 1
        if n.isdir:
            for c in n.children:
                count(c)
        elif n.mode & 0o170000 == 0o100000:
            blocks += (n.size + BLK - 1) // BLK
    count(root)

    struct.pack_into("<IIII", out, 0, 0x28CD3D45, data_end, orig_flags, 0)
    out[0x10:0x20] = b"Compressed ROMFS"
    struct.pack_into("<IIII", out, 0x20, 0, 0, blocks, files)
    out[0x30:0x40] = orig_name.ljust(16, b"\0")[:16]
    # crc covers the whole image with the crc field itself zeroed
    struct.pack_into("<I", out, 0x20, zlib.crc32(bytes(out)) & 0xFFFFFFFF)
    return bytes(out), files, blocks


def apply_overlay(root, overlay):
    """Overlay a directory tree on top of the image tree.

    overlay/<path>              replaces or adds a file (default mode 0644,
                                0755 under init.d/bin/sbin/usr/bin)
    overlay/.meta               lines: <path> <mode-octal> <uid> <gid>
    overlay/.delete             one path per line, removed from the tree
    """
    if not overlay or not os.path.isdir(overlay):
        return
    meta = {}
    mp = os.path.join(overlay, ".meta")
    if os.path.isfile(mp):
        for line in open(mp, encoding="utf8"):
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            p, mode, uid, gid = line.split()
            meta[p] = (int(mode, 8), int(uid), int(gid))

    def find(path):
        parts = [p for p in path.split("/") if p]
        n = root
        for p in parts:
            nxt = next((c for c in n.children if c.name == p), None)
            if nxt is None:
                return None, None
            n = nxt
        return n, parts

    def add(path, content, mode):
        parts = [p for p in path.split("/") if p]
        n = root
        for p in parts[:-1]:
            nxt = next((c for c in n.children if c.name == p), None)
            if nxt is None:
                nxt = Node(p, 0o040755, 0, 0, 0, 0)
                n.children.append(nxt)
            n = nxt
        m, uid, gid = meta.get(path, (mode, 0, 0))
        node = Node(parts[-1], m, uid, gid, len(content), 0)
        node.content = content
        node.size = len(content)
        n.children.append(node)

    dp = os.path.join(overlay, ".delete")
    if os.path.isfile(dp):
        for line in open(dp, encoding="utf8"):
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            node, parts = find(line)
            if node is None:
                print("overlay: delete %s: not found" % line)
                continue
            parent, _ = find("/".join(parts[:-1])) if len(parts) > 1 else (root, None)
            parent.children.remove(node)
            print("overlay: deleted %s" % line)

    for dirpath, dirnames, filenames in os.walk(overlay):
        rel = os.path.relpath(dirpath, overlay).replace("\\", "/")
        rel = "" if rel == "." else rel
        for f in filenames:
            if f in (".meta", ".delete"):
                continue
            p = (rel + "/" + f) if rel else f
            content = open(os.path.join(dirpath, f), "rb").read()
            node, parts = find(p)
            if node is not None:
                node.content = content
                if p in meta:
                    node.mode, node.uid, node.gid = meta[p]
                print("overlay: replaced %s (%d bytes)" % (p, len(content)))
            else:
                default = 0o100755 if any(s in p for s in ("/init.d/", "bin/", "sbin/")) else 0o100644
                add(p, content, default)
                print("overlay: added %s (%d bytes)" % (p, len(content)))


def main():
    args = []
    overlay = None
    it = sys.argv[1:]
    i = 0
    while i < len(it):
        if it[i] == "--overlay":
            overlay = it[i + 1]
            i += 2
            continue
        if it[i].startswith("--"):
            args.append(it[i])
        else:
            args.append(it[i])
        i += 1
    flags = [a for a in args if a.startswith("--")]
    pos = [a for a in args if not a.startswith("--")]
    src, base, dst = pos[0], int(pos[1], 0), pos[2]
    rootfs = pos[3] if len(pos) > 3 else "rootfs"
    verify = "--verify" in flags
    full = "--full" in flags

    raw = open(src, "rb").read()
    img = Image(raw, base)
    root = img.parse()
    load_contents(root, rootfs, img)
    apply_overlay(root, overlay)

    orig_flags = struct.unpack_from("<I", raw, base + 0x08)[0]
    orig_name = raw[base + 0x30:base + 0x40]
    out, files, blocks = build(root, img.size, orig_flags, orig_name)

    if full:
        if base + len(out) > len(raw):
            raise SystemExit("filesystem does not fit: %d > %d bytes"
                             % (base + len(out), len(raw)))
        if len(out) > 10 * 1024 * 1024:
            raise SystemExit("filesystem exceeds U-Boot filesyssize=10M: %d bytes"
                             % len(out))
        image = bytearray(raw)
        image[base:base + len(out)] = out
        image[base + len(out):] = b"\xff" * (len(raw) - base - len(out))
        open(dst, "wb").write(image)
        print("wrote full firmware %s: %d bytes" % (dst, len(image)))
    else:
        open(dst, "wb").write(out)
        print("wrote %s: %d bytes" % (dst, len(out)))
    print("cramfs: %d bytes (orig %d), %d inodes, %d blocks"
          % (len(out), img.size, files, blocks))

    if verify:
        orig = raw[base:base + img.size]
        same = orig == out
        print("byte-identical:", same)
        if not same:
            n = min(len(orig), len(out))
            diffs = [i for i in range(n) if orig[i] != out[i]]
            print("len orig=%d new=%d  first diff at 0x%x  total diffs=%d"
                  % (len(orig), len(out), diffs[0] if diffs else -1, len(diffs)))


if __name__ == "__main__":
    main()
