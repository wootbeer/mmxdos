/* Jamminger: flies at X, laughs when it hits him. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short head:1, spikes:1, floor:1, left:1, right:1, h5:1, h6:1, h7:1, h8:1, h9:1, pit:1, h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch;
extern int swooper_set;
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(unsigned short band, unsigned short count, unsigned short set);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void object_step(struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);

/* waits, dives at X, goes round; once it has hit him it laughs, a frame each step */
void enemy_0E_jamminger(struct object *obj)
{
    struct object *me, *body;
    int n;

    me = obj;
    body = &obj[1];
    if (object_despawn_off(body, obj) != 0) {
        obj->flags.in_use = 1;
        return;
    }
    if (!body->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            body->weapon = 3;
            body->hits = 2;
            body->damage = 1;
            body->count = 0;
            body->state.all = 0;
            body->state.b.s6 = 1;
            body->facing.all = obj->spawn_facing;
            body->x = obj->spawn_x;
            body->y = obj->spawn_y;
            body->timer = 0;
            body->steps = 0;
            object_set_frame(body, &stage_frames[swooper_set]);
            me->flags.drawn = 1;
            me->hits = 2;
            me->count = 0;
            me->state.all = 0;
            me->facing.all = me->spawn_facing;
            me->x = me->spawn_x;
            me->y = me->spawn_y;
            me->timer = 0;
            me->steps = 0;
            object_set_frame(me, &stage_frames[swooper_set + 3]);
        }
        return;
    }
    if (body->hits > (short)0) {
        if (body->state.b.s5) {
            body->y -= 4;
            object_set_frame(body, &stage_frames[swooper_set]);
        } else if (body->x < obj->range_left || body->x > obj->range_right)
            body->state.b.s5 = 1;
        else if (body->state.b.s1) {
            body->x += body->aim_x;
            body->y += body->aim_y + ((unsigned char)(body->steps & 1) ? -1 : 1);
            object_step(body);
            object_set_frame(body, &stage_frames[swooper_set]);
            if (!body->steps--) {
                body->steps = 0;
                body->state.b.s1 = 0;
                body->state.b.s6 = 0;
                body->state.b.s3 = 1;
            }
        } else if (body->state.b.s2) {
            body->x += body->aim_x;
            body->y += body->aim_y + ((unsigned char)(body->steps & 1) ? 1 : -1);
            object_step(body);
            body->steps++;
            object_set_frame(body, &stage_frames[swooper_set]);
        } else if (body->state.b.s3) {
            body->x += body->aim_x <= 0 ? 2 : -2;
            body->y--;
            body->steps++;
            object_set_frame(body, &stage_frames[swooper_set]);
            if (body->steps > (short)4) {
                body->state.b.s3 = 0;
                body->timer = 20;
            }
        } else if (body->state.b.s4) {
            body->x += body->aim_x <= 0 ? 1 : -1;
            body->y -= 4;
            body->steps++;
            object_set_frame(body, &stage_frames[swooper_set]);
            if (body->steps > (short)8) {
                body->state.b.s4 = 0;
                body->state.b.s0 = 1;
                body->steps = 0;
            }
        } else if (body->state.b.s0) {
            n = body->steps++ >> 1;
            if (n == 0)
                object_set_frame(body, &stage_frames[swooper_set + 1]);
            else if (n == 1)
                object_set_frame(body, &stage_frames[swooper_set + 2]);
            else if (n == 2)
                object_set_frame(body, &stage_frames[swooper_set + 1]);
            else if (n == 3)
                object_set_frame(body, &stage_frames[swooper_set]);
            else if (n == 4)
                object_set_frame(body, &stage_frames[swooper_set + 1]);
            else if (n == 5)
                object_set_frame(body, &stage_frames[swooper_set + 2]);
            else if (n == 6)
                object_set_frame(body, &stage_frames[swooper_set + 1]);
            else if (n == 7)
                object_set_frame(body, &stage_frames[swooper_set]);
            else {
                body->state.b.s0 = 0;
                body->timer = 20;
                body->steps = 0;
            }
        } else {
            n = body->state.b.s6 ? 4 : 2;
            if (body->facing.b.left)
                object_aim_at(body, player.x + 24, player.y - 8, n);
            else
                object_aim_at(body, player.x - 24, player.y - 8, n);
            body->x += body->aim_x;
            body->y += body->aim_y;
            object_step(body);
            body->state.all |= body->state.b.s6 ? 2 : 4;
            object_set_frame(body, &stage_frames[swooper_set]);
        }
        if (object_hurt_player(body) != 0 && (unsigned char)(body->state.all & 0xE)) {
            *(unsigned char *)&body->state.all &= ~0x5E;
            *(unsigned char *)&body->state.all |= 0x50;
            body->steps = 0;
        }
        me->x = body->x;
        me->y = body->y;
        object_set_frame(me, &stage_frames[swooper_set + 3 + me->steps]);
        me->steps += me->state.b.s0 ? 1 : 2;
        if (me->steps > (short)4)
            me->steps -= 5;
    } else {
        object_spawn(body, OBJ_EXPLOSION);
        drop_random_item(body);
        FLAGS(body) = 0;
        body->flags.in_use = 1;
        FLAGS(obj) = 0;
    }
}
