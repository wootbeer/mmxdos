/* The visual effects. visual_note looks at the game's memory at each finished picture for what has
 * changed; visual_draw draws over the picture. Nothing is written to the game. */
#include "machine.h"
#include "visual.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PLAYER    0x2AFE67u
#define SHOTS     0x2AFAACu         /* X's five */
#define OBJECTS   0x29F266u         /* the enemies, and the pickups */
#define EFFECTS   0x29D418u         /* explosions, debris, the enemies' shots: 32 */
#define EFFECT_TYPES 0x08346Au      /* the routine of each of their types */
#define OBJECT_COUNT 0x29F00Cu
#define OBJECT_TYPES 0x082E8Eu      /* the routine of each type */
#define SIZE      0xBFu
#define MANY      350                 /* all there is room for */
enum { TYPE = 0, STATE = 0x19, HITS = 0x15, FLAGS = 0x1B, LEFT = 0x21, X = 0x25, RIGHT = 0x29, TOP = 0x2D, Y = 0x31, BOTTOM = 0x35,
       FACING = 0x7F };
#define IN_USE    0x40
#define HURT      0x20
#define ON_SCREEN 0x80
#define EXPLOSION   0x023226u       /* the routines of the types that are explosions */
#define EXPLOSION_2 0x024D28u
#define BURST       0x024F3Eu
#define ENEMIES   0x030000u         /* the enemies' routines are past here, the effects' before */
#define CAMERA_X  0x29F214u
#define CAMERA_Y  0x29F204u
#define SHAKE_X   0x29EF80u
#define STATUS    0x2AFEE7u         /* X's: 0x40 the buster is charging, 0x80 it's full */
#define CHARGE    0x29F1BCu
#define GAME_FLAGS 0x29F1B8u
#define STAGE     0x29F1F4u
#define FRAMES_RUN 0x29EF8Cu
#define SOLID     0x20F1u
#define SLOPE_HEIGHTS 0x138A15u     /* seven slopes: where each has its 16 heights */
#define WIDEST    448
#define LAYER_TABLE  0x1376AF
#define LAYER_SIZE   0x0C
#define LAYER_ROWS   0x10
#define LAYER_BLOCKS 0x08
#define LAYER_ATTR_A 0x1C
#define LAYER_ATTR_B 0x20

int visual[VISUALS];
float visual_part = 1;

struct light { float x, y, dx, dy, r, colour[3]; };       /* dx, dy: to where it was a picture ago */
static struct light lights[MANY];               /* in the picture shown: the stage's pixels */
static int many_lights;
static struct { float x, y, dx, wide, dark; } shadow[64];
static int shadows, camera_x, camera_y, shaken;
static struct { float x, y, vx, vy, left, all, colour[3]; } spark[400];
static struct { float x, y, age, size; int on; } blast[24];
static float red, shaking, rumble, muzzle, muzzle_x, muzzle_y, muzzle_colour[3];

static struct { int on, x, y; } boom_was[32];
static struct { uint8_t used, alive, hurt; int x, top, hits, most, type; float dx, bar; } was[MANY];
static uint8_t shot_was[5];
static int shot_x[5], shot_y[5], camera_dx, camera_dy, shaken_was, player_x, player_y;
static int shades_known;            /* the shadows were noted too */
static int known, hits_was, flags_was, stage_was;
static uint32_t frames_was;
static int cleared;

static const float weapons[10][3] = {           /* the light of each weapon's shots */
    { 1, 0.85f, 0.4f }, { 1, 0.5f, 0.3f }, { 0.4f, 1, 0.4f }, { 0.4f, 0.8f, 1 }, { 1, 0.5f, 0.15f },
    { 0.8f, 0.5f, 1 }, { 1, 0.95f, 0.5f }, { 1, 0.55f, 0.8f }, { 0.55f, 0.85f, 1 }, { 0.4f, 0.75f, 1 },
};
static const float charges[4][3] = { { 1, 0.85f, 0.4f }, { 0.5f, 1, 0.6f }, { 0.4f, 0.7f, 1 }, { 1, 0.6f, 0.9f } };

