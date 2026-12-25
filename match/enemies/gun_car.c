/* The armoured cars of the intro. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int probe_w, probe_dx, probe_h, probe_dy;
extern int debris_set;
extern int gunner_steps[6];             /* the gunner's frames */
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_clear(struct object *obj);

/* an armoured car with a turret that follows X and a gunner who rises and fires; it turns round when X has passed */
void enemy_01_gun_car(struct object *obj)
{
    struct object *me, *front, *wheel1, *wheel2, *car, *turret, *gunner, *shot, *exhaust;
    int type, away, i;

    me = obj;
    front = &obj[1];
    wheel1 = &obj[2];
    wheel2 = &obj[3];
    car = &obj[4];
    turret = &obj[5];
    gunner = &obj[6];
    shot = &obj[7];
    exhaust = &obj[8];
    probe_w = 6;
    probe_dx = -16;
    probe_h = 5;
    probe_dy = -5;
    push_x = 0;
    push_y = 0;
    if (!obj->state.b.s2) {
        if (object_despawn_off(car, obj) != 0) {
            obj->flags.in_use = 1;
            return;
        }
    } else if (!obj->state.b.s0) {
        if (object_despawn_off(car, obj) != 0) {
            object_clear(car);
            object_clear(obj);
            object_clear(front);
            object_clear(wheel1);
            object_clear(wheel2);
            object_clear(turret);
            object_clear(gunner);
            object_clear(exhaust);
            obj->state.b.s15 = 1;
            return;
        }
    }
    if (!car->flags.on_screen) {
        if (obj->state.b.s0 || spawn_in_view(obj) != 0) {
            type = obj->type;
            palette_set_band(type_bands[type].first, type_bands[type].count, 3);
            FLAGS_LOW(car) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            car->state.all = 0;
            car->weapon = 3;
            car->damage = 2;
            object_reset(car, obj, 1, &stage_frames[debris_set], 5);
            FLAGS_LOW(front) |= F_DRAWN | F_ON_SCREEN;
            object_reset(front, obj, 1, &stage_frames[debris_set + 14], 0);
            FLAGS_LOW(wheel1) |= F_DRAWN | F_ON_SCREEN;
            object_reset(wheel1, obj, 1, &stage_frames[debris_set + 14], 0);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            object_reset(me, obj, 1, &stage_frames[debris_set + 12], 0);
            FLAGS_LOW(wheel2) |= F_DRAWN | F_ON_SCREEN;
            object_reset(wheel2, obj, 1, &stage_frames[debris_set + 12], 0);
            FLAGS_LOW(turret) |= F_DRAWN | F_ON_SCREEN;
            object_reset(turret, obj, 1, &stage_frames[debris_set + 18], 0);
            FLAGS_LOW(gunner) |= F_DRAWN | F_ON_SCREEN;
            object_reset(gunner, obj, 1, &stage_frames[debris_set + 22], 0);
            exhaust->flags.on_screen = 1;
            object_reset(exhaust, obj, 1, &stage_frames[debris_set + 30], 0);
        }
        return;
    }
    if (car->hits > 0 || car->state.b.s2) {
        object_save_box(me);
        object_save_box(front);
        object_save_box(wheel2);
        object_save_box(wheel1);
        object_save_box(car);
        object_save_box(turret);
        object_save_box(gunner);
        if ((unsigned char)(car->state.all & 3)) {
            if (car->steps == (short)0) {
                car->state.b.s2 = 1;
                me->flags.drawn = 0;
                front->flags.drawn = 0;
                wheel1->flags.drawn = 0;
                wheel2->flags.drawn = 0;
                turret->flags.drawn = 0;
                gunner->flags.drawn = 0;
                exhaust->flags.drawn = 0;
                object_set_frame(car, &stage_frames[debris_set + 1]);
            } else if (car->steps == (short)2) {
                if (car->state.b.s0 && !car->facing.b.left)
                    car->facing.all = 0x80;
                else if (car->state.b.s1 && car->facing.b.left)
                    car->facing.all = 0;
            } else if (car->steps == (short)4)
                object_set_frame(car, &stage_frames[debris_set]);
            car->steps++;
            if (car->steps > (short)10 && (unsigned char)(car->steps & 1))
                push_x = car->state.b.s0 ? -1 : 1;
            if ((car->state.b.s0 && car->speed_x <= 0) || (car->state.b.s1 && car->speed_x >= 0)) {
                car->state.all &= ~7;
                car->steps = 0;
                me->flags.drawn = 1;
                front->flags.drawn = 1;
                wheel1->flags.drawn = 1;
                wheel2->flags.drawn = 1;
                turret->flags.drawn = 1;
                gunner->flags.drawn = 1;
            }
        } else if (car->steps >= (short)4 && !obj->state.b.s0) {
            away = car->x - player.x;
            if (!car->facing.b.left && away > 64) {
                car->state.b.s0 = 1;
                car->steps = 0;
            } else if (car->facing.b.left && away < -64) {
                car->state.b.s1 = 1;
                car->steps = 0;
            } else
                push_x = car->facing.b.left ? -1 : 1;
            if ((unsigned char)(exhaust->steps & 1))
                exhaust->flags.drawn = 1;
            else
                exhaust->flags.drawn = 0;
            exhaust->steps ^= 1;
        } else {
            push_x = car->facing.b.left ? -1 : 1;
            car->steps++;
        }
        if (!car->state.b.s4) {
            if ((!car->facing.b.left && player.x > car->x) || (car->facing.b.left && player.x < car->x)) {
                if (!(rand() & 0x7F)) {
                    car->state.b.s4 = 1;
                    gunner->steps = 0;
                }
            }
        } else if (gunner->steps < (short)12) {
            gunner->frame = &stage_frames[gunner_steps[gunner->steps >> 1] + (debris_set + 22)];
            if (gunner->steps == (short)3) {
                shot->flags.in_use = 1;
                shot->type = 4;
                object_spawn_at(shot, car, 0, 0, &stage_frames[debris_set + 29]);
                shot->damage = 1;
            }
            gunner->steps++;
        } else if (!shot->flags.in_use)
            car->state.b.s4 = 0;
        if (obj->state.b.s0 && !obj->state.b.s1) {
            car->speed_x = 0;
            push_x = 0;
        }
        if (car->flags.hurt) {
            car->state.b.s5 = 0;
            if (car->speed_x < -2 && !(unsigned char)(car->state.all & 7))
                car->speed_x = -2;
            else if (car->speed_x > 2 && !(unsigned char)(car->state.all & 7))
                car->speed_x = 2;
        }
        if ((unsigned char)(layer_render(car, 1, 1) & 4) && obj->state.b.s0)
            obj->state.all &= ~3;
        car->x += push_x;
        car->y += push_y;
        object_set_frame(car, car->frame);
        object_hurt_player(car);
        if (!car->state.b.s2) {
            object_set_frame(car, &stage_frames[debris_set + 2]);
            if (obj->state.b.s0)
                object_spawn_at(wheel1, car, 0, 0, &stage_frames[debris_set + 14]);
            else
                object_spawn_at(wheel1, car, 0, 0, &stage_frames[debris_set + 14 + wheel1->timer]);
            wheel1->timer ^= 1;
            if (obj->state.b.s0)
                object_spawn_at(wheel2, car, 0, 0, &stage_frames[debris_set + 12]);
            else
                object_spawn_at(wheel2, car, 0, 0, &stage_frames[debris_set + 12 + wheel2->timer]);
            wheel2->timer ^= 1;
            object_spawn_at(me, car, 0, 0, &stage_frames[debris_set + 16]);
            object_spawn_at(front, car, 0, 0, &stage_frames[debris_set + 17]);
            object_spawn_at(exhaust, car, 0, 0, &stage_frames[debris_set + 30]);
            object_spawn_at(gunner, car, 0, 0, gunner->frame);
            if (!car->facing.b.left) {
                if (player.x > car->right)
                    turret->frame = &stage_frames[debris_set + 18];
                else if (player.x > car->x)
                    turret->frame = &stage_frames[debris_set + 19];
                else if (player.x < car->left)
                    turret->frame = &stage_frames[debris_set + 21];
                else
                    turret->frame = &stage_frames[debris_set + 20];
            } else {
                if (player.x < car->left)
                    turret->frame = &stage_frames[debris_set + 18];
                else if (player.x < car->x)
                    turret->frame = &stage_frames[debris_set + 19];
                else if (player.x > car->right)
                    turret->frame = &stage_frames[debris_set + 21];
                else
                    turret->frame = &stage_frames[debris_set + 20];
            }
            object_spawn_at(turret, car, 0, 0, turret->frame);
        }
    } else if (!car->state.b.s5) {
        turret->flags.drawn = 0;
        gunner->flags.drawn = 0;
        exhaust->flags.drawn = 0;
        object_spawn(car, OBJ_EXPLOSION);
        car->state.b.s5 = 1;
        car->wreck_time = 0;
        object_set_frame(car, &stage_frames[debris_set + 3]);
        object_spawn_at(wheel1, car, 0, 0, &stage_frames[debris_set + 14]);
        object_spawn_at(wheel2, car, 0, 0, &stage_frames[debris_set + 12]);
        gunner->aim_x = 0;
        gunner->aim_y = -10;
        object_spawn(gunner, OBJ_DEBRIS);
        for (i = 0; i < 3; i++) {
            exhaust->x = car->x + (rand() % 65 - 32);
            exhaust->y = car->y;
            exhaust->aim_x = car->speed_x + (rand() % 33 - 16);
            exhaust->aim_y = rand() % 20 - 20;
            exhaust->frame = &stage_frames[debris_set + 31];
            object_spawn(exhaust, OBJ_DEBRIS_TURNING);
        }
    } else {
        car->wreck_time++;
        if (car->wreck_time > 11) {
            FLAGS_LOW(car) &= ~(F_SHOOTABLE | F_ON_SCREEN);
            obj->type++;
        }
    }
}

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
        FLAGS_LOW(car) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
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
        object_spawn(car, OBJ_EXPLOSION);
        car->state.b.s5 = 1;
        car->wreck_time = 0;
        wreck->aim_x = 0;
        wreck->aim_y = -10;
        object_spawn_at(wreck, car, 0, 0, &stage_frames[debris_set + 25]);
        object_spawn(wreck, OBJ_DEBRIS_TURNING);
        wreck->aim_x = car->speed_x + 2;
        wreck->aim_y = 0;
        object_spawn_at(wreck, car, 0, 0, &stage_frames[debris_set + 26]);
        object_spawn(wreck, OBJ_DEBRIS_TURNING);
        for (i = 0; i < 3; i++) {
            wreck->aim_x = rand() % 17 - 8;
            wreck->aim_y = -10;
            object_spawn_at(wreck, car, 0, 0, &stage_frames[debris_set + 31]);
            object_spawn(wreck, OBJ_DEBRIS_TURNING);
        }
    } else {
        car->wreck_time++;
        if (car->wreck_time > 11) {
            obj->type++;
            FLAGS_LOW(car) &= ~(F_SOLID | F_SHOOTABLE | F_ON_SCREEN);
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
        FLAGS_LOW(obj) &= ~(F_DRAWN | F_IN_USE | F_ON_SCREEN);
        return;
    }
    if (!obj->flags.on_screen) {
        FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
        obj->damage = 1;
    } else {
        obj->x += obj->facing.b.left ? -9 : 9;
        object_set_frame(obj, &stage_frames[debris_set + 29]);
    }
    if (object_hurt_player(obj) != 0)
        FLAGS(obj) = 0;
}
