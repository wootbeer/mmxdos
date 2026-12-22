"""Pictures of the game's files, to look at. They come from your game files: keep them to yourself.
Needs Pillow (pip install pillow). The formats are in docs/FORMATS.md.

  python3 tools/show.py FILE... [-o DIR]
    X.STS, X.OVS     the screen, X.png
    X.FRS            every frame side by side, X.png (colours the file doesn't set are grey)
    STGnLm.BLS       the blocks of a layer, 16 to a row, STGnLm.png
    STGn (a stage, give the path without L0/L1/L2: gamefiles/LVL/STG0)
                     the stage with its layers on top of each other, STGn.png; with --layers
                     each layer on its own too
"""
import glob, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from unpack import unpack


def palette(data, base=None):
    """A palette chunk (first byte, number of bytes, 6-bit values) onto base (or grey)."""
    first, count = struct.unpack_from('<HH', data)
    pal = list(base) if base else [i // 3 for i in range(768)]
    for k, c in enumerate(data[4:4 + count]):
        pal[first + k] = c * 255 // 63
    return pal


def read_sts(data):
    return data[:64000], palette(data[64000:])


def read_frs(data):
    """[(header (18 words), width, height, mask+pixels)], palette"""
    p = 2
    frames = []
    for _ in range(struct.unpack_from('<h', data)[0]):
        head = struct.unpack_from('<18h', data, p); p += 36
        w8, h = data[p], data[p + 1]; p += 2
        frames.append((head, w8 * 8, h, data[p:p + 9 * w8 * h])); p += 9 * w8 * h
    return frames, palette(data[p:])


def frame_pixels(w, h, px):
    """Each row is groups of 8 pixels: a mask byte (bit 7 the first pixel, 1 drawn) then 8 colours.
    Undrawn pixels come out as None."""
    out, q = [], 0
    for y in range(h):
        for g in range(w // 8):
            m = px[q]; q += 1
            for b in range(8):
                out.append(px[q] if m & (0x80 >> b) else None); q += 1
    return out


def read_bls(data):
    """blocks (256 bytes, 16x16), attributes (one byte a block), tables, palette"""
    p = 0
    n = struct.unpack_from('<H', data, p)[0]; p += 2
    blocks = [data[p + i * 256:p + i * 256 + 256] for i in range(n)]; p += 256 * n
    attr = data[p:p + n]; p += n
    a = struct.unpack_from('<H', data, p)[0]; p += 2
    tables = [data[p + i * n:p + (i + 1) * n] for i in range(a)]; p += a * n
    b = struct.unpack_from('<H', data, p)[0]; p += 2
    words = [data[p + i * 2 * n:p + (i + 1) * 2 * n] for i in range(b)]; p += b * 2 * n
    return blocks, attr, tables, words, palette(data[p:], [0] * 768)


def read_scs(data):
    """width, height (blocks), map (block numbers, a row at a time), the rest (start, objects)"""
    w, h = struct.unpack_from('<HH', data)
    return w, h, struct.unpack_from('<%dH' % (w * h), data, 4), data[4 + 2 * w * h:]


def find(path):
    """path in any letter case"""
    if os.path.exists(path):
        return path
    d, f = os.path.split(path)
    for c in os.listdir(d or '.'):
        if c.lower() == f.lower():
            return os.path.join(d, c)
    return None


def layer_image(blocks, pal, w, h, m):
    from PIL import Image
    im = Image.new('RGBA', (w * 16, h * 16))
    tiles = {}
    for y in range(h):
        for x in range(w):
            b = m[y * w + x]
            if b >= len(blocks):
                continue
            if b not in tiles:
                t = Image.frombytes('P', (16, 16), blocks[b])
                t.putpalette(pal)
                t.info['transparency'] = 0
                tiles[b] = t.convert('RGBA')
            im.paste(tiles[b], (x * 16, y * 16))
    return im


def show_stage(base, out, layers):
    from PIL import Image
    imgs = []
    blocks = pal = None
    for k in range(3):
        scs = find(base + 'L%d.SCS' % k) or find(base + 'L%dA.SCS' % k)
        bls = find(base + 'L%d.BLS' % k)
        if bls:                                   # layer 2 uses layer 1's blocks
            blocks, _, _, _, pal = read_bls(unpack(open(bls, 'rb').read()))
        if not scs or not blocks:
            continue
        w, h, m, _ = read_scs(unpack(open(scs, 'rb').read()))
        im = layer_image(blocks, pal, w, h, m)
        imgs.append(im)
        if layers:
            im.save(os.path.join(out, os.path.basename(base) + 'L%d.png' % k))
    if not imgs:
        raise SystemExit('%s: no layers found' % base)
    size = max(i.size for i in imgs)
    full = Image.new('RGBA', size, (0, 0, 0, 255))
    for im in imgs:
        full.alpha_composite(im)
    dst = os.path.join(out, os.path.basename(base) + '.png')
    full.save(dst)
    return dst


def main():
    from PIL import Image
    args = sys.argv[1:]
    out = '.'
    layers = '--layers' in args
    args = [a for a in args if a != '--layers']
    if '-o' in args:
        k = args.index('-o'); out = args[k + 1]; del args[k:k + 2]
    os.makedirs(out, exist_ok=True)
    for f in args:
        name, ext = os.path.splitext(os.path.basename(f))
        ext = ext.upper()
        dst = os.path.join(out, name + '.png')
        if not ext:
            print(show_stage(f, out, layers))
            continue
        data = unpack(open(f, 'rb').read())
        if ext in ('.STS', '.OVS'):
            pix, pal = read_sts(data)
            im = Image.frombytes('P', (320, 200), pix)
            im.putpalette(pal)
        elif ext == '.FRS':
            frames, pal = read_frs(data)
            wid = sum(w + 2 for _, w, h, _ in frames) or 1
            hei = max((h for _, w, h, _ in frames), default=1)
            im = Image.new('RGBA', (wid, hei))
            x = 0
            for _, w, h, px in frames:
                for i, c in enumerate(frame_pixels(w, h, px)):
                    if c is not None:
                        im.putpixel((x + i % w, i // w), tuple(pal[3 * c:3 * c + 3]) + (255,))
                x += w + 2
        elif ext == '.BLS':
            blocks, _, _, _, pal = read_bls(data)
            rows = (len(blocks) + 15) // 16
            im = Image.new('P', (256, rows * 16))
            im.putpalette(pal)
            for i, b in enumerate(blocks):
                im.paste(Image.frombytes('P', (16, 16), b), (i % 16 * 16, i // 16 * 16))
        else:
            print('%s: not a file this shows' % f)
            continue
        im.save(dst)
        print(dst)


if __name__ == '__main__':
    main()