int visual_on(void)
{
    int i;

    for (i = 0; i < VISUALS; i++)
        if (visual[i])
            return 1;
    return 0;
}

int visual_ready(void) { return !visual_on() || (known && (shades_known || !visual[VISUAL_SHADOWS])); }

void visual_forget(void)
{
    known = many_lights = shadows = shaken = 0;
    memset(spark, 0, sizeof spark);
    memset(blast, 0, sizeof blast);
    red = shaking = rumble = muzzle = 0;
}

static int word(uint32_t a) { return (int16_t)(M[a] | M[a + 1] << 8); }
static int32_t whole(uint32_t a) { return (int32_t)mem32(a); }

static float chance(void)           /* its own: the game's isn't to be touched */
{
    static uint32_t seed = 0x9E3779B9u;

    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return (float)(seed >> 8) / 16777216.0f;
}

/* ---------------------------------------------------------------- what the picture shows */

static void sparks(float x, float y, int n, float speed, const float colour[3])
{
    int i = 0, k;

    for (; n > 0; n--) {
        float way = chance() * 6.2831853f, v = speed * (0.3f + 0.7f * chance());
        while (i < 400 && spark[i].left > 0)
            i++;
        if (i == 400)
            return;
        spark[i].x = x;
        spark[i].y = y;
        spark[i].vx = cosf(way) * v;
        spark[i].vy = sinf(way) * v - speed * 0.3f;
        spark[i].left = spark[i].all = 0.25f + 0.35f * chance();
        for (k = 0; k < 3; k++)
            spark[i].colour[k] = colour[k];
    }
}

static void blow(float x, float y, float size)
{
    static const float hot[3] = { 1, 0.7f, 0.3f };
    int i, k = 0;

    for (i = 0; i < 24; i++) {
        if (!blast[i].on) {
            k = i;
            break;
        }
        if (blast[i].age > blast[k].age)
            k = i;
    }
    blast[k].on = 1;
    blast[k].x = x;
    blast[k].y = y;
    blast[k].age = 0;
    blast[k].size = size;
    if (visual[VISUAL_BLASTS])
        sparks(x, y, 14, 170 * size, hot);
    shaking += 1.2f * size;
    rumble += 0.25f * size;
}

/* how far back it was, if it's the same thing still */
static float back(int was_at, int is, int same) { return same && abs(was_at - is) < 40 ? (float)(was_at - is) : 0; }

static void light(float x, float y, float dx, float dy, float r, const float colour[3], float much)
{
    int i;

    if (many_lights == MANY)
        return;
    lights[many_lights].x = x;
    lights[many_lights].y = y;
    lights[many_lights].dx = dx;
    lights[many_lights].dy = dy;
    lights[many_lights].r = r;
    for (i = 0; i < 3; i++)
        lights[many_lights].colour[i] = colour[i] * much;
    many_lights++;
}

#define FAINT 0.2f                  /* the light of shots and of charging is only just to be seen */

static uint32_t at(uint32_t a) { return a < MEM_SIZE - 4 ? mem32(a) : 0; }

/* the map is solid at a pixel, or for a slope below its surface, as map_meet_slope has it; the block as map_attr_at (game/map.c), but that notes its result in the game's
 * memory */
