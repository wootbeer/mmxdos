/* For the test rig: the routines by address, so it can call them with ctypes. */
#include "mmx.h"

uint8_t *M;

void rig_set_memory(uint8_t *mem) { M = mem; }

typedef uint32_t (*routine)(uint32_t, uint32_t, uint32_t, uint32_t);

struct entry { uint32_t addr; const char *name; void *fn; int returns; };

#define ENTRY(addr, name, ret, args) { addr, #name, (void *)name, sizeof(ret) != 1 },
static const struct entry entries[] = { ROUTINES(ENTRY) { 0, 0, 0, 0 } };

/* Calls a routine with up to four dword arguments; extra ones are ignored by the C. */
uint32_t rig_call(uint32_t addr, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    for (const struct entry *e = entries; e->name; e++)
        if (e->addr == addr)
            return ((routine)e->fn)(a, b, c, d);
    return 0xDEADBEEF;
}

int rig_count(void) { return sizeof entries / sizeof entries[0] - 1; }
uint32_t rig_addr(int i) { return entries[i].addr; }
const char *rig_name(int i) { return entries[i].name; }
