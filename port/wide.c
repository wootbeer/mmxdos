/* Widescreen. A stage's picture is made anew every frame, by a few calls: the background, the
 * sprite lists, the stage and what's before it, then the finished picture goes to the VGA. The
 * port notes the calls as the game makes them, and draws the same things wider. The game runs
 * just the same: a noted call takes no time of its clock, and nothing of it is changed, but in
 * the Wide mode (WIDE_PLAY). */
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
#define ENEMIES_UPDATE 0x02154Fu
#define SHOTS_UPDATE   0x01D5EFu
#define ENEMIES_DRAW   0x0216B3u
#define HOOK 0xF1

#define PICTURE     0x123B81u       /* the game's: four planes, 80 bytes a row */
#define PICTURE_PLANE 0x5000u
#define FINE_Y      0x1376E6u       /* the rows of it above the screen */
#define LAYER_TABLE 0x1376AFu
#define ANIM_STEP   0x13851Au       /* by a block's attribute: which count, and the counts' blocks */
#define ANIM_ADD    0x13852Au
#define CAMERA_X    0x29F214u
#define CAMERA_LAST_X 0x29F20Cu
#define STAGE_SCROLL  0x1D98D4u     /* -> how far the camera goes: +0x18 left, +0x1C right */
#define PLAYER      0x2AFE67u       /* his type first: 0 to 2 as he arrives */
#define FRAMES_RUN  0x29EF8Cu       /* since the stage's start */

static const struct { uint32_t address; uint8_t first; } hooks[] = {
    { SPRITE_SETUP, 0x55 }, { SPRITE_DRAW, 0x55 }, { BACK_DRAW, 0x55 }, { LAYER_DRAW, 0x55 },
    { SCREEN_PRESENT, 0x60 }, { ENEMIES_UPDATE, 0 }, { SHOTS_UPDATE, 0 }, { ENEMIES_DRAW, 0 },
};
#define HOOKS ((int)(sizeof hooks / sizeof *hooks))

static int is_on;

/* Wide's play. The game measures what's in view from the camera: what appears, what's gone, what's
 * hit, which sprites are on the screen. The C has view_left and view_right for it; the routines still
 * the original's read the camera at these places, and are given another number there: the camera's
 * place less or more those. */
extern int32_t view_left, view_right, view_was_left, view_was_right;   /* game/view.c */
extern uint8_t view_waiting[512];
enum { NOW_LEFT, NOW_RIGHT, WAS_LEFT, WAS_RIGHT };
#define CELLS 0x00FF00u             /* below the program, where it has nothing */
static const struct { uint32_t at; int cell; } reads[] = {
    { 0x022816, WAS_LEFT }, { 0x022824, WAS_RIGHT }, { 0x022854, NOW_LEFT }, { 0x022862, NOW_RIGHT },
    { 0x0228AC, WAS_LEFT }, { 0x0228BA, WAS_RIGHT }, { 0x0228D2, NOW_LEFT }, { 0x0228E0, NOW_RIGHT },
    { 0x022919, NOW_LEFT }, { 0x022927, NOW_RIGHT }, { 0x0229A4, NOW_LEFT }, { 0x0229B2, NOW_RIGHT },
    { 0x022A06, NOW_LEFT }, { 0x022A14, NOW_RIGHT },    /* spawn_in_view to object_near_view */
    { 0x01FF30, NOW_LEFT }, { 0x01FF3B, NOW_RIGHT },    /* Storm Tornado */
    { 0x04F720, NOW_LEFT }, { 0x04F727, NOW_RIGHT },    /* enemies' own tests */
    { 0x05F45B, NOW_LEFT }, { 0x05F46C, NOW_RIGHT }, { 0x0663F5, NOW_LEFT }, { 0x066410, NOW_RIGHT },
    { 0x066F05, NOW_LEFT }, { 0x066F12, NOW_RIGHT }, { 0x0697CC, NOW_LEFT }, { 0x0697D7, NOW_RIGHT },
    { 0x069A03, NOW_LEFT }, { 0x069A10, NOW_RIGHT }, { 0x069DF9, NOW_RIGHT }, { 0x06A20F, NOW_RIGHT },
    { 0x06A255, NOW_RIGHT }, { 0x06F81A, NOW_LEFT }, { 0x06F82A, NOW_RIGHT },
};
#define SETUP_RIGHT 0x034CA7u       /* sprite_setup's 319, added and then taken away again */
#define SETUP_LEFT  0x034CB2u

