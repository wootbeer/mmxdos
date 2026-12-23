/* mmxdos-check: the game without a window, for tests: runs an input script and writes what's left:
 *
 *   mmxdos-check GAME_FOLDER FRAMES [-i SCRIPT] [-c | -v] [-m MEMORY_FILE] [-A SOUND_LOG] [-p PICTURE.ppm]
 *       [-W SOUND.wav]
 *
 * -c runs the routines that are C as C; -v checks each of their calls against the original.
 * It prints the same hash of the screen as rig/run.py for the same run. */
#include "script.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* runs to `end` a few frames at a time, with the sound to a WAV file */
static void run_recorded(uint64_t end, const char *name)
{
    static int16_t out[8192][2];
    static const uint8_t head[44] = "RIFF    WAVEfmt \20\0\0\0\1\0\2\0\x44\xAC\0\0\x10\xB1\2\0\4\0\20\0data";
    FILE *f = fopen(name, "wb");
    uint32_t size = 0, riff, n;

    if (!f)
        return;
    fwrite(head, 1, 44, f);
    while (now < end && !cpu_stopped) {
        machine_run(now + 5 * FRAME < end ? now + 5 * FRAME : end);
        while ((n = (uint32_t)sound_take(out[0], 8192)) > 0)
            size += 4 * (uint32_t)fwrite(out, 4, n, f);
    }
    riff = size + 36;
    fseek(f, 4, SEEK_SET);
    fwrite(&riff, 4, 1, f);
    fseek(f, 40, SEEK_SET);
    fwrite(&size, 4, 1, f);
    fclose(f);
}

int main(int argc, char **argv)
{
    static uint8_t index[64000], rgb[64000 * 3];
    char path[1200], sum[41];
    const char *memory = 0, *picture = 0, *wav = 0, *error;
    clock_t t;
    int i, bad;

    if (argc < 3) {
        fprintf(stderr, "mmxdos-check GAME_FOLDER FRAMES [-i SCRIPT] [-c | -v] [-m MEMORY] [-A LOG] [-p PPM] [-W WAV]\n");
        return 2;
    }
    M = calloc(1, MEM_SIZE);
    for (i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "-c"))
            use_c = 1;
        else if (!strcmp(argv[i], "-v"))
            use_c = check_c = 1;
        else if (i + 1 == argc)
            return 2;
        else if (!strcmp(argv[i], "-i")) {
            if ((bad = script_load(argv[++i]))) {
                fprintf(stderr, bad < 0 ? "no %s\n" : "%s: line %d is wrong\n", argv[i], bad);
                return 2;
            }
        } else if (!strcmp(argv[i], "-m")) memory = argv[++i];
        else if (!strcmp(argv[i], "-p")) picture = argv[++i];
        else if (!strcmp(argv[i], "-W")) wav = argv[++i];
        else if (!strcmp(argv[i], "-A")) sound_log = fopen(argv[++i], "w");
    }
    snprintf(path, sizeof path, "%s/MMXRUN.EXE", argv[1]);
    if ((error = exe_load(path))) {
        fprintf(stderr, "%s\n", error);
        return 1;
    }
    machine_start(argv[1]);
    t = clock();
    if (wav && !sound_music())
        fprintf(stderr, "no SAMPLE.OPL: no music\n");
    if (wav)
        run_recorded((uint64_t)strtoull(argv[2], 0, 10) * FRAME, wav);
    else
        machine_run((uint64_t)strtoull(argv[2], 0, 10) * FRAME);
    vga_indexes(index);
    for (i = 0; i < 64000 * 3; i++)
        rgb[i] = vga_dac[index[i / 3] * 3 + i % 3] * 255 / 63;
    sha1_hex(rgb, sizeof rgb, sum);
    printf("%d frames in %.1f s, %d million instructions; eip %#x; screen %.12s%s\n",
           (int)(now / FRAME), (double)(clock() - t) / CLOCKS_PER_SEC, (int)(cpu_ran / 1000000),
           cpu.ip, sum, machine_in_menu() ? " (menu)" : "");
    if (cpu_stopped)
        printf("stopped: %s\n", cpu_why);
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
    if (sound_log)
        fclose(sound_log);
    return cpu_stopped;
}
