/* The player's own music. The game says which song it plays only by where it is in memory, so it's
 * known by its contents: the XMI files in the game's folder are compared with it. A file for it has the
 * song's name (snow.ogg for SNOW.XMI) or the stage's or screen's (chillpenguin.ogg). */
#include "log.h"
#include "machine.h"
#include "tracks.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define STB_VORBIS_HEADER_ONLY
#define STB_VORBIS_NO_PUSHDATA_API
#define STB_VORBIS_NO_STDIO
#include "decoders/stb_vorbis.h"
#define DR_FLAC_NO_STDIO
#include "decoders/dr_flac.h"
#define MINIMP3_NO_STDIO
#include "decoders/minimp3_ex.h"

#define RATE 44100
#define BLOCK 1024

static const struct { const char *song, *name; } songs[] = {
    { "OPENING", "highway" }, { "OCEAN", "launchoctopus" }, { "SNOW", "chillpenguin" },
    { "ROAD", "armoredarmadillo" }, { "FACTORY", "flamemammoth" }, { "SKY", "stormeagle" },
    { "TOWER", "boomerkuwanger" }, { "POWER", "sparkmandrill" }, { "FOREST", "stingchameleon" },
    { "UNDER", "sigma.1" }, { "CITY", "sigma.2" }, { "BOSS", "sigma.3" }, { "LAST", "sigma.4" },
    { "TITLE", "title" }, { "S_SEL", "select" }, { "S_SELB", "select.sigma" }, { "ST_BOSS", "boss" },
    { "ENDING", "ending" }, { "STAFF", "credits" }, { "ZERO", "zero" }, { "WEP_GET", "weapon" },
    { "S_CLR", "clear" }, { "SHIGMA_A", 0 }, { "SHIGMA_B", 0 }, { "BOSS_APP", 0 }, { "OP_BOSS", 0 },
    { "OP_TALK", 0 }, { "PASS", 0 }, { "S_DEMO", 0 }, { "DR_2", 0 }, { "LABO", 0 }, { "ST_B_PRE", 0 },
};
#define SONGS ((int)(sizeof songs / sizeof *songs))

static char folders[2][1200];

static struct {
    int kind;                       /* 0: none */
    uint8_t *file;
    size_t size;
    stb_vorbis *ogg;
    drflac *flac;
    mp3dec_ex_t *mp3;
    const uint8_t *wav;             /* its samples */
    int wav_bits;
    uint64_t at;                    /* of the WAV */
    int rate, channels;
    uint64_t length, loop, end;     /* in its samples; end: where it goes back to loop */
    uint64_t passed;
    int16_t block[BLOCK][2];
    int have, used;
    int32_t a[2], b[2];
    double part;
    int over;
    char name[40];
} track;
enum { OGG = 1, FLAC, MP3, WAV };

void tracks_folders(const char *first, const char *second)
{
    snprintf(folders[0], sizeof folders[0], "%s", first);
    snprintf(folders[1], sizeof folders[1], "%s", second);
}

int track_on(void) { return track.kind != 0; }
const char *track_name(void) { return track.name; }

void track_stop(void)
{
    if (track.ogg)
        stb_vorbis_close(track.ogg);
    if (track.flac)
        drflac_close(track.flac);
    if (track.mp3)
        mp3dec_ex_close(track.mp3);
    free(track.mp3);
    free(track.file);
    memset(&track, 0, sizeof track);
}

static uint8_t *file_read(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    uint8_t *all = 0;
    long n;

    if (!f)
        return 0;
    if (!fseek(f, 0, SEEK_END) && (n = ftell(f)) > 0 && n < 1 << 29 && (all = malloc((size_t)n))) {
        rewind(f);
        *size = fread(all, 1, (size_t)n, f);
    }
    fclose(f);
    return all;
}

/* ---------------------------------------------------------------- the files */

/* LOOPSTART, LOOPLENGTH and LOOPEND, as many programs write them */
static void comment(const char *s, size_t n, uint64_t *length)
{
    char text[40];

    if (n >= sizeof text)
        return;
    memcpy(text, s, n);
    text[n] = 0;
    for (n = 0; text[n] && text[n] != '='; n++)
        if (text[n] >= 'a' && text[n] <= 'z')
            text[n] -= 32;
    if (!strncmp(text, "LOOPSTART=", 10))
        track.loop = strtoull(text + 10, 0, 10);
    else if (!strncmp(text, "LOOPEND=", 8))
        track.end = strtoull(text + 8, 0, 10);
    else if (!strncmp(text, "LOOPLENGTH=", 11))
        *length = strtoull(text + 11, 0, 10);
}

