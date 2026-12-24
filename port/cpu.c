#include "cpu.h"
#include "extras.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* Instructions are counted as the test rig's emulator counts them, a repeated string
 * instruction once per repeat and once to leave, so the two stay in step. */

struct cpu cpu;
uint64_t cpu_ran;
int cpu_stopped, cpu_rest;
uint32_t cpu_past;
char cpu_why[256];

void cpu_stop(const char *why, ...)
{
    va_list v;

    if (cpu_stopped)
        return;
    cpu_stopped = 1;
    va_start(v, why);
    vsnprintf(cpu_why, sizeof cpu_why, why, v);
    va_end(v);
}

#define INLINE static inline __attribute__((always_inline))
#define COLD   __attribute__((noinline, cold))

COLD static uint32_t odd_read(uint32_t a, int size)
{
    cpu_past++;
    if (a - VGA < 0x10000)
        return vga_read(a - VGA, size);
    cpu_stop("read of %#x at %#x", a, cpu.ip);
    return 0;
}
COLD static void odd_write(uint32_t a, uint32_t v, int size)
{
    cpu_past++;
    if (a - VGA < 0x10000)
        vga_write(a - VGA, v, size);
    else
        cpu_stop("write to %#x at %#x", a, cpu.ip);
}

/* the game's memory ends below VGA; what's above goes the slow way, but for our own bits */
#define PLAIN(a) ((a) < VGA)
INLINE uint32_t rd8(uint32_t a)  { return PLAIN(a) ? M[a] : odd_read(a, 1); }
INLINE uint32_t rd16(uint32_t a) { return PLAIN(a) ? *(uint16_t *)(M + a) : odd_read(a, 2); }
INLINE uint32_t rd32(uint32_t a) { return PLAIN(a) ? *(uint32_t *)(M + a) : odd_read(a, 4); }
INLINE void wr8(uint32_t a, uint32_t v)  { if (PLAIN(a)) M[a] = v; else odd_write(a, v, 1); }
INLINE void wr16(uint32_t a, uint32_t v) { if (PLAIN(a)) *(uint16_t *)(M + a) = v; else odd_write(a, v, 2); }
INLINE void wr32(uint32_t a, uint32_t v) { if (PLAIN(a)) *(uint32_t *)(M + a) = v; else odd_write(a, v, 4); }

INLINE uint32_t rd(uint32_t a, int b) { return b == 8 ? rd8(a) : b == 16 ? rd16(a) : rd32(a); }
INLINE void wr(uint32_t a, uint32_t v, int b)
{
    if (b == 8) wr8(a, v); else if (b == 16) wr16(a, v); else wr32(a, v);
}

/* registers: 8-bit ones are al cl dl bl ah ch dh bh (a little-endian host) */
#define R8(i) (*((uint8_t *)&cpu.r[(i) & 3] + ((i) >> 2)))
INLINE uint32_t rget(int i, int b)
{
    return b == 8 ? R8(i) : b == 16 ? (uint16_t)cpu.r[i] : cpu.r[i];
}
INLINE void rset(int i, uint32_t v, int b)
{
    if (b == 8) R8(i) = v;
    else if (b == 16) *(uint16_t *)&cpu.r[i] = v;
    else cpu.r[i] = v;
}

INLINE uint32_t mask(int b) { return b == 32 ? 0xFFFFFFFFu : (1u << b) - 1; }
INLINE uint32_t sx(uint32_t v, int b) { return (uint32_t)((int32_t)(v << (32 - b)) >> (32 - b)); }
INLINE void result(uint32_t v, int b) { cpu.z = cpu.s = cpu.p = sx(v, b); }

