/* Sting chameleon: boss of stage 8. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int shake_time;                  /* set to 15 when X hits his head */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int drop_set, probe_dy, probe_h, scratch, light_next, room_right, sprites_loaded;
extern char sting_chameleon_script[], boss_bar_frame[];
extern unsigned short land_hit, camera_free_y;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void object_step(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void music_set_volume(int volume, int ms);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void chameleon_tongue(struct object *obj, struct object *b, long c);
extern int object_face_player();
extern void chameleon_spike(long a, struct object *b);
extern void chameleon_frame(long a, struct object *other, long c);
extern short object_hurt_player_box(struct object *obj);

/* the tongue (obj) from his mouth: how far up it goes, 0-4 */
void chameleon_tongue(struct object *obj, struct object *b, long c)
{
    switch (c) {
    case 0:
        obj->frame = &stage_frames[drop_set + 34];
        b->frame = &stage_frames[drop_set + 35];
        break;
    case 1:
        obj->frame = &stage_frames[drop_set + 33];
        b->frame = &stage_frames[drop_set + 36];
        break;
    case 2:
        obj->frame = &stage_frames[drop_set + 32];
        b->frame = &stage_frames[drop_set + 37];
        break;
    case 3:
        obj->frame = &stage_frames[drop_set + 33];
        b->frame = &stage_frames[drop_set + 38];
        break;
    case 4:
        obj->frame = &stage_frames[drop_set + 34];
        b->frame = &stage_frames[drop_set + 39];
        break;
    }
    object_set_frame(b, b->frame);
    if (obj->facing.b.left)
        obj->x = b->boxes[4] + obj->frame->boxes[4];
    else
        obj->x = b->boxes[4] - obj->frame->boxes[4];
    obj->y = b->boxes[5] - obj->frame->boxes[5];
    object_set_frame(obj, obj->frame);
}

/* his frame, by how he hangs or stands */
void chameleon_frame(long a, struct object *other, long c)
{
    switch ((unsigned short)other->steps) {
    case 0:
        object_set_frame(other, &stage_frames[drop_set + 23 + c]);
        break;
    case 1:
        object_set_frame(other, &stage_frames[drop_set + 9 + c]);
        break;
    case 2:
        object_set_frame(other, &stage_frames[drop_set + 12 + c]);
        break;
    default:
        return;
    }
}

/* a spike from his tail, at an angle: 0, 30, 45, 60, 90, either side */
void chameleon_spike(long a, struct object *b)
{
    long new;
    long n;

    new = 0;
    spawner.x = b->boxes[4];
    spawner.y = b->boxes[5];
    spawner.facing.all = b->facing.all;
    if (((long)a) < 0)
        n = -a;
    else
        n = a;
    switch (n) {
    case 0:
        spawner.aim_x = 0;
        spawner.aim_y = 8;
        spawner.frame = &stage_frames[drop_set + 44];
        break;
    case 30:
        spawner.aim_x = 3;
        spawner.aim_y = 7;
        spawner.frame = &stage_frames[drop_set + 43];
        break;
    case 45:
        spawner.aim_x = 5;
        spawner.aim_y = 5;
        spawner.frame = &stage_frames[drop_set + 42];
        break;
    case 60:
        spawner.aim_x = 7;
        spawner.aim_y = 3;
        spawner.frame = &stage_frames[drop_set + 41];
        break;
    case 90:
        spawner.aim_x = 8;
        spawner.aim_y = 0;
        spawner.frame = &stage_frames[drop_set + 40];
        break;
    }
    if (((long)a) < 0) {
        spawner.facing.all ^= 0x80;
        spawner.aim_x = -spawner.aim_x;
    }
    if (b->facing.b.left)
        spawner.aim_x = -spawner.aim_x;
    object_spawn(&spawner, OBJ_CHAMELEON_DART);
}

/* boss of stage 8. NOT YET MATCHING: 69 of 1427 instructions differ. */
void enemy_4B_sting_chameleon(struct object *obj)
{
    long x1;
    long y1;
    long x2;
    long y2;
    long x3;
    long gap;
    long random;
    long mid;
    long x;
    long n;
    long dx;
    long dy;
    long dx2;
    long dy2;
    long y3;
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    long k;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[1];
    part3 = &obj[2];
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!(stages_done & DONE(STAGE_STING_CHAMELEON))) || stage > 8) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                object_reset(me, obj, 75, &stage_frames[drop_set], 33);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
                me->state.all = 0;
                me->state.b.s15 = 1;
                me->weapon = 6;
                me->damage = 4;
                me->speed_x = 0;
                me->speed_y = 0;
                part1->x = me->boxes[4];
                part1->y = me->boxes[5];
                part1->facing.all = 0;
                object_set_frame(part1, &stage_frames[drop_set + 27]);
                part2->facing.all = me->facing.all;
                part2->steps = 0;
                part2->damage = 4;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(me) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
            }
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s15) {
            anim_run(sting_chameleon_script, obj);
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
                me->flags.drawn = 1;
                me->state.b.s15 = 0;
                me->state.b.s0 = 1;
                me->steps = 0;
                me->speed_x = -4;
                me->speed_y = 0;
                break;
            case 3:
                me->state.b.s15 = 0;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 4:
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 6:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0xC0;
                me->state.b.s2 = 1;
                me->speed_x = 0;
                me->speed_y = 0;
                me->steps = 0;
                object_set_frame(me, &stage_frames[drop_set + 8]);
                break;
            case 14:
                gap = player.x - me->x;
                if (gap < 0)
                    gap = -gap;
                if (gap < 64) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0xC1;
                    me->state.b.s8 = 1;
                    object_face_player(me);
                    me->steps = 0;
                    part2->timer = ((unsigned short)(rand() & 1)) + 1;
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                } else {
                    me->state.b.s15 = 1;
                }
                break;
            case 7:
                me->state.all &= ~0xC008;
                me->state.b.s3 = 1;
                random = rand() & 0xFF;
                mid = (obj->range_left + obj->range_right) / 2;
                if (random < 0xA0) {
                    if (mid <= me->x) {
                        x = obj->range_left + 32;
                        me->facing.all = 0x80;
                    } else {
                        x = obj->range_right - 32;
                        me->facing.all = 0;
                    }
                    me->aim_x = (x - me->x) / 15;
                    me->speed_x = 0;
                    me->speed_y = -15;
                    anim_goto(sting_chameleon_script, obj, 0x8004);
                } else {
                    if (mid <= me->x) {
                        x = obj->range_left + 64;
                        me->facing.all = 0x80;
                    } else {
                        x = obj->range_right - 64;
                        me->facing.all = 0;
                    }
                    me->aim_x = (x - me->x) / 13;
                    me->speed_x = 0;
                    me->speed_y = -13;
                }
                object_set_frame(me, &stage_frames[drop_set + 8]);
                break;
            case 8:
                me->state.all &= ~0xC010;
                me->state.b.s4 = 1;
                if (me->facing.b.left) {
                    me->facing.all = 0;
                    part1->facing.all = 0;
                } else {
                    me->facing.all = 0x80;
                    part1->facing.all = 0x80;
                }
                part2->flags.drawn = 1;
                part2->x = me->x;
                part2->y = obj->check_top;
                part2->timer = ((unsigned short)(rand() & 3)) + 3;
                part2->steps = 0;
                chameleon_tongue(me, part2, 2);
                break;
            case 12:
                me->state.all &= ~0xE020;
                me->state.all |= 0x2020;
                me->timer = 0;
                if (obj->range_left + 0x90 <= player.x)
                    x1 = player.x - 56 - (rand() & 7);
                else
                    x1 = player.x + 56 + (rand() & 7);
                y1 = obj->check_bottom - 56 - (rand() & 0xF);
                object_aim_at(me, x1, y1, 4);
                object_set_frame(me, &stage_frames[drop_set + 3]);
                break;
            case 13:
                me->state.all &= ~0xC080;
                me->state.b.s7 = 1;
                object_face_player(me);
                me->steps = 0;
                part1->timer = ((unsigned short)(rand() & 3)) + 1;
                object_set_frame(me, &stage_frames[drop_set + 4]);
                break;
            case 10:
                me->state.all &= ~0xC020;
                me->state.b.s5 = 1;
                me->timer = 0;
                if (obj->range_left + 0x90 <= player.x)
                    x2 = obj->range_right - 28 - (rand() & 0x1F);
                else
                    x2 = obj->range_left + 28 + (rand() & 0x1F);
                y2 = (rand() & 0xF) + (obj->check_top + 28);
                object_aim_at(me, x2, y2, 4);
                object_set_frame(me, &stage_frames[drop_set + 3]);
                break;
            case 11:
                me->state.all &= ~0xC040;
                me->state.b.s6 = 1;
                object_face_player(me);
                object_set_frame(me, &stage_frames[drop_set + 26]);
                part1->flags.drawn = 1;
                part1->x = me->x;
                part1->y = me->y;
                part1->facing.all = me->facing.all;
                object_set_frame(part1, &stage_frames[drop_set + 29]);
                part1->timer = ((unsigned short)(rand() & 3)) + 1;
                part1->steps = 0;
                break;
            case 5:
                n = rand() & 0xFF;
                if (n < 32)
                    anim_call(sting_chameleon_script, obj, 0x8001);
                else if (n < 0x80)
                    anim_call(sting_chameleon_script, obj, 0x8005);
                else
                    anim_call(sting_chameleon_script, obj, 0x8003);
                break;
            }
        }
        if (me->flags.hurt && me->count == (short)22 && (me->state.b.s14
                || (!((unsigned char)(me->state.all & 0xC))) && weapon == BOOMERANG_CUTTER)) {
            me->state.b.s15 = 0;
            me->state.all = 0;
            me->state.b.s2 = 1;
            part1->flags.drawn = 0;
            me->speed_x = 0;
            me->speed_y = 0;
            me->steps = 0;
            anim_goto(sting_chameleon_script, obj, 0x8002);
            object_set_frame(me, &stage_frames[drop_set + 8]);
        }
        probe_dy = -16;
        probe_h = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.s0) {
            me->steps++;
            if (me->steps < (short)32) {
                if (me->steps > (short)15)
                    me->y += 2;
                object_set_frame(me, &stage_frames[drop_set + (me->steps >> 1 & 1)]);
            } else if (me->steps < (short)36)
                object_set_frame(me, &stage_frames[drop_set + 2]);
            else if (me->steps < (short)40)
                object_set_frame(me, &stage_frames[drop_set + 2]);
            else if (me->steps < (short)44) {
                object_set_frame(me, &stage_frames[drop_set + 4]);
            } else {
                land_hit = layer_render(me, 1, 3);
                me->x += push_x;
                me->y += push_y;
                if (me->steps < (short)46)
                    object_set_frame(me, &stage_frames[drop_set + 5]);
                else if (me->steps < (short)48)
                    object_set_frame(me, &stage_frames[drop_set + 6]);
                else
                    object_set_frame(me, &stage_frames[drop_set + 7]);
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    me->state.all &= ~0x8001;
                    me->state.b.s15 = 1;
                }
            }
        } else if (me->state.b.s1) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[drop_set + 15]);
            else if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[drop_set + 16]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[drop_set + 17]);
            else if (me->steps < (short)10)
                object_set_frame(me, &stage_frames[drop_set + 18]);
            else if (me->steps < (short)14)
                object_set_frame(me, &stage_frames[drop_set + 19]);
            else if (me->steps < (short)18)
                object_set_frame(me, &stage_frames[drop_set + 18]);
            else if (me->steps < (short)20)
                object_set_frame(me, &stage_frames[drop_set + 16]);
            else if (me->steps < (short)22)
                object_set_frame(me, &stage_frames[drop_set + 17]);
            else if (me->steps < (short)26)
                object_set_frame(me, &stage_frames[drop_set + 20]);
            else if (me->steps < (short)30)
                object_set_frame(me, &stage_frames[drop_set + 17]);
            else if (me->steps < (short)34)
                object_set_frame(me, &stage_frames[drop_set + 21]);
            else if (me->steps < (short)38)
                object_set_frame(me, &stage_frames[drop_set + 16]);
            else if (me->steps < (short)40) {
                object_set_frame(me, &stage_frames[drop_set + 22]);
                part2->flags.drawn = 1;
                part2->x = me->boxes[4];
                part2->y = me->boxes[5];
                part2->facing.all = me->facing.all;
                object_set_frame(part2, &stage_frames[drop_set + 23]);
            } else if (me->steps < (short)42)
                object_set_frame(part2, &stage_frames[24 + drop_set]);
            else if (me->steps < (short)44)
                object_set_frame(part2, &stage_frames[drop_set + 25]);
            else if (me->steps < (short)46)
                object_set_frame(part2, &stage_frames[drop_set + 24]);
            else if (me->steps < (short)48)
                object_set_frame(part2, &stage_frames[drop_set + 23]);
            else if (me->steps < (short)52) {
                object_set_frame(part2, &stage_frames[drop_set + 16]);
                part2->flags.drawn = 0;
            } else if (me->steps < (short)54) {
                object_set_frame(me, &stage_frames[drop_set + 22]);
                part2->flags.drawn = 1;
                part2->x = me->boxes[4];
                part2->y = me->boxes[5];
                part2->facing.all = me->facing.all;
                object_set_frame(part2, &stage_frames[drop_set + 23]);
            } else if (me->steps < (short)56)
                object_set_frame(part2, &stage_frames[drop_set + 24]);
            else if (me->steps < (short)58)
                object_set_frame(part2, &stage_frames[drop_set + 25]);
            else if (me->steps < (short)60)
                object_set_frame(part2, &stage_frames[drop_set + 24]);
            else if (me->steps < (short)62)
                object_set_frame(part2, &stage_frames[drop_set + 23]);
            else if (me->steps < (short)64) {
                object_set_frame(me, &stage_frames[drop_set + 16]);
                part2->flags.drawn = 0;
            }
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
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if ((unsigned char)(land_hit & MET_FLOOR)) {
                if (me->steps < (short)2)
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                else if (me->steps < (short)4)
                    object_set_frame(me, &stage_frames[drop_set + 16]);
                else if (me->steps < (short)6)
                    object_set_frame(me, &stage_frames[drop_set + 17]);
                else if (me->steps < (short)8)
                    object_set_frame(me, &stage_frames[drop_set + 16]);
                else
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                me->steps++;
                if (me->steps > (short)9) {
                    me->state.b.s15 = 1;
                    me->state.b.s2 = 0;
                }
            } else {
                object_set_frame(me, &stage_frames[drop_set + 8]);
            }
        } else if (me->state.b.s3) {
            push_y = 0;
            push_x = me->aim_x;
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[drop_set + 8]);
            if (me->speed_y >= 0) {
                me->state.b.s15 = 1;
                me->state.b.s3 = 0;
            }
        } else if (me->state.b.s4) {
            part2->steps++;
            if (part2->steps < (short)4)
                chameleon_tongue(me, part2, 2);
            else if (part2->steps < (short)8)
                chameleon_tongue(me, part2, 1);
            else if (part2->steps < (short)12)
                chameleon_tongue(me, part2, 0);
            else if (part2->steps < (short)16)
                chameleon_tongue(me, part2, 1);
            else if (part2->steps < (short)20)
                chameleon_tongue(me, part2, 2);
            else if (part2->steps < (short)24)
                chameleon_tongue(me, part2, 3);
            else if (part2->steps < (short)28)
                chameleon_tongue(me, part2, 4);
            else if (part2->steps < (short)32)
                chameleon_tongue(me, part2, 3);
            else if (part2->steps < (short)36) {
                chameleon_tongue(me, part2, 2);
            } else {
                part2->timer--;
                if (part2->timer > (short)0) {
                    chameleon_tongue(me, part2, 1);
                    part2->steps = 4;
                } else {
                    me->state.b.s15 = 1;
                    me->state.b.s4 = 0;
                    part2->flags.drawn = 0;
                    object_set_frame(me, &stage_frames[drop_set + 4]);
                }
            }
            if (!((unsigned char)(part2->steps & 3))) {
                x = rand() % 17;
                spawner.x = (x << 4) + obj->range_left + 16;
                spawner.y = obj->check_top - 16;
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_CHAMELEON_CEILING_SPIKE);
                shake_time = 4;
            }
        } else if (me->state.b.s5) {
            me->timer++;
            if (me->timer < (short)6)
                object_set_frame(me, &stage_frames[drop_set + 3]);
            else if (me->timer < (short)12)
                object_set_frame(me, &stage_frames[drop_set + 2]);
            else if (me->timer < (short)24)
                object_set_frame(me, &stage_frames[((unsigned char)(me->timer & 2)) ? (drop_set) : (drop_set + 1)]);
            else if (me->steps > (short)0) {
                if ((unsigned char)(me->timer & 2))
                    object_set_frame(me, &stage_frames[drop_set]);
                else
                    object_set_frame(me, &stage_frames[drop_set + 1]);
                me->x += me->aim_x;
                me->y += me->aim_y;
                object_step(me);
                me->steps--;
                if (me->steps <= (short)0) {
                    if (me->state.b.s13 && ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) > 63) {
                        if (obj->range_left + 0x90 <= player.x)
                            x3 = player.x - 48 - (rand() & 0xF);
                        else
                            x3 = player.x + 48 + (rand() & 0xF);
                        y3 = obj->check_bottom - 48 - (rand() & 0xF);
                        object_aim_at(me, x3, y3, 4);
                    } else {
                        me->timer = 23;
                    }
                }
            } else if (me->timer < (short)30)
                object_set_frame(me, &stage_frames[drop_set + 2]);
            else if (me->timer < (short)36) {
                object_set_frame(me, &stage_frames[drop_set + 3]);
            } else {
                me->state.b.s15 = 1;
                me->state.all &= ~0x2020;
                object_set_frame(me, &stage_frames[drop_set + 4]);
            }
        } else if (me->state.b.s6) {
            part1->steps++;
            if (part1->steps < (short)4)
                object_set_frame(part1, &stage_frames[drop_set + 29]);
            else if (part1->steps < (short)6)
                object_set_frame(part1, &stage_frames[drop_set + 28]);
            else if (part1->steps < (short)10)
                object_set_frame(part1, &stage_frames[drop_set + 27]);
            else if (part1->steps < (short)12)
                object_set_frame(part1, &stage_frames[drop_set + 28]);
            else if (part1->steps < (short)14) {
                object_set_frame(part1, &stage_frames[drop_set + 29]);
                if (part1->steps == (short)12) {
                    dx = (player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x);
                    dy = player.y - me->y;
                    if (dy < 0)
                        dy = -dy;
                    if (dx < 32) {
                        chameleon_spike(0, part1);
                        chameleon_spike(-30, part1);
                        chameleon_spike(30, part1);
                    } else if (dx >= dy * 2) {
                        chameleon_spike(60, part1);
                        chameleon_spike(45, part1);
                        chameleon_spike(90, part1);
                    } else if (dx * 2 <= dy) {
                        chameleon_spike(30, part1);
                        chameleon_spike(0, part1);
                        chameleon_spike(45, part1);
                    } else {
                        chameleon_spike(45, part1);
                        chameleon_spike(30, part1);
                        chameleon_spike(60, part1);
                    }
                }
            } else if (part1->steps < (short)16)
                object_set_frame(part1, &stage_frames[drop_set + 30]);
            else if (part1->steps < (short)28) {
                me->state.b.s14 = 1;
                object_set_frame(part1, &stage_frames[drop_set + 31]);
            } else if (part1->steps < (short)32) {
                object_set_frame(part1, &stage_frames[drop_set + 30]);
            } else {
                part1->timer--;
                if (part1->timer > (short)0) {
                    me->state.b.s14 = 0;
                    object_set_frame(part1, &stage_frames[drop_set + 29]);
                    object_face_player(me);
                    part1->facing.all = me->facing.all;
                    part1->steps = 0;
                } else {
                    me->state.b.s15 = 1;
                    me->state.b.s14 = 0;
                    me->state.b.s6 = 0;
                    part1->flags.drawn = 0;
                    object_set_frame(me, &stage_frames[drop_set + 4]);
                }
            }
        } else if (me->state.b.s7) {
            me->steps++;
            if (me->steps < (short)4) {
                me->state.b.s14 = 1;
                object_set_frame(me, &stage_frames[drop_set + 4]);
            } else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[drop_set + 5]);
            else if (me->steps < (short)12) {
                me->state.b.s14 = 0;
                object_set_frame(me, &stage_frames[drop_set + 6]);
                part2->x = me->boxes[4];
                part2->y = me->boxes[5];
                part2->facing.all = me->facing.all;
                dx2 = (player.x - part2->x < 0) ? (-(player.x - part2->x)) : (player.x - part2->x);
                dy2 = player.y - part2->y;
                if (dy2 < 0)
                    dy2 = -dy2;
                if (dx2 >= dy2 * 2)
                    part2->steps = 0;
                else if (dx2 * 2 <= dy2)
                    part2->steps = 2;
                else
                    part2->steps = 1;
            } else if (me->steps < (short)14) {
                part2->flags.drawn = 1;
                chameleon_frame((long)me, part2, 0);
            } else if (me->steps < (short)16)
                chameleon_frame((long)me, part2, 1);
            else if (me->steps < (short)18)
                chameleon_frame((long)me, part2, 2);
            else if (me->steps < (short)20)
                chameleon_frame((long)me, part2, 1);
            else if (me->steps < (short)22)
                chameleon_frame((long)me, part2, 0);
            else if (me->steps < (short)26) {
                me->state.b.s14 = 1;
                part2->flags.drawn = 0;
                object_set_frame(me, &stage_frames[drop_set + 6]);
            } else if (me->steps < (short)30) {
                object_set_frame(me, &stage_frames[drop_set + 5]);
            } else {
                part2->timer--;
                if (part2->timer > (short)0) {
                    object_face_player(me);
                    object_set_frame(me, &stage_frames[drop_set + 4]);
                    me->steps = 0;
                } else {
                    me->state.b.s15 = 1;
                    me->state.b.s14 = 0;
                    me->state.b.s7 = 0;
                    object_set_frame(me, &stage_frames[drop_set + 4]);
                }
            }
            if (part2->flags.drawn) {
                object_hurt_player(part2);
                object_hurt_player_box(part2);
            }
        } else if (me->state.b.s8) {
            me->steps++;
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[drop_set + 33]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[drop_set + 32]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[drop_set + 22]);
                part2->x = me->boxes[4];
                part2->y = me->boxes[5];
                part2->facing.all = me->facing.all;
                part2->steps = 0;
            } else if (me->steps < (short)10) {
                part2->flags.drawn = 1;
                chameleon_frame((long)me, part2, 0);
            } else if (me->steps < (short)12)
                chameleon_frame((long)me, part2, 1);
            else if (me->steps < (short)14)
                chameleon_frame((long)me, part2, 2);
            else if (me->steps < (short)16)
                chameleon_frame((long)me, part2, 1);
            else if (me->steps < (short)18)
                chameleon_frame((long)me, part2, 0);
            else if (me->steps < (short)20) {
                part2->flags.drawn = 0;
                object_set_frame(me, &stage_frames[drop_set + 15]);
            } else {
                part2->timer--;
                if (part2->timer > (short)0) {
                    object_face_player(me);
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                    me->steps = 0;
                } else {
                    me->state.b.s15 = 1;
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x41;
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                }
            }
            if (part2->flags.drawn) {
                object_hurt_player(part2);
                object_hurt_player_box(part2);
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        if (!me->state.b.s5) {
            me->flags.shootable = 1;
            object_hurt_player(me);
        } else {
            me->flags.shootable = 0;
        }
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        FLAGS(part1) = 0;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].count, 3);
        palette_set_band(-1, type_bands[scratch].count + 1, 3);
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 96) {
        spawner.x = (rand() & 0x7F) - 64 + me->x;
        spawner.y = (rand() & 0x3F) - 32 + me->y;
        object_spawn(&spawner, OBJ_EXPLOSION);
        if (me->wreck_time < 32)
            light_next = (31 - me->wreck_time >> 1) + 16;
        else if (me->wreck_time == 48)
            me->flags.drawn = 0;
        else if (me->wreck_time >= 64)
            light_next = (me->wreck_time - 64 >> 1) + 16;
        me->wreck_time++;
    } else {
        light_next = 15;
        for (k = 0; k < type_slots[obj->type]; k++) {
            FLAGS(&obj[k]) = 0;
            obj[k].state.all = 0;
        }
        if (stage > 8) {
            *((int *)(stage_scroll + 28)) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            part3->flags.spent = 1;
            sprites_loaded = ((int (*)()) stage_load_boss[stage])();
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_STING_CHAMELEON);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
