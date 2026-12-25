/* Made by tools/port_enemies.py from match/enemies/flammingle.c: not to be edited. */
/* Flammingle: a bird on long legs. It looks about, blinks and bows; with X near it throws its crest, a
 * round saw, at him, and swings its neck round for it; if that hits X, it swings twice more. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short anim_args;        /* anim_run's command's arguments (words) */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char flammingle_script[];
extern int tori_set, scratch;
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern int abs_();
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern short object_hurt_player(struct object *obj);
extern short spawn_in_view(struct object *spot);
extern void object_step(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "flammingle.h"

/* the body's state */
#define waiting       s0                /* steps frames, or till X comes near */
#define looking_back  s1                /* turns its head */
#define looking_ahead s2                /* and back */
#define blinking      s3
#define bowing        s4
#define rising        s5                /* from the bow */
#define swinging      s6                /* its neck all the way round */
#define saw_hit       s12               /* the saw has hit X: next it swings twice */
/* the crest's */
#define flying        s12               /* thrown */

/* its first object is the head and neck, the second the legs */
void enemy_1B_flammingle(struct object *obj)
{
    struct object *me;                  /* the head */
    long x;                             /* where the saw is aimed */
    long y;
    long n;
    struct object *body;                /* and legs: what is hit */
    struct object *crest;               /* a saw once thrown; else the eyes as they blink */

    me = obj;
    body = &obj[1];
    crest = &obj[2];
    if (object_despawn_off(body, obj) != 0) {
        me->flags.in_use = 1;
        return;
    }
    if (!body->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(body, obj, 27, &stage_frames[tori_set], 8);
            object_reset(me, obj, 27, &stage_frames[tori_set + 1], 0);
            FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            body->state.all = 0;
            me->flags.drawn = 1;
            me->state.all = 0;
            FLAGS(crest) = 0;
            crest->state.all = 0;
            body->weapon = 3;
            body->damage = 3;
            obj->anim_step = 0;
        }
    } else if (body->hits > (short)0) {
        if (body->state.b.waiting) {
            if ((!crest->state.b.flying) && player.y <= body->bottom && player.x >= obj->range_left
                    && player.x <= obj->range_right) {
                body->state.b.waiting = 0;
                anim_goto(flammingle_script, obj, 0x8001); /* throws */
            } else {
                body->steps--;
                if (body->steps <= (short)0) {
                    body->state.b.waiting = 0;
                    obj->anim_step++;
                }
            }
        } else if (body->state.b.looking_back) {
            object_set_frame(me, &stage_frames[tori_set + 4 + (me->steps++)]);
            if (me->steps > (short)2)
                body->state.b.looking_back = 0;
        } else if (body->state.b.looking_ahead) {
            me->steps--;
            if (me->steps < (short)0) {
                body->state.b.looking_ahead = 0;
                object_set_frame(me, &stage_frames[tori_set + 1]);
            } else {
                object_set_frame(me, &stage_frames[tori_set + 4 + me->steps]);
            }
        } else if (body->state.b.blinking) {
            if (crest->state.b.flying || (!crest->flags.drawn)) {
                crest->flags.drawn = 1;
                crest->state.b.flying = 0;
                crest->x = me->x;
                crest->y = me->y;
                crest->facing.all = me->facing.all;
            }
            if ((unsigned short)(((unsigned short)crest->steps) & 4))
                n = 3 - (crest->steps & 3) >> 1;
            else
                n = (crest->steps & 3) >> 1;
            object_set_frame(crest, &stage_frames[tori_set + 7 + n]);
            crest->steps++;
            if (crest->steps > (short)7) {
                body->state.b.blinking = 0;
                crest->flags.drawn = 0;
            }
        } else if (body->state.b.bowing) {
            object_set_frame(me, &stage_frames[tori_set + 1 + me->steps]);
            me->steps++;
            if (me->steps > (short)2)
                body->state.b.bowing = 0;
        } else if (body->state.b.rising) {
            object_set_frame(me, &stage_frames[tori_set + 1 + me->steps]);
            me->steps--;
            if (me->steps < (short)0)
                body->state.b.rising = 0;
        } else if (body->state.b.swinging) {
            body->steps++;
            if (body->steps > (short)15) {
                object_set_frame(body, &stage_frames[tori_set]);
                object_set_frame(me, &stage_frames[tori_set + 1]);
                body->state.b.swinging = 0;
                me->flags.drawn = 1;
            } else {
                object_set_frame(body, &stage_frames[tori_set + 10 + (body->steps >> 1)]);
            }
        } else if (body->state.b.saw_hit) {
            anim_goto(flammingle_script, obj, 0x8002); /* swings twice */
            object_set_frame(body, &stage_frames[tori_set]);
            object_set_frame(me, &stage_frames[tori_set + 1]);
            body->state.b.saw_hit = 0;
            me->flags.drawn = 1;
        } else {
            anim_run(flammingle_script, obj);
            switch (anim_cmd) {
            case 1:                     /* waits */
                body->state.b.waiting = 1;
                body->steps = anim_args;
                break;
            case 2:                     /* looks back */
                body->state.b.looking_back = 1;
                me->steps = 0;
                break;
            case 3:                     /* looks ahead */
                body->state.b.looking_ahead = 1;
                me->steps = 2;
                break;
            case 4:                     /* blinks */
                body->state.b.blinking = 1;
                crest->steps = 0;
                break;
            case 5:                     /* bows */
                body->state.b.bowing = 1;
                me->steps = 0;
                break;
            case 6:                     /* rises */
                body->state.b.rising = 1;
                me->steps = 2;
                break;
            case 7:                     /* opens its beak */
                object_set_frame(me, &stage_frames[tori_set + 9]);
                break;
            case 8:                     /* throws its crest, not too steeply */
                me->flags.drawn = 0;
                FLAGS_LOW(crest) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                crest->state.b.flying = 1;
                crest->weapon = 3;
                crest->hits = 4;
                crest->damage = 2;
                crest->x = body->points[4];
                crest->y = body->points[5];
                crest->facing.all = body->facing.all;
                object_set_frame(crest, &stage_frames[tori_set + 18]);
                if (abs_(player.x - crest->x) < abs_(player.y - crest->y) * 2) {
                    x = (player.x < crest->x) ? (-4) : (4);
                    y = (player.y < crest->y) ? (-2) : (2);
                    x += crest->x;
                    y += crest->y;
                } else {
                    x = player.x;
                    y = player.y;
                }
                object_aim_at(crest, x, y, 4);
                crest->steps = 0;
                body->state.b.swinging = 1;
                body->steps = 0;
                break;
            case 9:                     /* swings its neck, without */
                me->flags.drawn = 0;
                body->state.b.swinging = 1;
                body->steps = 0;
                break;
            }
        }
        object_hurt_player(body);
    } else {
        drop_random_item(body);
        object_spawn(body, OBJ_EXPLOSION);
        body->y = body->bottom - 12;
        object_spawn(body, OBJ_EXPLOSION);
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&me[n]) = 0;
            me[n].state.all = 0;
        }
        obj->flags.in_use = 1;
    }
    if (crest->state.b.flying) {
        if (crest->hits <= (short)0 || object_despawn_off(crest, NOTHING) != 0) {
            FLAGS(crest) = 0;
            crest->state.b.flying = 0;
        } else {
            crest->x += crest->aim_x;
            crest->y += crest->aim_y;
            object_step(crest);
            object_set_frame(crest, &stage_frames[tori_set + 18 + (crest->steps >> 1)]);
            crest->steps++;
            if (crest->steps > (short)5)
                crest->steps = 0;
            if (object_hurt_player(crest) != 0)
                body->state.b.saw_hit = 1;
        }
    }
}
