/* Made by tools/port_enemies.py from match/enemies/scripted_group.c: not to be edited. */
/* A group of objects moved by a script: the three cars that drive along the highway in the intro. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch;
extern PTR_TO(int) anim_frame;                 /* the command's frame: here -> the set its frames are in */
extern short anim_arg_1;               /* the command's arguments: a part, its frame, how far */
extern short anim_arg_2, anim_arg_3;
extern struct anim_step anim_scripts[][25];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "scripted_group.h"
#define frame_set_ptr HOST(anim_frame)

/* each type from 0x14 has a script; its commands start, move and stop the group's objects, several in one
 * frame while they have 0x8000 */
void scripted_group_update(struct object *obj)
{
    long which;
    long step;

    which = obj->type - 0x14;
    if (!obj->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            obj->flags.on_screen = 1;
            obj->anim_step = 0;
        }
        return;
    }
    do {
        anim_run(anim_scripts[which], obj);
        switch ((unsigned short)(anim_cmd & 0x7FFF)) {
        case 8:                         /* stops a part that is off the screen */
            object_despawn_off(&obj[anim_arg_1], obj);
            break;
        case 7:                         /* starts a part */
            FLAGS_LOW(&obj[anim_arg_1]) |= F_DRAWN | F_ON_SCREEN;
            step = obj->anim_step;
            object_reset(&obj[anim_arg_1], obj, obj->type, &stage_frames[*frame_set_ptr + anim_arg_2], 0);
            obj->anim_step = step;
            break;
        case 6:                         /* puts it in front */
            obj[anim_arg_1].flags.list_2 = 1;
            break;
        case 1:                         /* moves it left */
            obj[anim_arg_1].x -= anim_arg_3;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            break;
        case 2:                         /* up a pixel */
            obj[anim_arg_1].y -= 1;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            break;
        case 3:                         /* down a pixel */
            obj[anim_arg_1].y++;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            break;
        case 4:                         /* left and up */
            obj[anim_arg_1].x -= anim_arg_3;
            obj[anim_arg_1].y -= 1;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            if (which == 2) {            /* the third car smokes */
                obj[anim_arg_1].aim_x = 2;
                obj[anim_arg_1].aim_y = -6;
                object_spawn(&obj[anim_arg_1], OBJ_SMOKE);
            }
            break;
        case 5:                         /* left and down */
            obj[anim_arg_1].x -= anim_arg_3;
            obj[anim_arg_1].y++;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            break;
        }
    } while ((unsigned short)(anim_cmd & 0x8000));
}
