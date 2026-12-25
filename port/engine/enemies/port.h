/* What the enemies (tools/port_enemies.py) are written with: their source is match/enemies/, whose pointers
 * are the game's, 32 bits. Here a pointer in a variable is the machine's own, into the block that is the
 * game's memory (M); one that is kept in that memory is its address there. */
#ifndef PORT_H
#define PORT_H
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint8_t *M;
extern uint32_t rig_stack;                                                      /* the game's stack pointer */
extern uint32_t (*rig_asm)(uint32_t address, uint32_t n, const uint32_t *args); /* a routine by its address */
#define CALL(address, ...) rig_asm((address), sizeof((uint32_t[]){__VA_ARGS__}) / 4, (const uint32_t[]){__VA_ARGS__})
#define CALL0(address) rig_asm((address), 0, 0)
#define X(address, name, returns, args) uint32_t e_##name args;
#include "../engine.inc"
#undef X
#include "natives.h"

/* the Wide mode's: how far past the original's sides things come and go; 0 without it (port/wide.c) */
extern int32_t view_left, view_right;

#ifdef __clang__
#pragma clang diagnostic ignored "-Wpragma-pack"    /* it's for what includes this, too */
#endif
#pragma pack(1)                         /* as the game's structures are */
#define long int                        /* the game's: 32 bits */
#undef __cdecl
#define __cdecl

/* an address as a pointer, a pointer as its address, and the game's null, which it does read now and then */
#define INTO(address) ((void *)(M + (uint32_t)(address)))
#define AT(pointer) ((uint32_t)((const uint8_t *)(pointer) - M))
#define NOTHING ((void *)M)

/* a pointer that is kept in the game's memory; reading it, and setting it */
#define PTR_TO(type) union { uint32_t at; type *of[0]; }
#define HOST(p) ((__typeof__((p).of[0]))(M + (p).at))
#define KEEP(p, value) ({ __typeof__((p).of[0]) v_ = (value); (p).at = AT(v_); v_; })

/* a variable of the game's, and a text; a routine's address, and the call of one */
#define IN_GAME(name, address) (*(__typeof__(name) *)(M + (address)))
#define TEXT(address, text) ((char *)INTO(address))
#define ROUTINE(name) INTO(AT_##name)
#define GAME(address) ((int)CALL0((uint32_t)(address)))

/* a local whose address is passed on: on the game's stack, till the routine is left */
static inline void unstack(uint32_t *was) { rig_stack = *was; }
#define STACK(type, name) \
    uint32_t name##_was __attribute__((cleanup(unstack))) = rig_stack; \
    type *name = INTO(rig_stack -= sizeof(type))

/* mmx.h's AS_INT: the original reads four bytes for what is in the first one or two */
#define WORD_OF(w) ({ int i_ = 0; memcpy(&i_, &(w), sizeof(w) < 4 ? sizeof(w) : 4); i_; })
#endif
