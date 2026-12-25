/* Made by tools/port_enemies.py from match/enemies/cannon_lift.c: not to be edited. */
/* The cannon lift: a plate on a column of seven more, with a Turn Cannon (0x1E) on it. It goes up and
 * down again on its script, and stops while the cannon fires. With the cannon gone it carries X: up
 * to the top if he stands on it, else down. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int scratch, cannon_plate_set;
extern char cannon_lift_script[];
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view(struct object *spot);
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "cannon_lift.h"

/* its state */
#define rising  s0                      /* to aim_y */
#define sinking s1                      /* to where it stood */
/* the cannon's, as in turn_cannon.c */
#define waiting s0                      /* till this moves, to turn on */
#define carried s1
#define firing  s2

void enemy_2E_cannon_lift(struct object *obj)
{
    struct object *column[7];
    struct object *me;
    struct object *cannon;
    unsigned short n;
    unsigned short j;
    unsigned short k;
    unsigned short i;

    me = obj;
    cannon = &obj[8];
    for (i = 0; i < (unsigned short)7; i++)
        column[i] = (&obj[1]) + i;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 46, &stage_frames[cannon_plate_set], 0);
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->steps = 32;
            for (j = 0; j < (unsigned short)7; j++) {
                column[j]->type = 46;
                column[j]->x = me->points[6];
                column[j]->y = me[j].points[7] - stage_frames[cannon_plate_set + 1].points[5];
                object_set_frame(column[j], &stage_frames[cannon_plate_set + 1]);
                FLAGS_LOW(column[j]) |= F_SOLID | F_DRAWN;
            }
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            cannon->type = 30;
            cannon->spawn_x = me->points[4];
            cannon->spawn_y = me->points[5];
            cannon->facing.all = 0;
            cannon->state.all = 0;
            FLAGS(cannon) = 0;
            cannon->flags.in_use = 1;
            cannon->state.b.carried = 1;
            cannon->weapon = 1;
        }
    } else {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        }
        object_save_box(me);
        for (i = 0; i < (unsigned short)7; i++)
            object_save_box(column[i]);
        if (me->state.b.rising) {
            if (!cannon->state.b.firing)
                me->y -= 2;
            if (me->y <= me->aim_y) {
                me->y = me->aim_y;
                if ((!cannon->flags.in_use) || cannon->state.b.firing)
                    me->state.b.rising = 0;
            }
            object_set_frame(me, &stage_frames[cannon_plate_set]);
            for (k = 0; k < (unsigned short)7; k++) {
                column[k]->type = 46;
                column[k]->x = me->points[6];
                column[k]->y = me[k].points[7] - stage_frames[cannon_plate_set + 1].points[5];
                object_set_frame(column[k], &stage_frames[cannon_plate_set + 1]);
                FLAGS_LOW(column[k]) |= F_SOLID | F_DRAWN;
            }
            if (cannon->flags.in_use)
                cannon->state.b.waiting = 0;
        } else if (me->state.b.sinking) {
            if (!cannon->state.b.firing)
                me->y += 2;
            if (me->bottom >= obj->spawn_y) {
                me->y = obj->spawn_y - stage_frames[cannon_plate_set].bottom;
                if ((!cannon->flags.in_use) || cannon->state.b.firing)
                    me->state.b.sinking = 0;
            }
            object_set_frame(me, &stage_frames[cannon_plate_set]);
            for (n = 0; n < (unsigned short)7; n++) {
                column[n]->type = 46;
                column[n]->x = me->points[6];
                column[n]->y = me[n].points[7] - stage_frames[cannon_plate_set + 1].points[5];
                object_set_frame(column[n], &stage_frames[cannon_plate_set + 1]);
                FLAGS_LOW(column[n]) |= F_SOLID | F_DRAWN;
            }
            if (cannon->flags.in_use)
                cannon->state.b.waiting = 0;
        } else if (cannon->flags.in_use) {
            anim_run(cannon_lift_script, obj);
            switch (anim_cmd) {
            case 1:                 /* up, to one of eight heights */
                me->aim_y = obj->check_bottom + ((rand() & 7) << 4);
                me->state.b.rising = 1;
                break;
            case 2:                 /* down */
                me->state.b.sinking = 1;
                break;
            }
        } else if (me->steps < (short)32) {
            me->steps++;
        } else {
            if (me->flags.ridden) {
                me->aim_y = obj->check_top;
                me->state.b.rising = 1;
            } else {
                me->state.b.sinking = 1;
            }
            me->steps = 0;
        }
        if (cannon->flags.in_use) {
            cannon->x = me->points[4];
            cannon->y = me->points[5] - HOST(cannon->frame)->bottom;
            object_set_frame(cannon, HOST(cannon->frame));
        }
    }
}
