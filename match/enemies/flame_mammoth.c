/* Flame mammoth: boss of stage 4. */
#include "enemy.h"

extern int belt_left;                   /* the belt in the fight with type 0x41's maker runs left */
extern int type_slots[];                /* objects in a group, by type */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int shake;                       /* the screen shakes this many frames */
extern char oil[];                      /* [4]: left and right of each type 0x41 */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int belt_time, probe_dy, probe_h, light_next, room_right, sprites_loaded, scratch,
        flare_set, camera_x, oil_count, arena_left, arena_right;
extern unsigned short camera_free_y, land_hit;
extern char flame_mammoth_script[], boss_bar_frame[], data_2B25EC[], x_frame_75[];
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void belt_draw(struct object *obj);
extern void belt_turn(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void palette_set_band(int band, int count, int set);
extern void music_set_volume(int volume, int ms);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void belt_maybe_turn(struct object *obj);
extern long mammoth_with_belt(struct object *obj);
extern int object_face_player();
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern long mammoth_should_turn(struct object *obj);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* the belt's blocks in the map, for the way it runs */
void belt_draw(struct object *obj)
{
    long check_bottom;
    long got;

    check_bottom = 0;
    got = 0;
    if (belt_left) {
        check_bottom = obj->check_bottom + 96;
        map_copy_area(obj->range_left, check_bottom, 25, 1, obj->range_left, obj->check_bottom + 16, 1);
    } else {
        check_bottom = obj->check_bottom + 80;
        map_copy_area(obj->range_left, check_bottom, 25, 1, obj->range_left, obj->check_bottom + 16, 1);
    }
}

/* the belt runs the other way */
void belt_turn(struct object *obj)
{
    (*(unsigned char *)&belt_left) ^= 1;
    belt_draw(obj);
    belt_time = 0;
}

/* every 100 frames, half the time */
void belt_maybe_turn(struct object *obj)
{
    belt_time++;
    if (belt_time >= 0x64) {
        if (rand() & 1)
            belt_turn(obj);
        belt_time = 0;
    }
}

/* whether he faces the way the belt runs */
long mammoth_with_belt(struct object *obj)
{
    if (obj->facing.b.left) {
        if (belt_left)
            return 0;
        return 1;
    }
    if (!belt_left)
        return 0;
    return 1;
}

/* whether he faces the wall he's nearer to */
long mammoth_should_turn(struct object *obj)
{
    long n;
    long n2;

    n2 = obj->x - obj->range_left;
    if (n2 < 0)
        n = -n2;
    else
        n = n2;
    n2 = obj->x - obj->range_right;
    if (n2 < 0)
        n2 = -n2;
    n2 = (n < n2) ? (0) : (0x80);
    return ((signed char) (obj->facing.all & 0x80)) != n2;
}

/* boss of stage 4 */
void enemy_53_flame_mammoth(struct object *obj)
{
    int i;
    long dist;
    long odds;
    struct object *me;
    struct object *part1;
    struct object *part4;
    long v1;

    me = obj;
    part1 = &obj[1];
    part4 = &me[4];
    probe_dy = -32;
    probe_h = 32;
    if (!me->flags.on_screen) {
        if (player.x >= me->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!((unsigned char)(stages_done & DONE(STAGE_FLAME_MAMMOTH)))) || stage > 8) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
                object_reset(me, obj, 83, &stage_frames[flare_set + 3], 33);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.b.s15 = 1;
                me->weapon = 8;
                me->damage = 4;
                part1->flags.drawn = 1;
                part1->frame = &stage_frames[flare_set + 14];
                arena_left = obj->range_left + 24;
                arena_right = obj->range_right - 24;
                for (i = 0; i < 4; i++) {
                    v1 = i * 8;
                    *((int *)(oil + v1)) = 0;
                    *((int *)(data_2B25EC + v1)) = 0;
                }
                belt_time = 0;
                belt_left = 0;
                x_posed = 0;
                *((int *)(stage_scroll + 28)) = obj->range_right + 31 & (~15);
                camera_free = 1;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(obj) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
                return;
            }
        }
    } else if (obj->hits > (short)0) {
        push_x = 0;
        push_y = 0;
        if (obj->state.b.s15) {
            anim_run(flame_mammoth_script, obj);
            switch (anim_cmd) {
            case 1:
                if (player.type == XT_PLAY) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    x_posed = 0;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:
                if ((*((int *)(stage_scroll + 28))) - 0x140 <= camera_x) {
                    player.type = XT_SHOW;
                    camera_free = 0;
                    obj->anim_step++;
                }
                break;
            case 3:
                obj->state.all &= ~0x8002;
                obj->state.b.s1 = 1;
                obj->steps = 0;
                break;
            case 4:
                player.type = XT_PLAY;
                obj->state.b.s12 = 1;
                obj->steps = 20;
                x_posed = 0;
                camera_free = 1;
                music_play(2, 0);
                break;
            case 6:
                obj->state.all &= ~0x8004;
                obj->state.b.s2 = 1;
                obj->speed_x = (player.x - obj->x) / 25;
                obj->speed_y = -12;
                obj->steps = 0;
                break;
            case 7:
                obj->state.all &= ~0x8008;
                obj->state.b.s3 = 1;
                obj->steps = 0;
                break;
            case 8:
                obj->state.all &= ~0x8010;
                obj->state.b.s4 = 1;
                obj->steps = 0;
                sound_play(SND_MAMMOTH_ROAR);
                break;
            case 9:
                obj->state.all &= ~0x8020;
                obj->state.b.s5 = 1;
                obj->steps = 0;
                obj->timer = ((unsigned short)(rand() & 3)) + 1;
                break;
            case 10:
                obj->state.all &= ~0x8040;
                obj->state.b.s6 = 1;
                obj->steps = 0;
                break;
            case 11:
                obj->state.all &= ~0x8080;
                obj->state.b.s7 = 1;
                me->steps = 0;
                me->frame = &stage_frames[flare_set];
                part1->frame = &stage_frames[flare_set + 15];
                break;
            case 5:
                me->frame = &stage_frames[3 + flare_set];
                part1->frame = &stage_frames[flare_set + 15];
                if (mammoth_with_belt(me))
                    belt_maybe_turn(me);
                if (me->steps > (short)29) {
                    dist = me->x + ((me->facing.b.left) ? (-1) : (1)) * 60;
                    odds = rand() & 0xFF;
                    if (me->range_right - 32 < dist || me->range_left + 32 > dist
                            || ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) > 0xB4 || odds < 48) {
                        me->state.b.s12 = 0;
                        me->speed_y = -14;
                        me->timer = player.x - me->x;
                        me->steps = 0;
                        anim_call(flame_mammoth_script, obj, 0x8001);
                    } else if (odds < 0x90) {
                        me->timer = 0;
                        anim_call(flame_mammoth_script, obj, 0x8005);
                    } else if (odds < 0xE0 && oil_count < (short)4) {
                        me->timer = 0;
                        anim_call(flame_mammoth_script, obj, 0x8007);
                    } else if (odds < 0xF0 && (!me->state.b.s12)) {
                        anim_call(flame_mammoth_script, obj, 0x8003);
                    } else {
                        land_hit = layer_render(me, 1, 1);
                        me->x += push_x;
                        me->y += push_y;
                        me->steps = 20;
                    }
                } else {
                    me->speed_x = (belt_left) ? (-1) : (1);
                    land_hit = layer_render(me, 1, 1);
                    me->x += push_x;
                    me->y += push_y;
                    if ((unsigned short)(land_hit & MET_SIDE))
                        belt_turn(obj);
                    object_face_player(me);
                    me->steps++;
                }
                break;
            }
        }
        push_x = 0;
        push_y = 0;
        if (me->state.b.s1) {
            if (me->steps < (short)4) {
                me->frame = &stage_frames[flare_set + 6];
                part1->frame = &stage_frames[flare_set + 15];
            } else if (me->steps < (short)8)
                part1->frame = &stage_frames[flare_set + 19];
            else if (me->steps < (short)12)
                part1->frame = &stage_frames[flare_set + 21];
            else if (me->steps < (short)14) {
                me->frame = &stage_frames[flare_set + 12];
                part1->frame = &stage_frames[flare_set + 16];
            } else if (me->steps < (short)18)
                part1->frame = &stage_frames[flare_set + 17];
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.s15 = 1;
                me->state.b.s1 = 0;
            }
            if (me->hits > (short)32) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s2) {
            layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (me->steps < (short)4) {
                me->frame = &stage_frames[flare_set + 6];
                part1->frame = &stage_frames[flare_set + 14];
                me->steps++;
            } else if (me->steps < (short)8) {
                me->frame = &stage_frames[flare_set + 3];
                part1->frame = &stage_frames[flare_set + 15];
                me->steps++;
            } else {
                me->state.b.s15 = 1;
                me->state.b.s2 = 0;
            }
        } else if (me->state.b.s3) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (me->speed_y > 0)
                me->frame = &stage_frames[flare_set + 10];
            else
                me->frame = &stage_frames[flare_set + 9];
            part1->frame = &stage_frames[flare_set + 13];
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.all &= ~0x8808;
                *((unsigned char *)(((char *)(&me->state)) + 1)) |= 0x88;
                me->steps = 0;
                shake = 35;
                sound_play(SND_BOSS_LANDS);
            }
        } else if (me->state.b.s4) {
            layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (me->steps < (short)4) {
                me->frame = &stage_frames[flare_set + 6];
                part1->frame = &stage_frames[flare_set + 15];
            } else if (me->steps < (short)8)
                part1->frame = &stage_frames[flare_set + 19];
            else if (me->steps < (short)12)
                part1->frame = &stage_frames[flare_set + 21];
            else if (me->steps < (short)14) {
                me->frame = &stage_frames[flare_set + 12];
                part1->frame = &stage_frames[flare_set + 16];
            } else if (me->steps < (short)18)
                part1->frame = &stage_frames[flare_set + 17];
            me->steps++;
            if (me->steps > (short)25) {
                me->state.all &= ~0x9010;
                *((unsigned char *)(((char *)(&me->state)) + 1)) |= 0x90;
                me->steps = 0;
            }
        } else if (me->state.b.s5) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (((unsigned short)(land_hit & MET_SIDE)) && mammoth_should_turn(me)) {
                me->state.b.s15 = 1;
                me->state.b.s5 = 0;
                me->steps = 0;
                anim_goto(flame_mammoth_script, obj, 0x8000);
            } else {
                me->steps++;
                if (me->steps < (short)17) {
                    me->frame = &stage_frames[5 + flare_set];
                    part1->frame = &stage_frames[flare_set + 21];
                } else {
                    me->state.b.s15 = 1;
                    me->state.b.s5 = 0;
                    me->steps = 0;
                }
            }
        } else if (me->state.b.s6) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (((unsigned short)(land_hit & MET_SIDE)) && mammoth_should_turn(me)) {
                me->state.b.s15 = 1;
                me->state.b.s6 = 0;
                me->steps = 0;
                anim_goto(flame_mammoth_script, obj, 0x8000);
            } else {
                me->steps++;
                if (me->steps < (short)4) {
                    me->frame = &stage_frames[flare_set + 4];
                    part1->frame = &stage_frames[flare_set + 23];
                    if (me->steps == (short)1) {
                        object_set_frame(me, me->frame);
                        part1->facing.all = me->facing.all;
                        part1->x = me->boxes[4];
                        part1->y = me->boxes[5];
                        object_set_frame(part1, part1->frame);
                        spawner.x = me->boxes[6];
                        spawner.y = me->boxes[7];
                        spawner.facing.all = 0;
                        spawner.aim_x = (me->facing.b.left) ? (-3) : (3);
                        spawner.aim_y = ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) / 24;
                        if (!spawner.aim_y)
                            spawner.aim_y++;
                        object_spawn(&spawner, OBJ_MAMMOTH_FLAME);
                    }
                } else {
                    v1 = flare_set + 5;
                    if (me->steps < (short)6) {
                        me->frame = &stage_frames[v1];
                        part1->frame = &stage_frames[flare_set + 22];
                    } else if (me->steps < (short)24) {
                        me->frame = &stage_frames[v1];
                        part1->frame = &stage_frames[flare_set + 21];
                    } else {
                        me->state.b.s15 = 1;
                        me->state.b.s6 = 0;
                        me->steps = 0;
                        me->timer--;
                        if (me->timer < (short)1)
                            obj->anim_step++;
                    }
                }
            }
        } else if (me->state.b.s7) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->steps++;
            if (me->steps < (short)4) {
                me->frame = &stage_frames[flare_set];
                part1->frame = &stage_frames[flare_set + 15];
            } else if (me->steps < (short)7)
                me->frame = &stage_frames[flare_set + 1];
            else if (me->steps < (short)10)
                part1->frame = &stage_frames[flare_set + 19];
            else if (me->steps < (short)13)
                part1->frame = &stage_frames[flare_set + 20];
            else if (me->steps < (short)16) {
                me->frame = &stage_frames[flare_set + 2];
                part1->frame = &stage_frames[flare_set + 21];
                if (me->steps == (short)13) {
                    object_set_frame(me, me->frame);
                    part1->facing.all = me->facing.all;
                    part1->x = me->boxes[4];
                    part1->y = me->boxes[5];
                    object_set_frame(part1, part1->frame);
                    spawner.x = part1->boxes[4];
                    spawner.y = part1->boxes[5];
                    spawner.facing.all = 0;
                    spawner.aim_y = -10;
                    spawner.aim_x = (player.x > me->x) ? (4) : (-4);
                    object_spawn(&spawner, OBJ_MAMMOTH_OIL);
                    oil_count++;
                }
            } else if (me->steps < (short)22)
                part1->frame = &stage_frames[flare_set + 26];
            else if (me->steps < (short)25)
                part1->frame = &stage_frames[flare_set + 15];
            else if (me->steps < (short)27) {
                me->frame = &stage_frames[flare_set + 3];
            } else {
                me->state.b.s15 = 1;
                me->state.b.s7 = 0;
                me->steps = 0;
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        object_hurt_player(me);
    } else if (!obj->flags.spent) {
        obj->wreck_time = 0;
        obj->flags.spent = 1;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].count, 3);
        palette_set_band(-1, type_bands[scratch].count + 1, 3);
        music_set_volume(0, 0x3E8);
    } else if (obj->wreck_time < 96) {
        spawner.x = obj->x + ((rand() & 0x7F) - 64);
        spawner.y = obj->y + ((rand() & 0x3F) - 32);
        object_spawn(&spawner, OBJ_EXPLOSION);
        if (obj->wreck_time < (short)32)
            light_next = (31 - obj->wreck_time >> 1) + 16;
        else if (obj->wreck_time == 48) {
            obj->flags.drawn = 0;
            part1->flags.drawn = 0;
        } else if (obj->wreck_time >= 64)
            light_next = (obj->wreck_time - 64 >> 1) + 16;
        me->wreck_time++;
    } else {
        light_next = 15;
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        if (stage > 8) {
            *((int *)(stage_scroll + 28)) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            part4->flags.spent = 1;
            sprites_loaded = ((int (*)()) stage_load_boss[stage])();
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_FLAME_MAMMOTH);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
    object_set_frame(me, me->frame);
    part1->facing.all = me->facing.all;
    part1->x = me->boxes[4];
    part1->y = me->boxes[5];
    object_set_frame(part1, part1->frame);
    if (me->state.b.s11) {
        if (!shake) {
            if (me->state.b.s14) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x60;
                player.type = XT_PLAY;
                player.frame = x_frames;
                player.speed_x = 0;
                player.speed_y = 0;
                x_posed = 0;
            }
            me->state.b.s11 = 0;
        } else if (me->state.b.s14) {
            push_y = player.speed_y;
            if (!me->state.b.s13)
                push_x = (player.facing.b.left) ? (1) : (-1);
            land_hit = layer_render(&player, 1, 0);
            player.x += push_x;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                if (!me->state.b.s13) {
                    player.speed_y = -4;
                    me->state.b.s13 = 1;
                }
            }
            object_set_frame(&player, player.frame);
        } else if (player.type != XT_SCENE && (!player.flags.hurt)
                && (!((unsigned short)(player.status.all & X_OFF_GROUND))) && shake > 18) {
            me->state.b.s14 = 1;
            me->state.b.s13 = 0;
            player.type = XT_SCENE;
            player.speed_x = 0;
            player.speed_y = -6;
            player.y -= 12;
            object_set_frame(&player, x_frame_75);
            x_posed = 1;
        }
        object_set_frame(&player, player.frame);
    }
}
