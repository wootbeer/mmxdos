/* mmxdos-play: finds keys that play a stage through, and writes them as an input script:
 *
 *   mmxdos-play GAME_FOLDER START_SCRIPT FRAME OUT_SCRIPT [-s SECONDS] [-r SEED] [-g X,Y] [-p PPM]
 *
 * The start script is played to FRAME, in a stage. From there it explores: wherever X gets, a place at a
 * time (and in a fight, by what the boss has left), the state is kept, the one with the most energy left. It
 * goes back to those, the newer and less tried ones more often, and plays on with other keys. Losing a life
 * is a way not taken. No cheats: the script it writes plays the same in the game. -g makes for a place instead of
 * onward, and ends there: for a stage that doubles back. Exit code 0: the stage is won. If it isn't, the script
 * goes as far as it got, and can be the next run's start (OUT_SCRIPT.map lists the places seen). */
#include "script.h"
#include "state.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PLAYER   0x2AFE67u
#define OBJECTS  0x29F266u
#define OBJECT_COUNT 0x29F00Cu
#define SIZE     0xBFu
enum { TYPE = 0, HITS = 0x15, FLAGS = 0x1B, X = 0x25, Y = 0x31, STEP = 0xB1 };
#define LIVES    0x29F1F0u
#define STAGE    0x29F1F4u
#define GAME_FLAGS 0x29F1B8u
#define STAGE_LEAVE 0x2AF7A0u
#define CHOSEN   0x29F19Cu           /* the weapon */
#define STAGES_DONE 0x29F1C8u

#define UNIT 4                      /* frames the keys stay the same */
#define PLACE 32                    /* pixels */

enum { RIGHT = 1, LEFT = 2, UP = 4, DOWN = 8, JUMP = 16, FIRE = 32, DASH = 64, WEAPON = 128, KEYS = 8 };
static const int codes[KEYS] = { 0x14D, 0x14B, 0x148, 0x150, 0x38, 0x39, 0x1D, 0x0F };
static const char *const names[KEYS] = { "right", "left", "up", "down", "alt", "space", "ctrl", "tab" };

static int word(uint32_t a) { return (int16_t)(M[a] | M[a + 1] << 8); }
static int whole(uint32_t a) { return (int32_t)mem32(a); }

static uint64_t seed = 1;
static uint32_t dice(uint32_t n)
{
    seed ^= seed << 13;
    seed ^= seed >> 7;
    seed ^= seed << 17;
    return (uint32_t)((seed >> 20) % n);
}

/* ---------------------------------------------------------------- the keys */

static int held, wanted, held_first;

static void press(void)
{
    int i;

    for (i = 0; i < KEYS; i++)
        if ((held ^ wanted) >> i & 1)
            machine_key(codes[i] & 0xFF, codes[i] >> 8, wanted >> i & 1);
    held = wanted;
    next_event = ~0ull;
}

static uint64_t frame;

/* these keys from the next frame on, for as many as UNIT */
static void play(int keys)
{
    int i;

    wanted = keys;
    if (wanted != held)
        next_event = (frame + 1) * FRAME;
    for (i = 0; i < UNIT; i++)
        machine_run(++frame * FRAME);
}

/* ---------------------------------------------------------------- what's kept */

struct node {
    uint64_t key, frame;
    int parent, energy, tried, held, boss, x, y, place, fights, boss_was, firm;
    uint8_t *pack;
    size_t size;
    uint8_t *keys;                  /* from the parent's frame, one for each UNIT */
    int units;
};
static struct node *nodes;
static int count, room;
static int places[1 << 18], many;      /* the nodes that are gone back to, a place each, as they were first reached */
static int steps[1 << 18];          /* to each place from the first, at the fewest: how far on it is */
static int here;                    /* the place X was last in */
static uint8_t *base, *work, *packed;
static size_t bytes;

/* the same words left out, as state.c does */
static size_t squeeze(const uint8_t *a, uint8_t *to)
{
    size_t n = state_size() / 8, i = 0, from;
    uint8_t *t = to;

    while (i < n) {
        uint32_t head[2];
        for (from = i; i < n && !memcmp(a + i * 8, base + i * 8, 8); i++)
            ;
        head[0] = (uint32_t)(i - from);
        for (from = i; i < n && memcmp(a + i * 8, base + i * 8, 8); i++)
            ;
        head[1] = (uint32_t)(i - from);
        memcpy(t, head, 8);
        memcpy(t + 8, a + from * 8, head[1] * 8);
        t += 8 + head[1] * 8;
    }
    return (size_t)(t - to);
}

