/* The screen filters, without shaders: the picture is drawn large, then darkened by a mask made
 * once for the window's size. The mask has for each of the window's pixels the average of what it
 * covers, so lines stay even at any size. */
#include "filter.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- smooth */

/* How far apart two colours look: brightness counts most (0 to about 48 * 255) */
static int apart(uint32_t a, uint32_t b)
{
    int r = (int)(a >> 16 & 255) - (int)(b >> 16 & 255), g = (int)(a >> 8 & 255) - (int)(b >> 8 & 255),
        bl = (int)(a & 255) - (int)(b & 255);
    int y = 77 * r + 150 * g + 29 * bl, u = 128 * bl - 43 * r - 85 * g, v = 128 * r - 107 * g - 21 * bl;

    return (48 * abs(y) + 7 * abs(u) + 6 * abs(v)) >> 8;
}

static uint32_t between(uint32_t a, uint32_t b, int n)     /* n of 16 parts of b */
{
    uint32_t x = ((a & 0xFF00FF) * (16 - n) + (b & 0xFF00FF) * n) >> 4 & 0xFF00FF;
    uint32_t y = ((a >> 8 & 0xFF) * (16 - n) + (b >> 8 & 0xFF) * n) >> 4 & 0xFF;

    return 0xFF000000u | x | y << 8;
}

/* The idea of Hyllian's xBR: at each corner of a pixel, is there an edge across it? Then the
 * corner takes the neighbour's colour, cut along a line of 45 degrees, or a flatter or a steeper
 * one where the edge goes on that way. */
void smooth(const uint32_t *in, int w, int h, uint32_t *out)
{
    static uint8_t part[3][16];     /* how much of each 1/16 of the pixel is past the line, of 16;
                                     * 1: 45 degrees, 2: flatter */
    static int made;
    int x, y, i, j, k;

    if (!made) {
        made = 1;
        for (k = 1; k < 3; k++)
            for (i = 0; i < 16 * 16; i++) {
                double u = (i % 16 + 0.5) / 16, v = (i / 16 + 0.5) / 16;
                if (u + v > 1.5 || (k == 2 && 0.5 * u + v > 1))
                    part[k][i / 64 * 4 + i % 16 / 4]++;
            }
    }
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            uint32_t n[5][5], e, *o = out + (y * w * 4 + x) * 4;
            e = in[y * w + x];
            for (j = 0; j < 4; j++)
                for (i = 0; i < 4; i++)
                    o[j * w * 4 + i] = e;
            for (j = -1; j <= 1; j++)           /* most pixels are in a plain area */
                for (i = -1; i <= 1; i++) {
                    int a = x + i < 0 ? 0 : x + i >= w ? w - 1 : x + i, b = y + j < 0 ? 0 : y + j >= h ? h - 1 : y + j;
                    n[j + 2][i + 2] = in[b * w + a];
                }
            if (n[1][2] == e && n[3][2] == e && n[2][1] == e && n[2][3] == e)
                continue;
            for (j = -2; j <= 2; j++)
                for (i = -2; i <= 2; i++)
                    if (j == -2 || j == 2 || i == -2 || i == 2) {
                        int a = x + i < 0 ? 0 : x + i >= w ? w - 1 : x + i, b = y + j < 0 ? 0 : y + j >= h ? h - 1 : y + j;
                        n[j + 2][i + 2] = in[b * w + a];
                    }
            for (k = 0; k < 4; k++) {           /* the corners, each turned to be the lower right */
#define AT(a, b) (k == 0 ? n[2 + (b)][2 + (a)] : k == 1 ? n[2 + (a)][2 - (b)] : \
                  k == 2 ? n[2 - (b)][2 - (a)] : n[2 - (a)][2 + (b)])
                uint32_t b = AT(0, -1), c = AT(1, -1), d = AT(-1, 0), f = AT(1, 0), g = AT(-1, 1),
                         hh = AT(0, 1), ii = AT(1, 1), f4 = AT(2, 0), i4 = AT(2, 1), h5 = AT(0, 2),
                         i5 = AT(1, 2), colour;
                int along, across, flat, steep;
                if (e == f || e == hh)
                    continue;
                along = apart(e, c) + apart(e, g) + apart(ii, f4) + apart(ii, h5) + 4 * apart(hh, f);
                across = apart(hh, d) + apart(hh, i5) + apart(f, i4) + apart(f, b) + 4 * apart(e, ii);
                if (along >= across)
                    continue;
                colour = apart(e, f) <= apart(e, hh) ? f : hh;
                flat = 2 * apart(f, g) <= apart(hh, c) && e != g && d != g;
                steep = apart(f, g) >= 2 * apart(hh, c) && e != c && b != c;
                for (j = 0; j < 4; j++)
                    for (i = 0; i < 4; i++) {
                        int a = part[flat ? 2 : 1][j * 4 + i], s = steep ? part[2][i * 4 + j] : 0;
                        int px, py;
                        a = a > s ? a : s;
                        if (!a)
                            continue;
                        px = k == 0 ? i : k == 1 ? 3 - j : k == 2 ? 3 - i : j;
                        py = k == 0 ? j : k == 1 ? i : k == 2 ? 3 - j : 3 - i;
                        o[py * w * 4 + px] = between(o[py * w * 4 + px], colour, a);
                    }
            }
        }
}