enum { ADD, OR, ADC, SBB, AND, SUB, XOR, CMP };
INLINE uint32_t alu(int op, uint32_t a, uint32_t c, int b)
{
    uint32_t r;

    switch (op) {
    case ADD:
        r = (a + c) & mask(b);
        cpu.cf = r < a;
        cpu.of = ((a ^ r) & (c ^ r)) >> (b - 1) & 1;
        break;
    case ADC: {
        uint64_t w = (uint64_t)a + c + cpu.cf;
        r = (uint32_t)w & mask(b);
        cpu.cf = w >> b & 1;
        cpu.of = ((a ^ r) & (c ^ r)) >> (b - 1) & 1;
        break;
    }
    case SBB: {
        uint64_t w = (uint64_t)c + cpu.cf;
        r = (uint32_t)(a - w) & mask(b);
        cpu.cf = a < w;
        cpu.of = ((a ^ c) & (a ^ r)) >> (b - 1) & 1;
        break;
    }
    case SUB: case CMP:
        r = (a - c) & mask(b);
        cpu.cf = a < c;
        cpu.of = ((a ^ c) & (a ^ r)) >> (b - 1) & 1;
        break;
    default:
        r = op == OR ? a | c : op == AND ? a & c : a ^ c;
        cpu.cf = cpu.of = cpu.af = 0;
        result(r, b);
        return r;
    }
    cpu.af = (a ^ c ^ r) >> 4 & 1;
    result(r, b);
    return r;
}

INLINE uint32_t incdec(uint32_t a, int down, int b)
{
    uint8_t cf = cpu.cf;
    uint32_t r = alu(down ? SUB : ADD, a, 1, b);
    cpu.cf = cf;
    return r;
}

static uint32_t shift(int op, uint32_t a, uint32_t n, int b)
{
    uint32_t r = a, m = mask(b);

    n &= 31;
    if (!n)
        return a;
    switch (op) {
    case 0:                                                         /* rol */
        n &= b - 1;
        r = n ? (a << n | a >> (b - n)) & m : a;
        cpu.cf = r & 1;
        cpu.of = (r >> (b - 1) ^ cpu.cf) & 1;
        return r;
    case 1:                                                         /* ror */
        n &= b - 1;
        r = n ? (a >> n | a << (b - n)) & m : a;
        cpu.cf = r >> (b - 1) & 1;
        cpu.of = (r >> (b - 1) ^ r >> (b - 2)) & 1;
        return r;
    case 2:                                                         /* rcl */
        for (n %= b + 1; n; n--) {
            uint32_t out = r >> (b - 1) & 1;
            r = (r << 1 | cpu.cf) & m;
            cpu.cf = out;
        }
        cpu.of = (r >> (b - 1) ^ cpu.cf) & 1;
        return r;
    case 3:                                                         /* rcr */
        for (n %= b + 1; n; n--) {
            uint32_t out = r & 1;
            r = r >> 1 | (uint32_t)cpu.cf << (b - 1);
            cpu.cf = out;
        }
        cpu.of = (r >> (b - 1) ^ r >> (b - 2)) & 1;
        return r;
    case 5:                                                         /* shr */
        cpu.cf = a >> (n - 1) & 1;
        r = a >> n;
        cpu.of = a >> (b - 1) & 1;
        break;
    case 7: {                                                       /* sar */
        int32_t v = (int32_t)sx(a, b);
        cpu.cf = v >> (n - 1) & 1;
        r = (uint32_t)(v >> n) & m;
        cpu.of = 0;
        break;
    }
    default:                                                        /* shl, sal */
        cpu.cf = n <= (uint32_t)b ? a >> (b - n) & 1 : 0;
        r = a << n & m;
        cpu.of = (r >> (b - 1) ^ cpu.cf) & 1;
        break;
    }
    cpu.af = 0;
    result(r, b);
    return r;
}

static uint32_t shift2(int left, uint32_t a, uint32_t c, uint32_t n, int b)     /* shld, shrd */
{
    uint32_t r;

    n &= 31;
    if (!n)
        return a;
    if (b == 16) {
        uint32_t w = left ? a << 16 | c : c << 16 | a;
        r = left ? w << n >> 16 : w >> n & 0xFFFF;
        cpu.cf = left ? w >> (32 - n) & 1 : w >> (n - 1) & 1;
    } else {
        r = left ? a << n | c >> (32 - n) : a >> n | c << (32 - n);
        cpu.cf = left ? a >> (32 - n) & 1 : a >> (n - 1) & 1;
    }
    cpu.of = (r ^ a) >> (b - 1) & 1;
    result(r, b);
    return r;
}

