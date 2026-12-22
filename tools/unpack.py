"""Unpack the game's packed files (FRS, BLS, SCS, STS, OVS).

  python3 tools/unpack.py FILE... [-o DIR]     writes FILE.bin (to DIR if given)

They are LZSS, the classic Okumura kind, as the game's reader at 0x33E81 does it:
  - a 4096-byte window, all zeros at the start, written from 0xFEE
  - a flag byte, read bit 0 first: 1 = a literal byte, 0 = a reference of two bytes
    b1 b2: position b1 | (b2 & 0xF0) << 4 in the window, length (b2 & 0x0F) + 3
The first byte (03 in every file) is skipped: the game reads the file to 0x143988 and unpacks
from 0x143989. The rest is packed data to the end of the file.
"""
import os, sys


def unpack(src):
    win = bytearray(4096)
    r = 0xFEE
    out = bytearray()
    i, n = 1, len(src)
    flags = 0
    while i < n:
        flags >>= 1
        if not flags & 0x100:
            flags = src[i] | 0xFF00
            i += 1
            if i >= n:
                break
        if flags & 1:
            c = src[i]; i += 1
            out.append(c); win[r] = c; r = (r + 1) & 0xFFF
        else:
            if i + 1 >= n:
                break
            b1, b2 = src[i], src[i + 1]; i += 2
            pos = b1 | (b2 & 0xF0) << 4
            for k in range((b2 & 0x0F) + 3):
                c = win[(pos + k) & 0xFFF]
                out.append(c); win[r] = c; r = (r + 1) & 0xFFF
    return bytes(out)


def main():
    args = sys.argv[1:]
    outdir = None
    if '-o' in args:
        k = args.index('-o'); outdir = args[k + 1]; del args[k:k + 2]
        os.makedirs(outdir, exist_ok=True)
    for f in args:
        data = unpack(open(f, 'rb').read())
        dst = os.path.join(outdir, os.path.basename(f) + '.bin') if outdir else f + '.bin'
        open(dst, 'wb').write(data)
        print('%s: %d -> %d bytes' % (f, os.path.getsize(f), len(data)))


if __name__ == '__main__':
    main()