static int solid(int x, int y)
{
    uint32_t r = at(LAYER_TABLE + 4), size = at(r + LAYER_SIZE), i, block, a, b;

    if (x < 0 || y < 0 || (uint32_t)x >= at(size) << 4 || (uint32_t)y >= at(size + 8) << 4)
        return 0;
    i = ((uint32_t)x >> 4) + at(at(r + LAYER_ROWS) + ((uint32_t)y >> 4) * 4);
    block = at(at(r + LAYER_BLOCKS) + i * 2) & 0xFFFF;
    a = at(at(r + LAYER_ATTR_A) + block) & 0xFF;
    b = at(at(r + LAYER_ATTR_B) + block) & 0xFF;
    if (a & 0x70 && !(a & 4)) {                 /* bit 3: it goes the other way */
        uint32_t heights = at(SLOPE_HEIGHTS + 4 * ((a >> 4 & 7) - 1)), across = ((uint32_t)x & 15) ^ (a & 8 ? 15 : 0);
        return heights < MEM_SIZE - 20 && (y & 15) > M[heights + across];
    }
    return ((a | b << 8) & SOLID) != 0;
}

/* the foreground, drawn over the objects, has a block at a pixel */
static int covered(int x, int y)
{
    uint32_t r = at(LAYER_TABLE + 8), size = at(r + LAYER_SIZE);

    if (x < 0 || y < 0 || (uint32_t)x >= at(size) << 4 || (uint32_t)y >= at(size + 8) << 4)
        return 0;
    return (at(at(r + LAYER_BLOCKS) + (((uint32_t)x >> 4) + at(at(r + LAYER_ROWS) + ((uint32_t)y >> 4) * 4)) * 2) & 0xFFFF) != 0;
}

/* on the first ground below, to 90 pixels */
static void shade(uint32_t obj, float dx)
{
    int x = whole(obj + X), bottom = whole(obj + BOTTOM), wide = whole(obj + RIGHT) - whole(obj + LEFT), y;

    if (shadows == 64 || wide < 6 || wide > 120)
        return;
    for (y = bottom - 6; y < bottom + 90; y++)
        if (solid(x, y)) {
            if (y == bottom - 6)                /* inside a wall */
                return;
            if (covered(x, y - 2) && covered(x, y + 2)) /* deep snow: it hides their feet */
                y -= 6;
            shadow[shadows].x = (float)x;
            shadow[shadows].dx = dx;
            shadow[shadows].y = (float)y;
            shadow[shadows].wide = (float)wide * 0.6f + 5;
            shadow[shadows++].dark = 0.55f * (1 - (y > bottom ? (float)(y - bottom) : 0) / 100);
            return;
        }
}

static void note_enemies(int fresh)
{
    int i, count = whole(OBJECT_COUNT);
    uint32_t o;

    count = count < 0 ? 0 : count > MANY ? MANY : count;
    for (i = 0; i < count; i++) {
        uint32_t type, run;
        int used, hurt, alive;
        o = OBJECTS + (uint32_t)i * SIZE;
        type = mem32(o + TYPE);
        run = type < 0x100 ? mem32(OBJECT_TYPES + 4 * type) : 0;
        used = (M[o + FLAGS] & IN_USE) != 0;
        alive = used || (M[o + FLAGS] & ON_SCREEN && run >= ENEMIES);   /* the large ones see to their hits themselves */
        hurt = alive && M[o + FLAGS] & HURT;
        if (!fresh && hurt && !was[i].hurt && visual[VISUAL_SPARKS]) {
            static const float metal[3] = { 1, 0.95f, 0.7f };
            sparks((float)whole(o + X), (float)whole(o + Y), 7, 130, metal);
        }
        if (used && M[o + FLAGS] & ON_SCREEN && run >= ENEMIES && visual[VISUAL_SHADOWS])
            shade(o, back(was[i].x, whole(o + X), !fresh && was[i].used));
        if (!alive || fresh || !was[i].alive || was[i].type != (int)type || word(o + HITS) > was[i].hits) {
            was[i].most = alive ? word(o + HITS) : 0;       /* a new one, or it has its energy back */
            was[i].bar = 0;
        } else if (word(o + HITS) < was[i].hits && run >= ENEMIES)
            was[i].bar = 1.6f;
        if (!(M[o + FLAGS] & ON_SCREEN) || word(o + HITS) <= 0)
            was[i].bar = 0;
        was[i].hits = word(o + HITS);
        was[i].type = (int)type;
        was[i].dx = back(was[i].x, whole(o + X), !fresh && was[i].alive);
        was[i].alive = (uint8_t)alive;
        was[i].x = whole(o + X);
        was[i].top = whole(o + TOP);
        was[i].used = (uint8_t)used;
        was[i].hurt = (uint8_t)hurt;
    }
}

