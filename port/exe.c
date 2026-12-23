/* Reads the player's MMXRUN.EXE: a DOS/4GW bound LE program. Puts its two objects at their own
 * addresses (code 0x10000, data 0x80000) with the fixups applied, so an address in
 * decomp/symbols.txt is the address here. */
#include "machine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXE_SIZE 1588083
static const char EXE_SHA1[] = "f416de3dce75c5e42ff5356a80ee0698ce6e35b7";

static uint32_t rol(uint32_t v, int n) { return v << n | v >> (32 - n); }

static void sha1_block(uint32_t h[5], const uint8_t *p)
{
    uint32_t w[80], a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
    int i;

    for (i = 0; i < 16; i++)
        w[i] = (uint32_t)p[i * 4] << 24 | p[i * 4 + 1] << 16 | p[i * 4 + 2] << 8 | p[i * 4 + 3];
    for (; i < 80; i++)
        w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    for (i = 0; i < 80; i++) {
        uint32_t f = i < 20 ? (b & c) | (~b & d) : i < 40 ? b ^ c ^ d
                   : i < 60 ? (b & c) | (b & d) | (c & d) : b ^ c ^ d;
        uint32_t k = i < 20 ? 0x5A827999 : i < 40 ? 0x6ED9EBA1 : i < 60 ? 0x8F1BBCDC : 0xCA62C1D6;
        uint32_t t = rol(a, 5) + f + e + k + w[i];
        e = d; d = c; c = rol(b, 30); b = a; a = t;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
}

void sha1_hex(const uint8_t *data, size_t n, char out[41])
{
    uint32_t h[5] = { 0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0 };
    uint8_t last[128] = { 0 };
    size_t i, rest = n % 64, full = n - rest, end = rest < 56 ? 64 : 128;

    for (i = 0; i < full; i += 64)
        sha1_block(h, data + i);
    memcpy(last, data + full, rest);
    last[rest] = 0x80;
    for (i = 0; i < 8; i++)
        last[end - 1 - i] = (uint8_t)((uint64_t)n * 8 >> (8 * i));
    for (i = 0; i < end; i += 64)
        sha1_block(h, last + i);
    for (i = 0; i < 5; i++)
        sprintf(out + i * 8, "%08x", h[i]);
}

static uint32_t le32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint32_t le16(const uint8_t *p) { return p[0] | p[1] << 8; }

uint32_t code_size, stack_top;

/* 0, or what's wrong */
const char *exe_load(const char *path)
{
    static struct { uint32_t vsize, base, page, pages; } object[4];
    FILE *f = fopen(path, "rb");
    uint8_t *d, *le, *fixed;
    char sum[41];
    uint32_t mz = 0, pages, page_size, last_page, count, data, i, k;

    if (!f)
        return "MMXRUN.EXE isn't there";
    d = malloc(EXE_SIZE + 1);
    i = (uint32_t)fread(d, 1, EXE_SIZE + 1, f);
    fclose(f);
    if (i != EXE_SIZE) {
        free(d);
        return "this MMXRUN.EXE isn't the version the port is made for (its size is different)";
    }
    sha1_hex(d, EXE_SIZE, sum);
    if (strcmp(sum, EXE_SHA1)) {
        free(d);
        return "this MMXRUN.EXE isn't the version the port is made for, or it's damaged";
    }
    /* the checksum matched, so what follows needs no checks of its own */
    for (;; mz++)
        if (d[mz] == 'M' && d[mz + 1] == 'Z') {
            i = mz + le32(d + mz + 0x3C);
            if (i < EXE_SIZE - 1 && d[i] == 'L' && d[i + 1] == 'E')
                break;
        }
    le = d + i;
    pages = le32(le + 0x14);
    page_size = le32(le + 0x28);
    last_page = le32(le + 0x2C);
    count = le32(le + 0x44);
    data = mz + le32(le + 0x80);
    for (i = 0; i < count; i++) {
        const uint8_t *o = le + le32(le + 0x40) + i * 24;
        object[i + 1].vsize = le32(o);
        object[i + 1].base = le32(o + 4);
        object[i + 1].page = le32(o + 12);
        object[i + 1].pages = le32(o + 16);
        for (k = 0; k < object[i + 1].pages; k++) {
            uint32_t p = object[i + 1].page + k;
            const uint8_t *e = le + le32(le + 0x48) + (p - 1) * 4;
            memcpy(M + object[i + 1].base + k * page_size,
                   d + data + ((e[0] << 16 | e[1] << 8 | e[2]) - 1) * page_size,
                   p == pages ? last_page : page_size);
        }
    }
    code_size = object[1].vsize;
    stack_top = object[2].base + object[2].vsize - 0x10;
    fixed = calloc(1, code_size);
    for (i = 1; i <= count; i++)
        for (k = 0; k < object[i].pages; k++) {
            const uint8_t *table = le + le32(le + 0x68) + (object[i].page + k - 1) * 4;
            const uint8_t *q = le + le32(le + 0x6C) + le32(table), *end = le + le32(le + 0x6C) + le32(table + 4);
            while (q < end) {
                int kind = q[0], flags = q[1], many = 0, to;
                const uint8_t *from;
                uint32_t off;
                q += 2;
                if (kind & 0x20)
                    many = *q++;
                from = q;
                if (!(kind & 0x20))
                    q += 2;
                to = flags & 0x40 ? (int)le16(q) : q[0];
                q += flags & 0x40 ? 2 : 1;
                off = flags & 0x10 ? le32(q) : le16(q);
                q += flags & 0x10 ? 4 : 2;
                if (kind & 0x20) {
                    from = q;
                    q += many * 2;
                } else
                    many = 1;
                for (; many; many--, from += 2) {
                    uint32_t at = k * page_size + (uint32_t)(int16_t)le16(from);
                    set32(object[i].base + at, object[to].base + off);
                    if (i == 1)
                        fixed[at] = 1;
                }
            }
        }
    /* The game's data covers 0xA0000 here (DOS/4GW puts it above 1 MB), so the VGA window is at
     * VGA, and the game's five constants for it (mov ebx/edi, or mov [x]) are changed to match */
    for (i = 6; i < code_size - 4; i++) {
        uint8_t *c = M + 0x10000 + i;
        uint32_t v = le32(c);
        if (v >= 0xA0000 && v < 0xB0000 && !fixed[i] &&
            (c[-1] == 0xBB || c[-1] == 0xBF || (c[-6] == 0xC7 && c[-5] == 5)))
            set32(0x10000 + i, v - 0xA0000 + VGA);
    }
    free(fixed);
    free(d);
    return 0;
}
