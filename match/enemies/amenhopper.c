/* Amenhopper: a water strider. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short land_hit;
extern int ball_set, probe_dy, probe_h, scratch;
extern unsigned char land_hit_high;
extern char amenhopper_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a water strider */
void enemy_34_amenhopper(struct object *obj)
{
    long n3;
    short hit;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 52, &stage_frames[ball_set], 2);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->weapon = 3;
            me->damage = 2;
            me->speed_x = 0;
            me->speed_y = 0;
            me->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s0) {
            push_x = (me->facing.b.left) ? (-4) : (4);
            hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->bottom += push_y;
            land_hit = hit & 4;
            if ((unsigned short)(map_attr_at(me->x, me->bottom, 1).all & 0x1000)) {
                me->y -= me->bottom & 0xF;
                me->speed_x = 0;
                me->speed_y = 0;
                land_hit |= 0x1004;
            }
            if (push_y < 0)
                object_set_frame(me, &stage_frames[ball_set + 2]);
            else
                object_set_frame(me, &stage_frames[ball_set + 3]);
            if (AS_INT((*(unsigned char *)&land_hit)) & 0x4) {
                me->state.b.s0 = 0;
                if (AS_INT(land_hit_high) & 0x10)
                    object_set_frame(me, &stage_frames[ball_set + 5]);
                else
                    object_set_frame(me, &stage_frames[ball_set + 4]);
                me->anim_step++;
            }
        } else if (me->state.b.s1) {
            if (!((unsigned short)(((unsigned short)(me->steps++)) & 3)))
                me->speed_x += (me->facing.b.left) ? (1) : (-1);
            probe_dy = -8;
            probe_h = 8;
            push_x = me->speed_x;
            land_hit = layer_render(me, 1, 0);
            me->x += push_x;
            if (AS_INT(me->steps) & 0x2)
                object_set_frame(me, &stage_frames[ball_set + 6]);
            else
                object_set_frame(me, &stage_frames[ball_set + 7]);
            if (!me->speed_x) {
                me->state.b.s1 = 0;
                object_set_frame(me, &stage_frames[ball_set + 1]);
                me->anim_step++;
            }
        } else {
            anim_run(amenhopper_script, me);
            switch (anim_cmd) {
            case 1:
                if (me->x < me->range_left)
                    me->facing.all = 0;
                else if (me->x > me->range_right)
                    me->facing.all = 0x80;
                else if (player.x - me->x > 0)
                    me->facing.all = 0;
                else
                    me->facing.all = 0x80;
                object_set_frame(me, &stage_frames[ball_set]);
                if (!(((unsigned char)(rand() & 0x1F)) != 0))
                    object_spawn(me, OBJ_AMENHOPPER_MINE);
                break;
            case 2:
                land_hit = map_attr_at(me->x, me->bottom, 1).all & 0x1000;
                if (me->facing.b.left)
                    land_hit |= map_attr_at(me->left - 8, me->bottom - 1, 1).all & 0x80;
                else
                    land_hit |= map_attr_at(me->right + 8, me->bottom - 1, 1).all & 0x80;
                if ((!(AS_INT(land_hit_high) & 0x10)) || AS_INT((*(unsigned char *)&land_hit)) & 0x80) {
                    push_x = (me->facing.b.left) ? (-4) : (4);
                    push_y = -10;
                    layer_render(me, 1, 1);
                    me->x += push_x;
                    me->y += push_y;
                    object_set_frame(me, &stage_frames[ball_set + 2]);
                    me->state.b.s0 = 1;
                } else {
                    if (me->facing.b.left)
                        n3 = -8;
                    else
                        n3 = 8;
                    push_x = n3;
                    me->speed_x = n3;
                    layer_render(me, 1, 0);
                    me->x += push_x;
                    me->steps = 0;
                    object_set_frame(me, &stage_frames[ball_set + 6]);
                    me->state.b.s1 = 1;
                }
                break;
            }
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
