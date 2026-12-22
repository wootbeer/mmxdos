/* For the C written to be compiled as the game was, with Watcom C/C++ 10.0a (tools/wmatch.py):
 * wcc386 -3s -s -ols. Names are ours (decomp/symbols.txt), and a name of the form sub_XXXXXX,
 * data_XXXXXX, byte_XXXXXX, word_XXXXXX or dword_XXXXXX stands for its address.
 *
 * -3s: every routine takes its arguments on the stack, the caller pops them, and keeps ebx,
 * esi and edi; the C library is the one for that (clib3s), so its headers can be included as
 * they are. The Miles sound library's routines are __cdecl (its header says so), which may
 * change ebx, so a routine that calls one keeps ebx itself. */
#ifndef MMX_H
#define MMX_H

#include <stdio.h>
#include <string.h>

#define AILCALL __cdecl

/* Miles (AIL) */
extern void AILCALL AIL_startup(void);
extern void AILCALL AIL_shutdown(void);
extern int AILCALL AIL_set_preference(int number, int value);
extern int AILCALL AIL_install_DIG_INI(void);
extern int AILCALL AIL_install_MDI_INI(void);
extern void AILCALL AIL_uninstall_DIG_driver(int dig);
extern void AILCALL AIL_uninstall_MDI_driver(int mdi);
extern int AILCALL AIL_allocate_sample_handle(int dig);
extern int AILCALL AIL_allocate_sequence_handle(int mdi);
extern void AILCALL AIL_init_sample(int sample);
extern void AILCALL AIL_set_sample_type(int sample, int format, int flags);
extern void AILCALL AIL_set_sample_address(int sample, void *start, int len);
extern void AILCALL AIL_set_sample_playback_rate(int sample, int rate);
extern void AILCALL AIL_set_sample_volume(int sample, int volume);
extern void AILCALL AIL_start_sample(int sample);
extern void AILCALL AIL_end_sample(int sample);
extern int AILCALL AIL_sample_status(int sample);
#define SMP_DONE 2
extern int AILCALL AIL_init_sequence(int seq, void *start, int num);
extern void AILCALL AIL_start_sequence(int seq);
extern void AILCALL AIL_end_sequence(int seq);
extern int AILCALL AIL_sequence_status(int seq);
extern void AILCALL AIL_set_sequence_loop_count(int seq, int loops);
extern void AILCALL AIL_set_sequence_volume(int seq, int volume, int ms);
extern int AILCALL AIL_sequence_volume(int seq);
extern void AILCALL AIL_stop_sequence(int seq);
extern void AILCALL AIL_resume_sequence(int seq);
#define SEQ_DONE 2
#define SEQ_PLAYING 4
#define SEQ_STOPPED 8
extern int AILCALL AIL_register_EOS_callback(int sample, void (*fn)(int));

/* sound */
struct sound { void *start; int len; };
extern struct sound sound_table[0x90];
extern struct sound song_table[8];
extern int music_sequence;              /* the AIL sequence handle */
extern int music_saved_volume;          /* the song's volume before music_fade */

extern int sound_flags;                 /* 4: no music, 0x10: no sound effects */
extern int sample_count;                /* AIL sample handles there are (up to 8) */
extern int sample_handles[8];
extern short sound_effects_on;          /* the effects wanted (and some playing on their own) */
extern short sound_started;             /* AIL started */
extern int digital_driver;              /* the digital (effects) driver, 0 if none */
extern int midi_driver;                 /* the MIDI (music) driver, 0 if none */
extern FILE *sound_file;
extern char song_buffer[];
extern int song_buffer_peak;            /* the most of song_buffer used */
extern int sound_play(int id);
extern int sound_play_then(int id, void (*fn)(int));
extern void sound_replay(int sample, int id, void (*fn)(int));

/* the screen, the keyboard, leaving */
extern void set_text_mode(void);
extern void wait_key_or_time(void);
extern void timer_start(void);
extern void game_exit(int code);

/* objects */
extern int player;                      /* X's object: its type first */

#endif
