/* The sound library (Miles AIL 3.02) as the game uses it: eight samples and a song. The samples
 * are mixed here, the song is played by music.c on opl.c's chip, or it's a file of the player's (tracks.c). Everything goes by the game's
 * clock: a sound's end, which the game waits for, comes when it would have. */
#include "extras.h"
#include "log.h"
#include "machine.h"
#include "music.h"
#include "midi.h"
#include "rich.h"
#include "state.h"
#include "tracks.h"
#include <string.h>

#define HANDLES 0x003B0000u
#define SAMPLES 8
#define SONG_TABLE 0x288330u
#define SOUND_TABLE 0x283EB0u
#define STAGE 0x29F1F4u
enum { DONE = 2, PLAYING = 4, HELD = 8 };

static struct sample {
    int state, volume;
    uint32_t address, size, rate, callback;
    uint64_t end;
    double at;                      /* where the mixing is, in bytes */
} samples[SAMPLES];
static int many;

static struct {
    int state, volume;
    uint32_t loops;
    uint64_t length, end, left;     /* end: ~0 for a song without a length */
    uint32_t events, size;          /* in the game's memory */
} song;

static struct { uint32_t callback, handle; } waiting[32];
static int waiting_count;
FILE *sound_log;

/* ---------------------------------------------------------------- mixing */

#define RING 16384
static int16_t ring[RING][2];
static uint32_t ring_in, ring_out;
static uint64_t mixed;              /* sample frames made since the start */

static int music;                   /* there is music to be heard (and to be worked out) */

/* opened once: it resets the chip, and the notes that sound point into the instruments */
int sound_music(void)
{
    static int opened;
    char path[1200];

    if (!opened) {
        opened = 1;
        music = music_open(game_path("SAMPLE.OPL", path, sizeof path));
    }
    return music;
}

FILE *sound_wav;
int sound_level[3] = { 100, 100, 100 };

static int32_t chip_a[2], chip_b[2];          /* two of the chip's samples, and where we are between them */
static double chip_at;
static int chip_until;                   /* the next tick of the song */

/* the chip's next sample at our rate; the song moves on 120 times a second */
static void music_sample(int32_t out[2])
{
    int i;

    if (chip_until <= 0) {
        music_tick();
        chip_until += SOUND_RATE;
    }
    chip_until -= 120;
    for (chip_at += (double)OPL_RATE / SOUND_RATE; chip_at >= 1; chip_at--) {
        memcpy(chip_a, chip_b, sizeof chip_a);
        opl_sample(chip_b);
    }
    for (i = 0; i < 2; i++)
        out[i] = (int32_t)(chip_a[i] + (chip_b[i] - chip_a[i]) * chip_at);
}

/* The player's own music. Only the song's start is told; what else it does is looked at here */
static int own_music, own_again;    /* wanted; to be found again: another state of the game */

static void own_find(void)
{
    if (own_again) {
        own_again = 0;
        if (own_music && (song.state == PLAYING || song.state == HELD) && song.size)
            track_start(M + song.events, song.size, (int)mem32(STAGE), music_passed());
        else
            track_stop();
    }
}

void sound_own_music(int on)
{
    own_music = on;
    own_again = 1;
}

/* the next of what plays: the chip's, which goes on unheard under a file */
static void song_sample(int32_t out[2])
{
    int volume, i;

    out[0] = out[1] = 0;
    if (music)
        music_sample(out);
    if (midi_on())
        midi_sample(out);
    if (!track_on())
        return;
    volume = music ? music_heard() : song.state == HELD ? -1 : song.volume;
    if (volume < 0) {
        out[0] = out[1] = 0;
        return;
    }
    track_sample(out, song.loops > 1000 || song.state != PLAYING);
    for (i = 0; i < 2; i++)                     /* recorded music is louder than the chip */
        out[i] = out[i] * volume / 127 / 2;
}