/* the fights so far: one comes after another in the same room. In each a boss's energy fills up again */
static int fights, boss_was;

static void go_to(int k)
{
    const uint8_t *p = nodes[k].pack, *end = p + nodes[k].size;
    size_t i = 0;

    memcpy(work, base, state_size());
    while (p < end) {
        uint32_t head[2];
        memcpy(head, p, 8);
        i += head[0];
        memcpy(work + i * 8, p + 8, head[1] * 8);
        i += head[1];
        p += 8 + head[1] * 8;
    }
    state_put(work);
    next_event = ~0ull;
    frame = nodes[k].frame;
    held = nodes[k].held;
    here = nodes[k].place;
    fights = nodes[k].fights;
    boss_was = nodes[k].boss_was;
}

#define TABLE (1 << 18)
static int table[TABLE];

static int *find(uint64_t key)
{
    uint32_t h = (uint32_t)((key * 0x9E3779B97F4A7C15ull) >> 40) % TABLE;

    while (table[h] && nodes[table[h] - 1].key != key)
        h = (h + 1) % TABLE;
    return &table[h];
}

/* what a fight's enemies have left: the bosses, and those that hold the camera till they're gone */
static int real;                    /* it is a boss */
static int wave, ride;             /* the battleship's cars so far; X is on something that moves */
static int bosses(void)
{
    static const uint8_t types[] = { 0x01, 0x02, 0x03, 0x07, 0x08, 0x13, 0x17, 0x45, 0x46, 0x48, 0x49, 0x4B, 0x4C, 0x53, 0x59, 0x5A, 0x5B, 0x5C,
                                     0x63, 0x6B, 0x70, 0x71, 0x76, 0x78, 0x79, 0x7A, 0x7C };
    int i, n = whole(OBJECT_COUNT), sum = 0;

    wave = ride = real = 0;
    for (i = 0; i < n && i < 350; i++) {
        uint32_t o = OBJECTS + (uint32_t)i * SIZE;
        uint32_t type = mem32(o + TYPE);
        if (type < 0x80 && memchr(types, (int)type, sizeof types) && M[o + FLAGS] & 0x80 && word(o + HITS) > 0)
            sum += word(o + HITS) + 1, real = 1;
        if ((type == 0x1A || type == 0x67 || type == 0x20 || type == 0x38) && M[o + FLAGS] & 0x80 && word(o + HITS) > 0 &&
            abs(whole(o + X) - whole(PLAYER + X)) < 200)
            sum += word(o + HITS) + 1;          /* large ones, often in the way, and one on ladders */
        if (type == 0x13)                       /* the battleship lets out one car after another */
            wave = whole(o + STEP) + 1;
        if ((type == 0x23 || type == 0x24 || type == 0x3B || type == 0x40 || type == 0x68) &&
            abs(whole(o + X) - whole(PLAYER + X)) < 32 && abs(whole(o + Y) - whole(PLAYER + Y)) < 56)
            ride = 4;
    }
    return sum < 511 ? sum : 511;
}

static int scene(void)              /* X isn't the player's now */
{
    int t = whole(PLAYER);

    return machine_in_menu() || t <= 2 || t == 0xA || t == 0xF || t == 0x12 || t == 0x14;
}

static int stage, lives;

static int lost(void)
{
    int t = whole(PLAYER);

    return cpu_stopped || (!machine_in_menu() && (t == 8 || t == 11 || word(PLAYER + HITS) <= 0)) || whole(LIVES) < lives;
}

static int won(void)
{
    int t = whole(PLAYER);

    return whole(STAGE) != stage || (word(STAGE_LEAVE) && (t == 9 || t == 10 || t == 14 || t == 15)) ||
           (stage == 12 && mem32(STAGES_DONE) & 0x1000);
}

