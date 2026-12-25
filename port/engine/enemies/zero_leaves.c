/* Made by tools/port_enemies.py from match/enemies/zero_leaves.c: not to be edited. */
/* Zero leaves: the first talk with Zero in Sigma's fortress. He beams in, talks and dashes on. Once only. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int zero_set, camera_x, scratch;
extern unsigned char stages_done_high;
extern char zero_leaves_script[];
extern unsigned short land_hit, anim_arg_2;
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern int dialog_run(int speaker, unsigned short page);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "zero_leaves.h"

/* Zero's state */
#define dashing      s1                 /* off to the right */

void enemy_74_zero_leaves(struct object *obj)
{
    long unused;
    long said;
    struct object *zero;
    struct object *flame;               /* of his dash; obj itself is his hair */

    zero = &obj[1];
    flame = &obj[2];
    unused = 0;
    if (!zero->flags.on_screen) {
        if (player.type == XT_BEAM_LAND && (!(AS_INT(stages_done_high) & (DONE_ZERO_LEAVES >> 8)))) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(zero, obj, 0x74, &stage_frames[zero_set], 0);
            FLAGS_LOW(zero) |= F_DRAWN | F_ON_SCREEN;
            zero->state.all = 0;
        }
    } else if (zero->state.b.dashing) {
        zero->x += 8;
        object_set_frame(zero, &stage_frames[zero_set + 13]);
        if (camera_x + view_right + 0x170 < zero->x) {
            FLAGS(obj) = 0;
            zero->flags.drawn = 0;
            zero->state.b.dashing = 0;
            obj->flags.drawn = 0;
            flame->flags.drawn = 0;
            stages_done_high |= DONE_ZERO_LEAVES >> 8;
            player.type = XT_PLAY;
        } else {
            zero->steps++;
            if (AS_INT(zero->steps) & 0x2) {
                flame->flags.drawn = 0;
                object_spawn_at(flame, zero, 0, 0, &stage_frames[zero_set + 29]);
                obj->flags.drawn = 1;
                object_spawn_at(obj, zero, 0, 0, &stage_frames[zero_set + 27]);
            } else {
                flame->flags.drawn = 1;
                object_spawn_at(flame, zero, 0, 0, &stage_frames[zero_set + 29]);
                obj->flags.drawn = 1;
                object_spawn_at(obj, zero, 0, 0, &stage_frames[zero_set + 28]);
            }
        }
    } else {
        anim_run(zero_leaves_script, obj);
        switch (anim_cmd) {
        case 1:                         /* Zero beams in; X stops */
            push_y = 16;
            land_hit = layer_render(zero, 1, 0);
            zero->y += push_y;
            object_set_frame(zero, &stage_frames[zero_set]);
            if (player.type == XT_PLAY)
                player.type = XT_SCENE;
            if (((unsigned char)(land_hit & MET_FLOOR)) != 0) {
                object_set_frame(zero, &stage_frames[(zero->steps >> 1) + zero_set]);
                if (zero->steps < (short)7)
                    zero->steps++;
                if (zero->steps == (short)7 && player.type == XT_SCENE) {
                    obj->anim_step++;
                    object_set_frame(zero, &stage_frames[zero_set + 4]);
                }
            }
            break;
        case 2:                         /* they talk */
            said = dialog_run(anim_args, anim_arg_2);
            if (said & 0x4000)
                object_set_frame(zero, &stage_frames[zero_set + 4 + (said & 0x3FFF)]);
            if (said & 0x8000) {
                zero->steps = 0;
                obj->anim_step++;
            }
            break;
        case 3:                         /* Zero goes ahead */
            zero->state.b.dashing = 1;
            zero->facing.all = 0;
            sound_play(SND_DASH);
            break;
        }
    }
}
