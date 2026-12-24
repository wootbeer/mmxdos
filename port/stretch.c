/* Pieces of the sound laid over each other's ends, each taken from where it fits the last one best
 * (WSOLA), so a piece is heard at its own pitch whatever the speed. */
#include "stretch.h"
#include <stdlib.h>
#include <string.h>

#define PIECE  1024                 /* 23 ms new in each */
#define BLEND  384                  /* 9 ms over the last */
#define SEEK   400                  /* how far around it's looked for: a wave of 55 Hz */
#define KEPT   24576

static int16_t kept[KEPT][2], tail[BLEND][2];
static int have, started;
static double at;                   /* where the next piece should come from */

void stretch_forget(void) { have = started = 0; at = 0; }

static int best(int from)
{
    int k, i, where = from, low = from < SEEK ? 0 : from - SEEK;
    double most = -1e30;

    for (k = low; k < from + SEEK; k += 2) {
        double same = 0, size = 1;
        for (i = 0; i < BLEND; i += 4) {
            int a = kept[k + i][0] + kept[k + i][1], b = tail[i][0] + tail[i][1];
            same += (double)a * b;
            size += (double)a * a;
        }
        same = same > 0 ? same * same / size : 0;
        if (same > most || (same == most && abs(k - from) < abs(where - from))) {
            most = same;
            where = k;
        }
    }
    return where;
}

int stretch(const int16_t (*in)[2], int n, int speed, int16_t (*out)[2])
{
    int made = 0, k, i, c, drop;

    if (n > KEPT - have)
        stretch_forget();
    memcpy(kept + have, in, (size_t)n * 4);
    have += n;
    while ((int)at + SEEK + PIECE + BLEND <= have && made + PIECE <= STRETCH_ROOM) {
        k = started ? best((int)at) : (int)at;
        for (i = 0; i < PIECE; i++)
            for (c = 0; c < 2; c++)
                out[made + i][c] = i < BLEND && started
                    ? (int16_t)((tail[i][c] * (BLEND - i) + kept[k + i][c] * i) / BLEND) : kept[k + i][c];
        memcpy(tail, kept + k + PIECE, sizeof tail);
        started = 1;
        made += PIECE;
        at += PIECE * speed / 100.0;
    }
    drop = (int)at - SEEK;
    drop = drop < 0 ? 0 : drop > have ? have : drop;
    memmove(kept, kept + drop, (size_t)(have - drop) * 4);
    have -= drop;
    at -= drop;
    return made;
}
