/* Input scripts, as the test rig's: `<frame> down|up|tap <key>`, `<frame> poke|pokew <address>
 * <value>`, `<frame> every <n> <until> <line>`; # comments. */
#include "script.h"
#include <stdlib.h>
#include <string.h>

static struct line { uint64_t frame; int order, key, down; uint32_t address, value; } *lines;
static int count, room, next;

int script_key(const char *name)
{
    static const struct { const char *name; int code; } keys[] = {
        { "esc", 1 }, { "enter", 0x1C }, { "space", 0x39 }, { "tab", 0x0F }, { "alt", 0x38 },
        { "ctrl", 0x1D }, { "lshift", 0x2A }, { "rshift", 0x36 }, { "backspace", 0x0E }, { "minus", 0x0C }, { "equals", 0x0D }, { "delete", 0x153 },
        { "up", 0x148 }, { "down", 0x150 }, { "left", 0x14B }, { "right", 0x14D } };
    static const struct { const char *keys; int code; } rows[] = {
        { "1234567890", 2 }, { "qwertyuiop", 0x10 }, { "asdfghjkl", 0x1E }, { "zxcvbnm", 0x2C } };
    size_t i;

    for (i = 0; i < sizeof keys / sizeof *keys; i++)
        if (!strcmp(name, keys[i].name))
            return keys[i].code;
    if (name[0] == 'f' && name[1] >= '1' && name[1] <= '9')
        return 0x3A + atoi(name + 1);
    for (i = 0; i < 4 && name[0] && !name[1]; i++) {
        const char *p = strchr(rows[i].keys, name[0]);
        if (p)
            return rows[i].code + (int)(p - rows[i].keys);
    }
    return 0;
}

static void add(uint64_t frame, int key, int down, uint32_t address, uint32_t value)
{
    if (count == room)
        lines = realloc(lines, (size_t)(room = room * 2 + 64) * sizeof *lines);
    lines[count] = (struct line){ frame, count, key, down, address, value };
    count++;
}

static int one(uint64_t frame, char **w, int n)
{
    int key;

    if (n >= 5 && !strcmp(w[0], "every")) {
        uint64_t f, step = strtoull(w[1], 0, 10), until = strtoull(w[2], 0, 10);
        for (f = frame; step && f < until; f += step)
            if (!one(f, w + 3, n - 3))
                return 0;
        return step != 0;
    }
    if (n >= 3 && !strncmp(w[0], "poke", 4)) {
        uint32_t at = (uint32_t)strtoul(w[1], 0, 16);
        if (at >= VGA)
            return 0;
        add(frame, 0, w[0][4] == 'w' ? 2 : 1, at, (uint32_t)strtoul(w[2], 0, 16));
        return 1;
    }
    if (n < 2 || !(key = script_key(w[1])))
        return 0;
    if (!strcmp(w[0], "down") || !strcmp(w[0], "tap"))
        add(frame, key, 1, 0, 0);
    if (!strcmp(w[0], "up") || !strcmp(w[0], "tap"))
        add(frame + (w[0][0] == 't' ? 8 : 0), key, 0, 0, 0);
    return 1;
}

static int by_frame(const void *a, const void *b)
{
    const struct line *x = a, *y = b;
    return x->frame != y->frame ? (x->frame < y->frame ? -1 : 1) : x->order - y->order;
}

static void run(void)
{
    struct line *l = &lines[next++];

    if (l->address) {
        M[l->address] = l->value;
        if (l->down == 2)
            M[l->address + 1] = l->value >> 8;
    } else
        machine_key(l->key & 0xFF, l->key >> 8, l->down);
    next_event = next < count ? lines[next].frame * FRAME : ~0ull;
}

int script_load(const char *path)
{
    FILE *f = fopen(path, "r");
    char s[256], *w[16];
    int n, number = 0;

    if (!f)
        return -1;
    while (fgets(s, sizeof s, f)) {
        number++;
        s[strcspn(s, "#\r\n")] = 0;
        for (n = 0, w[0] = strtok(s, " \t"); w[n] && n < 15; w[++n] = strtok(0, " \t"))
            ;
        if (n && !one(strtoull(w[0], 0, 10), w + 1, n - 1)) {
            fclose(f);
            return number;
        }
    }
    fclose(f);
    qsort(lines, (size_t)count, sizeof *lines, by_frame);
    run_event = run;
    next_event = count ? lines[0].frame * FRAME : ~0ull;
    return 0;
}

void script_seek(void)
{
    for (next = 0; next < count && lines[next].frame * FRAME <= now; next++)
        ;
    next_event = next < count ? lines[next].frame * FRAME : ~0ull;
}
