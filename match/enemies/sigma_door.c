/* Sigma door: the doors in Sigma's stages; some wait for the boss. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int type_slots[];                /* objects in a group, by type */
extern int game_flags;                  /* G_ in names.h */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char sigma_door_script[];
extern int room_right, scratch, boss_door_set, camera_x;
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);

/* the doors in Sigma's stages; some wait for the boss */
void enemy_73_sigma_door(struct object *obj)
{
    struct object *me;
    long got5;
    long i;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
    got5 = 0;
    if (!me->flags.on_screen) {
        if (camera_x - 32 <= obj->spawn_x && camera_x + 0x15F >= obj->spawn_x
                && camera_y - 32 <= obj->spawn_y && camera_y + 0xE7 >= obj->spawn_y || me->state.b.s14) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 0x73, &stage_frames[boss_door_set], 0);
            me->steps = 0;
            me->x = obj->spawn_x - 8;
            me->y = obj->spawn_y - 16;
            me->facing.all = 0;
            object_set_frame(me, me->frame);
            object_spawn_at(part1, me, 0, 0, &stage_frames[boss_door_set + 3]);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
        }
    } else {
        anim_run(sigma_door_script, obj);
        switch (anim_cmd) {
        case 1:
            if (hitbox_collide(&player, me) != 0) {
                camera_free = 0;
                me->steps = 0;
                obj->anim_step++;
                player.type = XT_SHOW;
                game_flags |= G_HELD;
            } else if (((unsigned char)((*((unsigned char *)(((char *)(&me->state)) + 1))) & 0x20)) != 0)
                obj->anim_step++;
            break;
        case 8:
            map_copy_area(obj->range_left, obj->check_top, 2, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            break;
        case 14:
            sound_play(SND_DOOR_OPENS);
            break;
        case 3:
            if (!me->state.b.s13)
                *((int *)(stage_scroll + 28)) = obj->spawn_x + 0x148;
            break;
        case 4:
            if (!me->state.b.s13) {
                camera_sliding = 1;
                camera_target_x = obj->spawn_x + 8;
                player.type = XT_DOOR;
            }
            break;
        case 5:
            if (camera_sliding && (!me->state.b.s13)) {
                me->steps++;
                if (AS_INT(me->steps) & 0x3) {
                    player.x++;
                    object_set_frame(&player, player.frame);
                }
            } else {
                obj->anim_step++;
            }
            break;
        case 2:
            if (me->state.b.s13) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x60;
                me->state.b.s14 = 1;
            } else {
                *((int *)(stage_scroll + 24)) = obj->spawn_x + 8;
            }
            break;
        case 6:
            if (!me->state.b.s14) {
                me->x += 16;
                object_set_frame(me, me->frame);
                part1->x += 16;
                object_set_frame(part1, part1->frame);
                if (((unsigned char)(game_flags & G_AT_BOSS)) != 0)
                    sound_play(SND_DOOR_SHUTS);
                else
                    sound_play(SND_DOOR_OPENS);
                obj->anim_step++;
            } else if (((unsigned char)((*((unsigned char *)(((char *)(&me->state)) + 1))) & 0x80)) != 0)
                obj->anim_step++;
            break;
        case 9:
            map_copy_area(obj->range_right + 1, obj->check_top, 2, 3, obj->spawn_x - 8, obj->spawn_y - 16, 1);
            break;
        case 7:
            if (!me->state.b.s15) {
                for (i = 0; (unsigned short)i < type_slots[obj->type]; i++) {
                    *((unsigned short *)(&obj[(unsigned short)i].flags)) = 0;
                    obj[(unsigned short)i].state.all = 0;
                }
                if (AS_INT(obj->spawn_facing) & 0x80) {
                    *((int *)(stage_scroll + 28)) = room_right;
                    camera_free = 1;
                }
                player.type = XT_PLAY;
                game_flags &= NOT16(G_HELD);
            } else {
                FLAGS(me) = 0;
                FLAGS_LOW(me) |= F_DRAWN | F_IN_USE;
                me->state.all = 0;
                me->state.b.s14 = 1;
            }
            break;
        case 12:
            part1->flags.drawn = 1;
            break;
        case 13:
            part1->flags.drawn = 0;
            break;
        case 10:
            me->flags.drawn = 1;
            break;
        case 11:
            me->flags.drawn = 0;
            break;
        default:
            break;
        }
    }
}