static uint64_t place_key(void)
{
    int x = whole(PLAYER + X), y = whole(PLAYER + Y), boss = bosses(), place = real ? PLACE * 3 : PLACE;

    if (real) {
        fights += boss >= 30 && boss_was < 30;
        boss_was = boss;
    }
    return (uint64_t)(word(PLAYER + 0x80) >> 9 & 1) << 60 |            /* on a ladder */
           (uint64_t)(real ? mem32(CHOSEN) & 15 : 0) << 56 | (uint64_t)(uint32_t)((x + 4096) / place) << 40 | (uint64_t)(uint32_t)((y + 4096) / place) << 20 |
           (uint64_t)(uint32_t)(boss + ((wave + fights) << 9)) << 4 | (scene() ? 1 : 0) | (mem32(GAME_FLAGS) >> 4 & 2) | (uint32_t)ride;
}

/* What a step from one place to another counts: more if a boss has lost some of his energy */
static int step_cost(uint64_t from, uint64_t to)
{
    int was = (int)(from >> 4) & 511, is = (int)(to >> 4) & 511;

    return 1 + (is && is < was ? 3 * (was - is) : 0);
}

/* The places on the way the start script takes: how far on they are, so that going back isn't getting on */
static struct { uint64_t key; int steps; } way[1 << 14];
static int ways, way_at;

static int way_find(uint64_t key)
{
    int i;

    for (i = 0; i < ways && way[i].key != key; i++)
        ;
    return i;
}

static void way_note(void)
{
    uint64_t key = place_key();
    int i = way_find(key), next = ways ? way[way_at].steps + step_cost(way[way_at].key, key) : 0;

    if (i == ways) {
        if (ways == (int)(sizeof way / sizeof *way))
            return;
        way[ways].key = key;
        way[ways++].steps = next;
    } else if (next < way[i].steps)
        way[i].steps = next;
    else if (way[i].steps + 1 < way[way_at].steps)
        way[way_at].steps = way[i].steps + 1;
    way_at = i;
}

/* here is a new place, or a better way to it: its node, or -1 */
static int keep(int parent, const uint8_t *keys, int units)
{
    int x = whole(PLAYER + X), y = whole(PLAYER + Y), boss = bosses(), energy = word(PLAYER + HITS), *slot, k;
    int tried = 0, at = many;
    uint64_t key = place_key();
    struct node *n;

    slot = find(key);
    if (*slot) {
        n = &nodes[*slot - 1];
        k = steps[here] + step_cost(nodes[places[here]].key, key);
        if (k < steps[n->place])
            steps[n->place] = k;
        else if (steps[n->place] + 1 < steps[here])
            steps[here] = steps[n->place] + 1;
        here = n->place;
        if (energy < n->energy || (energy == n->energy && frame + 60 > n->frame))
            return -1;
    }
    if (!state_ready() || count == TABLE / 2)
        return -1;
    if (count == room)
        nodes = realloc(nodes, (size_t)(room = room * 2 + 1024) * sizeof *nodes);
    if (*slot) {
        at = nodes[*slot - 1].place;
        tried = nodes[*slot - 1].tried / 2;     /* the old one stays on the way to others, but isn't gone back to */
        bytes -= nodes[*slot - 1].size;
        free(nodes[*slot - 1].pack);
        nodes[*slot - 1].pack = 0;
    }
    k = count++;
    n = &nodes[k];
    memset(n, 0, sizeof *n);
    *slot = k + 1;
    n->key = key;
    n->frame = frame;
    n->parent = parent;
    n->energy = energy;
    n->held = held;
    n->boss = boss;
    n->x = x;
    n->y = y;
    n->units = units;
    n->tried = tried;
    n->place = at;
    n->fights = fights;
    n->boss_was = boss_was;
    n->firm = !(word(PLAYER + 0x80) & 0x1F) || word(PLAYER + 0x80) & 0x200;    /* he stands, or is on a ladder */
    places[at] = k;
    if (at == many) {
        steps[at] = many ? steps[here] + step_cost(nodes[places[here]].key, key) : ways ? way[way_at].steps : 0;
        k = way_find(key);
        if (k < ways && way[k].steps < steps[at])
            steps[at] = way[k].steps;
        many++;
    }
    k = count - 1;
    here = at;
    if (units)
        memcpy(n->keys = malloc((size_t)units), keys, (size_t)units);
    state_take(work);
    n->size = squeeze(work, packed);
    memcpy(n->pack = malloc(n->size), packed, n->size);
    bytes += n->size;
    return k;
}

