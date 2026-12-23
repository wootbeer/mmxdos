/* Trying the routines made from match/ one by one (mmxdos-check -t): from the game as it is, with
 * what they take and use set to other values, the original's result against the C's. What a routine
 * uses and the numbers it compares with are from its source (engine/tries.inc). */
#include <stdio.h>
#include <string.h>
#include "machine.h"

struct thing { uint32_t kind, address, size, count; };
struct try {
    const char *name;
    uint32_t args[8];               /* the kinds of what they point at; 0: a number */
    const uint32_t *uses;           /* address * 8 + bytes */
    int used;
    const uint32_t *numbers;
    int numbered;
};
#include "engine/tries.inc"

static uint32_t seed;

static uint32_t any(uint32_t n)
{
    seed = seed * 1664525 + 1013904223;
    return n ? (seed >> 8) % n : 0;
}

static uint32_t number(const struct try *t)
{
    switch (any(6)) {
    case 0: return any(5);
    case 1: return any(400) - 100;
    case 2: return 1u << any(16);
    case 3: return any(0x10000);
    }
    return t->numbered ? t->numbers[any((uint32_t)t->numbered)] : any(3);
}

static void put(uint32_t field, uint32_t at, uint32_t v)
{
    memcpy(M + at + (field >> 3), &v, field & 7);
}

static int inside_object(uint32_t kind)
{
    int i;
    for (i = 0; i < insides[kind].count; i++)
        if (insides[kind].fields[i] == (0x7B << 3 | 2))
            return 1;
    return 0;
}

static uint32_t thing(const struct try *t, uint32_t kind)
{
    uint32_t i, n = 0, a, k;
    for (i = 0; i < sizeof things / sizeof *things; i++)
        n += things[i].kind == kind;
    if (!n)
        return 0;
    n = any(n);
    for (i = 0; things[i].kind != kind || n--; i++)
        ;
    a = things[i].address + any(things[i].count) * things[i].size;
    for (k = insides[kind].count ? any(10) : 0; k; k--)
        put(insides[kind].fields[any((uint32_t)insides[kind].count)], a, number(t));
    if (kind && inside_object(kind)) {
        if (any(2))
            put(0x1B << 3 | 2, a, any(0x10000));        /* its flags */
        if (any(2))
            put(0x7B << 3 | 2, a, any(64));             /* its steps */
        if (any(2))
            put(0x17 << 3 | 2, a, any(64) - 2);
    }
    return a;
}

/* times: how often each, or only one of them. Prints what differs; the number of routines that did. */
int try_routines(int times, const char *only, uint32_t from)
{
    int i, j, k, n, wrong = 0, total = 0, tried = 0;

    try_start();
    for (i = 0; i < (int)(sizeof tries / sizeof *tries); i++) {
        const struct try *t = &tries[i];
        int ran = 0, bad = 0;
        if (only && strcmp(only, t->name))
            continue;
        for (j = 0; strcmp(c_name(j), t->name); j++)
            ;
        for (n = 0; n < times; n++) {
            uint32_t args[8] = { 0 }, at;
            seed = from * 7919 + (uint32_t)n * 104729 + (uint32_t)i * 15485863;
            for (k = t->used ? (int)any(8) : 0; k; k--)
                put(t->uses[any((uint32_t)t->used)], 0, number(t));
            for (k = 0; k < t->used; k++)       /* what much turns on, more often: the stage, a line crossed */
                if (t->uses[k] >> 3 == 0x29F1F4 && any(2))
                    put(t->uses[k], 0, any(13));
                else if (t->uses[k] >> 3 >= 0x83BEF && t->uses[k] >> 3 < 0x842D7 && (t->uses[k] & 7) == 2 && any(3))
                    put(t->uses[k], 0, any(48));
                else if ((t->uses[k] >> 3 == 0x29F1F8 || t->uses[k] >> 3 == 0x29F1FC) && any(2))
                    put(t->uses[k], 0, any(8000));
                else if (t->uses[k] >> 3 == 0x2AFEE7 && any(2))                 /* X's status */
                    put(t->uses[k], 0, any(0x10000));
                else if (t->uses[k] >> 3 == 0x2AFEE4 && any(2))                 /* and steps */
                    put(t->uses[k], 0, any(40));
                else if ((t->uses[k] >> 3 == 0x2AFE8C || t->uses[k] >> 3 == 0x2AFE98) && !any(4))
                    put(t->uses[k], 0, any(8000));
            if (any(2)) {                       /* map_attr_at: any ground: mov eax, it; ret */
                uint32_t it = any(3) ? 1u << any(16) | 1u << any(16) : any(0x10000);
                M[0x3622E] = 0xB8;
                memcpy(M + 0x3622F, &it, 4);
                M[0x36233] = 0xC3;
            }
            for (k = 0; k < (int)c_arguments(j); k++)
                args[k] = t->args[k] ? thing(t, t->args[k]) : number(t);
            if (!strcmp(t->name, "save_draw")) {      /* ten places, names of twelve letters */
                args[0] %= 10;
                args[2] %= 12;
            }
            at = try_call(j, args);
            ran += at != 0;
            if (at > 1 && !bad++)
                printf("  %s: try %d differs at %#x (%#x, %#x, %#x)\n", t->name, n, at, args[0], args[1], args[2]);
        }
        tried += ran != 0;
        total += ran;
        wrong += bad != 0;
        if (!ran)
            printf("  %s: not one try came to an end\n", t->name);
        else if (bad)
            printf("  %s: %d of %d tries differ\n", t->name, bad, ran);
    }
    printf("tried: %d of %d routines, %d tries that came to an end, %d routines differ\n", tried, i, total, wrong);
    return wrong;
}
