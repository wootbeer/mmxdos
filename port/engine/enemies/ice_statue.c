/* Made by tools/port_enemies.py from match/enemies/ice_statue.c: not to be edited. */
/* Chill Penguin's statue of ice: it forms in the air, falls and bounces once, and then can be shot. His
 * wind pushes it; it breaks on a wall. */
#include "enemy.h"

extern int probe_dy, probe_h, ice_set;
extern unsigned short land_hit;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "ice_statue.h"

/* its state; none: it stands */
#define forming  s1                     /* 64 frames */
#define falling  s2
#define bouncing s3

void enemy_47_ice_statue(struct object *obj)
{
    probe_dy = -4;
    probe_h = 4;
    if (!obj->flags.on_screen) {
        object_reset(obj, obj, 71, &stage_frames[ice_set + 19], 8);
        FLAGS_LOW(obj) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        obj->state.all = 0;
        obj->state.b.forming = 1;
        obj->weapon = 3;
        obj->damage = 4;
        obj->speed_x = 0;
        obj->speed_y = 0;
    } else if (obj->hits > (short)0) {
        if (obj->state.b.forming) {
            object_set_frame(obj, &stage_frames[ice_set + 19 + (((short)(obj->steps++)) >> 4)]);
            if (obj->steps > (short)63) {
                *((unsigned char *)(&obj->state)) &= ~(BIT(falling) | BIT(forming));
                obj->state.b.falling = 1;
            }
        } else if (obj->state.b.falling) {
            land_hit = layer_render(obj, 1, 3);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, HOST(obj->frame));
            if (AS_INT((*(unsigned char *)&land_hit)) & MET_FLOOR) {
                *((unsigned char *)(&obj->state)) &= ~(BIT(bouncing) | BIT(falling));
                obj->state.b.bouncing = 1;
                obj->speed_y = -4;
            }
        } else if (obj->state.b.bouncing) {
            land_hit = layer_render(obj, 1, 3);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, HOST(obj->frame));
            if (AS_INT((*(unsigned char *)&land_hit)) & MET_FLOOR) {
                obj->state.b.bouncing = 0;
                obj->flags.shootable = 1;
            }
        } else {
            land_hit = layer_render(obj, 1, 1);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, HOST(obj->frame));
            if (obj->flags.hurt)
                obj->flags.hurt = 0;
            if (AS_INT((*(unsigned char *)&land_hit)) & MET_SIDE)
                obj->hits = 0;
        }
        object_hurt_player(obj);
    } else {
        FLAGS(obj) = 0;
        obj->state.all = 0;
        spawner.x = obj->x;
        spawner.y = obj->y;
        spawner.facing.all = 0;
        KEEP(spawner.frame, &stage_frames[ice_set + 28]);
        spawner.aim_x = -4;
        spawner.aim_y = -4;
        object_spawn(&spawner, OBJ_DEBRIS);
        spawner.aim_x = 4;
        spawner.aim_y = -4;
        object_spawn(&spawner, OBJ_DEBRIS);
        spawner.aim_x = -4;
        spawner.aim_y = 0;
        object_spawn(&spawner, OBJ_DEBRIS);
        spawner.aim_x = 4;
        spawner.aim_y = 0;
        object_spawn(&spawner, OBJ_DEBRIS);
    }
}
