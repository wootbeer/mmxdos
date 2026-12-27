#include "touch.h"
#include "menu.h"
#include "settings.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define FINGERS 10
#define DISC 128
#define LEAST 40                    /* milliseconds a tap is held: the game looks 35 times a second */

static float distance(float x, float y) { return sqrtf(x * x + y * y); }     /* hypotf asks for a newer glibc */

static struct { SDL_FingerID id; float x, y; int down, lifted; uint32_t since; } finger[FINGERS];
static const struct { const char *text, *in_menu; } names[TOUCHES] = {
    { "FIRE", "OK" }, { "JUMP", 0 }, { "DASH", 0 }, { "WEAPON", 0 }, { "STATUS", "BACK" },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { "MENU", "MENU" },
};

static int spot(int i) { return i == TOUCH_MENU ? PLACE_MENU : i >= TOUCH_UP ? PLACE_PAD : PLACE_FIRE + i; }

static float inside(float at, float r, float end) { return at < r ? r : at > end - r ? end - r : at; }

/* the middle and radius of a button, or of the pad (TOUCH_UP), in the window's pixels */
static void place(int i, int w, int h, int size, float *x, float *y, float *r)
{
    float least = (float)(w < h ? w : h) / 100, u = least * (float)size / 100;  /* a hundredth of the height */
    float right = (float)w, low = (float)h;
    int v;

    switch (i) {
    case TOUCH_FIRE:   *x = right - 34 * u; *y = low - 17 * u; *r = 11 * u; break;
    case TOUCH_JUMP:   *x = right - 14 * u; *y = low - 27 * u; *r = 11 * u; break;
    case TOUCH_DASH:   *x = right - 36 * u; *y = low - 41 * u; *r = 9 * u; break;
    case TOUCH_WEAPON: *x = right - 15 * u; *y = low - 50 * u; *r = 8 * u; break;
    case TOUCH_STATUS: *x = right - 11 * u; *y = 17 * u; *r = 7 * u; break;
    case TOUCH_MENU:   *x = right - 28 * u; *y = 11 * u; *r = 6 * u; break;
    default:           *x = 27 * u; *y = low - 27 * u; *r = 21 * u;
    }
    if ((v = SET(spot(i)))) {                   /* moved: all of it stays in the window */
        *r *= (float)PLACED_SIZE(v) / 100;
        *r = *r > 45 * least ? 45 * least : *r;
        *x = inside((float)PLACED_X(v) / 1000 * right, *r, right);
        *y = inside((float)PLACED_Y(v) / 1000 * low, *r, low);
    }
}

static int shown(int i, int menu)
{
    return i < TOUCH_UP || i == TOUCH_MENU ? (menu ? names[i].in_menu : names[i].text) != 0 : i == TOUCH_UP;
}

void touch_finger(SDL_FingerID id, float x, float y, int down)
{
    int i, k = -1;

    for (i = 0; i < FINGERS; i++)
        if (finger[i].down && !finger[i].lifted && finger[i].id == id)
            k = i;
    for (i = 0; k < 0 && down && i < FINGERS; i++)
        if (!finger[i].down)
            k = i;
    if (k < 0)
        return;
    finger[k].id = id;
    finger[k].x = x;
    finger[k].y = y;
    if (!finger[k].down)
        finger[k].since = SDL_GetTicks();
    finger[k].down = 1;
    finger[k].lifted = !down;                   /* let go when it has been seen */
}

static int dragged = -1;            /* the button a finger moves */

void touch_let_go(void)
{
    memset(finger, 0, sizeof finger);
    dragged = -1;
}