static void note_explosions(int fresh)
{
    int i;
    uint32_t o;

    for (i = 0; i < 32; i++) {
        uint32_t type, run;
        int boom, x, y;
        o = EFFECTS + (uint32_t)i * SIZE;
        type = mem32(o + TYPE);
        run = type < 0x60 ? mem32(EFFECT_TYPES + 4 * type) : 0;
        boom = M[o + FLAGS] & IN_USE && (run == EXPLOSION || run == EXPLOSION_2 || run == BURST);
        x = whole(o + X);
        y = whole(o + Y);
        if (!fresh && boom && (!boom_was[i].on || abs(x - boom_was[i].x) + abs(y - boom_was[i].y) > 16))
            blow((float)x, (float)y, run == BURST ? 0.6f : 1);
        boom_was[i].on = boom;
        boom_was[i].x = x;
        boom_was[i].y = y;
    }
}

static void note_shots(int fresh)
{
    int i;
    uint32_t o;

    for (i = 0; i < 5; i++) {
        int kind, used, level;
        o = SHOTS + (uint32_t)i * SIZE;
        used = (M[o + FLAGS] & IN_USE) != 0;
        kind = whole(o + TYPE);
        level = kind & 3;
        kind >>= 2;
        if (used && kind >= 0 && kind < 10 && !covered(whole(o + X), whole(o + Y))) {
            const float *c = kind ? weapons[kind] : charges[level];
            light((float)whole(o + X), (float)whole(o + Y), back(shot_x[i], whole(o + X), !fresh && shot_was[i]),
                  back(shot_y[i], whole(o + Y), !fresh && shot_was[i]), 34 + 14.0f * (float)level, c, 0.55f + 0.2f * (float)level);
            if (!fresh && !shot_was[i]) {
                muzzle = 1;
                muzzle_x = (float)whole(o + X);
                muzzle_y = (float)whole(o + Y);
                memcpy(muzzle_colour, c, sizeof muzzle_colour);
                if (level > 1)
                    rumble += 0.3f;
            }
        }
        shot_was[i] = (uint8_t)used;
        shot_x[i] = whole(o + X);
        shot_y[i] = whole(o + Y);
    }
}

void visual_note(void)
{
    int i, hits, flags, stage, fresh;
    uint32_t frames;

    if (!visual_on())
        return;
    hits = word(PLAYER + HITS);
    flags = whole(GAME_FLAGS);
    stage = whole(STAGE);
    frames = mem32(FRAMES_RUN);
    if (stage != stage_was || frames < frames_was || frames > frames_was + 60)     /* a stage's start */
        visual_forget();
    fresh = !known;
    many_lights = shadows = 0;
    camera_dx = (int)back(camera_x, whole(CAMERA_X), !fresh);
    camera_dy = (int)back(camera_y, whole(CAMERA_Y), !fresh);
    camera_x = whole(CAMERA_X);
    camera_y = whole(CAMERA_Y);
    shaken_was = shaken;
    shaken = whole(SHAKE_X);
    note_enemies(fresh);
    note_explosions(fresh);
    note_shots(fresh);
    i = whole(CHARGE);
    if (M[STATUS] & 0x40 && i >= 1 && i <= 3)   /* the buster charging */
        light((float)whole(PLAYER + X), (float)whole(PLAYER + Y), back(player_x, whole(PLAYER + X), !fresh),
              back(player_y, whole(PLAYER + Y), !fresh), 34 + 12.0f * (float)i, charges[i],
              0.35f + 0.15f * (float)i);
    if (whole(PLAYER) >= 3 && whole(PLAYER) != 8 && visual[VISUAL_SHADOWS])
        shade(PLAYER, back(player_x, whole(PLAYER + X), !fresh));
    player_x = whole(PLAYER + X);
    player_y = whole(PLAYER + Y);
    if (!fresh && hits < hits_was) {
        red = 1;
        shaking += 3.5f;
        rumble += 0.7f;
    }
    if (!fresh && flags & 0x20 && !(flags_was & 0x20)) {    /* the boss is beaten */
        shaking += 7;
        rumble += 1;
    }
    hits_was = hits;
    flags_was = flags;
    stage_was = stage;
    frames_was = frames;
    shades_known = visual[VISUAL_SHADOWS];
    known = 1;
}

