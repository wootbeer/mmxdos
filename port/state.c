/* Save states and rewind. A state is all the variables of the machine in a row. Kept states are
 * packed as what differs from another one (or from nothing, in a file). */
#include "machine.h"
#include "state.h"
#include "wide.h"
#include "extras.h"
#include "waits.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------------------------------------------------------------- the state */

static uint8_t *at_out;
static const uint8_t *at_in;
static size_t counted;

static size_t made_at;
static uint32_t made;               /* which frames routines that wait have on the stack; 0: none */

static void count(void *at, size_t size) { (void)at; counted += size; }
static void out(void *at, size_t size) { memcpy(at_out, at, size); at_out += size; }
static void in(void *at, size_t size) { memcpy(at, at_in, size); at_in += size; }

#define DATA 0x80000u               /* the code before it never changes */

static void all(state_part *part, int loading)
{
    part(M + DATA, VGA - DATA);
    machine_state(part, loading);
    vga_state(part);
    sound_state(part, loading);
    wide_state(part, loading);
    if (part == count)
        made_at = counted;
    part(&made, sizeof made);                   /* what's new goes at the end */
    extras_state(part, loading);
}

size_t state_size(void)
{
    if (!counted)
        all(count, 0);
    return (counted + 7) & ~(size_t)7;
}

void state_take(uint8_t *to)
{
    memset(to + state_size() - 8, 0, 8);
    made = waits_made;
    at_out = to;
    all(out, 0);
}

void state_put(const uint8_t *from)
{
    at_in = from;
    all(in, 1);
}

/* ---------------------------------------------------------------- packing */

/* Two states as the words where they differ: how many are the same, how many differ, those (one
 * xor the other). The same pack turns either one into the other. */
static size_t pack(const uint8_t *a, const uint8_t *b, size_t size, uint8_t *to)
{
    size_t n = size / 8, i = 0, start, same;
    uint8_t *t = to;

    while (i < n) {
        uint32_t head[2];
        uint64_t x, y;
        for (same = i; i + 8 <= n && !memcmp(a + i * 8, b + i * 8, 64); i += 8)
            ;
        for (; i < n && !memcmp(a + i * 8, b + i * 8, 8); i++)
            ;
        head[0] = (uint32_t)(i - same);
        for (start = i; i < n && memcmp(a + i * 8, b + i * 8, 8); i++) {
            memcpy(&x, a + i * 8, 8);
            memcpy(&y, b + i * 8, 8);
            x ^= y;
            memcpy(t + 8 + (i - start) * 8, &x, 8);
        }
        head[1] = (uint32_t)(i - start);
        memcpy(t, head, 8);
        t += 8 + (i - start) * 8;
    }
    return (size_t)(t - to);
}

static size_t pack_room(size_t size) { return size * 2 + 16; }

/* 0: not a pack of that size */
static int unpack(const uint8_t *from, size_t length, uint8_t *to, size_t size)
{
    size_t n = size / 8, i = 0, k;
    const uint8_t *end = from + length;

    while (from < end) {
        uint32_t head[2];
        if (end - from < 8)
            return 0;
        memcpy(head, from, 8);
        from += 8;
        if (head[0] > n - i || head[1] > n - i - head[0] || head[1] > (size_t)(end - from) / 8)
            return 0;
        i += head[0];
        for (k = 0; k < head[1]; k++, i++, from += 8) {
            uint64_t x, y;
            memcpy(&x, from, 8);
            memcpy(&y, to + i * 8, 8);
            x ^= y;
            memcpy(to + i * 8, &x, 8);
        }
    }
    return i == n;
}

/* ---------------------------------------------------------------- files */

#define VERSION 1                   /* another one when the variables change, but for more at the end */

struct head {
    char mark[8];
    uint32_t version, size, packed, zero;
    int64_t when;
    char sum[48];                   /* of the state, unpacked */
    uint32_t shot[SHOT_W * SHOT_H];
};
static const char mark[8] = "MMXDOS\x1A";

static void shoot(uint32_t *shot)
{
    static uint8_t index[320 * 200];
    int x, y, c;

    vga_indexes(index);
    for (y = 0; y < SHOT_H; y++)
        for (x = 0; x < SHOT_W; x++) {
            uint32_t sum[3] = { 0, 0, 0 };
            int k;
            for (k = 0; k < 9; k++)
                for (c = 0; c < 3; c++)
                    sum[c] += vga_dac[index[(y * 3 + k / 3) * 320 + x * 3 + 1 + k % 3] * 3 + c];
            shot[y * SHOT_W + x] = 0xFF000000u | (sum[0] * 255 / 567) << 16 |
                                   (sum[1] * 255 / 567) << 8 | sum[2] * 255 / 567;
        }
}

