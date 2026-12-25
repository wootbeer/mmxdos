/* Whirlpool: a whirlpool that lifts X. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int whirl_set, scratch;
extern char whirlpool_script[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view_x(struct object *spot, short again);
extern short object_despawn_off_x(struct object *obj, struct object *group);

/* a whirlpool that lifts X */
void enemy_5E_whirlpool(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    if (object_despawn_off_x(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view_x(me, 1) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 94, &stage_frames[whirl_set], 0);
            me->flags.on_screen = 1;
            me->state.all = 0;
            part1->x = me->x;
            part1->y = me->y - 64;
            part2->x = me->x;
            part2->y = me->y - 0x80;
            part3->x = me->x;
            part3->y = me->check_top + 56;
            me->anim_step = 0;
        }
    } else if (me->state.b.s0) {
        object_set_frame(me, &stage_frames[whirl_set + 3 + (me->timer >> 1)]);
        object_set_frame(part1, &stage_frames[whirl_set + 3 + (me->timer >> 1)]);
        object_set_frame(part2, &stage_frames[whirl_set + 3 + (me->timer >> 1)]);
        object_set_frame(part3, &stage_frames[whirl_set + 3 + (obj->timer >> 1)]);
        obj->timer++;
        if (obj->timer > (short)5) {
            obj->timer = 0;
            if (camera_y < obj->check_bottom)
                sound_play(SND_WHIRLPOOL);
        }
        if (player.x >= obj->range_left && player.x <= obj->range_right) {
            if (player.y >= obj->check_top && player.y <= obj->check_bottom) {
                player.state.x.lifted = 1;
                if (!(AS_INT(player.status.all) & 0x1f)) {
                    player.speed_y = 0;
                    player.steps = 0;
                    player.status.all &= NOT16(X_OFF_GROUND | X_DASHING | X_STANDING | X_LANDING | X_DASH_ENDS);
                    *((unsigned char *)(&player.status.all)) |= X_AIR;
                }
                if (player.speed_y > (-3))
                    player.speed_y--;
                player.speed_x = 0;
            }
        }
        me->steps--;
        if (me->steps == (short)0) {
            me->state.b.s0 = 0;
            me->flags.drawn = 0;
            part1->flags.drawn = 0;
            part2->flags.drawn = 0;
            part3->flags.drawn = 0;
            me->anim_step++;
        }
    } else {
        anim_run(whirlpool_script, me);
        switch (anim_cmd) {
        case 0:
            break;
        case 1:
            me->flags.drawn = 1;
            break;
        case 2:
            me->flags.drawn = 1;
            part1->flags.drawn = 1;
            part2->flags.drawn = 1;
            part3->flags.drawn = 1;
            me->state.b.s0 = 1;
            me->timer = 0;
            me->steps = 0x78;
            break;
        }
    }
}