/* ---------------------------------------------------------------- drawing */

static int near(int w, float x, float y) { return x > -200 && x < (float)w + 200 && y > -200 && y < 400; }

static float glow[200][WIDEST][3];

static void add_light(int w, float x, float y, float r, const float colour[3], float much)
{
    int i, j, k, x0 = (int)(x - r), x1 = (int)(x + r), y0 = (int)(y - r), y1 = (int)(y + r);

    if (r < 1 || much <= 0 || !near(w, x, y))
        return;
    x0 = x0 < 0 ? 0 : x0;
    y0 = y0 < 0 ? 0 : y0;
    x1 = x1 >= w ? w - 1 : x1;
    y1 = y1 > 199 ? 199 : y1;
    for (j = y0; j <= y1; j++)
        for (i = x0; i <= x1; i++) {
            float d = (((float)i - x) * ((float)i - x) + ((float)j - y) * ((float)j - y)) / (r * r);
            if (d < 1)
                for (k = 0, d = (1 - d) * (1 - d) * much; k < 3; k++)
                    glow[j][i][k] += colour[k] * d;
        }
}

static uint32_t mixed(uint32_t c, const float add[3], float times)
{
    uint32_t all = 0xFF;
    int k;

    for (k = 0; k < 3; k++) {
        float v = (float)(c >> (16 - 8 * k) & 0xFF) * times + add[k];
        all = all << 8 | (uint32_t)(v < 0 ? 0 : v > 255 ? 255 : v);
    }
    return all;
}

/* what's bright runs over a little: a quarter of the size, blurred twice, and added */
static void bloom(uint32_t *picture, int w, float much)
{
    static float small[2][52][WIDEST / 4 + 2][3];
    int sw = w / 4, i, j, k, n, turn;
    float all = 0;

    for (j = 0; j < 50; j++)
        for (i = 0; i < sw; i++) {
            float sum[3] = { 0, 0, 0 };
            for (n = 0; n < 16; n++) {
                uint32_t c = picture[(j * 4 + n / 4) * w + i * 4 + n % 4];
                int r = c >> 16 & 0xFF, g = c >> 8 & 0xFF, b = c & 0xFF, most = r > g ? r : g;
                float over = ((float)(most > b ? most : b) - 165) / 90;
                if (over > 0) {
                    sum[0] += (float)r * over;
                    sum[1] += (float)g * over;
                    sum[2] += (float)b * over;
                }
            }
            for (k = 0; k < 3; k++)
                all += small[0][j][i][k] = sum[k] / 16;
        }
    all /= (float)(sw * 50 * 3);                /* a bright scene isn't to go white */
    much /= 1 + all / 9;
    for (turn = 0; turn < 4; turn++)            /* along, down, along, down */
        for (j = 0; j < 50; j++)
            for (i = 0; i < sw; i++)
                for (k = 0; k < 3; k++) {
                    float sum = 0;
                    for (n = -2; n <= 2; n++) {
                        int x = turn & 1 ? i : i + n, y = turn & 1 ? j + n : j;
                        if (x >= 0 && x < sw && y >= 0 && y < 50)
                            sum += small[turn & 1][y][x][k];
                    }
                    small[!(turn & 1)][j][i][k] = sum / 5;
                }
    for (j = 0; j < 200; j++)
        for (i = 0; i < w; i++) {
            float x = ((float)i - 1.5f) / 4, y = ((float)j - 1.5f) / 4, add[3];
            int x0, y0, x1, y1;
            x = x < 0 ? 0 : x > (float)(sw - 1) ? (float)(sw - 1) : x;
            y = y < 0 ? 0 : y > 49 ? 49 : y;
            x0 = (int)x;
            y0 = (int)y;
            x1 = x0 + 1 < sw ? x0 + 1 : x0;
            y1 = y0 + 1 < 50 ? y0 + 1 : y0;
            x -= (float)x0;
            y -= (float)y0;
            for (k = 0; k < 3; k++)
                add[k] = much * ((small[0][y0][x0][k] * (1 - x) + small[0][y0][x1][k] * x) * (1 - y) +
                                 (small[0][y1][x0][k] * (1 - x) + small[0][y1][x1][k] * x) * y);
            if (add[0] + add[1] + add[2] > 1)
                picture[j * w + i] = mixed(picture[j * w + i], add, 1);
        }
}

