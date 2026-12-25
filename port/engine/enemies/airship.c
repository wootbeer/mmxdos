/* Made by tools/port_enemies.py from match/enemies/airship.c: not to be edited. */
/* Airship: Storm Eagle's airship: carries X up to it, then breaks off the stage's map. */
#define NAMES_FEW
#include "enemy.h"
#define OBJ_EXPLOSION 0
#define OBJ_DEBRIS_FALLING 0x28
#define OBJ_AIRSHIP_BLAST 0x54

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned char game_flags;        /* G_ in names.h */
extern int restart_x;                   /* where X comes back after losing a life */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int ship_set;                    /* the stage's first frames for the battleship's parts */
extern int stage_load_boss[];           /* 13 routines */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char airship_script[];
extern int restart_y, camera_target_y, sprites_loaded, dust_set, scratch;
extern unsigned short camera_free_y, camera_sliding_y;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_save_box(struct object *obj);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
#include "airship.h"

/* Storm Eagle's state */
#define ready           s15             /* he may start */

/* Storm Eagle's airship: carries X up to it, then breaks off the stage's map */
void enemy_6A_airship(struct object *obj)
{
    struct object *me;
    struct object *eagle;               /* Storm Eagle, the next in the list */

    me = obj;
    eagle = &obj[1];
    if (!me->flags.on_screen) {
        if ((!(AS_INT(game_flags) & G_AT_BOSS)) && spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, 11, 3);
            object_reset(me, obj, 0x6A, &stage_frames[ship_set + 1], 0);
            FLAGS(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN | F_LIST_0;
            me->state.all = 0;
            me->speed_x = 0;
            me->speed_y = 0;
            me->weapon = 5;
            obj->anim_step = 0;
        }
    } else {
        anim_run(airship_script, obj);
        switch (anim_cmd) {
        case 1:                         /* waits for X to step on */
            if (me->flags.ridden) {
                game_flags |= G_HALFWAY | G_AT_BOSS;
                restart_x = 0x1688;
                restart_y = 0;
                camera_free = 0;
                camera_free_y = 0;
                *((int *)INTO((stage_scroll + 24))) = 0x1600;
                camera_sliding = 1;
                camera_target_x = obj->range_left;
                camera_sliding_y = 1;
                camera_target_y = obj->check_top;
                player.type = XT_SHOW;
                player.flags.list_0 = 1;
                player.speed_x = 0;
                player.speed_y = 0;
                player.anim_step = 0;
                me->timer = 0;
                obj->anim_step++;
            }
            object_save_box(me);
            object_set_frame(me, &stage_frames[ship_set + 1]);
            break;
        case 2:                         /* up to the ship; then the map there */
            if (obj->check_bottom + 1 < me->bottom) {
                me->y -= 2;
                player.y -= 2;
                object_save_box(me);
                object_set_frame(me, &stage_frames[ship_set + 1]);
            } else if ((!camera_sliding) && (!camera_sliding_y)) {
                sprites_loaded = GAME(stage_load_boss[stage]);
                camera_sliding_y = 1;
                camera_target_y = obj->check_top - 0x78;
                player.y = obj->check_top + 48 - HOST(player.frame)->bottom;
                player.x = obj->range_left + 96;
                FLAGS(me) &= ~(F_SOLID | F_DRAWN | F_LIST_0);
                me->left = obj->range_left + 0x98;
                me->right = obj->range_left + 0xA8;
                me->points[0] = obj->range_left + 0x498;
                me->points[1] = obj->range_left + 0x4A8;
                obj->anim_step++;
            }
            object_set_frame(&player, x_frames);
            break;
        case 3:                         /* waits for the camera */
            if (!camera_sliding_y)
                obj->anim_step++;
            return;
        case 4:                         /* the map goes back, a column each way at a time, blowing up */
            me->steps++;
            if (!(AS_INT(me->steps) & 0x3)) {
                map_copy_area(me->points[0], 0, 1, 20, me->left, 0, 1);
                map_copy_area(me->points[1], 0, 1, 20, me->right, 0, 1);
                spawner.x = (rand() & 7) + me->left - 4;
                spawner.y = (rand() & 0x1F) + 0x80;
                spawner.aim_x = (rand() & 0xF) - 8;
                spawner.aim_y = (rand() & 3) - 6;
                KEEP(spawner.frame, &stage_frames[dust_set + rand() % 7]);
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                spawner.x = (rand() & 7) + me->left - 4;
                spawner.y = (rand() & 0x1F) + 0xA0;
                spawner.aim_x = (rand() & 0xF) - 8;
                spawner.aim_y = (rand() & 3) - 6;
                KEEP(spawner.frame, &stage_frames[dust_set + rand() % 7]);
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                spawner.x = (rand() & 7) + me->right - 4;
                spawner.y = (rand() & 0x1F) + 0x80;
                spawner.aim_x = (rand() & 0xF) - 8;
                spawner.aim_y = (rand() & 3) - 6;
                KEEP(spawner.frame, &stage_frames[dust_set + rand() % 7]);
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                spawner.x = (rand() & 7) + me->right - 4;
                spawner.y = (rand() & 0x1F) + 0xA0;
                spawner.aim_x = (rand() & 0xF) - 8;
                spawner.aim_y = (rand() & 3) - 6;
                KEEP(spawner.frame, &stage_frames[dust_set + rand() % 7]);
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                me->left -= 16;
                me->points[0] -= 16;
                me->right += 16;
                me->points[1] += 16;
                spawner.x = (rand() & 0xF) + me->right - 8;
                spawner.y = (rand() & 0x1F) + 0xA0;
                object_spawn(&spawner, OBJ_EXPLOSION);
                if (me->left < player.x)
                    player.flags.list_0 = 0;
                if (me->steps >> 2 > 9) {
                    map_copy_area(0x1A00, 0, 48, 20, 0x1600, 0, 1);
                    me->steps = 0;
                    obj->anim_step++;
                }
            } else if (((short)(me->steps & 3)) == (short)1) {
                spawner.x = (rand() & 7) + me->left - 4;
                spawner.y = 0x80;
                object_spawn(&spawner, OBJ_AIRSHIP_BLAST);
                spawner.x = (rand() & 7) + me->right - 4;
                spawner.y = 0x80;
                object_spawn(&spawner, OBJ_AIRSHIP_BLAST);
                spawner.x = (rand() & 7) + me->left - 4;
                spawner.y = 0xA0;
                object_spawn(&spawner, OBJ_AIRSHIP_BLAST);
                spawner.x = (rand() & 7) + me->right - 4;
                spawner.y = 0xA0;
                object_spawn(&spawner, OBJ_AIRSHIP_BLAST);
                spawner.x = (rand() & 7) + me->left - 4;
                spawner.y = 0xC0;
                object_spawn(&spawner, OBJ_AIRSHIP_BLAST);
                spawner.x = (rand() & 7) + me->right - 4;
                spawner.y = 0xC0;
                object_spawn(&spawner, OBJ_AIRSHIP_BLAST);
                spawner.x = (rand() & 0xF) + me->left - 8;
                spawner.y = (rand() & 0x1F) + 0x80;
                object_spawn(&spawner, OBJ_EXPLOSION);
            } else if (((short)(me->steps & 3)) == (short)2) {
                spawner.x = (rand() & 0xF) + me->right - 8;
                spawner.y = (rand() & 0x1F) + 0x80;
                object_spawn(&spawner, OBJ_EXPLOSION);
            } else if (((short)(me->steps & 3)) == (short)3) {
                spawner.x = (rand() & 0xF) + me->left - 8;
                spawner.y = (rand() & 0x1F) + 0xA0;
                object_spawn(&spawner, OBJ_EXPLOSION);
            }
            return;
        case 5:                         /* and Storm Eagle may start */
            me->steps++;
            if (me->steps > (short)32) {
                FLAGS(me) = 0;
                eagle->state.b.ready = 1;
            }
            break;
        }
    }
}