/* The object whose routine runs, and whose each of the eight's sound is */
uint32_t sound_from;
static struct manner manner[SAMPLES] = {
#define PLAIN { 0, 0, { 1, 1 }, 1 }
    PLAIN, PLAIN, PLAIN, PLAIN, PLAIN, PLAIN, PLAIN, PLAIN };
static int asked;                   /* the next one is a new sound, not one that goes on */

/* A few sounds the original plays without having loaded them, so they aren't heard: the file each has where it is
 * loaded, put after those that are */
static void sound_mend(int id)
{
    static const struct { int id; const char *file; } missing[] = {
        { 0x07, "RAW/MMX36.RAW" },      /* the charged Chameleon Sting */
        { 0x31, "RAW/MMX60.RAW" },      /* Spark Mandrill's sparks */
        { 0x3B, "RAW/MMX65.RAW" },      /* Chill Penguin's slide */
        { 0x44, "RAW/MMX42.RAW" },      /* Launch Octopus */
        { 0x5C, "RAW/MMX78.RAW" },      /* Flame Mammoth's oil, landing */
    };
    uint32_t at, top = id < 0x13 ? 0x284330 : 0x2486B0, end = id < 0x13 ? 0x288330 : SOUND_TABLE, i;
    char path[1200];
    long size = 0;
    FILE *f = 0;

    if (!extra[X_MENDS] || mem32(STAGE) >= 13 || id < 0 || id >= 0x90 || mem32(SOUND_TABLE + 8 * (uint32_t)id))
        return;
    for (i = 0; i < sizeof missing / sizeof *missing && !f; i++)
        if (missing[i].id == id)
            f = fopen(game_path(missing[i].file, path, sizeof path), "rb");
    if (!f)
        return;
    for (at = top, i = 0; i < 0x90; i++) {
        uint32_t from = mem32(SOUND_TABLE + 8 * i), to = from + mem32(SOUND_TABLE + 8 * i + 4);
        if (from >= top && to <= end && to > at)
            at = to;
    }
    if (!fseek(f, 0, SEEK_END) && (size = ftell(f)) > 0 && at + (uint32_t)size <= end && !fseek(f, 0, SEEK_SET) &&
        fread(M + at, 1, (size_t)size, f) == (size_t)size) {
        set32(SOUND_TABLE + 8 * (uint32_t)id, at);
        set32(SOUND_TABLE + 8 * (uint32_t)id + 4, (uint32_t)size);
    } else
        note("no room for %s", short_path(path));
    fclose(f);
}

void sound_asked(int id)
{
    struct manner m;
    uint32_t start, size;
    int i;

    sound_mend(id);
    asked = 1;
    rich_sound = id;
    if (!rich[RICH_CHANNELS] || (mem32(0x092918) & 0x10) || id < 0 || id >= 0x90)
        return;
    for (i = 0; i < many; i++)
        if (samples[i].state != PLAYING || samples[i].end <= now)
            return;
    asked = 0;                                  /* all eight are busy: the game leaves it out */
    start = mem32(SOUND_TABLE + 8 * (uint32_t)id);
    size = mem32(SOUND_TABLE + 8 * (uint32_t)id + 4);
    if (!start || (uint64_t)start + size > MEM_SIZE)
        return;
    rich_manner(&m, sound_from);
    rich_voice(M + start, size, 0, 11025.0 / SOUND_RATE * m.speed, 100, &m);
}

