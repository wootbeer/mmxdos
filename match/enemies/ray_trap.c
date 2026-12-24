/* Ray trap: fires a ray when a sensor (0x3E, 0x3F) sees X. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned char game_flags;        /* 8: the camera is held (objects aren't spawned or removed) */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char ray_trap_script[];
extern int fuse_set, flash_type;
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* fires a ray when a sensor (0x3E, 0x3F) sees X */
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
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(me, obj, 61, &stage_frames[fuse_set], 1);
            FLAGS_LOW(me) |= 0x8B;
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
        case 2:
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
                    spawner.frame = &stage_frames[fuse_set + 4];
                else if (aim_x == 0)
                    spawner.frame = &stage_frames[fuse_set + 2];
                else if (aim_y == 0)
                    spawner.frame = &stage_frames[fuse_set + 6];
                else if (((aim_x < 0) ? (-aim_x) : (aim_x)) > ((aim_y < 0) ? (-aim_y) : (aim_y)))
                    spawner.frame = &stage_frames[fuse_set + 5];
                else if (((aim_x < 0) ? (-aim_x) : (aim_x)) < ((aim_y < 0) ? (-aim_y) : (aim_y)))
                    spawner.frame = &stage_frames[fuse_set + 3];
                object_spawn(&spawner, 43);
                sound_play(90);
            }
            break;
        case 3:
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
            object_set_frame(me, me->frame);
            me->timer++;
            if (me->timer > (short)15)
                me->timer = 0;
            me->steps--;
            if (me->steps < (short)1) {
                me->steps = 1;
                if (AS_INT(game_flags) & 0x10) {
                    if (((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) < 0xA0)
                        me->anim_step++;
                }
            }
            break;
        }
        object_hurt_player(me);
    }
}
