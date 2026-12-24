/* The sound extras: more channels, stereo, variety, reverb, bass, the music lower under the effects. */
#include "machine.h"
#include "rich.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PLAYER   0x2AFE67u          /* the X object, and what's after it is his shots' and his */
#define ENEMIES  0x29F266u
#define PLAYERS  0x2AFAACu          /* his shots */
#define CAMERA_X 0x29F214u
#define OBJ_X    0x25
#define EXPLOSION 0x26             /* the sound of all of them */

int rich[RICHES] = { 100, 100, 100 };
int rich_sound;

int rich_on(void)
{
    int i;

    for (i = RICH_CHANNELS; i < RICHES; i++)
        if (rich[i])
            return 1;
    return rich[RICH_X] != 100 || rich[RICH_OTHERS] != 100 || rich[RICH_BLASTS] != 100;
}

void rich_manner(struct manner *m, uint32_t from)
{
    static uint32_t seed = 0x2545F491u;

    m->x = from >= PLAYERS && from <= PLAYER;
    m->blast = rich_sound == EXPLOSION;
    m->side[0] = m->side[1] = m->speed = 1;
    if (rich[RICH_STEREO] && from) {            /* it's at most 9 dB softer on the other side */
        float x = ((float)(int32_t)mem32(from + OBJ_X) - (float)(int32_t)mem32(CAMERA_X) - 160) / 160;
        x = x < -1 ? -1 : x > 1 ? 1 : x;
        m->side[x > 0 ? 0 : 1] = 1 - 0.65f * fabsf(x);
    }
    if (rich[RICH_VARIETY]) {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        m->speed = 0.95f + (float)(seed >> 8 & 0xFF) / 255 * 0.1f;
        m->side[0] *= 0.85f + (float)(seed >> 16 & 0xFF) / 255 * 0.15f;
        m->side[1] *= 0.85f + (float)(seed >> 16 & 0xFF) / 255 * 0.15f;
    }
}

/* ---------------------------------------------------------------- more voices */

#define VOICES 24
static struct { uint8_t *data; uint32_t size; double at, step; int volume; struct manner m; } voice[VOICES];

void rich_voice(const uint8_t *data, uint32_t size, double at, double step, int volume, const struct manner *m)
{
    int i, k = 0;

    for (i = 0; i < VOICES; i++) {              /* one that's free, or else the one nearest its end */
        if (!voice[i].data) {
            k = i;
            break;
        }
        if (voice[i].size - voice[i].at < voice[k].size - voice[k].at)
            k = i;
    }
    free(voice[k].data);
    if (at >= size || !(voice[k].data = malloc(size))) {
        voice[k].data = 0;
        return;
    }
    memcpy(voice[k].data, data, size);
    voice[k].size = size;
    voice[k].at = at;
    voice[k].step = step;
    voice[k].volume = volume;
    voice[k].m = *m;
}

void rich_effect(float to[2], double value, const struct manner *m)
{
    float v = (float)value * (float)rich[m->blast ? RICH_BLASTS : m->x ? RICH_X : RICH_OTHERS] / 100;

    to[0] += v * m->side[0];
    to[1] += v * m->side[1];
}

static void voices(float to[2])
{
    int i;

    for (i = 0; i < VOICES; i++)
        if (voice[i].data) {
            uint32_t p = (uint32_t)voice[i].at;
            int a, b;
            if (p >= voice[i].size) {
                free(voice[i].data);
                voice[i].data = 0;
                continue;
            }
            a = voice[i].data[p] - 128;
            b = p + 1 < voice[i].size ? voice[i].data[p + 1] - 128 : 0;
            rich_effect(to, (a + (b - a) * (voice[i].at - p)) * voice[i].volume, &voice[i].m);
            voice[i].at += voice[i].step;
        }
}

/* ---------------------------------------------------------------- a room: Schroeder's, as in Freeverb */

#define COMBS 6
#define PASSES 3
#define LONGEST 2000
static const int comb_length[COMBS] = { 1116, 1188, 1277, 1356, 1491, 1617 }, pass_length[PASSES] = { 556, 441, 341 };
static float comb[2][COMBS][LONGEST], low[2][COMBS], pass[2][PASSES][LONGEST];
static int comb_at[2][COMBS], pass_at[2][PASSES];
static int sounding;                /* samples since it had anything */

static float kept(float v) { return fabsf(v) < 1e-4f ? 0 : v; }     /* no endless tiny numbers */

