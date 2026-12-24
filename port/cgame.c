/* The routines that are C (game/, and engine/, made from match/): found by address, and the way they call what isn't. */
#include "../game/mmx.h"
#include "machine.h"
#include <string.h>

typedef uint32_t (*routine)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            uint32_t);
#define RETURNS_void 0
#define RETURNS_uint32_t 1
#define ENTRY(addr, name, ret, args) { addr, #name, (void *)name, RETURNS_##ret, #args },
#define X(address, name, returns, args) uint32_t e_##name args;
#include "engine/engine.inc"
#undef X
#define X(address, name, returns, type, args) type name args;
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
#undef X
#define X(address, name, returns, type, args) { address, #name, (void *)name, returns, #args },
#include "engine/enemies.inc"           /* the enemies, from the machine code */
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
int c_routine(uint32_t i, const uint32_t *a, uint32_t esp, uint32_t *result)
{
    uint32_t stack = rig_stack;

    rig_stack = esp;
    *result = ((routine)entries[i].run)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
    rig_stack = stack;
    return entries[i].returns;
}
