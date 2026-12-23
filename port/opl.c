/* A Yamaha YMF262 (OPL3), the sound chip of a Sound Blaster Pro 2 or 16. All of it but the drum
 * mode, the timers and the test bits, which the game doesn't use. It works as the chip does, in
 * its own numbers: sines and levels are logarithms from two small tables, an envelope is an
 * attenuation of 0 (loud) to 511 (off). */
#include "music.h"
#include "state.h"
#include <math.h>
#include <string.h>

#define SLOTS 36
#define VOICES 18
enum { ATTACK, DECAY, SUSTAIN, RELEASE };

static struct slot {
    int tremolo, vibrato, hold, scale, multiple;            /* register 20 */
    int key_level, level;                                   /* 40 */
    int rate[4], sustain;                                   /* 60, 80: the rates by the state */
    int wave;                                               /* E0 */
    int state, envelope, on;
    int fall;                                               /* the key scale level, worked out */
    uint32_t phase;
    int out, before;                                        /* the last two samples */
} slots[SLOTS];

static struct voice {
    int number, block, key, feedback, link, left, right;
} voices[VOICES];

static int four;                    /* the pairs of voices that are one of four operators */
static int opl3, note_select, deep_tremolo, deep_vibrato;
static uint32_t samples;
static uint64_t clock_2;            /* the envelopes' clock: every other sample */
static int tremolo;
static uint16_t log_sine[256], power[256];

/* Writes are done one a sample, about as fast as a PC of the time made them. All at once, the chip
 * wouldn't see a key let go and pressed again. */
static struct { uint16_t reg; uint8_t value; } queue[1024];
static unsigned queue_in, queue_out;

static int slot_of(int voice, int second)
{
    return voice / 3 * 6 + voice % 3 + second * 3;          /* 0 1 2 and 3 4 5, then 6 7 8... */
}

void opl_reset(void)
{
    int i;

    memset(slots, 0, sizeof slots);
    memset(voices, 0, sizeof voices);
    for (i = 0; i < SLOTS; i++) {
        slots[i].state = RELEASE;
        slots[i].envelope = 511;
    }
    queue_in = queue_out = 0;
    four = opl3 = note_select = deep_tremolo = deep_vibrato = 0;
    samples = 0;
    clock_2 = 0;
    tremolo = 0;
    for (i = 0; i < 256; i++) {
        log_sine[i] = (uint16_t)floor(-log2(sin((i + 0.5) * 3.14159265358979323846 / 512)) * 256 + 0.5);
        power[i] = (uint16_t)floor(pow(2, (255 - i) / 256.0) * 1024 + 0.5);
    }
}

/* voices 0, 1, 2 and 9, 10, 11 can take the one 3 above them */
static int pair_of(int v)
{
    int in = v % 9;

    if (!opl3 || in > 5)
        return -1;
    in = in % 3 + v / 9 * 3;
    return four >> in & 1 ? in : -1;
}

static void key_scale(int v)
{
    static const uint8_t fall[16] = { 0, 32, 40, 45, 48, 51, 53, 55, 56, 58, 59, 60, 61, 62, 63, 64 };
    int f = fall[voices[v].number >> 6] * 4 - (8 - voices[v].block) * 32;

    slots[slot_of(v, 0)].fall = slots[slot_of(v, 1)].fall = f < 0 ? 0 : f;
}

static void key(int v, int on)
{
    int i;

    for (i = 0; i < 2; i++)
        slots[slot_of(v, i)].on = on;
}

