/* Plays what music.c reads from the songs on a SoundFont, note for note, as the original sent it to a
 * General MIDI box (MPU401.MDI). The songs' drums are on ordinary channels, with the instruments
 * Taiko Drum, Melodic Tom and Synth Drum. Sound only: the chip plays on unheard, so that the game and
 * a saved state are the same either way. Or it sends the notes on to a MIDI device, which plays them itself. */
#include "log.h"
#include "midi.h"
#include "decoders/tsf.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RATE 44100
#define BLOCK 32                    /* a note is heard at most that many samples late */
#define LEVEL 0.72f                 /* as loud as the chip, over all the songs */

static char folder[2][1200], name[80];
static tsf *font;
static int using, device, waiting;
static int volumes[16], level = 100;
static uint8_t sounding[16][128];   /* in the device */
void (*midi_send)(int status, int a, int b);
static float block[BLOCK][2];
static int used = BLOCK;

void midi_folders(const char *first, const char *second)
{
    snprintf(folder[0], sizeof folder[0], "%s", first);
    snprintf(folder[1], sizeof folder[1], "%s", second);
}

static int is_font(const char *s)
{
    size_t n = strlen(s);

    return n > 4 && s[0] != '.' && s[n - 4] == '.' && (s[n - 3] | 32) == 's' && (s[n - 2] | 32) == 'f' &&
           (s[n - 1] == '2' || s[n - 1] == '3');
}

/* the first of a folder's by name */
static int find(const char *path, char *out, size_t size)
{
    DIR *d = path[0] ? opendir(path) : 0;
    struct dirent *e;

    out[0] = 0;
    while (d && (e = readdir(d)))
        if (is_font(e->d_name) && strlen(e->d_name) < size && (!out[0] || strcmp(e->d_name, out) < 0))
            strcpy(out, e->d_name);
    if (d)
        closedir(d);
    return out[0] != 0;
}

static tsf *load(const char *path)
{
    FILE *f = fopen(path, "rb");
    uint8_t *all = 0;
    long size = 0;
    tsf *t = 0;

    if (!f)
        return 0;
    if (!fseek(f, 0, SEEK_END) && (size = ftell(f)) > 0 && size < 0x7FFFFFFF && (all = malloc((size_t)size))) {
        rewind(f);
        if (fread(all, 1, (size_t)size, f) == (size_t)size)
            t = tsf_load_memory(all, (int)size);
    }
    free(all);
    fclose(f);
    return t;
}

int midi_use(int what)
{
    char file[256], path[1500];
    int i, on = what == MIDI_FONT;

    midi_quiet();
    using = 0;
    device = what == MIDI_DEVICE && midi_send;
    if (font)
        tsf_close(font);            /* looked for again, so another can be put there meanwhile */
    font = 0;
    name[0] = 0;
    for (i = 0; on && !font && i < 2; i++)
        if (find(folder[i], file, sizeof file)) {
            snprintf(path, sizeof path, "%.1200s/%.255s", folder[i], file);
            font = load(path);
            if (!font)
                note("%s: can't be used as a SoundFont", short_path(path));
            else
                snprintf(name, sizeof name, "%.60s", file);
        }
    if (font) {
        tsf_set_output(font, TSF_STEREO_INTERLEAVED, RATE, 0);
        tsf_set_max_voices(font, 128);
        using = 1;
    } else
        using = device;
    midi_reset();
    return using;
}

const char *midi_name(void) { return name; }
int midi_on(void) { return using; }

static void device_volume(int channel)
{
    if (!waiting)
        midi_send(0xB0 | channel, 7, volumes[channel] * level / 100);
}

void midi_level(int percent)
{
    int i;

    level = percent < 0 ? 0 : percent > 100 ? 100 : percent;
    for (i = 0; device && i < 16; i++)
        device_volume(i);
}

void midi_quiet(void)
{
    int i, k;

    for (i = 0; device && i < 16; i++)
        for (k = 0; k < 128; k++)
            while (sounding[i][k]) {
                sounding[i][k]--;
                midi_send(0x80 | i, k, 64);
            }
}

void midi_wait(int on)
{
    if (on && !waiting)
        midi_quiet();
    waiting = on;
}

void midi_reset(void)
{
    int i;

    if (!using)
        return;
    midi_quiet();
    for (i = 0; i < 16; i++) {
        if (font)
            tsf_channel_sounds_off_all(font, i);
        midi_program(i, 0);
        midi_volume(i, 100);
    }
    used = BLOCK;
}

void midi_program(int channel, int program)
{
    if (device) {
        if (!waiting)
            midi_send(0xC0 | channel, program, 0);
    } else if (using)
        tsf_channel_set_presetnumber(font, channel, program, channel == 9);
}

void midi_volume(int channel, int volume)
{
    volumes[channel] = volume;
    if (device)
        device_volume(channel);
    else if (using)
        tsf_channel_midi_control(font, channel, 7, volume);
}

void midi_note(int channel, int key, int velocity)
{
    if (device) {
        if (waiting)
            return;
        if (velocity && sounding[channel][key] < 255)
            sounding[channel][key]++;
        midi_send(0x90 | channel, key, velocity);
    } else if (using)
        tsf_channel_note_on(font, channel, key, (float)velocity / 127);
}

void midi_note_end(int channel, int key)
{
    if (device) {
        if (sounding[channel][key]) {
            sounding[channel][key]--;
            midi_send(0x80 | channel, key, 64);
        }
    } else if (using)
        tsf_channel_note_off(font, channel, key);
}

void midi_sample(int32_t out[2])
{
    int i;

    if (!font) {                    /* the device is heard by itself */
        out[0] = out[1] = 0;
        return;
    }
    if (used == BLOCK) {
        tsf_render_float(font, block[0], BLOCK, 0);
        used = 0;
    }
    for (i = 0; i < 2; i++)
        out[i] = (int32_t)(block[used][i] * 32768 * LEVEL);
    used++;
}