static void reverb(const float in[2], float to[2])
{
    static const struct { float back, dull, wet; } rooms[] = { { 0, 0, 0 }, { 0.72f, 0.35f, 0.035f }, { 0.85f, 0.25f, 0.045f }, { 0.91f, 0.12f, 0.055f } };
    float back = rooms[rich[RICH_REVERB]].back, dull = rooms[rich[RICH_REVERB]].dull;
    float mono = (in[0] + in[1]) * 0.5f;
    int s, i;

    if (mono != 0)
        sounding = 0;
    else if (sounding > SOUND_RATE * 8)
        return;
    else
        sounding++;
    for (s = 0; s < 2; s++) {
        float sum = 0;
        for (i = 0; i < COMBS; i++) {
            float *p = &comb[s][i][comb_at[s][i]], v = *p;
            sum += v;
            low[s][i] = kept(v * (1 - dull) + low[s][i] * dull);
            *p = kept((mono * 0.7f + in[s] * 0.3f) + low[s][i] * back);
            if (++comb_at[s][i] >= comb_length[i] + s * 23)
                comb_at[s][i] = 0;
        }
        for (i = 0; i < PASSES; i++) {
            float *p = &pass[s][i][pass_at[s][i]], v = *p;
            *p = kept(sum + v * 0.5f);
            sum = v - sum;
            if (++pass_at[s][i] >= pass_length[i] + s * 23)
                pass_at[s][i] = 0;
        }
        to[s] += sum * rooms[rich[RICH_REVERB]].wet;
    }
}

/* ---------------------------------------------------------------- bass: a shelf below 110 Hz */

static double bass_was[2][4];       /* x1 x2 y1 y2 */

static float bass(int s, float in)
{
    static double b0, b1, b2, a1, a2;
    static int made;
    double *w = bass_was[s], out;

    if (made != rich[RICH_BASS]) {
        double g = pow(10, rich[RICH_BASS] / 40.0), f = 2 * 3.14159265358979 * 110 / SOUND_RATE, c = cos(f);
        double r = 2 * sqrt(g) * sin(f) / 2 * sqrt(2), a0 = (g + 1) + (g - 1) * c + r;
        b0 = g * ((g + 1) - (g - 1) * c + r) / a0;
        b1 = 2 * g * ((g - 1) - (g + 1) * c) / a0;
        b2 = g * ((g + 1) - (g - 1) * c - r) / a0;
        a1 = -2 * ((g - 1) + (g + 1) * c) / a0;
        a2 = ((g + 1) + (g - 1) * c - r) / a0;
        made = rich[RICH_BASS];
    }
    out = b0 * in + b1 * w[0] + b2 * w[1] - a1 * w[2] - a2 * w[3];
    out = fabs(out) < 1e-6 ? 0 : out;
    w[1] = w[0];
    w[0] = in;
    w[3] = w[2];
    w[2] = out;
    return (float)out;
}

/* ---------------------------------------------------------------- all together */

static float loud;                  /* the effects', as the music makes room for them */

void rich_silence(void)
{
    int i;

    for (i = 0; i < VOICES; i++) {
        free(voice[i].data);
        voice[i].data = 0;
    }
    memset(comb, 0, sizeof comb);
    memset(low, 0, sizeof low);
    memset(pass, 0, sizeof pass);
    memset(bass_was, 0, sizeof bass_was);
    loud = 0;
}

/* straight up to 26000, then bent so that it stays below the most */
static int16_t bent(float v)
{
    float a = fabsf(v);

    if (a > 26000)
        a = 26000 + 6700 * (1 - expf(-(a - 26000) / 6700));
    return (int16_t)(v < 0 ? -a : a);
}

void rich_mix(float effects[2], const int32_t song[2], int16_t out[2])
{
    float all[2], most, under = 1;
    int i;

    voices(effects);
    if (rich[RICH_DUCK]) {
        most = fabsf(effects[0]) > fabsf(effects[1]) ? fabsf(effects[0]) : fabsf(effects[1]);
        most = most * (float)sound_level[2] / 100;
        loud += (most - loud) * (most > loud ? 0.005f : 0.00008f);
        loud = kept(loud);
        under = 1 - 0.6f * (loud > 5000 ? 1 : loud / 5000);
    }
    for (i = 0; i < 2; i++) {
        effects[i] *= (float)sound_level[2] / 100;
        all[i] = effects[i] + (float)song[i] * under * (float)sound_level[1] / 100;
    }
    if (rich[RICH_REVERB]) {
        float in[2];
        for (i = 0; i < 2; i++)                 /* a little of the music's too */
            in[i] = effects[i] + (float)song[i] * 0.25f * (float)sound_level[1] / 100;
        reverb(in, all);
    }
    for (i = 0; i < 2; i++) {
        if (rich[RICH_BASS])
            all[i] = bass(i, all[i]);
        out[i] = bent(all[i] * 0.75f * (float)sound_level[0] / 100);
    }
}
