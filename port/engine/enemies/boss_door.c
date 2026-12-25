/* Made by tools/port_enemies.py from match/enemies/boss_door.c: not to be edited. */
/* Boss door: the doors before a boss. X walks into one: it opens, he is carried through as the camera slides
 * on, and it shuts behind him; the first one also loads the boss's part of the stage. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int game_flags;                  /* G_ in names.h */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_load_boss[];           /* 13 routines */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char boss_door_script[];
extern int sprites_loaded, scratch, boss_door_set, camera_x;
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
#include "boss_door.h"

void enemy_44_boss_door(struct object *obj)
{
    struct object *me;
    long unused;
    long unused_2;
    short i;
    struct object *lock;

    me = obj;
    lock = &obj[1];
    unused = 0;
    i = 0;
    unused_2 = 0;
    if (!obj->flags.on_screen) {
        if (camera_x - view_left - 32 <= obj->spawn_x && camera_x + view_right + 0x15F >= obj->spawn_x
                && camera_y - 32 <= me->spawn_y && camera_y + 0xE7 >= me->spawn_y) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 68, &stage_frames[boss_door_set], 0);
            me->steps = 0;
            me->x = me->spawn_x - 8;
            me->y = me->spawn_y - 16;
            me->spawn_facing = 0;
            object_set_frame(me, HOST(obj->frame));
            object_spawn_at(lock, me, 0, 0, &stage_frames[boss_door_set + 3]);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
        }
    } else {
        object_save_box(me);
        anim_run(boss_door_script, me);
        switch (anim_cmd) {
        case 1:                         /* X touches it: he stops, and it starts */
            if (hitbox_collide(&player, obj) != 0) {
                camera_free = 0;
                obj->steps = 0;
                (*(unsigned char *)&game_flags) |= G_HELD;
                me->anim_step++;
                player.type = XT_SHOW;
            }
            return;
        case 8:                         /* its blocks go from the map, so that X can pass */
            map_copy_area(me->range_left, obj->check_top, 2, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            if (stage == STAGE_SIGMA_2)
                map_copy_area(me->range_left, me->check_top, 2, 3, obj->spawn_x - 8, me->spawn_y - 16, 2);
            return;
        case 14:                        /* its first step open */
            sound_play(SND_DOOR_OPENS);
            break;
        case 3:                         /* the stage's right end moves on to the next room's */
            *((int *)INTO((stage_scroll + 28))) = me->spawn_x + 0x148;
            return;
        case 4:                         /* the camera slides there, and X with it */
            camera_sliding = 1;
            camera_target_x = obj->spawn_x + 8;
            player.type = XT_DOOR;
            return;
        case 5:                         /* till the camera is there */
            if (camera_sliding) {
                me->steps++;
                if (AS_INT(obj->steps) & 0x3)
                    player.x += (AS_INT(me->spawn_facing) & 0x80) ? (-1) : (1);
                object_set_frame(&player, HOST(player.frame));
            } else {
                me->anim_step++;
            }
            return;
        case 2:                         /* the stage's left end is the door now */
            *((int *)INTO((stage_scroll + 24))) = me->spawn_x + 8;
            return;
        case 6:                         /* X is through: it moves on by a block, to shut there */
            me->x += 16;
            object_set_frame(me, HOST(obj->frame));
            lock->x += 16;
            object_set_frame(lock, HOST(lock->frame));
            if (AS_INT((*(unsigned char *)&game_flags)) & G_AT_BOSS) {
                sound_play(SND_DOOR_SHUTS);
                return;
            }
            sound_play(SND_DOOR_OPENS);
            break;
        case 9:                         /* its blocks are put back in the map */
            map_copy_area(me->range_right + 1, me->check_top, 2, 3, me->spawn_x - 8, me->spawn_y - 16, 1);
            if (stage == STAGE_SIGMA_2)
                map_copy_area(obj->range_right + 1, me->check_top, 2, 3, obj->spawn_x - 8, me->spawn_y - 16,
                        2);
            return;
        case 7:                         /* the end: X can move; the first door loads what comes next */
            for (i = 0; (unsigned short)i < type_slots[obj->type]; i++) {
                *((unsigned short *)(&obj[(unsigned short)i].flags)) = 0;
                obj[(unsigned short)i].state.all = 0;
            }
            if ((!(AS_INT((*(unsigned char *)&game_flags)) & G_AT_BOSS))
                && stage < (unsigned short)STAGE_SIGMA_1)
                sprites_loaded = GAME(stage_load_boss[stage]);
            (*(unsigned char *)&game_flags) |= G_AT_BOSS;
            player.type = XT_PLAY;
            game_flags &= NOT16(G_HELD);
            return;
        case 12:                        /* its lock blinks, or turns */
            lock->flags.drawn = 1;
            return;
        case 13:                        /* the lock goes */
            lock->flags.drawn = 0;
            return;
        case 10:                        /* it is drawn again */
            me->flags.drawn = 1;
            return;
        case 11:                        /* it is quite open: not drawn */
            me->flags.drawn = 0;
            return;
        }
    }
}
