/* The routines that are C (game/): found by address, and the way they call what isn't. */
#include "../game/mmx.h"

typedef uint32_t (*routine)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            uint32_t);
#define RETURNS_void 0
#define RETURNS_uint32_t 1
#define ENTRY(addr, name, ret, args) { addr, #name, (void *)name, RETURNS_##ret },
static const struct { uint32_t address; const char *name; void *run; int returns; } entries[] = { ROUTINES(ENTRY) };

uint32_t (*rig_asm)(uint32_t addr, uint32_t n, const uint32_t *args);
uint32_t rig_stack;
uint32_t asm_call(uint32_t address, uint32_t n, const uint32_t *args);

int c_routines(void) { return sizeof entries / sizeof *entries; }
uint32_t c_address(int i) { return entries[i].address; }
const char *c_name(int i) { return entries[i].name; }
void c_start(void) { rig_asm = asm_call; }

/* Whether the routine gives a result */
int c_routine(uint32_t i, const uint32_t *a, uint32_t esp, uint32_t *result)
{
    uint32_t stack = rig_stack;

    rig_stack = esp;
    *result = ((routine)entries[i].run)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
    rig_stack = stack;
    return entries[i].returns;
}
