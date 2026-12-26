/* Widescreen. A stage's picture is made anew every frame, by a few calls: the background, the
 * sprite lists, the stage and what's before it, then the finished picture goes to the VGA. The
 * port notes the calls as the game makes them, and draws the same things wider. The game runs
 * just the same: a noted call takes no time of its clock, and nothing of it is changed, but in
 * the Wide mode (WIDE_PLAY). */
#include "machine.h"
#include "wide.h"
#include "pack.h"
#include <stdio.h>
#include <string.h>

#define SPRITE_SETUP   0x034C48u    /* (camera x, y, object, frame, entry) an entry of a list, or 0 */
#define SPRITE_DRAW    0x034D1Au    /* (camera x, entry) */
#define BACK_DRAW      0x0340C8u    /* (x, y, layer) */
#define LAYER_DRAW     0x0343D2u    /* (x, y, layer, ?) */
#define SCREEN_PRESENT 0x03377Bu
#define PICTURE_UNPACK 0x033907u    /* (): from the file to the screen */
#define PICTURE_UNPACK_2 0x0338C9u  /* the same, for the status screen */
#define PICTURE_DRAW   0x033986u    /* (pixels, 1: but for those of 0) */
#define SCREEN_FILL    0x033A14u    /* (colour) */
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
#define FX_FRAMES   0x288370u       /* effects' frames, and what's in every stage */
#define SHOTS       0x2AFAACu
#define X_STATUS    0x2AFEE7u       /* 0xC0: charging, so he flashes */
#define STAGE       0x29F1F4u
#define PLAYER      0x2AFE67u       /* his type first: 0 to 2 as he arrives */
#define FRAMES_RUN  0x29EF8Cu       /* since the stage's start */

