/* Made by tools/port_enemies.py from match/enemies/boss_bat.c: not to be edited. */
/* Boss bat: stage 3's bat. It hangs rolled up like a bomb, opens its wings and flies at X; once it has
 * touched him it goes back up to the ceiling, folds up, and starts again. It may
 * leave an extra life (3 in 8). */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int probe_dx, boss_bat_set, boss_bat_wings[], scratch;
extern char boss_bat_script[];
extern void object_step(struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "boss_bat.h"

/* its state */
#define flying       s0                 /* at X */
#define rising       s1                 /* back to the ceiling */

void enemy_63_boss_bat(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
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
        if (me->state.b.flying) {
            me->x += me->aim_x;
            me->y += me->aim_y;
            object_step(me);
            if (!me->timer)
                object_aim_at(me, player.x, player.y - 12, 2);
        } else if (me->state.b.rising) {
            push_x = 0;
            push_y = -4;
            probe_dx = -16;
            probe_w = 6;
            if ((unsigned char)(layer_render(me, 1, 0) & MET_CEILING)) {    /* the ceiling */
                me->state.b.rising = 0;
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
            case 1:                     /* opened: flies at X */
                me->state.b.flying = 1;
                object_aim_at(me, player.x, player.y - 12, 2);
                me->timer = 0;
                break;
            case 2:                     /* goes up to the ceiling */
                me->state.b.rising = 1;
                break;
            case 3:                     /* it left its range: on up, for good */
                me->y -= 4;
                break;
            }
        }
        if (AS_INT(me->state) & (BIT(flying) | BIT(rising) | BIT_s2)) {  /* s2 is never set */
            object_set_frame(me, &stage_frames[boss_bat_set + 4 + boss_bat_wings[me->timer >> 1]]);
            me->timer++;
            if (me->timer >= (short)24) {
                me->timer = 0;
                sound_play(SND_BAT_WINGS);
            }
        }
        if (me->x < obj->range_left || me->x > obj->range_right || me->y < obj->check_top
                || me->y > obj->check_bottom) {
            *((unsigned char *)(&me->state)) &= ~(BIT(flying) | BIT(rising));
            anim_goto(boss_bat_script, obj, 0x8001);
        } else if (object_hurt_player(me) != 0 && me->state.b.flying) {
            me->state.b.flying = 0;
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
