#include "times.h"
#include "settings.h"
#include <stdio.h>
#include <string.h>

static const char *const names[] = {
    "highway", "launchoctopus", "chillpenguin", "armoredarmadillo", "flamemammoth", "stormeagle", "boomerkuwanger",
    "sparkmandrill", "stingchameleon", "sigma.1", "sigma.2", "sigma.3", "sigma.4",
};
#define STAGES ((int)(sizeof names / sizeof *names))
static int best[STAGES];

int stage_find(const char *name)
{
    int i;

    for (i = 0; i < STAGES; i++)
        if (!strcmp(name, names[i]))
            return i;
    return -1;
}

void times_load(void)
{
    char line[200], name[40], path[1300];
    int i, m, s, t;
    FILE *f;

    settings_beside("mmxdos-times.txt", path, sizeof path);
    f = fopen(path, "r");
    while (f && fgets(line, sizeof line, f))
        if (sscanf(line, "%39s %d:%d.%d", name, &m, &s, &t) == 4 && m >= 0 && m < 10000 && s >= 0 && s < 60 && t >= 0 && t < 100)
            for (i = 0; i < STAGES; i++)
                if (!strcmp(name, names[i]))
                    best[i] = m * 7200 + s * 120 + (t * 120 + 99) / 100;
    if (f)
        fclose(f);
}

int times_best(int stage) { return stage >= 0 && stage < STAGES ? best[stage] : 0; }

int times_new(int stage, int time)
{
    char path[1300];
    FILE *f;
    int i;

    if (stage < 0 || stage >= STAGES || time <= 0 || (best[stage] && best[stage] <= time))
        return 0;
    best[stage] = time;
    settings_beside("mmxdos-times.txt", path, sizeof path);
    if ((f = file_renew(path))) {
        for (i = 0; i < STAGES; i++)
            if (best[i])                        /* hundredths, so that it's read back as the same time */
                fprintf(f, "%s %d:%02d.%02d\n", names[i], best[i] / 7200, best[i] / 120 % 60, best[i] % 120 * 100 / 120);
        file_renewed(f, path);
    }
    return 1;
}

void times_text(int time, char *out, size_t size)
{
    if (time > 0)
        snprintf(out, size, "%d:%02d.%d", time / 7200, time / 120 % 60, time % 120 / 12);
    else
        snprintf(out, size, "-");
}
