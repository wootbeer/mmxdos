/* Vile runs: Vile talks and runs off, Zero goes after him. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int net_set, camera_x, zero_set, scratch;
extern char vile_runs_script[];
extern unsigned short land_hit, anim_arg_2;
extern unsigned char stages_done_high;
extern void palette_set_band(int band, int count, short set);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern int dialog_run(int speaker, unsigned short page);
extern void music_set_volume(int volume, int ms);

/* Vile talks and runs off, Zero goes after him */
void enemy_75_vile_runs(struct object *obj)
{
    struct object *part3;
    struct object *me;
    struct object *part2;
    long new2;
    long said;
    struct object *part1;
    struct object *part4;
    struct object *part5;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    part5 = &obj[5];
    new2 = 0;
    if (!part1->flags.on_screen) {
        if (!(((unsigned char)(stages_done_high & 0x40)) != 0)) {
            if (player.x >= obj->range_left && player.x <= obj->range_right) {
                if (player.y >= obj->check_top && player.y <= obj->check_bottom
                        && player.type == (unsigned short)3
                        && (!((*((int *)(((unsigned char *)(&player.status.all)) + 1))) & 0xe))) {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                    palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count - 1, 3);
                    FLAGS_LOW(part1) |= F_DRAWN | F_ON_SCREEN;
                    part1->state.all = 0;
                    part1->steps = 0;
                    part1->x = obj->spawn_x - 48;
                    part1->y = obj->check_top;
                    part1->facing.all = 0x80;
                    object_set_frame(part1, &stage_frames[net_set + 3]);
                    me->flags.drawn = 0;
                    FLAGS(part3) = 0;
                    part3->speed_x = 0;
                    part3->speed_y = 0;
                    part3->steps = 0;
                    part3->x = obj->spawn_x - 0x80;
                    part3->y = obj->check_top;
                    part3->facing.all = 0;
                    object_set_frame(part3, &stage_frames[zero_set]);
                    FLAGS(part2) = 0;
                    FLAGS(part4) = 0;
                    player.facing.all = 0;
                }
            }
        }
    } else if (part1->state.b.s0) {
        part1->x += 8;
        object_set_frame(part1, &stage_frames[net_set + 1 + (part1->steps >> 2)]);
        if (part1->steps < (short)4)
            part1->steps++;
        if (camera_x + 0x170 < part1->x) {
            part1->state.b.s0 = 0;
            part1->flags.drawn = 0;
        }
    } else if (part1->state.b.s1) {
        part3->x += 8;
        object_set_frame(part3, &stage_frames[zero_set + 13]);
        if (camera_x + 0x170 < part3->x) {
            part1->state.b.s1 = 0;
            part3->flags.drawn = 0;
            part2->flags.drawn = 0;
            part4->flags.drawn = 0;
            player.type = XT_PLAY;
        } else {
            part3->steps++;
            if (AS_INT(part3->steps) & 0x2) {
                part4->flags.drawn = 0;
                object_spawn_at(part4, part3, 0, 0, &stage_frames[zero_set + 29]);
                part2->flags.drawn = 1;
                object_spawn_at(part2, part3, 0, 0, &stage_frames[zero_set + 27]);
            } else {
                part4->flags.drawn = 1;
                object_spawn_at(part4, part3, 0, 0, &stage_frames[zero_set + 29]);
                part2->flags.drawn = 1;
                object_spawn_at(part2, part3, 0, 0, &stage_frames[zero_set + 28]);
            }
        }
    } else if (part1->state.b.s2) {
        part1->steps++;
        if (part1->steps == (short)10)
            sound_play(SND_CHARGE);
        else if (part1->steps == (short)40)
            sound_play(SND_X_SHOT_1);
        else if (part1->steps == (short)50)
            sound_play(SND_HIT_BOSS);
        else if ((short)70 == part1->steps)
            sound_play(SND_ARMOR_DASH);
        else if (part1->steps == (short)90) {
            sound_play(SND_HIT_BOSS);
            player.type = XT_PLAY;
        } else if ((short)110 == part1->steps)
            sound_play(SND_ARMOR_STEP_1);
        else if (part1->steps == (short)120)
            sound_play(SND_ARMOR_STEP_2);
        else if (part1->steps == (short)130)
            sound_play(SND_ARMOR_STEP_1);
        else if (part1->steps > (short)140) {
            sound_play(SND_DIALOG);
            FLAGS(obj) = 0;
        }
    } else {
        anim_run(vile_runs_script, obj);
        switch (anim_cmd) {
        case 1:
            push_y = 6;
            land_hit = layer_render(part1, 1, 0);
            part1->y += push_y;
            object_set_frame(part1, &stage_frames[net_set + 3]);
            object_spawn_at(me, part1, 0, 0, &stage_frames[net_set + 9]);
            part1->steps++;
            if (AS_INT(part1->steps) & 0x2)
                me->flags.drawn = 1;
            else
                me->flags.drawn = 0;
            if (player.type == XT_PLAY)
                player.type = XT_SCENE;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->flags.drawn = 0;
                object_set_frame(part1, &stage_frames[net_set]);
                obj->anim_step++;
            }
            return;
        case 2:
            if (part3->steps) {
                sound_play(SND_BEAM_IN);
                part3->steps++;
            }
            push_y = 16;
            land_hit = layer_render(part3, 1, 0);
            part3->y += push_y;
            part3->flags.drawn = 1;
            object_set_frame(part3, &stage_frames[zero_set]);
            if ((unsigned short)(4 & land_hit)) {
                object_set_frame(part3, &stage_frames[(part3->steps >> 1) + zero_set]);
                part3->steps++;
                if (part3->steps > (short)7) {
                    obj->anim_step++;
                    object_set_frame(part3, &stage_frames[zero_set + 4]);
                    break;
                } else {
                    return;
                }
            } else {
                return;
            }
        case 3:
            said = dialog_run(anim_args, anim_arg_2);
            if (said & 0x4000)
                object_set_frame(part3, &stage_frames[zero_set + 4 + (said & 0x3FFF)]);
            if (AS_INT(said) & 0x8000) {
                part3->steps = 0;
                obj->anim_step++;
            }
            return;
        case 4:
            part5->state.b.s13 = 1;
            return;
        case 5:
            if (!part5->state.b.s13)
                obj->anim_step++;
            return;
        case 6:
            part1->state.b.s0 = 1;
            part1->facing.all = 0;
            part1->steps = 0;
            object_set_frame(part1, &stage_frames[net_set + 1]);
            break;
        case 7:
            part1->state.b.s1 = 1;
            part3->facing.all = 0;
            return;
        case 8:
            part5->state.b.s15 = 1;
            return;
        case 9:
            if (player.type != XT_PLAY || player.x <= obj->range_right)
                return;
            part1->state.b.s2 = 1;
            part1->steps = 0;
            player.type = XT_SCENE;
            music_set_volume(0, 0x1F4);
            break;
        }
    }
}