/* What's drawn in a frame, in the order of the calls */
enum { BACK, LAYER, SPRITE, BAR };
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
enum { RANK_BACK = 0, RANK_LAYER1 = 3, RANK_LAYER2 = 7, RANK_BARS = 9, RANK_END = 100 };

static uint8_t picture[200][WIDE_W];
static uint8_t made[200][2 * WIDE_SIDE];    /* the last finished one's sides */
static int32_t made_shown, made_left, made_right;   /* how many of them are past the stage's ends */

uint32_t wide_frames, wide_wrong;
uint8_t wide_wrong_at[320 * 200];

/* the object an entry of a list was made from, noted at sprite_setup: some are only there for a moment */
static struct maker { uint32_t entry, object, type; int x, y; } makers[512];
static int maker_count;

static uint8_t first_byte[HOOKS];

static int in_game(uint32_t a, uint32_t n) { return a < VGA && n <= VGA - a; }
static int word(uint32_t a) { return M[a] | M[a + 1] << 8; }

/* the camera has moved */
static void cells_set(void)
{
    set32(CELLS + 4 * NOW_LEFT, mem32(CAMERA_X) - view_left);
    set32(CELLS + 4 * NOW_RIGHT, mem32(CAMERA_X) + view_right);
    set32(CELLS + 4 * WAS_LEFT, mem32(CAMERA_LAST_X) - view_was_left);
    set32(CELLS + 4 * WAS_RIGHT, mem32(CAMERA_LAST_X) + view_was_right);
    set32(SETUP_RIGHT, 319 + view_right);
    set32(SETUP_LEFT, 319 + view_right + view_left);
}

/* At a frame's start. It ends where the camera would have to stop, so nothing is woken that couldn't
 * be reached, and in a boss's room, a screen wide, it's as the original. */
static void view_set(void)
{
    uint32_t scroll = mem32(STAGE_SCROLL);
    int camera = (int)mem32(CAMERA_X), left = 0, right = 0;

    if (in_game(scroll, 0x20) && mem32(PLAYER) > 2) {   /* not while X beams in: they'd come early */
        left = camera - (int)mem32(scroll + 0x18);
        right = (int)mem32(scroll + 0x1C) - (camera + 320);
    }
    /* a stage begins with nothing seen yet at the sides */
    view_was_left = mem32(FRAMES_RUN) ? view_left : 0;
    view_was_right = mem32(FRAMES_RUN) ? view_right : 0;
    if (!mem32(FRAMES_RUN))
        memset(view_waiting, 0, sizeof view_waiting);
    view_left = left < 0 ? 0 : left > WIDE_SIDE ? WIDE_SIDE : left;
    view_right = right < 0 ? 0 : right > WIDE_SIDE ? WIDE_SIDE : right;
}

