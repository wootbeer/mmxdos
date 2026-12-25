/* Made by tools/port_enemies.py from match/enemies/spiky.c: not to be edited. */
/* Spiky: a wheel that rolls along the road. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short head:1, spikes:1, floor:1, left:1, right:1, h5:1, h6:1, h7:1, h8:1, h9:1,
            pit:1, h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int probe_w, probe_dx, probe_h, probe_dy;
extern int walker_set;
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "spiky.h"

/* its state */
#define turning         s0              /* at a wall */
#define falling         s1              /* no floor below: it goes slower */
#define layer_render_hit game_layer_render_hit

/* rolls, turns at walls, falls off edges; with one hit left it wobbles and falls over */
void enemy_00_spiky(struct object *obj)
{
    union attr ahead, behind;
    union hit hit;
    int type;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    if (object_despawn_off(obj, obj) != 0) {
        obj->flags.in_use = 1;
        return;
    }
    if (!obj->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            type = obj->type;
            palette_set_band(type_bands[type].set, type_bands[type].band, 3);
            obj->state.all = 0;
            FLAGS_LOW(obj) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            object_reset(obj, obj, 0, &stage_frames[walker_set], 3);
            obj->weapon = 3;
            obj->damage = 2;
            obj->facing.all = player.x > obj->x ? 0 : -0x80;
            object_set_frame(obj, HOST(obj->frame));
        }
        return;
    }
    if (obj->hits > (short)1) {
        if (obj->state.b.turning) {
            object_set_frame(obj, &stage_frames[walker_set + 3 + (obj->timer >> 2)]);
            obj->timer++;
            if (obj->timer > (short)11) {
                obj->state.b.turning = 0;
                obj->facing.all ^= 0x80;
                obj->timer = 0;
            }
        } else {
            obj->timer++;
            if (obj->timer > (short)5)
                obj->timer = 0;
            object_set_frame(obj, &stage_frames[walker_set + (obj->timer >> 1)]);
            ahead = map_attr_at(obj->right + 1, obj->y, 1);
            behind = map_attr_at(obj->left - 1, obj->y, 1);
            if (!obj->facing.b.left && ahead.b.wall) {
                obj->state.b.turning = 1;
                obj->timer = 0;
                push_y = -5;
            } else if (obj->facing.b.left && behind.b.wall) {
                obj->state.b.turning = 1;
                obj->timer = 0;
                push_y = -5;
            } else if (obj->state.b.falling)
                push_x = obj->facing.b.left ? -2 : 2;
            else
                push_x = obj->facing.b.left ? -3 : 3;
        }
    } else if (obj->hits == (short)1 && !obj->flags.spent) {
        obj->flags.spent = 1;
        obj->steps = 0;
    } else if (obj->hits == (short)1 && obj->flags.spent) {
        push_x = obj->facing.b.left ? -1 : 1;
        object_set_frame(obj, &stage_frames[walker_set + 6 + (obj->steps >> 2)]);
        obj->steps++;
        if (obj->steps > (short)23)
            obj->hits = 0;
    } else {
        object_spawn(obj, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS(obj) = 0;
        obj->flags.in_use = 1;
        return;
    }
    if (obj->flags.on_screen) {
        obj->speed_x = 0;
        hit = layer_render_hit(obj, 1, 3);
        if (hit.b.floor)
            obj->state.b.falling = 0;
        else
            obj->state.b.falling = 1;
        obj->x += push_x;
        obj->y += push_y;
        object_set_frame(obj, HOST(obj->frame));
        if (hit.b.pit)
            obj->hits = 0;
        object_hurt_player(obj);
    }
}