/* ---------------------------------------------------------------- 2x and 3x */

/* Andrea Mazzoleni's Scale2x and Scale3x: a pixel's corner takes the neighbours' colour where the two
 * at that corner are alike. No new colours. */
static void corners(const uint32_t *in, int w, int h, int k, uint32_t *out)
{
    int x, y, i, j;

    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            const uint32_t *p = in + y * w + x;
            int u = y ? -w : 0, n = y < h - 1 ? w : 0, l = x ? -1 : 0, m = x < w - 1;
            uint32_t a = p[u + l], b = p[u], c = p[u + m], d = p[l], e = *p, f = p[m], g = p[n + l], hh = p[n], ii = p[n + m];
            uint32_t o[9] = { e, e, e, e, e, e, e, e, e };
            if (b != hh && d != f) {
                if (k == 2) {
                    o[0] = d == b ? d : e;
                    o[1] = b == f ? f : e;
                    o[2] = d == hh ? d : e;
                    o[3] = hh == f ? f : e;
                } else {
                    o[0] = d == b ? d : e;
                    o[1] = (d == b && e != c) || (b == f && e != a) ? b : e;
                    o[2] = b == f ? f : e;
                    o[3] = (d == b && e != g) || (d == hh && e != a) ? d : e;
                    o[5] = (b == f && e != ii) || (hh == f && e != c) ? f : e;
                    o[6] = d == hh ? d : e;
                    o[7] = (d == hh && e != ii) || (hh == f && e != g) ? hh : e;
                    o[8] = hh == f ? f : e;
                }
            }
            for (j = 0; j < k; j++)
                for (i = 0; i < k; i++)
                    out[(y * k + j) * w * k + x * k + i] = o[j * k + i];
        }
}

/* ---------------------------------------------------------------- the mask */

#define PI 3.14159265358979323846

/* the average of a line's brightness from a to b (in lines): bright in the middle, `dark` between */
static double line_average(double a, double b, double dark)
{
    double mean = (1 + dark) / 2, swing = (1 - dark) / 2;

    if (b - a < 1e-6)
        b = a + 1e-6;
    return mean - swing * (sin(2 * PI * b) - sin(2 * PI * a)) / (2 * PI * (b - a));
}

/* the average from a to b of a grid with gaps of `gap` of each pixel, as dark as `dark` */
static double gap_average(double a, double b, double gap, double dark)
{
    double fa = floor(a), fb = floor(b);
    double lit = (fb - fa) * (1 - gap) + fmin(b - fb, 1 - gap) - fmin(a - fa, 1 - gap);

    lit /= b - a > 1e-6 ? b - a : 1e-6;
    return dark + (1 - dark) * lit;
}

#define BEND_X 0.030                /* how far the sides and the top bulge */
#define BEND_Y 0.045

/* from a place on the glass to one on the picture, both -1 to 1 */
static void bend(double x, double y, double *px, double *py)
{
    *px = x * (1 + BEND_X * y * y) * (1 + BEND_X / 3);
    *py = y * (1 + BEND_Y * x * x) * (1 + BEND_Y / 3);
}

