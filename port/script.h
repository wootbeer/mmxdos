#ifndef SCRIPT_H
#define SCRIPT_H
#include "machine.h"
int script_load(const char *path);  /* 0; -1 no such file; else the number of a bad line */
void script_seek(void);             /* goes on from the game's time, after a load */
int script_key(const char *name);   /* its scan code, + 0x100 for an extended key; 0 for none */
#endif
