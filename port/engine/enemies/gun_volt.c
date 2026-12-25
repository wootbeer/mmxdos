/* Made by tools/port_enemies.py from match/enemies/gun_volt.c: not to be edited. */
/* Gun Volt: a big robot on two legs. It bobs, crouches, opens its covers, fires twice, shuts
 * them and stands up. Type 0x67 stands before a wall, which slides open once it is destroyed. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch;
extern int shot_set;
extern int type_slots[];                /* objects in a group, by type */
extern struct anim_step gun_volt_script[];
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(unsigned short set, unsigned short band, unsigned short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
#include "gun_volt.h"
/* the body's state */
#define bobbing     s0                  /* five frames, a pixel down each */
#define crouching   s1                  /* the legs fold, the body comes down with them */
#define opening     s2                  /* the covers fold back, the launchers come up */
#define closing     s3                  /* the launchers go, the covers shut */
#define standing_up s4                  /* the legs stretch again */

/* a shot from the place at points[n]; a shell from any of its four */
#define FIRE(n, t) spawner.x = body->points[n]; spawner.y = body->points[n + 1]; \
    spawner.facing.all = 0x80; object_spawn(&spawner, t)
#define FIRE_ANY() \
    switch (rand() & 3) { \
    case 0: spawner.x = body->points[4]; spawner.y = body->points[5]; break; \
    case 1: spawner.x = body->points[6]; spawner.y = body->points[7]; break; \
    case 2: spawner.x = body->points[8]; spawner.y = body->points[9]; break; \
    case 3: spawner.x = body->points[10]; spawner.y = body->points[11]; break; \
    } \
    spawner.facing.all = 0x80; \
    object_spawn(&spawner, OBJ_GUN_VOLT_SHELL)

/* the group: its legs (obj too), its body, which is what is hit, the covers and the launchers behind them */
void enemy_1A_gun_volt(struct object *obj)
{
    struct object *legs, *body, *covers, *launchers;
    int i;

    legs = obj;
    body = &obj[1];
    covers = &obj[2];
    launchers = &obj[3];
    if (body->hits > 0 && object_despawn_off(body, obj) != 0) {
        obj->flags.in_use = 1;
        return;
    }
    if (!body->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(body, obj, scratch, &stage_frames[shot_set], 16);
            object_reset(legs, obj, scratch, &stage_frames[shot_set + 1], 0);
            object_reset(covers, obj, scratch, &stage_frames[shot_set + 6], 0);
            object_reset(launchers, obj, scratch, &stage_frames[shot_set + 10], 0);
            FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            legs->flags.drawn = 1;
            covers->flags.drawn = 1;
            body->weapon = 3;
            body->damage = 3;
        }
        return;
    }
    if (body->hits > 0) {
        if (body->state.b.bobbing) {
            body->x = legs->points[1];
            body->y = legs->points[3] + body->steps;
            object_set_frame(body, &stage_frames[shot_set]);
            object_spawn_at(covers, body, 0, 0, &stage_frames[shot_set + 6]);
            object_spawn_at(launchers, body, 0, 0, HOST(launchers->frame));
            body->steps++;
            if (body->steps > (short)4)
                body->state.b.bobbing = 0;
        } else if (body->state.b.crouching) {
            object_set_frame(legs, &stage_frames[shot_set + 1 + legs->steps++]);
            body->x = legs->points[1];
            body->y = legs->points[3];
            object_set_frame(body, HOST(body->frame));
            object_spawn_at(covers, body, 0, 0, &stage_frames[shot_set + 6]);
            object_spawn_at(launchers, body, 0, 0, HOST(launchers->frame));
            if (legs->steps > (short)4)
                body->state.b.crouching = 0;
        } else if (body->state.b.standing_up) {
            object_set_frame(legs, &stage_frames[shot_set + 1 + legs->steps--]);
            body->x = legs->points[1];
            body->y = legs->points[3];
            object_set_frame(body, HOST(body->frame));
            object_spawn_at(covers, body, 0, 0, &stage_frames[shot_set + 6]);
            object_spawn_at(launchers, body, 0, 0, HOST(launchers->frame));
            if (legs->steps < (short)0)
                body->state.b.standing_up = 0;
        } else if (body->state.b.opening) {
            if (covers->steps++ < (short)3)
                body->x--;
            else
                body->x++;
            covers->steps++;
            object_set_frame(body, HOST(body->frame));
            object_spawn_at(covers, body, 0, 0, &stage_frames[shot_set + 6 + (covers->steps >> 1)]);
            if (covers->steps < (short)6) {
                object_spawn_at(launchers, body, 0, 0, &stage_frames[shot_set + 10 + (covers->steps >> 1)]);
                launchers->flags.drawn = 1;
            } else
                object_spawn_at(launchers, body, 0, 0, &stage_frames[shot_set + 12]);
            if (covers->steps > (short)5)
                body->state.b.opening = 0;
        } else if (body->state.b.closing) {
            object_set_frame(covers, &stage_frames[shot_set + 6 + covers->steps--]);
            if (covers->steps < (short)0)
                body->state.b.closing = 0;
            if (launchers->steps >= (short)0)
                object_set_frame(launchers, &stage_frames[shot_set + 10 + launchers->steps--]);
            else
                launchers->flags.drawn = 0;
        } else {
            anim_run(gun_volt_script, obj);
            switch (anim_cmd) {
            case 1:                     /* bobs, timer times */
                if (legs->timer--) {
                    body->steps = 0;
                    body->state.b.bobbing = 1;
                } else
                    obj->anim_step++;
                break;
            case 2:                     /* crouches */
                body->state.b.crouching = 1;
                legs->steps = 0;
                break;
            case 5:                     /* stands up */
                body->state.b.standing_up = 1;
                legs->steps = 4;
                break;
            case 3:                     /* opens the covers */
                body->state.b.opening = 1;
                covers->steps = 0;
                launchers->steps = 0;
                object_spawn(body, OBJ_GUN_VOLT_FLASH);
                break;
            case 4:                     /* shuts them */
                body->state.b.closing = 1;
                covers->steps = 3;
                launchers->steps = 2;
                break;
            case 6:                     /* a shell, or two shots along the floor and no more */
                if ((unsigned char)(rand() & 1)) {
                    FIRE_ANY();
                } else {
                    FIRE(6, OBJ_GUN_VOLT_FLOOR_SHOT);
                    FIRE(10, OBJ_GUN_VOLT_FLOOR_SHOT);
                    anim_goto(gun_volt_script, obj, 0x8001); /* the end of the kick, then shuts */
                }
                body->timer = 0;
                break;
            case 7:                     /* a second shell */
                FIRE_ANY();
                body->timer = 0;
                break;
            case 8:                     /* kicks back from the shot */
                if (body->timer < (short)3)
                    body->x++;
                else
                    body->x--;
                object_set_frame(body, HOST(body->frame));
                object_spawn_at(covers, body, 0, 0, HOST(covers->frame));
                body->timer++;
                if (body->timer > (short)5) {
                    object_spawn_at(launchers, body, 0, 0, &stage_frames[shot_set + 12]);
                    obj->anim_step++;
                } else
                    object_spawn_at(launchers, body, 0, 0, &stage_frames[shot_set + 10]);
                break;
            }
        }
        object_hurt_player(body);
    } else if (obj->type == 0x1A) {
        object_spawn(body, OBJ_EXPLOSION);
        drop_random_item(body);
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
    } else {
        if (body->flags.drawn) {        /* the first frame: the wall starts to open at its middle */
            object_spawn(body, OBJ_EXPLOSION);
            drop_random_item(body);
            for (i = 0; i < type_slots[obj->type]; i++) {
                FLAGS(&obj[i]) = 0;
                obj[i].state.all = 0;
            }
            obj->flags.in_use = 1;
            obj->left = obj->spawn_x - 16;
            obj->right = obj->spawn_x;
            obj->points[0] = obj->range_left + 232;
            obj->points[1] = obj->range_left + 248;
            obj->top = obj->spawn_y - 96;
            obj->aim_x = 1;
            obj->steps = 0;
            body->flags.on_screen = 1;
            spawner.x = obj->left + 8;
            spawner.y = obj->top;
            spawner.facing.all = 0;
            object_spawn(&spawner, OBJ_GUN_VOLT_WALL);
        }
        obj->steps++;
        if (!(unsigned char)(obj->steps & 3)) {
            map_copy_area(obj->points[0], obj->check_top, obj->aim_x, 6, obj->left, obj->top, 1);
            map_copy_area(obj->points[1], obj->check_top, obj->aim_x, 6, obj->right, obj->top, 1);
            map_copy_area(obj->points[0], obj->check_top, obj->aim_x, 6, obj->left, obj->top, 2);
            map_copy_area(obj->points[1], obj->check_top, obj->aim_x, 6, obj->right, obj->top, 2);
            if ((obj->steps >> 2) < 2) {
                obj->left -= 32;
                obj->right += 16;
                obj->points[0] -= 32;
                obj->points[1] += 16;
                obj->aim_x = 2;
            } else if ((obj->steps >> 2) < 7) {
                obj->left -= 32;
                obj->right += 32;
                obj->points[0] -= 32;
                obj->points[1] += 32;
            } else if ((obj->steps >> 2) < 8) {
                obj->left -= 48;
                obj->right += 32;
                obj->points[0] -= 48;
                obj->points[1] += 32;
                obj->aim_x = 3;
            } else {
                FLAGS(obj) = 0;
                FLAGS(body) = 0;
            }
            if (obj->flags.in_use) {
                spawner.x = obj->left + 8;
                spawner.y = obj->top;
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_GUN_VOLT_WALL);
                spawner.x = obj->right + 8;
                spawner.y = obj->top;
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_GUN_VOLT_WALL);
            }
        } else if ((unsigned short)(obj->steps & 3) == (unsigned short)1)
            sound_play(SND_BREAK);
    }
}
