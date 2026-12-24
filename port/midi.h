/* The songs as General MIDI, with a SoundFont of the player's: what a Sound Canvas was to the original. */
#ifndef MIDI_H
#define MIDI_H
#include <stdint.h>

void midi_folders(const char *first, const char *second);  /* where a .sf2 or .sf3 may be */
/* What the songs go to: nothing, a SoundFont, or `midi_send`. 1 if there is one, and it's used */
enum { MIDI_OFF, MIDI_FONT, MIDI_DEVICE };
int midi_use(int what);
extern void (*midi_send)(int status, int a, int b);     /* to a device; 0: there is none */
void midi_level(int percent);       /* how loud a device plays */
void midi_quiet(void);              /* end what sounds in the device */
void midi_wait(int on);             /* the game waits: a device gets nothing. Then music_midi goes on */
const char *midi_name(void);        /* of the file, "" for none */
int midi_on(void);
void midi_reset(void);              /* a song starts: silence, and the channels as they come */
void midi_program(int channel, int program);
void midi_volume(int channel, int volume);
void midi_note(int channel, int key, int velocity);
void midi_note_end(int channel, int key);
void midi_sample(int32_t out[2]);   /* the next at 44100 Hz */
#endif