static void write_now(int reg, int value)
{
    static const int8_t slot_at[32] = { 0, 1, 2, 3, 4, 5, -1, -1, 6, 7, 8, 9, 10, 11, -1, -1, 12,
                                        13, 14, 15, 16, 17, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
    int upper = reg >> 8 & 1, low = reg & 0xFF, v = (low & 15) + upper * 9;
    struct slot *s = slot_at[low & 31] >= 0 ? &slots[slot_at[low & 31] + upper * 18] : 0;

    switch (low >> 4) {
    case 0:
        if (reg == 0x104) four = value & 0x3F;
        else if (reg == 0x105) opl3 = value & 1;
        else if (reg == 0x08) note_select = value >> 6 & 1;
        break;
    case 2: case 3:
        if (!s) break;
        s->tremolo = value >> 7;
        s->vibrato = value >> 6 & 1;
        s->hold = value >> 5 & 1;
        s->scale = value >> 4 & 1;
        s->multiple = value & 15;
        break;
    case 4: case 5:
        if (!s) break;
        s->key_level = value >> 6;
        s->level = value & 63;
        break;
    case 6: case 7:
        if (!s) break;
        s->rate[ATTACK] = value >> 4;
        s->rate[DECAY] = value & 15;
        break;
    case 8: case 9:
        if (!s) break;
        s->sustain = value >> 4 == 15 ? 31 : value >> 4;
        s->rate[RELEASE] = value & 15;
        break;
    case 0xE: case 0xF:
        if (s) s->wave = opl3 ? value & 7 : value & 3;
        break;
    case 0xA: case 0xB:
        if (reg == 0xBD) {
            deep_tremolo = value >> 7;
            deep_vibrato = value >> 6 & 1;
            break;
        }
        if ((low & 15) > 8 || (pair_of(v) >= 0 && v % 9 >= 3))
            break;                              /* the second of a pair has no pitch of its own */
        if (low < 0xB0)
            voices[v].number = (voices[v].number & 0x300) | value;
        else {
            voices[v].number = (voices[v].number & 0xFF) | (value & 3) << 8;
            voices[v].block = value >> 2 & 7;
            key(v, value >> 5 & 1);
        }
        key_scale(v);
        if (pair_of(v) >= 0) {
            voices[v + 3].number = voices[v].number;
            voices[v + 3].block = voices[v].block;
            key_scale(v + 3);
            key(v + 3, slots[slot_of(v, 0)].on);
        }
        break;
    case 0xC:
        if ((low & 15) > 8) break;
        voices[v].link = value & 1;
        voices[v].feedback = value >> 1 & 7;
        voices[v].left = !opl3 || (value & 0x10);
        voices[v].right = !opl3 || (value & 0x20);
        break;
    }
}

static void write_next(void)
{
    if (queue_out != queue_in) {
        write_now(queue[queue_out % 1024].reg, queue[queue_out % 1024].value);
        queue_out++;
    }
}

void opl_write(int reg, int value)
{
    if (queue_in - queue_out == 1024)
        write_next();
    queue[queue_in % 1024].reg = (uint16_t)reg;
    queue[queue_in++ % 1024].value = (uint8_t)value;
}

/* ---------------------------------------------------------------- a slot */

static void envelope(struct slot *s, const struct voice *v)
{
    static const uint8_t more[4][4] = { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 1, 0 }, { 1, 1, 1, 0 } };
    int start = s->on && s->state == RELEASE, off = s->envelope >= 0x1F8;
    int which = start ? ATTACK : s->state, rate, high, low, shift = 0, add = 0, by;

    rate = which == SUSTAIN ? (s->hold ? 0 : s->rate[RELEASE]) : s->rate[which];
    if (rate) {
        by = v->block << 1 | (v->number >> (9 - note_select) & 1);
        rate = rate * 4 + (s->scale ? by : by >> 2);
        high = rate >> 2;
        low = rate & 3;
        if (high > 15)
            high = 15;
        if (high < 12) {
            if (samples & 1) {                  /* the lowest bit set of the clock says who moves */
                int bit = 0;
                while (bit < 13 && !(clock_2 >> bit & 1))
                    bit++;
                bit = bit < 13 ? bit + 1 : 0;
                switch (high + bit) {
                case 12: shift = 1; break;
                case 13: shift = low >> 1; break;
                case 14: shift = low & 1; break;
                }
            }
        } else {
            shift = (high & 3) + more[low][samples & 3];
            if (shift > 3)
                shift = 3;
            if (!shift)
                shift = samples & 1;
        }
    } else
        high = 0;
    if (start) {
        s->phase = 0;
        if (high == 15)
            s->envelope = 0;
        s->state = ATTACK;
        return;
    }
    if (s->state != ATTACK && off)
        s->envelope = 511;
    switch (s->state) {
    case ATTACK:
        if (!s->envelope)
            s->state = DECAY;
        else if (s->on && shift && high != 15)
            add = ~s->envelope >> (4 - shift);
        break;
    case DECAY:
        if (s->envelope >> 4 == s->sustain) {
            s->state = SUSTAIN;
            break;
        }
        /* fall through */
    default:
        if (!off && shift)
            add = 1 << (shift - 1);
    }
    s->envelope = (s->envelope + add) & 511;
    if (!s->on)
        s->state = RELEASE;
}

