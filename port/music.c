/* Plays the game's songs (XMIDI) on an OPL3, the way the Miles sound driver the game came with
 * does (OPL3.MDI, SBPRO2.MDI): the same writes to the chip, checked against recordings of the
 * original. The instruments are the game's own, from SAMPLE.OPL. */
#include "music.h"
#include "midi.h"
#include "state.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHANNELS 16
#define NOTES 20                    /* that sound */
#define ENDS 32                     /* notes to be ended */
#define VOICES 6                    /* of four operators */

void (*music_wrote)(int reg, int value);

static uint8_t *bank;
static uint32_t bank_size;

static struct {
    int program, voices;
    int volume;                     /* -1: the song hasn't set it, and then it doesn't fade either */
    int heard;                      /* the volume by the song's, as last given to the chip */
} channel[CHANNELS];

static struct note {
    int on, channel, key, velocity, voice;      /* voice -1: none yet */
    const uint8_t *sound;
} note[NOTES];

static struct { int channel, key; uint32_t left; } ending[ENDS];   /* left: ticks, 0: unused */

static int voice_note[VOICES], rover = -1;      /* -1: free */
static uint8_t frequency_high[VOICES];

static struct {
    const uint8_t *start, *end, *at;
    uint32_t wait, loops;
    int playing, paused;
    int volume, to;                             /* now, after the fade */
    uint32_t step, passed, ticks;               /* microseconds a step of the volume takes */
} song;

static void put(int reg, int value)
{
    opl_write(reg, value);
    if (music_wrote)
        music_wrote(reg, value);
}

/* ---------------------------------------------------------------- the voices */

/* a voice's first register: 0, 1, 2, then the same in the second half */
static int half(int v) { return v < 3 ? v : 0x100 + v - 3; }

/* a volume of 0 to 127 by another */
static int scaled(int a, int b)
{
    int v = a * b * 2 >> 8;
    return v ? v + 1 : 0;
}

static void levels(const struct note *n)
{
    static const uint8_t curve[16] = { 82, 85, 88, 91, 94, 97, 100, 103, 106, 109, 112, 115, 118,
                                       121, 124, 127 };
    static const uint8_t at[4] = { 0, 6, 11, 17 }, op[4] = { 0, 3, 8, 11 };
    int volume = scaled(scaled(channel[n->channel].heard, 127), curve[n->velocity >> 3]);
    int link = (n->sound[8] & 1) << 1 | n->sound[8] >> 7, i;
    static const uint8_t heard[4] = { 8, 8 | 2, 8 | 1, 8 | 4 | 1 };     /* operators, by the links */
    /* 0: 1>2>3>4   1: (1>2) + (3>4)   2: 1 + (2>3>4)   3: 1 + (2>3) + 4 */

    for (i = 0; i < 4; i++) {
        int level = n->sound[3 + at[i] + 1];
        if (heard[link] >> i & 1)
            level = (level & 0xC0) | (63 - ((63 - (level & 63)) * volume / 127));
        put(0x40 + half(n->voice) + op[i], level);
    }
}

static void frequency(const struct note *n)
{
    /* an octave of F-numbers from C, for block 3 (key 60) */
    static const uint16_t number[12] = { 0x2B2, 0x2DB, 0x306, 0x334, 0x365, 0x399, 0x3CF, 0x205,
                                         0x223, 0x244, 0x267, 0x28B };
    int key = n->key + (int8_t)n->sound[2], block;

    while (key < 12)
        key += 12;
    while (key > 107)
        key -= 12;
    block = key / 12 - 2 + (key % 12 >= 7);
    if (block < 0)
        block = 0;
    put(0xA0 + half(n->voice), number[key % 12] & 0xFF);
    frequency_high[n->voice] = (uint8_t)(block << 2 | number[key % 12] >> 8);
    put(0xB0 + half(n->voice), 0x20 | frequency_high[n->voice]);
}

