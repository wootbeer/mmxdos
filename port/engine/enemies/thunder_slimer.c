/* Made by tools/port_enemies.py from match/enemies/thunder_slimer.c: not to be edited. */
/* Thunder Slimer, stage 7's mid-boss: a machine in a ball of slime. It goes along the ceiling after X and
 * lets lightning and foam down, drops on him, leaps at him from the floor, and goes back to its place to
 * charge. Foam flies off it all the while and holds X. With Storm Eagle beaten the power is off: only
 * slime, and it drops and leaps more. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern unsigned short anim_args;        /* anim_run's command's arguments (words) */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int slimer_bob[];                /* how far down it hangs, 8 steps */
extern int foam_set, frame_count, probe_dy, probe_h, room_right, scratch, camera_target_y,
        camera_x;
extern unsigned short camera_free_y, land_hit, camera_sliding_y, slimer_blink_frames[], slimer_land_frames[];
extern char thunder_slimer_script[];
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void palette_set_band(int set, int band, short unused);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void slimer_draw(struct object *obj);
extern short object_hurt_player(struct object *obj);
#include "thunder_slimer.h"

/* its state */
#define charging      s1                /* back to its place, its arms out to the ceiling */
#define creeping      s2                /* along the ceiling to X, and shoots down, till it is past him */
#define dropping      s3                /* off the ceiling, onto X */
#define squashed      s4                /* it has landed on the floor: the slime gives */
#define rising        s5                /* back up to the ceiling */
#define at_ceiling    s6                /* the same, against the ceiling */
#define leaping       s7                /* up from the floor, at X */
#define blinking      s8                /* waits, its eyes blinking at the end */
#define on_floor      s14               /* it is down there */
#define ready         s15               /* the step is over: the script goes on */

/* its five parts, put where the slime is */
void slimer_draw(struct object *obj)
{
    struct object *me;                  /* the machine */
    struct object *eyes;                /* steps: 0 to 11 a blink, 63 the last */
    struct object *left_arm;
    struct object *right_arm;
    struct object *slime;               /* what moves and meets the map */

    me = obj;
    eyes = &me[1];
    left_arm = &me[2];
    right_arm = &me[3];
    slime = &me[4];
    object_set_frame(slime, &stage_frames[foam_set + 36 + slime->timer]);
    me->x = slime->points[4];
    me->y = slime->points[5];
    if ((!me->state.b.charging) || slime->x != me->spawn_x)
        me->y += slimer_bob[frame_count >> 1 & 7];
    object_set_frame(me, &stage_frames[foam_set]);
    if (eyes->steps < (short)12)
        eyes->timer = slimer_blink_frames[((eyes->steps >> 1)) * 2];
    else
        eyes->timer = 0;
    object_spawn_at(eyes, me, 0, 0, &stage_frames[foam_set + 1 + eyes->timer]);
    object_spawn_at(left_arm, me, 0, 0, &stage_frames[foam_set + 5 + left_arm->timer]);
    object_spawn_at(right_arm, me, 0, 0, &stage_frames[foam_set + 5 + right_arm->timer]);
    right_arm->facing.all = LEFT;
}

