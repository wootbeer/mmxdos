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
    int parts;                      /* how many objects after the first it has too */
};
#include "engine/tries.inc"
#include "engine/tries_enemies.inc"
#define FIRST ((int)(sizeof tries / sizeof *tries))
#define ALL (FIRST + (int)(sizeof tries_enemies / sizeof *tries_enemies))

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

/* An enemy as it would be: in the table with its parts after it, of its own type, near X, awake. */
static uint32_t enemy(const struct try *t, uint32_t kind)
{
    uint32_t a = 0x29F266 + any(8) * 0xBF, x = *(uint32_t *)(M + 0x29F214), y = *(uint32_t *)(M + 0x29F204), at;
    int k, n;
    unsigned type;

    if (!any(6)) {                              /* close to X */
        x = *(uint32_t *)(M + 0x2AFE8C) - 160;
        y = *(uint32_t *)(M + 0x2AFE98) - 100;
    }
    for (k = 0; k <= t->parts; k++) {
        at = a + (uint32_t)k * 0xBF;
        put(0x25 << 3 | 4, at, x + any(360) - 20);
        put(0x31 << 3 | 4, at, y + any(240) - 20);
        put(0x1B << 3 | 1, at, any(5) ? 0xC0 | any(64) : any(256));
        put(0x1C << 3 | 1, at, any(2) ? 0 : any(256));
        put(0x15 << 3 | 2, at, any(4) ? 1 + any(40) : 0u - any(2));
        put(0x19 << 3 | 2, at, any(3) ? 1u << any(16) | (any(2) ? 1u << any(16) : 0) : any(3) ? 0 : any(0x10000));
        put(0x7B << 3 | 2, at, any(3) ? any(80) : number(t));
        put(0x7D << 3 | 2, at, any(3) ? any(24) : number(t));
        put(0x7F << 3 | 1, at, any(2) * 0x80);
        put(0xB1 << 3 | 4, at, any(3) ? any(40) : any(400));
        put(0x82 << 3 | 4, at, any(17) - 8);
        put(0x86 << 3 | 4, at, any(17) - 8);
        put(0x1D << 3 | 4, at, 0x28A1C8 + any(200) * 0x58);
        for (n = (int)any(4); n; n--)
            put(insides[kind].fields[any((uint32_t)insides[kind].count)], at, number(t));
        put(4, at, 0x22);
    }
    if (sscanf(t->name, "enemy_%2X", &type) == 1)
        put(4, a, type);
    else if (any(3))
        put(4, a, any(125));
    return a;
}

#define STAGE_LOAD_BOSS 0x083BBA
#define STAGE_NO_BOSS   0x032EED
#define DIALOG_RUN      0x015248
static const uint32_t files[] = { 0x033276, 0x0334EA, 0x03330D, 0x033479 };

/* A life: the enemy asleep in its place, X near; then what may happen to it between two calls. */
static uint32_t life(const struct try *t, uint32_t x, uint32_t y)
{
    uint32_t a = 0x29F266 + any(8) * 0xBF, at, w = any(400), h = any(240);
    int k;
    unsigned type = 0x22;

    sscanf(t->name, "enemy_%2X", &type);
    if (any(2)) {                                       /* a boss's room is the screen */
        w = 160;
        h = 100;
    }
    for (k = 0; k < (int)(sizeof files / sizeof *files); k++) {     /* what reads files does nothing: ret */
        M[files[k]] = 0x31;                                     /* xor eax, eax */
        M[files[k] + 1] = 0xC0;
        M[files[k] + 2] = 0xC3;
    }
    for (k = 0; k < 13; k++)
        put((STAGE_LOAD_BOSS + (uint32_t)k * 4) << 3 | 4, 0, STAGE_NO_BOSS);
    memset(M + a, 0, (size_t)(t->parts + 1) * 0xBF);
    for (k = 0; k <= t->parts; k++) {
        at = a + (uint32_t)k * 0xBF;
        put(4, at, type);
        put(4 << 3 | 4, at, x + any(360) - 20);         /* where it's put by the stage, and the area it keeps to */
        put(8 << 3 | 4, at, y + any(240) - 20);
        put(0x69 << 3 | 4, at, x + 160 + w);
        put(0x6D << 3 | 4, at, x + 160 - w);
        put(0x71 << 3 | 4, at, y + 100 + h);
        put(0x75 << 3 | 4, at, y + 100 - h);
        put(0x1D << 3 | 4, at, 0x28A1C8 + any(200) * 0x58);
    }
    return a;
}