unsigned touch_held(int w, int h, int size, int menu)
{
    unsigned held = 0;
    int i, k;

    for (k = 0; k < FINGERS; k++) {
        float fx = finger[k].x * (float)w, fy = finger[k].y * (float)h, x, y, r, d, nearest = 1.35f;
        int at = -1;
        if (!finger[k].down)
            continue;
        if (finger[k].lifted && SDL_GetTicks() - finger[k].since >= LEAST)
            finger[k].down = 0;                 /* this once more */
        for (i = 0; i < TOUCHES; i++) {         /* the nearest, and a little beside it will do */
            if (!shown(i, menu))
                continue;
            place(i, w, h, size, &x, &y, &r);
            d = distance(fx - x, fy - y) / r;
            if (d < nearest) {
                nearest = d;
                at = i;
            }
        }
        if (at == TOUCH_UP) {                   /* eight ways round the middle; up and down take more */
            place(at, w, h, size, &x, &y, &r);
            fx = (fx - x) / r;
            fy = (fy - y) / r;
            d = distance(fx, fy);
            if (d < 0.2f)
                continue;
            if (fabsf(fx) > 0.38f * d)
                held |= 1u << (fx < 0 ? TOUCH_LEFT : TOUCH_RIGHT);
            if (fabsf(fy) > 0.5f * d)
                held |= 1u << (fy < 0 ? TOUCH_UP : TOUCH_DOWN);
        } else if (at >= 0)
            held |= 1u << at;
    }
    return held;
}

/* ---------------------------------------------------------------- drawing */

static SDL_Texture *disc, *ring;
static SDL_Renderer *of;

static SDL_Texture *round_one(SDL_Renderer *r, float hole)
{
    static uint32_t p[DISC * DISC];
    SDL_Texture *t;
    int i, j;

    for (j = 0; j < DISC; j++)
        for (i = 0; i < DISC; i++) {
            float d = distance((float)i - DISC / 2 + 0.5f, (float)j - DISC / 2 + 0.5f), a = DISC / 2 - 1 - d;
            if (hole > 0 && d - hole * DISC / 2 < a)
                a = d - hole * DISC / 2;
            a = a < 0 ? 0 : a > 1 ? 1 : a;
            p[j * DISC + i] = (uint32_t)(a * 255) << 24 | 0xFFFFFF;
        }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, DISC, DISC);
    if (t) {
        SDL_UpdateTexture(t, 0, p, DISC * 4);
        SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    }
    return t;
}

static void put(SDL_Renderer *r, SDL_Texture *t, float x, float y, float radius, uint32_t colour, int alpha)
{
    SDL_FRect to = { x - radius, y - radius, 2 * radius, 2 * radius };

    if (!t)
        return;
    SDL_SetTextureColorMod(t, (uint8_t)(colour >> 16), (uint8_t)(colour >> 8), (uint8_t)colour);
    SDL_SetTextureAlphaMod(t, (uint8_t)alpha);
    SDL_RenderCopyF(r, t, 0, &to);
}

static void write_sized(SDL_Renderer *r, const char *s, float x, float y, int size, int alpha)
{
    int n = (int)strlen(s), i, j, k, left, top;

    size = size < 1 ? 1 : size;
    left = (int)x - (6 * n - 1) * size / 2;
    top = (int)y - 7 * size / 2;
    SDL_SetRenderDrawColor(r, 255, 255, 255, (uint8_t)alpha);
    for (; *s; s++, left += 6 * size)
        for (j = 0; j < 7; j++)
            for (i = 0; i < 5; i++)
                if ((k = menu_letter(*s, j)) >> (4 - i) & 1) {
                    SDL_Rect dot = { left + i * size, top + j * size, size, size };
                    SDL_RenderFillRect(r, &dot);
                }
}

static void write_in(SDL_Renderer *r, const char *s, float x, float y, float radius, int alpha)
{
    int size = (int)(radius * 1.5f / (float)(6 * strlen(s)));

    write_sized(r, s, x, y, size > radius / 11 ? (int)(radius / 11) + 1 : size, alpha);
}

