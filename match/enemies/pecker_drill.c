/* Pecker drill: what the Mad Pecker sends out: along the ground, turning at walls. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int pecker_set;
extern char pecker_drill_script[];
extern unsigned short land_hit;
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void drop_random_item(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);

/* what the Mad Pecker sends out: along the ground, turning at walls */
void enemy_33_pecker_drill(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(obj, 0) == 0) {
        if (!me->flags.on_screen) {
            object_reset(me, obj, 51, &stage_frames[pecker_set + 5], 1);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 1;
            me->speed_x = 0;
            me->speed_y = 0;
            return;
        }
        if (me->hits > (short)0) {
            probe_w = 16;
            anim_run(pecker_drill_script, obj);
            switch (anim_cmd) {
            case 3:
                if (!me->state.b.s0)
                    obj->anim_step++;
                break;
            case 4:
                push_x = (me->facing.b.left) ? (-2) : (2);
                me->speed_x = 0;
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
                if ((unsigned short)(land_hit & MET_SIDE))
                    me->facing.all ^= 0x80;
                if (AS_INT((*(unsigned char *)&land_hit)) & 0x4) {
                    if (player.x < me->x)
                        me->facing.all = 0x80;
                    else
                        me->facing.all = 0;
                    anim_goto(pecker_drill_script, obj, 0x8001);
                }
                break;
            case 5:
                push_x = (me->facing.b.left) ? (-1) : (1);
                push_y = 1;
                me->speed_x = 0;
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
                if ((unsigned short)(land_hit & MET_SIDE))
                    me->facing.all ^= 0x80;
                if (!(AS_INT((*(unsigned char *)&land_hit)) & 0x4))
                    anim_goto(pecker_drill_script, obj, 0x8000);
                break;
            }
            object_set_frame(me, me->frame);
            object_hurt_player(me);
            return;
        }
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
    }
    FLAGS(obj) = 0;
    obj->state.all = 0;
}
