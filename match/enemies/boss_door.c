/* Boss door: the doors before a boss. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int game_flags;                  /* 8: the camera is held (objects aren't spawned or removed) */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_load_boss[];           /* 13 routines */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char boss_door_script[];
extern int sprites_loaded, flash_type, boss_door_set, camera_x;
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int band, int count, short set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);

/* the doors before a boss */
void enemy_44_boss_door(struct object *obj)
{
    struct object *me;
    long got3;
    long got7;
    short i;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
    got3 = 0;
    i = 0;
    got7 = 0;
    if (!obj->flags.on_screen) {
        if (camera_x - 32 <= obj->spawn_x && camera_x + 0x15F >= obj->spawn_x
                && camera_y - 32 <= me->spawn_y && camera_y + 0xE7 >= me->spawn_y) {
            flash_type = me->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(me, obj, 68, &stage_frames[boss_door_set], 0);
            me->steps = 0;
            me->x = me->spawn_x - 8;
            me->y = me->spawn_y - 16;
            me->spawn_facing = 0;
            object_set_frame(me, obj->frame);
            object_spawn_at(part1, me, 0, 0, &stage_frames[boss_door_set + 3]);
            FLAGS_LOW(me) |= 0x88;
        }
    } else {
        object_save_box(me);
        anim_run(boss_door_script, me);
        switch (anim_cmd) {
        case 1:
            if (hitbox_collide(&player, obj) != 0) {
                camera_free = 0;
                obj->steps = 0;
                (*(unsigned char *)&game_flags) |= 8;
                me->anim_step++;
                player.type = 13;
            }
            return;
        case 8:
            map_copy_area(me->range_left, obj->check_top, 2, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            if (stage == 10)
                map_copy_area(me->range_left, me->check_top, 2, 3, obj->spawn_x - 8, me->spawn_y - 16, 2);
            return;
        case 14:
            sound_play(61);
            break;
        case 3:
            *((int *)(stage_scroll + 28)) = me->spawn_x + 0x148;
            return;
        case 4:
            camera_sliding = 1;
            camera_target_x = obj->spawn_x + 8;
            player.type = 19;
            return;
        case 5:
            if (camera_sliding) {
                me->steps++;
                if (AS_INT(obj->steps) & 0x3)
                    player.x += (AS_INT(me->spawn_facing) & 0x80) ? (-1) : (1);
                object_set_frame(&player, player.frame);
            } else {
                me->anim_step++;
            }
            return;
        case 2:
            *((int *)(stage_scroll + 24)) = me->spawn_x + 8;
            return;
        case 6:
            me->x += 16;
            object_set_frame(me, obj->frame);
            part1->x += 16;
            object_set_frame(part1, part1->frame);
            if (AS_INT((*(unsigned char *)&game_flags)) & 0x4) {
                sound_play(62);
                return;
            }
            sound_play(61);
            break;
        case 9:
            map_copy_area(me->range_right + 1, me->check_top, 2, 3, me->spawn_x - 8, me->spawn_y - 16, 1);
            if (stage == 10)
                map_copy_area(obj->range_right + 1, me->check_top, 2, 3, obj->spawn_x - 8, me->spawn_y - 16,
                        2);
            return;
        case 7:
            for (i = 0; (unsigned short)i < type_slots[obj->type]; i++) {
                *((unsigned short *)(&obj[(unsigned short)i].flags)) = 0;
                obj[(unsigned short)i].state.all = 0;
            }
            if ((!(AS_INT((*(unsigned char *)&game_flags)) & 0x4)) && stage < (unsigned short)9)
                sprites_loaded = ((int (*)()) stage_load_boss[stage])();
            (*(unsigned char *)&game_flags) |= 4;
            player.type = 3;
            game_flags &= 0xFFF7;
            return;
        case 12:
            part1->flags.drawn = 1;
            return;
        case 13:
            part1->flags.drawn = 0;
            return;
        case 10:
            me->flags.drawn = 1;
            return;
        case 11:
            me->flags.drawn = 0;
            return;
        }
    }
}
