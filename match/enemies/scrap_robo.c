/* Scrap robo: a robot from the scrap (0x50 lets them out). */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern int press_set;
extern char scrap_robo_script[];
extern void scrap_robo_burst(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern int object_face_player();
extern void object_save_box(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);

/* throws the robot's three pieces */
void scrap_robo_burst(struct object *obj)
{
    spawner.x = obj->x;
    spawner.y = obj->y;
    spawner.frame = &stage_frames[press_set + 12];
    spawner.aim_x = -7;
    spawner.aim_y = -7;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    spawner.frame = &stage_frames[press_set + 13];
    spawner.aim_x = -1;
    spawner.aim_y = -9;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    spawner.frame = &stage_frames[press_set + 14];
    spawner.aim_x = 6;
    spawner.aim_y = -8;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    sound_play(SND_SCRAP_BREAKS);
}

/* throws the broken robot's three pieces */
void scrap_robo_half_burst(struct object *obj)
{
    spawner.x = obj->x;
    spawner.y = obj->y;
    spawner.frame = &stage_frames[press_set + 18];
    spawner.aim_x = -7;
    spawner.aim_y = -7;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    spawner.frame = &stage_frames[press_set + 19];
    spawner.aim_x = -1;
    spawner.aim_y = -9;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    spawner.frame = &stage_frames[press_set + 20];
    spawner.aim_x = 6;
    spawner.aim_y = -8;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    sound_play(SND_SCRAP_BREAKS);
}

/* a robot from the scrap (0x50 lets them out) */
void enemy_4E_scrap_robo(struct object *obj)
{
    struct object *me;
    struct object *part1;
    long hit;

    me = obj;
    part1 = &obj[1];
    if (!obj->flags.on_screen) {
        FLAGS(obj) = 0;
        FLAGS_LOW(obj) |= F_SHOOTABLE | F_DRAWN | F_IN_USE | F_ON_SCREEN;
        obj->state.all = 0;
        obj->state.b.s1 = 1;
        obj->weapon = 1;
        obj->hits = 8;
        obj->damage = 3;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[press_set + 2]);
        obj->anim_step = 0;
        object_face_player(obj);
    } else if (obj->hits > (short)0) {
        anim_run(scrap_robo_script, obj);
        switch (anim_cmd) {
        case 1:
            hit = (unsigned short)layer_render(obj, 1, 1);
            obj->y += push_y;
            object_set_frame(obj, obj->frame);
            if (hit & MET_FLOOR) {
                if (obj->state.b.s2) {
                    obj->state.b.s2 = 0;
                    obj->anim_step++;
                } else {
                    obj->frame = &stage_frames[press_set + 3];
                    obj->speed_y = -3;
                    obj->state.b.s2 = 1;
                    scrap_robo_burst(obj);
                }
            }
            object_hurt_player(me);
            break;
        case 9:
            hit = (unsigned short)layer_render(obj, 1, 3);
            obj->speed_x = push_x;
            object_save_box(obj);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[press_set + 11]);
            if (!(hit & MET_FLOOR))
                anim_goto(scrap_robo_script, obj, 0x8003);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 8:
            if (anim_cmd != (unsigned short)5)
                object_face_player(me);
            me->speed_y = 0;
            hit = (unsigned short)layer_render(me, 1, 3);
            me->speed_x = push_x;
            object_save_box(me);
            me->x += push_x;
            me->y += push_y;
            if (!me->state.b.s0) {
                me->timer++;
                me->timer &= 7;
                if (me->timer < (short)4)
                    me->frame = &stage_frames[press_set + 3];
                else
                    me->frame = &stage_frames[press_set + 4];
            }
            object_set_frame(me, me->frame);
            if (!(hit & MET_FLOOR))
                anim_goto(scrap_robo_script, me, 0x8003);
            if (anim_cmd == (unsigned short)4) {
                object_set_frame(me, &stage_frames[press_set + 3]);
                me->steps++;
                if (me->steps > (short)24) {
                    me->steps = 0;
                    me->anim_step++;
                }
            } else if (anim_cmd == (unsigned short)3) {
                object_set_frame(me, &stage_frames[press_set + 3]);
                me->steps++;
                if (me->steps > (short)32) {
                    me->steps = 0;
                    me->anim_step++;
                }
            } else if (anim_cmd == (unsigned short)5) {
                part1->flags.drawn = 1;
                part1->facing.all = me->facing.all;
                me->steps++;
                if (me->steps < (short)12) {
                    part1->x = me->boxes[4];
                    part1->y = me->boxes[5];
                }
                if (me->steps < (short)4)
                    object_set_frame(part1, &stage_frames[press_set + 8]);
                else if (me->steps < (short)7)
                    object_set_frame(part1, &stage_frames[press_set + 9]);
                else if (me->steps < (short)10) {
                    object_set_frame(part1, &stage_frames[press_set + 10]);
                } else {
                    part1->flags.drawn = 0;
                    if (me->facing.b.left)
                        part1->aim_x = -8;
                    else
                        part1->aim_x = 8;
                    part1->aim_y = 0;
                    part1->frame = &stage_frames[press_set + 10];
                    object_spawn(part1, OBJ_SCRAP_ROBO_SHOT);
                    me->steps = 0;
                    me->anim_step++;
                    sound_play(SND_RAY);
                }
            } else if (anim_cmd == (unsigned short)8) {
                if (me->steps < (short)3 || me->steps > (short)8)
                    object_set_frame(me, &stage_frames[press_set + 6]);
                else
                    object_set_frame(me, &stage_frames[press_set + 7]);
                me->steps++;
                if (me->steps >= (short)12) {
                    me->steps = 0;
                    me->anim_step++;
                }
            }
            if (!me->state.b.s0)
                object_hurt_player(me);
            break;
        case 7:
            FLAGS(part1) = 0;
            hit = (unsigned short)layer_render(obj, 1, 1);
            obj->speed_x = 0;
            if (hit & MET_FLOOR) {
                if (AS_INT(stages_done) & DONE(STAGE_CHILL_PENGUIN))
                    obj->hits = 0;
                else if (obj->timer >= obj->bottom - obj->top) {
                    FLAGS(obj) = 0;
                    obj->state.all = 0;
                    FLAGS(part1) = 0;
                } else if (obj->timer == (obj->bottom - obj->top) / 4 && (!obj->state.b.s5)) {
                    spawner.aim_x = 0;
                    spawner.aim_y = -2;
                    spawner.x = obj->x;
                    spawner.y = obj->top + 4;
                    object_spawn(&spawner, OBJ_SMOKE);
                    spawner.x = obj->x - 10;
                    spawner.y = obj->top + 8;
                    object_spawn(&spawner, OBJ_SMOKE);
                    spawner.x = obj->x + 10;
                    spawner.y = obj->top + 8;
                    object_spawn(&spawner, OBJ_SMOKE);
                    obj->state.b.s5 = 1;
                }
                if (!me->state.b.s4) {
                    me->state.b.s4 = 1;
                    me->timer = 0;
                }
                push_y += me->timer;
                me->timer++;
            }
            object_save_box(me);
            me->y += push_y;
            object_set_frame(me, me->frame);
            object_hurt_player(me);
            break;
        case 6:
            obj->steps = 0;
            obj->timer = 0;
            object_face_player(obj);
            break;
        }
    } else {
        object_spawn(obj, OBJ_EXPLOSION);
        scrap_robo_burst(obj);
        FLAGS(obj) = 0;
        obj->state.all = 0;
        FLAGS(part1) = 0;
    }
}
