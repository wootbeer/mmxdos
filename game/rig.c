/* For the test rig: the routines by address, so it can call them with ctypes. */
#include "mmx.h"

uint8_t *M;

void rig_set_memory(uint8_t *mem) { M = mem; }

uint32_t (*rig_asm)(uint32_t addr, uint32_t n, const uint32_t *args);
uint32_t rig_stack;
void rig_set_asm(void *fn) { rig_asm = (uint32_t (*)(uint32_t, uint32_t, const uint32_t *))fn; }

typedef uint32_t (*routine)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            uint32_t, uint32_t);

struct entry { uint32_t addr; const char *name; void *fn; int returns; };

#define RETURNS_void 0
#define RETURNS_uint32_t 1
#define ENTRY(addr, name, ret, args) { addr, #name, (void *)name, RETURNS_##ret },
static const struct entry entries[] = { ROUTINES(ENTRY) ENEMY_ROUTINES(ENTRY) { 0, 0, 0, 0 } };

/* Calls a routine with up to eight dword arguments; extra ones are ignored by the C (cdecl). */
uint32_t rig_call(uint32_t addr, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                  uint32_t f, uint32_t g, uint32_t h)
{
    for (const struct entry *x = entries; x->name; x++)
        if (x->addr == addr)
            return ((routine)x->fn)(a, b, c, d, e, f, g, h);
    return 0xDEADBEEF;
}

int rig_returns(int i) { return entries[i].returns; }

int rig_count(void) { return sizeof entries / sizeof entries[0] - 1; }
uint32_t rig_addr(int i) { return entries[i].addr; }
const char *rig_name(int i) { return entries[i].name; }
