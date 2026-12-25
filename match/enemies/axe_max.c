/* Axe max: a woodcutter that knocks logs at X. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int axeman_set, dword_13C9FC[], dword_13C9BC[], scratch;
extern char axe_max_script[];
extern void drop_random_item(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_save_box(struct object *obj);
extern short spawn_in_view(struct object *spot);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void anim_run(struct anim_step *script, struct object *obj);

/* a woodcutter that knocks logs at X */
void enemy_28_axe_max(struct object *obj)
{
    unsigned short n;
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    n = 1;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            me->facing.all = 0;
            object_reset(part3, obj, 40, &stage_frames[axeman_set + 11], 0);
            part3->state.all = 0;
            FLAGS_LOW(part3) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            object_save_box(part3);
            me->state.all = 0;
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 3;
            me->hits = 8;
            me->damage = 3;
            me->timer = 0;
            me->steps = 0;
            me->x = part3->boxes[4];
            me->y = part3->boxes[5];
            object_set_frame(me, &stage_frames[axeman_set]);
            obj->anim_step = 0;
        }
        if (me->state.b.s1) {
            me->state.b.s1 = 0;
            anim_goto(axe_max_script, obj, 0x8000);
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s0) {
            if (me->state.b.s2) {
                object_set_frame(me, &stage_frames[axeman_set + dword_13C9FC[me->timer >> 1 & 3]]);
                me->timer++;
                if (me->timer > (short)31)
                    me->state.b.s2 = 0;
            } else {
                object_set_frame(me, &stage_frames[axeman_set]);
            }
            if ((!me->state.b.s2) && part1->flags.on_screen && part1->timer >= (short)12
                    && part2->flags.on_screen && part2->timer >= (short)12) {
                me->state.b.s0 = 0;
                obj->anim_step++;
            }
        } else if (me->state.b.s1) {
            object_set_frame(me, &stage_frames[axeman_set + 3 + dword_13C9BC[me->steps >> 1]]);
            me->steps++;
            if (me->steps < (short)32) {
                if (me->steps == (short)12) {
                    if (part2->flags.on_screen && (!part2->state.b.s13))
                        part2->state.b.s13 = 1;
                    else if (part1->flags.on_screen && (!part1->state.b.s13))
                        part1->state.b.s13 = 1;
                }
                n = 0;
            } else {
                object_set_frame(me, &stage_frames[axeman_set]);
                me->state.b.s1 = 0;
                me->steps = 0;
                obj->anim_step++;
            }
        }
        object_hurt_player(me);
    } else if (me->flags.on_screen) {
        object_spawn(me, OBJ_EXPLOSION);
        me->x = me->boxes[4];
        me->y = me->boxes[5];
        drop_random_item(obj);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
    if (object_despawn_off(part2, 0) == 0) {
        if (!part2->flags.on_screen) {
            if (part3->flags.on_screen && me->state.b.s0) {
                object_reset(part2, obj, 40, &stage_frames[axeman_set + 12], 3);
                part2->state.all = 0;
                FLAGS_LOW(part2) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                object_save_box(part2);
                part2->weapon = 3;
                part2->damage = 2;
                part2->timer = 0;
                part2->speed_x = 0;
                part2->speed_y = 0;
                part2->steps = 16;
                if (object_despawn_off(part2, 0) == 0)
                    sound_play(SND_AXE);
            }
        } else if (part2->hits > (short)0) {
            if (part2->state.b.s13) {
                part2->speed_y = 0;
                part2->speed_x = -6;
                object_save_box(part2);
                part2->x += part2->speed_x;
                object_set_frame(part2, &stage_frames[axeman_set + 13]);
            } else {
                part2->speed_x = 0;
                if (part2->timer < part2->steps) {
                    part2->timer++;
                    part2->speed_y = -1;
                } else if (part2->timer > part2->steps) {
                    part2->timer -= 2;
                    part2->speed_y = 2;
                } else {
                    part2->speed_y = 0;
                }
                part2->y += part2->speed_y;
                object_save_box(part2);
                object_set_frame(part2, &stage_frames[axeman_set + 12]);
            }
            if ((!part2->flags.ridden) && part2->state.b.s13 && object_hurt_player(part2) != 0) {
                object_spawn(part2, OBJ_EXPLOSION);
                FLAGS(part2) = 0;
                part2->state.all = 0;
                if (!me->state.b.s2) {
                    me->state.b.s2 = 1;
                    me->timer = 0;
                }
            }
            if (part2->flags.ridden)
                player.speed_y = part2->speed_y;
        } else {
            object_spawn(part2, OBJ_EXPLOSION);
            FLAGS(part2) = 0;
            part2->state.all = 0;
        }
    } else {
        FLAGS(part2) = 0;
        part2->state.all = 0;
    }
    if (object_despawn_off(part1, 0) == 0) {
        if (!part1->flags.on_screen) {
            if (part3->flags.on_screen && me->state.b.s0 && part2->flags.on_screen
                    && part2->timer > (short)12) {
                object_reset(part1, obj, 40, &stage_frames[axeman_set + 12], 2);
                part1->state.all = 0;
                FLAGS_LOW(part1) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                object_save_box(part1);
                part1->weapon = 3;
                part1->damage = 1;
                part1->timer = 0;
                part1->speed_x = 0;
                part1->speed_y = 0;
                part1->steps = 32;
                if (object_despawn_off(part1, 0) == 0)
                    sound_play(SND_AXE);
            }
        } else if (part1->hits > (short)0) {
            if (part1->state.b.s13) {
                part1->speed_y = 0;
                part1->speed_x = -6;
                object_save_box(part1);
                part1->x += part1->speed_x;
                object_set_frame(part1, &stage_frames[axeman_set + 13]);
            } else {
                if (part2->flags.on_screen && (!part2->state.b.s13) && part2->timer >= (short)16)
                    part1->steps = 32;
                else
                    part1->steps = 16;
                part1->speed_x = 0;
                if (part1->timer < part1->steps) {
                    part1->timer++;
                    part1->speed_y = -1;
                } else if (part1->timer > part1->steps) {
                    part1->timer -= 2;
                    part1->speed_y = 2;
                } else {
                    part1->speed_y = 0;
                }
                part1->y += part1->speed_y;
                object_save_box(part1);
                object_set_frame(part1, &stage_frames[axeman_set + 12]);
            }
            if ((!part1->flags.ridden) && part1->state.b.s13 && object_hurt_player(part1) != 0) {
                object_spawn(part1, OBJ_EXPLOSION);
                FLAGS(part1) = 0;
                part1->state.all = 0;
                if (!me->state.b.s2) {
                    me->state.b.s2 = 1;
                    me->timer = 0;
                }
            }
            if (part1->flags.ridden)
                player.speed_y = part1->speed_y;
        } else {
            object_spawn(part1, OBJ_EXPLOSION);
            FLAGS(part1) = 0;
            part1->state.all = 0;
        }
    } else {
        FLAGS(part1) = 0;
        part1->state.all = 0;
    }
    if (part3->flags.on_screen && (unsigned short)n != 0) {
        anim_run(axe_max_script, obj);
        switch (anim_cmd) {
        case 1:
            me->state.b.s0 = 1;
            me->steps = 0;
            break;
        case 2:
            me->state.b.s1 = 1;
            break;
        }
    }
}
