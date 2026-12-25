/* Made by tools/port_enemies.py from match/enemies/light_capsule.c: not to be edited. */
/* Dr. Light's capsule. As X walks into its glass Dr. Light appears and talks; then X may step in,
 * and gets a part of the armor (in stage 3, once he has everything, the Hadouken). Afterwards he walks
 * out and shows what it does. In stage 8 the capsule comes up out of the ground, once RT-55J is beaten. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int weapon_bands[];              /* per weapon: its palette band */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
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
extern void palette_set_band(int set, int band, int unused);
extern void weapon_sounds_load(int weapon);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern int capsule_draw(struct object *p0);
extern short spawn_in_view(struct object *spot);
extern short spawn_in_view_x(struct object *spot, short again);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

extern unsigned char upgrade_bits;       /* `upgrades` again; under one name the registers come out otherwise */
#include "light_capsule.h"
#define UPGRADES (*(unsigned short *)&upgrades) /* all of them at once */

/* its state */
#define rt_55j_beaten s5                /* (set by RT-55J) in stage 8: it may come up */

/* a capsule: Dr. Light talks and gives an upgrade */
void enemy_31_light_capsule(struct object *obj)
{
    struct object *me;                  /* its base */
    struct object *lid;
    struct object *lamp;                /* blinks on the lid */
    struct object *glass;               /* what X walks into; Dr. Light's picture while he talks */
    struct object *edge;                /* of light, where the picture is being drawn */
    short seen;
    unsigned short phase;
    long n;
    long said;

    me = obj;
    lid = &obj[1];
    lamp = &obj[2];
    glass = &obj[3];
    edge = &obj[4];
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
            if (obj->state.b.rt_55j_beaten)
                seen = 1;
            else
                seen = 0;
        } else if (stage == STAGE_STORM_EAGLE)
            seen = spawn_in_view_x(obj, 0);
        else
            seen = spawn_in_view(obj);
        if (seen) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set + 3, type_bands[scratch].band, 3);
            object_reset(me, obj, 0x31, &stage_frames[drip_set + 17], 0);
            *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
            FLAGS_LOW(me) &= F_IN_USE;
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->speed_x = 0;
            me->speed_y = 0;
            me->weapon = 5;
            FLAGS(lid) = 0;
            FLAGS_LOW(lid) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            lid->type = 0x31;
            lid->facing.all = me->facing.all;
            lid->speed_x = 0;
            lid->speed_y = 0;
            FLAGS(lamp) = 0;
            FLAGS_LOW(lamp) |= F_DRAWN | F_ON_SCREEN;
            lamp->facing.all = me->facing.all;
            lamp->timer = 0;
            FLAGS(glass) = 0;
            FLAGS_LOW(glass) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            glass->type = 0x31;
            glass->facing.all = me->facing.all;
            KEEP(glass->frame, &stage_frames[drip_set + 19]);
            glass->speed_x = 0;
            glass->speed_y = 0;
            edge->facing.all = me->facing.all;
            capsule_draw(obj);
            obj->anim_step = 0;
        }
        return;
    }
    object_save_box(me);
    object_save_box(lid);
    object_save_box(glass);
    anim_run(light_capsule_script, obj);
    switch (anim_cmd) {
    case 11:                            /* its first frame: in stage 8 the ground shakes */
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
    case 12:                            /* up out of the ground, with smoke (elsewhere it is up already) */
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
    case 1:                             /* X walks into the glass: he stops, the camera slides here */
        if (glass->flags.pushed) {
            FLAGS(glass) &= ~(F_SOLID | F_PUSHED);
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
    case 2:                             /* the camera is there */
        if ((!camera_sliding) && (!camera_sliding_y))
            obj->anim_step++;
        glass->timer = 0;
        break;
    case 3:                             /* the glass goes down, then Dr. Light is drawn, feet first */
        if (glass->timer < (short)8) {
            object_set_frame(glass, &stage_frames[drip_set + 19 + (glass->timer >> 1)]);
            glass->timer++;
        } else if (glass->timer < (short)28) {
            if ((unsigned char)(glass->timer & 2)) {
                if (glass->timer > (short)11) {
                    glass->flags.drawn = 1;
                    if (stage == STAGE_ARMORED_ARMADILLO)
                        object_set_frame(glass, &stage_frames[drip_set + 11 + (glass->timer - 12 >> 2)]);
                    else
                        object_set_frame(glass, &stage_frames[drip_set + 5 + (glass->timer - 12 >> 2)]);
                }
                edge->flags.drawn = 1;
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(edge, &stage_frames[drip_set + 16]);
                else
                    object_set_frame(edge, &stage_frames[drip_set + 10]);
            } else {
                glass->flags.drawn = 0;
                edge->flags.drawn = 0;
            }
            if (((unsigned short)(glass->timer & 3)) == (unsigned short)3)
                edge->y -= 8;
            glass->timer++;
        } else {
            edge->flags.drawn = 0;
            glass->flags.drawn = 1;
            object_set_frame(glass,
                    (stage == STAGE_ARMORED_ARMADILLO) ? (&stage_frames[drip_set + 14])
                        : (&stage_frames[drip_set + 8]));
            obj->anim_step++;
        }
        break;
    case 4:                             /* Dr. Light talks */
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
                glass->flags.drawn = 1;
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(glass, &stage_frames[n + 2 + (drip_set + 11)]);
                else
                    object_set_frame(glass, &stage_frames[n + 2 + (drip_set + 5)]);
            } else {
                glass->flags.drawn = 0;
            }
        }
        if (said & 0x8000) {
            glass->timer = 0;
            obj->anim_step++;
        }
        break;
    case 5:                             /* he goes, and X can move again */
        if (glass->timer < (short)16) {
            if (!((unsigned char)(glass->timer & 3)))
                edge->y += 8;
            if ((unsigned char)(glass->timer & 2)) {
                glass->flags.drawn = 1;
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(glass, &stage_frames[drip_set + 11 + (15 - glass->timer >> 2)]);
                else
                    object_set_frame(glass, &stage_frames[drip_set + 5 + (15 - glass->timer >> 2)]);
                edge->flags.drawn = 1;
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(edge, &stage_frames[drip_set + 16]);
                else
                    object_set_frame(edge, &stage_frames[drip_set + 10]);
            } else {
                glass->flags.drawn = 0;
                edge->flags.drawn = 0;
            }
            glass->timer++;
        } else if (glass->timer < (short)20) {
            if (!((unsigned char)(glass->timer & 3)))
                edge->y += 8;
            glass->flags.drawn = 0;
            if ((unsigned char)(glass->timer & 2)) {
                edge->flags.drawn = 1;
                edge->x = me->points[6];
                edge->y = me->points[7];
                if (stage == STAGE_ARMORED_ARMADILLO)
                    object_set_frame(edge, &stage_frames[drip_set + 16]);
                else
                    object_set_frame(edge, &stage_frames[drip_set + 10]);
            } else {
                edge->flags.drawn = 0;
            }
            glass->timer++;
        } else {
            edge->flags.drawn = 0;
            FLAGS(glass) &= ~(F_DRAWN | F_PUSHED);
            object_set_frame(glass, &stage_frames[drip_set + 22]);
            object_save_box(glass);
            glass->flags.solid = 1;
            player.type = XT_PLAY;
            player.anim_step = 0;
            camera_free = 1;
            camera_free_y = 1;
            obj->anim_step++;
            music_play(0, 0);
        }
        break;
    case 6:                             /* X walks in: he stops again */
        if (glass->flags.pushed) {
            FLAGS(glass) &= ~(F_SOLID | F_PUSHED);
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
            object_set_frame(&player, HOST(player.frame));
        }
        break;
    case 7:                             /* he lands on the base, and gets the upgrade */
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
            the_weapon = BUSTER;
            weapon_load(0);
            win_sound_load();
            palette_set_band(weapon_bands[the_weapon], 8, 3);
            palette_set_band(weapon_bands[the_weapon] + 2, 10, 3);
            sound_play(SND_UPGRADE);
        }
        break;
    case 8:                             /* lights and drops fall on him, faster and faster, then slower */
        if (me->steps < (short)32) {
            if (me->count == (short)2 && me->steps == (short)24) {
                spawner.x = lid->x;
                spawner.y = lid->y - 72;
                spawner.facing.all = lid->facing.all;
                object_spawn(&spawner, OBJ_CAPSULE_BEAM);
            }
            if (me->count == (short)3 && (!((unsigned char)(me->steps & 0xF)))) {
                spawner.x = lid->x;
                spawner.y = lid->y;
                spawner.facing.all = lid->facing.all;
                object_spawn(&spawner, OBJ_CAPSULE_DROP_2);
            }
            if (!(me->steps & me->timer)) {
                palette_set_band(type_bands[obj->type].set + vent_frames[me->wreck_time & 3] + 3,
                        type_bands[obj->type].band, 3);
                palette_set_band(vent_frames[me->wreck_time & 3] + type_bands[obj->type].set, 8, 3);
                me->wreck_time++;
                spawner.y = lid->points[5];
                spawner.facing.all = lid->facing.all;
                switch (rand() & 3) {
                case 0:
                    spawner.x = lid->points[4];
                    object_spawn(&spawner, OBJ_CAPSULE_DROP);
                    break;
                case 1:
                    spawner.x = lid->points[6];
                    object_spawn(&spawner, OBJ_CAPSULE_DROP);
                    break;
                case 2:
                    spawner.x = lid->points[8];
                    object_spawn(&spawner, OBJ_CAPSULE_DROP);
                    break;
                case 3:
                    spawner.x = lid->points[10];
                    object_spawn(&spawner, OBJ_CAPSULE_DROP);
                    break;
                }
            }
            me->steps++;
        } else {
            me->steps = 0;
            phase = (unsigned short)(me->count++);
            switch (phase) {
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
                palette_set_band(type_bands[obj->type].set + 3, type_bands[obj->type].band, 3);
                palette_set_band(weapon_bands[the_weapon], 8, 3);
                obj->anim_step++;
                me->timer = 0;
                break;
            }
        }
        break;
    case 13:                            /* the last of the lights, and X's pose */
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
            weapon_sounds_load(the_weapon);
        }
        break;
    case 14:                            /* X shows what he got, by the keys pressed for him */
        script_keys = 0;
        script_keys2 = 0;
        switch (stage) {
        case STAGE_CHILL_PENGUIN:        /* to the right, then a dash */
            script_keys = K_RIGHT;
            if (me->timer > (short)39 && ((unsigned short)(player.status.all & X_DASH_ENDS)))
                obj->anim_step++;
            else if (me->timer > (short)38)
                script_keys2 = DASH_RIGHT;
            break;
        case STAGE_ARMORED_ARMADILLO:    /* to the left, then the Hadouken */
            if (me->timer < (short)10)
                script_keys = K_LEFT;
            else if (me->timer < (short)11)
                keys2_held |= K2_HADOUKEN;        /* the Hadouken, whatever the keys (player.c) */
            else if (me->timer > (short)28)
                obj->anim_step++;
            break;
        case STAGE_FLAME_MAMMOTH:        /* to the right, then a shot charged up to the third level */
            if (me->timer < (short)32)
                script_keys = K_RIGHT;
            else if (me->timer < (short)33)
                script_keys = K_FIRE_HELD | K_FIRE;
            else if (charge_level < 3)
                script_keys = K_FIRE_HELD;
            else
                obj->anim_step++;
            break;
        case STAGE_STORM_EAGLE:          /* to the left, then a jump */
            if (me->timer < (short)20)
                script_keys = K_LEFT;
            else if (me->timer < (short)21)
                script_keys = K_JUMP_HELD | K_JUMP;
            else if ((unsigned short)(player.status.all & X_LANDING))
                obj->anim_step++;
            else
                script_keys = K_JUMP_HELD;
            break;
        case STAGE_STING_CHAMELEON:      /* to the left */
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
    case 10:                            /* he plays on */
        script_keys = 0;
        script_keys2 = 0;
        player.type = XT_PLAY;
        player.anim_step = 0;
        break;
    case 9:                             /* it does nothing more */
        obj->state.all = 0;
        break;
    }
    capsule_draw(obj);
}
