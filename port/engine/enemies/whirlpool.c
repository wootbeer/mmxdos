/* Made by tools/port_enemies.py from match/enemies/whirlpool.c: not to be edited. */
/* Whirlpool: starts as a small one, then for 120 frames a column that lifts X; then 90 frames of rest. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int whirl_set, scratch;
extern char whirlpool_script[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view_x(struct object *spot, short again);
extern short object_despawn_off_x(struct object *obj, struct object *group);
#include "whirlpool.h"

/* its state */
#define lifting       s0                /* the whole column whirls */

/* four objects, one over the other */
void enemy_5E_whirlpool(struct object *obj)
{
    struct object *me;
    struct object *above;
    struct object *above_2;
    struct object *highest;

    me = obj;
    above = &obj[1];
    above_2 = &obj[2];
    highest = &obj[3];
    if (object_despawn_off_x(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view_x(me, 1) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 94, &stage_frames[whirl_set], 0);
            me->flags.on_screen = 1;
            me->state.all = 0;
            above->x = me->x;
            above->y = me->y - 64;
            above_2->x = me->x;
            above_2->y = me->y - 0x80;
            highest->x = me->x;
            highest->y = me->check_top + 56;
            me->anim_step = 0;
        }
    } else if (me->state.b.lifting) {
        object_set_frame(me, &stage_frames[whirl_set + 3 + (me->timer >> 1)]);
        object_set_frame(above, &stage_frames[whirl_set + 3 + (me->timer >> 1)]);
        object_set_frame(above_2, &stage_frames[whirl_set + 3 + (me->timer >> 1)]);
        object_set_frame(highest, &stage_frames[whirl_set + 3 + (obj->timer >> 1)]);
        obj->timer++;
        if (obj->timer > (short)5) {
            obj->timer = 0;
            if (camera_y < obj->check_bottom)
                sound_play(SND_WHIRLPOOL);
        }
        if (player.x >= obj->range_left && player.x <= obj->range_right) {
            if (player.y >= obj->check_top && player.y <= obj->check_bottom) {
                player.state.x.lifted = 1;
                if (!(AS_INT(player.status.all) & X_OFF_GROUND)) {
                    player.speed_y = 0;
                    player.steps = 0;
                    player.status.all &= NOT16(X_OFF_GROUND | X_DASHING | X_STANDING | X_LANDING
                            | X_DASH_ENDS);
                    *((unsigned char *)(&player.status.all)) |= X_AIR;
                }
                if (player.speed_y > (-3))
                    player.speed_y--;
                player.speed_x = 0;
            }
        }
        me->steps--;
        if (me->steps == (short)0) {
            me->state.b.lifting = 0;
            me->flags.drawn = 0;
            above->flags.drawn = 0;
            above_2->flags.drawn = 0;
            highest->flags.drawn = 0;
            me->anim_step++;
        }
    } else {
        anim_run(whirlpool_script, me);
        switch (anim_cmd) {
        case 0:                         /* a small whirl, or none */
            break;
        case 1:                         /* the small one starts */
            me->flags.drawn = 1;
            break;
        case 2:                         /* the column starts */
            me->flags.drawn = 1;
            above->flags.drawn = 1;
            above_2->flags.drawn = 1;
            highest->flags.drawn = 1;
            me->state.b.lifting = 1;
            me->timer = 0;
            me->steps = 0x78;
            break;
        }
    }
}
