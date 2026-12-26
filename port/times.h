/* The best time of each stage, in mmxdos-times.txt beside mmxdos.ini: a line each, the stage and its time. */
#ifndef TIMES_H
#define TIMES_H
#include <stddef.h>

void times_load(void);
int times_best(int stage);          /* in ticks of 1/120 s; 0: none */
int times_new(int stage, int time); /* the stage is cleared; 1: the best so far, and kept */
void times_text(int time, char *out, size_t size);
int stage_find(const char *name);    /* `chillpenguin` and so on, as in the file; -1: none */
#endif
