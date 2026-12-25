/* Made by tools/port_enemies.py from match/enemies/tombot.c: not to be edited. */
/* Tombot: a dragonfly, of five objects. It rises, flies forward, drops the rocket it came with, then goes
 * after X; out of its box it leaves, upwards. The snow shelter lets some out too. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int scratch, dragonfly_set, tombot_wings[];
extern char tombot_script[];
extern short spawn_in_view(struct object *spot);
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern int tombot_draw(struct object *p0);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, short speed);
extern void object_step(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_despawn_off(struct object *obj, struct object *group);
extern short object_hurt_player(struct object *obj);
extern void drop_random_item(struct object *obj);
#include "tombot.h"

/* the body's state */
#define rising         s0               /* 12 frames */
#define advancing      s1               /* 24 frames, the way it faces, a little up */
#define chasing        s2               /* flies at X, aiming again every 32 frames */
#define leaving        s4               /* up, off the screen */
/* the first object's */
#define let_out        s15              /* by the snow shelter: it doesn't rise first, isn't put back */

/* the dragonfly: the first object is a pair of its wings, the second its body */
void enemy_2A_tombot(struct object *obj)
{
    struct object *wings_2;
    long j;
    struct object *me;
    struct object *flame;               /* of the rocket */
    short from_shelter;
    struct object *rocket;              /* drops off once it has gone forward */
    long n;
    struct object *body;

    me = obj;
    body = &obj[1];
    wings_2 = &me[2];
    rocket = &me[3];
    flame = &me[4];
    if (object_despawn_off(body, NOTHING) != (unsigned short)0) {
        from_shelter = AS_INT(obj->state.all) & BIT(let_out);
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&obj[n]) = 0;
            obj[n].state.all = 0;
        }
        if (from_shelter == (unsigned short)0)
            obj->flags.in_use = 1;
        return;
    } else {
        if (!body->flags.on_screen) {
            if (obj->state.b.let_out || spawn_in_view(obj) != (unsigned short)0) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                object_reset(body, obj, 42, &stage_frames[dragonfly_set], 2);
                FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                body->state.all = 0;
                if (obj->state.b.let_out)
                    body->facing.all = obj->spawn_facing;
                else if (player.x >= obj->spawn_x)
                    body->facing.all = 0;
                else
                    body->facing.all = 0x80;
                body->weapon = 1;
                body->damage = 2;
                FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
                KEEP(me->frame, &stage_frames[7 + dragonfly_set]);
                FLAGS_LOW(wings_2) |= F_DRAWN | F_ON_SCREEN;
                KEEP(wings_2->frame, &stage_frames[10 + dragonfly_set]);
                *((unsigned char *)(((char *)(&rocket->flags)) + 1)) = 0;
                FLAGS_LOW(rocket) &= F_IN_USE;
                FLAGS_LOW(rocket) |= F_DRAWN | F_ON_SCREEN;
                rocket->x = body->x;
                rocket->y = body->y;
                rocket->facing.all = body->facing.all;
                rocket->speed_x = 0;
                rocket->speed_y = 0;
                FLAGS_LOW(flame) |= F_DRAWN | F_ON_SCREEN;
                tombot_draw(obj);
                if (obj->state.b.let_out)
                    obj->anim_step = 1;
                else
                    obj->anim_step = 0;
            }
        } else if ((short)0 < body->hits) {
            if (body->state.b.leaving) {
                body->y -= 4;
                KEEP(body->frame, &stage_frames[dragonfly_set]);
                KEEP(obj->frame, &stage_frames[dragonfly_set + 7 + tombot_wings[3 & body->timer >> 1]]);
                KEEP(wings_2->frame, &stage_frames[10 + dragonfly_set + tombot_wings[body->timer >> 1 & 3]]);
            } else if (body->state.b.rising) {
                body->y -= 3;
                rocket->y = body->y;
                KEEP(body->frame, &stage_frames[dragonfly_set]);
                KEEP(me->frame, &stage_frames[7 + dragonfly_set]);
                KEEP(wings_2->frame, &stage_frames[dragonfly_set + 10]);
                body->timer++;
                if (body->timer >= (short)12) {
                    body->state.b.rising = 0;
                    obj->anim_step++;
                }
            } else if (body->state.b.advancing) {
                if (body->facing.b.left)
                    n = -3;
                else
                    n = 3;
                body->x += n;
                rocket->x = body->x;
                body->y--;
                rocket->y = body->y;
                KEEP(body->frame, &stage_frames[dragonfly_set]);
                KEEP(me->frame, &stage_frames[7 + dragonfly_set]);
                KEEP(wings_2->frame, &stage_frames[dragonfly_set + 10]);
                body->timer++;
                if ((short)24 <= body->timer) {
                    FLAGS(flame) = 0;
                    rocket->speed_x = n;
                    rocket->speed_y = 0;
                    body->state.b.advancing = 0;
                    body->flags.list_3 = 1;
                    me->flags.list_3 = 1;
                    wings_2->flags.list_3 = 1;
                    rocket->flags.list_3 = 1;
                    obj->anim_step++;
                }
            } else if (body->state.b.chasing) {
                if (!body->timer) {
                    object_aim_at(body, player.x, player.y, 2);
                    if (body->x < player.x)
                        body->facing.all = 0;
                    else
                        body->facing.all = 0x80;
                }
                body->x += body->aim_x;
                body->y += body->aim_y;
                object_step(body);
                KEEP(body->frame, &stage_frames[dragonfly_set]);
                KEEP(me->frame, &stage_frames[dragonfly_set + 7 + tombot_wings[3 & body->timer >> 1]]);
                KEEP(wings_2->frame, &stage_frames[dragonfly_set + 10 + tombot_wings[body->timer >> 1 & 3]]);
                body->timer++;
                if (body->timer >= (short)32)
                    body->timer = 0;
                if (body->x >= obj->range_left && body->x <= obj->range_right) {
                    if (body->y < obj->check_top || body->y > obj->check_bottom) {
                        body->state.b.chasing = 0;
                        anim_goto(tombot_script, obj, 0x8001);
                    }
                } else {
                    body->state.b.chasing = 0;
                    anim_goto(tombot_script, obj, 0x8001);
                }
            } else {
                anim_run(tombot_script, obj);
                switch (anim_cmd) {
                case 1:                 /* rises */
                    body->state.b.rising = 1;
                    body->timer = 0;
                    break;
                case 2:                 /* flies forward */
                    body->state.b.advancing = 1;
                    body->timer = 0;
                    break;
                case 3:                 /* goes after X */
                    body->state.b.chasing = 1;
                    body->timer = 0;
                    break;
                case 4:                 /* leaves */
                    body->state.b.leaving = 1;
                    body->timer = 0;
                    break;
                }
            }
            if (!((BIT(rising) | BIT(advancing)) & AS_INT(body->state))) {
                if (rocket->flags.drawn) {
                    rocket->x += rocket->speed_x;
                    rocket->speed_y++;
                    if (rocket->speed_y > (unsigned short)12)
                        rocket->speed_y = 12;
                    rocket->y += rocket->speed_y;
                    if (object_despawn_off(rocket, NOTHING) != (unsigned short)0)
                        FLAGS(rocket) = 0;
                }
            }
            tombot_draw(obj);
            object_hurt_player(body);
        } else {
            object_spawn(body, OBJ_EXPLOSION);
            drop_random_item(body);
            from_shelter = BIT(let_out) & obj->state.all;
            for (j = 0; j < type_slots[obj->type]; j++) {
                FLAGS(&obj[j]) = 0;
                obj[j].state.all = 0;
            }
            switch (from_shelter) {
            case 0:
                obj->flags.in_use = 1;
                break;
            }
        }
        return;
    }
}