static void happens(const struct try *t, uint32_t a, uint32_t x, uint32_t y, uint32_t rough)
{
    uint32_t at = a + (any(2) ? any((uint32_t)t->parts + 2) * 0xBF : 0);

    uint32_t said = any(8) ? any(2) * 0x8000 : any(0x10000);

    M[DIALOG_RUN] = 0xB8;                               /* what's said is over, or not: mov eax, said; ret */
    memcpy(M + DIALOG_RUN + 1, &said, 4);
    M[DIALOG_RUN + 5] = 0xC3;
    if (!(M[a + 0x1B] & 0x80) && any(3)) {              /* asleep: it comes into view now */
        put(0x29F20C << 3 | 4, 0, x - 500 * any(3));
        put(0x29F208 << 3 | 4, 0, y - 500 * any(2));
        M[0x29F1B8] &= (uint8_t)~8;
    }
    if (!any(6)) {
        put(0x2AFE8C << 3 | 4, 0, x + any(320));        /* X somewhere else */
        put(0x2AFE98 << 3 | 4, 0, y + any(200));
    }
    if (!any(12)) {                                     /* or right at it */
        put(0x2AFE8C << 3 | 4, 0, *(uint32_t *)(M + at + 0x25) + any(17) - 8);
        put(0x2AFE98 << 3 | 4, 0, *(uint32_t *)(M + at + 0x31) + any(17) - 8);
    }
    if (!any(25 / rough))
        put(0x15 << 3 | 2, at, any(3) ? 1 + any(4) : 0);
    if (!any(8) && *(int16_t *)(M + a + 0x15) < 1)      /* a few lives */
        put(0x15 << 3 | 2, a, 1 + any(60));
    if (!any(25 / rough))
        put(0x19 << 3 | 2, at, *(uint16_t *)(M + at + 0x19) ^ 1u << any(16));
    if (!any(25 / rough))
        put(0x7B << 3 | 2, at, any(80));
    if (!any(25 / rough))
        put(0x7D << 3 | 2, at, any(40));
    if (!any(40 / rough))
        put(0x25 << 3 | 4, at, x + any(320));
    if (!any(40 / rough))
        put(0x31 << 3 | 4, at, y + any(200));
    if (!any(60 / rough))
        put(0xB1 << 3 | 4, at, any(40));
    if (!any(40 / rough) && t->used)
        put(t->uses[any((uint32_t)t->used)], 0, number(t));
    if (!any(20 / rough) && t->used) {                          /* a bit of what else it goes by */
        uint32_t u = t->uses[any((uint32_t)t->used)];
        put(u, 0, *(uint32_t *)(M + (u >> 3)) ^ 1u << any((u & 7) * 8));
    }
    if (!any(30 / rough))
        put(0x7D << 3 | 2, at, number(t));
    if (!any(30 / rough))
        put(0x7B << 3 | 2, at, number(t));

    if (!any(30 / rough))
        put(0x2AFEE7 << 3 | 2, 0, any(0x10000));
    if (rough > 1 && !any(10)) {                        /* one thing it does, at some step of it */
        put(0x19 << 3 | 2, at, 1u << any(16) | (any(2) ? 1u << any(16) : 0));
        put(0x7D << 3 | 2, at, any(2) ? any(30) : number(t));
        put(0xB1 << 3 | 4, a, any(60));
        put(0x7B << 3 | 2, at, any(3) ? 0 : any(100));
    }
    if (rough > 1 && !any(10))
        put(0xF << 3 | 4, at, any(2) ? any(40) : any(200));
    if (!strcmp(t->name, "enemy_79_update"))            /* which of its two hands: from a table on the stack */
        put(0x7B << 3 | 2, a, *(uint16_t *)(M + a + 0x7B) & 1);
}

