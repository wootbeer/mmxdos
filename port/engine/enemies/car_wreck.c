/* Made by tools/port_enemies.py from match/enemies/car_wreck.c: not to be edited. */
/* Car wreck: what is left of the armoured car (gun_car.c). It stays where it is, its engine shaking; X can
 * stand on it, and it gives a little. After 900 frames, or three hits, it falls apart. */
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
#include "car_wreck.h"

/* the first object's */
#define let_out      s2                 /* by the battleship: does not come back */
#define gone         s15                /* tells the battleship that it is off the screen */
/* the car's */
#define stood_on     s3                 /* X is on it (platform_carry_state in objects.c) */

void enemy_03_car_wreck(struct object *obj)
{
    long lower;                         /* how far X weighs it down */
    long i;
    struct object *engine;
    struct object *wheel1;
    struct object *wheel2;
    struct object *car;
    struct object *turret;
    struct object *gunner;
    struct object *piece;

    engine = &obj[1];
    wheel1 = &obj[2];
    wheel2 = &obj[3];
    car = &obj[4];
    turret = &obj[5];
    gunner = &obj[6];
    piece = &obj[8];
    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    if (!obj->state.b.let_out) {
        if (object_despawn_off(car, obj) != 0) {
            obj->flags.in_use = 1;
            obj->type = 1;
            return;
        }
    } else if (object_despawn_off(car, obj) != 0) {
        object_clear(car);
        object_clear(obj);
        object_clear(engine);
        object_clear(wheel1);
        object_clear(wheel2);
        object_clear(turret);
        object_clear(gunner);
        object_clear(piece);
        obj->state.b.gone = 1;
        return;
    }
    if (!car->flags.on_screen) {
        FLAGS_LOW(car) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        car->type = 3;
        car->hits = 3;
        car->wreck_time = 0x384;
        car->speed_x = 0;
        object_set_frame(car, &stage_frames[debris_set + 4]);
        engine->flags.drawn = 1;
        engine->facing.all = car->facing.all;
        engine->x = car->x;
        engine->y = car->y;
        object_set_frame(engine, &stage_frames[debris_set + 7]);
    } else if (car->hits > (short)0 && car->wreck_time > 0) {
        object_save_box(car);
        layer_render(car, 1, 3);
        car->x += push_x;
        car->y += push_y;
        object_set_frame(car, HOST(car->frame));
        if (car->state.b.stood_on) {
            if (car->steps >= (short)0 && car->steps <= (short)2) {
                object_set_frame(car, &stage_frames[debris_set + 5]);
                lower = 2;
                car->steps++;
            } else if (car->steps >= (short)3 && car->steps <= (short)5) {
                object_set_frame(car, &stage_frames[debris_set + 6]);
                lower = 4;
                car->steps++;
            } else {
                if (car->steps <= (short)6) {
                    car->wreck_time = 0x384;
                    car->steps++;
                }
                object_set_frame(car, &stage_frames[debris_set + 5]);
                lower = 2;
            }
        } else {
            object_set_frame(car, &stage_frames[debris_set + 4]);
            lower = 0;
        }
        engine->x = car->x;
        engine->y = car->y - (((short)(car->timer++)) >> 1) + lower;
        if (car->timer > (short)6)
            car->timer = 0;
        object_set_frame(engine, &stage_frames[debris_set + 7 + (car->timer & 1)]);
        car->wreck_time--;
    } else {
        object_spawn(car, OBJ_EXPLOSION);
        drop_random_item(car);
        engine->aim_x = ((long)rand()) % 21 - 10;
        engine->aim_y = -10;
        object_spawn(engine, OBJ_DEBRIS_FLICKERING);
        for (i = 0; i < 3; i++) {
            piece->x = rand() % 41 + car->x - 20;
            piece->y = car->y;
            piece->aim_x = ((long)rand()) % 21 - 10;
            piece->aim_y = -10;
            KEEP(piece->frame, &stage_frames[debris_set + 31]);
            object_spawn(piece, OBJ_DEBRIS_TURNING);
        }
        piece->aim_x = 0;
        piece->aim_y = -10;
        object_spawn_at(piece, car, 0, 0, &stage_frames[debris_set + 11]);
        object_spawn(piece, OBJ_DEBRIS);
        obj->type = 1;
        if (obj->state.b.let_out)
            obj->flags.in_use = 0;
        FLAGS_LOW(car) &= ~(F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        engine->flags.drawn = 0;
        piece->flags.drawn = 0;
    }
}