/* A note's end. The driver knows no other: a note whose voice is taken is gone. */
static void note_end(struct note *n)
{
    int v = n->voice;

    n->on = 0;
    if (v < 0)
        return;
    put(0xB0 + half(v), frequency_high[v]);
    channel[n->channel].voices--;
    voice_note[v] = -1;
}

static void voice_give(struct note *n, int v)
{
    static const uint8_t at[4] = { 0, 6, 11, 17 }, op[4] = { 0, 3, 8, 11 };
    const uint8_t *s = n->sound + 3;
    int i, h = half(v);

    n->voice = v;
    voice_note[v] = (int)(n - note);
    channel[n->channel].voices++;
    for (i = 0; i < 4; i++)
        put(0x20 + h + op[i], s[at[i]]);
    levels(n);
    for (i = 0; i < 4; i++) {
        put(0x60 + h + op[i], s[at[i] + 2]);
        put(0x80 + h + op[i], s[at[i] + 3]);
        put(0xE0 + h + op[i], s[at[i] + 4]);
    }
    put(0xC0 + h, 0x30 | (s[5] & 0xF));
    put(0xC3 + h, 0x30 | s[5] >> 7);
    frequency(n);
}

static int voice_find(void)
{
    int i;

    for (i = 0; i < VOICES; i++) {
        rover = (rover + 1) % VOICES;
        if (voice_note[rover] < 0)
            return rover;
    }
    return -1;
}

/* Too few voices: a channel's notes count for less the more voices it has, as things are before
 * any change. The most important note without a voice takes the least important one's, also when
 * they are equal; of equal ones the last in the table is meant. */
static void voices_share(void)
{
    int is[NOTES], i, count = 0;

    for (i = 0; i < NOTES; i++) {
        is[i] = -channel[note[i].channel].voices;
        count += note[i].on;
    }
    while (count--) {
        int low = -1, high = -1, v;
        for (i = 0; i < NOTES; i++) {
            if (!note[i].on)
                continue;
            if (note[i].voice < 0 && (high < 0 || is[i] >= is[high]))
                high = i;
            if (note[i].voice >= 0 && (low < 0 || is[i] <= is[low]))
                low = i;
        }
        if (high < 0 || low < 0 || is[high] < is[low])
            return;
        v = note[low].voice;
        note_end(&note[low]);
        voice_give(&note[high], v);
    }
}

/* ---------------------------------------------------------------- notes */

static const uint8_t *instrument(int program)
{
    uint32_t i, at;

    for (i = 0; i + 6 <= bank_size && bank[i] != 0xFF; i += 6)
        if (bank[i] == program && bank[i + 1] == 0) {
            at = bank[i + 2] | bank[i + 3] << 8 | bank[i + 4] << 16 | (uint32_t)bank[i + 5] << 24;
            return at < bank_size && bank_size - at >= 25 && bank[at] == 25 ? bank + at : 0;
        }
    return 0;
}

static void note_off(int c, int key)
{
    int i;

    for (i = 0; i < NOTES; i++)
        if (note[i].on && note[i].channel == c && note[i].key == key)
            note_end(&note[i]);
}

static void note_on(int c, int key, int velocity, uint32_t length)
{
    const uint8_t *sound = instrument(channel[c].program);
    int i, v;

    for (i = 0; i < ENDS && ending[i].left; i++)
        ;
    if (i == ENDS)
        return;
    ending[i].channel = c;
    ending[i].key = key;
    ending[i].left = length ? length : 1;       /* one of no length sounds for a tick */
    midi_note(c, key, velocity);
    for (i = 0; i < NOTES && note[i].on; i++)
        ;
    if (i == NOTES || !sound)
        return;
    note[i].on = 1;
    note[i].channel = c;
    note[i].key = key;
    note[i].velocity = velocity;
    note[i].sound = sound;
    note[i].voice = -1;
    v = voice_find();
    if (v >= 0)
        voice_give(&note[i], v);
    else
        voices_share();
}