static int16_t clip(int32_t v)
{
    return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

/* the two together, by the settings */
static int16_t level(int32_t effects, int32_t chip)
{
    return clip((effects * sound_level[2] / 100 + chip * sound_level[1] / 100) * 3 / 4
                * sound_level[0] / 100);
}

/* The settings' sound page: the song goes on while the game waits, and a tone stands for the
 * effects, so a change can be heard. */
int sound_tone_x;

void sound_preview(int16_t *out, int frames, int *tone)
{
    int32_t chip[2] = { 0, 0 };
    int i, n;

    own_find();
    for (n = 0; n < frames; n++) {
        int32_t effect = *tone > 0 ? (*tone / 50 & 1 ? 8000 : -8000) * (*tone > 2000 ? 2000 : *tone) / 2000 : 0;
        if (*tone > 0)
            --*tone;
        song_sample(chip);
        if (rich_on()) {
            struct manner m = PLAIN;
            float all[2] = { 0, 0 };
            m.x = sound_tone_x;
            rich_effect(all, effect, &m);
            rich_mix(all, chip, out);
            out += 2;
            continue;
        }
        for (i = 0; i < 2; i++)
            *out++ = level(effect, chip[i]);
    }
}

static void mix(void)
{
    uint64_t to = now * SOUND_RATE / IPS;
    int more = rich_on();

    if (mixed < to)
        own_find();

    for (; mixed < to; mixed++) {
        int32_t sum = 0, chip[2] = { 0, 0 };
        float all[2] = { 0, 0 };
        int i;
        for (i = 0; i < many; i++) {
            struct sample *s = &samples[i];
            uint32_t p = (uint32_t)s->at;
            int a, b;
            if (s->state != PLAYING || p >= s->size)
                continue;
            a = M[s->address + p] - 128;
            b = p + 1 < s->size ? M[s->address + p + 1] - 128 : 0;
            if (more) {
                rich_effect(all, (a + (b - a) * (s->at - p)) * s->volume, &manner[i]);
                s->at += (double)s->rate / SOUND_RATE * manner[i].speed;
                continue;
            }
            sum += (int32_t)((a + (b - a) * (s->at - p)) * s->volume);
            s->at += (double)s->rate / SOUND_RATE;
        }
        /* A sample at full volume is 3/8 of the range, the chip at 3/4: as loud to each other as
         * on a Sound Blaster 16 in DOSBox, with room for all of it */
        song_sample(chip);
        if (more)
            rich_mix(all, chip, ring[ring_in % RING]);
        for (i = 0; i < 2 && !more; i++)
            ring[ring_in % RING][i] = level(sum, chip[i]);
        if (sound_wav)
            fwrite(ring[ring_in % RING], sizeof ring[0], 1, sound_wav);
        ring_in++;
        if (ring_in - ring_out > RING)
            ring_out = ring_in - RING;
    }
}

int sound_take(int16_t *out, int frames)
{
    int n = 0;

    mix();
    for (; n < frames && ring_out != ring_in; n++, ring_out++)
        memcpy(out + n * 2, ring[ring_out % RING], sizeof ring[0]);
    return n;
}

/* ---------------------------------------------------------------- the model */

static void event(const char *what, const char *form, int a, int b, int c, int d)
{
    if (!sound_log)
        return;
    fprintf(sound_log, "%6d %8d %-14s ", (int)(now * 60 / IPS), (int)(now * 1000 / IPS), what);
    fprintf(sound_log, form, a, b, c, d);
    fputc('\n', sound_log);
}

/* how long song `number` of an XMI file is, in its 120 Hz ticks */
static uint32_t vlq(const uint8_t *b, uint32_t *i)
{
    uint32_t v = 0, c;
    do {
        c = b[(*i)++];
        v = v << 7 | (c & 0x7F);
    } while (c & 0x80);
    return v;
}

/* where song `number`'s events are in an XMI file; their size, 0 for no such song */
static uint32_t song_find(const uint8_t *b, uint32_t size, uint32_t number, uint32_t *at)
{
    uint32_t i = 0, n;

    for (;; i += 8 + n) {
        while (i + 8 < size && memcmp(b + i, "EVNT", 4))
            i++;
        if (i + 8 >= size)
            return 0;
        n = (uint32_t)b[i + 4] << 24 | b[i + 5] << 16 | b[i + 6] << 8 | b[i + 7];
        if (n > size - i - 8)
            n = size - i - 8;
        if (!number--)
            break;
    }
    *at = i + 8;
    return n;
}

static uint32_t song_ticks(const uint8_t *b, uint32_t i, uint32_t end)
{
    uint32_t n, ticks = 0;

    while (i < end) {
        uint32_t c = b[i++];
        if (c < 0x80)
            ticks += c;
        else if (c == 0xFF) {
            uint32_t kind = b[i++];
            n = vlq(b, &i);
            i += n;
            if (kind == 0x2F)
                break;
        } else if (c == 0xF0 || c == 0xF7) {
            n = vlq(b, &i);
            i += n;
        } else if ((c & 0xF0) == 0x90) {        /* key, velocity, then the note's length */
            i += 2;
            vlq(b, &i);
        } else
            i += (c & 0xE0) == 0xC0 ? 1 : 2;
    }
    return ticks;
}

uint64_t sound_due(void)
{
    uint64_t due = ~0ull;
    int i;

    for (i = 0; i < many; i++)
        if (samples[i].state == PLAYING && samples[i].end < due)
            due = samples[i].end;
    if (song.state == PLAYING && song.end < due)
        due = song.end;
    return due;
}

void sound_update(void)
{
    int i;

    mix();
    for (i = 0; i < many; i++)
        if (samples[i].state == PLAYING && samples[i].end <= now) {
            struct sample *s = &samples[i];
            s->state = DONE;                    /* a slower one isn't at its end yet */
            if (manner[i].speed < 1 && rich_on() && s->at < s->size)
                rich_voice(M + s->address, s->size, s->at, (double)s->rate / SOUND_RATE * manner[i].speed,
                           s->volume, &manner[i]);
            if (samples[i].callback && waiting_count < 32) {
                waiting[waiting_count].callback = samples[i].callback;
                waiting[waiting_count++].handle = HANDLES + 0x100 + 0x40 * i;
            }
        }
    if (song.state == PLAYING && song.end <= now) {
        if (--song.loops)
            song.end += song.length;
        else {
            song.state = DONE;
            event("song end", "", 0, 0, 0, 0);
        }
    }
}

void sound_callbacks(void)
{
    int i, n = waiting_count;
    uint32_t callback[32], handle[32];

    for (i = 0; i < n; i++) {
        callback[i] = waiting[i].callback;
        handle[i] = waiting[i].handle;
    }
    for (i = 0; i < n; i++)
        interrupt(callback[i], WITH_ARGUMENT, handle[i]);
    waiting_count = 0;
}

static void song_init(uint32_t address, uint32_t number)
{
    uint32_t n, size = 0;

    for (n = 0; n < 8; n++)
        if (mem32(SONG_TABLE + 8 * n) == address) {
            size = mem32(SONG_TABLE + 8 * n + 4);
            break;
        }
    song.state = DONE;
    song.size = address + (uint64_t)size < MEM_SIZE ? song_find(M + address, size, number, &n) : 0;
    song.events = address + n;
    song.length = song.size
                  ? (uint64_t)song_ticks(M, song.events, song.events + song.size) * IPS / 120 : 0;
    song.loops = 1;
    song.end = ~0ull;
}

uint32_t sound_call(const char *name)
{
    uint32_t i = (arg(0) - HANDLES - 0x100) / 0x40;
    struct sample *s = i < (uint32_t)many ? &samples[i] : 0;

#define IS(n) !strcmp(name, "AIL_" n)
    mix();                          /* up to now with things as they were */
    if (IS("install_DIG_INI")) return HANDLES;
    if (IS("install_MDI_INI")) return HANDLES + 0x10;
    if (IS("allocate_sample_handle")) {
        if (many == SAMPLES)
            return 0;
        samples[many].state = DONE;
        samples[many].rate = 11025;
        samples[many].volume = 127;
        return HANDLES + 0x100 + 0x40 * many++;
    }
    if (IS("allocate_sequence_handle")) {
        song.state = DONE;
        song.volume = 127;
        song.loops = 1;
        song.end = ~0ull;
        return HANDLES + 0x1000;
    }
    if (s) {
        if (IS("init_sample")) {
            s->state = DONE;
            s->callback = 0;
            s->volume = 127;
            s->rate = 11025;
        } else if (IS("set_sample_address")) {
            s->address = arg(1);
            s->size = arg(2);
            if ((uint64_t)s->address + s->size > MEM_SIZE)
                s->size = 0;
        } else if (IS("set_sample_playback_rate"))
            s->rate = arg(1);
        else if (IS("set_sample_volume"))
            s->volume = (int)arg(1);
        else if (IS("register_EOS_callback")) {
            uint32_t old = s->callback;
            s->callback = arg(1);
            return old;
        } else if (IS("start_sample")) {
            s->state = PLAYING;
            s->at = 0;
            if (asked)
                rich_manner(&manner[i], sound_from);
            asked = 0;
            s->end = now + (uint64_t)s->size * IPS / (s->rate ? s->rate : 1);
            event("sound", "handle %d, %d bytes, %d Hz, volume %d", (int)i, (int)s->size,
                  (int)s->rate, s->volume);
        } else if (IS("end_sample")) {
            if (s->state == PLAYING)
                event("sound stop", "handle %d", (int)i, 0, 0, 0);
            s->state = DONE;
        } else if (IS("sample_status")) {
            sound_update();
            return (uint32_t)s->state;
        }
        return 0;
    }
    if (IS("init_sequence")) {
        music_stop();
        track_stop();
        song_init(arg(1), arg(2));
        return 1;
    }
    if (IS("start_sequence")) {
        song.state = PLAYING;
        song.end = song.length ? now + song.length : ~0ull;
        if (song.size)
            music_start(M + song.events, song.size, song.loops);
        own_again = 0;
        if (own_music)
            track_start(M + song.events, song.size, (int)mem32(STAGE), 0);
        event("song", "%d ms", (int)(song.length * 1000 / IPS), 0, 0, 0);
    } else if (IS("set_sequence_loop_count")) {
        song.loops = arg(1) ? arg(1) : 1u << 30;
        music_loops(arg(1));
        event("song loops", "%d", (int)arg(1), 0, 0, 0);
    } else if (IS("set_sequence_volume")) {
        if (song.volume != (int)arg(1))
            event("song volume", "%d over %d ms", (int)arg(1), (int)arg(2), 0, 0);
        song.volume = (int)arg(1);
        music_volume((int)arg(1), (int)arg(2));
    } else if (IS("sequence_volume"))
        return (uint32_t)song.volume;
    else if (IS("sequence_status")) {
        sound_update();
        return (uint32_t)song.state;
    } else if (IS("end_sequence")) {
        if (song.state == PLAYING || song.state == HELD)
            event("song stop", "", 0, 0, 0, 0);
        song.state = DONE;
        music_stop();
        track_stop();
    } else if (IS("stop_sequence")) {
        music_pause(1);
        song.left = song.end == ~0ull ? ~0ull : song.end - now;
        song.state = HELD;
        event("song pause", "", 0, 0, 0, 0);
    } else if (IS("resume_sequence") && song.state == HELD) {
        music_pause(0);
        song.state = PLAYING;
        song.end = song.left == ~0ull ? ~0ull : now + song.left;
        event("song resume", "", 0, 0, 0, 0);
    }
    return 0;
}

void sound_state(state_part *part, int loading)
{
#define PART(x) part(&x, sizeof x)
    PART(samples);
    PART(many);
    PART(song);
    PART(waiting);
    PART(waiting_count);
    PART(mixed);
    PART(chip_a);
    PART(chip_b);
    PART(chip_at);
    PART(chip_until);
    music_state(part, loading, M);
    opl_state(part);
    if (loading) {
        own_again = 1;
        rich_silence();
    }
    if (loading)
        ring_out = ring_in;                     /* not yet heard, and now never */
}