static void flac_comments(void *length, drflac_metadata *m)
{
    drflac_vorbis_comment_iterator i;
    drflac_uint32 n;
    const char *s;

    if (m->type != DRFLAC_METADATA_BLOCK_TYPE_VORBIS_COMMENT)
        return;
    drflac_init_vorbis_comment_iterator(&i, m->data.vorbis_comment.commentCount, m->data.vorbis_comment.pComments);
    while ((s = drflac_next_vorbis_comment(&i, &n)))
        comment(s, n, length);
}

static uint32_t le(const uint8_t *p, int n) { return n ? p[0] | le(p + 1, n - 1) << 8 : 0; }

/* PCM of 8, 16 or 24 bits, or floats; the loop of its "smpl" */
static int wav_open(void)
{
    const uint8_t *p = track.file, *end = p + track.size;
    int form = 0;

    if (track.size < 12 || memcmp(p, "RIFF", 4) || memcmp(p + 8, "WAVE", 4))
        return 0;
    for (p += 12; end - p >= 8; ) {
        uint32_t n = le(p + 4, 4);
        const uint8_t *d = p + 8;
        if (n > (size_t)(end - d))
            n = (uint32_t)(end - d);
        if (!memcmp(p, "fmt ", 4) && n >= 16) {
            form = (int)le(d, 2);
            if (form == 0xFFFE && n >= 26)
                form = (int)le(d + 24, 2);
            track.channels = (int)le(d + 2, 2);
            track.rate = (int)le(d + 4, 4);
            track.wav_bits = (int)le(d + 14, 2);
        } else if (!memcmp(p, "smpl", 4) && n >= 60 && le(d + 28, 4)) {
            track.loop = le(d + 44, 4);
            track.end = (uint64_t)le(d + 48, 4) + 1;
        } else if (!memcmp(p, "data", 4) && track.channels > 0 && track.wav_bits >= 8) {
            track.wav = d;
            track.length = n / (uint32_t)(track.channels * (track.wav_bits / 8));
        }
        if ((size_t)(end - d) < (size_t)n + (n & 1))
            break;
        p = d + n + (n & 1);
    }
    return track.wav && ((form == 1 && (track.wav_bits == 8 || track.wav_bits == 16 || track.wav_bits == 24)) ||
                         (form == 3 && track.wav_bits == 32));
}

static int wav_read(int16_t *out, int frames)
{
    int n, c, size = track.wav_bits / 8;

    for (n = 0; n < frames && track.at < track.length; n++, track.at++)
        for (c = 0; c < 2; c++) {
            const uint8_t *p = track.wav + (track.at * (uint64_t)track.channels + (track.channels > 1 ? (uint64_t)c : 0)) * (uint64_t)size;
            if (size == 1)
                *out++ = (int16_t)((p[0] - 128) * 256);
            else if (size == 4) {
                float f;
                memcpy(&f, p, 4);
                *out++ = (int16_t)(f >= 1 ? 32767 : f > -1 ? f * 32767 : -32767);
            } else
                *out++ = (int16_t)(p[size - 2] | p[size - 1] << 8);
        }
    return n;
}

static int open_as(const char *path, int kind)
{
    uint64_t length = 0;
    int i, wrong = 0, good = 1;

    if (!(track.file = file_read(path, &track.size)))
        return 0;
    track.kind = kind;
    if (kind == OGG && (track.ogg = stb_vorbis_open_memory(track.file, (int)track.size, &wrong, 0))) {
        stb_vorbis_info v = stb_vorbis_get_info(track.ogg);
        stb_vorbis_comment c = stb_vorbis_get_comment(track.ogg);
        track.rate = (int)v.sample_rate;
        track.channels = v.channels;
        track.length = stb_vorbis_stream_length_in_samples(track.ogg);
        for (i = 0; i < c.comment_list_length; i++)
            comment(c.comment_list[i], strlen(c.comment_list[i]), &length);
    } else if (kind == FLAC && (track.flac = drflac_open_memory_with_metadata(track.file, track.size, flac_comments, &length, 0))) {
        track.rate = (int)track.flac->sampleRate;
        track.channels = track.flac->channels;
        track.length = track.flac->totalPCMFrameCount;
    } else if (kind == MP3 && (track.mp3 = calloc(1, sizeof *track.mp3)) &&
               !mp3dec_ex_open_buf(track.mp3, track.file, track.size, MP3D_SEEK_TO_SAMPLE)) {
        track.rate = track.mp3->info.hz;
        track.channels = track.mp3->info.channels;
        track.length = track.channels ? track.mp3->samples / (uint64_t)track.channels : 0;
    } else if (kind == WAV)
        good = wav_open();
    if (track.rate < 4000 || track.rate > 400000 || track.channels < 1 || track.channels > 8 || !track.length || !good) {
        note("can't play %s", short_path(path));
        track_stop();
        return 0;
    }
    if (length)
        track.end = track.loop + length;
    if (!track.end || track.end > track.length)
        track.end = track.length;
    if (track.loop >= track.end)
        track.loop = 0;
    return 1;
}

