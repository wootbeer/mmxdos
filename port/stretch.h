/* Sound made longer or shorter at the same pitch, for the game speed. */
#ifndef STRETCH_H
#define STRETCH_H
#include <stdint.h>
#define STRETCH_MOST 4096           /* the most given at once */
/* n stereo samples in, made at `speed` percent; out gets those ready: how many, STRETCH_ROOM at most */
#define STRETCH_ROOM 16384
int stretch(const int16_t (*in)[2], int n, int speed, int16_t (*out)[2]);
void stretch_forget(void);
#endif
