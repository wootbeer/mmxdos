/* A group of objects moved by a script. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch;
extern int *anim_frame;
extern short anim_arg_1;               /* anim_run's command's arguments */
extern short anim_arg_2, anim_arg_3;
extern struct anim_step anim_scripts[][25];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#define frame_set_ptr anim_frame

/* each type from 0x14 has a script; its commands start, move and stop the group's objects */
void scripted_group_update(struct object *obj)
{
    long kind;
    long step;

    kind = obj->type - 0x14;
    if (!obj->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            obj->flags.on_screen = 1;
            obj->anim_step = 0;
        }
        return;
    }
    do {
        anim_run(anim_scripts[kind], obj);
        switch ((unsigned short)(anim_cmd & 0x7FFF)) {
        case 8:
            object_despawn_off(&obj[anim_arg_1], obj);
            break;
        case 7:
            FLAGS_LOW(&obj[anim_arg_1]) |= F_DRAWN | F_ON_SCREEN;
            step = obj->anim_step;
            object_reset(&obj[anim_arg_1], obj, obj->type, &stage_frames[*frame_set_ptr + anim_arg_2], 0);
            obj->anim_step = step;
            break;
        case 6:
            obj[anim_arg_1].flags.list_2 = 1;
            break;
        case 1:
            obj[anim_arg_1].x -= anim_arg_3;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            break;
        case 2:
            obj[anim_arg_1].y -= 1;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            break;
        case 3:
            obj[anim_arg_1].y++;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            break;
        case 4:
            obj[anim_arg_1].x -= anim_arg_3;
            obj[anim_arg_1].y -= 1;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            if (kind == 2) {
                obj[anim_arg_1].aim_x = 2;
                obj[anim_arg_1].aim_y = -6;
                object_spawn(&obj[anim_arg_1], OBJ_SMOKE);
            }
            break;
        case 5:
            obj[anim_arg_1].x -= anim_arg_3;
            obj[anim_arg_1].y++;
            object_set_frame(&obj[anim_arg_1], &stage_frames[*frame_set_ptr + anim_arg_2]);
            break;
        }
    } while ((unsigned short)(anim_cmd & 0x8000));
}
