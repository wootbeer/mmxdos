/* Made by tools/port_enemies.py from match/enemies/gun_car.c: not to be edited. */
/* The armoured cars of the intro (Road Attackers): with a driver and a cannon, then without, and the cannon's
 * shot. The battleship lets some out. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int probe_w, probe_dx, probe_h, probe_dy;
extern int debris_set;
extern int gun_car_cannon_steps[6];             /* the cannon's frames as it fires */
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_clear(struct object *obj);
#include "gun_car.h"

/* the car's state */
#define turns_left      s0
#define turns_right     s1
#define mid_turn        s2              /* one picture for the whole car */
#define stood_on        s3              /* X stands on it (platform_carry_state sets it) */
#define firing          s4
#define wrecked         s5              /* it has blown up */
/* the group's, on its first object */
#define aboard          s0              /* on the battleship's deck, till it lands on the road */
#define let_out         s1              /* and the battleship lets it go: it drives off the deck */
#define from_ship       s2              /* it came with the battleship: isn't put back */
#define gone            s15             /* tells the battleship so */

/* an armoured car with a cannon; its driver turns his head to X, and the car turns round when X has passed.
 * The dark parts are what shows behind its wheels */
void enemy_01_gun_car(struct object *obj)
{
    struct object *rear_dark, *front_dark, *front_wheel, *rear_wheel, *car, *driver, *cannon, *shot, *exhaust;
    int type, away, i;

    rear_dark = obj;
    front_dark = &obj[1];
    front_wheel = &obj[2];
    rear_wheel = &obj[3];
    car = &obj[4];
    driver = &obj[5];
    cannon = &obj[6];
    shot = &obj[7];
    exhaust = &obj[8];
    probe_w = 6;
    probe_dx = -16;
    probe_h = 5;
    probe_dy = -5;
    push_x = 0;
    push_y = 0;
    if (!obj->state.b.from_ship) {
        if (object_despawn_off(car, obj) != 0) {
            obj->flags.in_use = 1;
            return;
        }
    } else if (!obj->state.b.aboard) {
        if (object_despawn_off(car, obj) != 0) {
            object_clear(car);
            object_clear(obj);
            object_clear(front_dark);
            object_clear(front_wheel);
            object_clear(rear_wheel);
            object_clear(driver);
            object_clear(cannon);
            object_clear(exhaust);
            obj->state.b.gone = 1;
            return;
        }
    }
    if (!car->flags.on_screen) {
        if (obj->state.b.aboard || spawn_in_view(obj) != 0) {
            type = obj->type;
            palette_set_band(type_bands[type].set, type_bands[type].band, 3);
            FLAGS_LOW(car) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            car->state.all = 0;
            car->weapon = 3;
            car->damage = 2;
            object_reset(car, obj, 1, &stage_frames[debris_set], 5);
            FLAGS_LOW(front_dark) |= F_DRAWN | F_ON_SCREEN;
            object_reset(front_dark, obj, 1, &stage_frames[debris_set + 14], 0);
            FLAGS_LOW(front_wheel) |= F_DRAWN | F_ON_SCREEN;
            object_reset(front_wheel, obj, 1, &stage_frames[debris_set + 14], 0);
            FLAGS_LOW(rear_dark) |= F_DRAWN | F_ON_SCREEN;
            object_reset(rear_dark, obj, 1, &stage_frames[debris_set + 12], 0);
            FLAGS_LOW(rear_wheel) |= F_DRAWN | F_ON_SCREEN;
            object_reset(rear_wheel, obj, 1, &stage_frames[debris_set + 12], 0);
            FLAGS_LOW(driver) |= F_DRAWN | F_ON_SCREEN;
            object_reset(driver, obj, 1, &stage_frames[debris_set + 18], 0);
            FLAGS_LOW(cannon) |= F_DRAWN | F_ON_SCREEN;
            object_reset(cannon, obj, 1, &stage_frames[debris_set + 22], 0);
            exhaust->flags.on_screen = 1;
            object_reset(exhaust, obj, 1, &stage_frames[debris_set + 30], 0);
        }
        return;
    }
    if (car->hits > 0 || car->state.b.mid_turn) {
        object_save_box(rear_dark);
        object_save_box(front_dark);
        object_save_box(rear_wheel);
        object_save_box(front_wheel);
        object_save_box(car);
        object_save_box(driver);
        object_save_box(cannon);
        if ((unsigned char)(car->state.all & (BIT(turns_left) | BIT(turns_right)))) {
            if (car->steps == (short)0) {
                car->state.b.mid_turn = 1;
                rear_dark->flags.drawn = 0;
                front_dark->flags.drawn = 0;
                front_wheel->flags.drawn = 0;
                rear_wheel->flags.drawn = 0;
                driver->flags.drawn = 0;
                cannon->flags.drawn = 0;
                exhaust->flags.drawn = 0;
                object_set_frame(car, &stage_frames[debris_set + 1]);
            } else if (car->steps == (short)2) {
                if (car->state.b.turns_left && !car->facing.b.left)
                    car->facing.all = 0x80;
                else if (car->state.b.turns_right && car->facing.b.left)
                    car->facing.all = 0;
            } else if (car->steps == (short)4)
                object_set_frame(car, &stage_frames[debris_set]);
            car->steps++;
            if (car->steps > (short)10 && (unsigned char)(car->steps & 1))
                push_x = car->state.b.turns_left ? -1 : 1;
            if ((car->state.b.turns_left && car->speed_x <= 0) || (car->state.b.turns_right
                    && car->speed_x >= 0)) {
                car->state.all &= ~(BIT(turns_left) | BIT(turns_right) | BIT(mid_turn));
                car->steps = 0;
                rear_dark->flags.drawn = 1;
                front_dark->flags.drawn = 1;
                front_wheel->flags.drawn = 1;
                rear_wheel->flags.drawn = 1;
                driver->flags.drawn = 1;
                cannon->flags.drawn = 1;
            }
        } else if (car->steps >= (short)4 && !obj->state.b.aboard) {
            away = car->x - player.x;
            if (!car->facing.b.left && away > 64) {
                car->state.b.turns_left = 1;
                car->steps = 0;
            } else if (car->facing.b.left && away < -64) {
                car->state.b.turns_right = 1;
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
        if (!car->state.b.firing) {
            if ((!car->facing.b.left && player.x > car->x) || (car->facing.b.left && player.x < car->x)) {
                if (!(rand() & 0x7F)) {
                    car->state.b.firing = 1;
                    cannon->steps = 0;
                }
            }
        } else if (cannon->steps < (short)12) {
            KEEP(cannon->frame, &stage_frames[gun_car_cannon_steps[cannon->steps >> 1] + (debris_set + 22)]);
            if (cannon->steps == (short)3) {
                shot->flags.in_use = 1;
                shot->type = 4;
                object_spawn_at(shot, car, 0, 0, &stage_frames[debris_set + 29]);
                shot->damage = 1;
            }
            cannon->steps++;
        } else if (!shot->flags.in_use)
            car->state.b.firing = 0;
        if (obj->state.b.aboard && !obj->state.b.let_out) {
            car->speed_x = 0;
            push_x = 0;
        }
        if (car->flags.hurt) {
            car->state.b.wrecked = 0;
            if (car->speed_x < -2 && !(unsigned char)(car->state.all & (BIT(turns_left) | BIT(turns_right)
                    | BIT(mid_turn))))
                car->speed_x = -2;
            else if (car->speed_x > 2 && !(unsigned char)(car->state.all & (BIT(turns_left)
                    | BIT(turns_right) | BIT(mid_turn))))
                car->speed_x = 2;
        }
        if ((unsigned char)(layer_render(car, 1, 1) & MET_FLOOR) && obj->state.b.aboard)
            obj->state.all &= ~(BIT(aboard) | BIT(let_out));
        car->x += push_x;
        car->y += push_y;
        object_set_frame(car, HOST(car->frame));
        object_hurt_player(car);
        if (!car->state.b.mid_turn) {
            object_set_frame(car, &stage_frames[debris_set + 2]);
            if (obj->state.b.aboard)
                object_spawn_at(front_wheel, car, 0, 0, &stage_frames[debris_set + 14]);
            else
                object_spawn_at(front_wheel, car, 0, 0, &stage_frames[debris_set + 14 + front_wheel->timer]);
            front_wheel->timer ^= 1;
            if (obj->state.b.aboard)
                object_spawn_at(rear_wheel, car, 0, 0, &stage_frames[debris_set + 12]);
            else
                object_spawn_at(rear_wheel, car, 0, 0, &stage_frames[debris_set + 12 + rear_wheel->timer]);
            rear_wheel->timer ^= 1;
            object_spawn_at(rear_dark, car, 0, 0, &stage_frames[debris_set + 16]);
            object_spawn_at(front_dark, car, 0, 0, &stage_frames[debris_set + 17]);
            object_spawn_at(exhaust, car, 0, 0, &stage_frames[debris_set + 30]);
            object_spawn_at(cannon, car, 0, 0, HOST(cannon->frame));
            if (!car->facing.b.left) {
                if (player.x > car->right)
                    KEEP(driver->frame, &stage_frames[debris_set + 18]);
                else if (player.x > car->x)
                    KEEP(driver->frame, &stage_frames[debris_set + 19]);
                else if (player.x < car->left)
                    KEEP(driver->frame, &stage_frames[debris_set + 21]);
                else
                    KEEP(driver->frame, &stage_frames[debris_set + 20]);
            } else {
                if (player.x < car->left)
                    KEEP(driver->frame, &stage_frames[debris_set + 18]);
                else if (player.x < car->x)
                    KEEP(driver->frame, &stage_frames[debris_set + 19]);
                else if (player.x > car->right)
                    KEEP(driver->frame, &stage_frames[debris_set + 21]);
                else
                    KEEP(driver->frame, &stage_frames[debris_set + 20]);
            }
            object_spawn_at(driver, car, 0, 0, HOST(driver->frame));
        }
    } else if (!car->state.b.wrecked) {
        driver->flags.drawn = 0;
        cannon->flags.drawn = 0;
        exhaust->flags.drawn = 0;
        object_spawn(car, OBJ_EXPLOSION);
        car->state.b.wrecked = 1;
        car->wreck_time = 0;
        object_set_frame(car, &stage_frames[debris_set + 3]);
        object_spawn_at(front_wheel, car, 0, 0, &stage_frames[debris_set + 14]);
        object_spawn_at(rear_wheel, car, 0, 0, &stage_frames[debris_set + 12]);
        cannon->aim_x = 0;
        cannon->aim_y = -10;
        object_spawn(cannon, OBJ_DEBRIS);
        for (i = 0; i < 3; i++) {
            exhaust->x = car->x + (rand() % 65 - 32);
            exhaust->y = car->y;
            exhaust->aim_x = car->speed_x + (rand() % 33 - 16);
            exhaust->aim_y = rand() % 20 - 20;
            KEEP(exhaust->frame, &stage_frames[debris_set + 31]);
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

/* the car without its driver and cannon: drives on, sinks a little when X stands on it, and blows up */
void enemy_02_car(struct object *obj)
{
    struct object *rear_dark, *driver, *cannon, *front_dark, *front_wheel, *rear_wheel, *car, *piece;
    int dy, i;

    rear_dark = obj;
    front_dark = &obj[1];
    front_wheel = &obj[2];
    rear_wheel = &obj[3];
    car = &obj[4];
    driver = &obj[5];
    cannon = &obj[6];
    piece = &obj[8];
    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    if (!obj->state.b.from_ship) {
        if (object_despawn_off(car, obj) != 0) {
            obj->flags.in_use = 1;
            obj->type = 1;
            return;
        }
    } else if (object_despawn_off(car, obj) != 0) {
        object_clear(car);
        object_clear(obj);
        object_clear(front_dark);
        object_clear(front_wheel);
        object_clear(rear_wheel);
        object_clear(driver);
        object_clear(cannon);
        object_clear(piece);
        obj->state.b.gone = 1;
        return;
    }
    if (!car->flags.on_screen) {
        FLAGS_LOW(car) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        car->type = 2;
        car->state.b.wrecked = 0;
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
        if (car->state.b.stood_on) {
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
            car->state.b.wrecked = 0;
            if (car->speed_x < -1 && !(unsigned char)(car->state.all & (BIT(turns_left) | BIT(turns_right)
                    | BIT(mid_turn))))
                car->speed_x = -1;
            else if (car->speed_x > 1 && !(unsigned char)(car->state.all & (BIT(turns_left)
                    | BIT(turns_right) | BIT(mid_turn))))
                car->speed_x = 1;
        }
        layer_render(car, 1, 3);
        car->x += push_x;
        car->y += push_y;
        object_set_frame(car, HOST(car->frame));
        if (player.bottom >= car->bottom)
            object_hurt_player(car);
        object_set_frame(car, &stage_frames[debris_set + 3]);
        object_spawn_at(front_wheel, car, 0, dy, &stage_frames[debris_set + 14 + front_wheel->timer]);
        front_wheel->timer ^= 1;
        object_spawn_at(rear_wheel, car, 0, dy, &stage_frames[debris_set + 12 + rear_wheel->timer]);
        rear_wheel->timer ^= 1;
        object_spawn_at(rear_dark, car, 0, dy, &stage_frames[debris_set + 16]);
        object_spawn_at(front_dark, car, 0, dy, &stage_frames[debris_set + 17]);
    } else if (!car->state.b.wrecked) {
        object_set_frame(car, &stage_frames[debris_set + 4]);
        object_spawn_at(front_wheel, car, 0, 0, &stage_frames[debris_set + 14]);
        object_spawn_at(rear_wheel, car, 0, 0, &stage_frames[debris_set + 12]);
        object_spawn(car, OBJ_EXPLOSION);
        car->state.b.wrecked = 1;
        car->wreck_time = 0;
        piece->aim_x = 0;
        piece->aim_y = -10;
        object_spawn_at(piece, car, 0, 0, &stage_frames[debris_set + 25]);
        object_spawn(piece, OBJ_DEBRIS_TURNING);
        piece->aim_x = car->speed_x + 2;
        piece->aim_y = 0;
        object_spawn_at(piece, car, 0, 0, &stage_frames[debris_set + 26]);
        object_spawn(piece, OBJ_DEBRIS_TURNING);
        for (i = 0; i < 3; i++) {
            piece->aim_x = rand() % 17 - 8;
            piece->aim_y = -10;
            object_spawn_at(piece, car, 0, 0, &stage_frames[debris_set + 31]);
            object_spawn(piece, OBJ_DEBRIS_TURNING);
        }
    } else {
        car->wreck_time++;
        if (car->wreck_time > 11) {
            obj->type++;
            FLAGS_LOW(car) &= ~(F_SOLID | F_SHOOTABLE | F_ON_SCREEN);
            front_dark->flags.drawn = 0;
            rear_dark->flags.drawn = 0;
            front_wheel->flags.drawn = 0;
            rear_wheel->flags.drawn = 0;
        }
    }
}

/* the cannon's shot */
void enemy_04_shot(struct object *obj)
{
    if (object_despawn_off(obj, NOTHING) != 0) {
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
