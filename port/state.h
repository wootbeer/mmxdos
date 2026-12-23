/* The whole state of the game: to save and load it, and to go back in time. */
#ifndef STATE_H
#define STATE_H
#include <stddef.h>
#include <stdint.h>

/* Each part of the machine shows its variables to a function that copies them, in or out */
typedef void state_part(void *at, size_t size);
void machine_state(state_part *part, int loading);
void vga_state(state_part *part);
void sound_state(state_part *part, int loading);
void music_state(state_part *part, int loading, uint8_t *memory);
void opl_state(state_part *part);

int state_ready(void);              /* not while the game has a file open: wait a little */
size_t state_size(void);
void state_take(uint8_t *out);
void state_put(const uint8_t *in);

#define SHOT_W 106                  /* a third of the screen */
#define SHOT_H 66
int state_save(const char *path);           /* 0: can't write */
const char *state_load(const char *path);   /* 0, or what's wrong; then nothing has changed */
int state_look(const char *path, int64_t *when, uint32_t shot[SHOT_W * SHOT_H]);  /* 0: none there */

#define REWIND_STEP (IPS / 30)
void rewind_keep(void);             /* remembers now, if it's time to */
int rewind_back(void);              /* a step back; 0: no further */
void rewind_forget(void);
extern size_t rewind_bytes, rewind_steps;
#endif
