/* What the routines made from match/ (tools/port_c.py) are written with: the game's memory by
 * address, as in game/mmx.h. */
#ifndef ENGINE_H
#define ENGINE_H
#include <stdint.h>
#include <string.h>

extern uint8_t *M;
#define U8(a)  (*(uint8_t  *)(M + (uint32_t)(a)))
#define I8(a)  (*(int8_t   *)(M + (uint32_t)(a)))
#define U16(a) (*(uint16_t *)(M + (uint32_t)(a)))
#define I16(a) (*(int16_t  *)(M + (uint32_t)(a)))
#define U32(a) (*(uint32_t *)(M + (uint32_t)(a)))
#define I32(a) (*(int32_t  *)(M + (uint32_t)(a)))

/* The locals the original has on its stack, on the game's. They start as 0: a few are used before
 * they're set (which way the dust of a wall slide faces), and the original gets what was there. */
extern uint32_t rig_stack;
#define LOCALS(n) (rig_stack -= (n), memset(M + rig_stack, 0, (n)), rig_stack)
#define FREE(n)   (rig_stack += (n))

void sound_asked(int id);           /* port/sound.c */
#include "../extras.h"
#define MENDS extra[X_MENDS]        /* the original's mistakes put right */

/* a routine by its address: the original's, or, if it is C, that */
extern uint32_t (*rig_asm)(uint32_t address, uint32_t n, const uint32_t *args);
#define CALL(address, ...) rig_asm((address), sizeof((uint32_t[]){__VA_ARGS__}) / 4, (const uint32_t[]){__VA_ARGS__})
#define CALL0(address) rig_asm((address), 0, 0)

/* a bitfield's bits set to a value; the value it then has */
#define BITS(n) static inline int32_t BITS##n(uint32_t a, int at, uint32_t mask, uint32_t v) \
{ \
    U##n(a) = (uint##n##_t)((U##n(a) & ~(mask << at)) | (v & mask) << at); \
    return (int32_t)(v & mask); \
}
BITS(8)
BITS(16)
BITS(32)
#undef BITS

/* the C library's */
#define COPY(to, from, n) memmove(M + (to), M + (from), (n))
#define E_abs(x) ({ int32_t v_ = (int32_t)(x); v_ < 0 ? -v_ : v_; })
#define E_memset(a, c, n) ({ uint32_t a_ = (a); memset(M + a_, (int)(c), (n)); a_; })
#define E_memcpy(a, b, n) ({ uint32_t a_ = (a); memmove(M + a_, M + (b), (n)); a_; })
#define E_strcpy(a, b) ({ uint32_t a_ = (a); strcpy((char *)M + a_, (char *)M + (b)); a_; })
#define E_strcat(a, b) ({ uint32_t a_ = (a); strcat((char *)M + a_, (char *)M + (b)); a_; })
#define E_strlen(a) ((uint32_t)strlen((char *)M + (a)))
#define E_strcmp(a, b) strcmp((char *)M + (a), (char *)M + (b))

#define X(address, name, returns, args) uint32_t e_##name args;
#include "engine.inc"
#undef X
#endif
