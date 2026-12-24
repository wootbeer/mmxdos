/* What the program has to say: to the terminal, and kept for the log that can be shared. */
#ifndef LOG_H
#define LOG_H
#include <stddef.h>

void note(const char *format, ...);     /* one line, without its end */
const char *short_path(const char *path);   /* its last folder and the name: the rest can have the user's name */
const char *log_notes(void);
#endif
