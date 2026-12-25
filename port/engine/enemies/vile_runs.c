/* Made by tools/port_enemies.py from match/enemies/vile_runs.c: not to be edited. */
/* Vile runs: Vile comes down, then Zero beams in; they talk, Vile runs off and Zero goes after him.
 * Once X is through the door on the right, a fight is heard. Once only. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int net_set, camera_x, zero_set, scratch;
extern char vile_runs_script[];
extern unsigned short land_hit, anim_arg_2;
extern unsigned char stages_done_high;
extern void palette_set_band(int set, int band, short unused);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern int dialog_run(int speaker, unsigned short page);
extern void music_set_volume(int volume, int ms);
#include "vile_runs.h"

/* the state of the scene (kept in Vile) */
#define vile_off     s0                 /* he runs off to the right */
#define zero_off     s1                 /* Zero dashes after him */
#define fight_heard  s2                 /* the sounds of their fight */
/* the door's (sigma_door.c) */
#define told_to_open s13                /* cleared once it has */
#define told_to_shut s15                /* and stay so */

/* Vile talks and runs off, Zero goes after him */
void enemy_75_vile_runs(struct object *obj)
{
    struct object *zero;
    struct object *me;                  /* the jet on Vile's back, as he comes down */
    struct object *hair;                /* Zero's, and the flame of his dash */
    long unused;
    long said;
    struct object *vile;
    struct object *flame;
    struct object *door;                /* the next in the stage: the door on the right */

    me = obj;
    vile = &obj[1];
    hair = &obj[2];
    zero = &obj[3];
    flame = &obj[4];
    door = &obj[5];
    unused = 0;
    if (!vile->flags.on_screen) {
        if (!(((unsigned char)(stages_done_high & (DONE_VILE_RUNS >> 8))) != 0)) {
            if (player.x >= obj->range_left && player.x <= obj->range_right) {
                if (player.y >= obj->check_top && player.y <= obj->check_bottom
                        && player.type == (unsigned short)XT_PLAY
                        && (!((*((int *)(((unsigned char *)(&player.status.all)) + 1)))
                                & (X_CLIMBING >> 8)))) {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                    palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band - 1, 3);
                    FLAGS_LOW(vile) |= F_DRAWN | F_ON_SCREEN;
                    vile->state.all = 0;
                    vile->steps = 0;
                    vile->x = obj->spawn_x - 48;
                    vile->y = obj->check_top;
                    vile->facing.all = 0x80;
                    object_set_frame(vile, &stage_frames[net_set + 3]);
                    me->flags.drawn = 0;
                    FLAGS(zero) = 0;
                    zero->speed_x = 0;
                    zero->speed_y = 0;
                    zero->steps = 0;
                    zero->x = obj->spawn_x - 0x80;
                    zero->y = obj->check_top;
                    zero->facing.all = 0;
                    object_set_frame(zero, &stage_frames[zero_set]);
                    FLAGS(hair) = 0;
                    FLAGS(flame) = 0;
                    player.facing.all = 0;
                }
            }
        }
    } else if (vile->state.b.vile_off) {
        vile->x += 8;
        object_set_frame(vile, &stage_frames[net_set + 1 + (vile->steps >> 2)]);
        if (vile->steps < (short)4)
            vile->steps++;
        if (camera_x + view_right + 0x170 < vile->x) {
            vile->state.b.vile_off = 0;
            vile->flags.drawn = 0;
        }
    } else if (vile->state.b.zero_off) {
        zero->x += 8;
        object_set_frame(zero, &stage_frames[zero_set + 13]);
        if (camera_x + view_right + 0x170 < zero->x) {
            vile->state.b.zero_off = 0;
            zero->flags.drawn = 0;
            hair->flags.drawn = 0;
            flame->flags.drawn = 0;
            player.type = XT_PLAY;
        } else {
            zero->steps++;
            if (AS_INT(zero->steps) & 0x2) {
                flame->flags.drawn = 0;
                object_spawn_at(flame, zero, 0, 0, &stage_frames[zero_set + 29]);
                hair->flags.drawn = 1;
                object_spawn_at(hair, zero, 0, 0, &stage_frames[zero_set + 27]);
            } else {
                flame->flags.drawn = 1;
                object_spawn_at(flame, zero, 0, 0, &stage_frames[zero_set + 29]);
                hair->flags.drawn = 1;
                object_spawn_at(hair, zero, 0, 0, &stage_frames[zero_set + 28]);
            }
        }
    } else if (vile->state.b.fight_heard) {
        vile->steps++;
        if (vile->steps == (short)10)
            sound_play(SND_CHARGE);
        else if (vile->steps == (short)40)
            sound_play(SND_X_SHOT_1);
        else if (vile->steps == (short)50)
            sound_play(SND_HIT_BOSS);
        else if ((short)70 == vile->steps)
            sound_play(SND_ARMOR_DASH);
        else if (vile->steps == (short)90) {
            sound_play(SND_HIT_BOSS);
            player.type = XT_PLAY;
        } else if ((short)110 == vile->steps)
            sound_play(SND_ARMOR_STEP_1);
        else if (vile->steps == (short)120)
            sound_play(SND_ARMOR_STEP_2);
        else if (vile->steps == (short)130)
            sound_play(SND_ARMOR_STEP_1);
        else if (vile->steps > (short)140) {
            sound_play(SND_DIALOG);
            FLAGS(obj) = 0;
        }
    } else {
        anim_run(vile_runs_script, obj);
        switch (anim_cmd) {
        case 1:                         /* Vile comes down; X stops */
            push_y = 6;
            land_hit = layer_render(vile, 1, 0);
            vile->y += push_y;
            object_set_frame(vile, &stage_frames[net_set + 3]);
            object_spawn_at(me, vile, 0, 0, &stage_frames[net_set + 9]);
            vile->steps++;
            if (AS_INT(vile->steps) & 0x2)
                me->flags.drawn = 1;
            else
                me->flags.drawn = 0;
            if (player.type == XT_PLAY)
                player.type = XT_SCENE;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->flags.drawn = 0;
                object_set_frame(vile, &stage_frames[net_set]);
                obj->anim_step++;
            }
            return;
        case 2:                         /* Zero beams in */
            if (zero->steps) {
                sound_play(SND_BEAM_IN);
                zero->steps++;
            }
            push_y = 16;
            land_hit = layer_render(zero, 1, 0);
            zero->y += push_y;
            zero->flags.drawn = 1;
            object_set_frame(zero, &stage_frames[zero_set]);
            if ((unsigned short)(MET_FLOOR & land_hit)) {
                object_set_frame(zero, &stage_frames[(zero->steps >> 1) + zero_set]);
                zero->steps++;
                if (zero->steps > (short)7) {
                    obj->anim_step++;
                    object_set_frame(zero, &stage_frames[zero_set + 4]);
                    break;
                } else {
                    return;
                }
            } else {
                return;
            }
        case 3:                         /* they talk */
            said = dialog_run(anim_args, anim_arg_2);
            if (said & 0x4000)
                object_set_frame(zero, &stage_frames[zero_set + 4 + (said & 0x3FFF)]);
            if (AS_INT(said) & 0x8000) {
                zero->steps = 0;
                obj->anim_step++;
            }
            return;
        case 4:                         /* the door opens */
            door->state.b.told_to_open = 1;
            return;
        case 5:                         /* it has */
            if (!door->state.b.told_to_open)
                obj->anim_step++;
            return;
        case 6:                         /* Vile runs off */
            vile->state.b.vile_off = 1;
            vile->facing.all = 0;
            vile->steps = 0;
            object_set_frame(vile, &stage_frames[net_set + 1]);
            break;
        case 7:                         /* Zero goes after him */
            vile->state.b.zero_off = 1;
            zero->facing.all = 0;
            return;
        case 8:                         /* the door shuts */
            door->state.b.told_to_shut = 1;
            return;
        case 9:                         /* X can walk; once he is through the door, the fight is heard */
            if (player.type != XT_PLAY || player.x <= obj->range_right)
                return;
            vile->state.b.fight_heard = 1;
            vile->steps = 0;
            player.type = XT_SCENE;
            music_set_volume(0, 0x1F4);
            break;
        }
    }
}
