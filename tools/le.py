"""Read the LE (linear executable) inside MMXRUN.EXE.

MMXRUN.EXE is a DOS/4GW bound executable: the DOS/4GW stub (MZ + BW blocks),
then the game's own MZ stub whose e_lfanew points at the LE header.
Offsets in the LE header that say "data pages" are from the start of the file;
the others are from the LE header.

  python3 tools/le.py MMXRUN.EXE          print header, objects, entry
"""
import struct, sys


class LE:
    def __init__(self, path):
        self.d = d = open(path, 'rb').read()
        self.le = self._find_le()
        h = lambda off: struct.unpack_from('<I', d, self.le + off)[0]
        self.pagecount = h(0x14)
        self.eip_obj, self.eip = h(0x18), h(0x1c)
        self.esp_obj, self.esp = h(0x20), h(0x24)
        self.pagesize, self.lastpage = h(0x28), h(0x2c)
        self.objtab, self.objcnt = h(0x40), h(0x44)
        self.pagetab = h(0x48)
        self.restab, self.entrytab = h(0x58), h(0x5c)
        self.fixpage, self.fixrec = h(0x68), h(0x6c)
        # DOS/4GW bound files count data pages from the game's own MZ stub, not the file start
        self.datapages = self.mz + h(0x80)
        self.nonres, self.nonreslen = h(0x88), h(0x8c)
        self.debugoff, self.debuglen = h(0x98), h(0x9c)
        self.objects = []
        for i in range(self.objcnt):
            vs, base, fl, pi, pc, _ = struct.unpack_from('<6I', d, self.le + self.objtab + i * 24)
            self.objects.append(dict(n=i + 1, vsize=vs, base=base, flags=fl, page=pi, pages=pc))
        self._load()

    def _find_le(self):
        d = self.d
        o = 0
        while True:
            o = d.find(b'MZ', o)
            if o < 0:
                raise ValueError('no LE header')
            lf = struct.unpack_from('<I', d, o + 0x3c)[0]
            if o + lf + 2 <= len(d) and d[o + lf:o + lf + 2] == b'LE':
                self.mz = o
                return o + lf
            o += 1

    def page_file_offset(self, page):  # 1-based
        # LE page table entry: 3 bytes page number (big-endian-ish hi/lo), 1 byte flags
        e = self.d[self.le + self.pagetab + (page - 1) * 4: self.le + self.pagetab + page * 4]
        num = (e[0] << 16) | (e[1] << 8) | e[2]
        return self.datapages + (num - 1) * self.pagesize

    def _load(self):
        """Build each object's image (without fixups applied)."""
        self.images = {}
        for o in self.objects:
            img = bytearray()     # only the bytes stored in the file; the rest of vsize is zeros
            for k in range(o['pages']):
                p = o['page'] + k
                off = self.page_file_offset(p)
                size = self.lastpage if p == self.pagecount else self.pagesize
                chunk = self.d[off:off + size]
                start = k * self.pagesize
                if start + len(chunk) > len(img):
                    img.extend(b'\0' * (start + len(chunk) - len(img)))
                img[start:start + len(chunk)] = chunk
            self.images[o['n']] = img

    def fixups(self):
        """Yield (obj, offset_in_obj, type, target_obj, target_off) for every internal fixup."""
        d, le = self.d, self.le
        for o in self.objects:
            for k in range(o['pages']):
                p = o['page'] + k
                a = struct.unpack_from('<I', d, le + self.fixpage + (p - 1) * 4)[0]
                b = struct.unpack_from('<I', d, le + self.fixpage + p * 4)[0]
                q = le + self.fixrec + a
                end = le + self.fixrec + b
                while q < end:
                    src, flg = d[q], d[q + 1]; q += 2
                    srcs = []
                    if src & 0x20:
                        cnt = d[q]; q += 1
                    else:
                        srcs.append(struct.unpack_from('<h', d, q)[0]); q += 2
                    if flg & 3 != 0:
                        raise NotImplementedError('fixup target type %x' % flg)
                    if flg & 0x40:
                        tobj = struct.unpack_from('<H', d, q)[0]; q += 2
                    else:
                        tobj = d[q]; q += 1
                    toff = 0
                    if (src & 0xf) != 2:  # not a selector fixup
                        if flg & 0x10:
                            toff = struct.unpack_from('<I', d, q)[0]; q += 4
                        else:
                            toff = struct.unpack_from('<H', d, q)[0]; q += 2
                    if src & 0x20:
                        for _ in range(cnt):
                            srcs.append(struct.unpack_from('<h', d, q)[0]); q += 2
                    for s in srcs:
                        yield o['n'], k * self.pagesize + s, src & 0xf, tobj, toff


def main():
    le = LE(sys.argv[1])
    print('LE header at %#x, data pages at %#x, %d pages of %#x' % (le.le, le.datapages, le.pagecount, le.pagesize))
    print('entry %d:%#x  stack %d:%#x' % (le.eip_obj, le.eip, le.esp_obj, le.esp))
    print('debug info %#x len %#x' % (le.debugoff, le.debuglen))
    for o in le.objects:
        print('object %d base %#08x vsize %#08x flags %#06x pages %d..%d' % (
            o['n'], o['base'], o['vsize'], o['flags'], o['page'], o['page'] + o['pages'] - 1))
    from collections import Counter
    c = Counter((f[0], f[2], f[3]) for f in le.fixups())
    for k, v in sorted(c.items()):
        print('fixups obj %d type %d -> obj %d: %d' % (*k, v))


if __name__ == '__main__':
    main()