INLINE int parity(uint32_t v) { v ^= v >> 4; return ~(0x6996 >> (v & 15)) & 1; }
#define ZF (cpu.z == 0)
#define SF (cpu.s >> 31)
#define PF parity(cpu.p & 0xFF)

INLINE int cond(int c)
{
    int r;
    switch (c >> 1) {
    case 0: r = cpu.of; break;
    case 1: r = cpu.cf; break;
    case 2: r = ZF; break;
    case 3: r = cpu.cf | ZF; break;
    case 4: r = SF; break;
    case 5: r = PF; break;
    case 6: r = SF != cpu.of; break;
    default: r = ZF | (SF != cpu.of); break;
    }
    return r ^ (c & 1);
}

static uint32_t flags_get(void)
{
    return 2 | cpu.cf | PF << 2 | cpu.af << 4 | ZF << 6 | SF << 7 | cpu.intf << 9 | cpu.df << 10 |
           cpu.of << 11;
}
static void flags_low(uint32_t v)
{
    cpu.cf = v & 1;
    cpu.p = v & 4 ? 0 : 1;
    cpu.af = v >> 4 & 1;
    cpu.z = v & 0x40 ? 0 : 1;
    cpu.s = v & 0x80 ? 0x80000000u : 0;
}
static void flags_set(uint32_t v)
{
    flags_low(v);
    cpu.intf = v >> 9 & 1;
    cpu.df = v >> 10 & 1;
    cpu.of = v >> 11 & 1;
}

INLINE void push(uint32_t v) { cpu.r[ESP] -= 4; wr32(cpu.r[ESP], v); }
INLINE uint32_t pop(void) { uint32_t v = rd32(cpu.r[ESP]); cpu.r[ESP] += 4; return v; }

/* mul, imul, div, idiv of eax by v */
static void muldiv(int op, uint32_t v, int b)
{
    uint32_t m = mask(b);
    uint64_t a = b == 8 ? (uint16_t)cpu.r[EAX]
                 : b == 16 ? (uint32_t)((cpu.r[EDX] & 0xFFFF) << 16 | (cpu.r[EAX] & 0xFFFF))
                           : (uint64_t)cpu.r[EDX] << 32 | cpu.r[EAX];
    uint64_t q, rem;

    if (op == 4 || op == 5) {
        if (op == 4) {
            q = (uint64_t)rget(EAX, b) * v;
            cpu.cf = cpu.of = (q >> b) != 0;
        } else {
            int64_t s = (int64_t)(int32_t)sx(rget(EAX, b), b) * (int32_t)sx(v, b);
            q = (uint64_t)s;
            cpu.cf = cpu.of = s != (int32_t)sx((uint32_t)s & m, b);
        }
        result((uint32_t)q & m, b);
        if (b == 8) rset(EAX, (uint32_t)q, 16);
        else { rset(EAX, (uint32_t)q, b); rset(EDX, (uint32_t)(q >> b), b); }
        return;
    }
    if (!v)
        goto error;
    if (op == 6) {
        q = a / v;
        rem = a % v;
        if (q > m)
            goto error;
    } else {
        int64_t n = b == 8 ? (int16_t)a : b == 16 ? (int32_t)a : (int64_t)a;
        int64_t d = (int32_t)sx(v, b), s;
        if (n == INT64_MIN && d == -1)
            goto error;
        s = n / d;
        if (s != (int32_t)sx((uint32_t)s & m, b))
            goto error;
        q = (uint64_t)s;
        rem = (uint64_t)(n % d);
    }
    if (b == 8) rset(EAX, ((uint32_t)rem & 0xFF) << 8 | ((uint32_t)q & 0xFF), 16);
    else { rset(EAX, (uint32_t)q, b); rset(EDX, (uint32_t)rem, b); }
    return;
error:
    cpu_stop("division error at %#x", cpu.ip);
}

/* A string instruction. Returns how many instructions it counted for; *again when it isn't
 * finished and starts over at the same place. */
