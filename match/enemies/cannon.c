/* Cannon: a standing cannon (stage 5). */
#include "enemy.h"

extern unsigned char game_flags;        /* 8: the camera is held (objects aren't spawned or removed) */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int anim_frame;                  /* the frame anim_run chose */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int disc_set, flash_type;
extern char cannon_script[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);

/* a standing cannon (stage 5) */
void enemy_69_cannon(struct object *obj)
{
    struct object *me;

    me = obj;
    if (((unsigned char)(game_flags & 0x4)) != 0) {
        FLAGS(me) = 0;
        me->state.all = 0;
    }
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(me, obj, obj->type, &stage_frames[disc_set], 7);
            FLAGS_LOW(me) |= 0x8A;
            me->weapon = 3;
            me->damage = 3;
        }
    } else if (me->hits > (short)0) {
        anim_run(cannon_script, obj);
        switch (anim_cmd) {
        case 0x7FFF:
            object_set_frame(me, &stage_frames[anim_args + (*((int *)anim_frame))]);
            break;
        case 1:
            me->facing.all ^= 0x80;
            object_set_frame(me, &stage_frames[anim_args + (*((int *)anim_frame))]);
            break;
        case 2:
            object_set_frame(me, &stage_frames[disc_set]);
            me->steps = 32;
            break;
        case 3:
            object_set_frame(me, &stage_frames[disc_set]);
            if (player.x < me->x && (!me->facing.b.left) || player.x >= me->x && me->facing.b.left) {
                anim_goto(cannon_script, obj, 0x8002);
            } else {
                me->steps++;
                if (me->steps > (short)40)
                    obj->anim_step++;
            }
            break;
        case 4:
            spawner.x = me->boxes[4];
            spawner.y = me->boxes[5];
            spawner.facing.all = me->facing.all;
            spawner.aim_x = 0;
            spawner.aim_y = 0;
            object_spawn(&spawner, 4);
            spawner.aim_x = (me->facing.b.left) ? (-4) : (4);
            object_spawn(&spawner, 83);
            me->steps = 0;
            break;
        }
        object_hurt_player(me);
    } else {
        object_set_frame(me, &stage_frames[disc_set + 9]);
        if (!me->flags.f4) {
            object_spawn(me, 0);
            me->flags.f4 = 1;
            me->steps = 0;
            spawner.x = me->boxes[4];
            spawner.y = me->boxes[5];
            spawner.aim_x = (rand() & 0xF) - 8;
            spawner.aim_y = (rand() & 3) - 6;
            spawner.frame = &stage_frames[disc_set + 10];
            object_spawn(&spawner, 40);
            spawner.aim_x = (rand() & 0xF) - 8;
            spawner.aim_y = (rand() & 3) - 6;
            spawner.frame = &stage_frames[disc_set + 11];
            object_spawn(&spawner, 40);
            spawner.aim_x = (rand() & 0xF) - 8;
            spawner.aim_y = (rand() & 3) - 6;
            spawner.frame = &stage_frames[disc_set + 12];
            object_spawn(&spawner, 40);
        }
        if (me->steps < (short)0x80) {
            me->steps++;
            if (!(AS_INT(me->steps) & 0x3)) {
                spawner.x = me->boxes[4];
                spawner.y = me->boxes[5];
                spawner.aim_x = (rand() & 6) - 4;
                spawner.aim_y = 3;
                object_spawn(&spawner, 4);
            }
        }
        me->flags.f1 = 0;
    }
}