static int move_x, move_y;

void visual_move(uint32_t *picture, int w, int h, int times)
{
    static uint32_t *from;
    static size_t size;
    size_t n = (size_t)w * (size_t)h;
    int i, j, dx = move_x * times, dy = move_y * times;

    if (!dx && !dy)
        return;
    if (size < n) {
        free(from);
        from = malloc((size = n) * 4);
    }
    if (!from) {
        size = 0;
        return;
    }
    memcpy(from, picture, n * 4);
    for (j = 0; j < h; j++) {
        int y = j - dy < 0 ? 0 : j - dy >= h ? h - 1 : j - dy;
        for (i = 0; i < w; i++) {
            int x = i - dx;
            picture[j * w + i] = from[y * w + (x < 0 ? 0 : x >= w ? w - 1 : x)];
        }
    }
}

/* a ring growing out of each explosion, and its light */
static void blasts(int w, float ox, float oy, float seconds)
{
    static const float fire[3] = { 1, 0.6f, 0.25f }, white[3] = { 1, 0.9f, 0.7f };
    int i, n, k;

    for (i = 0; i < 24; i++) {
        float a, x = blast[i].x + ox, y = blast[i].y + oy, calm = visual[VISUAL_CALM_FLASHES] ? 0.4f : 1;
        if (!blast[i].on)
            continue;
        a = blast[i].age / 0.45f;
        if (a >= 1) {
            blast[i].on = 0;
            continue;
        }
        if (visual[VISUAL_LIGHT] || visual[VISUAL_BLASTS])
            add_light(w, x, y, 75 * blast[i].size * (0.6f + a * 0.4f), fire, 0.3f * (1 - a) * calm);
        if (visual[VISUAL_BLASTS] && near(w, x, y)) {
            float r = (8 + 42 * sqrtf(a)) * blast[i].size;
            add_light(w, x, y, 26 * blast[i].size * (1 - a * 0.5f), white, 0.6f * (1 - a) * (1 - a) * calm);
            for (n = 0; n < 200; n++) {
                int px = (int)(x + cosf((float)n * 0.031416f) * r), py = (int)(y + sinf((float)n * 0.031416f) * r);
                if (px >= 0 && px < w && py >= 0 && py < 200)
                    for (k = 0; k < 3; k++)
                        glow[py][px][k] += white[k] * 0.6f * (1 - a) * (1 - a) * calm;
            }
        }
        blast[i].age += seconds;
    }
}

