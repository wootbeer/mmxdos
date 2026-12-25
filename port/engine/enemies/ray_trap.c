/* Made by tools/port_enemies.py from match/enemies/ray_trap.c: not to be edited. */
/* Ray Trap: it hovers, and fires a ray at X once a sensor (0x3E, 0x3F) sees him within 160 pixels of
 * it, but not upward. Shots don't hurt it: its hits are never looked at. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned char game_flags;        /* G_ in names.h */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char ray_trap_script[];
extern int fuse_set, scratch;
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "ray_trap.h"

void enemy_3D_ray_trap(struct object *obj)
{
    struct object *me;
    long aim_y;
    long aim_x;

    me = obj;
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 61, &stage_frames[fuse_set], 1);
            FLAGS_LOW(me) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 0;
            me->hits = 1;
            me->damage = 1;
            me->steps = 0;
            me->timer = 0;
        }
    } else {
        object_save_box(me);
        anim_run(ray_trap_script, obj);
        switch (anim_cmd) {
        case 2:                     /* fires at X, in the picture nearest to the slant */
            me->steps = 4;
            object_aim_at(me, player.x, player.y, 2);
            if (AS_INT(obj->step_x) & 0x80)
                obj->aim_x += obj->dir_x;
            if (AS_INT(obj->step_y) & 0x80)
                obj->aim_y += obj->dir_y;
            aim_x = obj->aim_x;
            aim_y = obj->aim_y;
            if (aim_y >= 0) {
                spawner.x = me->x;
                spawner.y = me->y;
                spawner.aim_x = aim_x;
                spawner.aim_y = aim_y;
                spawner.facing.all = (aim_x < 0) ? (-0x80) : (0);
                if (((aim_x < 0) ? (-aim_x) : (aim_x)) == ((aim_y < 0) ? (-aim_y) : (aim_y)))
                    KEEP(spawner.frame, &stage_frames[fuse_set + 4]);
                else if (aim_x == 0)
                    KEEP(spawner.frame, &stage_frames[fuse_set + 2]);
                else if (aim_y == 0)
                    KEEP(spawner.frame, &stage_frames[fuse_set + 6]);
                else if (((aim_x < 0) ? (-aim_x) : (aim_x)) > ((aim_y < 0) ? (-aim_y) : (aim_y)))
                    KEEP(spawner.frame, &stage_frames[fuse_set + 5]);
                else if (((aim_x < 0) ? (-aim_x) : (aim_x)) < ((aim_y < 0) ? (-aim_y) : (aim_y)))
                    KEEP(spawner.frame, &stage_frames[fuse_set + 3]);
                object_spawn(&spawner, OBJ_RAY_TRAP_RAY);
                sound_play(SND_RAY);
            }
            break;
        case 3:                     /* bobs, till a sensor sees X */
            if (AS_INT(me->timer) & 0x1) {
                if (me->timer < (short)4 || me->timer > (short)11)
                    me->aim_y = 1;
                else
                    me->aim_y = -1;
            } else {
                me->aim_y = 0;
            }
            me->speed_y = me->aim_y;
            me->y += me->speed_y;
            object_set_frame(me, HOST(me->frame));
            me->timer++;
            if (me->timer > (short)15)
                me->timer = 0;
            me->steps--;
            if (me->steps < (short)1) {
                me->steps = 1;
                if (AS_INT(game_flags) & G_SEEN) {
                    if (((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) < 0xA0)
                        me->anim_step++;
                }
            }
            break;
        }
        object_hurt_player(me);
    }
}
