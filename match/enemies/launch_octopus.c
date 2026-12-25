/* Launch octopus. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned char keys_held;          /* the keys held now: K_ in names.h */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int light_next, room_right, sprites_loaded, scratch, missile_set, dword_13EDD6[];
extern unsigned short camera_free_y, octopus_steps_kept, land_hit, word_13EE0A[], word_13EDE6[],
        word_13EE00[];
extern char launch_octopus_script[], x_frame_73[], x_frame_72[], boss_bar_frame[];
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void palette_set_band(int band, int count, int set);
extern void music_set_volume(int volume, int ms);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern int octopus_turn();
extern int octopus_missiles();
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_attach(struct object *part, struct object *to, struct frame *frame, short place);
extern struct frame *dword_2B267A, *dword_2B2676, *dword_2B2672, *dword_2B266E, *dword_2B266A,
        *dword_2B2666;
extern unsigned short data_13EE60[][6], data_13EE10[][5];

struct bit0 { unsigned short b0:1; };

/* NOT YET MATCHING: 328 of 2219 instructions differ, 195 of them only in a local's stack slot. */
void enemy_45_launch_octopus(struct object *obj)
{
    struct object *body;
    unsigned short un;
    struct object *part1;
    struct object *me;
    struct frame *f;
    struct object *part2;
    struct object *part4;
    struct object *part5;
    struct object *part6;
    struct object *part7;
    struct object *fish[6];
    struct object *part8;
    short rise;
    struct object *part15;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    body = &obj[3];
    part4 = &obj[4];
    part5 = &obj[5];
    part6 = &obj[6];
    part7 = &obj[7];
    part8 = &obj[8];
    part15 = &obj[15];
    for (un = 0; un < (unsigned short)6; un++)
        fish[un] = &obj[un + 9];
    if (!body->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!(stages_done & DONE(STAGE_LAUNCH_OCTOPUS))) || stage > 8) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
                palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count + 2, 3);
                object_reset(me, obj, 0x45, &stage_frames[missile_set + 3], 0);
                object_reset(body, obj, 0x45, &stage_frames[missile_set], 33);
                object_attach(part5, body, &stage_frames[missile_set + 19], 1);
                object_attach(part1, body, &stage_frames[missile_set + 19], 2);
                object_attach(part6, body, &stage_frames[missile_set + 61], 3);
                object_attach(part2, body, &stage_frames[missile_set + 61], 4);
                me->flags.drawn = 1;
                me->state.all = 0;
                FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                body->weapon = 12;
                body->damage = 4;
                body->state.all = 0;
                body->state.b.s15 = 1;
                *((unsigned short *)body->_0d) = 0;
                part5->flags.drawn = 1;
                part1->flags.drawn = 1;
                part6->flags.drawn = 1;
                part2->flags.drawn = 1;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(obj) = 0;
                player.type = XT_BEAM_OUT;
            }
        }
    } else if (body->hits > (short)0) {
        if (body->state.b.s15) {
            anim_run(launch_octopus_script, obj);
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
                body->state.b.s15 = 0;
                body->state.b.s0 = 1;
                body->steps = 0;
                break;
            case 12:
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~0x90;
                body->state.b.s12 = 1;
                body->steps = 0;
                break;
            case 17:
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 10:
                part8->flags.drawn = 1;
                part8->x = body->x;
                part8->y = body->y;
                part8->facing.all = body->facing.all;
                object_set_frame(part8, &stage_frames[missile_set + 85]);
                octopus_missiles(part8->boxes[4], part8->boxes[5], (signed char) part8->facing.all);
                body->state.b.s10 = 1;
                part8->steps = 30;
                break;
            case 11:
                part7->flags.drawn = 1;
                part7->x = body->x;
                part7->y = body->y;
                part7->facing.all = body->facing.all;
                object_set_frame(part7, &stage_frames[missile_set + 84]);
                octopus_missiles(part7->boxes[4], part7->boxes[5], (signed char) part7->facing.all);
                body->state.b.s11 = 1;
                part7->steps = 30;
                break;
            case 15:
                body->state.b.s15 = 0;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 14:
                body->state.b.s15 = 0;
                me->state.b.s0 = 1;
                me->steps = 0;
                break;
            case 3:
                body->state.b.s15 = 0;
                body->state.all |= 0x42;
                ((struct bit0 *) body->_0d)->b0 = 0;
                body->steps = 0;
                body->timer = 72;
                body->aim_y = 2;
                body->weapon = 0;
                break;
            case 4:
                rise = (-20) + ((unsigned short)(rand() & 7));
                body->state.b.s15 = 0;
                body->state.b.s2 = 1;
                {
                    long n9;

                    if (rise * 2 < 0)
                        n9 = -(rise * 2);
                    else
                        n9 = rise * 2;
                    body->aim_x = (player.x - body->x) / 2 / (n9 + 1);
                }
                body->aim_y = rise;
                body->steps = 0;
                break;
            case 16:
                body->state.all &= ~0x8004;
                body->state.b.s2 = 1;
                body->steps = 0;
                object_aim_at(body, player.x, camera_y, 2);
                break;
            case 5:
                body->state.b.s15 = 0;
                body->state.b.s3 = 1;
                break;
            case 13:
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~0xA0;
                body->state.b.s13 = 1;
                break;
            case 18:
                body->state.b.s15 = 0;
                ((struct bit0 *) body->_0d)->b0 = 1;
                player.type = XT_SHOW;
                body->steps = 0;
                body->timer = 0;
                break;
            case 6:
                body->state.b.s15 = 0;
                body->state.b.s4 = 1;
                body->state.b.s7 = 0;
                break;
            case 7:
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~0xC0;
                body->state.b.s14 = 1;
                body->steps = 0;
                break;
            case 8:
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~0x82;
                body->state.b.s9 = 1;
                body->steps = 0;
                break;
            case 9:
                octopus_turn(obj);
                scratch = rand() & 0xFF;
                if (scratch < 24)
                    anim_call(launch_octopus_script, obj, 0x8001);
                else if (scratch < 64)
                    anim_call(launch_octopus_script, obj, 0x8002);
                else if (scratch < 120)
                    anim_call(launch_octopus_script, obj, 0x8003);
                else if (scratch < 192)
                    anim_call(launch_octopus_script, obj, 0x8004);
                break;
            }
        }
        if (body->flags.hurt && (!me->state.b.s2) && (!body->state.b.s1) && body->count == (short)23) {
            if (((struct bit0 *) body->_0d)->b0) {
                ((struct bit0 *) body->_0d)->b0 = 0;
                body->state.b.s15 = 1;
                body->aim_x = 0;
                body->aim_y = -1;
                body->steps = 0;
                player.type = XT_PLAY;
            }
            octopus_steps_kept = me->steps;
            me->state.b.s2 = 1;
            me->steps = 0;
        }
        if (body->state.b.s6) {
            fish[0]->x = body->x;
            fish[0]->y = camera_y - stage_frames[missile_set + 42].top;
            fish[0]->facing.all = 0;
            fish[0]->steps = 0;
            fish[0]->hits = 1;
            object_set_frame(fish[0], &stage_frames[missile_set + 42]);
            FLAGS(fish[0]) |= F_DRAWN | F_LIST_2;
            for (un = 1; un < (unsigned short)6; un++) {
                fish[un]->x = body->x;
                fish[un]->y = fish[un - 1]->bottom - stage_frames[missile_set + 42].top;
                fish[un]->facing.all = 0;
                fish[un]->steps = 0;
                fish[un]->hits = 1;
                object_set_frame(fish[un], &stage_frames[missile_set + 42]);
                FLAGS(fish[un]) |= F_DRAWN | F_LIST_2;
            }
            body->state.b.s6 = 0;
            body->state.b.s7 = 1;
        } else if (body->state.b.s7) {
            for (un = 0; un < (unsigned short)6; un++) {
                scratch = fish[un]->steps >> 1;
                fish[un]->steps++;
                switch (scratch) {
                case 0:
                    f = &stage_frames[missile_set + 42];
                    break;
                case 2:
                    if (fish[un]->steps == scratch * 2)
                        fish[un]->facing.all ^= 0x80;
                case 1:
                    f = &stage_frames[missile_set + 43];
                    break;
                case 3:
                    f = &stage_frames[missile_set + 42];
                    break;
                default:
                    fish[un]->facing.all ^= 0x80;
                    fish[un]->steps = 0;
                    f = &stage_frames[missile_set + 42];
                }
                object_set_frame(fish[un], f);
            }
            if (!fish[0]->steps)
                sound_play(SND_SUCTION);
        } else if (body->state.b.s8) {
            for (un = 0; un < (unsigned short)6; un++)
                FLAGS(fish[un]) = 0;
            body->state.b.s8 = 0;
        }
        push_x = 0;
        push_y = 0;
        if (body->state.b.s0) {
            me->flags.drawn = 1;
            octopus_turn(obj);
            probe_w = 4;
            me->speed_x = 0;
            if (me->y < obj->check_top) {
                me->speed_y = probe_w;
                push_y = me->speed_y;
                land_hit = 0;
            } else {
                land_hit = layer_render(me, 1, 3);
            }
            me->x += push_x;
            me->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                object_set_frame(me, &stage_frames[missile_set + 1]);
                body->state.all &= ~0x8001;
                body->state.b.s15 = 1;
            } else {
                object_set_frame(me, &stage_frames[missile_set + 3]);
            }
            object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 19 + (body->steps >> 2)], 1);
            object_attach(part1, body, &stage_frames[(body->steps >> 2) + (missile_set + 19)], 2);
            object_attach(part6, body, &stage_frames[missile_set + 61 + (body->steps >> 2)], 3);
            object_attach(part2, body, &stage_frames[(body->steps >> 2) + (missile_set + 61)], 4);
            body->steps++;
            if (body->steps > (short)27)
                body->steps = 0;
        } else if (body->state.b.s12) {
            scratch = body->steps >> 2;
            object_set_frame(body, &stage_frames[data_13EE60[scratch][0] + missile_set]);
            object_set_frame(me, &stage_frames[data_13EE60[scratch][1] + missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + data_13EE60[scratch][2]], 1);
            object_attach(part1, body, &stage_frames[missile_set + data_13EE60[scratch][3]], 2);
            object_attach(part6, body, &stage_frames[data_13EE60[scratch][4] + missile_set], 3);
            object_attach(part2, body, &stage_frames[missile_set + data_13EE60[scratch][5]], 4);
            body->steps++;
            if (body->steps > (short)71) {
                body->state.b.s15 = 1;
                body->state.b.s12 = 0;
            }
            if (body->hits > (short)32) {
                body->hits = 1;
                sound_play(SND_ENERGY);
            } else if (body->hits < (short)32) {
                body->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s2) {
            me->flags.drawn = 1;
            scratch = me->steps >> 2;
            switch (scratch) {
            case 0:
                if (me->steps == (short)0) {
                    dword_2B267A = part5->frame;
                    dword_2B2676 = part6->frame;
                    dword_2B2672 = part1->frame;
                    dword_2B266E = part2->frame;
                    dword_2B266A = body->frame;
                    dword_2B2666 = me->frame;
                    if (!me->speed_y)
                        me->y -= 2;
                }
                object_set_frame(me, &stage_frames[missile_set + 2]);
                object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
                part4->flags.drawn = 1;
                object_spawn_at(part4, body, 0, 0, &stage_frames[missile_set + 98]);
                object_attach(part5, body, &stage_frames[missile_set + 94], 1);
                object_attach(part1, body, &stage_frames[missile_set + 94], 2);
                object_attach(part6, body, &stage_frames[missile_set + 96], 3);
                object_attach(part2, body, &stage_frames[missile_set + 96], 4);
                me->steps++;
                break;
            case 1:
                if ((!me->speed_y) && me->steps == (short)4)
                    me->y -= 2;
                object_set_frame(me, &stage_frames[missile_set + 2]);
                object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
                object_spawn_at(part4, body, 0, 0, &stage_frames[missile_set + 98]);
                object_set_frame(me, &stage_frames[missile_set + 2]);
                object_attach(part5, body, &stage_frames[missile_set + 95], 1);
                object_attach(part1, body, &stage_frames[missile_set + 95], 2);
                object_attach(part6, body, &stage_frames[missile_set + 97], 3);
                object_attach(part2, body, &stage_frames[missile_set + 97], 4);
                me->steps++;
                break;
            case 2:
                if ((!me->speed_y) && me->steps == (short)8)
                    me->y += 2;
                object_set_frame(me, &stage_frames[missile_set + 2]);
                object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
                object_spawn_at(part4, body, 0, 0, &stage_frames[missile_set + 98]);
                object_set_frame(me, &stage_frames[missile_set + 2]);
                object_attach(part5, body, &stage_frames[missile_set + 94], 1);
                object_attach(part1, body, &stage_frames[missile_set + 94], 2);
                object_attach(part6, body, &stage_frames[missile_set + 96], 3);
                object_attach(part2, body, &stage_frames[missile_set + 96], 4);
                me->steps++;
                break;
            default:
                if (!me->speed_y)
                    me->y += 2;
                object_set_frame(me, dword_2B2666);
                object_spawn_at(body, me, 0, 0, dword_2B266A);
                object_attach(part5, body, dword_2B267A, 1);
                object_attach(part1, body, dword_2B2672, 2);
                object_attach(part6, body, dword_2B2676, 3);
                object_attach(part2, body, dword_2B266E, 4);
                part4->flags.drawn = 0;
                me->steps = octopus_steps_kept;
                me->state.b.s2 = 0;
                break;
            }
        } else if (body->state.b.s2) {
            octopus_turn(obj);
            push_x = body->aim_x;
            push_y = body->aim_y;
            me->speed_x = 0;
            me->speed_y = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[missile_set + 3]);
            object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 19], 1);
            object_attach(part1, body, &stage_frames[missile_set + 19], 2);
            object_attach(part6, body, &stage_frames[missile_set + 61], 3);
            object_attach(part2, body, &stage_frames[missile_set + 61], 4);
            body->state.b.s15 = 1;
            body->state.b.s2 = 0;
        } else if (body->state.b.s3) {
            octopus_turn(obj);
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[missile_set + 3]);
            object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 19], 1);
            object_attach(part1, body, &stage_frames[missile_set + 19], 2);
            object_attach(part6, body, &stage_frames[missile_set + 61], 3);
            object_attach(part2, body, &stage_frames[missile_set + 61], 4);
            if (me->speed_y > 0) {
                body->state.b.s15 = 1;
                body->state.b.s3 = 0;
            }
        } else if (body->state.b.s4) {
            octopus_turn(obj);
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                object_set_frame(me, &stage_frames[missile_set + 1]);
                body->state.b.s4 = 0;
                body->state.b.s15 = 1;
            } else {
                object_set_frame(me, &stage_frames[missile_set + 3]);
            }
            object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 19], 1);
            object_attach(part1, body, &stage_frames[missile_set + 19], 2);
            object_attach(part6, body, &stage_frames[missile_set + 61], 3);
            object_attach(part2, body, &stage_frames[missile_set + 61], 4);
        } else if (body->state.b.s14) {
            octopus_turn(obj);
            object_spawn_at(body, me, 0, word_13EE0A[body->steps >> 2], &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 26 + (body->steps >> 2)], 1);
            object_attach(part1, body, &stage_frames[missile_set + 26 + (body->steps >> 2)], 2);
            object_attach(part6, body, &stage_frames[missile_set + 68 + (body->steps >> 2)], 3);
            object_attach(part2, body, &stage_frames[missile_set + 68 + (body->steps >> 2)], 4);
            body->steps++;
            if (body->steps > (short)11) {
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~0xC0;
                body->state.b.s15 = 1;
            }
        } else if (body->state.b.s13) {
            me->flags.drawn = 1;
            push_x = body->aim_x << 2;
            push_y = body->aim_y << 2;
            land_hit = layer_render(me, 1, 0);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[missile_set + 3]);
            object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 19 + (body->steps >> 2)], 1);
            object_attach(part1, body, &stage_frames[missile_set + 19 + (body->steps >> 2)], 2);
            object_attach(part6, body, &stage_frames[missile_set + 61 + (body->steps >> 2)], 3);
            object_attach(part2, body, &stage_frames[missile_set + 61 + (body->steps >> 2)], 4);
            body->steps++;
            if (body->steps > (short)27)
                body->steps = 0;
            if ((unsigned char)(land_hit & 0x20)) {
                body->state.b.s15 = 1;
                body->state.b.s13 = 0;
            }
        } else if (body->state.b.s1) {
            me->flags.drawn = 0;
            player.state.x.pulled = 1;
            if (player.x > body->x) {
                player.speed_x -= 3;
                if (((unsigned char)(keys_held & K_RIGHT)) && player.speed_x < (-1))
                    player.speed_x = -1;
            } else {
                player.speed_x += 3;
                if (((unsigned char)(keys_held & K_LEFT)) && player.speed_x > 1)
                    player.speed_x = 1;
            }
            body->y += body->aim_y;
            scratch = body->steps >> 2;
            object_set_frame(body, &stage_frames[data_13EE10[scratch][0] + missile_set]);
            object_attach(part5, body, &stage_frames[data_13EE10[scratch][1] + missile_set], 1);
            object_attach(part1, body, &stage_frames[missile_set + data_13EE10[scratch][2]], 2);
            object_attach(part6, body, &stage_frames[missile_set + data_13EE10[scratch][3]], 3);
            object_attach(part2, body, &stage_frames[data_13EE10[scratch][4] + missile_set], 4);
            if (body->steps == (short)8)
                body->facing.all ^= 0x80;
            if (body->steps == (short)20)
                body->facing.all ^= 0x80;
            body->steps++;
            if (body->steps > (short)31)
                body->steps = 0;
            if (body->top <= obj->check_top && body->aim_y < 0) {
                object_set_frame(body, &stage_frames[missile_set]);
                object_spawn_at(me, body, 0, 0, &stage_frames[missile_set + 3]);
                me->flags.drawn = 1;
                body->state.all &= ~0x8182;
                body->state.all |= 0x8100;
                body->weapon = 12;
                anim_goto(launch_octopus_script, obj, 0x8005);
            } else {
                if (body->bottom >= obj->check_bottom && body->aim_y > 0)
                    body->aim_y = -4;
                if (body->x - 16 <= player.x && body->x + 16 >= player.x && body->bottom - 8 <= player.y
                        && body->bottom + 16 >= player.y && player.type == XT_PLAY) {
                    object_set_frame(body, &stage_frames[missile_set]);
                    object_spawn_at(me, body, 0, 0, &stage_frames[missile_set + 3]);
                    me->flags.drawn = 1;
                    body->state.all &= ~0x8182;
                    body->state.all |= 0x8100;
                    body->weapon = 12;
                    player.flags.hurt = 1;
                }
            }
        } else if (((struct bit0 *) body->_0d)->b0) {
            me->flags.drawn = 0;
            scratch = body->steps >> 2;
            object_set_frame(body, &stage_frames[missile_set + dword_13EDD6[scratch] + 9]);
            player.x = body->boxes[4];
            player.y = body->boxes[5];
            body->steps++;
            if (body->steps <= (short)4) {
                object_set_frame(&player, x_frame_72);
                if (body->steps == (short)1) {
                    player.hits--;
                    if (player.hits <= (short)0) {
                        ((struct bit0 *) body->_0d)->b0 = 0;
                        body->state.b.s15 = 1;
                        body->aim_x = 0;
                        body->aim_y = -1;
                        body->steps = 0;
                        player.type = XT_PLAY;
                    }
                    sound_play(SND_OCTOPUS_LETS_GO);
                }
            } else {
                object_set_frame(&player, x_frame_73);
            }
            if (body->steps > (short)15)
                body->steps = 0;
            body->timer++;
            if (body->timer > (short)64) {
                if (((unsigned char)(rand() & 1)) && ((unsigned char)(keys_held & (K_JUMP_HELD | K_FIRE_HELD)))) {
                    ((struct bit0 *) body->_0d)->b0 = 0;
                    body->state.b.s15 = 1;
                    body->aim_x = 0;
                    body->aim_y = -1;
                    body->steps = 0;
                    player.type = XT_PLAY;
                }
                body->timer = 64;
            }
        } else if (body->state.b.s9) {
            octopus_turn(obj);
            object_spawn_at(body, me, 0, word_13EDE6[body->steps >> 2], &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 29 + (body->steps >> 2)], 1);
            object_attach(part1, body, &stage_frames[missile_set + 29 + (body->steps >> 2)], 2);
            object_attach(part6, body, &stage_frames[missile_set + 71 + (body->steps >> 2)], 3);
            object_attach(part2, body, &stage_frames[missile_set + 71 + (body->steps >> 2)], 4);
            if (body->steps == (short)36) {
                spawner.x = part5->boxes[4];
                spawner.y = part5->boxes[5];
                spawner.facing.all = body->facing.all ^ 0x80;
                spawner.aim_x = (body->facing.b.left) ? (0) : (8);
                object_spawn(&spawner, OBJ_OCTOPUS_MISSILE);
                spawner.x = part1->boxes[4];
                spawner.y = part1->boxes[5];
                spawner.facing.all = body->facing.all ^ 0x80;
                spawner.aim_x = (body->facing.b.left) ? (8) : (0);
                object_spawn(&spawner, OBJ_OCTOPUS_MISSILE);
                spawner.x = part6->boxes[4];
                spawner.y = part6->boxes[5];
                spawner.facing.all = body->facing.all ^ 0x80;
                spawner.aim_x = (body->facing.b.left) ? (0) : (8);
                object_spawn(&spawner, OBJ_OCTOPUS_MISSILE);
                spawner.x = part2->boxes[4];
                spawner.y = part2->boxes[5];
                spawner.facing.all = body->facing.all ^ 0x80;
                if (body->facing.b.left)
                    spawner.aim_x = 8;
                else
                    spawner.aim_x = 0;
                object_spawn(&spawner, OBJ_OCTOPUS_MISSILE);
                sound_play(SND_MISSILE);
            }
            body->steps++;
            if (body->steps > (short)51) {
                body->state.b.s9 = 0;
                body->state.b.s15 = 1;
            }
        } else if (me->state.b.s1) {
            octopus_turn(obj);
            if (me->steps == (short)0) {
                part8->flags.drawn = 1;
                object_spawn_at(part8, body, 0, 0, &stage_frames[missile_set + 85]);
                octopus_missiles(part8->boxes[4], part8->boxes[5], (signed char) part8->facing.all);
                body->state.b.s10 = 1;
                part8->steps = 30;
            }
            object_spawn_at(body, me, 0, word_13EE00[me->steps >> 2], &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 19], 1);
            object_attach(part1, body, &stage_frames[missile_set + 19], 2);
            object_attach(part6, body, &stage_frames[missile_set + 61], 3);
            object_attach(part2, body, &stage_frames[missile_set + 61], 4);
            me->steps++;
            if (me->steps > (short)19) {
                me->state.b.s1 = 0;
                body->state.b.s15 = 1;
            }
        } else if (me->state.b.s0) {
            octopus_turn(obj);
            if (me->steps == (short)0) {
                part7->flags.drawn = 1;
                object_spawn_at(part7, body, 0, 0, &stage_frames[missile_set + 84]);
                octopus_missiles(part7->boxes[4], part7->boxes[5], (signed char) part7->facing.all);
                body->state.b.s11 = 1;
                part7->steps = 30;
            }
            object_spawn_at(body, me, 0, word_13EE00[me->steps >> 2], &stage_frames[missile_set]);
            object_attach(part5, body, &stage_frames[missile_set + 19], 1);
            object_attach(part1, body, &stage_frames[missile_set + 19], 2);
            object_attach(part6, body, &stage_frames[missile_set + 61], 3);
            object_attach(part2, body, &stage_frames[missile_set + 61], 4);
            me->steps++;
            if (me->steps > (short)19) {
                me->state.b.s0 = 0;
                body->state.b.s15 = 1;
            }
        }
        if (body->state.b.s10) {
            object_spawn_at(part8, body, 0, 0, &stage_frames[missile_set + 85]);
            if (!(part8->steps--)) {
                body->state.b.s10 = 0;
                part8->flags.drawn = 0;
            }
        }
        if (body->state.b.s11) {
            object_spawn_at(part7, body, 0, 0, &stage_frames[missile_set + 84]);
            if (!(part7->steps--)) {
                body->state.b.s11 = 0;
                part7->flags.drawn = 0;
            }
        }
        if (((struct bit0 *) body->_0d)->b0) {
            part5->flags.drawn = 0;
            part1->flags.drawn = 0;
            part6->flags.drawn = 0;
            part2->flags.drawn = 0;
        } else {
            part5->flags.drawn = 1;
            part1->flags.drawn = 1;
            part6->flags.drawn = 1;
            part2->flags.drawn = 1;
        }
        if (body->hits <= (short)32)
            meter_draw(0x12C, 56, body->hits, 32, boss_bar_frame);
        object_flash(body);
        if ((!((struct bit0 *) body->_0d)->b0) || body->bottom - 8 > player.y)
            object_hurt_player(body);
    } else if (!body->flags.spent) {
        body->wreck_time = 0;
        body->flags.spent = 1;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].count, 3);
        palette_set_band(-1, type_bands[scratch].count + 1, 3);
        music_set_volume(0, 0x3E8);
    } else if (body->wreck_time < 96) {
        spawner.x = (rand() & 0x7F) - 64 + body->x;
        spawner.y = (rand() & 0x3F) - 32 + body->y;
        object_spawn(&spawner, OBJ_EXPLOSION);
        if (body->wreck_time < 32)
            light_next = (31 - body->wreck_time >> 1) + 16;
        else if (body->wreck_time == 48) {
            for (un = 0; un < type_slots[obj->type]; un++)
                obj[un].flags.drawn = 0;
        } else if (body->wreck_time >= 64)
            light_next = (body->wreck_time - 64 >> 1) + 16;
        body->wreck_time++;
    } else {
        light_next = 15;
        for (un = 0; un < type_slots[obj->type]; un++) {
            FLAGS(&obj[un]) = 0;
            obj[un].state.all = 0;
        }
        if (stage > 8) {
            *((int *)(stage_scroll + 28)) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            part15->flags.spent = 1;
            sprites_loaded = ((int (*)()) stage_load_boss[stage])();
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_LAUNCH_OCTOPUS);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