static uint32_t shade(double r, double g, double b)
{
    int c[3] = { (int)(r * 255 + 0.5), (int)(g * 255 + 0.5), (int)(b * 255 + 0.5) }, i;

    for (i = 0; i < 3; i++)
        c[i] = c[i] < 0 ? 0 : c[i] > 255 ? 255 : c[i];
    return 0xFF000000u | (uint32_t)c[0] << 16 | (uint32_t)c[1] << 8 | (uint32_t)c[2];
}

static void make_mask(uint32_t *mask, int w, int h, int pw, int ph, int filter)
{
    int x, y, stripe = h >= 1400 ? 2 : 1;       /* the colour stripes stay fine on a 4K screen */

    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            double v = 1, r = 1, g = 1, b = 1;
            if (filter == FILTER_SCANLINES)
                v = line_average((double)y * ph / h, (double)(y + 1) * ph / h, 0.35);
            else if (filter == FILTER_LCD)
                v = gap_average((double)y * ph / h, (double)(y + 1) * ph / h, 0.2, 0.45) *
                    gap_average((double)x * pw / w, (double)(x + 1) * pw / w, 0.2, 0.6);
            else {
                double top = y, bottom = y + 1;
                if (filter == FILTER_CURVED) {
                    double px, py, qx, qy, gx = (x + 0.5) * 2 / w - 1, dx, dy, corner;
                    bend(gx, (double)y * 2 / h - 1, &px, &py);
                    bend(gx, (double)(y + 1) * 2 / h - 1, &qx, &qy);
                    top = (py + 1) / 2 * h;
                    bottom = (qy + 1) / 2 * h;
                    /* the edge of the tube, with round corners */
                    dx = fmax(fabs((px + qx) / 2) - 0.94, 0) / 0.06;
                    dy = fmax(fabs((py + qy) / 2) - 0.92, 0) / 0.08;
                    corner = (1 - sqrt(dx * dx + dy * dy)) * 0.07 * h / 2;
                    v = corner < 0 ? 0 : corner > 1.5 ? 1 : corner / 1.5;
                    v *= 1 - 0.16 * (px * px + py * py) / 2;
                }
                v *= line_average(top * ph / h, bottom * ph / h, 0.45);
                if (h >= 600)                   /* below that they'd only colour the picture */
                    switch (x / stripe % 3) {
                    case 0: g = b = 0.80; break;
                    case 1: r = b = 0.80; break;
                    case 2: r = g = 0.80; break;
                    }
            }
            mask[y * w + x] = shade(v * r, v * g, v * b);
        }
}

/* ---------------------------------------------------------------- drawing */

static struct kept {
    SDL_Texture *t;
    int w, h, filter, soft;
} source, big, mask;

static void drop(struct kept *k)
{
    if (k->t)
        SDL_DestroyTexture(k->t);
    memset(k, 0, sizeof *k);
}

void filter_reset(void)
{
    drop(&source);
    drop(&big);
    drop(&mask);
}

static int need(SDL_Renderer *r, struct kept *k, int w, int h, int access, int soft)
{
    if (k->t && k->w == w && k->h == h && k->soft == soft)
        return 1;
    drop(k);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, soft ? "1" : "0");
    k->t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, access, w, h);
    k->w = w;
    k->h = h;
    k->soft = soft;
    return k->t != 0;
}

#define BORDER 16                   /* black around a bent picture, in its pixels: its corners reach 2.1%
                                     * past it, and SDL draws nothing if any is off the texture */

/* the picture in `to`, bent as the tube's glass or straight */
static void put(SDL_Renderer *r, SDL_Texture *t, SDL_Rect to, int bent, int w, int h)
{
#define ACROSS 24
#define DOWN 18
    SDL_Vertex v[(ACROSS + 1) * (DOWN + 1)];
    int index[ACROSS * DOWN * 6], *n = index, x, y;
    Uint8 cr, cg, cb;

    if (!bent) {
        SDL_RenderCopy(r, t, 0, &to);
        return;
    }
    SDL_GetTextureColorMod(t, &cr, &cg, &cb);
    for (y = 0; y <= DOWN; y++)
        for (x = 0; x <= ACROSS; x++) {
            SDL_Vertex *p = &v[y * (ACROSS + 1) + x];
            double px, py;
            bend(x * 2.0 / ACROSS - 1, y * 2.0 / DOWN - 1, &px, &py);
            p->position.x = to.x + (float)x * to.w / ACROSS;
            p->position.y = to.y + (float)y * to.h / DOWN;
            p->tex_coord.x = (float)((BORDER + (px + 1) / 2 * w) / (w + 2 * BORDER));
            p->tex_coord.y = (float)((BORDER + (py + 1) / 2 * h) / (h + 2 * BORDER));
            p->color.r = cr;
            p->color.g = cg;
            p->color.b = cb;
            p->color.a = 255;
            if (x < ACROSS && y < DOWN) {
                int i = y * (ACROSS + 1) + x;
                *n++ = i; *n++ = i + 1; *n++ = i + ACROSS + 1;
                *n++ = i + 1; *n++ = i + ACROSS + 2; *n++ = i + ACROSS + 1;
            }
        }
    SDL_RenderGeometry(r, t, v, (ACROSS + 1) * (DOWN + 1), index, ACROSS * DOWN * 6);
}

