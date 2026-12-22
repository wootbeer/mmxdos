/* For the C written to be compiled as the game was, with Watcom C/C++ 10.0a (tools/wmatch.py):
 * wcc386 -3r -s -d1+. Names are ours (decomp/symbols.txt), and a name of the form sub_XXXXXX,
 * data_XXXXXX, byte_XXXXXX, word_XXXXXX or dword_XXXXXX stands for its address.
 *
 * The game's own routines take their arguments on the stack and the caller pops them, and they
 * keep ebx, esi and edi: Watcom's __syscall. The Miles sound library's routines are __cdecl,
 * which here may change ebx as well, so a routine that calls one keeps ebx itself. */
#ifndef MMX_H
#define MMX_H

#define GAME __syscall
#define AILCALL __cdecl

/* Miles (AIL) */
extern void AILCALL AIL_init_sample(int sample);
extern void AILCALL AIL_set_sample_type(int sample, int format, int flags);
extern void AILCALL AIL_set_sample_address(int sample, void *start, int len);
extern void AILCALL AIL_set_sample_playback_rate(int sample, int rate);
extern void AILCALL AIL_set_sample_volume(int sample, int volume);
extern void AILCALL AIL_start_sample(int sample);
extern int AILCALL AIL_register_EOS_callback(int sample, void (GAME *fn)(int));

/* sound */
struct sound { void *start; int len; };
extern struct sound sound_table[0x90];
extern int sound_flags;                 /* 4: no music, 0x10: no sound effects */
extern int sample_count;                /* AIL sample handles there are (up to 8) */
extern int sample_handles[8];
extern short word_082ABC;
extern int GAME sound_play(int id);
extern int GAME sound_play_then(int id, void (GAME *fn)(int));
extern void GAME sound_replay(int sample, int id, void (GAME *fn)(int));

/* objects */
extern int player;                      /* X's object: its type first */

#endif
