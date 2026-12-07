#!/usr/bin/env python3
"""Emit reconstructed/bytecodes.h from validate.o.

Produces the OPCODE struct, the opcode enum (from OpCodes[]) and the
sub-opcode enums (from SubCodes[][]), using the names stored in the binary.
"""
import struct
import sys

sys.path.insert(0, "tools")
from ko_info import Ko


def main():
    ko = Ko("rootfs/home/root/lms2012/source/validate.o")
    data = ko.sec(".data")
    ro = ko.sec(".rodata")
    relmap = {off: sy for off, rt, sy in ko.relocs(".rel.data")}

    def name_at(off):
        if off not in relmap:
            return None
        sy = relmap[off]
        raw = struct.unpack_from("<I", data, off)[0]
        if sy["shndx"] == 6:
            return ro[raw:].split(b"\0")[0].decode("latin1", "replace")
        return None

    opcodes = next(s for s in ko.syms if s["name"] == "OpCodes")
    subcodes = next(s for s in ko.syms if s["name"] == "SubCodes")
    nsub = subcodes["size"] // (0x21 * 8)

    L = []
    L.append("/*")
    L.append(" *  bytecodes.h  --  LMS2012 bytecode definitions")
    L.append(" *")
    L.append(" *  Reconstructed from validate.o (arrays OpCodes / SubCodes) and from")
    L.append(" *  PrimDispatchTabel in lms2012.o.  Names are the ones stored in the")
    L.append(" *  binary; the packing of Params is described at the bottom.")
    L.append(" */")
    L.append("")
    L.append("#ifndef BYTECODES_H")
    L.append("#define BYTECODES_H")
    L.append("")
    L.append("typedef struct")
    L.append("{")
    L.append("  unsigned int  Params;      /* nibble-packed parameter types */")
    L.append("  char         *Name;        /* \"op...\"                       */")
    L.append("} OPCODE;")
    L.append("")
    L.append("#define   OPCODES        256")
    L.append("#define   SUBCODE_GROUPS %d" % nsub)
    L.append("#define   SUBCODES       33")
    L.append("")
    L.append("/* ------------------------------------------------------------------ */")
    L.append("/*  Opcodes                                                            */")
    L.append("/* ------------------------------------------------------------------ */")
    L.append("")
    L.append("enum OpCodes")
    L.append("{")
    for i in range(256):
        w = struct.unpack_from("<I", data, opcodes["val"] + i * 8)[0]
        nm = name_at(opcodes["val"] + i * 8 + 4)
        if nm is None:
            continue
        ident = nm[2:] if nm.startswith("op") else nm
        L.append("  %-28s = 0x%02X,   /* Params 0x%08X */" % (ident, i, w))
    L.append("};")
    L.append("")

    for g in range(nsub):
        names = []
        for i in range(33):
            o = subcodes["val"] + (g * 0x21 + i) * 8
            nm = name_at(o + 4)
            if nm is None:
                continue
            names.append((i, nm))
        if not names:
            continue
        L.append("/* Sub-opcodes, group %d (second nibble of Params == %d).  */" % (g, g))
        L.append("enum SubCodes%d" % g)
        L.append("{")
        for i, nm in names:
            L.append("  %-28s = %d," % (nm, i))
        L.append("};")
        L.append("")

    L.append("/* ------------------------------------------------------------------ */")
    L.append("/*  Params encoding                                                    */")
    L.append("/*                                                                     */")
    L.append("/*  Params is a sequence of nibbles, least significant first.  Each    */")
    L.append("/*  nibble is one parameter:                                          */")
    L.append("/*                                                                     */")
    L.append("/*    0x0, 0x4   literal byte, printed as a character                  */")
    L.append("/*    0x1        constant, 8 bit   (LC1)                               */")
    L.append("/*    0x2        constant, 16 bit  (LC2)                               */")
    L.append("/*    0x3        constant, 32 bit  (LC4)                               */")
    L.append("/*    0x5        label, 8 bit                                          */")
    L.append("/*    0x6        label, 16 bit                                         */")
    L.append("/*    0x7        label, 32 bit                                         */")
    L.append("/*    0x8..0xB   local variable, 8/16/32/float  (DATA8..DATAF)         */")
    L.append("/*    0x28..0x2B global variable, 8/16/32/float                        */")
    L.append("/*                                                                     */")
    L.append("/*  A leading nibble of 0x1 in OpCodes[] means \"this opcode has        */")
    L.append("/*  sub-opcodes\"; the next nibble selects the group in SubCodes[][].   */")
    L.append("/* ------------------------------------------------------------------ */")
    L.append("")
    L.append("extern OPCODE   OpCodes[OPCODES];")
    L.append("extern OPCODE   SubCodes[SUBCODE_GROUPS][SUBCODES];")
    L.append("extern char    *ParTypeNames[4];")
    L.append("extern int      ParMin[3];")
    L.append("extern int      ParMax[3];")
    L.append("")
    L.append("#endif /* BYTECODES_H */")

    open("reconstructed/bytecodes.h", "w", encoding="utf8").write("\n".join(L) + "\n")
    print("wrote reconstructed/bytecodes.h (%d lines)" % len(L))


if __name__ == "__main__":
    main()
