/* Zero dies: the last talk with Zero. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char zero_dies_script[], data_292138[];
extern int zero_set, zero_talk_frame, flash_type;
extern unsigned short word_2AF798;
extern unsigned char byte_29F1C9;
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern int dialog_run(int speaker, unsigned short page);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* as vile_seat, in the fight */
void vile_seat2(struct object *obj)
{
    struct object *part3;
    struct object *part2;
    struct object *part1;

    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part2->x = part1->x;
    part2->y = part1->top - part2->frame->boxes[3];
    part2->facing.all = part1->facing.all;
    object_set_frame(part2, part2->frame);
    object_spawn_at(obj, part2, 0, 0, obj->frame);
    object_spawn_at(part3, part2, 0, 0, part3->frame);
}

/* the last talk with Zero */
void enemy_77_zero_dies(struct object *obj)
{
    struct object *me;
    long said;

    me = obj;
    if (!me->flags.on_screen) {
        if (!(AS_INT(byte_29F1C9) & 0x80)) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(me, obj, 0x77, &stage_frames[zero_set + 19], 0);
            FLAGS_LOW(me) |= 0x88;
            me->state.all = 0;
            me->steps = 0;
            zero_talk_frame = 0;
        }
    } else {
        anim_run(zero_dies_script, obj);
        switch (anim_cmd) {
        case 1:
            if (player.x >= obj->range_left && player.x <= obj->range_right) {
                if (player.y >= obj->check_top && player.y <= obj->check_bottom) {
                    player.type = 18;
                    player.facing.all = 0;
                    music_play(6, 0);
                    obj->anim_step++;
                }
            }
            me->steps++;
            object_set_frame(me, &stage_frames[zero_set + 19 + (me->steps >> 1 & 1)]);
            break;
        case 2:
            if ((!x_posed) && (!(AS_INT(player.status.all) & 0x1f))) {
                object_set_frame(&player, data_292138);
                x_posed = 1;
            }
            said = dialog_run(anim_args, word_2AF798);
            if (said & 0x4000)
                zero_talk_frame = (said & 0x3FFF) * 2;
            me->steps++;
            object_set_frame(me, &stage_frames[zero_set + 19 + ((me->steps >> 1 & 1) + zero_talk_frame)]);
            if (said & 0x8000) {
                me->steps = 0;
                obj->anim_step++;
            }
            return;
        case 3:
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
                player.type = 3;
                x_posed = 0;
                byte_29F1C9 |= 0x80;
                music_play(0, 0);
            }
            break;
        }
    }
}