void filter_draw(SDL_Renderer *r, const uint32_t *picture, int w, int h, int filter, int up, const uint32_t *ready, int more, SDL_Rect to, int whole)
{
    static uint32_t *large;
    static size_t large_size;
    static const int times[] = { 1, 2, 3, 4 };
    static const int brighter[] = { 0, 90, 130, 130, 110, 0 };  /* for what the mask takes away */
    int scale = (to.h / h > to.w / w ? to.h / h : to.w / w) + 1, across, bent = filter == FILTER_CURVED, edge = bent ? BORDER : 0;
    int k = ready ? more : filter == FILTER_SMOOTH ? 4 : times[up], soft = !ready && k == 4 && (!filter || filter == FILTER_SMOOTH);
    SDL_Texture *t;

    if (ready) {
        picture = ready;
        filter = filter == FILTER_SMOOTH ? 0 : filter;
    } else if (k > 1) {
        if (large_size < (size_t)(w * h * k * k)) {
            free(large);
            large = malloc((large_size = (size_t)(w * h * k * k)) * 4);
        }
        if (!large) {
            large_size = 0;
            return;
        }
        if (k == 4)
            smooth(picture, w, h, large);
        else
            corners(picture, w, h, k, large);
        picture = large;
    }
    if (!need(r, &source, w * k, h * k, SDL_TEXTUREACCESS_STREAMING, soft))
        return;
    SDL_UpdateTexture(source.t, 0, picture, w * k * 4);
    if (soft) {
        SDL_RenderCopy(r, source.t, 0, &to);
        return;
    }
    /* The pixels are made big first and then fitted, so they stay sharp and even at any size. A
     * tube has sharp lines, but along them one pixel goes over into the next. */
    scale = scale > 6 ? 6 : scale;
    scale = (scale + k - 1) / k * k;
    across = filter == FILTER_CRT ? k : scale;  /* bent: SDL's own renderer rounds the corners of its
                                                 * triangles to whole pixels of this */
    t = source.t;
    if (!whole || filter || k > 1) {
        if (need(r, &big, (w + 2 * edge) * across, (h + 2 * edge) * scale, SDL_TEXTUREACCESS_TARGET, 1) && SDL_SetRenderTarget(r, big.t) == 0) {
            SDL_Rect in = { edge * across, edge * scale, w * across, h * scale };
            SDL_RenderClear(r);
            SDL_RenderCopy(r, source.t, 0, &in);
            SDL_SetRenderTarget(r, 0);
            t = big.t;
        }
    }
    put(r, t, to, bent, w, h);
    if (!filter)
        return;
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_ADD);
    SDL_SetTextureColorMod(t, brighter[filter], brighter[filter], brighter[filter]);
    put(r, t, to, bent, w, h);
    SDL_SetTextureColorMod(t, 255, 255, 255);
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_NONE);
    if (!mask.t || mask.w != to.w || mask.h != to.h || mask.filter != filter + w * 16) {
        uint32_t *m = malloc((size_t)to.w * to.h * 4);
        if (m && need(r, &mask, to.w, to.h, SDL_TEXTUREACCESS_STATIC, 0)) {
            make_mask(m, to.w, to.h, w, h, filter);
            SDL_UpdateTexture(mask.t, 0, m, to.w * 4);
            SDL_SetTextureBlendMode(mask.t, SDL_BLENDMODE_MOD);
            mask.filter = filter + w * 16;
        }
        free(m);
    }
    if (mask.t)
        SDL_RenderCopy(r, mask.t, 0, &to);
}
