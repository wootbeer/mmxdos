/* Airship door: the boss door of stage 5.
 * Not here yet, as they don't match: enemy_6E_eagle_arena. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int type_slots[];                /* objects in a group, by type */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned char game_flags;        /* 8: the camera is held (objects aren't spawned or removed) */
extern char airship_door_script[];
extern int camera_x, flash_type, boss_door_set;
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void camera_update(int push_y), camera_slide_x(void), camera_slide_y(void);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern short spawn_in_view(struct object *spot);

/* the boss door of stage 5 */
void enemy_6D_airship_door(struct object *obj)
{
    long got5;
    struct object *part1;

    part1 = &obj[1];
    got5 = 0;
    if (!obj->flags.on_screen) {
        if ((!(AS_INT(game_flags) & 0x4)) && spawn_in_view(obj) != 0) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(obj, obj, 0x6D, &stage_frames[boss_door_set], 0);
            obj->steps = 0;
            obj->x = obj->spawn_x - 8;
            obj->y = obj->spawn_y - 16;
            obj->facing.all = 0;
            object_set_frame(obj, obj->frame);
            object_spawn_at(part1, obj, 0, 0, &stage_frames[boss_door_set + 3]);
            FLAGS_LOW(obj) |= 0x88;
        }
    } else {
        object_save_box(obj);
        anim_run(airship_door_script, obj);
        switch (anim_cmd) {
        case 1:
            if (hitbox_collide(&player, obj) != 0) {
                obj->steps = 0;
                obj->anim_step++;
                player.type = 13;
            }
            break;
        case 5:
            map_copy_area(obj->range_left, obj->check_top, 1, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            break;
        case 11:
            sound_play(61);
            break;
        case 2:
            camera_sliding = 1;
            camera_target_x = camera_x;
            player.type = 19;
            obj->steps = 0;
            break;
        case 3:
            if ((obj->steps++) < (short)54) {
                if (AS_INT(obj->steps) & 0x3)
                    player.x += (AS_INT(obj->spawn_facing) & 0x80) ? (-1) : (1);
                object_set_frame(&player, player.frame);
                camera_update(0);
                camera_sliding = 1;
                camera_target_x = camera_x;
            } else {
                obj->anim_step++;
            }
            break;
        case 6:
            map_copy_area(obj->range_right, obj->check_top, 1, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            break;
        case 4:
            for (got5 = 0; (unsigned short)got5 < type_slots[obj->type]; got5++) {
                *((unsigned short *)(&obj[(unsigned short)got5].flags)) = 0;
                obj[(unsigned short)got5].state.all = 0;
            }
            player.type = 3;
            break;
        case 9:
            part1->flags.drawn = 1;
            break;
        case 10:
            part1->flags.drawn = 0;
            break;
        case 7:
            obj->flags.drawn = 1;
            break;
        case 8:
            obj->flags.drawn = 0;
            break;
        default:
            break;
        }
    }
}
