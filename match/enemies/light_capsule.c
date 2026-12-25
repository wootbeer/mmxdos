/* Light capsule: a capsule: Dr. Light talks and gives an upgrade. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int weapon_bands[];              /* per weapon: its palette band */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned char script_keys;       /* the keys while X walks by himself (types 0A, 0F, 14) */
extern int shake_time;                  /* set to 15 when X hits his head */
extern int charge_level;                /* 1-3 while charging: the sparkles' colour */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern char bit_masks[];                /* 1, 2, 4... */
extern char weapon_energy[];            /* by weapon, up to 0x1C */
extern char light_capsule_script[], x_frame_80[];
extern unsigned short camera_free_y, camera_sliding_y, anim_arg_2;
extern int camera_target_y, drip_set, vent_frames[], lives, player_energy_max, scratch;
extern unsigned char script_keys2, keys2_held;
extern short object_despawn_off(struct object *obj, struct object *group);
extern short object_despawn_off_x(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern int dialog_run(int speaker, unsigned short page);
extern void x_frames_load(int upgrades), weapon_load(int weapon);
extern void weapon_load(int weapon);
extern void win_sound_load(void);
extern void palette_set_band(int band, int count, int set);
extern void weapon_sounds_load(int weapon);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern int capsule_draw();
extern short spawn_in_view(struct object *spot);
extern short spawn_in_view_x(struct object *spot, short again);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

extern unsigned char upgrade_bits;       /* `upgrades` again; under one name the registers come out otherwise */
#define UPGRADES (*(unsigned short *)&upgrades) /* all of them at once */

/* a capsule: Dr. Light talks and gives an upgrade */
void enemy_31_light_capsule(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part4;
    short seen;
    unsigned short sc;
    long n;
    long said;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    if (player.type != XT_SCRIPTED) {
        if (stage == STAGE_STORM_EAGLE || stage == STAGE_STING_CHAMELEON)
            seen = object_despawn_off_x(me, obj);
        else
            seen = object_despawn_off(me, obj);
        if (seen) {
            obj->flags.in_use = 1;
            return;
        }
    }
    if (!me->flags.on_screen) {
        if (stage == STAGE_CHILL_PENGUIN && upgrades.legs)
            return;
        if (stage == STAGE_FLAME_MAMMOTH && upgrades.arms)
            return;
        if (stage == STAGE_STORM_EAGLE && upgrades.helmet)
            return;
        if (stage == STAGE_STING_CHAMELEON && upgrades.body)
            return;
        if (stage == STAGE_ARMORED_ARMADILLO) {
            if (UPGRADES != (unsigned short)15 || lives < 10 || player_energy_max < 32
                    || player.hits < (short)32)
                return;
            for (n = 1; n < 9; n++) {
                if ((!(stages_done & ((int *)bit_masks)[n])) || ((int *)weapon_energy)[n] < 28)
                    return;
            }
        }
        if (stage == STAGE_STING_CHAMELEON) {
            if (obj->state.b.s5)
                seen = 1;
            else
                seen = 0;
        } else if (stage == STAGE_STORM_EAGLE)
            seen = spawn_in_view_x(obj, 0);
        else
            seen = spawn_in_view(obj);
        if (seen) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first + 3, type_bands[scratch].count, 3);
            object_reset(me, obj, 0x31, &stage_frames[drip_set + 17], 0);
            *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
            FLAGS_LOW(me) &= F_IN_USE;
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->speed_x = 0;
            me->speed_y = 0;
            me->weapon = 5;
            FLAGS(part1) = 0;
            FLAGS_LOW(part1) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            part1->type = 0x31;
            part1->facing.all = me->facing.all;
            part1->speed_x = 0;
            part1->speed_y = 0;
            FLAGS(part2) = 0;
            FLAGS_LOW(part2) |= F_DRAWN | F_ON_SCREEN;
            part2->facing.all = me->facing.all;
            part2->timer = 0;
            FLAGS(part3) = 0;
            FLAGS_LOW(part3) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            part3->type = 0x31;
            part3->facing.all = me->facing.all;
            part3->frame = &stage_frames[drip_set + 19];
            part3->speed_x = 0;
            part3->speed_y = 0;
            part4->facing.all = me->facing.all;
            capsule_draw(obj);
            obj->anim_step = 0;
        }
        return;
    }
    object_save_box(me);
    object_save_box(part1);
    object_save_box(part3);
    anim_run(light_capsule_script, obj);
    switch (anim_cmd) {
    case 11:
        if (stage == STAGE_CHILL_PENGUIN) {
            ;
        } else if (stage == STAGE_FLAME_MAMMOTH) {
            ;
        } else if (stage == STAGE_STORM_EAGLE) {
            ;
        } else if (stage == STAGE_ARMORED_ARMADILLO) {
            ;
        } else if (stage == STAGE_STING_CHAMELEON) {
            shake_time = 24;
            sound_play(SND_CAPSULE_RISES);
        }
        me->timer = 0;
        obj->anim_step++;
        break;
    case 12:
        me->speed_y = 0;
        if (obj->check_bottom + 1 >= me->bottom) {
            me->bottom = obj->check_bottom + 1;
            obj->anim_step++;
        } else {
            me->timer++;
            if (me->timer > (short)24) {
                me->speed_y = -2;
                spawner.x = (rand() & 0x1F) + me->x - 16;
                spawner.y = obj->check_bottom;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
        }
        me->y += me->speed_y;
        break;
    case 1:
        if (part3->flags.pushed) {
            FLAGS(part3) &= ~(F_SOLID | F_PUSHED);
            obj->anim_step++;
            me->timer = 0;
            player.type = XT_UPGRADE;
            player.anim_step = 0;
            player.facing.all = me->facing.all;
            player.speed_x = 0;
            player.speed_y = 2;
            camera_free = 0;
            camera_sliding = 1;
            camera_target_x = obj->range_left;
            camera_free_y = 0;
            camera_sliding_y = 1;
            camera_target_y = obj->check_top;
            music_play(3, 0);
        }
        break;
    case 2:
        if ((!camera_sliding) && (!camera_sliding_y))
            obj->anim_step++;
        part3->timer = 0;
        break;
    case 3:
        if (part3->timer < (short)8) {
            object_set_frame(part3, &stage_frames[drip_set + 19 + (part3->timer >> 1)]);
            part3->timer++;
        } else if (part3->timer < (short)28) {
            if ((unsigned char)(part3->timer & 2)) {
                if (part3->timer > (short)11) {
                    part3->flags.drawn = 1;
                    if (stage == STAGE_ARMORED_ARMADILLO)
                        object_set_frame(part3, &stage_frames[drip_set + 11 + (part3->timer - 12 >> 2)]);
                    else
                        object_set_frame(part3, &stage_frames[drip_set + 5 + (part3->timer - 12 >> 2)]);
                }
                part4->flags.drawn = 1;
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(part4, &stage_frames[drip_set + 16]);
                else
                    object_set_frame(part4, &stage_frames[drip_set + 10]);
            } else {
                part3->flags.drawn = 0;
                part4->flags.drawn = 0;
            }
            if (((unsigned short)(part3->timer & 3)) == (unsigned short)3)
                part4->y -= 8;
            part3->timer++;
        } else {
            part4->flags.drawn = 0;
            part3->flags.drawn = 1;
            object_set_frame(part3,
                    (stage == STAGE_ARMORED_ARMADILLO) ? (&stage_frames[drip_set + 14]) : (&stage_frames[drip_set + 8]));
            obj->anim_step++;
        }
        break;
    case 4:
        if (stage == STAGE_CHILL_PENGUIN)
            n = 3;
        else if (stage == STAGE_ARMORED_ARMADILLO)
            n = 4;
        else if (stage == STAGE_FLAME_MAMMOTH)
            n = 5;
        else if (stage == STAGE_STORM_EAGLE)
            n = 6;
        else
            n = 7;
        said = dialog_run(n, anim_arg_2);
        if (said & 0x4000) {
            n = said & 0x3FFF;
            if (n) {
                part3->flags.drawn = 1;
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(part3, &stage_frames[n + 2 + (drip_set + 11)]);
                else
                    object_set_frame(part3, &stage_frames[n + 2 + (drip_set + 5)]);
            } else {
                part3->flags.drawn = 0;
            }
        }
        if (said & 0x8000) {
            part3->timer = 0;
            obj->anim_step++;
        }
        break;
    case 5:
        if (part3->timer < (short)16) {
            if (!((unsigned char)(part3->timer & 3)))
                part4->y += 8;
            if ((unsigned char)(part3->timer & 2)) {
                part3->flags.drawn = 1;
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(part3, &stage_frames[drip_set + 11 + (15 - part3->timer >> 2)]);
                else
                    object_set_frame(part3, &stage_frames[drip_set + 5 + (15 - part3->timer >> 2)]);
                part4->flags.drawn = 1;
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(part4, &stage_frames[drip_set + 16]);
                else
                    object_set_frame(part4, &stage_frames[drip_set + 10]);
            } else {
                part3->flags.drawn = 0;
                part4->flags.drawn = 0;
            }
            part3->timer++;
        } else if (part3->timer < (short)20) {
            if (!((unsigned char)(part3->timer & 3)))
                part4->y += 8;
            part3->flags.drawn = 0;
            if ((unsigned char)(part3->timer & 2)) {
                part4->flags.drawn = 1;
                part4->x = me->boxes[6];
                part4->y = me->boxes[7];
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(part4, &stage_frames[drip_set + 16]);
                else
                    object_set_frame(part4, &stage_frames[drip_set + 10]);
            } else {
                part4->flags.drawn = 0;
            }
            part3->timer++;
        } else {
            part4->flags.drawn = 0;
            FLAGS(part3) &= ~(F_DRAWN | F_PUSHED);
            object_set_frame(part3, &stage_frames[drip_set + 22]);
            object_save_box(part3);
            part3->flags.solid = 1;
            player.type = XT_PLAY;
            player.anim_step = 0;
            camera_free = 1;
            camera_free_y = 1;
            obj->anim_step++;
            music_play(0, 0);
        }
        break;
    case 6:
        if (part3->flags.pushed) {
            FLAGS(part3) &= ~(F_SOLID | F_PUSHED);
            obj->anim_step++;
            me->timer = 3;
            me->steps = 0;
            me->count = 0;
            me->wreck_time = 0;
            player.type = XT_UPGRADE;
            player.anim_step = 0;
            player.facing.all = me->facing.all;
            player.speed_x = 0;
            player.speed_y = 2;
            player.x = me->x;
            object_set_frame(&player, player.frame);
        }
        break;
    case 7:
        if (player.flags.landed) {
            obj->anim_step++;
            if (stage == STAGE_CHILL_PENGUIN)
                upgrade_bits |= 2;
            else if (stage == STAGE_ARMORED_ARMADILLO)
                upgrade_bits |= 0x10;
            else if (stage == STAGE_FLAME_MAMMOTH)
                upgrade_bits |= 8;
            else if (stage == STAGE_STORM_EAGLE)
                upgrade_bits |= 1;
            else if (stage == STAGE_STING_CHAMELEON)
                upgrade_bits |= 4;
            x_frames_load((unsigned short)(UPGRADES & 0xF));
            weapon = BUSTER;
            weapon_load(0);
            win_sound_load();
            palette_set_band(weapon_bands[weapon], 8, 3);
            palette_set_band(weapon_bands[weapon] + 2, 10, 3);
            sound_play(SND_UPGRADE);
        }
        break;
    case 8:
        if (me->steps < (short)32) {
            if (me->count == (short)2 && me->steps == (short)24) {
                spawner.x = part1->x;
                spawner.y = part1->y - 72;
                spawner.facing.all = part1->facing.all;
                object_spawn(&spawner, OBJ_CAPSULE_BEAM);
            }
            if (me->count == (short)3 && (!((unsigned char)(me->steps & 0xF)))) {
                spawner.x = part1->x;
                spawner.y = part1->y;
                spawner.facing.all = part1->facing.all;
                object_spawn(&spawner, OBJ_CAPSULE_DROP_2);
            }
            if (!(me->steps & me->timer)) {
                palette_set_band(type_bands[obj->type].first + vent_frames[me->wreck_time & 3] + 3,
                        type_bands[obj->type].count, 3);
                palette_set_band(vent_frames[me->wreck_time & 3] + type_bands[obj->type].first, 8, 3);
                me->wreck_time++;
                spawner.y = part1->boxes[5];
                spawner.facing.all = part1->facing.all;
                switch (rand() & 3) {
                case 0:
                    spawner.x = part1->boxes[4];
                    object_spawn(&spawner, OBJ_CAPSULE_DROP);
                    break;
                case 1:
                    spawner.x = part1->boxes[6];
                    object_spawn(&spawner, OBJ_CAPSULE_DROP);
                    break;
                case 2:
                    spawner.x = part1->boxes[8];
                    object_spawn(&spawner, OBJ_CAPSULE_DROP);
                    break;
                case 3:
                    spawner.x = part1->boxes[10];
                    object_spawn(&spawner, OBJ_CAPSULE_DROP);
                    break;
                }
            }
            me->steps++;
        } else {
            me->steps = 0;
            sc = (unsigned short)(me->count++);
            switch (sc) {
            case 0:
                me->timer = 1;
                break;
            case 1:
                me->timer = 0;
                break;
            case 2:
                me->timer = 0;
                break;
            case 3:
                me->timer = 1;
                object_spawn(&spawner, OBJ_CAPSULE_LIGHT);
                break;
            case 4:
                me->timer = 3;
                break;
            default:
                palette_set_band(type_bands[obj->type].first + 3, type_bands[obj->type].count, 3);
                palette_set_band(weapon_bands[weapon], 8, 3);
                obj->anim_step++;
                me->timer = 0;
                break;
            }
        }
        break;
    case 13:
        if (me->timer == (short)8)
            object_spawn(&spawner, OBJ_CAPSULE_LIGHT_END);
        else if (me->timer == (short)24)
            object_set_frame(&player, x_frame_80);
        else if (me->timer == (short)40)
            object_spawn(&spawner, OBJ_X_SPARKLE);
        me->timer++;
        if (me->timer > (short)80) {
            script_keys = 0;
            script_keys2 = 0;
            player.type = XT_SCRIPTED;
            player.anim_step = 0;
            me->timer = 0;
            obj->anim_step++;
            weapon_sounds_load(weapon);
        }
        break;
    case 14:
        script_keys = 0;
        script_keys2 = 0;
        switch (stage) {
        case 2:
            script_keys = K_RIGHT;
            if (me->timer > (short)39 && ((unsigned short)(player.status.all & X_DASH_ENDS)))
                obj->anim_step++;
            else if (me->timer > (short)38)
                script_keys2 = DASH_RIGHT;
            break;
        case 3:
            if (me->timer < (short)10)
                script_keys = K_LEFT;
            else if (me->timer < (short)11)
                keys2_held |= 8;
            else if (me->timer > (short)28)
                obj->anim_step++;
            break;
        case 4:
            if (me->timer < (short)32)
                script_keys = K_RIGHT;
            else if (me->timer < (short)33)
                script_keys = K_FIRE_HELD | K_FIRE;
            else if (charge_level < 3)
                script_keys = K_FIRE_HELD;
            else
                obj->anim_step++;
            break;
        case 5:
            if (me->timer < (short)20)
                script_keys = K_LEFT;
            else if (me->timer < (short)21)
                script_keys = K_JUMP_HELD | K_JUMP;
            else if ((unsigned short)(player.status.all & X_LANDING))
                obj->anim_step++;
            else
                script_keys = K_JUMP_HELD;
            break;
        case 8:
            if (me->timer < (short)20)
                script_keys = K_LEFT;
            else
                obj->anim_step++;
            break;
        default:
            obj->anim_step++;
            break;
        }
        me->timer++;
        break;
    case 10:
        script_keys = 0;
        script_keys2 = 0;
        player.type = XT_PLAY;
        player.anim_step = 0;
        break;
    case 9:
        obj->state.all = 0;
        break;
    }
    capsule_draw(obj);
}