static int wave(int shape, int phase, int quiet)
{
    int negative = 0, level, i = phase & 0xFF;

    phase &= 0x3FF;
    switch (shape) {
    case 0: case 1: case 2:
        if (phase & 0x200) {
            if (shape == 1)
                return 0;
            negative = shape == 0;
        }
        level = log_sine[phase & 0x100 ? i ^ 0xFF : i];
        break;
    case 3:
        if (phase & 0x100)
            return 0;
        level = log_sine[i];
        break;
    case 4: case 5:
        if (phase & 0x200)
            return 0;
        negative = shape == 4 && (phase & 0x100);
        i = i << 1 & 0xFF;
        level = log_sine[phase & 0x80 ? i ^ 0xFF : i];
        break;
    case 6:
        negative = phase >> 9;
        level = 0;
        break;
    default:
        negative = phase >> 9;
        level = (negative ? (phase & 0x1FF) ^ 0x1FF : phase) << 3;
    }
    level += quiet << 3;
    if (level > 0x1FFF)
        level = 0x1FFF;
    level = power[level & 0xFF] << 1 >> (level >> 8);
    return negative ? ~level : level;
}

static int run(struct slot *s, const struct voice *v, int modulation)
{
    static const uint8_t times[16] = { 1, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 20, 24, 24, 30, 30 };
    static const uint8_t fall[4] = { 8, 1, 2, 0 };
    int number = v->number, quiet;
    uint32_t phase = s->phase >> 9;

    quiet = s->envelope + s->level * 4 + (s->fall >> fall[s->key_level]) + (s->tremolo ? tremolo : 0);
    s->before = s->out;
    s->out = wave(s->wave, (int)phase + modulation, quiet > 511 ? 511 : quiet);
    if (s->vibrato) {
        int at = samples >> 10 & 7, by = number >> 7 & 7;
        if (!(at & 3))
            by = 0;
        else if (at & 1)
            by >>= 1;
        by >>= !deep_vibrato;
        number += at & 4 ? -by : by;
    }
    s->phase = (s->phase + ((((uint32_t)number << v->block) >> 1) * times[s->multiple] >> 1)) & 0x7FFFF;
    envelope(s, v);
    return s->out;
}

void opl_sample(int32_t out[2])
{
    int v, pos = (int)(samples / 64 % 210);

    write_next();
    out[0] = out[1] = 0;
    tremolo = (pos < 105 ? pos : 210 - pos) >> (deep_tremolo ? 2 : 4);
    for (v = 0; v < VOICES; v++) {
        struct voice *a = &voices[v], *b = a + 3;
        struct slot *s1 = &slots[slot_of(v, 0)], *s2 = &slots[slot_of(v, 1)], *s3, *s4;
        int pair = pair_of(v), o1, o2, o3, o4, sum;

        if (pair >= 0 && v % 9 >= 3)
            continue;
        s3 = pair >= 0 ? &slots[slot_of(v + 3, 0)] : s1;
        s4 = pair >= 0 ? &slots[slot_of(v + 3, 1)] : s2;
        if (!s1->on && s1->envelope == 511 && s2->envelope == 511 && s3->envelope == 511 &&
            s4->envelope == 511)
            continue;
        o1 = run(s1, a, a->feedback ? (s1->out + s1->before) >> (9 - a->feedback) : 0);
        o2 = run(s2, a, a->link ? 0 : o1);
        if (pair < 0)
            sum = a->link ? o1 + o2 : o2;
        else {
            o3 = run(s3, b, a->link || !b->link ? o2 : 0);
            o4 = run(s4, b, a->link && b->link ? 0 : o3);
            sum = a->link ? b->link ? o1 + o3 + o4 : o1 + o4 : b->link ? o2 + o4 : o4;
        }
        if (a->left)
            out[0] += sum;
        if (a->right)
            out[1] += sum;
    }
    if (samples & 1)
        clock_2++;
    samples++;
}

void opl_state(state_part *part)
{
#define PART(x) part(&x, sizeof x)
    PART(slots);
    PART(voices);
    PART(four);
    PART(opl3);
    PART(note_select);
    PART(deep_tremolo);
    PART(deep_vibrato);
    PART(samples);
    PART(clock_2);
    PART(tremolo);
    PART(queue);
    PART(queue_in);
    PART(queue_out);
}
