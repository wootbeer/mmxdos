/* Made by tools/port_enemies.py from match/enemies/zero_dies.c: not to be edited. */
/* Zero dies: the last talk with Zero, after the fight with Vile. X comes near, they talk, and
 * Zero is gone. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char zero_dies_script[], x_frame_76[];
extern int zero_set, zero_talk_frame, scratch;
extern unsigned short anim_arg_2;
extern unsigned char stages_done_high;
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern int dialog_run(int speaker, unsigned short page);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "zero_dies.h"

/* as vile_seat, in the fight: puts the rider of the ride armor on its legs, the cabin (obj) and the right
 * arm on him */
void vile_seat2(struct object *obj)
{
    struct object *right_arm;
    struct object *rider;
    struct object *legs;

    legs = &obj[1];
    rider = &obj[2];
    right_arm = &obj[3];
    rider->x = legs->x;
    rider->y = legs->top - HOST(rider->frame)->points[3];
    rider->facing.all = legs->facing.all;
    object_set_frame(rider, HOST(rider->frame));
    object_spawn_at(obj, rider, 0, 0, HOST(obj->frame));
    object_spawn_at(right_arm, rider, 0, 0, HOST(right_arm->frame));
}

/* he lies there, two frames in turn, till the script goes on */
void enemy_77_zero_dies(struct object *obj)
{
    struct object *me;
    long said;

    me = obj;
    if (!me->flags.on_screen) {
        if (!(AS_INT(stages_done_high) & DONE_ZERO_DIES >> 8)) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 0x77, &stage_frames[zero_set + 19], 0);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->steps = 0;
            zero_talk_frame = 0;
        }
    } else {
        anim_run(zero_dies_script, obj);
        switch (anim_cmd) {
        case 1:                         /* waits for X */
            if (player.x >= obj->range_left && player.x <= obj->range_right) {
                if (player.y >= obj->check_top && player.y <= obj->check_bottom) {
                    player.type = XT_SCENE;
                    player.facing.all = 0;
                    music_play(6, 0);
                    obj->anim_step++;
                }
            }
            me->steps++;
            object_set_frame(me, &stage_frames[zero_set + 19 + (me->steps >> 1 & 1)]);
            break;
        case 2:                         /* they talk */
            if ((!x_posed) && (!(AS_INT(player.status.all) & X_OFF_GROUND))) {
                object_set_frame(&player, x_frame_76);
                x_posed = 1;
            }
            said = dialog_run(anim_args, anim_arg_2);
            if (said & 0x4000)          /* he speaks, or stops */
                zero_talk_frame = (said & 0x3FFF) * 2;
            me->steps++;
            object_set_frame(me, &stage_frames[zero_set + 19 + ((me->steps >> 1 & 1) + zero_talk_frame)]);
            if (said & 0x8000) {        /* the talk is over */
                me->steps = 0;
                obj->anim_step++;
            }
            return;
        case 3:                         /* he dies: his last frames, 10 more, then X can move */
            me->steps++;
            if (me->steps < (short)24)
                object_set_frame(me, &stage_frames[zero_set + 19]);
            else if (me->steps < (short)48)
                object_set_frame(me, &stage_frames[zero_set + 23]);
            else if (me->steps < (short)50)
                object_set_frame(me, &stage_frames[zero_set + 24]);
            else if (me->steps < (short)52)
                object_set_frame(me, &stage_frames[zero_set + 25]);
            else if (me->steps < (short)54) {
                object_set_frame(me, &stage_frames[zero_set + 26]);
            } else {
                if (me->steps < (short)64) {
                    me->flags.drawn = 0;
                    return;
                }
                FLAGS(me) = 0;
                me->state.all = 0;
                player.type = XT_PLAY;
                x_posed = 0;
                stages_done_high |= DONE_ZERO_DIES >> 8;
                music_play(0, 0);
            }
            break;
        }
    }
}
