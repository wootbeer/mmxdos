/* Gun Volt: the wall's cannon behind a hatch, and the wall it opens. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch;
extern int shot_set;
extern int type_slots[];                /* objects in a group, by type */
extern struct anim_step gun_volt_script[];
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(unsigned short band, unsigned short count, unsigned short set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
#define FIRE(n, t) spawner.x = body->boxes[n]; spawner.y = body->boxes[n + 1]; spawner.facing.all = 0x80; object_spawn(&spawner, t)
#define FIRE_ANY() \
    switch (rand() & 3) { \
    case 0: spawner.x = body->boxes[4]; spawner.y = body->boxes[5]; break; \
    case 1: spawner.x = body->boxes[6]; spawner.y = body->boxes[7]; break; \
    case 2: spawner.x = body->boxes[8]; spawner.y = body->boxes[9]; break; \
    case 3: spawner.x = body->boxes[10]; spawner.y = body->boxes[11]; break; \
    } \
    spawner.facing.all = 0x80; \
    object_spawn(&spawner, OBJ_GUN_VOLT_SHELL)

/* the hatch opens, the cannon rises and fires a shell or two bombs, as its script says; type 0x55's wall slides open when it's beaten */
void enemy_1A_gun_volt(struct object *obj)
{
    struct object *me, *body, *barrel, *recoil;
    int i;

    me = obj;
    body = &obj[1];
    barrel = &obj[2];
    recoil = &obj[3];
    if (body->hits > 0 && object_despawn_off(body, obj) != 0) {
        obj->flags.in_use = 1;
        return;
    }
    if (!body->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(body, obj, scratch, &stage_frames[shot_set], 16);
            object_reset(me, obj, scratch, &stage_frames[shot_set + 1], 0);
            object_reset(barrel, obj, scratch, &stage_frames[shot_set + 6], 0);
            object_reset(recoil, obj, scratch, &stage_frames[shot_set + 10], 0);
            FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->flags.drawn = 1;
            barrel->flags.drawn = 1;
            body->weapon = 3;
            body->damage = 3;
        }
        return;
    }
    if (body->hits > 0) {
        if (body->state.b.s0) {
            body->x = me->boxes[1];
            body->y = me->boxes[3] + body->steps;
            object_set_frame(body, &stage_frames[shot_set]);
            object_spawn_at(barrel, body, 0, 0, &stage_frames[shot_set + 6]);
            object_spawn_at(recoil, body, 0, 0, recoil->frame);
            body->steps++;
            if (body->steps > (short)4)
                body->state.b.s0 = 0;
        } else if (body->state.b.s1) {
            object_set_frame(me, &stage_frames[shot_set + 1 + me->steps++]);
            body->x = me->boxes[1];
            body->y = me->boxes[3];
            object_set_frame(body, body->frame);
            object_spawn_at(barrel, body, 0, 0, &stage_frames[shot_set + 6]);
            object_spawn_at(recoil, body, 0, 0, recoil->frame);
            if (me->steps > (short)4)
                body->state.b.s1 = 0;
        } else if (body->state.b.s4) {
            object_set_frame(me, &stage_frames[shot_set + 1 + me->steps--]);
            body->x = me->boxes[1];
            body->y = me->boxes[3];
            object_set_frame(body, body->frame);
            object_spawn_at(barrel, body, 0, 0, &stage_frames[shot_set + 6]);
            object_spawn_at(recoil, body, 0, 0, recoil->frame);
            if (me->steps < (short)0)
                body->state.b.s4 = 0;
        } else if (body->state.b.s2) {
            if (barrel->steps++ < (short)3)
                body->x--;
            else
                body->x++;
            barrel->steps++;
            object_set_frame(body, body->frame);
            object_spawn_at(barrel, body, 0, 0, &stage_frames[shot_set + 6 + (barrel->steps >> 1)]);
            if (barrel->steps < (short)6) {
                object_spawn_at(recoil, body, 0, 0, &stage_frames[shot_set + 10 + (barrel->steps >> 1)]);
                recoil->flags.drawn = 1;
            } else
                object_spawn_at(recoil, body, 0, 0, &stage_frames[shot_set + 12]);
            if (barrel->steps > (short)5)
                body->state.b.s2 = 0;
        } else if (body->state.b.s3) {
            object_set_frame(barrel, &stage_frames[shot_set + 6 + barrel->steps--]);
            if (barrel->steps < (short)0)
                body->state.b.s3 = 0;
            if (recoil->steps >= (short)0)
                object_set_frame(recoil, &stage_frames[shot_set + 10 + recoil->steps--]);
            else
                recoil->flags.drawn = 0;
        } else {
            anim_run(gun_volt_script, obj);
            switch (anim_cmd) {
            case 1:
                if (me->timer--) {
                    body->steps = 0;
                    body->state.b.s0 = 1;
                } else
                    obj->anim_step++;
                break;
            case 2:
                body->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 5:
                body->state.b.s4 = 1;
                me->steps = 4;
                break;
            case 3:
                body->state.b.s2 = 1;
                barrel->steps = 0;
                recoil->steps = 0;
                object_spawn(body, OBJ_GUN_VOLT_FLASH);
                break;
            case 4:
                body->state.b.s3 = 1;
                barrel->steps = 3;
                recoil->steps = 2;
                break;
            case 6:
                if ((unsigned char)(rand() & 1)) {
                    FIRE_ANY();
                } else {
                    FIRE(6, 17);
                    FIRE(10, 17);
                    anim_goto(gun_volt_script, obj, 0x8001);
                }
                body->timer = 0;
                break;
            case 7:
                FIRE_ANY();
                body->timer = 0;
                break;
            case 8:
                if (body->timer < (short)3)
                    body->x++;
                else
                    body->x--;
                object_set_frame(body, body->frame);
                object_spawn_at(barrel, body, 0, 0, barrel->frame);
                body->timer++;
                if (body->timer > (short)5) {
                    object_spawn_at(recoil, body, 0, 0, &stage_frames[shot_set + 12]);
                    obj->anim_step++;
                } else
                    object_spawn_at(recoil, body, 0, 0, &stage_frames[shot_set + 10]);
                break;
            }
        }
        object_hurt_player(body);
    } else if (obj->type == 26) {
        object_spawn(body, OBJ_EXPLOSION);
        drop_random_item(body);
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
    } else {
        if (body->flags.drawn) {
            object_spawn(body, OBJ_EXPLOSION);
            drop_random_item(body);
            for (i = 0; i < type_slots[obj->type]; i++) {
                FLAGS(&obj[i]) = 0;
                obj[i].state.all = 0;
            }
            obj->flags.in_use = 1;
            obj->left = obj->spawn_x - 16;
            obj->right = obj->spawn_x;
            obj->boxes[0] = obj->range_left + 232;
            obj->boxes[1] = obj->range_left + 248;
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
            map_copy_area(obj->boxes[0], obj->check_top, obj->aim_x, 6, obj->left, obj->top, 1);
            map_copy_area(obj->boxes[1], obj->check_top, obj->aim_x, 6, obj->right, obj->top, 1);
            map_copy_area(obj->boxes[0], obj->check_top, obj->aim_x, 6, obj->left, obj->top, 2);
            map_copy_area(obj->boxes[1], obj->check_top, obj->aim_x, 6, obj->right, obj->top, 2);
            if ((obj->steps >> 2) < 2) {
                obj->left -= 32;
                obj->right += 16;
                obj->boxes[0] -= 32;
                obj->boxes[1] += 16;
                obj->aim_x = 2;
            } else if ((obj->steps >> 2) < 7) {
                obj->left -= 32;
                obj->right += 32;
                obj->boxes[0] -= 32;
                obj->boxes[1] += 32;
            } else if ((obj->steps >> 2) < 8) {
                obj->left -= 48;
                obj->right += 32;
                obj->boxes[0] -= 48;
                obj->boxes[1] += 32;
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
