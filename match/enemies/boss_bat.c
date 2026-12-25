/* Boss bat: stage 3's bat, with a bomb. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int probe_dx, boss_bat_set, dword_140C28[], scratch;
extern char boss_bat_script[];
extern void object_step(struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* stage 3's bat, with a bomb */
void enemy_63_boss_bat(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 99, &stage_frames[boss_bat_set], 2);
            me->state.all = 0;
            *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
            FLAGS_LOW(me) &= F_IN_USE;
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 1;
            me->y += 8;
            object_set_frame(me, &stage_frames[boss_bat_set]);
            obj->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s0) {
            me->x += me->aim_x;
            me->y += me->aim_y;
            object_step(me);
            if (!me->timer)
                object_aim_at(me, player.x, player.y - 12, 2);
        } else if (me->state.b.s1) {
            push_x = 0;
            push_y = -4;
            probe_dx = -16;
            probe_w = 6;
            if ((unsigned char)(layer_render(me, 1, 0) & 0x20)) {
                me->state.b.s1 = 0;
                me->y += 8;
                obj->anim_step++;
            }
            me->x += push_x;
            me->y += push_y;
            if (!me->flags.drawn)
                FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        } else {
            anim_run(boss_bat_script, obj);
            switch (anim_cmd) {
            case 1:
                me->state.b.s0 = 1;
                object_aim_at(me, player.x, player.y - 12, 2);
                me->timer = 0;
                break;
            case 2:
                me->state.b.s1 = 1;
                break;
            case 3:
                me->y -= 4;
                break;
            }
        }
        if (AS_INT(me->state) & 0x7) {
            object_set_frame(me, &stage_frames[boss_bat_set + 4 + dword_140C28[me->timer >> 1]]);
            me->timer++;
            if (me->timer >= (short)24) {
                me->timer = 0;
                sound_play(SND_BAT_WINGS);
            }
        }
        if (me->x < obj->range_left || me->x > obj->range_right || me->y < obj->check_top
                || me->y > obj->check_bottom) {
            *((unsigned char *)(&me->state)) &= ~3;
            anim_goto(boss_bat_script, obj, 0x8001);
        } else if (object_hurt_player(me) != 0 && me->state.b.s0) {
            me->state.b.s0 = 0;
            obj->anim_step++;
        }
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        if (((long)(rand() & 0xFF)) < 96)
            object_spawn(me, OBJ_EXTRA_LIFE);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        me->state.all = 0;
    }
}
