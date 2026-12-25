/* Made by tools/port_enemies.py from match/enemies/crag_man.c: not to be edited. */
/* Crag Man: a stone man: falls as a rock, then stands up, catches rocks and throws them at X. The Tombot's
 * drawing routine (tombot.c) comes first. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int dragonfly_set, rock_set, scratch;
extern char crag_man_script[];
extern unsigned short land_hit;
extern void drop_random_item(struct object *obj);
extern void crag_man_piece(int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "crag_man.h"

/* his state */
#define cracked         s0              /* would break as it lands; never set but there */
#define unfolded        s1              /* on his feet: he falls if the floor goes */

/* the Tombot's five parts, each at its place: its wings (this object and wings_2), body, booster and the
 * booster's flame */
void tombot_draw(struct object *obj)
{
    struct object *body;
    struct object *wings_2;
    struct object *booster;
    struct object *flame;

    body = &obj[1];
    wings_2 = &obj[2];
    booster = &obj[3];
    flame = &obj[4];
    object_set_frame(body, HOST(body->frame));
    obj->x = body->x;
    obj->y = body->y;
    obj->facing.all = body->facing.all;
    object_set_frame(obj, HOST(obj->frame));
    wings_2->x = body->x;
    wings_2->y = body->y;
    wings_2->facing.all = body->facing.all;
    object_set_frame(wings_2, HOST(wings_2->frame));
    object_set_frame(booster, &stage_frames[dragonfly_set + 3]);
    flame->x = booster->x;
    flame->y = booster->y;
    flame->facing.all = booster->facing.all;
    object_set_frame(flame, &stage_frames[dragonfly_set + 4 + (body->timer >> 2) % 3]);
}

/* throws a piece: speed x, y, frame */
void crag_man_piece(int dx, int dy, struct frame *frame)
{
    KEEP(spawner.frame, frame);
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
}

/* a stone man: falls as a rock, then stands up */
void enemy_35_crag_man(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            *((unsigned char *)(&obj->spawn_x)) &= 0xF0;
            object_reset(me, obj, 53, &stage_frames[rock_set], 8);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->weapon = 0;
            me->damage = 2;
            me->speed_x = 0;
            me->speed_y = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->x > player.x)
            me->facing.all = 0x80;
        else
            me->facing.all = 0;
        anim_run(crag_man_script, obj);
        switch (anim_cmd) {
        case 1:                         /* falls as a rock, till he lands */
            land_hit = layer_render(me, 1, 1);
            me->y += push_y;
            if (me->state.b.cracked)
                object_set_frame(me, &stage_frames[rock_set + 1]);
            else
                object_set_frame(me, &stage_frames[rock_set]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                if (me->state.b.cracked) {
                    me->state.b.cracked = 1;
                    me->speed_y = -4;
                    spawner.x = me->x;
                    spawner.y = me->y;
                    spawner.facing.all = 0;
                    crag_man_piece(-5, -6, &stage_frames[rock_set + 11]);
                    crag_man_piece(-4, -7, &stage_frames[rock_set + 12]);
                    crag_man_piece(-1, -6, &stage_frames[rock_set + 13]);
                    crag_man_piece(2, -6, &stage_frames[rock_set + 14]);
                    crag_man_piece(4, -4, &stage_frames[rock_set + 15]);
                    crag_man_piece(6, -5, &stage_frames[rock_set + 16]);
                    spawner.facing.all = me->facing.all;
                    spawner.y = me->bottom - 12;
                    if (me->facing.b.left) {
                        spawner.x = me->left + 12;
                        crag_man_piece(-4, -8, &stage_frames[rock_set + 21]);
                    } else {
                        spawner.x = me->right - 12;
                        crag_man_piece(4, -8, &stage_frames[rock_set + 21]);
                    }
                } else {
                    obj->anim_step++;
                }
            }
            break;
        case 2:                         /* he is on his feet */
            me->state.b.unfolded = 1;
            me->weapon = 3;
            break;
        case 3:                         /* a rock drops to him from above */
            me->aim_x = me->x;
            me->aim_y = me->top - 0x9E;
            object_spawn(me, OBJ_CRAG_MAN_ROCK);
            break;
        case 4:                         /* throws it at X */
            spawner.x = me->points[4];
            spawner.y = me->points[5];
            spawner.facing.all = me->facing.all;
            object_spawn(&spawner, OBJ_CRAG_MAN_ROCK_THROWN);
            break;
        }
        if (me->state.b.unfolded) {
            land_hit = layer_render(me, 1, 1);
            me->y += push_y;
        }
        object_set_frame(me, HOST(me->frame));
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(obj);
        spawner.x = me->x;
        spawner.y = me->y;
        spawner.facing.all = 0;
        crag_man_piece(-5, -6, &stage_frames[rock_set + 11]);
        crag_man_piece(-4, -7, &stage_frames[rock_set + 12]);
        crag_man_piece(-1, -6, &stage_frames[rock_set + 13]);
        crag_man_piece(2, -6, &stage_frames[rock_set + 14]);
        crag_man_piece(4, -4, &stage_frames[rock_set + 15]);
        crag_man_piece(6, -5, &stage_frames[rock_set + 16]);
        object_spawn(me, OBJ_EXPLOSION);
        spawner.facing.all = me->facing.all;
        if (me->facing.b.left) {
            crag_man_piece(-4, -10, &stage_frames[rock_set + 19]);
            crag_man_piece(2, -8, &stage_frames[rock_set + 20]);
        } else {
            crag_man_piece(4, -10, &stage_frames[rock_set + 19]);
            crag_man_piece(-2, -8, &stage_frames[rock_set + 20]);
        }
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
