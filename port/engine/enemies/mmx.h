/* Made by tools/port_enemies.py from match/mmx.h: not to be edited. */
/* For the C written to be compiled as the game was, with Watcom C/C++ 10.0a (tools/wmatch.py):
 * wcc386 -3s -s -olsa. Names are ours (decomp/symbols.txt), and a name of the form sub_XXXXXX,
 * data_XXXXXX, byte_XXXXXX, word_XXXXXX or dword_XXXXXX stands for its address.
 *
 * -3s: every routine takes its arguments on the stack, the caller pops them, and keeps ebx,
 * esi and edi; the C library is the one for that (clib3s), so its headers can be included as
 * they are. The Miles sound library's routines are __cdecl (its header says so), which may
 * change ebx, so a routine that calls one keeps ebx itself. */
#ifndef MMX_H
#define MMX_H

#include "../../../match/names.h"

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
struct sound { PTR_TO(void) start; int len; };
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
extern PTR_TO(FILE) sound_file;
extern char song_buffer[];
extern int song_buffer_peak;            /* the most of song_buffer used */
extern int sound_play(int id);
extern int sound_play_then(int id, void (*fn)(int));
extern void sound_replay(int sample, int id, void (*fn)(int));

/* the screen, the keyboard, leaving */
extern void set_text_mode(void);
extern int wait_key_or_time(void);          /* returns nothing in particular */
extern void timer_start(void);
extern void game_exit(int code);

/* objects: 0xBF bytes each, packed */
struct frame {                          /* a sprite frame's record */
    int left, right, top, bottom;       /* the hitbox, from the object's place, facing right */
    int points[12];                     /* six places of its own, x and y, from the object's: see
                                           struct object */
    char _40[0x18];
};
extern struct frame stage_frames[];     /* the stage's frames, by set */

/* The game's structures use bitfields: a one-bit test compiles to a byte test, and a wider
 * field's test to a mask and compare in the field's container. */
struct object_flags {                   /* what each is for: F_ in names.h */
    unsigned short solid:1, shootable:1, _f2:1, drawn:1, spent:1, hurt:1, in_use:1, on_screen:1;
    unsigned short shielded:1, pushed:1, landed:1, ridden:1, list_3:1, once_seen:1, list_2:1, list_0:1;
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
#ifdef ENEMY                            /* its own state bits: a word, or one by one */
    union {
        unsigned short all;
        struct {
            unsigned short s0:1, s1:1, s2:1, s3:1, s4:1, s5:1, s6:1, s7:1,
                           s8:1, s9:1, s10:1, s11:1, s12:1, s13:1, s14:1, s15:1;
        } b;
        struct {                        /* X's: what is done to him (X_ in names.h) */
            unsigned short let_go:1, cue:1, _s2:1, held:1, grabbed:1, pulled:1, lifted:1,
                           hurt_left:1, _s8:8;
        } x;
    } state;
#else
    unsigned short state;
#endif
    struct object_flags flags;
    PTR_TO(struct frame) frame;
    int left, x, right, top, y, bottom; /* the hitbox, in the stage's pixels */
    int points[12];
    int range_right, range_left, check_bottom, check_top;
    short count;                        /* a pickup's units left to give; X's hurt time */
    short timer;
    short steps;                        /* how many moves the aimed path takes */
    union {                             /* written whole, its bit tested */
        unsigned char all;              /* 0 facing right, 0x80 facing left */
        struct { unsigned char f0:7, left:1; } b;
    } facing;
    union {                             /* X: what he is doing (X_ in names.h) */
        unsigned short all;
        struct {
            unsigned short jumping:4, air:1, dashing:1, charge:2;
            unsigned short sliding:1, ladder:1, getting_on:1, getting_off:1;
            unsigned short standing:1, landing:1, dash_ends:1, _s15:1;
        } b;
    } status;
    int speed_x, speed_y;
    int last_left, last_top, last_right, last_bottom, last_speed_x, last_speed_y;
    int aim_x, aim_y;                   /* pixels a move */
    unsigned char step_x, step_y, frac_x, frac_y;
    char _ae;
    signed char dir_x, dir_y;
    int anim_step, anim_return;
    unsigned char anim_waiting, anim_wait;
    int anim_loops;
};
typedef char object_is_0xBF_bytes[sizeof(struct object) == 0xBF ? 1 : -1];

extern struct object player;            /* X */
/* how many an array has; as a loop's limit, unlike a plain number, it keeps the loop's first test */
#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* Some tests read a 16-bit word as an int, so that a mask of bits in both bytes compiles to
 * one word test (as `test word [x], 0x210`). */