int state_save(const char *path)
{
    static struct head h;
    size_t size = state_size();
    uint8_t *state = malloc(size), *none = calloc(1, size), *packed = malloc(pack_room(size));
    char part[1300];
    FILE *f;
    int good = 0;

    snprintf(part, sizeof part, "%s.part", path);
    if (state && none && packed) {
        state_take(state);
        memset(&h, 0, sizeof h);
        memcpy(h.mark, mark, 8);
        h.version = VERSION;
        h.size = (uint32_t)size;
        h.packed = (uint32_t)pack(none, state, size, packed);
        h.when = (int64_t)time(0);
        sha1_hex(state, size, h.sum);
        shoot(h.shot);
        if ((f = fopen(part, "wb"))) {
            good = fwrite(&h, sizeof h, 1, f) == 1 && fwrite(packed, 1, h.packed, f) == h.packed;
            good = fclose(f) == 0 && good;
            if (good) {                         /* the old one goes only when the new one is whole */
                remove(path);
                good = rename(part, path) == 0;
            } else
                remove(part);
        }
    }
    free(state);
    free(none);
    free(packed);
    return good;
}

static int head_read(FILE *f, struct head *h)
{
    return fread(h, sizeof *h, 1, f) == 1 && !memcmp(h->mark, mark, 8);
}

const char *state_load(const char *path)
{
    static struct head h;
    size_t size = state_size();
    uint8_t *state = 0, *packed = 0;
    char sum[41];
    const char *wrong = 0;
    FILE *f = fopen(path, "rb");

    if (!f)
        return "Nothing saved there";
    if (!head_read(f, &h))
        wrong = "Not a save state";
    else if (h.version != VERSION || h.size > size || h.size < 3682272)
        wrong = "From another version";
    else if (h.packed > pack_room(size) || !(state = calloc(1, size)) ||
             !(packed = malloc(h.packed + 1)) || fread(packed, 1, h.packed, f) != h.packed ||
             !unpack(packed, h.packed, state, h.size))
        wrong = "It's damaged";
    else {
        sha1_hex(state, h.size, sum);           /* an older one is shorter: the rest is 0 */
        if (memcmp(sum, h.sum, 40))
            wrong = "It's damaged";
        else if (memcpy(&made, state + made_at, sizeof made), made && made != waits_made)
            wrong = "From another version";
        else
            state_put(state);
    }
    fclose(f);
    free(state);
    free(packed);
    return wrong;
}

int state_look(const char *path, int64_t *when, uint32_t shot[SHOT_W * SHOT_H])
{
    static struct head h;
    FILE *f = fopen(path, "rb");
    int good = f && head_read(f, &h);

    if (f)
        fclose(f);
    if (good) {
        *when = h.when;
        memcpy(shot, h.shot, sizeof h.shot);
    }
    return good;
}

/* ---------------------------------------------------------------- going back */

#define STEPS 65536
#define ROOM ((size_t)128 << 20)    /* the oldest are forgotten when there's more */

static struct { uint8_t *pack; size_t size; } step[STEPS];
static uint32_t newest, oldest;     /* the steps kept: oldest to newest - 1 */
static uint8_t *last, *next, *work; /* the latest state kept, whole */
static int have;
static uint64_t when_kept;
size_t rewind_bytes, rewind_steps;

static void forget_oldest(void)
{
    rewind_bytes -= step[oldest % STEPS].size;
    rewind_steps--;
    free(step[oldest++ % STEPS].pack);
}

void rewind_forget(void)
{
    while (oldest != newest)
        forget_oldest();
    free(last);
    free(next);
    free(work);
    last = next = work = 0;
    have = 0;
}

void rewind_keep(void)
{
    size_t size = state_size(), n;
    uint8_t *swap;

    if ((have && now - when_kept < REWIND_STEP) || !state_ready())
        return;
    if (!last) {
        last = malloc(size);
        next = malloc(size);
        work = malloc(pack_room(size));
        if (!last || !next || !work) {
            rewind_forget();
            return;
        }
    }
    when_kept = now;
    if (!have) {
        state_take(last);
        have = 1;
        return;
    }
    state_take(next);
    n = pack(last, next, size, work);
    if (newest - oldest == STEPS)
        forget_oldest();
    if ((step[newest % STEPS].pack = malloc(n))) {
        memcpy(step[newest % STEPS].pack, work, n);
        step[newest++ % STEPS].size = n;
        rewind_bytes += n;
        rewind_steps++;
    } else                                      /* no memory: what's before can't be reached */
        while (oldest != newest)
            forget_oldest();
    swap = last;
    last = next;
    next = swap;
    while (rewind_bytes > ROOM)
        forget_oldest();
}

int rewind_back(void)
{
    int more = oldest != newest;

    if (!have)
        return 0;
    if (more) {
        newest--;
        unpack(step[newest % STEPS].pack, step[newest % STEPS].size, last, state_size());
        rewind_bytes -= step[newest % STEPS].size;
        rewind_steps--;
        free(step[newest % STEPS].pack);
    }
    state_put(last);
    when_kept = now;
    return more;
}