static uint32_t string_op(int op, int b, int rep, uint32_t left, int *again)
{
    uint32_t size = b / 8, step = cpu.df ? -size : size, n = 0;

    *again = 0;
    do {
        if (rep) {
            if (!cpu.r[ECX])
                return n + 1;
            cpu.r[ECX]--;
        }
        n++;
        switch (op & 0xFE) {
        case 0xA4: wr(cpu.r[EDI], rd(cpu.r[ESI], b), b); cpu.r[ESI] += step; cpu.r[EDI] += step; break;
        case 0xA6: alu(CMP, rd(cpu.r[ESI], b), rd(cpu.r[EDI], b), b); cpu.r[ESI] += step; cpu.r[EDI] += step; break;
        case 0xAA: wr(cpu.r[EDI], rget(EAX, b), b); cpu.r[EDI] += step; break;
        case 0xAC: rset(EAX, rd(cpu.r[ESI], b), b); cpu.r[ESI] += step; break;
        default:   alu(CMP, rget(EAX, b), rd(cpu.r[EDI], b), b); cpu.r[EDI] += step; break;
        }
        if (!rep || cpu_stopped)
            return n;
        if (((op & 0xFE) == 0xA6 || (op & 0xFE) == 0xAE) && ZF != (rep == 0xF3))
            return n;                                   /* repe, repne: found */
    } while (n < left);
    *again = 1;
    return n;
}

#define F8()  (M[ip++])
#define F16() (ip += 2, *(uint16_t *)(M + ip - 2))
#define F32() (ip += 4, *(uint32_t *)(M + ip - 4))
#define FZ(b) ((b) == 8 ? F8() : (b) == 16 ? F16() : F32())

/* the address of a memory operand; the bytes after modrm are at *pip */
INLINE uint32_t address(uint32_t m, uint32_t *pip)
{
    uint32_t ip = *pip, mod = m >> 6, rm = m & 7, a;

    if (rm == 4) {
        uint32_t sib = F8(), base = sib & 7, index = sib >> 3 & 7;
        a = base == 5 && mod == 0 ? F32() : cpu.r[base];
        if (index != 4)
            a += cpu.r[index] << (sib >> 6);
    } else if (rm == 5 && mod == 0)
        a = F32();
    else
        a = cpu.r[rm];
    if (mod == 1) a += (int8_t)F8();
    else if (mod == 2) a += F32();
    *pip = ip;
    return a;
}

#define MODRM uint32_t m = F8(), g = m >> 3 & 7, reg = m >= 0xC0, a = reg ? m & 7 : address(m, &ip); (void)g; cpu.ip = ip
#define E(b)       (reg ? rget(a, b) : rd(a, b))
#define SETE(v, b) do { uint32_t v_ = (v); if (reg) rset(a, v_, b); else wr(a, v_, b); } while (0)
#define W (op16 ? 16 : 32)
#define WIDE(code) if (op16) { enum { B = 16 }; code } else { enum { B = 32 }; code }

#define ALU_OP(base, op) \
    case base + 0: { MODRM; uint32_t v = alu(op, E(8), rget(g, 8), 8); if (op != CMP) SETE(v, 8); break; } \
    case base + 1: { MODRM; WIDE( uint32_t v = alu(op, E(B), rget(g, B), B); if (op != CMP) SETE(v, B); ) break; } \
    case base + 2: { MODRM; uint32_t v = alu(op, rget(g, 8), E(8), 8); if (op != CMP) rset(g, v, 8); break; } \
    case base + 3: { MODRM; WIDE( uint32_t v = alu(op, rget(g, B), E(B), B); if (op != CMP) rset(g, v, B); ) break; } \
    case base + 4: { uint32_t v = alu(op, rget(EAX, 8), F8(), 8); if (op != CMP) rset(EAX, v, 8); break; } \
    case base + 5: { WIDE( uint32_t v = alu(op, rget(EAX, B), FZ(B), B); if (op != CMP) rset(EAX, v, B); ) break; }

