/* What the bee transport carries and drops.
 * Not here yet, as they don't match: enemy_07_bee_blader, enemy_0B_falling_block. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short h0:1, h1:1, h2:1, h3:1, h4:1, h5:1, h6:1, h7:1, h8:1, h9:1, h10:1, h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern int camera_x, camera_y;
extern int effect_set;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
#define layer_render_hit ((union hit (*)(struct object *, int, int))layer_render)

/* its missile: once it's near X it turns up or down, one time */
void enemy_09_missile(struct object *obj)
{
    if (!(unsigned char)(obj->state.all & 3)) {
        if (obj->x - player.x >= -48 && obj->x - player.x <= 48) {
            if (player.y > obj->y)
                obj->state.b.s1 = 1;
            else if (player.y < obj->y)
                obj->state.b.s0 = 1;
        }
    }
    obj->x += obj->facing.b.left ? -5 : 5;
    if (obj->state.b.s0) {
        if (obj->timer == (short)0 || obj->timer == (short)1) {
            obj->y -= 2;
            obj->timer++;
            object_set_frame(obj, &stage_frames[effect_set + 6]);
        } else {
            obj->y -= 5;
            object_set_frame(obj, &stage_frames[effect_set + 7]);
        }
    } else if (obj->state.b.s1) {
        if (obj->timer == (short)0 || obj->timer == (short)1) {
            obj->y += 2;
            obj->timer++;
            object_set_frame(obj, &stage_frames[effect_set + 8]);
        } else {
            obj->y += 5;
            object_set_frame(obj, &stage_frames[effect_set + 9]);
        }
    } else
        object_set_frame(obj, &stage_frames[effect_set + 5]);
    if ((unsigned char)(obj->steps & 1))
        object_spawn(obj, 6);
    obj->steps ^= 1;
    object_hurt_player(obj);
    if (obj->x < camera_x || camera_x + 320 < obj->x) {
        obj->state.all = 0;
        FLAGS_LOW(obj) &= ~0x48;
    }
}

/* a piece of it sliding down to the left; it bursts where it lands */
void enemy_0A_falling_piece(struct object *obj)
{
    union hit hit;

    push_x = -8;
    push_y = 8;
    obj->speed_x = 0;
    obj->speed_y = 0;
    hit = layer_render_hit(obj, 1, 0);
    obj->x += push_x;
    obj->y += push_y;
    object_set_frame(obj, &stage_frames[effect_set + 14]);
    if (hit.b.h2) {
        object_spawn(obj, 7);
        FLAGS_LOW(obj) &= ~0x48;
    }
    object_hurt_player(obj);
}

/* its rotor: goes with the next object, then flies off by itself; a sound every fourth frame */
void effect_rider_update(struct object *obj)
{
    struct object *me, *on;

    me = obj;
    on = &obj[1];
    if (obj->flags.drawn) {
        if (obj->state.b.s0) {
            obj->x--;
            obj->y--;
            if (obj->y < camera_y)
                obj->flags.drawn = 0;
        } else {
            obj->x = on->x;
            obj->y = on->y;
        }
        me->steps++;
        if (me->steps > (short)3) {
            me->steps = 0;
            me->facing.all ^= 0x80;
        }
        if (me->steps == (short)0)
            object_set_frame(me, &stage_frames[effect_set + 3]);
        else if (me->steps == (short)1)
            object_set_frame(me, &stage_frames[effect_set + 4]);
        else if (me->steps == (short)2) {
            me->facing.all ^= 0x80;
            object_set_frame(me, &stage_frames[effect_set + 4]);
        } else if (me->steps == (short)3)
            object_set_frame(me, &stage_frames[effect_set + 3]);
        me->timer++;
        if (!(unsigned char)(me->timer & 3))
            sound_play(50);
    }
}