static int furthest[1 << 18];       /* the places, the furthest on first */
/* 0 to 1: how far on it is, of what's behind the first and before the furthest */
static int goal, goal_x, goal_y;     /* a place to make for, if one is given */
static double away(const struct node *n)
{
    return abs(n->x - goal_x) + abs(n->y - goal_y);
}

static double way_on(int place)
{
    int on = steps[place] - steps[0];

    if (goal) {
        double r = 1 - away(&nodes[places[place]]) / (away(&nodes[0]) + 1);
        return r + (nodes[places[place]].key & 4 ? 0.2 : 0);
    }

    return on < 0 ? 0 : 1.0 * on / (steps[furthest[0]] - steps[0] + 1);
}

static int by_steps(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    double d = goal ? way_on(y) - way_on(x) : 0;

    if (d != 0)
        return d < 0 ? -1 : 1;
    return steps[x] != steps[y] ? steps[y] - steps[x] : y - x;
}

static void sort_places(void)
{
    int i;

    for (i = 0; i < many; i++)
        furthest[i] = i;
    qsort(furthest, (size_t)many, sizeof *furthest, by_steps);
}

/* where to go on from: the places furthest on most, or those reached last, or any; those less tried, and
 * those with much of X left */
static int pick(void)
{
    static int turns;
    int i, k, best = places[many - 1], how = (int)dice(6);
    uint32_t some = many < 100 ? (uint32_t)many : 100;
    double r, most = -1e9;

    if (turns++ % 20 == 0)
        sort_places();
    for (i = 0; i < 12; i++) {
        k = how < 4 ? furthest[dice(some)] : how == 4 ? many - 1 - (int)dice(some) : (int)dice((uint32_t)many);
        if (k >= many)
            continue;
        r = (0.2 + way_on(k)) * (0.2 + nodes[places[k]].energy / 16.0) / (1 + nodes[places[k]].tried);
        if (r > most)
            most = r, best = places[k];
    }
    return best;
}

static uint64_t played;

/* on from there with keys of chance; the node where the stage is won, or -1 */
static int explore(int k)
{
    static uint8_t keys[4096];
    int from = k, units = 0, left = 0, dir = 0, jump = 0, fire = 0, dash = 0, period = 3, at = 0, n, idle = 0, new;
    int bias = (int)dice(6), length = dice(6) ? 60 : 200;
    static const int right[6] = { 80, 60, 45, 30, 12, 50 }, up[6] = { 20, 20, 20, 20, 20, 60 };    /* the last climbs */

    if (goal && goal_y < nodes[k].y - 40 && dice(2))
        bias = 5;
    nodes[k].tried++;
    go_to(k);
    for (n = 0; n < length && idle < 1500 && units < 4000; idle++) {
        int m = 0, d;
        if (!left--) {
            left = 1 + (int)dice(dice(5) ? 12 : 40);
            d = (int)dice(100);
            dir = d < 12 ? 0 : d < up[bias] ? UP : d < up[bias] + 6 ? DOWN : (int)dice(100) < right[bias] ? RIGHT : LEFT;
            if (dir & (UP | DOWN) && dice(3) == 0)
                dir |= dice(2) ? RIGHT : LEFT;
            jump = (int)dice(4);                /* no, held, taps, taps */
            period = 2 + (int)dice(4);
            fire = (int)dice(4);                /* no, taps, taps, held */
            dash = dice(4) == 0;
            if (dir & (UP | DOWN) && dice(3)) {         /* a ladder: a jump lets go of it, a shot stops on it */
                jump = fire = dash = 0;
                left += (int)dice(20);
            }
            if (bias == 5 && dice(4) == 0) {            /* a jump to a ladder, and hold on */
                dir = UP | ((goal && dice(3) ? goal_x > whole(PLAYER + X) : dice(2)) ? RIGHT : LEFT);
                jump = 1;
                fire = 0;
                dash = dice(2);
                left = 6 + (int)dice(24);
            }
            at = 0;
        }
        m = dir;
        if (jump == 1 || (jump > 1 && at % (period + 1) < period))
            m |= JUMP;
        if (fire == 3 || (fire && at % 2))
            m |= FIRE;
        if (dash)
            m |= DASH;
        if (dice(real ? 60 : 400) == 0)
            m |= WEAPON;
        at++;
        play(m);
        played += UNIT;
        keys[units++] = (uint8_t)m;
        if (!scene())
            n++;
        if (won()) {
            uint64_t end = frame + 300;         /* and see that it goes on */
            while (frame < end && !cpu_stopped)
                play(0), keys[units++] = 0;
            if (count == room)
                nodes = realloc(nodes, (size_t)(room = room * 2 + 1024) * sizeof *nodes);
            memset(&nodes[count], 0, sizeof *nodes);
            nodes[count].parent = from;
            nodes[count].units = units;
            memcpy(nodes[count].keys = malloc((size_t)units), keys, (size_t)units);
            nodes[count].frame = frame;
            return count++;
        }
        if (lost())
            break;
        if (units % 3 == 0 && (new = keep(from, keys, units)) >= 0) {
            from = new;
            units = 0;
            n = n > 30 ? n - 30 : 0;            /* it leads somewhere: go on */
        }
    }
    return -1;
}