static void all_off(void)
{
    int i;

    for (i = 0; i < NOTES; i++)
        if (note[i].on)
            note_end(&note[i]);
    for (i = 0; i < ENDS; i++) {
        if (ending[i].left)
            midi_note_end(ending[i].channel, ending[i].key);
        ending[i].left = 0;
    }
}

/* ---------------------------------------------------------------- the song */

static uint32_t length_at(const uint8_t **p)
{
    uint32_t v = 0, c;

    do {
        if (*p >= song.end)
            return v;
        c = *(*p)++;
        v = v << 7 | (c & 0x7F);
    } while (c & 0x80);
    return v;
}

/* The events of this tick. 1 at the song's end: it starts again on the next tick */
static int events(void)
{
    const uint8_t *p = song.at;

    while (song.playing) {
        int c;
        uint32_t n;
        if (p >= song.end || (p[0] == 0xFF && p + 1 < song.end && p[1] == 0x2F)) {
            if (song.loops == 1) {
                song.playing = 0;
                all_off();
                return 1;
            }
            if (song.loops)
                song.loops--;
            song.at = song.start;
            song.wait = 0;
            return 1;
        }
        c = *p;
        if (c < 0x80) {                         /* a wait */
            song.wait = *p++;                   /* one byte at a time: a 0 also takes a tick */
            break;
        }
        p++;
        if (p + 2 >= song.end) {
            p = song.end;
            continue;
        }
        if (c == 0xFF || c == 0xF0 || c == 0xF7) {
            if (c == 0xFF)
                p++;
            n = length_at(&p);
            p = n < (uint32_t)(song.end - p) ? p + n : song.end;
            continue;
        }
        switch (c >> 4) {
        case 9: {
            int key = p[0] & 0x7F, velocity = p[1] & 0x7F;
            p += 2;
            n = length_at(&p);
            note_on(c & 15, key, velocity, n);
            break;
        }
        case 0xB:
            if (p[0] == 7) {
                int i;
                channel[c & 15].volume = p[1] & 0x7F;
                channel[c & 15].heard = channel[c & 15].volume * song.volume / 127;
                midi_volume(c & 15, channel[c & 15].heard);
                for (i = 0; i < NOTES; i++)
                    if (note[i].on && note[i].voice >= 0 && note[i].channel == (c & 15))
                        levels(&note[i]);
            }
            p += 2;
            break;
        case 0xC:
            channel[c & 15].program = p[0];
            midi_program(c & 15, p[0] & 0x7F);
            p++;
            break;
        case 0xD:
            p++;
            break;
        default:
            p += 2;
        }
    }
    song.at = p;
    return 0;
}

static void volume_now(void)
{
    int i;

    for (i = 0; i < CHANNELS; i++)
        if (channel[i].volume >= 0) {
            channel[i].heard = channel[i].volume * song.volume / 127;
            midi_volume(i, channel[i].heard);
        }
    for (i = 0; i < NOTES; i++)
        if (note[i].on && note[i].voice >= 0)
            levels(&note[i]);
}

void music_tick(void)
{
    int i;

    if (!song.playing || song.paused)
        return;
    song.ticks++;
    for (i = 0; i < ENDS; i++)
        if (ending[i].left && --ending[i].left == 0) {
            note_off(ending[i].channel, ending[i].key);
            midi_note_end(ending[i].channel, ending[i].key);
        }
    if ((!song.wait || --song.wait == 0) && events())
        return;
    if (song.volume != song.to) {
        for (song.passed += 1000000 / 120; song.passed >= song.step && song.volume != song.to;
             song.passed -= song.step)
            song.volume += song.volume < song.to ? 1 : -1;
        if (song.ticks % 8 == 0)                /* so the last steps may go unheard, as they did */
            volume_now();
    }
}

