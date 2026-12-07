#!/usr/bin/env python3
"""Report everything needed to reconstruct a .ko back to C.

For a kernel module it prints:
  * module info (modinfo, parameters, vermagic)
  * functions with sizes and the externals each one calls
  * globals with their section/offset/size and initial contents
    (relocations applied, pointers annotated)
  * strings with addresses

Usage:
  ko_info.py <module.ko> [--data] [--strings]
"""
import struct
import sys

R_ARM = {2: "ABS32", 28: "CALL", 3: "REL32", 29: "JUMP24"}


class Ko:
    def __init__(self, path):
        self.d = open(path, "rb").read()
        if self.d[:4] != b"\x7fELF":
            raise SystemExit("%s is not an ELF file" % path)
        shoff = struct.unpack_from("<I", self.d, 0x20)[0]
        self.shentsize, shnum, shstrndx = struct.unpack_from("<HHH", self.d, 0x2E)
        self.sh = [struct.unpack_from("<IIIIIIIIII", self.d, shoff + i * 40)
                   for i in range(shnum)]
        strtab = self.d[self.sh[shstrndx][4]:self.sh[shstrndx][4] + self.sh[shstrndx][5]]
        self.names = [strtab[s[0]:].split(b"\0")[0].decode() for s in self.sh]
        self.syms = []
        for i, n in enumerate(self.names):
            if n == ".symtab":
                self.symtab, self.symstr = self.sh[i], self.sh[i + 1]
        for i in range(self.symtab[5] // 16):
            nm, val, sz, info, other, shndx = struct.unpack_from(
                "<IIIBBH", self.d, self.symtab[4] + i * 16)
            self.syms.append(dict(
                name=self.d[self.symstr[4] + nm:].split(b"\0")[0].decode("latin1"),
                val=val, size=sz, shndx=shndx, type=info & 0xF, bind=info >> 4))

    def sec(self, name):
        i = self.names.index(name)
        return self.d[self.sh[i][4]:self.sh[i][4] + self.sh[i][5]]

    def relocs(self, relname):
        if relname not in self.names:
            return []
        r = self.sec(relname)
        out = []
        for i in range(0, len(r), 8):
            off, info = struct.unpack_from("<II", r, i)
            out.append((off, info & 0xFF, self.syms[info >> 8]))
        return out

    def where(self, sym):
        if sym["shndx"] == 0:
            return "extern"
        s = self.names[sym["shndx"]]
        return "%s+0x%x" % (s, sym["val"])


def cstr(buf, off):
    return buf[off:].split(b"\0")[0]


def main():
    path = sys.argv[1]
    show_data = "--data" in sys.argv
    show_str = "--strings" in sys.argv
    ko = Ko(path)

    print("=" * 70)
    print("MODULE:", path.split("/")[-1].split("\\")[-1])
    print("=" * 70)

    modinfo = ko.sec(".modinfo") if ".modinfo" in ko.names else b""
    print("\n-- modinfo --")
    o = 0
    while o < len(modinfo):
        s = cstr(modinfo, o)
        if s:
            print("   %s" % s.decode("latin1"))
        o += len(s) + 1
    if not modinfo:
        print("   (none)")

    print("\n-- functions --")
    funcs = [s for s in ko.syms if s["type"] == 2 and s["shndx"] != 0]
    funcs.sort(key=lambda s: s["val"])
    calls = {}
    for off, rtype, sym in ko.relocs(".rel.text"):
        if rtype in (28, 29) and sym["shndx"] == 0:
            for f in funcs:
                if f["val"] <= off < f["val"] + f["size"]:
                    calls.setdefault(f["name"], []).append(sym["name"])
                    break
    for f in funcs:
        ext = ", ".join(sorted(set(calls.get(f["name"], []))))
        print("   %-28s %5d bytes%s" % (f["name"], f["size"],
                                        ("   -> " + ext) if ext else ""))

    print("\n-- globals --")
    objs = [s for s in ko.syms if s["type"] == 1 and s["shndx"] != 0]
    objs.sort(key=lambda s: (s["shndx"], s["val"]))
    for s in objs:
        print("   %-28s %-14s +0x%03x  %d bytes"
              % (s["name"], ko.names[s["shndx"]], s["val"], s["size"]))

    if show_data:
        print("\n-- .data as C --")
        data = bytearray(ko.sec(".data"))
        for off, rtype, sym in ko.relocs(".rel.data"):
            if rtype == 2:
                struct.pack_into("<I", data, off, sym["val"])
        # annotate pointer targets
        ptrs = {}
        for off, rtype, sym in ko.relocs(".rel.data"):
            ptrs[off] = sym["name"] if sym["name"] else "<anon>"
        objs = [s for s in ko.syms if s["type"] == 1 and s["shndx"] != 0
                and ko.names[s["shndx"]] == ".data" and s["bind"] == 1]
        objs.sort(key=lambda s: s["val"])
        for s in objs:
            if s["size"] > 4096:
                print("   /* %s: %d bytes, see table dump */" % (s["name"], s["size"]))
                continue
            print("   %s  (%d bytes)" % (s["name"], s["size"]))
            a, b = s["val"], s["val"] + s["size"]
            for o in range(a, b, 16):
                chunk = data[o:min(o + 16, b)]
                words = " ".join("%08x" % struct.unpack_from("<I", chunk, i)[0]
                                 for i in range(0, len(chunk) - 3, 4))
                note = ""
                if o in ptrs:
                    note = "  ; -> %s" % ptrs[o]
                print("      +%03x  %s%s" % (o - a, words, note))

    if show_str:
        print("\n-- .rodata objects as hex --")
        ro = ko.sec(".rodata")
        objs = [s for s in ko.syms if s["type"] == 1 and s["shndx"] != 0
                and ko.names[s["shndx"]] == ".rodata"]
        objs.sort(key=lambda s: s["val"])
        for s in objs:
            if s["size"] == 0:
                continue
            body = ro[s["val"]:s["val"] + s["size"]]
            print("   %-24s (%d)  %s" % (s["name"], s["size"], body.hex(" ")))

        print("\n-- strings --")
        for secname in (".rodata.str1.1", ".rodata"):
            if secname not in ko.names:
                continue
            buf = ko.sec(secname)
            o = 0
            while o < len(buf):
                s = cstr(buf, o)
                if len(s) >= 3 and all(32 <= c < 127 or c in (9, 10) for c in s):
                    print("   %-14s %04x  %r" % (secname, o, s.decode("latin1")))
                o += len(s) + 1


if __name__ == "__main__":
    main()
