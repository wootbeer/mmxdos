/* Made by tools/port_enemies.py from match/enemies/axe_max.c: not to be edited. */
/* Axe Max: a woodcutter beside a stump. Two logs come up out of it, one on the other; two swings knock them
 * at X, the lower first. A log that hits him makes the woodcutter laugh. He can ride the logs,
 * or shoot them. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int axeman_set, axe_max_laugh[], axe_max_swing[], scratch;
extern char axe_max_script[];
extern void drop_random_item(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_save_box(struct object *obj);
extern short spawn_in_view(struct object *spot);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void anim_run(struct anim_step *script, struct object *obj);
#include "axe_max.h"

/* the woodcutter's state */
#define waiting        s0               /* till both logs are up */
#define swinging       s1
#define laughing       s2               /* a log has hit X */
/* a log's */
#define knocked        s13              /* it flies left, spikes out */

/* Axe Max; the logs go on without him */
void enemy_28_axe_max(struct object *obj)
{
    unsigned short go_on;               /* the script may; not during a swing */
    struct object *me;
    struct object *upper_log;
    struct object *lower_log;
    struct object *stump;

    me = obj;
    upper_log = &obj[1];
    lower_log = &obj[2];
    stump = &obj[3];
    go_on = 1;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            me->facing.all = 0;
            object_reset(stump, obj, 40, &stage_frames[axeman_set + 11], 0);
            stump->state.all = 0;
            FLAGS_LOW(stump) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            object_save_box(stump);
            me->state.all = 0;
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 3;
            me->hits = 8;
            me->damage = 3;
            me->timer = 0;
            me->steps = 0;
            me->x = stump->points[4];
            me->y = stump->points[5];
            object_set_frame(me, &stage_frames[axeman_set]);
            obj->anim_step = 0;
        }
        if (me->state.b.swinging) {
            me->state.b.swinging = 0;
            anim_goto(axe_max_script, obj, 0x8000);
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.waiting) {
            if (me->state.b.laughing) {
                object_set_frame(me, &stage_frames[axeman_set + axe_max_laugh[me->timer >> 1 & 3]]);
                me->timer++;
                if (me->timer > (short)31)
                    me->state.b.laughing = 0;
            } else {
                object_set_frame(me, &stage_frames[axeman_set]);
            }
            if ((!me->state.b.laughing) && upper_log->flags.on_screen && upper_log->timer >= (short)12
                    && lower_log->flags.on_screen && lower_log->timer >= (short)12) {
                me->state.b.waiting = 0;
                obj->anim_step++;
            }
        } else if (me->state.b.swinging) {
            object_set_frame(me, &stage_frames[axeman_set + 3 + axe_max_swing[me->steps >> 1]]);
            me->steps++;
            if (me->steps < (short)32) {
                if (me->steps == (short)12) {
                    if (lower_log->flags.on_screen && (!lower_log->state.b.knocked))
                        lower_log->state.b.knocked = 1;
                    else if (upper_log->flags.on_screen && (!upper_log->state.b.knocked))
                        upper_log->state.b.knocked = 1;
                }
                go_on = 0;
            } else {
                object_set_frame(me, &stage_frames[axeman_set]);
                me->state.b.swinging = 0;
                me->steps = 0;
                obj->anim_step++;
            }
        }
        object_hurt_player(me);
    } else if (me->flags.on_screen) {
        object_spawn(me, OBJ_EXPLOSION);
        me->x = me->points[4];
        me->y = me->points[5];
        drop_random_item(obj);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
    if (object_despawn_off(lower_log, NOTHING) == 0) {
        if (!lower_log->flags.on_screen) {
            if (stump->flags.on_screen && me->state.b.waiting) {
                object_reset(lower_log, obj, 40, &stage_frames[axeman_set + 12], 3);
                lower_log->state.all = 0;
                FLAGS_LOW(lower_log) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                object_save_box(lower_log);
                lower_log->weapon = 3;
                lower_log->damage = 2;
                lower_log->timer = 0;
                lower_log->speed_x = 0;
                lower_log->speed_y = 0;
                lower_log->steps = 16;
                if (object_despawn_off(lower_log, NOTHING) == 0)
                    sound_play(SND_AXE);
            }
        } else if (lower_log->hits > (short)0) {
            if (lower_log->state.b.knocked) {
                lower_log->speed_y = 0;
                lower_log->speed_x = -6;
                object_save_box(lower_log);
                lower_log->x += lower_log->speed_x;
                object_set_frame(lower_log, &stage_frames[axeman_set + 13]);
            } else {
                lower_log->speed_x = 0;
                if (lower_log->timer < lower_log->steps) {
                    lower_log->timer++;
                    lower_log->speed_y = -1;
                } else if (lower_log->timer > lower_log->steps) {
                    lower_log->timer -= 2;
                    lower_log->speed_y = 2;
                } else {
                    lower_log->speed_y = 0;
                }
                lower_log->y += lower_log->speed_y;
                object_save_box(lower_log);
                object_set_frame(lower_log, &stage_frames[axeman_set + 12]);
            }
            if ((!lower_log->flags.ridden) && lower_log->state.b.knocked && object_hurt_player(lower_log) !=
                    0) {
                object_spawn(lower_log, OBJ_EXPLOSION);
                FLAGS(lower_log) = 0;
                lower_log->state.all = 0;
                if (!me->state.b.laughing) {
                    me->state.b.laughing = 1;
                    me->timer = 0;
                }
            }
            if (lower_log->flags.ridden)
                player.speed_y = lower_log->speed_y;
        } else {
            object_spawn(lower_log, OBJ_EXPLOSION);
            FLAGS(lower_log) = 0;
            lower_log->state.all = 0;
        }
    } else {
        FLAGS(lower_log) = 0;
        lower_log->state.all = 0;
    }
    if (object_despawn_off(upper_log, NOTHING) == 0) {
        if (!upper_log->flags.on_screen) {
            if (stump->flags.on_screen && me->state.b.waiting && lower_log->flags.on_screen
                    && lower_log->timer > (short)12) {
                object_reset(upper_log, obj, 40, &stage_frames[axeman_set + 12], 2);
                upper_log->state.all = 0;
                FLAGS_LOW(upper_log) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                object_save_box(upper_log);
                upper_log->weapon = 3;
                upper_log->damage = 1;
                upper_log->timer = 0;
                upper_log->speed_x = 0;
                upper_log->speed_y = 0;
                upper_log->steps = 32;
                if (object_despawn_off(upper_log, NOTHING) == 0)
                    sound_play(SND_AXE);
            }
        } else if (upper_log->hits > (short)0) {
            if (upper_log->state.b.knocked) {
                upper_log->speed_y = 0;
                upper_log->speed_x = -6;
                object_save_box(upper_log);
                upper_log->x += upper_log->speed_x;
                object_set_frame(upper_log, &stage_frames[axeman_set + 13]);
            } else {
                if (lower_log->flags.on_screen && (!lower_log->state.b.knocked) && lower_log->timer >=
                        (short)16)
                    upper_log->steps = 32;
                else
                    upper_log->steps = 16;
                upper_log->speed_x = 0;
                if (upper_log->timer < upper_log->steps) {
                    upper_log->timer++;
                    upper_log->speed_y = -1;
                } else if (upper_log->timer > upper_log->steps) {
                    upper_log->timer -= 2;
                    upper_log->speed_y = 2;
                } else {
                    upper_log->speed_y = 0;
                }
                upper_log->y += upper_log->speed_y;
                object_save_box(upper_log);
                object_set_frame(upper_log, &stage_frames[axeman_set + 12]);
            }
            if ((!upper_log->flags.ridden) && upper_log->state.b.knocked && object_hurt_player(upper_log) !=
                    0) {
                object_spawn(upper_log, OBJ_EXPLOSION);
                FLAGS(upper_log) = 0;
                upper_log->state.all = 0;
                if (!me->state.b.laughing) {
                    me->state.b.laughing = 1;
                    me->timer = 0;
                }
            }
            if (upper_log->flags.ridden)
                player.speed_y = upper_log->speed_y;
        } else {
            object_spawn(upper_log, OBJ_EXPLOSION);
            FLAGS(upper_log) = 0;
            upper_log->state.all = 0;
        }
    } else {
        FLAGS(upper_log) = 0;
        upper_log->state.all = 0;
    }
    if (stump->flags.on_screen && (unsigned short)go_on != 0) {
        anim_run(axe_max_script, obj);
        switch (anim_cmd) {
        case 1:                         /* waits till the logs are up */
            me->state.b.waiting = 1;
            me->steps = 0;
            break;
        case 2:                         /* swings at one */
            me->state.b.swinging = 1;
            break;
        }
    }
}
