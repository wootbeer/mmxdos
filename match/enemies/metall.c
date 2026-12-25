/* Metall: hides under its helmet. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int seeker_set, probe_dy, probe_h, scratch;
extern char metall_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* hides under its helmet */
void enemy_2D_metall(struct object *obj)
{
    struct object *me;
    short ground;

    me = obj;
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 45, &stage_frames[seeker_set], 2);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 0;
            me->damage = 2;
            me->timer = 0;
            me->steps = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s0) {
            object_set_frame(me, &stage_frames[seeker_set + 1 + (me->steps >> 2)]);
            me->steps++;
            if (me->steps > (short)7)
                me->state.b.s0 = 0;
            else if (me->steps > (short)5)
                me->weapon = 1;
        } else if (me->state.b.s1) {
            me->steps++;
            if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[seeker_set + 3 + (me->steps >> 2)]);
                if (me->steps > (short)5)
                    me->weapon = 0;
            } else {
                object_set_frame(me, &stage_frames[seeker_set]);
                me->state.b.s1 = 0;
            }
        } else if (me->state.b.s2) {
            probe_dy = -4;
            probe_h = 4;
            me->speed_y = 4;
            if (me->facing.b.left) {
                ground = map_attr_at(me->x - 16, me->bottom + 15, 1).all;
                push_x = -1;
            } else {
                ground = map_attr_at(me->x + 16, me->bottom + 15, 1).all;
                push_x = 1;
            }
            if ((unsigned char)(ground & 0xF1)) {
                layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
            } else {
                me->state.b.s2 = 0;
            }
            if (((long)((signed char) (me->facing.all & 0x80))) != ((long)((signed char) (player.facing.all & 0x80))) || player.flags.hurt)
                me->state.b.s2 = 0;
            object_set_frame(me, &stage_frames[seeker_set + 5 + (me->steps >> 2)]);
            me->steps++;
            if (me->steps > (short)7)
                me->steps = 0;
        } else {
            anim_run(metall_script, obj);
            switch (anim_cmd) {
            case 1:
                me->state.b.s0 = 1;
                me->steps = 0;
                break;
            case 2:
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 3:
                me->state.b.s2 = 1;
                me->speed_x = 0;
                me->steps = 0;
                break;
            case 4:
                object_spawn(me, OBJ_METALL_SHOT);
                break;
            case 5:
                if (player.x > me->x)
                    me->facing.all = 0;
                else
                    me->facing.all = 0x80;
                if (me->facing.b.left && (!player.facing.b.left) && me->x - 80 <= player.x) {
                    if (!me->timer)
                        anim_call(metall_script, obj, 0x8001);
                } else if ((!me->facing.b.left) && player.facing.b.left && me->x + 80 >= player.x) {
                    if (!me->timer)
                        anim_call(metall_script, obj, 0x8001);
                } else if (me->facing.b.left && player.facing.b.left
                        && (!(AS_INT(player.status.all) & 0x1f)) && (!player.flags.hurt)
                        && ((unsigned char)(map_attr_at(me->x - 16, me->bottom + 15, 1).all & 0xF1)))
                    anim_call(metall_script, obj, 0x8002);
                else if ((!me->facing.b.left) && (!player.facing.b.left)
                        && (!(AS_INT(player.status.all) & 0x1f)) && (!player.flags.hurt)
                        && ((unsigned char)(map_attr_at(me->x + 16, me->bottom + 15, 1).all & 0xF1)))
                    anim_call(metall_script, obj, 0x8002);
                me->timer++;
                if (me->timer > (short)63) {
                    me->timer = 0;
                    goto L1;
                    me->steps = 0;
                }
                break;
            }
        }
L1:
        ;
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS(me) = 0;
        me->flags.in_use = 1;
        me->state.all = 0;
    }
}
