/* The routines that wait, as C: machine.c runs them (see engine/waits.h) */
#ifndef PORT_WAITS_H
#define PORT_WAITS_H
#include <stdint.h>
#define WAITS_BACK (RETURN_CELL + 0x10)     /* what they call comes back here */
#define RETURN_CELL 0x003FF000u
#define WAITS_MARK 0xC0000000u              /* + the routine's address, in its frame */
void waits_call(uint32_t place, uint32_t address, uint32_t n, const uint32_t *args);
void waits_rest(uint32_t place);
void waits_return(uint32_t result);
extern const uint32_t waits_made;           /* which frames these are (cgame.c) */
#endif
