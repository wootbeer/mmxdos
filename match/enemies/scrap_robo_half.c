/* Scrap robo half: a broken one, crawling. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern char scrap_robo_half_script[];
extern int press_set;
extern int scrap_robo_half_burst();
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void object_save_box(struct object *obj);

/* a broken one, crawling */
void enemy_4F_scrap_robo_half(struct object *obj)
{
    long hurt;
    long hit;
    struct object *me;

    me = obj;
    hurt = 0;
    if (!me->flags.on_screen) {
        FLAGS(me) = 0;
        FLAGS_LOW(me) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_IN_USE | F_ON_SCREEN;
        me->state.all = 0;
        me->facing.all = 0x80;
        me->weapon = 1;
        me->hits = 12;
        me->damage = 3;
        object_set_frame(me, &stage_frames[press_set + 16]);
        me->anim_step = 0;
    } else if (me->hits > (short)0) {
        anim_run(scrap_robo_half_script, me);
        switch (anim_cmd) {
        case 1:
            hit = (unsigned short)layer_render(me, 1, 1);
            me->speed_x = 0;
            me->y += push_y;
            object_set_frame(me, me->frame);
            if (hit & MET_FLOOR) {
                if (me->state.b.s2) {
                    me->state.b.s2 = 0;
                    me->anim_step++;
                } else {
                    me->speed_y = -3;
                    me->state.b.s2 = 1;
                    scrap_robo_half_burst(me);
                }
            }
            object_hurt_player(me);
            break;
        case 2:
            me->speed_y = 0;
            hit = (unsigned short)layer_render(me, 1, 3);
            me->speed_x = push_x;
            object_save_box(me);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, me->frame);
            if (!(hit & MET_FLOOR))
                me->anim_step++;
            break;
        case 7:
            hit = (unsigned short)layer_render(me, 1, 1);
            me->speed_x = 0;
            if (hit & MET_FLOOR || me->state.b.s4) {
                if (AS_INT(stages_done) & DONE(STAGE_CHILL_PENGUIN))
                    me->hits = 0;
                else if (me->timer >= me->bottom - me->top) {
                    FLAGS(me) = 0;
                    me->state.all = 0;
                } else if (me->timer == (me->bottom - me->top) / 4 && (!me->state.b.s5)) {
                    spawner.aim_x = 0;
                    spawner.aim_y = -2;
                    spawner.x = me->x;
                    spawner.y = me->top + 14;
                    object_spawn(&spawner, OBJ_SMOKE);
                    spawner.x = me->x - 10;
                    spawner.y = me->top + 18;
                    object_spawn(&spawner, OBJ_SMOKE);
                    spawner.x = me->x + 10;
                    spawner.y = me->top + 18;
                    object_spawn(&spawner, OBJ_SMOKE);
                    me->state.b.s5 = 1;
                }
                me->state.b.s4 = 1;
                push_y += me->timer;
                me->timer++;
            }
            object_save_box(me);
            me->y += push_y;
            object_set_frame(me, me->frame);
            object_hurt_player(me);
            break;
        }
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        scrap_robo_half_burst(me);
        FLAGS(me) = 0;
        me->state.all = 0;
    }
}
