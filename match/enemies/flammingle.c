/* Flammingle: a bird on one leg. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short anim_args;        /* anim_run's command's arguments (words) */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char flammingle_script[];
extern int tori_set, scratch;
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int band, int count, short set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern int abs_();
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern short object_hurt_player(struct object *obj);
extern short spawn_in_view(struct object *spot);
extern void object_step(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a bird on one leg */
void enemy_1B_flammingle(struct object *obj)
{
    struct object *me;
    long x;
    long y;
    long n;
    struct object *part1;
    struct object *part2;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    if (object_despawn_off(part1, obj) != 0) {
        me->flags.in_use = 1;
        return;
    }
    if (!part1->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(part1, obj, 27, &stage_frames[tori_set], 8);
            object_reset(me, obj, 27, &stage_frames[tori_set + 1], 0);
            FLAGS_LOW(part1) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            part1->state.all = 0;
            me->flags.drawn = 1;
            me->state.all = 0;
            FLAGS(part2) = 0;
            part2->state.all = 0;
            part1->weapon = 3;
            part1->damage = 3;
            obj->anim_step = 0;
        }
    } else if (part1->hits > (short)0) {
        if (part1->state.b.s0) {
            if ((!part2->state.b.s12) && player.y <= part1->bottom && player.x >= obj->range_left
                    && player.x <= obj->range_right) {
                part1->state.b.s0 = 0;
                anim_goto(flammingle_script, obj, 0x8001);
            } else {
                part1->steps--;
                if (part1->steps <= (short)0) {
                    part1->state.b.s0 = 0;
                    obj->anim_step++;
                }
            }
        } else if (part1->state.b.s1) {
            object_set_frame(me, &stage_frames[tori_set + 4 + (me->steps++)]);
            if (me->steps > (short)2)
                part1->state.b.s1 = 0;
        } else if (part1->state.b.s2) {
            me->steps--;
            if (me->steps < (short)0) {
                part1->state.b.s2 = 0;
                object_set_frame(me, &stage_frames[tori_set + 1]);
            } else {
                object_set_frame(me, &stage_frames[tori_set + 4 + me->steps]);
            }
        } else if (part1->state.b.s3) {
            if (part2->state.b.s12 || (!part2->flags.drawn)) {
                part2->flags.drawn = 1;
                part2->state.b.s12 = 0;
                part2->x = me->x;
                part2->y = me->y;
                part2->facing.all = me->facing.all;
            }
            if ((unsigned short)(((unsigned short)part2->steps) & 4))
                n = 3 - (part2->steps & 3) >> 1;
            else
                n = (part2->steps & 3) >> 1;
            object_set_frame(part2, &stage_frames[tori_set + 7 + n]);
            part2->steps++;
            if (part2->steps > (short)7) {
                part1->state.b.s3 = 0;
                part2->flags.drawn = 0;
            }
        } else if (part1->state.b.s4) {
            object_set_frame(me, &stage_frames[tori_set + 1 + me->steps]);
            me->steps++;
            if (me->steps > (short)2)
                part1->state.b.s4 = 0;
        } else if (part1->state.b.s5) {
            object_set_frame(me, &stage_frames[tori_set + 1 + me->steps]);
            me->steps--;
            if (me->steps < (short)0)
                part1->state.b.s5 = 0;
        } else if (part1->state.b.s6) {
            part1->steps++;
            if (part1->steps > (short)15) {
                object_set_frame(part1, &stage_frames[tori_set]);
                object_set_frame(me, &stage_frames[tori_set + 1]);
                part1->state.b.s6 = 0;
                me->flags.drawn = 1;
            } else {
                object_set_frame(part1, &stage_frames[tori_set + 10 + (part1->steps >> 1)]);
            }
        } else if (part1->state.b.s12) {
            anim_goto(flammingle_script, obj, 0x8002);
            object_set_frame(part1, &stage_frames[tori_set]);
            object_set_frame(me, &stage_frames[tori_set + 1]);
            part1->state.b.s12 = 0;
            me->flags.drawn = 1;
        } else {
            anim_run(flammingle_script, obj);
            switch (anim_cmd) {
            case 1:
                part1->state.b.s0 = 1;
                part1->steps = anim_args;
                break;
            case 2:
                part1->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 3:
                part1->state.b.s2 = 1;
                me->steps = 2;
                break;
            case 4:
                part1->state.b.s3 = 1;
                part2->steps = 0;
                break;
            case 5:
                part1->state.b.s4 = 1;
                me->steps = 0;
                break;
            case 6:
                part1->state.b.s5 = 1;
                me->steps = 2;
                break;
            case 7:
                object_set_frame(me, &stage_frames[tori_set + 9]);
                break;
            case 8:
                me->flags.drawn = 0;
                FLAGS_LOW(part2) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                part2->state.b.s12 = 1;
                part2->weapon = 3;
                part2->hits = 4;
                part2->damage = 2;
                part2->x = part1->boxes[4];
                part2->y = part1->boxes[5];
                part2->facing.all = part1->facing.all;
                object_set_frame(part2, &stage_frames[tori_set + 18]);
                if (abs_(player.x - part2->x) < abs_(player.y - part2->y) * 2) {
                    x = (player.x < part2->x) ? (-4) : (4);
                    y = (player.y < part2->y) ? (-2) : (2);
                    x += part2->x;
                    y += part2->y;
                } else {
                    x = player.x;
                    y = player.y;
                }
                object_aim_at(part2, x, y, 4);
                part2->steps = 0;
                part1->state.b.s6 = 1;
                part1->steps = 0;
                break;
            case 9:
                me->flags.drawn = 0;
                part1->state.b.s6 = 1;
                part1->steps = 0;
                break;
            }
        }
        object_hurt_player(part1);
    } else {
        drop_random_item(part1);
        object_spawn(part1, OBJ_EXPLOSION);
        part1->y = part1->bottom - 12;
        object_spawn(part1, OBJ_EXPLOSION);
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&me[n]) = 0;
            me[n].state.all = 0;
        }
        obj->flags.in_use = 1;
    }
    if (part2->state.b.s12) {
        if (part2->hits <= (short)0 || object_despawn_off(part2, 0) != 0) {
            FLAGS(part2) = 0;
            part2->state.b.s12 = 0;
        } else {
            part2->x += part2->aim_x;
            part2->y += part2->aim_y;
            object_step(part2);
            object_set_frame(part2, &stage_frames[tori_set + 18 + (part2->steps >> 1)]);
            part2->steps++;
            if (part2->steps > (short)5)
                part2->steps = 0;
            if (object_hurt_player(part2) != 0)
                part1->state.b.s12 = 1;
        }
    }
}
