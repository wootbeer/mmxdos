/* mmxdos-check: the game without a window, for tests: runs an input script and writes what's left:
 *
 *   mmxdos-check GAME_FOLDER FRAMES [-i SCRIPT] [-c | -C | -v] [-t TIMES[,ROUTINE]] [-m MEMORY_FILE] [-A SOUND_LOG] [-p PICTURE.ppm]
 *       [-w | -a WIDE.ppm] [-W SOUND.wav] [-S FRAME STATE_FILE]
 *
 * -c runs the routines that are C as C; -C but those that wait; -v checks each of their calls against the original.
 * -L writes the calls the game makes to a file: the same with -c and -C, but for how often it looks at a key.
 * -w draws the stages wide too, and compares the middle with the game's own.
 * -a is the same with the Wide mode's play: what's at the sides is active.
 * -S saves the state at a frame; at the end it loads that and plays on to the end again, also by
 * rewinding, and compares everything.
 * -X 0101... switches on extras (extras.h), in their order; -G FRAME STAGE goes to a stage, -1 to this one again.
 * -R WHICH VALUE sets a sound extra (rich.h), -M FOLDER has the music from files there (tracks.h), -F FOLDER
 * on the SoundFont there (midi.h).
 * -H N has the energy bars of -w's picture as wide.h has them. -I FILE: then the 120 pictures of the next
 * half second with smooth motion, 448 x 200 of three bytes a pixel.
 * -D FOLDER saves the art seen (pack.h); -P FOLDER FILE draws the last picture with the art there.
 * -V 0101... draws visual effects (visual.h), in their order: for -p and the hash.
 * It prints the same hash of the screen as rig/run.py for the same run. */
#include "script.h"
#include "state.h"
#include "wide.h"
#include "extras.h"
#include "rich.h"
#include "midi.h"
#include "tracks.h"
#include "visual.h"
#include "pack.h"
#include "stretch.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* the sound of the whole run to a WAV file */
static void wav_start(const char *name)
{
    static const uint8_t head[44] = "RIFF    WAVEfmt \20\0\0\0\1\0\2\0\x44\xAC\0\0\x10\xB1\2\0\4\0\20\0data";

    if ((sound_wav = fopen(name, "wb")))
        fwrite(head, 1, 44, sound_wav);
}

static void wav_end(void)
{
    int16_t last[2];
    uint32_t size, riff;

    sound_take(last, 1);                        /* what is still to be mixed */
    size = (uint32_t)ftell(sound_wav) - 44;
    riff = size + 36;
    fseek(sound_wav, 4, SEEK_SET);
    fwrite(&riff, 4, 1, sound_wav);
    fseek(sound_wav, 40, SEEK_SET);
    fwrite(&size, 4, 1, sound_wav);
    fclose(sound_wav);
}

static uint8_t *state_now(void)
{
    uint8_t *s = malloc(state_size());

    state_take(s);
    return s;
}

static void compare(const char *how, const uint8_t *a, uint64_t end)
{
    uint8_t *b;
    size_t i, n = 0, first = 0;

    script_seek();
    machine_run(end);
    b = state_now();
    for (i = 0; i < state_size(); i++)
        if (a[i] != b[i] && !n++)
            first = i;
    printf("%s: %d bytes of %d differ", how, (int)n, (int)state_size());
    if (n)
        printf(", first %#x", (unsigned)first);
    puts("");
    free(b);
}

static void check_states(uint64_t from, uint64_t end, const char *file)
{
    uint8_t *a;
    const char *wrong;
    int back = 0;

    machine_run(from);
    while (!state_ready() && now < end && !cpu_stopped)
        machine_run(now + FRAME);
    from = now;
    if (!state_save(file)) {
        printf("can't write %s\n", file);
        return;
    }
    machine_run(end);
    a = state_now();
    if ((wrong = state_load(file)) || now != from)
        printf("state: %s\n", wrong ? wrong : "another time");
    compare("state", a, end);
    state_load(file);                           /* and in small steps, then all the way back */
    script_seek();
    for (rewind_keep(); now < end && !cpu_stopped;) {
        machine_run(now + FRAME < end ? now + FRAME : end);
        rewind_keep();
    }
    printf("rewind: %d steps, %d KB each\n", (int)rewind_steps,
           (int)(rewind_bytes / 1024 / (rewind_steps ? rewind_steps : 1)));
    while (rewind_back())
        back++;
    if (now != from)
        printf("rewind: %d steps back, to another time\n", back);
    compare("rewind", a, end);
    free(a);
}

