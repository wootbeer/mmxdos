/* Made by tools/port_enemies.py from match/enemies/bomb_been.c: not to be edited. */
/* Bomb Been: a bee that flies level and drops three bombs as it nears X; it has no more. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short head:1, spikes:1, floor:1, left:1, right:1,
            h5:1, h6:1, h7:1, h8:1, h9:1, pit:1,
            h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch, probe_w, probe_dx, probe_h, probe_dy, camera_y;
extern int enemy_set, player_distance;
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "bomb_been.h"

/* the bee's state */
#define loaded        s0                /* has its bombs yet */
#define opening       s1                /* its hatch */
#define closing       s2
#define dropping      s3                /* its bombs, each as the last has landed */
/* a bomb's */
#define at_rest       s0                /* no longer falls */
#define on_floor      s1
#define on_wall       s2
#define lost          s3                /* fell off the screen */
#define ABS(x) ((x) < 0 ? -(x) : (x))

/* the bee: its first object is the wings, the second the body, then the bombs */
void enemy_0F_bomb_been(struct object *obj)
{
    struct object *me, *body;           /* the wings, the body */
    struct object *bombs[3];
    long i;

    me = obj;
    body = &obj[1];
    for (i = 0; i < 3; i++)
        bombs[i] = &obj[i + 2];
    if (object_despawn_off(body, obj) != 0) {
        obj->flags.in_use = 1;
        return;
    }
    if (!body->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            body->weapon = 1;
            body->hits = 4;
            body->damage = 2;
            body->count = 0;
            body->state.all = 0;
            body->state.b.loaded = 1;
            body->facing.all = obj->spawn_x > player.x ? -0x80 : 0;
            body->x = obj->spawn_x;
            body->y = obj->spawn_y;
            body->timer = 0;
            body->steps = 0;
            object_set_frame(body, &stage_frames[enemy_set]);
            me->flags.drawn = 1;
            me->hits = 2;
            me->count = 0;
            me->state.all = 0;
            me->facing.all = body->facing.all;
            me->x = body->spawn_x;
            me->y = body->spawn_y;
            me->timer = 0;
            me->steps = 0;
            object_set_frame(me, &stage_frames[enemy_set + 3]);
        }
        return;
    }
    if (body->hits > (short)0) {
        player_distance = ABS(obj->x - player.x);
        if (body->state.b.opening) {
            KEEP(body->frame, &stage_frames[enemy_set + (body->timer >> 1)]);
            body->timer++;
            if (body->timer > (short)5) {
                body->state.b.opening = 0;
                body->state.b.dropping = 1;
                body->timer = 0;
            }
        } else if (body->state.b.dropping) {
            i = body->timer;
            if (!bombs[i]->flags.in_use) {
                bombs[i]->state.all = 0;
                FLAGS_LOW(bombs[i]) |= F_DRAWN | F_IN_USE;
                bombs[i]->type = obj->type + 1;
                bombs[i]->x = body->x;
                bombs[i]->y = body->y;
                bombs[i]->facing.all = body->facing.all;
                bombs[i]->speed_x = body->facing.b.left ? -((i + 1) * 9) : (i + 1) * 9;
                bombs[i]->speed_y = 0;
                bombs[i]->timer = 0;
                bombs[i]->steps = 0;
                object_set_frame(bombs[i], &stage_frames[enemy_set + 6]);
            } else if (bombs[i]->state.b.at_rest)
                body->timer++;
            if (body->timer > (short)2) {
                body->state.b.dropping = 0;
                body->state.b.closing = 1;
                body->timer = 0;
            }
        } else if (body->state.b.closing) {
            KEEP(body->frame, &stage_frames[enemy_set + (2 - (body->timer >> 1))]);
            body->timer++;
            if (body->timer > (short)5) {
                body->state.b.closing = 0;
                body->state.b.loaded = 0;
                body->timer = 0;
            }
        } else if (body->state.b.loaded && player_distance < 64) { /* X is near */
            body->state.b.opening = 1;
            KEEP(body->frame, &stage_frames[enemy_set]);
            body->timer = 0;
        } else {
            body->x += body->facing.b.left ? -1 : 1;
            KEEP(body->frame, &stage_frames[enemy_set]);
        }
        body->y += (short)(body->steps++ & 1) ? -1 : 1;
        object_set_frame(body, HOST(body->frame));
        me->x = body->x;
        me->y = body->y;
        object_set_frame(me, &stage_frames[enemy_set + 3 + (me->steps >> 1)]);
        me->steps++;
        if (me->steps > (short)5)
            me->steps = 0;
        object_hurt_player(body);
    } else {
        object_spawn(body, OBJ_EXPLOSION);
        drop_random_item(body);
        body->state.all = 0;
        FLAGS(body) = 0;
        me->state.all = 0;
        FLAGS(me) = 0;
    }
}

/* one of its bombs: falls, sits on a floor or a wall, blinks, blows up after 60 frames or so */
void bomb_update(struct object *obj)
{
    unsigned short hit;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 16;
    probe_dy = -16;
    push_x = 0;
    push_y = 0;
    if (!obj->state.b.at_rest) {
        hit = layer_render(obj, 1, 3);
        obj->x += push_x;
        obj->y += push_y;
        if ((unsigned char)(hit & (MET_FLOOR | MET_SIDE))) {
            obj->state.b.at_rest = 1;
            if ((unsigned char)(hit & MET_FLOOR))
                obj->state.b.on_floor = 1;
            else {
                obj->state.b.on_wall = 1;
                obj->facing.all = (unsigned char)(hit & MET_LEFT) ? 0 : -0x80;
            }
        } else if (camera_y + 200 < obj->y)
            obj->state.all |= BIT(at_rest) | BIT(lost);
    } else if (obj->state.b.on_floor) {
        layer_render(obj, 1, 3);
        obj->x += push_x;
        obj->y += push_y;
        KEEP(obj->frame, &stage_frames[enemy_set + 6 + ((obj->steps >> 1) + 2)]);
        if ((unsigned char)(obj->steps & 1))
            obj->timer++;
    } else if (obj->state.b.on_wall) {
        KEEP(obj->frame, &stage_frames[enemy_set + 6 + ((obj->steps >> 1) + 4)]);
        if ((unsigned char)(obj->steps & 1))
            obj->timer++;
    } else if (obj->state.b.lost) {
        obj->state.all = 0;
        FLAGS(obj) = 0;
    } else
        KEEP(obj->frame, &stage_frames[enemy_set + 6 + (obj->steps >> 1)]);
    if (obj->timer >= (short)30) {
        obj->state.all = 0;
        FLAGS(obj) = 0;
        obj->aim_x = 1;
        object_spawn(obj, OBJ_GRENADE_EXPLOSION);
    }
    obj->steps++;
    if (obj->steps > (short)3)
        obj->steps = 0;
    object_set_frame(obj, HOST(obj->frame));
}
