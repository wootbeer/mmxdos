/* Made by tools/port_enemies.py from match/enemies/cannon.c: not to be edited. */
/* Cannon: a standing cannon (stage 5). Turns to X and fires discs; beaten, its wreck smokes for a while. */
#include "enemy.h"

extern unsigned char game_flags;        /* G_ in names.h */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int anim_frame;                  /* the frame anim_run chose */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int disc_set, scratch;
extern char cannon_script[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
#include "cannon.h"

/* it is gone once the boss's part of the stage is loaded */
void enemy_69_cannon(struct object *obj)
{
    struct object *me;

    me = obj;
    if (((unsigned char)(game_flags & G_AT_BOSS)) != 0) {
        FLAGS(me) = 0;
        me->state.all = 0;
    }
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, obj->type, &stage_frames[disc_set], 7);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 3;
            me->damage = 3;
        }
    } else if (me->hits > (short)0) {
        anim_run(cannon_script, obj);
        switch (anim_cmd) {
        case 0x7FFF:                    /* the next frame */
            object_set_frame(me, &stage_frames[anim_args + (*((int *)INTO(anim_frame)))]);
            break;
        case 1:                         /* turned: the frame, the other way round */
            me->facing.all ^= LEFT;
            object_set_frame(me, &stage_frames[anim_args + (*((int *)INTO(anim_frame)))]);
            break;
        case 2:                         /* the first shot comes sooner */
            object_set_frame(me, &stage_frames[disc_set]);
            me->steps = 32;
            break;
        case 3:                         /* waits; turns if X is behind it */
            object_set_frame(me, &stage_frames[disc_set]);
            if (player.x < me->x && (!me->facing.b.left) || player.x >= me->x && me->facing.b.left) {
                anim_goto(cannon_script, obj, 0x8002); /* turns */
            } else {
                me->steps++;
                if (me->steps > (short)40)
                    obj->anim_step++;
            }
            break;
        case 4:                         /* fires */
            spawner.x = me->points[4];
            spawner.y = me->points[5];
            spawner.facing.all = me->facing.all;
            spawner.aim_x = 0;
            spawner.aim_y = 0;
            object_spawn(&spawner, OBJ_SMOKE);
            spawner.aim_x = (me->facing.b.left) ? (-4) : (4);
            object_spawn(&spawner, OBJ_CANNON_DISC);
            me->steps = 0;
            break;
        }
        object_hurt_player(me);
    } else {
        object_set_frame(me, &stage_frames[disc_set + 9]);
        if (!me->flags.spent) {
            object_spawn(me, OBJ_EXPLOSION);
            me->flags.spent = 1;
            me->steps = 0;
            spawner.x = me->points[4];
            spawner.y = me->points[5];
            spawner.aim_x = (rand() & 0xF) - 8;
            spawner.aim_y = (rand() & 3) - 6;
            KEEP(spawner.frame, &stage_frames[disc_set + 10]);
            object_spawn(&spawner, OBJ_DEBRIS_FALLING);
            spawner.aim_x = (rand() & 0xF) - 8;
            spawner.aim_y = (rand() & 3) - 6;
            KEEP(spawner.frame, &stage_frames[disc_set + 11]);
            object_spawn(&spawner, OBJ_DEBRIS_FALLING);
            spawner.aim_x = (rand() & 0xF) - 8;
            spawner.aim_y = (rand() & 3) - 6;
            KEEP(spawner.frame, &stage_frames[disc_set + 12]);
            object_spawn(&spawner, OBJ_DEBRIS_FALLING);
        }
        if (me->steps < (short)0x80) {
            me->steps++;
            if (!(AS_INT(me->steps) & 0x3)) {
                spawner.x = me->points[4];
                spawner.y = me->points[5];
                spawner.aim_x = (rand() & 6) - 4;
                spawner.aim_y = 3;
                object_spawn(&spawner, OBJ_SMOKE);
            }
        }
        me->flags.shootable = 0;
    }
}
