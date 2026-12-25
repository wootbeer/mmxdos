/* A group of objects moved by a script. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int flash_type;
extern int *dword_29F1B0;
extern short word_2AF796;               /* anim_run's command's arguments */
extern short word_2AF798, word_2AF79A;
extern struct anim_step anim_scripts[][25];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#define frame_set_ptr dword_29F1B0

/* each type from 0x14 has a script; its commands start, move and stop the group's objects */
void scripted_group_update(struct object *obj)
{
    long kind;
    long step;

    kind = obj->type - 0x14;
    if (!obj->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            obj->flags.on_screen = 1;
            obj->anim_step = 0;
        }
        return;
    }
    do {
        anim_run(anim_scripts[kind], obj);
        switch ((unsigned short)(anim_cmd & 0x7FFF)) {
        case 8:
            object_despawn_off(&obj[word_2AF796], obj);
            break;
        case 7:
            FLAGS_LOW(&obj[word_2AF796]) |= 0x88;
            step = obj->anim_step;
            object_reset(&obj[word_2AF796], obj, obj->type, &stage_frames[*frame_set_ptr + word_2AF798], 0);
            obj->anim_step = step;
            break;
        case 6:
            obj[word_2AF796].flags.f14 = 1;
            break;
        case 1:
            obj[word_2AF796].x -= word_2AF79A;
            object_set_frame(&obj[word_2AF796], &stage_frames[*frame_set_ptr + word_2AF798]);
            break;
        case 2:
            obj[word_2AF796].y -= 1;
            object_set_frame(&obj[word_2AF796], &stage_frames[*frame_set_ptr + word_2AF798]);
            break;
        case 3:
            obj[word_2AF796].y++;
            object_set_frame(&obj[word_2AF796], &stage_frames[*frame_set_ptr + word_2AF798]);
            break;
        case 4:
            obj[word_2AF796].x -= word_2AF79A;
            obj[word_2AF796].y -= 1;
            object_set_frame(&obj[word_2AF796], &stage_frames[*frame_set_ptr + word_2AF798]);
            if (kind == 2) {
                obj[word_2AF796].aim_x = 2;
                obj[word_2AF796].aim_y = -6;
                object_spawn(&obj[word_2AF796], 4);
            }
            break;
        case 5:
            obj[word_2AF796].x -= word_2AF79A;
            obj[word_2AF796].y++;
            object_set_frame(&obj[word_2AF796], &stage_frames[*frame_set_ptr + word_2AF798]);
            break;
        }
    } while ((unsigned short)(anim_cmd & 0x8000));
}
