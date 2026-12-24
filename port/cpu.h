/* A small 386 for the routines that aren't C yet: they run from the player's own MMXRUN.EXE.
 * Only what the game uses: 32-bit flat code, no segments, no paging, no floating point. */
#ifndef CPU_H
#define CPU_H
#include <stdint.h>

#define MEM_SIZE 0x00400000u        /* code, data, bss, the stack, and our own bits at the top */
#define VGA      0x003A0000u        /* the VGA window: the game's data covers 0xA0000 here */
#define RETURN   0x003FF000u        /* a call into the game returns here */
#define TRAP     0xF0               /* int F0h: a routine done natively */

enum { EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI };
enum { RAN, REACHED, STOPPED };     /* cpu_run: the count ran out, at `until`, stopped */

struct cpu {
    uint32_t r[8], ip;
    uint32_t z, s, p;               /* results the zero, sign and parity flags come from */
    uint8_t cf, of, af, df, intf;
};
extern struct cpu cpu;
extern uint8_t *M;                  /* the game's memory */
extern uint64_t cpu_ran;            /* instructions, in every run */

int cpu_run(uint32_t count, uint32_t until);
void cpu_stop(const char *why, ...); /* ends every run under way */
extern uint32_t cpu_past;              /* reads and writes above the game's memory */
extern int cpu_stopped;
extern int cpu_rest;                /* set by a native routine: the run ends here, as if its count had */
extern char cpu_why[256];

/* what the machine gives the CPU */
uint32_t port_in(uint32_t port, int size);
void port_out(uint32_t port, uint32_t value, int size);
void interrupt_call(int n);         /* int n; TRAP: a native routine, cpu.ip after the int */
int wide_hook(uint32_t address);    /* the byte that was there */
uint32_t vga_read(uint32_t offset, int size);
void vga_write(uint32_t offset, uint32_t value, int size);

static inline uint32_t mem32(uint32_t a) { return *(uint32_t *)(M + a); }
static inline void set32(uint32_t a, uint32_t v) { *(uint32_t *)(M + a) = v; }
#endif