#define AS_INT(w) WORD_OF(w)
/* keys down, tested as a byte: the keyboard's variables are volatile, its interrupt sets them */
#define KEY(keys, which) ((unsigned char)((keys) & (which)))

#ifdef ENEMY
/* Each enemy's file names its state bits (#define walking s1), used as me->state.b.walking, and in a
 * mask of several as BIT(walking). */
#define BIT(name) BIT_(name)
#define BIT_(s) BIT_##s
#define BIT_s0 1
#define BIT_s1 2
#define BIT_s2 4
#define BIT_s3 8
#define BIT_s4 0x10
#define BIT_s5 0x20
#define BIT_s6 0x40
#define BIT_s7 0x80
#define BIT_s8 0x100
#define BIT_s9 0x200
#define BIT_s10 0x400
#define BIT_s11 0x800
#define BIT_s12 0x1000
#define BIT_s13 0x2000
#define BIT_s14 0x4000
#define BIT_s15 0x8000
#endif

/* X's charge: 0x40 charging, 0x80 ready, 0xC0 full; compared as 16 bits */
#define CHARGE(c) ((unsigned short)(player.status.all & X_CHARGE) == (unsigned short)(c))
extern struct object spawner;           /* the object others are spawned from */
extern void object_spawn(struct object *from, int type);
extern void object_set_frame(struct object *obj, struct frame *frame);
extern int sprite_single_set;
#ifndef ENEMY                           /* the enemies' files each have their own */
extern void palette_set_band(int set, int band, int unused);
#endif

/* X */
extern int weapon;                      /* X's weapon */
struct upgrades {
    unsigned short helmet:1, legs:1, body:1, arms:1;   /* helmet: a wall kick breaks blocks;
                                                           legs: faster dash and wall kick;
                                                           body: hurt frames of the armour;
                                                           arms: special weapons charge too */
    unsigned short hadouken:1, _u5:11;
};
extern struct upgrades upgrades;

extern int player_speed_limit[2];       /* X's speed: the least, the most */
extern int push_x;                      /* how far a platform moved its rider */
extern struct frame x_frames[];         /* X's frames */
extern PTR_TO(struct frame) climb_frames[6];   /* X on a ladder, by step / 4 */
extern int push_y;                      /* how far up or down X is moved this frame */
extern short ladder_from_above;         /* X is getting on a ladder below him */
extern int shooting;                    /* X holds the shooting pose (his frames + 7) */
extern struct object enemies[];
extern int enemy_count;
extern short wall_kick;                 /* the frames since X kicked off a wall; 0: he didn't */

/* the keys held, as the player code has them: K_ in names.h */
struct keys {
    unsigned char right:1, left:1, down:1, up:1, jump_held:1, fire_held:1, jump:1, fire:1;
};

/* the map */
/* a block's attributes: 1 solid from above, 2 from below, 0x80 both (a wall), 0x100 a ladder,
 * 0x200 breakable, 0x1000 water, 0x2000 a slope (X walks slower) */
union attr {
#ifdef ENEMY                            /* as the enemies do: each bit */
    unsigned short all;
    struct {
        unsigned short a0:1, a1:1, a2:1, a3:1, a4:1, a5:1, a6:1, wall:1,
                       ladder:1, breakable:1, a10:2, water:1, slope:1, a14:2;
    } b;
#elif defined(ATTR_INT)                 /* as update.c declares it: a whole register */
    unsigned all;
    struct { unsigned solid:8, ladder:1, breakable:1, a10:2, water:1, slope:1, a14:18; } b;
#else                                   /* as player.c does: a 16-bit word */
    unsigned short all;
    struct { unsigned short solid:8, ladder:1, breakable:1, a10:2, water:1, slope:1, a14:2; } b;
#endif
};
/* returned as a union: callers OR the words together, or test a bit of the result; a test of
 * two bits reads the word as an int (AS_INT) */
extern union attr map_attr_at(int x, int y, int layer);

extern int solid_at(int x, int y);      /* 0x80 if a solid enemy (a platform) is at a pixel */
extern unsigned short map_get_block(int x, int y, int layer);
extern void map_set_block(int x, int y, int layer, unsigned short block);
extern int camera_x, camera_y;
extern int sprite_list_1(int camera_x, int camera_y, struct object *obj, struct frame *frame);
/* up to 15 sprites after the single one; 1 if there was room */
extern int sprite_list_extra(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern void palette_get_color(int colour, unsigned char *r, unsigned char *g, unsigned char *b);
extern void palette_set_color(int colour, int r, int g, int b);
extern struct frame fx_frames[];        /* effects: dust, sparkles */

/* the game */
extern int frame_parity;                /* bit 1 flips every frame */
extern int stage;                       /* the stage being played */

#endif
