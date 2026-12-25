/* Made by tools/port_enemies.py from match/enemies/press.c: not to be edited. */
/* The scrap press of stage 4: waits till X or a scrap robot is under it, shakes, comes down on its arm of
 * four pieces and crushes them, and goes up again. One that stands outside its range also lets out scrap
 * robots there. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char press_script[], scrap_robo_script[];
extern int press_set, press_wait, scratch;
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void object_save_box(struct object *obj);
extern void scrap_robo_burst(struct object *p0);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short hitbox_collide(struct object *a, struct object *b);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern int scrap_robo_half_burst(struct object *p0);
#include "press.h"

/* the press's state */
#define settling     s0                 /* the jolt that went up the arm comes down again */
#define lets_out     s2                 /* it lets out robots, in the middle of its range */
/* a robot's */
#define crushed      s0                 /* flat: it only lies there */
#define whole        s1                 /* a whole one (type 0x4E), not a broken one (0x4F) */

/* NOT YET MATCHING: 16 of 534 instructions differ, 5 of them only in a local's stack slot. */
void enemy_4D_press(struct object *obj)
{
    struct object *robot[5];            /* the scrap robots, and the flash of their shots */
    struct object *flash[5];
    struct object *arm[4];
    struct object *me;
    long n;
    long k;
    long hit;
    long hit_up;

    me = obj;
    arm[0] = &obj[1];
    arm[1] = &obj[2];
    arm[2] = &obj[3];
    arm[3] = &obj[4];
    for (n = 0; n < 5; n++) {
        robot[n] = &obj[n * 2 + 5];
        flash[n] = &obj[n * 2 + 6];
    }
    if (object_despawn_off(me, NOTHING) != 0) {
        me->flags.on_screen = 0;
        for (n = 0; n < 5; n++) {
            FLAGS(robot[n]) = 0;
            robot[n]->state.all = 0;
        }
        return;
    }
    if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            object_reset(me, obj, 77, &stage_frames[press_set], 1);
            FLAGS(me) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN | F_LIST_2;
            if (me->range_left <= me->x && me->range_right >= me->x)
                me->state.b.lets_out = 0;
            else
                me->state.b.lets_out = 1;
            me->weapon = 0;
            me->damage = 4;
            me->x -= 8;
            me->y -= 8;
            object_set_frame(me, HOST(me->frame));
            FLAGS_LOW(arm[0]) |= F_SOLID | F_DRAWN;
            arm[0]->type = scratch;
            arm[0]->x = me->points[4];
            arm[0]->y = me->points[5];
            object_set_frame(arm[0], &stage_frames[press_set + 1]);
            for (n = 1; n < 4; n++) {
                FLAGS_LOW(arm[n]) |= F_SOLID | F_DRAWN;
                arm[n]->type = scratch;
                arm[n]->x = arm[n - 1]->points[4];
                arm[n]->y = arm[n - 1]->points[5];
                object_set_frame(arm[n], &stage_frames[press_set + 1]);
            }
        }
    } else {
        anim_run(press_script, me);
        switch (anim_cmd) {
        case 3:                         /* waits for X, or for a robot that is not flat yet */
            if (((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) < 75) {
                me->anim_step++;
            } else {
                k = 0;
                while (k < 5) {
                    if (((me->x - robot[k]->x < 0) ? (-(me->x - robot[k]->x)) : (me->x - robot[k]->x)) <= 45
                            && (!robot[k]->state.b.crushed))
                        break;
                    k++;
                }
                if (k < 5)
                    me->anim_step++;
            }
            break;
        case 4:                         /* shakes */
            if ((unsigned short)(((unsigned short)me->steps) & 1))
                me->x = me->spawn_x - 9;
            else
                me->x = me->spawn_x - 7;
            if (me->steps > (short)20) {
                me->steps = 0;
                me->anim_step++;
            }
            me->steps++;
            break;
        case 1:                         /* comes down, on what is there or to the floor */
            push_y = 8;
            hit = (unsigned short)layer_render(me, 1, 0);
            object_save_box(me);
            me->y += push_y;
            object_set_frame(me, HOST(me->frame));
            for (n = 0; n < 5; n++) {
                if (robot[n]->flags.in_use && (!robot[n]->state.b.crushed)
                    && hitbox_collide(robot[n], me) != 0) {
                    if (me->y - robot[n]->y < 10) {
                        robot[n]->flags.shootable = 0;
                        robot[n]->state.b.crushed = 1;
                        if (robot[n]->state.b.whole) {
                            robot[n]->flags.solid = 1;
                            FLAGS(flash[n]) = 0;
                            scrap_robo_burst(robot[n]);
                            object_set_frame(robot[n], &stage_frames[press_set + 11]);
                            anim_goto(scrap_robo_script, robot[n], 0x8002);
                        } else {
                            scrap_robo_half_burst(robot[n]);
                            object_set_frame(robot[n], &stage_frames[press_set + 17]);
                        }
                        me->y = robot[n]->bottom - 7;
                        hit |= MET_FLOOR;
                    }
                }
            }
            if ((unsigned short)(hit & MET_FLOOR)) {
                me->steps = 0;
                me->anim_step++;
                sound_play(SND_PRESS);
            }
            object_set_frame(me, HOST(me->frame));
            arm[0]->y = me->points[5];
            object_save_box(arm[0]);
            object_set_frame(arm[0], HOST(arm[0]->frame));
            for (n = 1; n < 4; n++) {
                arm[n]->y = arm[n - 1]->points[5];
                object_save_box(arm[n]);
                object_set_frame(arm[n], HOST(arm[n]->frame));
            }
            break;
        case 2:                         /* goes up to the ceiling */
            push_y = -4;
            hit_up = (unsigned short)layer_render(me, 1, 0);
            object_save_box(me);
            me->y += push_y;
            object_set_frame(me, HOST(me->frame));
            if ((unsigned short)(hit_up & MET_CEILING)) {
                me->steps = 0;
                me->anim_step++;
            }
            object_set_frame(me, HOST(me->frame));
            arm[0]->y = me->points[5];
            object_save_box(arm[0]);
            object_set_frame(arm[0], HOST(arm[0]->frame));
            for (n = 1; n < 4; n++) {
                arm[n]->y = arm[n - 1]->points[5];
                object_save_box(arm[n]);
                object_set_frame(arm[n], HOST(arm[n]->frame));
            }
            break;
        case 5:                         /* a jolt goes up its arm and comes back */
            me->speed_y = 0;
            object_save_box(me);
            if (me->steps > (short)0) {
                arm[0]->y = me->points[5] + 1;
                object_save_box(arm[0]);
                object_set_frame(arm[0], HOST(arm[0]->frame));
                for (n = 1; n < me->steps; n++) {
                    arm[n]->y = arm[n - 1]->points[5] + 1;
                    object_save_box(arm[n]);
                    object_set_frame(arm[n], HOST(arm[n]->frame));
                }
                for (; n < 4; n++) {
                    arm[n]->y = arm[n - 1]->points[5];
                    object_save_box(arm[n]);
                    object_set_frame(arm[n], HOST(arm[n]->frame));
                }
            }
            if (me->state.b.settling) {
                me->steps--;
                if (me->steps < (short)0) {
                    me->state.b.settling = 0;
                    me->anim_step++;
                }
            } else {
                me->steps++;
                if (me->steps >= (short)4)
                    me->state.b.settling = 1;
            }
            break;
        }
        if (player.bottom >= me->bottom)
            object_hurt_player(me);
        if (press_wait > 0x78 && me->state.b.lets_out) {
            press_wait = 0;
            if (!robot[0]->flags.in_use)
                k = 0;
            else if (!robot[1]->flags.in_use)
                k = 1;
            else if (!robot[2]->flags.in_use)
                k = 2;
            else
                k = -1;
            if (k >= 0) {
                if (((player.x - (me->range_left + me->range_right) / 2 < 0)
                     ? (-(player.x - (me->range_left + me->range_right) / 2))
                         : (player.x - (me->range_left + me->range_right) / 2)) > 25) {
                    robot[k]->x = (me->range_left + me->range_right) / 2;
                    robot[k]->y = (me->check_top + me->check_bottom) / 2;
                    robot[k]->aim_x = (me->range_right < me->x) ? (1) : (-1);
                    robot[k]->speed_y = 0;
                    robot[k]->flags.in_use = 1;
                    robot[k]->flags.on_screen = 0;
                    if ((unsigned char)(rand() & 1)) {
                        robot[k]->type = 0x4E;
                        robot[k]->state.b.whole = 1;
                    } else {
                        robot[k]->type = 0x4F;
                        robot[k]->state.b.whole = 0;
                    }
                }
            }
        } else {
            press_wait++;
        }
    }
}
