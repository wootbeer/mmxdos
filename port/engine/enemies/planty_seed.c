/* Made by tools/port_enemies.py from match/enemies/planty_seed.c: not to be edited. */
/* The Planty's seed: thrown, it falls and then crawls along the ground, turning at walls. */
#include "enemy.h"

extern int hop_set;
extern unsigned short land_hit;
extern short object_despawn_off(struct object *obj, struct object *group);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern int object_face_player();
extern void drop_random_item(struct object *obj);
#include "planty_seed.h"

/* its state; none: it crawls */
#define held    s0                      /* by the Planty (which sets it): it wriggles */
#define falling s1

void enemy_37_planty_seed(struct object *obj)
{
    long unused;
    struct object *me;

    me = obj;
    unused = 0;
    if (object_despawn_off(obj, NOTHING) == 0) {
        if (!obj->flags.on_screen) {
            object_reset(obj, obj, 55, &stage_frames[hop_set + 5], 1);
            FLAGS_LOW(obj) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            obj->state.b.falling = 1;
            obj->weapon = 1;
            obj->speed_x = 0;
            obj->speed_y = -8;
            obj->damage = 1;
            obj->steps = 0;
            return;
        }
        if (obj->hits > (short)0) {
            if (obj->state.b.held) {
                obj->steps++;
                if (obj->steps > (short)1) {
                    obj->facing.all ^= 0x80;
                    obj->steps = 0;
                }
                object_set_frame(me, &stage_frames[hop_set + 5]);
            } else if (obj->state.b.falling) {
                push_x = (AS_INT(obj->spawn_facing) & 0x80) ? (-3) : (3);
                me->speed_x = 0;
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
                object_set_frame(me, &stage_frames[hop_set + 5]);
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    object_face_player(me);
                    me->state.b.falling = 0;
                }
            } else {
                push_y = 1;
                push_x = (obj->facing.b.left) ? (-1) : (1);
                me->speed_x = 0;
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
                if ((unsigned short)(((unsigned short)land_hit) & MET_SIDE))
                    me->facing.all ^= 0x80;
                if (!((unsigned short)(land_hit & MET_FLOOR)))
                    me->state.b.falling = 1;
                me->steps++;
                object_set_frame(me, &stage_frames[hop_set + 6 + (me->steps >> 1 & 1)]);
            }
            object_hurt_player(me);
            return;
        }
        object_spawn(obj, OBJ_EXPLOSION);
        drop_random_item(obj);
    }
    FLAGS(obj) = 0;
    obj->state.all = 0;
}
