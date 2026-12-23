/* Widescreen. A stage's picture is made anew every frame, by a few calls: the background, the
 * sprite lists, the stage and what's before it, then the finished picture goes to the VGA. The
 * port notes the calls as the game makes them, and draws the same things wider. The game runs
 * just the same: a noted call takes no time of its clock, and nothing of it is changed. */
#include "machine.h"
#include "wide.h"
#include <string.h>

#define SPRITE_SETUP   0x034C48u    /* (camera x, y, object, frame, entry) an entry of a list, or 0 */
#define SPRITE_DRAW    0x034D1Au    /* (camera x, entry) */
#define BACK_DRAW      0x0340C8u    /* (x, y, layer) */
#define LAYER_DRAW     0x0343D2u    /* (x, y, layer, ?) */
#define SCREEN_PRESENT 0x03377Bu
#define GAME_LOOP     0x0104BDu        /* the stages' loop, and what's after it */
#define GAME_LOOP_END 0x011B65u
#define HOOK 0xF1

#define PICTURE     0x123B81u       /* the game's: four planes, 80 bytes a row */
#define PICTURE_PLANE 0x5000u
#define FINE_Y      0x1376E6u       /* the rows of it above the screen */
#define LAYER_TABLE 0x1376AFu
#define ANIM_STEP   0x13851Au       /* by a block's attribute: which count, and the counts' blocks */
#define ANIM_ADD    0x13852Au
#define CAMERA_X    0x29F214u

static const struct { uint32_t address; uint8_t first; } hooks[] = {
    { SPRITE_SETUP, 0x55 }, { SPRITE_DRAW, 0x55 }, { BACK_DRAW, 0x55 }, { LAYER_DRAW, 0x55 },
    { SCREEN_PRESENT, 0x60 },
};
#define HOOKS ((int)(sizeof hooks / sizeof *hooks))

static int is_on;

/* What's drawn in a frame, in the order of the calls */
enum { BACK, LAYER, SPRITE };
static struct call { int what, x, y, n; uint32_t entry; } calls[512];
static int count;

/* The sprites the game leaves out because they are past the sides: where they'd have been */
static struct out { uint32_t entry, data; int x, row, height, width, turned, rank, done; } outs[512];
static int out_count;

/* the lists, and when each is drawn among the layers */
static const struct { uint32_t from, to; int rank; } lists[] = {
    { 0x247390, 0x2475B0, 1 }, { 0x2475B0, 0x247D20, 4 }, { 0x248490, 0x2486B0, 5 },
    { 0x247D20, 0x248490, 6 }, { 0x1D83E8, 0x1D90A8, 8 }, { 0x2466D0, 0x247390, 9 },
};
enum { RANK_BACK = 0, RANK_LAYER1 = 3, RANK_LAYER2 = 7, RANK_END = 100 };

static uint8_t picture[200][WIDE_W];
static uint8_t made[200][2 * WIDE_SIDE];    /* the last finished one's sides */
static int32_t made_shown, made_left, made_right;   /* how many of them are past the stage's ends */

uint32_t wide_frames, wide_wrong;
uint8_t wide_wrong_at[320 * 200];

static int in_game(uint32_t a, uint32_t n) { return a < VGA && n <= VGA - a; }
static int word(uint32_t a) { return M[a] | M[a + 1] << 8; }

void wide_on(int on)
{
    int i;

    is_on = on;
    count = out_count = made_shown = 0;
    for (i = 0; i < HOOKS; i++)                 /* only over what is expected there */
        if (M[hooks[i].address] == (on ? hooks[i].first : HOOK))
            M[hooks[i].address] = on ? HOOK : hooks[i].first;
}

/* ---------------------------------------------------------------- drawing */

struct layer {
    uint32_t blocks, map, rows, attributes;
    int width;                                  /* in pixels */
};

static int layer_get(int n, struct layer *l)
{
    uint32_t at = mem32(LAYER_TABLE + 4 * (n & 3)), size;

    if (!in_game(at, 0x28))
        return 0;
    l->blocks = mem32(at);
    l->map = mem32(at + 8);
    size = mem32(at + 0xC);
    l->rows = mem32(at + 0x10);
    l->attributes = mem32(at + 0x14);
    if (!in_game(size, 12))
        return 0;
    l->width = (int)mem32(size) * 16;
    return l->width > 0;
}

static int block_at(const struct layer *l, int x, int y)
{
    uint32_t row = l->rows + (uint32_t)(y >> 4) * 4, at;

    if (!in_game(row, 4))
        return -1;
    at = l->map + (mem32(row) + (uint32_t)(x >> 4)) * 2;
    return in_game(at, 2) ? word(at) : -1;
}