static void shadows_draw(uint32_t *picture, int w, float ox, float oy)
{
    static const float none[3] = { 0, 0, 0 };
    int n, i, j;

    for (n = 0; n < shadows; n++) {
        if (!near(w, shadow[n].x + ox, shadow[n].y + oy))
            continue;
        for (j = -1; j <= 4; j++)
            for (i = (int)-shadow[n].wide; i <= (int)shadow[n].wide; i++) {
                int x = (int)floorf(shadow[n].x + shadow[n].dx * (1 - visual_part) + ox + 0.5f) + i, y = (int)(shadow[n].y + oy) + j;
                float d = (float)(i * i) / (shadow[n].wide * shadow[n].wide) + (float)((j - 1) * (j - 1)) / 12;
                if (d < 1 && x >= 0 && x < w && y >= 0 && y < 200)
                    picture[y * w + x] = mixed(picture[y * w + x], none, 1 - shadow[n].dark * (1 - d * d));
            }
    }
}

static void sparks_draw(uint32_t *picture, int w, float ox, float oy, float seconds)
{
    int i, k, n;

    for (i = 0; i < 400; i++) {
        float add[3], a = spark[i].left / (spark[i].all > 0 ? spark[i].all : 1);
        if (spark[i].left <= 0)
            continue;
        if (!near(w, spark[i].x + ox, spark[i].y + oy)) {
            spark[i].left = 0;
            continue;
        }
        for (n = 0; n < 3; n++) {               /* it draws a short line */
            int x = (int)(spark[i].x + ox - spark[i].vx * 0.007f * (float)n);
            int y = (int)(spark[i].y + oy - spark[i].vy * 0.007f * (float)n);
            for (k = 0; k < 3; k++)
                add[k] = spark[i].colour[k] * 255 * a / (float)(n + 1);
            if (x >= 0 && x < w && y >= 0 && y < 200)
                picture[y * w + x] = mixed(picture[y * w + x], add, 1);
        }
        spark[i].x += spark[i].vx * seconds;
        spark[i].y += spark[i].vy * seconds;
        spark[i].vy += 380 * seconds;
        spark[i].left -= seconds;
    }
}

/* what's left of the energy of those hit just now, over their heads */
static void bars_draw(uint32_t *picture, int w, float ox, float oy, float seconds)
{
    int n, i, j;

    for (n = 0; n < MANY; n++) {
        int x, y, wide = 18, full;
        if (was[n].bar <= 0 || was[n].most <= 1)
            continue;
        was[n].bar -= seconds;
        x = (int)floorf((float)was[n].x + was[n].dx * (1 - visual_part) + ox + 0.5f) - wide / 2;
        y = (int)((float)was[n].top + oy) - 7;
        y = y < 2 ? 2 : y;
        full = (was[n].hits * (wide - 2) + was[n].most - 1) / was[n].most;
        for (j = 0; j < 4; j++)
            for (i = 0; i < wide; i++) {
                uint32_t c = 0xFF101828u;
                if (j && j < 3 && i && i <= full)
                    c = was[n].hits * 3 <= was[n].most ? 0xFFF05040u : j == 1 ? 0xFFFFE890u : 0xFFF0B030u;
                if (x + i >= 0 && x + i < w && y + j < 200)
                    picture[(y + j) * w + x + i] = c;
            }
    }
}

