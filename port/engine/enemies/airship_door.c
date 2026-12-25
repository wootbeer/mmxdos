/* Made by tools/port_enemies.py from match/enemies/airship_door.c: not to be edited. */
/* The boss door of stage 5, on the airship, and what comes after it: the camera's way to Storm Eagle's
 * arena. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern unsigned char game_flags;        /* G_ in names.h */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int type_slots[];                /* objects in a group, by type */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char eagle_arena_script[], airship_door_script[];
extern unsigned short camera_free_y, camera_sliding_y;
extern int camera_target_y, camera_x, scratch, boss_door_set;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_save_box(struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void camera_update(int push_y), camera_slide_x(void), camera_slide_y(void);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern short spawn_in_view(struct object *spot);
#include "airship_door.h"

/* Storm Eagle's state */
#define ready s15                       /* his script may go on */

/* brings the camera to Storm Eagle's arena, holding X */
void enemy_6E_eagle_arena(struct object *obj)
{
    struct object *eagle;

    eagle = obj - 2;
    anim_run(eagle_arena_script, obj);
    switch (anim_cmd) {
    case 1:                         /* waits for X; gone if Storm Eagle is beaten */
        if (stages_done & DONE(STAGE_STORM_EAGLE) && stage < 9) {
            if (player.x > obj->range_left) {
                FLAGS(obj) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
            }
        } else if (AS_INT(game_flags) & G_AT_BOSS || stage > 8) {
            if (player.x >= obj->spawn_x && stage < 9) {
                camera_free = 0;
                camera_free_y = 0;
                camera_sliding = 1;
                camera_target_x = obj->range_right + 1;
                camera_sliding_y = 1;
                camera_target_y = obj->check_top;
                player.type = XT_SCENE;
                player.anim_step = 0;
                x_posed = 0;
                obj->anim_step++;
            } else if (player.x >= obj->spawn_x && stage > 8 && (!(stages_done & DONE_EAGLE_AGAIN))) {
                camera_free = 0;
                camera_sliding = 1;
                camera_target_x = obj->spawn_x - 48;
                *((int *)INTO((stage_scroll + 24))) = obj->range_left;
                *((int *)INTO((stage_scroll + 28))) = obj->range_right;
                player.type = XT_SCENE;
                player.anim_step = 0;
                x_posed = 0;
                obj->anim_step++;
            }
        } else {
            FLAGS(obj) = 0;
        }
        break;
    case 2:                         /* till the camera is there */
        if ((!camera_sliding) && (!camera_sliding_y))
            obj->anim_step++;
        break;
    case 3:                         /* Storm Eagle's script goes on */
        FLAGS(obj) = 0;
        eagle->state.b.ready = 1;
        break;
    }
}

/* the boss door of stage 5 */
void enemy_6D_airship_door(struct object *obj)
{
    long i;
    struct object *lock;

    lock = &obj[1];
    i = 0;
    if (!obj->flags.on_screen) {
        if ((!(AS_INT(game_flags) & G_AT_BOSS)) && spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(obj, obj, 0x6D, &stage_frames[boss_door_set], 0);
            obj->steps = 0;
            obj->x = obj->spawn_x - 8;
            obj->y = obj->spawn_y - 16;
            obj->facing.all = 0;
            object_set_frame(obj, HOST(obj->frame));
            object_spawn_at(lock, obj, 0, 0, &stage_frames[boss_door_set + 3]);
            FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
        }
    } else {
        object_save_box(obj);
        anim_run(airship_door_script, obj);
        switch (anim_cmd) {
        case 1:                     /* waits for X to touch it */
            if (hitbox_collide(&player, obj) != 0) {
                obj->steps = 0;
                obj->anim_step++;
                player.type = XT_SHOW;
            }
            break;
        case 5:                     /* the way through, in the map */
            map_copy_area(obj->range_left, obj->check_top, 1, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            break;
        case 11:                    /* its sound */
            sound_play(SND_DOOR_OPENS);
            break;
        case 2:                     /* the camera stays with X */
            camera_sliding = 1;
            camera_target_x = camera_x;
            player.type = XT_DOOR;
            obj->steps = 0;
            break;
        case 3:                     /* X walks through */
            if ((obj->steps++) < (short)54) {
                if (AS_INT(obj->steps) & 0x3)
                    player.x += (AS_INT(obj->spawn_facing) & 0x80) ? (-1) : (1);
                object_set_frame(&player, HOST(player.frame));
                camera_update(0);
                camera_sliding = 1;
                camera_target_x = camera_x;
            } else {
                obj->anim_step++;
            }
            break;
        case 6:                     /* the wall again, in the map */
            map_copy_area(obj->range_right, obj->check_top, 1, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            break;
        case 4:                     /* the end: X can move */
            for (i = 0; (unsigned short)i < type_slots[obj->type]; i++) {
                *((unsigned short *)(&obj[(unsigned short)i].flags)) = 0;
                obj[(unsigned short)i].state.all = 0;
            }
            player.type = XT_PLAY;
            break;
        case 9:                     /* the lock, shown */
            lock->flags.drawn = 1;
            break;
        case 10:                    /* and not */
            lock->flags.drawn = 0;
            break;
        case 7:                     /* the door, shown */
            obj->flags.drawn = 1;
            break;
        case 8:                     /* and not */
            obj->flags.drawn = 0;
            break;
        default:
            break;
        }
    }
}