static void write_out(const char *start, const char *path, int k)
{
    FILE *in = fopen(start, "r"), *f = fopen(path, "w");
    int *way = malloc((size_t)count * sizeof *way), n = 0, i, u, b, was = held_first;
    char s[256];

    while (in && f && fgets(s, sizeof s, in))
        fputs(s, f);
    if (in)
        fclose(in);
    for (; k >= 0; k = nodes[k].parent)
        way[n++] = k;
    if (f)
        fprintf(f, "# Found by mmxdos-play from here on.\n");
    for (i = n - 2; f && i >= 0; i--)
        for (u = 0; u < nodes[way[i]].units; u++) {
            uint64_t at = nodes[way[i + 1]].frame + (uint64_t)u * UNIT + 1;
            int m = nodes[way[i]].keys[u];
            for (b = 0; b < KEYS; b++)
                if ((m ^ was) >> b & 1)
                    fprintf(f, "%llu %s %s\n", (unsigned long long)at, m >> b & 1 ? "down" : "up", names[b]);
            was = m;
        }
    if (f)
        fclose(f);
    free(way);
}

static void picture(const char *path)
{
    static uint8_t index[64000];
    FILE *f = fopen(path, "wb");
    int i, c;

    vga_indexes(index);
    if (!f)
        return;
    fprintf(f, "P6 320 200 255\n");
    for (i = 0; i < 64000; i++)
        for (c = 0; c < 3; c++)
            fputc(vga_dac[index[i] * 3 + c] * 255 / 63, f);
    fclose(f);
}

/* till when X has lived on from each node */
static uint64_t *lived(void)
{
    uint64_t *alive = malloc((size_t)count * sizeof *alive);
    int i;
    for (i = 0; i < count; i++)
        alive[i] = nodes[i].frame;
    for (i = count - 1; i > 0; i--)             /* a node comes after its parent */
        if (alive[i] > alive[nodes[i].parent])
            alive[nodes[i].parent] = alive[i];
    return alive;
}

/* the goal is reached, by one who lives on */
static int there(void)
{
    uint64_t *alive = lived();
    int i, yes = 0;
    for (i = 0; i < count && !yes; i++)
        yes = nodes[i].firm && abs(nodes[i].x - goal_x) <= 32 && abs(nodes[i].y - goal_y) <= 12 && alive[i] >= nodes[i].frame + 200;
    free(alive);
    return yes;
}

