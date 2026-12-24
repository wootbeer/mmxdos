/* What the routines that wait (tools/port_c.py) are written with. Each is left at every call and wait, and
 * goes on later from that place. Its frame is on the game's stack: the variables (v), arrays and
 * structures after them (at), the place, and which routine it is; then ebp, the way back and the
 * arguments, as in any other. */
#ifndef WAITS_H
#define WAITS_H
#include "engine.h"
#include "../cpu.h"
#include "../waits.h"

#define ROUND(n) (((uint32_t)(n) + 3) & ~3u)
#define FRAME(name, slots) ROUND(sizeof(struct name)) + (slots)
#define PLACE(name) U32(base + z_##name)
#define ARG(name, i) U32(base + z_##name + 16 + 4 * (i))

/* the call of a routine, whichever it is; its result is there after it */
#define STEP(n, address, ...) do { \
        const uint32_t a_[] = { __VA_ARGS__ }; \
        waits_call(n, address, sizeof a_ / 4, a_); return; s##n:; } while (0)
#define STEP0(n, address) do { waits_call(n, address, 0, 0); return; s##n:; } while (0)
#define RESULT cpu.r[EAX]
/* until the next interrupt */
#define WAIT(n) do { waits_rest(n); return; s##n:; } while (0)
#define GIVE(x) do { waits_return((uint32_t)(x)); return; } while (0)
#endif
