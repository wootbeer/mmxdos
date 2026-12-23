#!/usr/bin/env python3
"""make_icon.py - draws the port's app icon (original art: pixel letters, no game graphics).

"MMX" in large pixel letters over "DOS" in small ones, on a rounded dark square. Writes
icon/mmxdos-<size>.png for each size below, and icon/mmxdos.ico (Windows) holding the small ones.
Needs Pillow.

    python3 tools/make_icon.py
"""
import os
from PIL import Image, ImageDraw

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "icon")
SIZES = (16, 24, 32, 48, 64, 128, 256, 512, 1024)
ICO_SIZES = (16, 24, 32, 48, 64, 128, 256)

BG = (14, 18, 40)            # near-black navy
BG_EDGE = (40, 60, 120)      # the square's rim
FACE = (240, 246, 255)       # white: the letters' upper half
SHADE = (120, 190, 255)      # pale blue: their lower half
EDGE = (6, 8, 20)            # outline
SUB = (255, 90, 70)          # red: "DOS"
SUB_SHADE = (200, 40, 40)

# 7-high pixel letters
FONT = {
    "M": ["10001", "11011", "10101", "10101", "10001", "10001", "10001"],
    "X": ["10001", "10001", "01010", "00100", "01010", "10001", "10001"],
    "D": ["11110", "10001", "10001", "10001", "10001", "10001", "11110"],
    "O": ["01110", "10001", "10001", "10001", "10001", "10001", "01110"],
    "S": ["01111", "10000", "10000", "01110", "00001", "00001", "11110"],
}


def text_cells(text):
    """the set of (x, y) cells of text, 1 cell between letters, and its width in cells"""
    cells = set()
    x0 = 0
    for ch in text:
        for y, row in enumerate(FONT[ch]):
            for x, bit in enumerate(row):
                if bit == "1":
                    cells.add((x0 + x, y))
        x0 += len(FONT[ch][0]) + 1
    return cells, x0 - 1


def draw_text(d, text, cx, top, cell, face, shade, outline=True):
    cells, width = text_cells(text)
    left = cx - width * cell // 2
    if outline:
        o = max(1, cell // 3)
        for x, y in cells:
            d.rectangle([left + x * cell - o, top + y * cell - o,
                         left + (x + 1) * cell - 1 + o, top + (y + 1) * cell - 1 + o], fill=EDGE)
    for x, y in cells:
        d.rectangle([left + x * cell, top + y * cell, left + (x + 1) * cell - 1, top + (y + 1) * cell - 1],
                    fill=face if y < 4 else shade)


def icon(size):
    """the icon at one size; the smallest leave out "DOS", which would not read"""
    im = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    rim = max(1, size // 32)
    d.rounded_rectangle([0, 0, size - 1, size - 1], radius=size // 6, fill=BG_EDGE + (255,))
    d.rounded_rectangle([rim, rim, size - 1 - rim, size - 1 - rim], radius=max(1, size // 6 - rim), fill=BG + (255,))
    big = max(1, size * 3 // 4 // 17)           # "MMX" is 17 cells wide
    if size < 32:
        draw_text(d, "MMX", size // 2, (size - 7 * big) // 2, big, FACE, SHADE, outline=False)
        return im
    small = max(1, big * 2 // 5)
    gap = small * 3
    h = 7 * big + gap + 7 * small
    top = (size - h) // 2
    draw_text(d, "MMX", size // 2, top, big, FACE, SHADE)
    draw_text(d, "DOS", size // 2, top + 7 * big + gap, small, SUB, SUB_SHADE)
    return im


def main():
    os.makedirs(OUT, exist_ok=True)
    images = {s: icon(s) for s in SIZES}
    for s, im in images.items():
        im.save(os.path.join(OUT, "mmxdos-%d.png" % s))
    # each size as drawn, not scaled from the largest
    images[256].save(os.path.join(OUT, "mmxdos.ico"), sizes=[(s, s) for s in ICO_SIZES],
                     append_images=[images[s] for s in ICO_SIZES if s != 256])
    print("wrote", len(SIZES), "PNGs and mmxdos.ico to", os.path.normpath(OUT))


if __name__ == "__main__":
    main()