/* the stage with art from files, and whether it's the game's picture where it has none */
static void show_large(const char *path)
{
    static uint8_t index[200 * WIDE_W];
    static uint32_t out[200 * WIDE_W * 16];
    uint32_t colour[256];
    int i, k = pack_large(), left, right, active[2], shown = wide_indexes(index, WIDE_SIDE, &left, &right, active, 0), wrong = 0;
    FILE *f = fopen(path, "wb");

    for (i = 0; i < 256; i++)
        colour[i] = 0xFF000000u | (uint32_t)(vga_dac[i * 3] * 255 / 63) << 16 | (uint32_t)(vga_dac[i * 3 + 1] * 255 / 63) << 8 |
                    (uint32_t)(vga_dac[i * 3 + 2] * 255 / 63);
    wide_large(out, WIDE_SIDE, k, colour, 0);
    wide_large(out, WIDE_SIDE, k, colour, 1);
    for (i = 0; i < 200 * WIDE_W; i++)
        wrong += i % WIDE_W >= left && i % WIDE_W < WIDE_W - right &&
                 out[i / WIDE_W * k * WIDE_W * k + i % WIDE_W * k] != colour[index[i]];
    printf("art: %d files, %d times as large; %d pixels not as the game's%s\n", pack_files(), k, wrong,
           shown == 2 ? "" : " (not a stage now)");
    if (!f)
        return;
    fprintf(f, "P6 %d %d 255\n", WIDE_W * k, 200 * k);
    for (i = 0; i < 200 * WIDE_W * k * k; i++) {
        uint8_t c[3] = { (uint8_t)(out[i] >> 16), (uint8_t)(out[i] >> 8), (uint8_t)out[i] };
        fwrite(c, 1, 3, f);
    }
    fclose(f);
}

/* half a second more, 120 pictures of it: the stage as it's drawn with smooth motion */
static void run_between(const char *path)
{
    static uint8_t index[200 * WIDE_W], rgb[200 * WIDE_W * 3];
    FILE *f = fopen(path, "wb");
    int k, i, left, right, active[2];

    for (k = 0; f && k < 120; k++) {
        machine_run(now + IPS / 240);
        i = wide_indexes(index, WIDE_SIDE, &left, &right, active, 0);
        if (k % 10 == 0)
            printf("%d%s %.2f\n", k, i == 2 ? "" : " (not drawn again)", wide_part);
        for (i = 0; i < 200 * WIDE_W * 3; i++)
            rgb[i] = vga_dac[index[i / 3] * 3 + i % 3] * 255 / 63;
        fwrite(rgb, 1, sizeof rgb, f);
    }
    if (f)
        fclose(f);
}

/* a frame at a time, the effects drawn over each */
static uint32_t drawn[320 * 200];
static void run_drawn(uint64_t end)
{
    static uint8_t index[64000];
    int i;

    vga_shown = visual_note;
    while (now < end && !cpu_stopped) {
        machine_run(now + FRAME < end ? now + FRAME : end);
        vga_indexes(index);
        for (i = 0; i < 64000; i++) {
            const uint8_t *c = vga_dac + index[i] * 3;
            drawn[i] = 0xFF000000u | (uint32_t)(c[0] * 255 / 63) << 16 | (uint32_t)(c[1] * 255 / 63) << 8 | c[2] * 255 / 63;
        }
        visual_draw(drawn, 320, 0, !machine_in_menu(), 1 / 60.0f);
        visual_move(drawn, 320, 200, 1);
        visual_rumble();
    }
}

