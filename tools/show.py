"""Pictures of the game's files, to look at. They come from your game files: keep them to yourself.

  python3 tools/show.py FILE.STS... [-o DIR]      a full screen as PNG (needs Pillow)

STS (and OVS) screens, once unpacked (tools/unpack.py): 64000 bytes of 320x200 pixels, a row at a
time, then 4 bytes (00 00 80 01: from colour 0, 0x180 bytes) and 128 colours of 6-bit RGB. Colours
128-255 aren't in the file (the game keeps its own there); they are shown grey.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from unpack import unpack


def screen(data):
    from PIL import Image
    pix, head, pal6 = data[:64000], data[64000:64004], data[64004:64004 + 384]
    first, count = head[0] | head[1] << 8, head[2] | head[3] << 8
    pal = [i // 3 for i in range(768)]           # grey for what the file doesn't set
    for k, c in enumerate(pal6[:count]):
        pal[first * 3 + k] = c * 255 // 63
    im = Image.frombytes('P', (320, 200), pix)
    im.putpalette(pal)
    return im


def main():
    args = sys.argv[1:]
    outdir = '.'
    if '-o' in args:
        k = args.index('-o'); outdir = args[k + 1]; del args[k:k + 2]
    os.makedirs(outdir, exist_ok=True)
    for f in args:
        ext = os.path.splitext(f)[1].upper()
        if ext not in ('.STS', '.OVS'):
            print('%s: not a screen (STS, OVS) yet' % f)
            continue
        dst = os.path.join(outdir, os.path.splitext(os.path.basename(f))[0] + '.png')
        screen(unpack(open(f, 'rb').read())).save(dst)
        print(dst)


if __name__ == '__main__':
    main()