/* an animated block's picture now, and its attribute */
static uint32_t block_now(const struct layer *l, int block, int *attribute)
{
    uint32_t at = l->attributes + (uint32_t)block;

    *attribute = in_game(at, 1) ? M[at] : 0;
    return (uint32_t)block + mem32(ANIM_ADD + 4 * M[ANIM_STEP + (*attribute & 0x7F)]);
}

/* Both kinds of layers in columns of the picture. The background covers all; past its map's ends
 * its last blocks go on. The others are see-through, and end with their map. */
static void draw_layer(const struct call *c, int back)
{
    struct layer l;
    int sx, y, attribute;

    if (!layer_get(c->n, &l))
        return;
    for (sx = -WIDE_SIDE; sx < 320 + WIDE_SIDE; sx++) {
        int x = c->x + sx, outside = sx < 0 || sx >= 320, last = -1, block = 0;
        uint32_t from = 0;
        if (outside && (x < 0 || x >= l.width)) {
            if (back)
                x = x < 0 ? x & 15 : l.width - 16 + (x & 15);
            else if (c->n == 2 && x >= 640 && x - 640 < l.width)
                x -= 640;                       /* clouds, that go round */
            else if (c->n == 2 && x < 0 && x + 640 < l.width)
                x += 640;
            else
                continue;
        }
        for (y = 0; y < 200; y++) {
            int wy = c->y + y, px = x & 15, py = wy & 15;
            uint8_t *to = &picture[y][sx + WIDE_SIDE];
            uint32_t at;
            if (wy >> 4 != last) {
                last = wy >> 4;
                block = block_at(&l, x, wy);
                if (block > 0 || (back && !block))
                    from = l.blocks + block_now(&l, block, &attribute) * (back ? 256 : 512);
            }
            if (block < 0 || (!back && !block))
                continue;
            if (back) {
                at = from + (px & 3) * 64 + py * 4 + (px >> 2);
                if (in_game(at, 1))
                    *to = M[at];
            } else {
                at = from + (px & 3) * 128 + py * 8 + (px >> 2);
                if (in_game(at, 5))
                    *to = attribute & 0x80 ? M[at + 4] : (*to & M[at]) | M[at + 4];
            }
        }
    }
}

/* A frame's rows are groups of four pixels: a byte of who is there, then their colours. The game
 * mirrors a frame's pixels in place, and notes that in the byte before them. */
static void draw_sprite(uint32_t data, int x, int row, int skip, int height, int width8, int turned)
{
    int line = width8 * 10, y, i;

    if (!in_game(data - 1, 1) || width8 <= 0 || width8 > 64 || height <= 0 || height > 256 ||
        !in_game(data, (uint32_t)(skip + height) * line))
        return;
    turned = (turned ^ M[data - 1]) & 0x80;
    row -= (int)mem32(FINE_Y);
    for (y = 0; y < height; y++, row++) {
        const uint8_t *from = M + data + (skip + y) * line;
        if (row < 0 || row >= 200)
            continue;
        for (i = 0; i < width8 * 8; i++) {
            int k = turned ? width8 * 8 - 1 - i : i, sx = x + i + WIDE_SIDE;
            if (sx >= 0 && sx < WIDE_W && from[k / 4 * 5] >> (6 - k % 4 * 2) & 1)
                picture[row][sx] = from[k / 4 * 5 + 1 + k % 4];
        }
    }
}

/* the left-out sprites that come before something of this rank, or before this entry in its list */
static void draw_outs(int rank, uint32_t entry, int camera)
{
    int i;

    for (i = 0; i < out_count; i++) {
        struct out *o = &outs[i];
        if (o->done || !(o->rank < rank || (o->rank == rank && entry && o->entry <= entry)))
            continue;
        o->done = 1;
        draw_sprite(o->data, o->x - camera, o->row, 0, o->height, o->width, o->turned);
    }
}

static int rank_of(uint32_t entry)
{
    int i;

    for (i = 0; i < (int)(sizeof lists / sizeof *lists); i++)
        if (entry >= lists[i].from && entry < lists[i].to)
            return lists[i].rank;
    return RANK_END;
}

