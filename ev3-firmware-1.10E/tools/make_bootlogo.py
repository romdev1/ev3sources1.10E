#!/usr/bin/env python3
"""Generate the 160x15 boot logo bitmap used by libc_ui's cUiRunScreen.

The original is `mindstorms_bits`: 160x15, 1 bit per pixel, row major,
LSB first, 20 bytes per row, 300 bytes total.  It is drawn at (8, 39)
right after the screen is cleared:

    dLcdDrawPicture(Lcd, 1, 8, 0x27, 0xA0, 0xF, mindstorms_bits);

The glyphs below follow the metrics of the original wordmark: a 13x13
cell, 3 pixel strokes, left/middle/right column at 0-2 / 5-7 / 10-12 and
top/middle/bottom row at 0-2 / 5-7 / 10-12.  The word is centred in the
160 pixel strip with a 6 pixel gap, which is close to the 4 pixel gap of
the original ten letter word.

Usage:
  python tools/make_bootlogo.py            # preview as ASCII
  python tools/make_bootlogo.py --bin out  # write the raw 300 bytes
"""
import sys

W, H = 160, 15
BPR = (W + 7) // 8          # 20 bytes per row
GLYPH_W, GLYPH_H = 13, 13
GAP = 6

# 13 columns, 13 rows.  '#' is ink.
GLYPHS = {
    "H": [
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
        "#############",
        "#############",
        "#############",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
    ],
    "A": [
        "#############",
        "#############",
        "#############",
        "###.......###",
        "###.......###",
        "#############",
        "#############",
        "#############",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
    ],
    "C": [
        "#############",
        "#############",
        "#############",
        "###..........",
        "###..........",
        "###..........",
        "###..........",
        "###..........",
        "###..........",
        "###..........",
        "#############",
        "#############",
        "#############",
    ],
    "K": [
        "###......####",
        "###.....####.",
        "###....####..",
        "###...####...",
        "###..####....",
        "###.####.....",
        "#######......",
        "###.####.....",
        "###..####....",
        "###...####...",
        "###....####..",
        "###.....####.",
        "###......####",
    ],
    "E": [
        "#############",
        "#############",
        "#############",
        "###..........",
        "###..........",
        "#############",
        "#############",
        "#############",
        "###..........",
        "###..........",
        "#############",
        "#############",
        "#############",
    ],
    "D": [
        "#############",
        "#############",
        "#############",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
        "###.......###",
        "#############",
        "#############",
        "#############",
    ],
}

TEXT = "HACKED"


def render(text=TEXT, top=2):
    """Return a list of H strings of width W."""
    img = [["."] * W for _ in range(H)]

    width = len(text) * GLYPH_W + (len(text) - 1) * GAP
    x0 = (W - width) // 2

    for i, ch in enumerate(text):
        rows = GLYPHS[ch]
        if len(rows) != GLYPH_H or any(len(r) != GLYPH_W for r in rows):
            raise ValueError("bad glyph %r" % ch)
        ox = x0 + i * (GLYPH_W + GAP)
        for y, row in enumerate(rows):
            for x, c in enumerate(row):
                if c == "#":
                    img[top + y][ox + x] = "#"

    return ["".join(r) for r in img]


def to_bytes(img):
    out = bytearray(BPR * H)
    for y, row in enumerate(img):
        for x, c in enumerate(row):
            if c == "#":
                out[y * BPR + (x >> 3)] |= 1 << (x & 7)
    return bytes(out)


def from_bytes(b):
    img = []
    for y in range(H):
        row = b[y * BPR:(y + 1) * BPR]
        img.append("".join(
            "#" if (row[x >> 3] >> (x & 7)) & 1 else "." for x in range(W)))
    return img


def main():
    img = render()
    data = to_bytes(img)
    assert len(data) == 300, len(data)
    assert from_bytes(data) == img

    if "--bin" in sys.argv:
        path = sys.argv[sys.argv.index("--bin") + 1]
        open(path, "wb").write(data)
        print("wrote %s (%d bytes)" % (path, len(data)))
        return

    print("    " + "".join(str((x // 10) % 10) if x % 10 == 0 else " "
                           for x in range(W)))
    for y, row in enumerate(img):
        print("%2d  %s" % (y, row))


if __name__ == "__main__":
    main()
