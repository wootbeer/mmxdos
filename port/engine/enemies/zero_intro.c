/* Made by tools/port_enemies.py from match/enemies/zero_intro.c: not to be edited. */
/* Zero intro: Zero saves X, at the end of the intro: his charged shot breaks the arm of Vile's armor, he
 * dashes to X, shoots again as the battleship takes Vile away, talks and beams up. The ship starts him and
 * his dash. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short anim_args;        /* anim_run's command's arguments (words) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int zero_sample, zero_set, scratch;
extern unsigned short zero_charging, anim_arg_2;
extern char zero_intro_script[];
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern int dialog_run(short speaker, unsigned short page);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
#include "zero_intro.h"

/* the scene's state */
#define may_dash       s3               /* the ship lets him dash to X */
/* Zero's */
#define charging       s0
#define dashing        s1
#define firing         s2
/* his status (the scene's): what he and the battleship tell each other */
#define Z_BY_X         0x1              /* he stands by X: the ship comes back for Vile */
#define Z_SHOOTS       0x2              /* Vile leaves: he stops charging and shoots */

/* Zero's charging sound, on and on */
void zero_sound_next(int sample)
{
    if (sound_effects_on && zero_sample < 8)
        sound_replay(sample, SND_CHARGE_HUM, ROUTINE(zero_sound_next));
    else
        zero_sample = 8;
}

/* Zero saves X, at the end of the intro */
void enemy_18_zero_intro(struct object *obj)
{
    struct object *me;                  /* the scene; also his hair as he dashes */
    struct object *zero;
    struct object *light;               /* the light at his hand as he charges; his jet as he dashes */
    struct object *shot;                /* zero_shot.c */
    long said;

    me = obj;
    zero = &obj[1];
    light = &obj[2];
    shot = &obj[3];
    if (!zero->flags.on_screen) {
        scratch = obj->type;
        palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        FLAGS_LOW(zero) |= F_DRAWN | F_ON_SCREEN;
        object_reset(zero, obj, 24, &stage_frames[zero_set + 4], 0);
        zero_charging = 0;
    } else if (zero->state.b.charging) {
        if (!light->flags.drawn) {
            light->flags.drawn = 1;
            light->x = zero->x;
            light->y = zero->y;
            light->facing.all = zero->facing.all;
        }
        zero_charging = 1;
        object_set_frame(zero, &stage_frames[zero_set + 9 + light->steps]);
        object_set_frame(light, &stage_frames[zero_set + 34 + light->steps]);
        light->steps++;
        if (light->steps > (short)2) {
            zero->state.b.charging = 0;
            light->flags.drawn = 0;
        }
    } else if (zero->state.b.firing) {
        zero->state.b.firing = 0;
        shot->type = 25;
        shot->spawn_x = zero->x;
        shot->spawn_y = zero->y;
        shot->spawn_facing = zero->facing.all;
        shot->flags.in_use = 1;
        zero_charging = 0;
        sound_play(SND_X_SHOT_1);
    } else if (zero->state.b.dashing) {
        zero->x += zero->aim_x;
        object_set_frame(zero, &stage_frames[zero_set + 13]);
        if ((zero->steps--) == 0) {
            zero->state.b.dashing = 0;
            me->flags.drawn = 0;
            light->flags.drawn = 0;
            object_set_frame(zero, &stage_frames[zero_set + 4]);
        } else if ((short)(zero->steps & 2)) {
            light->flags.drawn = 0;
            object_spawn_at(light, zero, 0, 0, &stage_frames[zero_set + 29]);
            me->flags.drawn = 1;
            object_spawn_at(me, zero, 0, 0, &stage_frames[zero_set + 27]);
        } else {
            light->flags.drawn = 1;
            object_spawn_at(light, zero, 0, 0, &stage_frames[zero_set + 29]);
            me->flags.drawn = 1;
            object_spawn_at(me, zero, 0, 0, &stage_frames[zero_set + 28]);
        }
    } else {
        anim_run(zero_intro_script, obj);
        switch (anim_cmd) {
        case 4:                         /* waits till the ship lets him go */
            if (obj->state.b.may_dash) {
                obj->state.b.may_dash = 0;
                obj->anim_step++;
                sound_play(SND_DASH);
            }
            break;
        case 1:                         /* dashes to X */
            zero->state.b.dashing = 1;
            break;
        case 2:                         /* charges, a round of it; with 8, on and on till Vile leaves */
            if (((short)anim_args) == (short)8 && ((unsigned short)(obj->status.all & Z_SHOOTS))) {
                *((unsigned char *)(&obj->status.all)) &= ~Z_SHOOTS;
                obj->anim_step++;
            }
            zero->state.b.charging = 1;
            light->steps = 0;
            break;
        case 3:                         /* shoots */
            zero->state.b.firing = 1;
            break;
        case 5:                         /* the camera slides to him */
            camera_sliding = 1;
            camera_target_x = zero->x - 0xA0;
            break;
        case 6:                         /* waits till it is there */
            if (!camera_sliding)
                obj->anim_step++;
            break;
        case 7:                         /* the ship may come back for Vile */
            *((unsigned char *)(&obj->status.all)) |= Z_BY_X;
            break;
        case 9:                         /* lowers his arm; the ship moves him on */
            object_set_frame(zero, &stage_frames[zero_set + 12]);
            break;
        case 10:                        /* stands, for so many frames */
            zero->steps = anim_args;
            object_set_frame(zero, &stage_frames[zero_set + 4]);
            music_play(6, 0);
            break;
        case 11:                        /* waits them */
            if ((zero->steps--) == 0)
                obj->anim_step++;
            break;
        case 12:                        /* turns round; X's script goes on */
            zero->facing.all ^= 0x80;
            object_set_frame(zero, HOST(zero->frame));
            player.anim_step++;
            break;
        case 13:                        /* waits for X */
            if (player.state.x.cue) {
                player.state.x.cue = 0;
                obj->anim_step++;
            }
            break;
        case 14:                        /* talks */
            said = dialog_run(anim_args, anim_arg_2);
            if (said & 0x4000)
                object_set_frame(zero, &stage_frames[zero_set + 4 + (said & 0x3FFF)]);
            if (said & 0x8000) {
                obj->anim_step++;
                sound_play(SND_BEAM_OUT);
            }
            break;
        case 15:                        /* beams up */
            zero->y -= 16;
            object_set_frame(zero, HOST(zero->frame));
            if (zero->y < camera_y) {
                obj->anim_step++;
                zero->flags.drawn = 0;
            }
            break;
        case 16:                        /* X beams out: the scene is over */
            player.type = XT_BEAM_OUT;
            FLAGS_LOW(me) &= ~(F_IN_USE | F_ON_SCREEN);
            break;
        }
    }
    if (zero_charging && zero_sample >= 8)
        zero_sample = sound_play_then(SND_CHARGE, ROUTINE(zero_sound_next));
    else if ((!zero_charging) && zero_sample < 8)
        zero_sample = 8;
}