int main(int argc, char **argv)
{
    char path[1200];
    const char *error, *ppm = 0;
    int i, k, end = -1, seconds = 60, last = 0, best;
    time_t t0 = time(0), looked = t0;
    uint64_t stop;

    if (argc < 5) {
        fprintf(stderr, "mmxdos-play GAME_FOLDER START_SCRIPT FRAME OUT_SCRIPT [-s SECONDS] [-r SEED] [-g X,Y] [-p PPM]\n");
        return 2;
    }
    for (i = 5; i + 1 < argc; i += 2) {
        if (!strcmp(argv[i], "-s"))
            seconds = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "-r"))
            seed = strtoull(argv[i + 1], 0, 10) * 7919 + 1;
        else if (!strcmp(argv[i], "-g"))        /* X,Y: make for there */
            goal = sscanf(argv[i + 1], "%d,%d", &goal_x, &goal_y) == 2;
        else if (!strcmp(argv[i], "-p"))
            ppm = argv[i + 1];
    }
    M = calloc(1, MEM_SIZE);
    use_c = quiet = 1;
    snprintf(path, sizeof path, "%s/MMXRUN.EXE", argv[1]);
    if ((error = exe_load(path)) || (i = script_load(argv[2]))) {
        fprintf(stderr, "%s\n", error ? error : "the script is wrong");
        return 1;
    }
    machine_start(argv[1]);
    frame = strtoull(argv[3], 0, 10);
    for (stop = 1110; stop < frame; stop += UNIT * 3) {
        machine_run(stop * FRAME);
        way_note();
    }
    machine_run(frame * FRAME);
    way_note();
    run_event = press;
    next_event = ~0ull;
    for (i = 0; i < KEYS; i++)                  /* it may be a script of this program's, to go on from */
        held |= keys_down[codes[i]] ? 1 << i : 0;
    held_first = held;
    base = malloc(state_size());
    work = malloc(state_size());
    packed = malloc(state_size() * 2 + 16);
    stage = whole(STAGE);
    lives = whole(LIVES);
    wanted = held;
    for (i = 0; (scene() || !state_ready()) && i < 1000; i++)   /* till he's there */
        play(held);
    state_take(base);
    /* the script's own keys are let go by then, so the frames between need no lines: but its last must be before */
    nodes = 0;
    keep(-1, 0, 0);
    printf("stage %d from frame %llu, X at %d %d, energy %d, lives %d\n", stage, (unsigned long long)frame,
           nodes[0].x, nodes[0].y, nodes[0].energy, lives);
    while (end < 0 && time(0) - t0 < seconds && count < TABLE / 2 - 100 && bytes < (size_t)5 << 29) {
        k = pick();
        end = explore(k);
        if (goal && end < 0 && time(0) != looked) {
            looked = time(0);
            if (there())
                break;
        }
        if (time(0) - t0 >= last + 15) {
            last = (int)(time(0) - t0);
            sort_places();
            k = places[furthest[0]];
            printf("%3d s: %d places, %d MB, %d00 frames; furthest, %d steps, at %d %d (frame %llu), energy %d, boss %d\n", last, many,
                   (int)(bytes >> 20), (int)(played / 100), steps[furthest[0]], nodes[k].x, nodes[k].y, (unsigned long long)nodes[k].frame,
                   nodes[k].energy, nodes[k].boss);
            fflush(stdout);
        }
    }
    best = count - 1;
    if (end >= 0)
        printf("WON at frame %llu, after %d s and %llu frames of play\n", (unsigned long long)nodes[end].frame,
               (int)(time(0) - t0), (unsigned long long)played), best = end;
    else {
        double r, most = -9999;                  /* to go on from: far, and not half dead */
        uint64_t *alive = lived();
        sort_places();
        for (i = 0; i < many; i++) {
            const struct node *n = &nodes[places[i]];
            r = 3.0 * way_on(i) + (n->energy < 16 ? n->energy : 16) / 10.0 - 3 * (int)(n->key & 1) -
                (alive[places[i]] < n->frame + (n->boss ? 60 : 200) ? goal ? 1000 : 5 : 0) -
                (n->firm ? 0 : goal ? 1000 : 1) - (goal ? n->boss * 0.7 : 0);        /* he may be falling into a pit */
            if (r > most)
                most = r, best = places[i];
        }
        free(alive);
        printf("not won; at frame %llu: %d %d, energy %d, boss %d\n", (unsigned long long)nodes[best].frame, nodes[best].x, nodes[best].y, nodes[best].energy, nodes[best].boss);
        go_to(best);
    }
    write_out(argv[2], argv[4], best);
    if (ppm)
        picture(ppm);
    snprintf(path, sizeof path, "%s.map", argv[4]);
    {
        FILE *f = fopen(path, "w");
        for (i = 0; f && i < count; i++)
            fprintf(f, "%d %d %d %d %llu %d %d\n", nodes[i].x, nodes[i].y, nodes[i].energy, nodes[i].boss,
                    (unsigned long long)nodes[i].frame, nodes[i].parent, nodes[i].tried);
        if (f)
            fclose(f);
    }
    return end < 0;
}