void wide_on(int how)
{
    int i, on = how != WIDE_OFF, play = how == WIDE_PLAY;

    for (i = 0; i < HOOKS; i++) {               /* only over what is expected there */
        uint8_t *at = M + hooks[i].address;
        if (on && *at != HOOK && (!hooks[i].first || *at == hooks[i].first)) {
            first_byte[i] = *at;
            *at = HOOK;
        } else if (!on && *at == HOOK)
            *at = first_byte[i];
    }
    for (i = 0; i < (int)(sizeof reads / sizeof *reads); i++) {
        uint32_t cell = CELLS + 4 * reads[i].cell, camera = reads[i].cell < WAS_LEFT ? CAMERA_X : CAMERA_LAST_X;
        if (mem32(reads[i].at) == (play ? camera : cell))
            set32(reads[i].at, play ? cell : camera);
    }
    if (is_on != how)
        count = out_count = made_shown = maker_count = 0;
    if (!play)
        view_left = view_right = view_was_left = view_was_right = 0;
    is_on = how;
    cells_set();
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
static void draw_layer(int n, int at_x, int at_y, int back)
{
    struct layer l;
    int sx, y, attribute;

    if (!layer_get(n, &l))
        return;
    for (sx = -WIDE_SIDE; sx < 320 + WIDE_SIDE; sx++) {
        int x = at_x + sx, outside = sx < 0 || sx >= 320, last = -1, block = 0;
        uint32_t from = 0;
        if (outside && (x < 0 || x >= l.width)) {
            if (back)
                x = x < 0 ? x & 15 : l.width - 16 + (x & 15);
            else if (n == 2 && x >= 640 && x - 640 < l.width)
                x -= 640;                       /* clouds, that go round */
            else if (n == 2 && x < 0 && x + 640 < l.width)
                x += 640;
            else
                continue;
        }
        for (y = 0; y < 200; y++) {
            int wy = at_y + y, px = x & 15, py = wy & 15;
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

/* ---------------------------------------------------------------- a finished frame */

/* What's in a frame, back to front, kept so that it can be drawn once more part of the way from the
 * frame before it, or with the energy bars elsewhere. */
struct item {
    int what, n;                                /* BACK or LAYER: which layer */
    int x, y;                                   /* the layer's place; a sprite's, on the screen */
    int from_x, from_y;                         /* how far it was from there a frame ago */
    uint32_t data, pixels;                      /* the pixels: the game's, and where they are in `kept` */
    int skip, height, width8, turned, sides;
    uint32_t object, type;                      /* which, and its place in the stage */
    int nth, at_x, at_y, matched;
};
struct frame { struct item items[1024]; int count, camera_x, camera_y; };
static struct frame frames[2], *this_frame = &frames[0], *last_frame = &frames[1];
static uint8_t kept[1 << 20];
static uint32_t kept_size;

static uint8_t base[200][WIDE_W];               /* the last one without the bars */
static uint8_t bars[200][320], bars_on[200][320];
static uint8_t finished[2][320 * 200];          /* the last two as the game made them */
static int finished_is, moves;                  /* `moves`: there are two frames to go between */
static double frame_at, frame_time;             /* on the game's clock, evened out */
struct wide_bar wide_bars[WIDE_BARS];
int wide_smooth, wide_hud;
float wide_part = 1;
void (*wide_finished)(void);

static const struct maker *maker_of(uint32_t entry)
{
    int i;

    for (i = maker_count - 1; i >= 0; i--)
        if (makers[i].entry == entry)
            return &makers[i];
    return 0;
}

static struct item *add_item(int what)
{
    struct item *t = &this_frame->items[this_frame->count];

    if (this_frame->count == 1024)
        return 0;
    this_frame->count++;
    memset(t, 0, sizeof *t);
    t->what = what;
    return t;
}

/* A frame's rows are groups of four pixels: a byte of who is there, then their colours. The game
 * mirrors a frame's pixels in place, and notes that in the byte before them. */
static void add_sprite(uint32_t data, int x, int row, int skip, int height, int width8, int turned, int sides,
                       int hud, uint32_t entry)
{
    int line = width8 * 10, i;
    uint32_t size;
    const struct maker *m = maker_of(entry);
    struct item *t;

    if (!in_game(data - 1, 1) || width8 <= 0 || width8 > 64 || height <= 0 || height > 256 || skip < 0 || skip > 256 ||
        !in_game(data, (uint32_t)(skip + height) * line) || !(t = add_item(hud ? BAR : SPRITE)))
        return;
    t->data = t->pixels = data;
    t->x = x;
    t->y = row - (int)mem32(FINE_Y);
    t->skip = skip;
    t->height = height;
    t->width8 = width8;
    t->turned = (turned ^ M[data - 1]) & 0x80;
    t->sides = sides;
    size = (uint32_t)(skip + height) * (uint32_t)line;
    if (wide_smooth && kept_size + size <= sizeof kept) {   /* the game goes on to the next frame meanwhile */
        memcpy(kept + kept_size, M + data, size);
        t->pixels = MEM_SIZE + kept_size;
        kept_size += size;
    }
    if (m) {
        t->object = m->object;
        t->type = m->type;
        t->at_x = m->x;
        t->at_y = m->y;
        for (i = this_frame->count - 2; i >= 0; i--)
            if (this_frame->items[i].object == m->object) {
                t->nth = this_frame->items[i].nth + 1;
                break;
            }
    }
}

/* the left-out sprites that come before something of this rank, or before this entry in its list */
static void add_outs(int rank, uint32_t entry, int camera)
{
    int i;

    for (i = 0; i < out_count; i++) {
        struct out *o = &outs[i];
        if (o->done || !(o->rank < rank || (o->rank == rank && entry && o->entry <= entry)))
            continue;
        o->done = 1;
        add_sprite(o->data, o->x - camera, o->row, 0, o->height, o->width, o->turned, 1, 0, o->entry);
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

#define FAR 40                      /* further than this in a frame isn't moving: it's somewhere else */
#define STACK_OBJECTS 0x2B3000u     /* objects that are a routine's own for a moment */

static int small(int v) { return v > -FAR && v < FAR; }

/* where each thing was a frame ago */
static void match(void)
{
    int i, k;

    for (i = 0; i < this_frame->count; i++) {
        struct item *t = &this_frame->items[i];
        for (k = 0; k < last_frame->count; k++) {
            struct item *p = &last_frame->items[k];
            int dx, dy;
            if (p->matched || p->what != t->what || p->n != t->n || p->object != t->object || p->nth != t->nth)
                continue;
            if (t->what == SPRITE && (!t->object || (t->object != PLAYER && p->type != t->type) ||
                                      (t->object >= STACK_OBJECTS && p->data != t->data)))
                continue;
            dx = t->what == SPRITE ? p->at_x - t->at_x : p->x - t->x;
            dy = t->what == SPRITE ? p->at_y - t->at_y : p->y - t->y;
            p->matched = 1;
            t->from_x = small(dx) && small(dy) ? dx : 0;
            t->from_y = small(dx) && small(dy) ? dy : 0;
            break;
        }
    }
}

/* of a way of `from` pixels, what's still to go; rounded so that what moves together stays together:
 * `at` is where it ends */
static int still(int from, float part)
{
    float v = (float)from * (1 - part);

    return (int)(v < 0 ? v - 0.5f : v + 0.5f);
}

static void draw_sprite(const struct item *t, int x, int row, uint8_t *to, uint8_t *on, int wide)
{
    int line = t->width8 * 10, y, i, w = t->width8 * 8, side = (wide - 320) / 2;
    const uint8_t *data = t->pixels >= MEM_SIZE ? kept + (t->pixels - MEM_SIZE) : M + t->pixels;

    for (y = 0; y < t->height; y++, row++) {
        const uint8_t *from = data + (t->skip + y) * line;
        if (row < 0 || row >= 200)
            continue;
        for (i = 0; i < w; i++) {
            int k = t->turned ? w - 1 - i : i, sx = x + i + side;
            if (t->sides && sx >= side && sx < side + 320)
                continue;                       /* the game had it off the screen, and shook that */
            if (sx >= 0 && sx < wide && from[k / 4 * 5] >> (6 - k % 4 * 2) & 1) {
                to[row * wide + sx] = from[k / 4 * 5 + 1 + k % 4];
                if (on)
                    on[row * wide + sx] = 1;
            }
        }
    }
}

/* the whole frame but the bars, `part` of the way from the last */
static void draw_frame(float part)
{
    const struct frame *f = this_frame;
    int i, cx = 0, cy = 0;

    memset(picture, 0, sizeof picture);
    if (part < 1) {
        cx = still(last_frame->camera_x - f->camera_x, part);
        cy = still(last_frame->camera_y - f->camera_y, part);
    }
    for (i = 0; i < f->count; i++) {
        const struct item *t = &f->items[i];
        int dx = part < 1 ? still(t->from_x, part) : 0, dy = part < 1 ? still(t->from_y, part) : 0;
        if (t->what == SPRITE)
            draw_sprite(t, t->x + dx - cx, t->y + dy - cy, picture[0], 0, WIDE_W);
        else if (t->what != BAR)
            draw_layer(t->n, t->x + dx, t->y + dy, t->what == BACK);
    }
}

/* The energy bars: a bar's cap, its icon, then a piece for each unit */
static void draw_bars(void)
{
    const struct item *cap = 0;
    int i, n = -1, pieces = 0;

    memset(bars_on, 0, sizeof bars_on);
    memset(wide_bars, 0, sizeof wide_bars);
    for (i = 0; i < this_frame->count; i++) {
        const struct item *t = &this_frame->items[i];
        if (t->what != BAR)
            continue;
        draw_sprite(t, t->x, t->y, bars[0], bars_on[0], 320);
        if (!cap || t->at_x != cap->at_x) {
            cap = t;
            pieces = 0;
            if (++n == WIDE_BARS)
                return;
            wide_bars[n].x = t->at_x - this_frame->camera_x;
        } else if (++pieces == 1)
            wide_bars[n].most = (t->at_y - cap->at_y + 32) / 2;
        else
            wide_bars[n].units = pieces - 1;
    }
}

static void finish(void)
{
    uint32_t from = machine_caller();
    int i, x, y, stage = -1, camera = (int)mem32(CAMERA_X), fine = (int)mem32(FINE_Y);
    struct frame *f = last_frame;
    struct item *t;
    struct layer l;
    double since;

    last_frame = this_frame;
    this_frame = f;
    f->count = 0;
    kept_size = 0;
    for (i = 0; i < count; i++) {
        const struct call *c = &calls[i];
        if (c->what == SPRITE) {
            uint32_t e = c->entry;
            int rank = rank_of(e);
            add_outs(rank, e, c->x);
            add_sprite(mem32(e + 0x1E), (int)mem32(e + 0x12) - c->x, (int)mem32(e + 0x16),
                       (int)mem32(e + 0x1A), (int)mem32(e + 6), (int)mem32(e + 2), M[e + 1], 0, rank == RANK_BARS, e);
        } else {
            add_outs(c->what == BACK ? RANK_BACK : c->n == 2 ? RANK_LAYER2 : RANK_LAYER1, 0, camera);
            if ((t = add_item(c->what))) {
                t->n = c->n;
                t->x = c->x;
                t->y = c->y;
            }
            if (c->what == LAYER && c->n == 1)
                stage = i;
        }
    }
    add_outs(RANK_END, 0, camera);
    maker_count = 0;
    /* other screens use the same calls */
    since = (double)now - frame_at;
    made_shown = stage >= 0 && from >= GAME_LOOP && from < GAME_LOOP_END;
    if (!made_shown) {
        moves = 0;
        f->count = 0;
        return;
    }
    f->camera_x = calls[stage].x;
    f->camera_y = calls[stage].y;
    /* Pictures come at an uneven pace of a few milliseconds; what moves is to be even. */
    moves = wide_smooth && last_frame->count && since > 0 && since < IPS / 8.0 &&
            small(f->camera_x - last_frame->camera_x) && small(f->camera_y - last_frame->camera_y);
    if (moves) {
        frame_time += ((frame_time > 0 ? since : IPS / 35.0) - frame_time) / (frame_time > 0 ? 8 : 1);
        frame_at += frame_time;
        since = (double)now - frame_at;
        if (since > frame_time || since < -frame_time)
            frame_at = (double)now;
        else
            frame_at += since / 4;
        match();
    } else
        frame_at = (double)now;
    draw_frame(1);
    memcpy(base, picture, sizeof base);
    draw_bars();
    for (y = 0; y < 200; y++)
        for (x = 0; x < 320; x++)
            if (bars_on[y][x])
                picture[y][WIDE_SIDE + x] = bars[y][x];
    wide_frames++;
    made_left = made_right = 0;
    if (layer_get(1, &l)) {
        int left = WIDE_SIDE - calls[stage].x, right = calls[stage].x + 320 + WIDE_SIDE - l.width;
        made_left = left < 0 ? 0 : left > WIDE_SIDE ? WIDE_SIDE : left;
        made_right = right < 0 ? 0 : right > WIDE_SIDE ? WIDE_SIDE : right;
    }
    finished_is ^= 1;
    for (y = 0; y < 200; y++) {
        memcpy(made[y], picture[y], WIDE_SIDE);
        memcpy(made[y] + WIDE_SIDE, picture[y] + WIDE_SIDE + 320, WIDE_SIDE);
        for (x = 0; x < 320; x++) {
            uint8_t game = M[PICTURE + (x & 3) * PICTURE_PLANE + (y + fine) * 80 + (x >> 2)];
            finished[finished_is][y * 320 + x] = game;
            if (picture[y][WIDE_SIDE + x] != game) {
                wide_wrong++;
                wide_wrong_at[y * 320 + x] = 1;
            }
        }
    }
    if (wide_finished)
        wide_finished();
}

/* ---------------------------------------------------------------- the calls */

/* What sprite_setup does, to find those that only fail because of the sides */
static void setup(void)
{
    int camera = (int)arg(0), y0 = (int)(arg(1) & ~15u), x, y;
    uint32_t obj = arg(2), frame = arg(3);
    struct out *o = &outs[out_count];
    int width, height;

    if (maker_count < 512) {
        struct maker *m = &makers[maker_count++];
        m->entry = arg(4);
        m->object = obj;
        m->type = mem32(obj);
        m->x = (int)mem32(obj + 0x25);
        m->y = (int)mem32(obj + 0x31);
    }
    if (out_count == 512 || !in_game(obj, 0x80) || !in_game(frame, 0x58))
        return;
    width = (int)mem32(frame + 0x4C);
    height = (int)mem32(frame + 0x50);
    x = (int)mem32(frame + 0x40);
    if (M[obj + 0x7F] & 0x80)
        x = -(x + width);
    x += (int)mem32(obj + 0x25);
    y = (int)(mem32(frame + 0x44) + mem32(obj + 0x31));
    if (x <= camera + 319 + view_right && x + width > camera - view_left)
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

    if (address == ENEMIES_UPDATE || address == SHOTS_UPDATE || address == ENEMIES_DRAW) {
        if (is_on == WIDE_PLAY) {
            if (address == ENEMIES_UPDATE)
                view_set();
            cells_set();
        }
        return;
    }

    if (address == SCREEN_PRESENT) {
        finish();
        count = out_count = 0;
        memset(calls, 0, sizeof calls);         /* states are to be the same for the same moment */
        memset(outs, 0, sizeof outs);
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
            return first_byte[i];
        }
    return 0;
}

/* `index` is a picture the game made of the stage, so it can be shown in another way: there's nothing
 * else on the screen */
static int ours(const uint8_t *index)
{
    return this_frame->count && (!memcmp(index, finished[finished_is], 64000) || !memcmp(index, finished[!finished_is], 64000));
}

int wide_indexes(uint8_t *out, int side, int *left, int *right, int active[2], uint8_t *bright)
{
    static uint8_t index[320 * 200];
    int w = 320 + 2 * side, x, y, shown = is_on && made_shown && !machine_in_menu(), past = WIDE_SIDE - side, again;

    vga_indexes(index);
    if (bright)
        memset(bright, 0, (size_t)w * 200);
    wide_part = 1;
    again = shown && (wide_smooth || wide_hud) && ours(index);
    if (again && moves) {
        double part = ((double)now - frame_at) / frame_time;
        wide_part = part < 0 ? 0 : part > 1 ? 1 : (float)part;
    }
    if (again) {
        const uint8_t *from = base[0];
        if (wide_part < 1) {
            draw_frame(wide_part);
            from = picture[0];
        }
        for (y = 0; y < 200; y++)
            memcpy(out + y * w, from + y * WIDE_W + past, (size_t)w);
        for (y = 0; y < 200 && wide_hud < WIDE_HUD_SMALL; y++)
            for (x = 0; x < 320; x++)
                if (bars_on[y][x]) {
                    int at = y * w + x + side + (wide_hud == WIDE_HUD_EDGES ? x < 160 ? -side : side : 0);
                    out[at] = bars[y][x];
                    if (bright)
                        bright[at] = 1;
                }
    } else
        for (y = 0; y < 200; y++) {
            uint8_t *row = out + y * w;
            memcpy(row, made[y] + past, (size_t)side);
            memcpy(row + side, index + y * 320, 320);
            memcpy(row + side + 320, made[y] + WIDE_SIDE, (size_t)side);
        }
    active[0] = view_left < side ? view_left : side;
    active[1] = view_right < side ? view_right : side;
    *left = !shown ? side : made_left > past ? made_left - past : 0;
    *right = !shown ? side : made_right > past ? made_right - past : 0;
    return shown + again;
}

void wide_state(state_part *part, int loading)
{
    part(&made_shown, sizeof made_shown);
    part(&made_left, sizeof made_left);
    part(&made_right, sizeof made_right);
    part(made, sizeof made);
    part(&view_left, sizeof view_left);
    part(&view_right, sizeof view_right);
    part(&view_was_left, sizeof view_was_left);
    part(&view_was_right, sizeof view_was_right);
    part(view_waiting, sizeof view_waiting);
    part(&count, sizeof count);                 /* the frame under way: what's been drawn of it */
    part(calls, sizeof calls);
    part(&out_count, sizeof out_count);
    part(outs, sizeof outs);
    if (loading) {
        frames[0].count = frames[1].count = maker_count = moves = 0;
        if ((unsigned)count > 512 || (unsigned)out_count > 512)
            count = out_count = 0;
        if (is_on != WIDE_PLAY)                 /* saved in the Wide mode, but it's off now */
            view_left = view_right = view_was_left = view_was_right = 0;
        cells_set();
    }
}