static void finish(void)
{
    uint32_t from = mem32(cpu.r[ESP]);
    int i, x, y, stage = -1, camera = (int)mem32(CAMERA_X), fine = (int)mem32(FINE_Y);
    struct layer l;

    memset(picture, 0, sizeof picture);
    for (i = 0; i < count; i++) {
        const struct call *c = &calls[i];
        if (c->what == SPRITE) {
            uint32_t e = c->entry;
            draw_outs(rank_of(e), e, c->x);
            draw_sprite(mem32(e + 0x1E), (int)mem32(e + 0x12) - c->x, (int)mem32(e + 0x16),
                        (int)mem32(e + 0x1A), (int)mem32(e + 6), (int)mem32(e + 2), M[e + 1]);
        } else {
            draw_outs(c->what == BACK ? RANK_BACK : c->n == 2 ? RANK_LAYER2 : RANK_LAYER1, 0, camera);
            draw_layer(c, c->what == BACK);
            if (c->what == LAYER && c->n == 1)
                stage = i;
        }
    }
    draw_outs(RANK_END, 0, camera);
    /* other screens use the same calls */
    made_shown = stage >= 0 && from >= GAME_LOOP && from < GAME_LOOP_END;
    if (!made_shown)
        return;
    wide_frames++;
    made_left = made_right = 0;
    if (layer_get(1, &l)) {
        int left = WIDE_SIDE - calls[stage].x, right = calls[stage].x + 320 + WIDE_SIDE - l.width;
        made_left = left < 0 ? 0 : left > WIDE_SIDE ? WIDE_SIDE : left;
        made_right = right < 0 ? 0 : right > WIDE_SIDE ? WIDE_SIDE : right;
    }
    for (y = 0; y < 200; y++) {
        memcpy(made[y], picture[y], WIDE_SIDE);
        memcpy(made[y] + WIDE_SIDE, picture[y] + WIDE_SIDE + 320, WIDE_SIDE);
        for (x = 0; x < 320; x++)
            if (picture[y][WIDE_SIDE + x] !=
                M[PICTURE + (x & 3) * PICTURE_PLANE + (y + fine) * 80 + (x >> 2)]) {
                wide_wrong++;
                wide_wrong_at[y * 320 + x] = 1;
            }
    }
}

/* ---------------------------------------------------------------- the calls */

/* What sprite_setup does, to find those that only fail because of the sides */
static void setup(void)
{
    int camera = (int)arg(0), y0 = (int)(arg(1) & ~15u), x, y;
    uint32_t obj = arg(2), frame = arg(3);
    struct out *o = &outs[out_count];
    int width, height;

    if (out_count == 512 || !in_game(obj, 0x80) || !in_game(frame, 0x58))
        return;
    width = (int)mem32(frame + 0x4C);
    height = (int)mem32(frame + 0x50);
    x = (int)mem32(frame + 0x40);
    if (M[obj + 0x7F] & 0x80)
        x = -(x + width);
    x += (int)mem32(obj + 0x25);
    y = (int)(mem32(frame + 0x44) + mem32(obj + 0x31));
    if (x <= camera + 319 && x + width > camera)
        return;                                 /* the game draws it */
    if (y > y0 + 223 || y + height <= y0 || x >= camera + 320 + WIDE_SIDE ||
        x + width <= camera - WIDE_SIDE)
        return;
    o->entry = arg(4);
    o->data = mem32(frame + 0x54);
    o->x = x;
    o->row = y - y0;
    o->width = (int)mem32(frame + 0x48);
    o->height = height;
    o->turned = M[obj + 0x7F];
    o->rank = rank_of(o->entry);
    o->done = 0;
    out_count++;
}

static void note_call(uint32_t address)
{
    struct call *c = &calls[count];

    if (address == SCREEN_PRESENT) {
        finish();
        count = out_count = 0;
        return;
    }
    if (address == SPRITE_SETUP) {
        setup();
        return;
    }
    if (count == 512)
        return;
    c->what = address == BACK_DRAW ? BACK : address == LAYER_DRAW ? LAYER : SPRITE;
    c->x = (int)arg(0);
    c->y = (int)arg(1);
    c->n = c->what == SPRITE ? 0 : (int)arg(2);
    c->entry = arg(1);
    if (c->what != SPRITE || in_game(c->entry, 0x22))
        count++;
}

int wide_hook(uint32_t address)
{
    int i;

    for (i = 0; i < HOOKS; i++)
        if (hooks[i].address == address) {
            note_call(address);
            return hooks[i].first;
        }
    return 0;
}

int wide_indexes(uint8_t *out, int side, int *left, int *right)
{
    static uint8_t index[320 * 200];
    int y, shown = is_on && made_shown && !machine_in_menu(), past = WIDE_SIDE - side;

    vga_indexes(index);
    for (y = 0; y < 200; y++) {
        uint8_t *row = out + y * (320 + 2 * side);
        memcpy(row, made[y] + past, (size_t)side);
        memcpy(row + side, index + y * 320, 320);
        memcpy(row + side + 320, made[y] + WIDE_SIDE, (size_t)side);
    }
    *left = !shown ? side : made_left > past ? made_left - past : 0;
    *right = !shown ? side : made_right > past ? made_right - past : 0;
    return shown;
}

void wide_state(state_part *part)
{
    part(&made_shown, sizeof made_shown);
    part(&made_left, sizeof made_left);
    part(&made_right, sizeof made_right);
    part(made, sizeof made);
}
