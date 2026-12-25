/* Press. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char press_script[], scrap_robo_script[];
extern int press_set, press_wait, scratch;
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void object_save_box(struct object *obj);
extern void scrap_robo_burst();
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short hitbox_collide(struct object *a, struct object *b);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern int scrap_robo_half_burst();

/* NOT YET MATCHING: 16 of 534 instructions differ, 5 of them only in a local's stack slot. */
void enemy_4D_press(struct object *obj)
{
    struct object *can[5];
    struct object *top[5];
    struct object *arm[4];
    struct object *me;
    long n;
    long k;
    long hit;
    long hit2;

    me = obj;
    arm[0] = &obj[1];
    arm[1] = &obj[2];
    arm[2] = &obj[3];
    arm[3] = &obj[4];
    for (n = 0; n < 5; n++) {
        can[n] = &obj[n * 2 + 5];
        top[n] = &obj[n * 2 + 6];
    }
    if (object_despawn_off(me, 0) != 0) {
        me->flags.on_screen = 0;
        for (n = 0; n < 5; n++) {
            FLAGS(can[n]) = 0;
            can[n]->state.all = 0;
        }
        return;
    }
    if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
            object_reset(me, obj, 77, &stage_frames[press_set], 1);
            FLAGS(me) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN | F_LIST_2;
            if (me->range_left <= me->x && me->range_right >= me->x)
                me->state.b.s2 = 0;
            else
                me->state.b.s2 = 1;
            me->weapon = 0;
            me->damage = 4;
            me->x -= 8;
            me->y -= 8;
            object_set_frame(me, me->frame);
            FLAGS_LOW(arm[0]) |= F_SOLID | F_DRAWN;
            arm[0]->type = scratch;
            arm[0]->x = me->boxes[4];
            arm[0]->y = me->boxes[5];
            object_set_frame(arm[0], &stage_frames[press_set + 1]);
            for (n = 1; n < 4; n++) {
                FLAGS_LOW(arm[n]) |= F_SOLID | F_DRAWN;
                arm[n]->type = scratch;
                arm[n]->x = arm[n - 1]->boxes[4];
                arm[n]->y = arm[n - 1]->boxes[5];
                object_set_frame(arm[n], &stage_frames[press_set + 1]);
            }
        }
    } else {
        anim_run(press_script, me);
        switch (anim_cmd) {
        case 3:
            if (((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) < 75) {
                me->anim_step++;
            } else {
                k = 0;
                while (k < 5) {
                    if (((me->x - can[k]->x < 0) ? (-(me->x - can[k]->x)) : (me->x - can[k]->x)) <= 45
                            && (!can[k]->state.b.s0))
                        break;
                    k++;
                }
                if (k < 5)
                    me->anim_step++;
            }
            break;
        case 4:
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
        case 1:
            push_y = 8;
            hit = (unsigned short)layer_render(me, 1, 0);
            object_save_box(me);
            me->y += push_y;
            object_set_frame(me, me->frame);
            for (n = 0; n < 5; n++) {
                if (can[n]->flags.in_use && (!can[n]->state.b.s0) && hitbox_collide(can[n], me) != 0) {
                    if (me->y - can[n]->y < 10) {
                        can[n]->flags.shootable = 0;
                        can[n]->state.b.s0 = 1;
                        if (can[n]->state.b.s1) {
                            can[n]->flags.solid = 1;
                            FLAGS(top[n]) = 0;
                            scrap_robo_burst(can[n]);
                            object_set_frame(can[n], &stage_frames[press_set + 11]);
                            anim_goto(scrap_robo_script, can[n], 0x8002);
                        } else {
                            scrap_robo_half_burst(can[n]);
                            object_set_frame(can[n], &stage_frames[press_set + 17]);
                        }
                        me->y = can[n]->bottom - 7;
                        hit |= 4;
                    }
                }
            }
            if ((unsigned short)(hit & MET_FLOOR)) {
                me->steps = 0;
                me->anim_step++;
                sound_play(SND_PRESS);
            }
            object_set_frame(me, me->frame);
            arm[0]->y = me->boxes[5];
            object_save_box(arm[0]);
            object_set_frame(arm[0], arm[0]->frame);
            for (n = 1; n < 4; n++) {
                arm[n]->y = arm[n - 1]->boxes[5];
                object_save_box(arm[n]);
                object_set_frame(arm[n], arm[n]->frame);
            }
            break;
        case 2:
            push_y = -4;
            hit2 = (unsigned short)layer_render(me, 1, 0);
            object_save_box(me);
            me->y += push_y;
            object_set_frame(me, me->frame);
            if ((unsigned short)(hit2 & 0x20)) {
                me->steps = 0;
                me->anim_step++;
            }
            object_set_frame(me, me->frame);
            arm[0]->y = me->boxes[5];
            object_save_box(arm[0]);
            object_set_frame(arm[0], arm[0]->frame);
            for (n = 1; n < 4; n++) {
                arm[n]->y = arm[n - 1]->boxes[5];
                object_save_box(arm[n]);
                object_set_frame(arm[n], arm[n]->frame);
            }
            break;
        case 5:
            me->speed_y = 0;
            object_save_box(me);
            if (me->steps > (short)0) {
                arm[0]->y = me->boxes[5] + 1;
                object_save_box(arm[0]);
                object_set_frame(arm[0], arm[0]->frame);
                for (n = 1; n < me->steps; n++) {
                    arm[n]->y = arm[n - 1]->boxes[5] + 1;
                    object_save_box(arm[n]);
                    object_set_frame(arm[n], arm[n]->frame);
                }
                for (; n < 4; n++) {
                    arm[n]->y = arm[n - 1]->boxes[5];
                    object_save_box(arm[n]);
                    object_set_frame(arm[n], arm[n]->frame);
                }
            }
            if (me->state.b.s0) {
                me->steps--;
                if (me->steps < (short)0) {
                    me->state.b.s0 = 0;
                    me->anim_step++;
                }
            } else {
                me->steps++;
                if (me->steps >= (short)4)
                    me->state.b.s0 = 1;
            }
            break;
        }
        if (player.bottom >= me->bottom)
            object_hurt_player(me);
        if (press_wait > 0x78 && me->state.b.s2) {
            press_wait = 0;
            if (!can[0]->flags.in_use)
                k = 0;
            else if (!can[1]->flags.in_use)
                k = 1;
            else if (!can[2]->flags.in_use)
                k = 2;
            else
                k = -1;
            if (k >= 0) {
                if (((player.x - (me->range_left + me->range_right) / 2 < 0) ? (-(player.x - (me->range_left + me->range_right) / 2)) : (player.x - (me->range_left + me->range_right) / 2)) > 25) {
                    can[k]->x = (me->range_left + me->range_right) / 2;
                    can[k]->y = (me->check_top + me->check_bottom) / 2;
                    can[k]->aim_x = (me->range_right < me->x) ? (1) : (-1);
                    can[k]->speed_y = 0;
                    can[k]->flags.in_use = 1;
                    can[k]->flags.on_screen = 0;
                    if ((unsigned char)(rand() & 1)) {
                        can[k]->type = 78;
                        can[k]->state.b.s1 = 1;
                    } else {
                        can[k]->type = 79;
                        can[k]->state.b.s1 = 0;
                    }
                }
            }
        } else {
            press_wait++;
        }
    }
}
