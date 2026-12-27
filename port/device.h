/* The computer's MIDI devices: a real MT-32 or Sound Canvas, or a program that plays as one. */
#ifndef DEVICE_H
#define DEVICE_H
#include <stdint.h>

int device_open(int which);         /* counted from 1; 0: closes it. 1 if it's open: midi_send goes to it */
const char *device_name(void);      /* of the one asked for last, "" for none */
int device_gone(void);              /* it was pulled out */
/* The game's time `game` is heard at `real` (of SDL's counter); `rate` of the one are a second */
void device_time(uint64_t game, uint64_t real, double rate);
#endif
