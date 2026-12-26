/* The routines that are C (game/, and engine/, made from match/): found by address, and the way they call what isn't. */
#include "../game/mmx.h"
#include "machine.h"
#include <stdlib.h>
#include <string.h>

typedef uint32_t (*routine)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            uint32_t);
#define RETURNS_void 0
#define RETURNS_uint32_t 1
#define ENTRY(addr, name, ret, args) { addr, #name, (void *)name, RETURNS_##ret, #args },
#define X(address, name, returns, args) uint32_t e_##name args;
#include "engine/engine.inc"
#include "engine/enemies.inc"
#undef X
#define X(address, name, args) extern const uint32_t z_##name; void w_##name(uint32_t base);
#include "engine/waits.inc"
#undef X
const uint32_t waits_made = WAITS_MADE;
#define X(address, name, returns, args) { address, #name, (void *)e_##name, returns, #args },
/* returns: 0 nothing, 1 all of eax, 2 its low 16 bits, 3 its low 8, WAITS: see waits.h */
static const struct { uint32_t address; const char *name; void *run; int returns; const char *args; } entries[] = {
    ROUTINES(ENTRY)
#include "engine/engine.inc"            /* the ones from match/ */
#include "engine/enemies.inc"           /* the enemies, from match/enemies/ */
#undef X
#define X(address, name, args) { address, #name, (void *)w_##name, WAITS, #args },
#include "engine/waits.inc"             /* the ones that wait, from match/ */
};
#undef X
#define X(address, name, args) &z_##name,
static const uint32_t *const frames[] = {
#include "engine/waits.inc"
};
#define MANY ((int)(sizeof entries / sizeof *entries))
#define FIRST_WAITS (MANY - (int)(sizeof frames / sizeof *frames))
int c_waits(int i) { return i >= FIRST_WAITS; }
uint32_t c_frame(int i) { return *frames[i - FIRST_WAITS]; }
void c_wait_run(int i, uint32_t base) { ((void (*)(uint32_t))entries[i].run)(base); }

uint32_t (*rig_asm)(uint32_t addr, uint32_t n, const uint32_t *args);
uint32_t rig_stack;

int c_routines(void) { return sizeof entries / sizeof *entries; }
uint32_t c_address(int i) { return entries[i].address; }
const char *c_name(int i) { return entries[i].name; }

/* how many arguments it takes */
uint32_t c_arguments(int i)
{
    const char *s = entries[i].args;
    uint32_t n = 1;
    if (!strcmp(s, "(void)"))
        return 0;
    while (*s)
        n += *s++ == ',';
    return n;
}
void c_start(void) { rig_asm = asm_call; }

/* What the routine returns (as in entries) */
/* Whose sounds a routine makes: X's own are his, others' are the object's they are given */
#define OTHERS      0x29F266u
#define OTHERS_END  0x2AF790u
#define SHOTS       0x2AFAACu
#define EFFECTS     0x29D418u       /* explosions, items, the enemies' shots */
#define EFFECTS_END (EFFECTS + 32 * OBJ_SIZE)
static uint32_t maker(uint32_t i, uint32_t first)
{
    static uint8_t *his;
    uint32_t k;

    if (!his) {                                 /* his routines, and the one that fires */
        his = calloc((size_t)c_routines(), 1);
        for (k = 0; his && k < (uint32_t)c_routines(); k++) {
            uint32_t t;
            for (t = 0; t < 22; t++)
                his[k] |= mem32(0x082D92u + 4 * t) == entries[k].address;
            his[k] |= entries[k].address == 0x01D581u;
        }
    }
    if (his && his[i])
        return PLAYER;
    if ((first >= OTHERS && first < OTHERS_END && (first - OTHERS) % OBJ_SIZE == 0) ||
        (first >= EFFECTS && first < EFFECTS_END && (first - EFFECTS) % OBJ_SIZE == 0) ||
        (first >= SHOTS && first <= PLAYER && (first - SHOTS) % OBJ_SIZE == 0))
        return first;
    return sound_from;
}

int c_routine(uint32_t i, const uint32_t *a, uint32_t esp, uint32_t *result)
{
    uint32_t stack = rig_stack;

    uint32_t from = sound_from;

    rig_stack = esp;
    sound_from = maker(i, a[0]);
    *result = ((routine)entries[i].run)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
    rig_stack = stack;
    sound_from = from;
    return entries[i].returns;
}