static int decode(int16_t (*out)[2], int frames)
{
    static int16_t many[BLOCK * 8];
    int n = 0, i, c = track.channels;

    if (track.kind == WAV)
        return wav_read(out[0], frames);
    if (track.kind == OGG)
        n = stb_vorbis_get_samples_short_interleaved(track.ogg, c, many, frames * c);
    else if (track.kind == FLAC)
        n = (int)drflac_read_pcm_frames_s16(track.flac, (drflac_uint64)frames, many);
    else if (track.kind == MP3)
        n = (int)mp3dec_ex_read(track.mp3, many, (size_t)(frames * c)) / c;
    for (i = 0; i < n; i++) {
        out[i][0] = many[i * c];
        out[i][1] = many[i * c + (c > 1)];
    }
    return n;
}

static void seek(uint64_t to)
{
    if (track.kind == OGG)
        stb_vorbis_seek(track.ogg, (unsigned)to);
    else if (track.kind == FLAC)
        drflac_seek_to_pcm_frame(track.flac, to);
    else if (track.kind == MP3)
        mp3dec_ex_seek(track.mp3, to * (uint64_t)track.channels);
    track.at = to;
    track.passed = to;
    track.have = track.used = 0;
}

/* ---------------------------------------------------------------- playing */

static void next(int again)
{
    int tries = 0;

    memcpy(track.a, track.b, sizeof track.a);
    while (track.used == track.have) {
        uint64_t left = track.end > track.passed ? track.end - track.passed : 0;
        track.used = track.have = 0;
        if (left)
            track.have = decode(track.block, left < BLOCK ? (int)left : BLOCK);
        track.passed += (uint64_t)track.have;
        if (track.have <= 0) {
            track.have = 0;
            if (!again || tries++) {
                track.over = 1;
                track.b[0] = track.b[1] = 0;
                return;
            }
            seek(track.loop);
        }
    }
    track.b[0] = track.block[track.used][0];
    track.b[1] = track.block[track.used++][1];
}

void track_sample(int32_t out[2], int again)
{
    int i;

    for (track.part += (double)track.rate / RATE; track.part >= 1; track.part--)
        if (track.over)
            memset(track.a, 0, sizeof track.a), memset(track.b, 0, sizeof track.b);
        else
            next(again);
    for (i = 0; i < 2; i++)
        out[i] = (int32_t)(track.a[i] + (track.b[i] - track.a[i]) * track.part);
}

static int find(const char *name)
{
    static const char *const ends[] = { "ogg", "flac", "mp3", "wav" };
    char path[2500];
    int i, k;

    for (i = 0; i < 2; i++)
        for (k = 0; k < 4 && folders[i][0]; k++) {
            snprintf(path, sizeof path, "%s/%s.%s", folders[i], name, ends[k]);
            if (open_as(path, k + 1)) {
                snprintf(track.name, sizeof track.name, "%s.%s", name, ends[k]);
                return 1;
            }
        }
    return 0;
}

/* the song's name, by the game's files, which are read once */
static int which(const uint8_t *events, uint32_t size)
{
    static uint8_t *file[SONGS];
    static size_t length[SONGS];
    static int known;
    char name[20], path[1300];
    int i;
    size_t k;

    for (i = 0; i < SONGS && !known; i++) {
        snprintf(name, sizeof name, "XMI\\%s.XMI", songs[i].song);
        file[i] = file_read(game_path(name, path, sizeof path), &length[i]);
    }
    known = 1;
    for (i = 0; i < SONGS; i++)
        for (k = 0; file[i] && k + size <= length[i]; k++)
            if (file[i][k] == events[0] && !memcmp(file[i] + k, events, size))
                return i;
    return -1;
}

int track_start(const uint8_t *events, uint32_t size, int stage, double seconds)
{
    char name[40];
    int i, n, found;
    uint64_t to;

    track_stop();
    if (!size || (!folders[0][0] && !folders[1][0]) || (i = which(events, size)) < 0)
        return 0;
    for (n = 0; songs[i].song[n]; n++)
        name[n] = songs[i].song[n] >= 'A' && songs[i].song[n] <= 'Z' ? songs[i].song[n] + 32 : songs[i].song[n];
    name[n] = 0;
    found = 0;
    if (!strcmp(name, "st_boss") && stage >= 1 && stage <= 8) {
        char own[40];
        snprintf(own, sizeof own, "boss.%s", songs[stage].name);    /* the first are in the stages' order */
        found = find(own);
    }
    if (!found && songs[i].name)
        found = find(songs[i].name);
    if (!found && !find(name))
        return 0;
    to = (uint64_t)(seconds * track.rate);
    if (to >= track.end)
        to = track.loop + (to - track.loop) % (track.end - track.loop);
    if (to)
        seek(to);
    next(1);
    return 1;
}