void visual_draw(uint32_t *picture, int w, int side, int playing, float seconds)
{
    float ago = 1 - visual_part, shook = (float)shaken + (float)(shaken_was - shaken) * ago;
    float ox = (float)(side - camera_x) - (float)camera_dx * ago - shook, oy = (float)-camera_y - (float)camera_dy * ago,
          calm = visual[VISUAL_CALM_FLASHES] ? 0.4f : 1;
    int i, j, k, dx = 0, dy = 0, lit;

    move_x = move_y = 0;
    if (!visual_on() && known)                  /* it would be of long ago when one is switched on */
        visual_forget();
    if (!visual_on() || w > WIDEST)
        return;
    if (playing && known) {
        cleared = 0;
        if (visual[VISUAL_SHADOWS])
            shadows_draw(picture, w, ox, oy);
        memset(glow, 0, sizeof glow);
        lit = visual[VISUAL_LIGHT] || visual[VISUAL_MUZZLE] || visual[VISUAL_BLASTS];
        for (i = 0; i < many_lights && visual[VISUAL_LIGHT]; i++)
            add_light(w, lights[i].x + lights[i].dx * ago + ox, lights[i].y + lights[i].dy * ago + oy, lights[i].r, lights[i].colour, FAINT);
        if (visual[VISUAL_MUZZLE] && muzzle > 0) {
            static const float white[3] = { 1, 1, 1 };
            add_light(w, muzzle_x + ox, muzzle_y + oy, 34, muzzle_colour, 0.2f * muzzle * calm);
            add_light(w, muzzle_x + ox, muzzle_y + oy, 11, white, 0.35f * muzzle * calm);
        }
        blasts(w, ox, oy, seconds);
        for (j = 0; j < 200 && lit; j++)        /* light makes what's there brighter, and shows a bit itself */
            for (i = 0; i < w; i++) {
                float *g = glow[j][i], add[3];
                uint32_t c = picture[j * w + i];
                if (g[0] + g[1] + g[2] < 0.01f)
                    continue;
                for (k = 0; k < 3; k++)
                    add[k] = g[k] * (26 + 0.9f * (float)(c >> (16 - 8 * k) & 0xFF));
                picture[j * w + i] = mixed(c, add, 1);
            }
        sparks_draw(picture, w, ox, oy, seconds);
        if (visual[VISUAL_BARS])
            bars_draw(picture, w, ox, oy, seconds);
        if (visual[VISUAL_CALM_MOTION])
            dx = (int)lroundf(shook);                        /* the game's own shake, taken back */
        else if (visual[VISUAL_SHAKE] && shaking > 0.3f && seconds > 0) {
            float most = shaking > 5 ? 5 : shaking;
            most *= visual[VISUAL_SHAKE] == 1 ? 0.6f : 1.2f;
            dx = (int)lroundf((chance() * 2 - 1) * most);
            dy = (int)lroundf((chance() * 2 - 1) * most * 0.7f);
        }
    } else if (!cleared) {                      /* a menu, or between the stages */
        visual_forget();
        cleared = 1;
    }
    if (visual[VISUAL_BLOOM])
        bloom(picture, w, visual[VISUAL_BLOOM] == 1 ? 0.45f : 0.9f);
    if (playing && visual[VISUAL_FLASH] && red > 0.02f)
        for (j = 0; j < 200; j++)
            for (i = 0; i < w; i++) {           /* the more, the nearer the edges */
                float x = ((float)i * 2 / (float)w - 1), y = ((float)j / 100 - 1), add[3] = { 0, 0, 0 };
                float much = red * calm * (0.18f + 0.4f * (x * x + y * y) / 2);
                add[0] = 230 * much;
                picture[j * w + i] = mixed(picture[j * w + i], add, 1 - much);
            }
    move_x = dx;
    move_y = dy;
    red -= red * seconds * 7;
    muzzle -= seconds * 11;
    shaking -= (shaking * 5 + 1) * seconds;
    muzzle = muzzle < 0 ? 0 : muzzle;
    shaking = shaking < 0 ? 0 : shaking > 9 ? 9 : shaking;
}

float visual_rumble(void)
{
    float r = visual[VISUAL_RUMBLE] ? rumble : 0;

    rumble = 0;
    return r > 1 ? 1 : r;
}

void visual_calm(uint32_t *colour, float seconds)
{
    static float now_shown[256][3];
    float part = seconds * 6 > 1 ? 1 : seconds * 6;
    int i, k;

    for (i = 0; i < 256; i++) {
        uint32_t c = 0xFF;
        for (k = 0; k < 3; k++) {
            float to = (float)(colour[i] >> (16 - 8 * k) & 0xFF), *at = &now_shown[i][k];
            *at = visual[VISUAL_CALM_FLASHES] ? *at + (to - *at) * part : to;
            c = c << 8 | (uint32_t)(*at + 0.5f);
        }
        if (visual[VISUAL_CALM_FLASHES])
            colour[i] = c;
    }
}