/* the renderer's textures are lost with it, or on a reset */
void touch_draw(SDL_Renderer *r, int w, int h, int size, int opacity, int menu, unsigned held)
{
    int i, alpha = 255 * opacity / 100;
    float x, y, rad;

    if (!r || of != r) {
        if (disc)
            SDL_DestroyTexture(disc);
        if (ring)
            SDL_DestroyTexture(ring);
        disc = ring = 0;
        of = r;
        if (!r)
            return;
        disc = round_one(r, 0);
        ring = round_one(r, 0.92f);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    for (i = 0; i < TOUCHES; i++) {
        int on = held >> i & 1;
        if (!shown(i, menu))
            continue;
        place(i, w, h, size, &x, &y, &rad);
        put(r, disc, x, y, rad, on ? 0x4A7CD0 : 0x0A1230, on ? alpha : alpha * 6 / 10);
        put(r, ring, x, y, rad, 0xC0D4FF, alpha);
        if (i == TOUCH_UP) {                    /* four knobs, lit by what's held */
            static const int8_t ways[4][2] = { { 0, -1 }, { 0, 1 }, { -1, 0 }, { 1, 0 } };
            int k;
            for (k = 0; k < 4; k++)
                put(r, disc, x + (float)ways[k][0] * rad * 0.66f, y + (float)ways[k][1] * rad * 0.66f, rad * 0.2f,
                    held >> (TOUCH_UP + k) & 1 ? 0xFFFFFF : 0x7890C0, alpha);
        } else
            write_in(r, menu ? names[i].in_menu : names[i].text, x, y, rad, alpha);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

/* ---------------------------------------------------------------- moving them */

enum { SMALLER, LARGER, RESET, DONE, TOOLS };
int touch_moving;
static int chosen, moved, sure, tools_at = 50;  /* the tools' height, in hundredths */
static SDL_FingerID mover;
static float from_x, from_y, off_x, off_y;      /* where the finger came down; from it to the button's middle */

static void tool_place(int i, int w, int h, float *x, float *y, float *r)
{
    float u = (float)(w < h ? w : h) / 100;

    *x = (float)w / 2 + (float)(18 * i - 27) * u;
    *y = (float)h * (float)tools_at / 100;
    *r = 8 * u;
}

/* The tools go where they cover the least of the buttons */
static void tools_aside(int w, int h)
{
    static const int heights[] = { 50, 28, 72 };
    float least = -1, x, y, r, tx, ty, tr, d, over;
    int k, i, t, best = 0;

    for (k = 0; k < 3; k++) {
        tools_at = heights[k];
        for (i = 0, over = 0; i < TOUCHES; i++) {
            if (!shown(i, 0))
                continue;
            place(i, w, h, SET(TOUCH_SIZE), &x, &y, &r);
            for (t = 0; t < TOOLS; t++) {
                tool_place(t, w, h, &tx, &ty, &tr);
                d = r + tr - distance(x - tx, y - ty);
                over += d > 0 ? d : 0;
            }
        }
        if (least < 0 || over < least) {
            least = over;
            best = k;
        }
    }
    tools_at = heights[best];
}

void touch_move_start(void)
{
    touch_let_go();
    touch_moving = 1;
    chosen = TOUCH_JUMP;
    sure = tools_at = 0;                        /* 0: to be found, once the window's size is known */
}

static void put_at(int i, float x, float y, int size, int w, int h)
{
    int px = (int)(x * 1000 / (float)w + 0.5f), py = (int)(y * 1000 / (float)h + 0.5f);

    px = px < 0 ? 0 : px > 1000 ? 1000 : px;
    py = py < 0 ? 0 : py > 1000 ? 1000 : py;
    settings_change(spot(i), PLACED(px, py, size));
}

static int own_size(int i) { return SET(spot(i)) ? PLACED_SIZE(SET(spot(i))) : 100; }

static void use_tool(int t, int w, int h)
{
    float x, y, r;
    int i, size;

    if (t == DONE)
        touch_moving = 0;
    else if (t == RESET && !sure) {
        sure = 1;
        return;
    } else if (t == RESET)
        for (i = PLACE_FIRE; i <= PLACE_MENU; i++)
            settings_change(i, 0);
    else {
        place(chosen, w, h, SET(TOUCH_SIZE), &x, &y, &r);
        size = own_size(chosen) + (t == LARGER ? 10 : -10);
        put_at(chosen, x, y, size < LEAST_SIZE ? LEAST_SIZE : size > MOST_SIZE ? MOST_SIZE : size, w, h);
    }
    sure = 0;
}

void touch_move(SDL_FingerID id, float fx, float fy, uint32_t type, int w, int h)
{
    float x, y, r, d, nearest = 1.35f;
    int i;

    fx *= (float)w;
    fy *= (float)h;
    if (type == SDL_FINGERDOWN && dragged < 0) {
        for (i = 0; i < TOOLS; i++) {
            tool_place(i, w, h, &x, &y, &r);
            if (distance(fx - x, fy - y) < r * 1.1f) {
                use_tool(i, w, h);
                return;
            }
        }
        sure = 0;
        for (i = 0; i < TOUCHES; i++) {
            if (!shown(i, 0))
                continue;
            place(i, w, h, SET(TOUCH_SIZE), &x, &y, &r);
            d = distance(fx - x, fy - y) / r;
            if (d < nearest) {
                nearest = d;
                dragged = chosen = i;
                off_x = x - fx;
                off_y = y - fy;
            }
        }
        from_x = fx;
        from_y = fy;
        mover = id;
        moved = 0;
    } else if (dragged >= 0 && id == mover) {
        if (!moved && distance(fx - from_x, fy - from_y) < (float)(w < h ? w : h) * 0.015f)
            fx = -1;                            /* a tap only chooses it */
        if (fx >= 0 && type != SDL_FINGERDOWN) {
            moved = 1;
            place(dragged, w, h, SET(TOUCH_SIZE), &x, &y, &r);
            put_at(dragged, inside(fx + off_x, r, (float)w), inside(fy + off_y, r, (float)h), own_size(dragged), w, h);
        }
        if (type == SDL_FINGERUP) {
            dragged = -1;
            tools_aside(w, h);
        }
    }
}

void touch_move_draw(SDL_Renderer *r, int w, int h)
{
    static const char *const words[] = { "-", "+", "RESET", "DONE" };
    float x, y, rad, u = (float)(w < h ? w : h) / 100;
    int i, size = (int)(u * 0.45f);
    char text[40];

    if (!tools_at)
        tools_aside(w, h);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 130);
    SDL_RenderFillRect(r, 0);
    touch_draw(r, w, h, SET(TOUCH_SIZE), SET(TOUCH_SHOWN) < 60 ? 60 : SET(TOUCH_SHOWN), 0,
               chosen == TOUCH_UP ? 0 : 1u << chosen);
    place(chosen, w, h, SET(TOUCH_SIZE), &x, &y, &rad);
    put(r, ring, x, y, rad, 0xFFD040, 255);
    if (dragged >= 0 && moved)
        return;                                 /* the tools are out of the way meanwhile */
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    for (i = 0; i < TOOLS; i++) {
        tool_place(i, w, h, &x, &y, &rad);
        put(r, disc, x, y, rad, i == RESET && sure ? 0xB03020 : 0x285038, 230);
        put(r, ring, x, y, rad, 0xFFFFFF, 255);
        write_in(r, i == RESET && sure ? "SURE?" : words[i], x, y, rad, 255);
    }
    write_sized(r, "DRAG TO MOVE, TAP TO CHOOSE", (float)w / 2, y - 16 * u, size, 255);
    snprintf(text, sizeof text, "%s %d%%", chosen == TOUCH_UP ? "PAD" : names[chosen].text, own_size(chosen));
    write_sized(r, text, (float)w / 2, y + 12 * u, size, 255);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}
