/* Car wreck: a car without its driver: hops on its wheels, then falls apart. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int debris_set;                  /* (where the debris starts in stage_frames) */
extern int probe_dx, probe_h, probe_dy;
extern void object_clear(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void drop_random_item(struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);

/* a car without its driver: hops on its wheels, then falls apart */
void enemy_03_car_wreck(struct object *obj)
{
    long n;
    long i;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part4;
    struct object *part5;
    struct object *part6;
    struct object *part8;

    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    part5 = &obj[5];
    part6 = &obj[6];
    part8 = &obj[8];
    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    if (!obj->state.b.s2) {
        if (object_despawn_off(part4, obj) != 0) {
            obj->flags.in_use = 1;
            obj->type = 1;
            return;
        }
    } else if (object_despawn_off(part4, obj) != 0) {
        object_clear(part4);
        object_clear(obj);
        object_clear(part1);
        object_clear(part2);
        object_clear(part3);
        object_clear(part5);
        object_clear(part6);
        object_clear(part8);
        obj->state.b.s15 = 1;
        return;
    }
    if (!part4->flags.on_screen) {
        FLAGS_LOW(part4) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        part4->type = 3;
        part4->hits = 3;
        part4->wreck_time = 0x384;
        part4->speed_x = 0;
        object_set_frame(part4, &stage_frames[debris_set + 4]);
        part1->flags.drawn = 1;
        part1->facing.all = part4->facing.all;
        part1->x = part4->x;
        part1->y = part4->y;
        object_set_frame(part1, &stage_frames[debris_set + 7]);
    } else if (part4->hits > (short)0 && part4->wreck_time > 0) {
        object_save_box(part4);
        layer_render(part4, 1, 3);
        part4->x += push_x;
        part4->y += push_y;
        object_set_frame(part4, part4->frame);
        if (part4->state.b.s3) {
            if (part4->steps >= (short)0 && part4->steps <= (short)2) {
                object_set_frame(part4, &stage_frames[debris_set + 5]);
                n = 2;
                part4->steps++;
            } else if (part4->steps >= (short)3 && part4->steps <= (short)5) {
                object_set_frame(part4, &stage_frames[debris_set + 6]);
                n = 4;
                part4->steps++;
            } else {
                if (part4->steps <= (short)6) {
                    part4->wreck_time = 0x384;
                    part4->steps++;
                }
                object_set_frame(part4, &stage_frames[debris_set + 5]);
                n = 2;
            }
        } else {
            object_set_frame(part4, &stage_frames[debris_set + 4]);
            n = 0;
        }
        part1->x = part4->x;
        part1->y = part4->y - (((short)(part4->timer++)) >> 1) + n;
        if (part4->timer > (short)6)
            part4->timer = 0;
        object_set_frame(part1, &stage_frames[debris_set + 7 + (part4->timer & 1)]);
        part4->wreck_time--;
    } else {
        object_spawn(part4, OBJ_EXPLOSION);
        drop_random_item(part4);
        part1->aim_x = ((long)rand()) % 21 - 10;
        part1->aim_y = -10;
        object_spawn(part1, OBJ_DEBRIS_FLICKERING);
        for (i = 0; i < 3; i++) {
            part8->x = rand() % 41 + part4->x - 20;
            part8->y = part4->y;
            part8->aim_x = ((long)rand()) % 21 - 10;
            part8->aim_y = -10;
            part8->frame = &stage_frames[debris_set + 31];
            object_spawn(part8, OBJ_DEBRIS_TURNING);
        }
        part8->aim_x = 0;
        part8->aim_y = -10;
        object_spawn_at(part8, part4, 0, 0, &stage_frames[debris_set + 11]);
        object_spawn(part8, OBJ_DEBRIS);
        obj->type = 1;
        if (obj->state.b.s2)
            obj->flags.in_use = 0;
        FLAGS_LOW(part4) &= ~(F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        part1->flags.drawn = 0;
        part8->flags.drawn = 0;
    }
}