static const struct { uint32_t address; uint8_t first; } hooks[] = {
    { SPRITE_SETUP, 0x55 }, { SPRITE_DRAW, 0x55 }, { BACK_DRAW, 0x55 }, { LAYER_DRAW, 0x55 },
    { SCREEN_PRESENT, 0x60 }, { ENEMIES_UPDATE, 0 }, { SHOTS_UPDATE, 0 }, { ENEMIES_DRAW, 0 },
    { PICTURE_UNPACK, 0x60 }, { PICTURE_UNPACK_2, 0x60 }, { PICTURE_DRAW, 0x55 }, { SCREEN_FILL, 0x55 },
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
enum { BACK, LAYER, SPRITE, BAR, WHOLE, FILL };        /* the last two: the other screens */
static struct call { int what, x, y, n; uint32_t entry; } calls[512];
static int count;

/* The sprites the game leaves out because they are past the sides: where they'd have been */
static struct out { uint32_t entry, data; int x, row, height, width, turned, rank, done; } outs[512];
static int out_count;
static int piece_count;             /* the same for the other screens: see screen_finish */

/* the lists, and when each is drawn among the layers */
static const struct { uint32_t from, to; int rank; } lists[] = {
    { 0x247390, 0x2475B0, 1 }, { 0x2475B0, 0x247D20, 4 }, { 0x248490, 0x2486B0, 5 },
    { 0x247D20, 0x248490, 6 }, { 0x1D83E8, 0x1D90A8, 8 }, { 0x2466D0, 0x247390, 9 },
};
enum { RANK_BACK = 0, RANK_LAYER1 = 3, RANK_LAYER2 = 7, RANK_BARS = 9, RANK_END = 100 };

static uint8_t picture[200][WIDE_W];
static uint8_t made[200][2 * WIDE_SIDE];    /* the last finished one's sides */
static int32_t made_shown, made_left, made_right;   /* how many of them are past the stage's ends */

uint32_t wide_frames, wide_wrong, screen_frames, screen_wrong;
uint8_t wide_wrong_at[320 * 200];

/* the object an entry of a list was made from, noted at sprite_setup: some are only there for a moment */
static struct maker { uint32_t entry, object, type, data; int x, y, width8, height, hurt, common; } makers[512];
static int maker_count;
static int out_maker[512];          /* of outs: the entry is the next one's too. 1 up, 0: not known */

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
    if (is_on != how) {
        count = out_count = made_shown = maker_count = piece_count = 0;
        wide_forget();
    }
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

/* which column of its map a layer has at sx, or -1 */
static int column(const struct layer *l, int n, int at_x, int sx, int back)
{
    int x = at_x + sx, outside = sx < 0 || sx >= 320;

    if (outside && (x < 0 || x >= l->width)) {
        if (back)
            return x < 0 ? x & 15 : l->width - 16 + (x & 15);
        if (n == 2 && x >= 640 && x - 640 < l->width)
            return x - 640;                     /* clouds, that go round */
        if (n == 2 && x < 0 && x + 640 < l->width)
            return x + 640;
        return -1;
    }
    return x;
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
        int x = column(&l, n, at_x, sx, back), last = -1, block = 0;
        uint32_t from = 0;
        if (x < 0 && (sx < 0 || sx >= 320))
            continue;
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
    const struct art *art;                      /* the whole of a sprite's frame, */
    int art_turned;
    int cell, cells;                            /* or a layer's blocks */
};
struct cell { const struct art *art; int16_t x, y, from, n; };     /* `n` columns of a block, from `from` */
static struct cell cells[3 * 3000];
static int cell_count;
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

int wide_art;
static int art_now, on_screen;       /* on_screen: not a stage */
static void sprite_art(struct item *t, const struct maker *m, int turned);

/* A frame's rows are groups of four pixels: a byte of who is there, then their colours. The game
 * mirrors a frame's pixels in place, and notes that in the byte before them. */
static void add_sprite(uint32_t data, int x, int row, int skip, int height, int width8, int turned, int sides,
                       int hud, const struct maker *m)
{
    int line = width8 * 10, i;
    uint32_t size;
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
    if (wide_smooth && !on_screen && kept_size + size <= sizeof kept) {   /* the game goes on to the next frame meanwhile */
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
        if (art_now)
            sprite_art(t, m, turned);
    }
}

#define FAR 40                      /* further than this in a frame isn't moving: it's somewhere else */

/* of a way of `from` pixels, what's still to go; rounded so that what moves together stays together:
 * `at` is where it ends */
static int still(int from, float part)
{
    float v = (float)from * (1 - part);

    return (int)(v < 0 ? v - 0.5f : v + 0.5f);
}

/* ---- with the player's own art, or to write the game's to files */

static struct frame screen;                     /* the last of another screen */
static int screen_known, screen_on;             /* screen_on: it's what wide_large draws */

void wide_forget(void) { frames[0].count = frames[1].count = screen.count = screen_known = screen_on = moves = cell_count = 0; }

static const char *group_name(const char *what)
{
    static const char *const stages[] = {
        "highway", "launchoctopus", "chillpenguin", "armoredarmadillo", "flamemammoth", "stormeagle", "boomerkuwanger",
        "sparkmandrill", "stingchameleon", "sigma.1", "sigma.2", "sigma.3", "sigma.4",
    };
    static char name[60];
    uint32_t stage = mem32(STAGE);

    snprintf(name, sizeof name, "%s-%s", on_screen ? "screens" : stage < 13 ? stages[stage] : "other", what);
    return name;
}

static void sprite_art(struct item *t, const struct maker *m, int turned)
{
    static int16_t pixels[512 * 256];
    int w = m->width8 * 8, x, y;
    const char *group;

    if (m->data != t->data || m->width8 != t->width8 || m->height <= 0 || m->height > 256 ||
        !in_game(t->data, (uint32_t)m->height * (uint32_t)w * 10 / 8))
        return;
    for (y = 0; y < m->height; y++)
        for (x = 0; x < w; x++) {
            int k = M[t->data - 1] & 0x80 ? w - 1 - x : x;
            const uint8_t *from = M + t->data + (y * w + k) / 4 * 5;
            pixels[y * w + x] = from[0] >> (6 - k % 4 * 2) & 1 ? from[1 + k % 4] : -1;
        }
    if (on_screen)
        group = group_name("sprites");
    else if (m->hurt)
        group = 0;
    else if (m->common)
        group = t->what == BAR ? "bars" : "effects";
    else if (m->object == PLAYER || (m->object >= SHOTS && m->object < SHOTS + 5 * 0xBF))
        group = M[X_STATUS] & 0xC0 ? 0 : "x";
    else
        group = group_name("sprites");
    t->art = pack_art(pixels, w, m->height, group);
    t->art_turned = turned & 0x80;
}

static const struct art *block_art(const struct layer *l, int block, int back)
{
    int16_t pixels[256];
    int attribute, i;
    uint32_t from = l->blocks + block_now(l, block, &attribute) * (back ? 256 : 512);

    if (!in_game(from, back ? 256 : 512))
        return 0;
    for (i = 0; i < 256; i++) {
        int px = i & 15, py = i >> 4;
        if (back)
            pixels[i] = M[from + (px & 3) * 64 + py * 4 + (px >> 2)];
        else {
            uint32_t at = from + (px & 3) * 128 + py * 8 + (px >> 2);
            pixels[i] = attribute & 0x80 || !M[at] ? M[at + 4] : -1;
        }
    }
    return pack_art(pixels, 16, 16, group_name(back ? "back" : "blocks"));
}

/* a layer's blocks, and those just past the picture that it may move over */
static void layer_art(struct item *t)
{
    struct { int block; const struct art *art; } had[64];
    struct layer l;
    int sx, y, n, back = t->what == BACK;

    t->cell = cell_count;
    if (!layer_get(t->n, &l))
        return;
    memset(had, 0xFF, sizeof had);
    for (sx = -WIDE_SIDE - FAR; sx < 320 + WIDE_SIDE + FAR; sx += n) {
        int x = column(&l, t->n, t->x, sx, back);
        for (n = 1; n < 16 && sx + n != 0 && sx + n != 320 && x >= 0 && (x + n) & 15 &&
                    column(&l, t->n, t->x, sx + n, back) == x + n; n++)
            ;
        if (x < 0)
            continue;
        for (y = -FAR - ((t->y - FAR) & 15); y < 200 + FAR; y += 16) {
            int block = t->y + y < 0 ? -1 : block_at(&l, x, t->y + y);
            struct cell *c = &cells[cell_count];
            if (block < 0 || (!back && !block) || cell_count == (int)(sizeof cells / sizeof *cells))
                continue;
            if (had[block & 63].block != block) {
                had[block & 63].block = block;
                had[block & 63].art = block_art(&l, block, back);
            }
            c->art = had[block & 63].art;
            c->x = (int16_t)sx;
            c->y = (int16_t)y;
            c->from = (int16_t)(x & 15);
            c->n = (int16_t)n;
            if (c->art)
                cell_count++;
        }
    }
    t->cells = cell_count - t->cell;
}

/* pack_tint for one colour of an art, made once a drawing: each of red, green and blue times `by`, more `more` */
struct tint { uint32_t made; int same; int by[3], more[3]; };

static void tint_make(struct tint *t, uint32_t was, uint32_t is)
{
    int i;

    t->same = !((was ^ is) & 0xFFFFFF);
    for (i = 0; i < 3; i++) {
        int a = was >> (16 - 8 * i) & 0xFF, b = is >> (16 - 8 * i) & 0xFF;
        t->by[i] = b < a ? b * 65536 / a : b > a ? (255 - b) * 65536 / (255 - a) : 65536;
        t->more[i] = (b > a ? 255 * (65536 - t->by[i]) : 0) + 32768;     /* rounded */
    }
}

/* Columns `from` to `from + n` and rows `skip` to `skip + height` of an art, `k` times as large, at x, y.
 * Not from `not_from` to `not_to` */
static void draw_art(const struct art *a, int from, int n, int skip, int height, int turned, int x, int y, uint32_t *to,
                     int w, int h, int k, const uint32_t *colour, int not_from, int not_to)
{
    static struct tint tints[256];
    static uint32_t drawing;
    int row, sub, one, i;

    drawing++;
    for (row = skip < 0 ? 0 : skip; row < skip + height && row < a->h; row++)
        for (sub = 0; sub < k; sub++) {
            int at_y = y + (row - skip) * k + sub, step = 1;
            uint32_t *line = to + at_y * w;
            const uint32_t *paint = 0;
            if (at_y < 0 || at_y >= h)
                continue;
            if (a->paint)
                paint = a->paint + (row * k + sub) * a->k / k * a->w * a->k;
            for (one = 0; one < n; one++) {     /* a pixel of the original at a time */
                int column = turned ? a->w - 1 - from - one : from + one, sx = x + one * k, was, first = 0, last = k;
                const uint32_t *p;
                struct tint *t;
                if (sx + k <= 0 || sx >= w)
                    continue;
                if (sx < 0)
                    first = -sx;
                if (sx + k > w)
                    last = w - sx;
                if (sx + last > not_from && sx + first < not_to)
                    continue;                   /* to the original's pixel */
                if (!paint) {
                    if ((was = a->pixels[row * a->w + column]) >= 0)
                        for (i = first; i < last; i++)
                            line[sx + i] = colour[was];
                    continue;
                }
                was = a->under[row * a->w + column];
                t = &tints[was];
                if (t->made != drawing) {
                    tint_make(t, a->lit[was], colour[was]);
                    t->made = drawing;
                }
                p = paint + column * a->k;
                step = a->k == k;
                for (i = first; i < last; i++) {
                    int px = turned ? k - 1 - i : i;
                    uint32_t c = p[step ? px : px * a->k / k], alpha = c >> 24;
                    if (!alpha)
                        continue;
                    if (!t->same)
                        c = (((c >> 16 & 0xFF) * (uint32_t)t->by[0] + (uint32_t)t->more[0]) & 0xFF0000) |
                            (((c >> 8 & 0xFF) * (uint32_t)t->by[1] + (uint32_t)t->more[1]) >> 8 & 0xFF00) |
                            ((c & 0xFF) * (uint32_t)t->by[2] + (uint32_t)t->more[2]) >> 16;
                    if (alpha < 255) {
                        uint32_t b = line[sx + i], rb, g;
                        alpha += alpha >> 7;
                        rb = ((c & 0xFF00FF) * alpha + (b & 0xFF00FF) * (256 - alpha)) >> 8 & 0xFF00FF;
                        g = ((c >> 8 & 0xFF) * alpha + (b >> 8 & 0xFF) * (256 - alpha)) & 0xFF00;
                        c = rb | g;
                    }
                    line[sx + i] = c | 0xFF000000u;
                }
            }
        }
}

static void screen_large(uint32_t *out, int side, int k, const uint32_t *colour);

void wide_large(uint32_t *out, int side, int k, const uint32_t *colour, int bars_too)
{
    const struct frame *f = this_frame;
    int w = (320 + 2 * side) * k, h = 200 * k, i, j, cx = 0, cy = 0;
    float part = wide_part;

    if (!bars_too)
        for (i = 0; i < w * h; i++)
            out[i] = 0xFF000000u;
    if (screen_on) {
        if (!bars_too)
            screen_large(out, side, k, colour);
        return;
    }
    if (part < 1) {                             /* it moves in the larger one's pixels */
        cx = still((last_frame->camera_x - f->camera_x) * k, part);
        cy = still((last_frame->camera_y - f->camera_y) * k, part);
    }
    for (i = 0; i < f->count; i++) {
        const struct item *t = &f->items[i];
        int dx = part < 1 ? still(t->from_x * k, part) : 0, dy = part < 1 ? still(t->from_y * k, part) : 0;
        if ((t->what == BAR) != bars_too)
            continue;
        if (t->what == BAR) {
            if (t->art && wide_hud < WIDE_HUD_SMALL)
                draw_art(t->art, 0, t->art->w, t->skip, t->height, t->art_turned,
                         (t->x + (wide_hud != WIDE_HUD_EDGES ? side : t->x < 160 ? 0 : 2 * side)) * k, t->y * k, out, w, h, k,
                         colour, 0, 0);
        } else if (t->what == SPRITE) {
            if (t->art)
                draw_art(t->art, 0, t->art->w, t->skip, t->height, t->art_turned, (t->x + side) * k + dx - cx, t->y * k + dy - cy,
                         out, w, h, k, colour, t->sides ? side * k : 0, t->sides ? (side + 320) * k : 0);
        } else
            for (j = t->cell; j < t->cell + t->cells; j++)
                draw_art(cells[j].art, cells[j].from, cells[j].n, 0, 16, 0, (cells[j].x + side) * k - dx, cells[j].y * k - dy,
                         out, w, h, k, colour, 0, 0);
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
        add_sprite(o->data, o->x - camera, o->row, 0, o->height, o->width, o->turned, 1, 0, out_maker[i] ? &makers[out_maker[i] - 1] : 0);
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

/* ---- the other screens: the title, the menus, what's between the stages. They're made of whole pictures,
 * layers and sprites (letters are sprites as well), in the order of the calls. What these don't account
 * for, by the picture the game made, stays the game's. */

static struct piece {
    int what, x, y, n, fine;                    /* fine: the rows above the screen as it's drawn */
    int exact;                                  /* a layer at its own row, not the one its blocks start in */
    uint32_t data;                              /* a sprite's, or a picture's pixels */
    int skip, height, width8, turned;
    struct maker maker;
} pieces[1024];
static uint8_t screen_was[2][320 * 200], screen_odd[320 * 200];
static int screen_is;

static void note_piece(uint32_t address)
{
    struct piece *p = &pieces[piece_count];
    const struct maker *m;

    if (!wide_art || piece_count == 1024)
        return;
    memset(p, 0, sizeof *p);
    p->fine = (int)mem32(FINE_Y);
    p->what = address == BACK_DRAW ? BACK : address == LAYER_DRAW ? LAYER : address == SPRITE_DRAW ? SPRITE :
              address == SCREEN_FILL ? FILL : WHOLE;
    if (p->what == BACK || p->what == LAYER) {
        p->x = (int)arg(0);
        p->y = (int)arg(1);
        p->n = (int)arg(2);
        p->exact = p->what == LAYER && arg(3) & 1;
    } else if (p->what == SPRITE) {             /* the entry is often the next one's too */
        uint32_t e = arg(1);
        if (!in_game(e, 0x22))
            return;
        p->x = (int)mem32(e + 0x12) - (int)arg(0);
        p->y = (int)mem32(e + 0x16);
        p->data = mem32(e + 0x1E);
        p->skip = (int)mem32(e + 0x1A);
        p->height = (int)mem32(e + 6);
        p->width8 = (int)mem32(e + 2);
        p->turned = M[e + 1];
        if ((m = maker_of(e)))
            p->maker = *m;
    } else if (address == PICTURE_DRAW) {
        p->data = arg(0);
        p->n = arg(1) & 0xFFFF;
        if (!in_game(p->data, 64000))
            return;
    } else if (address == SCREEN_FILL)
        p->n = arg(0) & 0xFF;
    piece_count++;
}

static uint8_t game_pixel(int x, int y)
{
    return M[PICTURE + (x & 3) * PICTURE_PLANE + (y + (int)mem32(FINE_Y)) * 80 + (x >> 2)];
}

/* this layer has something everywhere, so what was there before doesn't matter */
static int covers(const struct piece *p, int fine)
{
    static uint8_t once[200][WIDE_W];
    int y, y0 = p->exact ? p->y + fine - p->fine : (p->y & ~15) + fine;

    memset(picture, 0, sizeof picture);
    draw_layer(p->n, p->x, y0, 0);
    memcpy(once, picture, sizeof once);
    memset(picture, 255, sizeof picture);
    draw_layer(p->n, p->x, y0, 0);
    for (y = 0; y < 200; y++)
        if (memcmp(once[y] + WIDE_SIDE, picture[y] + WIDE_SIDE, 320))
            return 0;
    return 1;
}

/* The last sprite is there already, from a frame before or this one: that one is left out. What it's drawn
 * over now is what it was over then, and more */
static void screen_once(void)
{
    struct item *t = &screen.items[screen.count - 1], *p;

    for (p = screen.items; p < t; p++)
        if (p->what == SPRITE && p->data == t->data && p->x == t->x && p->y == t->y && p->skip == t->skip &&
            p->height == t->height && p->width8 == t->width8 && p->turned == t->turned && p->art == t->art) {
            memmove(p, p + 1, (size_t)(t - p) * sizeof *p);
            screen.count--;
            return;
        }
}

static void screen_finish(int cells_were)
{
    static int16_t pixels[320 * 200];
    static uint8_t so_far[200][WIDE_W];
    struct frame *stage = this_frame;
    int first = -1, i, x, y, fine = (int)mem32(FINE_Y);

    for (i = 0; i < piece_count; i++)           /* from the last that covers it all */
        if ((pieces[i].what == WHOLE && pieces[i].n != 1) || pieces[i].what == FILL || (pieces[i].what == BACK && first < 0))
            first = i;
    for (i = 0; i < piece_count && first < 0; i++)
        if (pieces[i].what == LAYER && covers(&pieces[i], fine))
            first = i;
    if (first < 0 && (!screen_known || screen.count > 900 || cells_were > (int)(sizeof cells / sizeof *cells) - 1000))
        first = 0;                              /* over something else: that stays the game's */
    if (first >= 0) {
        screen_known = 1;
        screen.count = 0;
        memset(screen_odd, 0, sizeof screen_odd);
        memset(so_far, 0, sizeof so_far);
        pack_frame();
    } else {                                    /* drawn over the last one */
        first = 0;
        cell_count = cells_were;
    }
    this_frame = &screen;
    on_screen = art_now = 1;
    memcpy(picture, so_far, sizeof picture);
    for (i = first; i < piece_count; i++) {
        const struct piece *p = &pieces[i];
        int before = screen.count;
        struct item *t;
        if (p->what == SPRITE) {
            add_sprite(p->data, p->x, p->y, p->skip, p->height, p->width8, p->turned, 0, 0, p->maker.entry ? &p->maker : 0);
            if (screen.count == before)
                continue;
            screen_once();
            before = screen.count - 1;
            draw_sprite(&screen.items[before], screen.items[before].x, screen.items[before].y, picture[0], 0, WIDE_W);
            continue;
        }
        if (!(t = add_item(p->what)))
            break;
        t->n = p->n;
        if (p->what == FILL)
            memset(picture, p->n, sizeof picture);
        else if (p->what == WHOLE) {
            for (y = 0; y < 200; y++)
                for (x = 0; x < 320; x++) {
                    int c = p->data ? M[p->data + (uint32_t)(y * 320 + x)] : game_pixel(x, y);
                    pixels[y * 320 + x] = (int16_t)(p->n == 1 && !c ? -1 : c);
                    if (p->n != 1 || c)
                        picture[y][WIDE_SIDE + x] = (uint8_t)c;
                }
            t->art = pack_art(pixels, 320, 200, group_name("pictures"));
        } else {
            t->x = p->x;
            t->y = p->what == BACK || p->exact ? p->y + fine - p->fine : (p->y & ~15) + fine;
            draw_layer(t->n, t->x, t->y, p->what == BACK);
            layer_art(t);
        }
    }
    this_frame = stage;
    on_screen = art_now = 0;
    screen_is ^= 1;
    for (y = 0; y < 200; y++)
        for (x = 0; x < 320; x++) {
            uint8_t game = game_pixel(x, y);
            screen_was[screen_is][y * 320 + x] = game;
            if (picture[y][WIDE_SIDE + x] != game) {
                screen_odd[y * 320 + x] = 1;
                picture[y][WIDE_SIDE + x] = game;
                screen_wrong++;
            }
        }
    screen_frames++;
    memcpy(so_far, picture, sizeof so_far);
}

static void screen_large(uint32_t *out, int side, int k, const uint32_t *colour)
{
    int w = (320 + 2 * side) * k, h = 200 * k, i, j, x, y;

    for (i = 0; i < screen.count; i++) {
        const struct item *t = &screen.items[i];
        if (t->what == FILL)
            for (j = 0; j < w * h; j++)
                out[j] = colour[t->n];
        else if (t->what == BACK || t->what == LAYER)
            for (j = t->cell; j < t->cell + t->cells; j++)
                draw_art(cells[j].art, cells[j].from, cells[j].n, 0, 16, 0, (cells[j].x + side) * k, cells[j].y * k,
                         out, w, h, k, colour, 0, 0);
        else if (t->art)
            draw_art(t->art, 0, t->art->w, t->skip, t->what == WHOLE ? 200 : t->height, t->art_turned, (t->x + side) * k,
                     t->y * k, out, w, h, k, colour, 0, 0);
    }
    for (y = 0; y < h; y++)
        for (x = 0; x < 320; x++)
            if (screen_odd[y / k * 320 + x])
                for (i = 0; i < k; i++)
                    out[y * w + (x + side) * k + i] = colour[screen_was[screen_is][y / k * 320 + x]];
}

static void finish(void)
{
    int cells_were = cell_count;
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
    cell_count = 0;
    art_now = wide_art && from >= GAME_LOOP && from < GAME_LOOP_END;     /* a stage, not a screen */
    if (art_now)
        pack_frame();
    for (i = 0; i < count; i++) {
        const struct call *c = &calls[i];
        if (c->what == SPRITE) {
            uint32_t e = c->entry;
            int rank = rank_of(e);
            add_outs(rank, e, c->x);
            add_sprite(mem32(e + 0x1E), (int)mem32(e + 0x12) - c->x, (int)mem32(e + 0x16),
                       (int)mem32(e + 0x1A), (int)mem32(e + 6), (int)mem32(e + 2), M[e + 1], 0, rank == RANK_BARS, maker_of(e));
        } else {
            add_outs(c->what == BACK ? RANK_BACK : c->n == 2 ? RANK_LAYER2 : RANK_LAYER1, 0, camera);
            if ((t = add_item(c->what))) {
                t->n = c->n;
                t->x = c->x;
                t->y = c->y;
                if (art_now)
                    layer_art(t);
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
        if (wide_art)
            screen_finish(cells_were);
        return;
    }
    screen_known = screen.count = 0;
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

    out_maker[out_count] = maker_count < 512 ? maker_count + 1 : 0;
    if (maker_count < 512) {
        struct maker *m = &makers[maker_count++];
        m->entry = arg(4);
        m->object = obj;
        m->type = mem32(obj);
        m->x = (int)mem32(obj + 0x25);
        m->y = (int)mem32(obj + 0x31);
        m->hurt = M[obj + 0x1B] & 0x20;
        m->data = in_game(frame, 0x58) ? mem32(frame + 0x54) : 0;
        m->width8 = m->data ? (int)mem32(frame + 0x48) : 0;
        m->height = m->data ? (int)mem32(frame + 0x50) : 0;
        m->common = frame >= FX_FRAMES && frame < FX_FRAMES + 100 * 0x58;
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
        count = out_count = piece_count = 0;
        memset(calls, 0, sizeof calls);         /* states are to be the same for the same moment */
        memset(outs, 0, sizeof outs);
        return;
    }
    if (address == SPRITE_SETUP) {
        setup();
        return;
    }
    note_piece(address);
    if (address == PICTURE_UNPACK || address == PICTURE_UNPACK_2 || address == PICTURE_DRAW || address == SCREEN_FILL)
        return;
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

int wide_ready(void)
{
    static uint8_t index[320 * 200];

    if (!is_on)
        return 1;
    vga_indexes(index);
    return made_shown && ours(index);
}

int wide_indexes(uint8_t *out, int side, int *left, int *right, int active[2], uint8_t *bright)
{
    static uint8_t index[320 * 200];
    int w = 320 + 2 * side, x, y, shown = is_on && made_shown && !machine_in_menu(), past = WIDE_SIDE - side, again;

    vga_indexes(index);
    screen_on = is_on && wide_art && !made_shown && screen.count &&
                (!memcmp(index, screen_was[screen_is], 64000) || !memcmp(index, screen_was[!screen_is], 64000));
    if (bright)
        memset(bright, 0, (size_t)w * 200);
    wide_part = 1;
    again = shown && (wide_smooth || wide_hud || wide_art) && ours(index);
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
    return screen_on ? 3 : shown + again;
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
        screen.count = screen_known = screen_on = piece_count = 0;
        memset(out_maker, 0, sizeof out_maker);
        if ((unsigned)count > 512 || (unsigned)out_count > 512)
            count = out_count = 0;
        if (is_on != WIDE_PLAY)                 /* saved in the Wide mode, but it's off now */
            view_left = view_right = view_was_left = view_was_right = 0;
        cells_set();
    }
}
