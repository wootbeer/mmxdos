/* Made by tools/port_enemies.py from match/enemies/sigma_door.c: not to be edited. */
/* The doors in Sigma's stages. X walks through one as it opens for him, and the screen after it is where
 * he then stays; or a scene (Vile's) has one open and shut again, by the bits of its state. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int type_slots[];                /* objects in a group, by type */
extern int game_flags;                  /* G_ in names.h */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char sigma_door_script[];
extern int room_right, scratch, boss_door_set, camera_x;
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
#include "sigma_door.h"

/* its state */
#define asked_open s13                  /* a scene sets it, and waits till it is clear: open */
#define held_open  s14                  /* for the scene; after that, it need not come into view */
#define asked_shut s15                  /* the scene sets it */

void enemy_73_sigma_door(struct object *obj)
{
    struct object *me;
    long unused;
    long i;
    struct object *lock;

    me = obj;
    lock = &obj[1];
    unused = 0;
    if (!me->flags.on_screen) {
        if (camera_x - view_left - 32 <= obj->spawn_x && camera_x + view_right + 0x15F >= obj->spawn_x
                && camera_y - 32 <= obj->spawn_y && camera_y + 0xE7 >= obj->spawn_y
                        || me->state.b.held_open) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 0x73, &stage_frames[boss_door_set], 0);
            me->steps = 0;
            me->x = obj->spawn_x - 8;
            me->y = obj->spawn_y - 16;
            me->facing.all = 0;
            object_set_frame(me, HOST(me->frame));
            object_spawn_at(lock, me, 0, 0, &stage_frames[boss_door_set + 3]);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
        }
    } else {
        anim_run(sigma_door_script, obj);
        switch (anim_cmd) {
        case 1:                     /* waits for X to touch it, or to be asked */
            if (hitbox_collide(&player, me) != 0) {
                camera_free = 0;
                me->steps = 0;
                obj->anim_step++;
                player.type = XT_SHOW;
                game_flags |= G_HELD;
            } else if (((unsigned char)((*((unsigned char *)(((char *)(&me->state)) + 1)))
                    & (BIT(asked_open) >> 8))) != 0)
                obj->anim_step++;
            break;
        case 8:                     /* the way through, in the map */
            map_copy_area(obj->range_left, obj->check_top, 2, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            break;
        case 14:                    /* its sound */
            sound_play(SND_DOOR_OPENS);
            break;
        case 3:                     /* the camera can go on, a screen further */
            if (!me->state.b.asked_open)
                *((int *)INTO((stage_scroll + 28))) = obj->spawn_x + 0x148;
            break;
        case 4:                     /* it goes, and X with it */
            if (!me->state.b.asked_open) {
                camera_sliding = 1;
                camera_target_x = obj->spawn_x + 8;
                player.type = XT_DOOR;
            }
            break;
        case 5:                     /* X walks through */
            if (camera_sliding && (!me->state.b.asked_open)) {
                me->steps++;
                if (AS_INT(me->steps) & 0x3) {
                    player.x++;
                    object_set_frame(&player, HOST(player.frame));
                }
            } else {
                obj->anim_step++;
            }
            break;
        case 2:                     /* the camera can't go back; or it's held open */
            if (me->state.b.asked_open) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &=
                        ~((BIT(held_open) | BIT(asked_open)) >> 8);
                me->state.b.held_open = 1;
            } else {
                *((int *)INTO((stage_scroll + 24))) = obj->spawn_x + 8;
            }
            break;
        case 6:                     /* shuts behind X; held open, waits to be asked */
            if (!me->state.b.held_open) {
                me->x += 16;
                object_set_frame(me, HOST(me->frame));
                lock->x += 16;
                object_set_frame(lock, HOST(lock->frame));
                if (((unsigned char)(game_flags & G_AT_BOSS)) != 0)
                    sound_play(SND_DOOR_SHUTS);
                else
                    sound_play(SND_DOOR_OPENS);
                obj->anim_step++;
            } else if (((unsigned char)((*((unsigned char *)(((char *)(&me->state)) + 1)))
                    & (BIT(asked_shut) >> 8))) != 0)
                obj->anim_step++;
            break;
        case 9:                     /* the wall again, in the map */
            map_copy_area(obj->range_right + 1, obj->check_top, 2, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            break;
        case 7:                     /* the end: X can move; if asked to shut, it is as it was */
            if (!me->state.b.asked_shut) {
                for (i = 0; (unsigned short)i < type_slots[obj->type]; i++) {
                    *((unsigned short *)(&obj[(unsigned short)i].flags)) = 0;
                    obj[(unsigned short)i].state.all = 0;
                }
                if (AS_INT(obj->spawn_facing) & 0x80) {
                    *((int *)INTO((stage_scroll + 28))) = room_right;
                    camera_free = 1;
                }
                player.type = XT_PLAY;
                game_flags &= NOT16(G_HELD);
            } else {
                FLAGS(me) = 0;
                FLAGS_LOW(me) |= F_DRAWN | F_IN_USE;
                me->state.all = 0;
                me->state.b.held_open = 1;
            }
            break;
        case 12:                    /* the lock, shown */
            lock->flags.drawn = 1;
            break;
        case 13:                    /* and not */
            lock->flags.drawn = 0;
            break;
        case 10:                    /* the door, shown */
            me->flags.drawn = 1;
            break;
        case 11:                    /* and not */
            me->flags.drawn = 0;
            break;
        default:
            break;
        }
    }
}