/* Enemies: lives of LIFE calls each */
#define LIFE 240

/* times: how often each, or only one of them, or K/N: every Nth enemy from the Kth. times < 0: that many
 * lives of each enemy, LIFE calls long, each from where the last left it. Prints what differs; the number of routines that did. */
int try_routines(int times, const char *only, uint32_t from)
{
    int part, of, i, j, k, n, alive = times < 0, wrong = 0, total = 0, tried = 0;

    if (alive)
        times = -times * LIFE;
    try_start();
    for (i = alive ? FIRST : 0; i < ALL; i++) {
        const struct try *t = i < FIRST ? &tries[i] : &tries_enemies[i - FIRST];
        int ran = 0, bad = 0;
        if (sscanf(only ? only : "", "%d/%d", &part, &of) == 2 ? i < FIRST || i % of != part : only && strcmp(only, t->name))
            continue;
        for (j = 0; strcmp(c_name(j), t->name); j++)
            ;
        for (n = 0; n < times; n++) {
            uint32_t args[8] = { 0 }, at;
            seed = from * 7919 + (uint32_t)n * 104729 + (uint32_t)i * 15485863;
            if (alive && t->args[0] && c_arguments(j) == 1) {
                static uint32_t a, x, y;
                int was;
                if (n % LIFE == 0) {
                    x = *(uint32_t *)(M + 0x29F214);
                    y = *(uint32_t *)(M + 0x29F204);
                    a = life(t, x, y);
                    if (any(2))                 /* some fights belong to a stage */
                        put(0x29F1F4 << 3 | 4, 0, any(13));
                }
                happens(t, a, x, y, n / LIFE % 2 ? 5 : 1);
                args[0] = a;
                was = *(int16_t *)(M + a + 0x7B);
                at = try_call(j, args, n % LIFE != LIFE - 1);
                ran += at != 0;
                if (at > 1 && !bad++)
                    printf("  %s: call %d of life %d differs at %#x (%#x, timer %d)\n", t->name, n % LIFE, n / LIFE, at, a, was);
                if (at != 1)
                    n += LIFE - 1 - n % LIFE;   /* the end of this one */
                continue;
            }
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
            if (i >= FIRST && any(2)) {         /* any ground, in the map's own attributes: they call map_attr_at as C */
                uint32_t layer = *(uint32_t *)(M + 0x1376AF + 4) & 0x1FFFFF, a = *(uint32_t *)(M + layer + 0x1C), b = *(uint32_t *)(M + layer + 0x20);
                uint32_t it = 1u << any(16) | (any(2) ? 1u << any(16) : 0), some = 1 + any(4);
                if (a > 0x93D00 && a < VGA - 0x200 && b > 0x93D00 && b < VGA - 0x200)
                    for (k = 0; k < 0x100; k++)
                        if (!any(some)) {
                            M[a + (uint32_t)k] = (uint8_t)it;
                            M[b + (uint32_t)k] = (uint8_t)(it >> 8);
                        }
            } else if (i < FIRST && any(2)) {   /* map_attr_at: any ground: mov eax, it; ret */
                uint32_t it = any(3) ? 1u << any(16) | 1u << any(16) : any(0x10000);
                M[0x3622E] = 0xB8;
                memcpy(M + 0x3622F, &it, 4);
                M[0x36233] = 0xC3;
            }
            for (k = 0; k < (int)c_arguments(j); k++)
                args[k] = t->args[k] && i >= FIRST && any(8) ? enemy(t, t->args[k]) : t->args[k] ? thing(t, t->args[k]) : number(t);
            if (!strcmp(t->name, "enemy_79_update"))
                M[args[0] + 0x7B] &= 1, M[args[0] + 0x7C] = 0;
            if (!strcmp(t->name, "save_draw")) {      /* ten places, names of twelve letters */
                args[0] %= 10;
                args[2] %= 12;
            }
            at = try_call(j, args, 0);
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
