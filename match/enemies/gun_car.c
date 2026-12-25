/* The armoured cars of the intro.
 * Not here yet, as it doesn't match: enemy_01_gun_car. */
#include "enemy.h"

extern int probe_w, probe_dx, probe_h, probe_dy;
extern int debris_set;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_clear(struct object *obj);

/* the car without its gunner: drives on, bounces, and comes apart when it's wrecked */
void enemy_02_car(struct object *obj)
{
    struct object *me, *o5, *o6, *front, *wheel1, *wheel2, *car, *wreck;
    int dy, i;

    me = obj;
    front = &obj[1];
    wheel1 = &obj[2];
    wheel2 = &obj[3];
    car = &obj[4];
    o5 = &obj[5];
    o6 = &obj[6];
    wreck = &obj[8];
    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    if (!obj->state.b.s2) {
        if (object_despawn_off(car, obj) != 0) {
            obj->flags.in_use = 1;
            obj->type = 1;
            return;
        }
    } else if (object_despawn_off(car, obj) != 0) {
        object_clear(car);
        object_clear(obj);
        object_clear(front);
        object_clear(wheel1);
        object_clear(wheel2);
        object_clear(o5);
        object_clear(o6);
        object_clear(wreck);
        obj->state.b.s15 = 1;
        return;
    }
    if (!car->flags.on_screen) {
        FLAGS_LOW(car) |= 0x8B;
        car->type = 2;
        car->state.b.s5 = 0;
        car->hits = 4;
        car->timer = 0;
        car->steps = 0;
        return;
    }
    if (car->hits > (short)0) {
        if (car->facing.b.left)
            push_x = -1;
        else
            push_x = 1;
        object_save_box(car);
        if (car->state.b.s3) {
            if (car->steps == (short)6) {
                car->y -= 2;
                car->steps++;
            }
            object_set_frame(car, &stage_frames[debris_set + 3]);
            push_y = 2;
            if (car->steps >= (short)0 && car->steps <= (short)2) {
                dy = -2;
                car->bottom -= 2;
                car->steps++;
            } else if (car->steps >= (short)3 && car->steps <= (short)5) {
                dy = -4;
                car->bottom -= 4;
                car->steps++;
            } else {
                dy = -2;
                car->bottom -= 2;
            }
        } else {
            if (car->steps != 0)
                car->y -= 2;
            object_set_frame(car, &stage_frames[debris_set + 3]);
            dy = 0;
            car->steps = 0;
        }
        if (car->flags.hurt) {
            car->state.b.s5 = 0;
            if (car->speed_x < -1 && !(unsigned char)(car->state.all & 7))
                car->speed_x = -1;
            else if (car->speed_x > 1 && !(unsigned char)(car->state.all & 7))
                car->speed_x = 1;
        }
        layer_render(car, 1, 3);
        car->x += push_x;
        car->y += push_y;
        object_set_frame(car, car->frame);
        if (player.bottom >= car->bottom)
            object_hurt_player(car);
        object_set_frame(car, &stage_frames[debris_set + 3]);
        object_spawn_at(wheel1, car, 0, dy, &stage_frames[debris_set + 14 + wheel1->timer]);
        wheel1->timer ^= 1;
        object_spawn_at(wheel2, car, 0, dy, &stage_frames[debris_set + 12 + wheel2->timer]);
        wheel2->timer ^= 1;
        object_spawn_at(me, car, 0, dy, &stage_frames[debris_set + 16]);
        object_spawn_at(front, car, 0, dy, &stage_frames[debris_set + 17]);
    } else if (!car->state.b.s5) {
        object_set_frame(car, &stage_frames[debris_set + 4]);
        object_spawn_at(wheel1, car, 0, 0, &stage_frames[debris_set + 14]);
        object_spawn_at(wheel2, car, 0, 0, &stage_frames[debris_set + 12]);
        object_spawn(car, 0);
        car->state.b.s5 = 1;
        car->wreck_time = 0;
        wreck->aim_x = 0;
        wreck->aim_y = -10;
        object_spawn_at(wreck, car, 0, 0, &stage_frames[debris_set + 25]);
        object_spawn(wreck, 2);
        wreck->aim_x = car->speed_x + 2;
        wreck->aim_y = 0;
        object_spawn_at(wreck, car, 0, 0, &stage_frames[debris_set + 26]);
        object_spawn(wreck, 2);
        for (i = 0; i < 3; i++) {
            wreck->aim_x = rand() % 17 - 8;
            wreck->aim_y = -10;
            object_spawn_at(wreck, car, 0, 0, &stage_frames[debris_set + 31]);
            object_spawn(wreck, 2);
        }
    } else {
        car->wreck_time++;
        if (car->wreck_time > 11) {
            obj->type++;
            FLAGS_LOW(car) &= 0x7C;
            front->flags.drawn = 0;
            me->flags.drawn = 0;
            wheel1->flags.drawn = 0;
            wheel2->flags.drawn = 0;
        }
    }
}

/* the gunner's shot */
void enemy_04_shot(struct object *obj)
{
    if (object_despawn_off(obj, 0) != 0) {
        FLAGS_LOW(obj) &= ~0xC8;
        return;
    }
    if (!obj->flags.on_screen) {
        FLAGS_LOW(obj) |= 0x88;
        obj->damage = 1;
    } else {
        obj->x += obj->facing.b.left ? -9 : 9;
        object_set_frame(obj, &stage_frames[debris_set + 29]);
    }
    if (object_hurt_player(obj) != 0)
        FLAGS(obj) = 0;
}