/* comes to life as the gate two before it shuts behind X */
void enemy_70_thunder_slimer(struct object *obj)
{
    long n;
    struct object *me;                  /* the machine */
    struct object *eyes;                /* steps: 0 to 11 a blink, 63 the last */
    struct object *left_arm;
    struct object *right_arm;
    struct object *slime;               /* what moves and meets the map */
    struct object *gate;                /* the next enemy: opened once this is beaten */

    me = obj;
    eyes = &obj[1];
    left_arm = &obj[2];
    right_arm = &obj[3];
    slime = &obj[4];
    gate = &obj[5];
    probe_dy = -32;
    probe_h = 32;
    if (!me->flags.on_screen) {
        if ((!me->flags.drawn) && obj[-2].flags.on_screen) {
            *((unsigned char *)(&obj->spawn_x)) &= 0xF0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            palette_set_band(type_bands[scratch].set + 3, type_bands[scratch].band + 3, 3);
            object_reset(obj, obj, 0x70, &stage_frames[foam_set], 48);
            object_spawn_at(slime, obj, 0, 0, &stage_frames[foam_set + 36]);
            slime->flags.drawn = 1;
            slime->timer = 0;
            slime->speed_x = 0;
            slime->speed_y = 0;
            push_y = -1;
            push_x = 0;
            layer_render(slime, 1, 0);
            slime->y += push_y;
            me->flags.drawn = 1;
            me->state.all = 0;
            me->state.b.ready = 1;
            me->weapon = 3;
            me->damage = 6;
            me->timer = 0;
            eyes->flags.drawn = 1;
            eyes->timer = 0;
            left_arm->flags.drawn = 1;
            left_arm->timer = 0;
            right_arm->flags.drawn = 1;
            right_arm->timer = 0;
            slimer_draw(obj);
        }
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom) {
            if (obj->range_left - 32 != camera_x && (!camera_sliding) || obj->check_top - 16 != camera_y
                    && (!camera_sliding_y)) {
                camera_free = 0;
                camera_free_y = 0;
                camera_sliding = 1;
                camera_target_x = obj->range_left - 32;
                camera_sliding_y = 1;
                camera_target_y = obj->check_top - 16;
                player.type = XT_SHOW;
            } else if ((!camera_sliding) && (!camera_sliding_y)) {
                FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
                camera_free = 0;
                camera_free_y = 0;
                *((int *)INTO((stage_scroll + 24))) = obj->range_left - 32;
                *((int *)INTO((stage_scroll + 28))) = obj->range_left + 0x120;
                player.type = XT_PLAY;
            }
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.ready) {
            anim_run(thunder_slimer_script, obj);
            switch (anim_cmd) {
            case 2:                     /* goes back and charges */
                me->state.all &= ~(BIT(ready) | BIT(charging));
                me->state.b.charging = 1;
                me->steps = 0;
                break;
            case 3:                     /* creeps after X */
                me->state.all &= ~(BIT(ready) | BIT(creeping));
                me->state.b.creeping = 1;
                me->aim_x = 0;
                break;
            case 4:                     /* drops on X */
                me->state.all &= ~(BIT(ready) | BIT(dropping));
                me->state.b.dropping = 1;
                me->aim_x = player.x - slime->x >> 4;
                if (me->aim_x > 8)
                    me->aim_x = 8;
                else if (me->aim_x < (-8))
                    me->aim_x = -8;
                slime->speed_y = 0;
                break;
            case 8:                     /* leaps at X */
                me->state.all &= ~(BIT(ready) | BIT(leaping));
                me->state.b.leaping = 1;
                me->aim_x = (player.x - me->x) / 21;
                slime->speed_y = -10;
                break;
            case 5:                     /* lands */
                me->state.all &= ~(BIT(ready) | BIT(squashed) | BIT(on_floor));
                me->state.all |= BIT(squashed) | BIT(on_floor);
                me->steps = 0;
                sound_play(SND_SLIMER_FOAM);
                break;
            case 6:                     /* rises */
                me->state.all &= ~(BIT(ready) | BIT(rising));
                me->state.b.rising = 1;
                me->steps = 0;
                sound_play(SND_LIGHTNING);
                break;
            case 7:                     /* meets the ceiling */
                me->state.all &= ~(BIT(ready) | BIT(at_ceiling) | BIT(on_floor));
                me->state.b.at_ceiling = 1;
                me->steps = 0;
                sound_play(SND_SLIMER_FOAM);
                break;
            case 9:                     /* waits (as many frames as the script says, and 12) */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(blinking)) >> 8);
                me->state.b.blinking = 1;
                eyes->steps = 64 - anim_args;
                break;
            case 1:                     /* chooses: from the floor, or from the ceiling */
                scratch = rand() & 0xFF;
                if (me->state.b.on_floor) {
                    if (scratch < 0x80
                            || (!((unsigned char)(stages_done & DONE(STAGE_STORM_EAGLE)))) && scratch < 0xA0)
                        anim_call(thunder_slimer_script, obj, 0x8003); /* rises */
                    else
                        anim_call(thunder_slimer_script, obj, 0x8004); /* leaps */
                } else if (scratch < 80
                        || (!((unsigned char)(stages_done & DONE(STAGE_STORM_EAGLE)))) && scratch < 0x80)
                    anim_call(thunder_slimer_script, obj, 0x8001); /* charges, then creeps */
                else if (scratch < 0xF0)
                    anim_call(thunder_slimer_script, obj, 0x8002); /* drops */
                else
                    obj->anim_step++;
                break;
            }
        }
        if (me->flags.hurt && ((unsigned short)me->count)) {
            scratch = obj->type;
            if (!((unsigned char)(me->count & 2)))
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            else
                palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band, 3);
        }
        push_x = 0;
        push_y = 0;
        if (me->state.b.blinking) {
            if (eyes->steps == (short)11) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(blinking)) >> 8);
                me->state.b.ready = 1;
            }
        } else if (me->state.b.charging) {
            eyes->steps = 12;
            n = (((unsigned char)((*(unsigned char *)&frame_count) & 1)) != 0) + 1;
            if (slime->x != obj->spawn_x) {
                if (slime->x < obj->spawn_x) {
                    slime->x += n;
                    if (slime->x >= obj->spawn_x)
                        slime->x = obj->spawn_x;
                } else {
                    slime->x -= n;
                    if (slime->x <= obj->spawn_x)
                        slime->x = obj->spawn_x;
                }
            } else {
                if (me->steps < (short)12) {
                    left_arm->timer = me->steps >> 1;
                    right_arm->timer = me->steps >> 1;
                } else if (me->steps < (short)48) {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band, 3);
                } else {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                    left_arm->timer = 5 - (me->steps - 48 >> 1);
                    right_arm->timer = 5 - (me->steps - 48 >> 1);
                }
                me->steps++;
                if (me->steps > (short)59) {
                    me->state.all &= ~(BIT(ready) | BIT(charging));
                    me->state.b.ready = 1;
                    me->steps = 0;
                }
            }
        } else if (me->state.b.creeping) {
            if (!me->aim_x) {
                if (player.x < slime->x)
                    me->aim_x = -1;
                else
                    me->aim_x = 1;
                if (((player.x - slime->x < 0) ? (-(player.x - slime->x)) : (player.x - slime->x)) >= 96)
                    me->steps = 52;
                else if (((player.x - slime->x < 0) ? (-(player.x - slime->x)) : (player.x - slime->x)) >= 64)
                    me->steps = 40;
                else
                    me->steps = 28;
            }
            me->steps--;
            if (me->steps > (short)15) {
                push_y = 0;
                push_x = me->aim_x;
                if ((unsigned char)((*(unsigned char *)&frame_count) & 1))
                    push_x <<= 1;
                slime->speed_x = 0;
                land_hit = layer_render(slime, 1, 0);
                slime->x += push_x;
            } else if (me->steps == (short)15) {
                if (!((unsigned char)(stages_done & DONE(STAGE_STORM_EAGLE)))) {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band, 3);
                }
            } else if (me->steps == (short)7) {
                spawner.x = me->points[4];
                spawner.y = me->points[5];
                spawner.facing.all = me->facing.all;
                if (!((unsigned char)(stages_done & DONE(STAGE_STORM_EAGLE)))) {
                    object_spawn(&spawner, OBJ_SLIMER_FLASH);
                    object_spawn(&spawner, OBJ_SLIMER_FOAM);
                } else {
                    object_spawn(&spawner, OBJ_SLIMER_SPLASH);
                }
            } else if (me->steps == (short)3) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            } else if (me->steps <= (short)0) {
                if (me->aim_x < 0 && player.x > slime->x || me->aim_x > 0 && player.x < slime->x) {
                    me->state.all &= ~(BIT(ready) | BIT(creeping));
                    me->state.b.ready = 1;
                    eyes->steps = 12;
                } else {
                    me->aim_x = 0;
                }
            }
        } else if ((unsigned short)(me->state.all & (BIT(dropping) | BIT(leaping)))) {
            push_y = 0;
            push_x = me->aim_x;
            slime->speed_x = 0;
            land_hit = layer_render(slime, 1, 1);
            slime->x += push_x;
            slime->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.all &= ~(BIT(ready) | BIT(dropping) | BIT(leaping));
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if ((unsigned short)(me->state.all & (BIT(squashed) | BIT(at_ceiling)))) {
            slime->timer = slimer_land_frames[((me->steps >> 1 & 3)) * 2];
            if ((!me->state.b.at_ceiling) && me->steps < (short)8) {
                push_y = 4;
                push_x = 0;
                slime->speed_x = 0;
                land_hit = layer_render(slime, 1, 1);
                slime->x += push_x;
                slime->y += push_y;
            }
            me->steps++;
            if (me->steps > (short)31) {
                me->state.all &= ~(BIT(ready) | BIT(squashed) | BIT(at_ceiling));
                me->state.b.ready = 1;
                me->steps = 0;
                eyes->steps = 12;
            }
        } else if (me->state.b.rising) {
            push_y = -4;
            push_x = 0;
            slime->speed_y = 0;
            slime->speed_x = 0;
            land_hit = layer_render(slime, 1, 0);
            slime->y += push_y;
            if ((unsigned short)(land_hit & MET_CEILING)) { /* the ceiling */
                me->state.all &= ~(BIT(ready) | BIT(rising));
                me->state.b.ready = 1;
                me->steps = 0;
            }
        }
        eyes->steps++;
        if (eyes->steps > (short)63)
            eyes->steps = 0;
        slimer_draw(obj);
        me->timer--;                    /* the next foam */
        if (me->timer < (short)0) {
            if ((!me->state.b.charging) || slime->x != obj->spawn_x) {
                spawner.x = me->points[6];
                spawner.y = me->points[7];
                spawner.aim_y = -4;
                spawner.aim_x = -4;
                object_spawn(&spawner, OBJ_SLIMER_FOAM_TRAP);
                spawner.aim_x = -1;
                object_spawn(&spawner, OBJ_SLIMER_FOAM_TRAP);
                spawner.x = me->points[8];
                spawner.y = me->points[9];
                spawner.aim_x = 4;
                object_spawn(&spawner, OBJ_SLIMER_FOAM_TRAP);
                spawner.aim_x = 1;
                object_spawn(&spawner, OBJ_SLIMER_FOAM_TRAP);
                me->timer = 0x80;
            } else {
                me->timer = 0;
            }
        }
        object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        sound_play(SND_SLIMER_DIES);
    } else if (me->wreck_time < 96) {
        if ((unsigned char)(me->wreck_time & 1)) {
            spawner.x = me->points[6];
            spawner.y = me->points[7];
            spawner.aim_x = (rand() & 3) - 4;
        } else {
            spawner.x = me->points[8];
            spawner.y = me->points[9];
            spawner.aim_x = 4 - (rand() & 3);
        }
        spawner.aim_y = (rand() & 3) - 4;
        object_spawn(&spawner, OBJ_SLIMER_DROP);
        if (!(me->wreck_time & 3)) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
    } else {
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&obj[n]) = 0;
            obj[n].state.all = 0;
        }
        *((int *)INTO((stage_scroll + 28))) = room_right;
        camera_free = 1;
        camera_free_y = 1;
        gate->flags.spent = 1;
    }
}