#define EIGHT(x) case x: case x + 1: case x + 2: case x + 3: case x + 4: case x + 5: case x + 6: case x + 7
#define SIXTEEN(x) EIGHT(x): EIGHT(x + 8)

int cpu_run(uint32_t count, uint32_t until)
{
    uint32_t ip = cpu.ip, left = count;

    while (left) {
        uint32_t start = ip;
        int op16 = 0, rep = 0;
        uint32_t op;

        if (ip == until) {
            cpu.ip = ip;
            cpu_ran += count - left;
            return REACHED;
        }
        if (ip >= MEM_SIZE - 16) {
            cpu.ip = ip;
            cpu_stop("ran off to %#x", ip);
            break;
        }
        left--;
prefix:
        op = F8();
decode:
        switch (op) {
        case 0x66: op16 = 1; goto prefix;
        case 0x26: case 0x2E: case 0x36: case 0x3E: case 0x64: case 0x65: goto prefix;
        case 0xF2: case 0xF3: rep = op; goto prefix;
        case 0xF0: goto prefix;

        ALU_OP(0x00, ADD) ALU_OP(0x08, OR)  ALU_OP(0x10, ADC) ALU_OP(0x18, SBB)
        ALU_OP(0x20, AND) ALU_OP(0x28, SUB) ALU_OP(0x30, XOR) ALU_OP(0x38, CMP)

        case 0x06: case 0x0E: case 0x16: case 0x1E: push(0); break;     /* segments: all flat */
        case 0x07: case 0x17: case 0x1F: cpu.r[ESP] += 4; break;

        EIGHT(0x40): WIDE( rset(op & 7, incdec(rget(op & 7, B), 0, B), B); ) break;
        EIGHT(0x48): WIDE( rset(op & 7, incdec(rget(op & 7, B), 1, B), B); ) break;
        EIGHT(0x50):
            if (op16) { uint32_t v = cpu.r[op & 7]; cpu.r[ESP] -= 2; wr16(cpu.r[ESP], v); }
            else push(cpu.r[op & 7]);
            break;
        EIGHT(0x58):
            if (op16) { uint32_t v = rd16(cpu.r[ESP]); cpu.r[ESP] += 2; rset(op & 7, v, 16); }
            else { uint32_t v = pop(); cpu.r[op & 7] = v; }
            break;
        case 0x60: { uint32_t sp = cpu.r[ESP]; for (int i = 0; i < 8; i++) push(i == ESP ? sp : cpu.r[i]); break; }
        case 0x61: for (int i = 7; i >= 0; i--) { uint32_t v = pop(); if (i != ESP) cpu.r[i] = v; } break;
        case 0x68: if (op16) { uint32_t v = F16(); cpu.r[ESP] -= 2; wr16(cpu.r[ESP], v); } else push(F32()); break;
        case 0x6A: { uint32_t v = (uint32_t)(int8_t)F8(); if (op16) { cpu.r[ESP] -= 2; wr16(cpu.r[ESP], v); } else push(v); break; }
        case 0x69: case 0x6B: {
            MODRM;
            WIDE(
                int32_t x = (int32_t)sx(E(B), B);
                int32_t y = op == 0x6B ? (int8_t)F8() : (int32_t)sx(FZ(B), B);
                int64_t v = (int64_t)x * y;
                cpu.cf = cpu.of = v != (int32_t)sx((uint32_t)v & mask(B), B);
                result((uint32_t)v & mask(B), B);
                rset(g, (uint32_t)v, B);
            )
            break;
        }
        SIXTEEN(0x70): { int32_t d = (int8_t)F8(); if (cond(op & 15)) ip += d; break; }
        case 0x80: case 0x82: { MODRM; uint32_t v = alu(g, E(8), F8(), 8); if (g != CMP) SETE(v, 8); break; }
        case 0x81: { MODRM; WIDE( uint32_t v = alu(g, E(B), FZ(B), B); if (g != CMP) SETE(v, B); ) break; }
        case 0x83: { MODRM; uint32_t i = (uint32_t)(int8_t)F8(); WIDE( uint32_t v = alu(g, E(B), i & mask(B), B); if (g != CMP) SETE(v, B); ) break; }
        case 0x84: { MODRM; alu(AND, E(8), rget(g, 8), 8); break; }
        case 0x85: { MODRM; WIDE( alu(AND, E(B), rget(g, B), B); ) break; }
        case 0x86: { MODRM; uint32_t v = E(8); SETE(rget(g, 8), 8); rset(g, v, 8); break; }
        case 0x87: { MODRM; WIDE( uint32_t v = E(B); SETE(rget(g, B), B); rset(g, v, B); ) break; }
        case 0x88: { MODRM; SETE(rget(g, 8), 8); break; }
        case 0x89: { MODRM; if (op16) SETE(rget(g, 16), 16); else SETE(cpu.r[g], 32); break; }
        case 0x8A: { MODRM; rset(g, E(8), 8); break; }
        case 0x8B: { MODRM; if (op16) rset(g, E(16), 16); else cpu.r[g] = E(32); break; }
        case 0x8C: { MODRM; if (reg && !op16) cpu.r[a] = 0; else SETE(0, 16); break; }
        case 0x8D: { MODRM; if (reg) goto bad; rset(g, a, W); break; }
        case 0x8E: { MODRM; (void)a; break; }
        case 0x8F: { uint32_t v = pop(); MODRM; SETE(v, 32); break; }
        case 0x90: break;
        case 0x91: case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: case 0x97:
            WIDE( uint32_t v = rget(EAX, B); rset(EAX, rget(op & 7, B), B); rset(op & 7, v, B); ) break;
        case 0x98: if (op16) rset(EAX, sx(cpu.r[EAX], 8), 16); else cpu.r[EAX] = sx(cpu.r[EAX], 16); break;
        case 0x99: if (op16) rset(EDX, sx(cpu.r[EAX], 16) >> 16, 16); else cpu.r[EDX] = (uint32_t)((int32_t)cpu.r[EAX] >> 31); break;
        case 0x9C: if (op16) { cpu.r[ESP] -= 2; wr16(cpu.r[ESP], flags_get()); } else push(flags_get()); break;
        case 0x9D: if (op16) { flags_set(rd16(cpu.r[ESP])); cpu.r[ESP] += 2; } else flags_set(pop()); break;
        case 0x9E: flags_low(R8(4)); break;
        case 0x9F: R8(4) = flags_get(); break;
        case 0xA0: rset(EAX, rd8(F32()), 8); break;
        case 0xA1: { uint32_t at = F32(); rset(EAX, rd(at, W), W); break; }
        case 0xA2: wr8(F32(), cpu.r[EAX] & 0xFF); break;
        case 0xA3: { uint32_t at = F32(); wr(at, rget(EAX, W), W); break; }
        case 0xA4: case 0xA5: case 0xA6: case 0xA7: case 0xAA: case 0xAB: case 0xAC: case 0xAD:
        case 0xAE: case 0xAF: {
            int again;
            cpu.ip = start;
            left -= string_op(op, op & 1 ? W : 8, rep, left + 1, &again) - 1;
            if (again)
                ip = start;
            break;
        }
        case 0xA8: alu(AND, rget(EAX, 8), F8(), 8); break;
        case 0xA9: WIDE( alu(AND, rget(EAX, B), FZ(B), B); ) break;
        EIGHT(0xB0): R8(op & 7) = F8(); break;
        EIGHT(0xB8): if (op16) rset(op & 7, F16(), 16); else cpu.r[op & 7] = F32(); break;
        case 0xC0: { MODRM; uint32_t n = F8(); SETE(shift(g, E(8), n, 8), 8); break; }
        case 0xC1: { MODRM; uint32_t n = F8(); SETE(shift(g, E(W), n, W), W); break; }
        case 0xD0: { MODRM; SETE(shift(g, E(8), 1, 8), 8); break; }
        case 0xD1: { MODRM; SETE(shift(g, E(W), 1, W), W); break; }
        case 0xD2: { MODRM; SETE(shift(g, E(8), cpu.r[ECX] & 0xFF, 8), 8); break; }
        case 0xD3: { MODRM; SETE(shift(g, E(W), cpu.r[ECX] & 0xFF, W), W); break; }
        case 0xC2: { uint32_t n = F16(); ip = pop(); cpu.r[ESP] += n; break; }
        case 0xC3: ip = pop(); break;
        case 0xC6: { MODRM; uint32_t v = F8(); SETE(v, 8); break; }
        case 0xC7: { MODRM; if (op16) { uint32_t v = F16(); SETE(v, 16); } else { uint32_t v = F32(); SETE(v, 32); } break; }
        case 0xC8: {
            uint32_t n = F16();
            if (F8() & 31) goto bad;
            push(cpu.r[EBP]);
            cpu.r[EBP] = cpu.r[ESP];
            cpu.r[ESP] -= n;
            break;
        }
        case 0xC9: cpu.r[ESP] = cpu.r[EBP]; cpu.r[EBP] = pop(); break;
        case 0xF1:                              /* put over a routine's first byte to see its calls */
            cpu.ip = ip;
            if ((op = (uint32_t)extras_hook(start)) == (uint32_t)LEFT_IT) {
                ip = cpu.ip;
                break;
            }
            if (op == (uint32_t)NOT_MINE && !(op = (uint32_t)wide_hook(start)))
                goto bad;
            goto decode;
        case 0xCD: {
            uint32_t n = F8();
            cpu.ip = ip;
            interrupt_call(n);
            ip = cpu.ip;
            if (cpu_rest) {                     /* nothing more until the next interrupt */
                cpu_rest = 0;
                cpu.ip = ip;
                cpu_ran += count - left;
                return cpu_stopped ? STOPPED : RAN;
            }
            break;
        }
        case 0xD7: rset(EAX, rd8(cpu.r[EBX] + (cpu.r[EAX] & 0xFF)), 8); break;
        case 0xE0: case 0xE1: case 0xE2: {
            int32_t d = (int8_t)F8();
            if (--cpu.r[ECX] && (op == 0xE2 || ZF == (op == 0xE1))) ip += d;
            break;
        }
        case 0xE3: { int32_t d = (int8_t)F8(); if (!cpu.r[ECX]) ip += d; break; }
        case 0xE4: rset(EAX, port_in(F8(), 1), 8); break;
        case 0xE5: rset(EAX, port_in(F8(), W / 8), W); break;
        case 0xE6: port_out(F8(), rget(EAX, 8), 1); break;
        case 0xE7: port_out(F8(), rget(EAX, W), W / 8); break;
        case 0xEC: rset(EAX, port_in(cpu.r[EDX] & 0xFFFF, 1), 8); break;
        case 0xED: rset(EAX, port_in(cpu.r[EDX] & 0xFFFF, W / 8), W); break;
        case 0xEE: port_out(cpu.r[EDX] & 0xFFFF, rget(EAX, 8), 1); break;
        case 0xEF: port_out(cpu.r[EDX] & 0xFFFF, rget(EAX, W), W / 8); break;
        case 0xE8: { uint32_t d = F32(); push(ip); ip += d; break; }
        case 0xE9: { uint32_t d = F32(); ip += d; break; }
        case 0xEB: { int32_t d = (int8_t)F8(); ip += d; break; }
        case 0xF5: cpu.cf ^= 1; break;
        case 0xF8: cpu.cf = 0; break;
        case 0xF9: cpu.cf = 1; break;
        case 0xFA: cpu.intf = 0; break;
        case 0xFB: cpu.intf = 1; break;
        case 0xFC: cpu.df = 0; break;
        case 0xFD: cpu.df = 1; break;
        case 0xF6: {
            MODRM;
            uint32_t v = E(8);
            if (g < 2) alu(AND, v, F8(), 8);
            else if (g == 2) SETE(~v, 8);
            else if (g == 3) SETE(alu(SUB, 0, v, 8), 8);
            else muldiv(g, v, 8);
            break;
        }
        case 0xF7: {
            MODRM;
            WIDE(
                uint32_t v = E(B);
                if (g < 2) alu(AND, v, FZ(B), B);
                else if (g == 2) SETE(~v, B);
                else if (g == 3) SETE(alu(SUB, 0, v, B), B);
                else muldiv(g, v, B);
            )
            break;
        }
        case 0xFE: { MODRM; if (g > 1) goto bad; SETE(incdec(E(8), g, 8), 8); break; }
        case 0xFF: {
            MODRM;
            if (g < 2) { WIDE( SETE(incdec(E(B), g, B), B); ) }
            else if (op16) goto bad;
            else if (g == 2) { uint32_t to = E(32); push(ip); ip = to; }
            else if (g == 4) ip = E(32);
            else if (g == 6) push(E(32));
            else goto bad;
            break;
        }
        case 0x0F:
            op = F8();
            switch (op) {
            SIXTEEN(0x80): { uint32_t d = F32(); if (cond(op & 15)) ip += d; break; }
            SIXTEEN(0x90): { MODRM; SETE(cond(op & 15), 8); break; }
            case 0xA0: case 0xA8: push(0); break;
            case 0xA1: case 0xA9: cpu.r[ESP] += 4; break;
            case 0xA3: case 0xAB: case 0xB3: case 0xBB: case 0xBA: {
                MODRM;
                uint32_t n = op == 0xBA ? F8() : cpu.r[g];
                uint32_t how = op == 0xBA ? g & 3 : op >> 3 & 3;
                uint32_t v, bit;
                if (!reg && op != 0xBA) a += (int32_t)sx(n, W) >> (op16 ? 4 : 5) << (op16 ? 1 : 2);
                v = E(W);
                bit = 1u << (n & (W - 1));
                cpu.cf = (v & bit) != 0;
                if (how == 1) SETE(v | bit, W);
                else if (how == 2) SETE(v & ~bit, W);
                else if (how == 3) SETE(v ^ bit, W);
                break;
            }
            case 0xA4: { MODRM; uint32_t n = F8(); SETE(shift2(1, E(W), rget(g, W), n, W), W); break; }
            case 0xA5: { MODRM; SETE(shift2(1, E(W), rget(g, W), cpu.r[ECX] & 0xFF, W), W); break; }
            case 0xAC: { MODRM; uint32_t n = F8(); SETE(shift2(0, E(W), rget(g, W), n, W), W); break; }
            case 0xAD: { MODRM; SETE(shift2(0, E(W), rget(g, W), cpu.r[ECX] & 0xFF, W), W); break; }
            case 0xAF: {
                MODRM;
                WIDE(
                    int64_t v = (int64_t)(int32_t)sx(rget(g, B), B) * (int32_t)sx(E(B), B);
                    cpu.cf = cpu.of = v != (int32_t)sx((uint32_t)v & mask(B), B);
                    result((uint32_t)v & mask(B), B);
                    rset(g, (uint32_t)v, B);
                )
                break;
            }
            case 0xB6: { MODRM; rset(g, E(8), W); break; }
            case 0xB7: { MODRM; cpu.r[g] = E(16); break; }
            case 0xBE: { MODRM; rset(g, sx(E(8), 8), W); break; }
            case 0xBF: { MODRM; cpu.r[g] = sx(E(16), 16); break; }
            case 0xBC: { MODRM; uint32_t v = E(W); cpu.z = v; if (v) rset(g, __builtin_ctz(v), W); break; }
            case 0xBD: { MODRM; uint32_t v = E(W); cpu.z = v; if (v) rset(g, 31 - __builtin_clz(v), W); break; }
            default: goto bad;
            }
            break;
        default:
        bad:
            cpu.ip = start;
            cpu_stop("no such instruction %02X %02X %02X at %#x", M[start], M[start + 1],
                     M[start + 2], start);
        }
        if (__builtin_expect(cpu_stopped, 0)) {
            cpu.ip = ip;
            cpu_ran += count - left;
            return STOPPED;
        }
    }
    cpu.ip = ip;
    cpu_ran += count - left;
    return cpu_stopped ? STOPPED : ip == until ? REACHED : RAN;
}
