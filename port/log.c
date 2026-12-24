#include "log.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static char notes[12000];

void note(const char *format, ...)
{
    char line[600];
    size_t n = strlen(notes), k;
    va_list rest;

    va_start(rest, format);
    vsnprintf(line, sizeof line - 1, format, rest);
    va_end(rest);
    fprintf(stderr, "mmxdos: %s\n", line);
    k = strlen(line);
    line[k++] = '\n';
    line[k] = 0;
    if (n + k >= sizeof notes) {            /* the older half goes */
        const char *half = strchr(notes + n / 2, '\n') + 1;
        memmove(notes, half, strlen(half) + 1);
        n = strlen(notes);
    }
    memcpy(notes + n, line, k + 1);
}

const char *log_notes(void) { return notes; }

const char *short_path(const char *path)
{
    const char *s = path + strlen(path);
    int n = 0;

    while (s > path && !((s[-1] == '/' || s[-1] == '\\') && ++n == 2))
        s--;
    return s;
}
