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
#include <stdlib.h>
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

/* objects: 0xBF bytes each, packed */
struct frame { char data[0x58]; };      /* a sprite frame's record */
extern struct frame stage_frames[];     /* the stage's frames, by set */

#pragma pack(1)
/* The game's structures use bitfields: a one-bit test compiles to a byte test, and a wider
 * field's test to a mask and compare in the field's container. */
struct object_flags {
    unsigned short f0:1, f1:1, f2:1, drawn:1, f4:1, f5:1, in_use:1, on_screen:1;
    unsigned short f8:1, f9:7;
};
struct object {
    int type;
    int spawn_x, spawn_y;               /* where a spawn spot puts it */
    unsigned char spawn_facing;
    char _0d[2];
    int wreck_time;
    short weapon;                       /* a shot's weapon */
    short hits;                         /* hits left; a pickup's energy */
    short damage;
    unsigned short state;               /* its own state bits */
    struct object_flags flags;
    struct frame *frame;
    int left, x, right, top, y, bottom; /* the hitbox, in the stage's pixels */
    int boxes[12];
    int range_right, range_left, check_bottom, check_top;
    short give;                         /* a pickup's units left to give */
    short timer;
    short steps;                        /* how many moves the aimed path takes */
    unsigned char facing;               /* 0x80 facing left */
    unsigned short status;              /* X: the charge in 0xC0 (see CHARGE) */
    int speed_x, speed_y;
    int last_left, last_top, last_right, last_bottom, last_speed_x, last_speed_y;
    int aim_x, aim_y;                   /* pixels a move */
    unsigned char step_x, step_y, frac_x, frac_y;
    char _ae;
    signed char dir_x, dir_y;
    int anim_step, anim_return, anim_time;
    char _bd[2];
};
#pragma pack()
typedef char object_is_0xBF_bytes[sizeof(struct object) == 0xBF ? 1 : -1];

extern struct object player;            /* X */
/* X's charge: 0x40 charging, 0x80 ready, 0xC0 full; compared as 16 bits */
#define CHARGE(c) ((unsigned short)(player.status & 0xC0) == (unsigned short)(c))
extern struct object spawner;           /* the object others are spawned from */
extern void object_spawn(struct object *from, int type);
extern void palette_set_band(int band, int count, int set);

/* X */
extern int weapon;                      /* X's weapon */
struct upgrades {
    unsigned short part0:1, part1:1, part2:1, arms:1;  /* arms: special weapons charge too */
    unsigned short u4:12;
};
extern struct upgrades upgrades;

/* the game */
extern int stage;                       /* the stage being played */

#endif
