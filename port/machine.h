/* The machine the game runs on: what DOS, the BIOS, the VGA, the timer, the keyboard and the
 * sound library gave it. */
#ifndef MACHINE_H
#define MACHINE_H
#include "cpu.h"
#include <stddef.h>
#include <stdio.h>

#define IPS   25000000u             /* instructions a second: the game's clock (a fast 486) */
#define FRAME (IPS / 60)

/* exe.c */
extern uint32_t code_size, stack_top;
const char *exe_load(const char *path);
void sha1_hex(const uint8_t *data, size_t n, char out[41]);

/* machine.c */
extern uint64_t now;                /* instructions so far, at the start of the slice running */
extern int use_c;                   /* the routines that are C run as C, not from the EXE */
extern int check_c;                 /* each call of the C checked against the original */
extern uint32_t c_checked[], c_wrong[], c_wrong_at[];  /* by routine: checks, differences, where */
int machine_in_menu(void);         /* a menu, a picture or the opening, not a stage */
extern int real_time;               /* the clock's time to the game (its random seed), not always the same */
extern int quiet;                   /* don't print what the game prints */
void machine_start(const char *folder);
void machine_run(uint64_t until);   /* runs the game to this time */
void machine_key(int scan, int extended, int down);
extern uint8_t keys_down[0x200];    /* by scan code, + 0x100 for the extended ones */
enum { WITH_ARGUMENT, IRQ, PLAIN_CALL };
void interrupt(uint32_t handler, int kind, uint32_t argument);
uint32_t asm_call(uint32_t address, uint32_t n, const uint32_t *args);
char *game_path(const char *name, char *out, size_t size);
typedef void event_fn(void);
extern uint64_t next_event;         /* the input script's next line, ~0 for none */
extern event_fn *run_event;
void try_start(void);               /* trying routines one by one (try.c) from the game as it is */
uint32_t try_call(int i, const uint32_t *args, int go_on);     /* 0: the original didn't end; 1: the same; or where not */
int try_routines(int times, const char *only, uint32_t from);
uint32_t c_arguments(int i);          /* how many arguments routine i takes */
int c_routines(void);               /* cgame.c: how many there are */
enum { WAITS = 4 };
int c_waits(int i);                 /* it waits (waits.h) */
uint32_t c_frame(int i);            /* the size of its variables */
void c_wait_run(int i, uint32_t base);
extern FILE *call_log;             /* the game's calls, a line each */
extern int use_waits;               /* those are C too */
uint32_t machine_caller(void);      /* the way back of the routine just entered; into C, that routine */
int c_routine(uint32_t address, const uint32_t *args, uint32_t esp, uint32_t *result);
void c_start(void);
uint32_t c_address(int i);
const char *c_name(int i);

/* vga.c */
extern uint8_t vga_dac[768];
extern int vga_mode;
extern uint32_t vga_pictures;       /* how many have been shown (not those drawn over the last) */
extern void (*vga_shown)(void);     /* called at each */
void vga_start(void);
void vga_set_mode(int mode);
void vga_indexes(uint8_t out[320 * 200]);   /* the screen shown, a colour number a pixel */
uint32_t vga_in(uint32_t port);
int vga_out(uint32_t port, uint32_t value);

/* sound.c */
uint32_t sound_call(const char *name);
uint64_t sound_due(void);           /* when the next sound or song ends, ~0 for none */
void sound_update(void);            /* ends what has finished; callbacks wait for sound_callbacks */
void sound_callbacks(void);
extern FILE *sound_log;
extern FILE *sound_wav;             /* all that is mixed also goes here */
#define SOUND_RATE 44100
int sound_music(void);             /* have the music heard; 0: no SAMPLE.OPL in the game's folder */
void sound_own_music(int on);       /* files of the player's for the songs (tracks.h) */
extern uint32_t sound_from;         /* the object whose routine runs, 0 for none */
void sound_asked(int id);           /* sound_play is called */
extern int sound_tone_x;            /* sound_preview's tone is as X's sounds */
extern int sound_level[3];          /* all, the music, the effects: 0 to 100 */
void sound_preview(int16_t *out, int frames, int *tone);
int sound_take(int16_t *out, int frames);   /* stereo samples made so far; how many */
uint32_t arg(int n);                /* the nth argument of the routine just entered */
#endif