void music_start(const uint8_t *at, uint32_t size, uint32_t loops)
{
    int i;

    music_stop();
    if (!bank)
        return;
    for (i = 0; i < CHANNELS; i++) {
        channel[i].program = 0;
        channel[i].volume = -1;
        channel[i].heard = 127;
    }
    midi_reset();
    song.start = song.at = at;
    song.end = at + size;
    song.wait = 0;
    song.loops = loops;
    song.playing = 1;
    song.paused = 0;
    song.volume = song.to = 127;
    song.ticks = 0;
}

void music_loops(uint32_t loops) { song.loops = loops; }

void music_stop(void)
{
    all_off();
    song.playing = 0;
}

void music_pause(int on)
{
    if (on)
        all_off();
    song.paused = on;
}

void music_volume(int to, int ms)
{
    int by;

    song.to = to < 0 ? 0 : to > 127 ? 127 : to;
    by = song.to > song.volume ? song.to - song.volume : song.volume - song.to;
    if (ms > 0 && by) {
        song.step = (uint32_t)ms * 1000 / (uint32_t)by;
        song.passed = 0;
    } else
        song.volume = song.to;
    volume_now();
}

int music_heard(void) { return song.paused ? -1 : song.volume; }
double music_passed(void) { return song.ticks / 120.0; }

/* General MIDI starts in the middle of it, or the song is now at another place */
void music_midi(void)
{
    int i;

    midi_reset();
    for (i = 0; i < CHANNELS; i++) {
        midi_program(i, channel[i].program & 0x7F);
        if (channel[i].volume >= 0)
            midi_volume(i, channel[i].heard);
    }
    for (i = 0; i < NOTES; i++)
        if (song.playing && !song.paused && note[i].on)
            midi_note(note[i].channel, note[i].key, note[i].velocity);
}

int music_open(const char *instruments)
{
    FILE *f = fopen(instruments, "rb");
    long size;
    int i;

    if (!f)
        return 0;
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    rewind(f);
    bank = size > 0 && size < 1 << 20 ? malloc((size_t)size) : 0;
    bank_size = bank ? (uint32_t)fread(bank, 1, (size_t)size, f) : 0;
    fclose(f);
    for (i = 0; i < VOICES; i++)
        voice_note[i] = -1;
    opl_reset();
    put(0x105, 1);                              /* an OPL3, not an OPL2 */
    put(0x104, 0x3F);                           /* six voices of four operators */
    put(0x01, 0x20);
    put(0xBD, 0xC0);                            /* deep tremolo and vibrato */
    return bank != 0;
}

/* the pointers go as places in the game's memory and in the instruments' file */
void music_state(state_part *part, int loading, uint8_t *memory)
{
    uint32_t place[3] = { 0, 0, 0 }, sound[NOTES], i;

    if (song.start) {
        place[0] = (uint32_t)(song.start - memory);
        place[1] = (uint32_t)(song.end - memory);
        place[2] = (uint32_t)(song.at - memory);
    }
    for (i = 0; i < NOTES; i++) {
        sound[i] = bank && note[i].sound ? (uint32_t)(note[i].sound - bank) : 0;
        note[i].sound = 0;
    }
    song.start = song.end = song.at = 0;
#define PART(x) part(&x, sizeof x)
    PART(channel);
    PART(note);
    PART(sound);
    PART(ending);
    PART(voice_note);
    PART(rover);
    PART(frequency_high);
    PART(song);
    PART(place);
    if (place[0]) {
        song.start = memory + place[0];
        song.end = memory + place[1];
        song.at = memory + place[2];
    }
    for (i = 0; i < NOTES; i++)
        if (sound[i] && bank && sound[i] + 25 <= bank_size)
            note[i].sound = bank + sound[i];
        else if (loading && note[i].on) {       /* saved with instruments that aren't here */
            note[i].on = 0;
            song.playing = 0;
        }
    if (loading)
        music_midi();
}
