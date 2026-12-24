/* Zero leaves: the first talk with Zero in Sigma's fortress. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int zero_set, camera_x, flash_type;
extern unsigned char byte_29F1C9;
extern char zero_leaves_script[];
extern unsigned short land_hit, word_2AF798;
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern int dialog_run(int speaker, unsigned short page);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* the first talk with Zero in Sigma's fortress */
void enemy_74_zero_leaves(struct object *obj)
{
    long new2;
    long said;
    struct object *part1;
    struct object *part2;

    part1 = &obj[1];
    part2 = &obj[2];
    new2 = 0;
    if (!part1->flags.on_screen) {
        if (player.type == 2 && (!(AS_INT(byte_29F1C9) & 0x20))) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(part1, obj, 0x74, &stage_frames[zero_set], 0);
            FLAGS_LOW(part1) |= 0x88;
            part1->state.all = 0;
        }
    } else if (part1->state.b.s1) {
        part1->x += 8;
        object_set_frame(part1, &stage_frames[zero_set + 13]);
        if (camera_x + 0x170 < part1->x) {
            FLAGS(obj) = 0;
            part1->flags.drawn = 0;
            part1->state.b.s1 = 0;
            obj->flags.drawn = 0;
            part2->flags.drawn = 0;
            byte_29F1C9 |= 0x20;
            player.type = 3;
        } else {
            part1->steps++;
            if (AS_INT(part1->steps) & 0x2) {
                part2->flags.drawn = 0;
                object_spawn_at(part2, part1, 0, 0, &stage_frames[zero_set + 29]);
                obj->flags.drawn = 1;
                object_spawn_at(obj, part1, 0, 0, &stage_frames[zero_set + 27]);
            } else {
                part2->flags.drawn = 1;
                object_spawn_at(part2, part1, 0, 0, &stage_frames[zero_set + 29]);
                obj->flags.drawn = 1;
                object_spawn_at(obj, part1, 0, 0, &stage_frames[zero_set + 28]);
            }
        }
    } else {
        anim_run(zero_leaves_script, obj);
        switch (anim_cmd) {
        case 1:
            push_y = 16;
            land_hit = layer_render(part1, 1, 0);
            part1->y += push_y;
            object_set_frame(part1, &stage_frames[zero_set]);
            if (player.type == 3)
                player.type = 18;
            if (((unsigned char)(land_hit & 0x4)) != 0) {
                object_set_frame(part1, &stage_frames[(part1->steps >> 1) + zero_set]);
                if (part1->steps < (short)7)
                    part1->steps++;
                if (part1->steps == (short)7 && player.type == 18) {
                    obj->anim_step++;
                    object_set_frame(part1, &stage_frames[zero_set + 4]);
                }
            }
            break;
        case 2:
            said = dialog_run(anim_args, word_2AF798);
            if (said & 0x4000)
                object_set_frame(part1, &stage_frames[zero_set + 4 + (said & 0x3FFF)]);
            if (said & 0x8000) {
                part1->steps = 0;
                obj->anim_step++;
            }
            break;
        case 3:
            part1->state.b.s1 = 1;
            part1->facing.all = 0;
            sound_play(24);
            break;
        }
    }
}
