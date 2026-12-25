/* Zero intro: Zero saves X, at the end of the intro. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short anim_args;        /* anim_run's command's arguments (words) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int zero_sample, zero_set, scratch;
extern unsigned short zero_charging, anim_arg_2;
extern char zero_intro_script[];
extern void palette_set_band(int band, int count, short set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern int dialog_run(short speaker, unsigned short page);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);

/* Zero's charging sound, on and on */
void zero_sound_next(int sample)
{
    if (sound_effects_on && zero_sample < 8)
        sound_replay(sample, SND_CHARGE_HUM, zero_sound_next);
    else
        zero_sample = 8;
}

/* Zero saves X, at the end of the intro */
void enemy_18_zero_intro(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    long said;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    if (!part1->flags.on_screen) {
        scratch = obj->type;
        palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
        FLAGS_LOW(part1) |= F_DRAWN | F_ON_SCREEN;
        object_reset(part1, obj, 24, &stage_frames[zero_set + 4], 0);
        zero_charging = 0;
    } else if (part1->state.b.s0) {
        if (!part2->flags.drawn) {
            part2->flags.drawn = 1;
            part2->x = part1->x;
            part2->y = part1->y;
            part2->facing.all = part1->facing.all;
        }
        zero_charging = 1;
        object_set_frame(part1, &stage_frames[zero_set + 9 + part2->steps]);
        object_set_frame(part2, &stage_frames[zero_set + 34 + part2->steps]);
        part2->steps++;
        if (part2->steps > (short)2) {
            part1->state.b.s0 = 0;
            part2->flags.drawn = 0;
        }
    } else if (part1->state.b.s2) {
        part1->state.b.s2 = 0;
        part3->type = 25;
        part3->spawn_x = part1->x;
        part3->spawn_y = part1->y;
        part3->spawn_facing = part1->facing.all;
        part3->flags.in_use = 1;
        zero_charging = 0;
        sound_play(SND_X_SHOT_1);
    } else if (part1->state.b.s1) {
        part1->x += part1->aim_x;
        object_set_frame(part1, &stage_frames[zero_set + 13]);
        if ((part1->steps--) == 0) {
            part1->state.b.s1 = 0;
            me->flags.drawn = 0;
            part2->flags.drawn = 0;
            object_set_frame(part1, &stage_frames[zero_set + 4]);
        } else if ((short)(part1->steps & 2)) {
            part2->flags.drawn = 0;
            object_spawn_at(part2, part1, 0, 0, &stage_frames[zero_set + 29]);
            me->flags.drawn = 1;
            object_spawn_at(me, part1, 0, 0, &stage_frames[zero_set + 27]);
        } else {
            part2->flags.drawn = 1;
            object_spawn_at(part2, part1, 0, 0, &stage_frames[zero_set + 29]);
            me->flags.drawn = 1;
            object_spawn_at(me, part1, 0, 0, &stage_frames[zero_set + 28]);
        }
    } else {
        anim_run(zero_intro_script, obj);
        switch (anim_cmd) {
        case 4:
            if (obj->state.b.s3) {
                obj->state.b.s3 = 0;
                obj->anim_step++;
                sound_play(SND_DASH);
            }
            break;
        case 1:
            part1->state.b.s1 = 1;
            break;
        case 2:
            if (((short)anim_args) == (short)8 && ((unsigned short)(obj->status.all & 2))) {
                *((unsigned char *)(&obj->status.all)) &= ~2;
                obj->anim_step++;
            }
            part1->state.b.s0 = 1;
            part2->steps = 0;
            break;
        case 3:
            part1->state.b.s2 = 1;
            break;
        case 5:
            camera_sliding = 1;
            camera_target_x = part1->x - 0xA0;
            break;
        case 6:
            if (!camera_sliding)
                obj->anim_step++;
            break;
        case 7:
            *((unsigned char *)(&obj->status.all)) |= 1;
            break;
        case 9:
            object_set_frame(part1, &stage_frames[zero_set + 12]);
            break;
        case 10:
            part1->steps = anim_args;
            object_set_frame(part1, &stage_frames[zero_set + 4]);
            music_play(6, 0);
            break;
        case 11:
            if ((part1->steps--) == 0)
                obj->anim_step++;
            break;
        case 12:
            part1->facing.all ^= 0x80;
            object_set_frame(part1, part1->frame);
            player.anim_step++;
            break;
        case 13:
            if (player.state.x.cue) {
                player.state.x.cue = 0;
                obj->anim_step++;
            }
            break;
        case 14:
            said = dialog_run(anim_args, anim_arg_2);
            if (said & 0x4000)
                object_set_frame(part1, &stage_frames[zero_set + 4 + (said & 0x3FFF)]);
            if (said & 0x8000) {
                obj->anim_step++;
                sound_play(SND_BEAM_OUT);
            }
            break;
        case 15:
            part1->y -= 16;
            object_set_frame(part1, part1->frame);
            if (part1->y < camera_y) {
                obj->anim_step++;
                part1->flags.drawn = 0;
            }
            break;
        case 16:
            player.type = XT_BEAM_OUT;
            FLAGS_LOW(me) &= ~(F_IN_USE | F_ON_SCREEN);
            break;
        }
    }
    if (zero_charging && zero_sample >= 8)
        zero_sample = sound_play_then(SND_CHARGE, zero_sound_next);
    else if ((!zero_charging) && zero_sample < 8)
        zero_sample = 8;
}