int main(int argc, char **argv)
{
    static uint8_t index[64000], rgb[64000 * 3];
    char path[1200], sum[41];
    const char *memory = 0, *picture = 0, *wav = 0, *state = 0, *wide = 0, *play = 0, *only = 0, *error;
    uint64_t state_at = 0;
    clock_t t;
    const char *extras = 0, *looks = 0, *between = 0, *dump = 0, *pack = 0, *large = 0;
    uint64_t go_at = 0;
    int i, k, bad, times = 0, go_to = 0;

    if (argc < 3) {
        fprintf(stderr, "mmxdos-check GAME_FOLDER FRAMES [-i SCRIPT] [-c | -C | -v] [-m MEMORY] [-A LOG] [-p PPM] [-w | -a PPM] [-W WAV] [-S FRAME FILE]\n");
        return 2;
    }
    M = calloc(1, MEM_SIZE);
    for (i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "-c"))
            use_c = 1;
        else if (!strcmp(argv[i], "-C"))
            use_c = 1, use_waits = 0;
        else if (!strcmp(argv[i], "-v"))
            use_c = check_c = 1;
        else if (i + 1 == argc)
            return 2;
        else if (!strcmp(argv[i], "-t")) {
            times = atoi(argv[++i]);            /* TIMES or TIMES,ROUTINE or TIMES,K/N */
            only = strchr(argv[i], ',');
            only = only ? only + 1 : 0;
        }
        else if (!strcmp(argv[i], "-i")) {
            if ((bad = script_load(argv[++i]))) {
                fprintf(stderr, bad < 0 ? "no %s\n" : "%s: line %d is wrong\n", argv[i], bad);
                return 2;
            }
        } else if (!strcmp(argv[i], "-m")) memory = argv[++i];
        else if (!strcmp(argv[i], "-p")) picture = argv[++i];
        else if (!strcmp(argv[i], "-H")) wide_hud = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-D")) dump = argv[++i];
        else if (!strcmp(argv[i], "-P")) pack = argv[++i], large = argv[++i];
        else if (!strcmp(argv[i], "-I")) between = argv[++i];
        else if (!strcmp(argv[i], "-w")) wide = argv[++i];
        else if (!strcmp(argv[i], "-a")) wide = play = argv[++i];
        else if (!strcmp(argv[i], "-S") && i + 2 < argc) {
            state_at = strtoull(argv[++i], 0, 10) * FRAME;
            state = argv[++i];
        } else if (!strcmp(argv[i], "-W")) wav = argv[++i];
        else if (!strcmp(argv[i], "-X"))
            for (extras = argv[++i], k = 0; k < EXTRAS && extras[k]; k++)
                extra[k] = extras[k] - '0';
        else if (!strcmp(argv[i], "-R") && i + 2 < argc)
            rich[atoi(argv[i + 1])] = atoi(argv[i + 2]), i += 2;
        else if (!strcmp(argv[i], "-F")) midi_folders(argv[++i], ""), midi_use(1);
        else if (!strcmp(argv[i], "-M")) tracks_folders(argv[++i], ""), sound_own_music(1);
        else if (!strcmp(argv[i], "-V"))
            for (looks = argv[++i], k = 0; k < VISUALS && looks[k]; k++)
                visual[k] = looks[k] - '0';
        else if (!strcmp(argv[i], "-G") && i + 2 < argc) {
            go_at = strtoull(argv[++i], 0, 10) * FRAME;
            go_to = atoi(argv[++i]);
        } else if (!strcmp(argv[i], "-L")) call_log = fopen(argv[++i], "w");
        else if (!strcmp(argv[i], "-A")) sound_log = fopen(argv[++i], "w");
    }
    snprintf(path, sizeof path, "%s/MMXRUN.EXE", argv[1]);
    if ((error = exe_load(path))) {
        fprintf(stderr, "%s\n", error);
        return 1;
    }
    machine_start(argv[1]);
    wide_smooth = between != 0;
    if (dump || pack) {
        pack_folders(pack ? pack : "", "", dump ? dump : "");
        pack_dump = dump != 0;
        pack_on = pack != 0;
        wide_art = 1;
        pack_look();
    }
    if (wide || dump || pack || between || wide_hud)
        wide_on(play ? WIDE_PLAY : WIDE_BRIGHT);
    if (extras)
        extras_start();
    t = clock();
    if (wav && !sound_music())
        fprintf(stderr, "no SAMPLE.OPL: no music\n");
    if (wav)
        wav_start(wav);
    if (state) {
        sound_music();
        check_states(state_at, (uint64_t)strtoull(argv[2], 0, 10) * FRAME, state);
    } else {
        if (go_at) {
            machine_run(go_at);
            printf("go to %d: %s\n", go_to, extras_go(go_to) ? "yes" : "no");
        }
        if (looks)
            run_drawn((uint64_t)strtoull(argv[2], 0, 10) * FRAME);
        machine_run((uint64_t)strtoull(argv[2], 0, 10) * FRAME);
    }
    if (sound_wav)
        wav_end();
    if (track_on())
        printf("music: %s\n", track_name());
    vga_indexes(index);
    for (i = 0; i < 64000 * 3; i++)
        rgb[i] = vga_dac[index[i / 3] * 3 + i % 3] * 255 / 63;
    for (i = 0; looks && i < 64000 * 3; i++)
        rgb[i] = (uint8_t)(drawn[i / 3] >> (16 - 8 * (i % 3)));
    sha1_hex(rgb, sizeof rgb, sum);
    if (extras && (k = extras_cleared(&go_to)))
        printf("stage %d cleared, %d ticks\n", go_to, k);
    printf("%d frames in %.1f s, %d million instructions; eip %#x; screen %.12s%s\n",
           (int)(now / FRAME), (double)(clock() - t) / CLOCKS_PER_SEC, (int)(cpu_ran / 1000000),
           cpu.ip, sum, machine_in_menu() ? " (menu)" : "");
    if (cpu_stopped)
        printf("stopped: %s\n", cpu_why);
    if (times)
        try_routines(times, only, (uint32_t)(now / FRAME));
    if (check_c) {
        int called = 0;
        for (i = 0, bad = 0; i < c_routines(); i++) {
            called += c_checked[i] != 0;
            if (c_wrong[i]) {
                bad++;
                printf("  %s: %u of %u calls differ, first at %#x\n", c_name(i), c_wrong[i],
                       c_checked[i], c_wrong_at[i]);
            }
        }
        if (getenv("MMX_CALLED"))
            for (i = 0; i < c_routines(); i++)
                if (c_checked[i])
                    printf("called %s %u\n", c_name(i), c_checked[i]);
        printf("C: %d of %d routines called, %d differ\n", called, c_routines(), bad);
    }
    if (memory) {
        FILE *f = fopen(memory, "wb");
        fwrite(M, 1, VGA, f);
        fclose(f);
    }
    if (picture) {
        FILE *f = fopen(picture, "wb");
        fprintf(f, "P6 320 200 255\n");
        fwrite(rgb, 1, sizeof rgb, f);
        fclose(f);
    }
    if (dump)
        printf("%d pictures saved\n", pack_dumped());
    if (pack || dump)
        printf("other screens: %u frames, %u pixels not of the art\n", screen_frames, screen_wrong);
    if (pack)
        show_large(large);
    if (between)
        run_between(between);
    if (wide) {
        static uint8_t out[200 * WIDE_W], colours[200 * WIDE_W * 3];
        FILE *f = fopen(wide, "wb");
        int left, right, active[2], shown = wide_indexes(out, WIDE_SIDE, &left, &right, active, 0);
        for (i = 0; i < 200 * WIDE_W * 3; i++)
            if (i / 3 % WIDE_W >= left && i / 3 % WIDE_W < WIDE_W - right)
                colours[i] = vga_dac[out[i / 3] * 3 + i % 3] * 255 / 63;
        fprintf(f, "P6 %d 200 255\n", WIDE_W);
        fwrite(colours, 1, sizeof colours, f);
        fclose(f);
        printf("wide: %u frames, %u pixels not as the game's%s\n", wide_frames, wide_wrong,
               shown ? "" : " (not a stage now)");
    }
    for (i = 0; wide_hud == WIDE_HUD_SMALL && i < WIDE_BARS; i++)
        if (wide_bars[i].most)
            printf("bar at %d: %d of %d\n", wide_bars[i].x, wide_bars[i].units, wide_bars[i].most);
    if (call_log)
        fclose(call_log);
    if (sound_log)
        fclose(sound_log);
    return cpu_stopped;
}
