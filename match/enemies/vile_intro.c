/* Vile intro: Vile in his ride armor, at the end of the intro. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int block_set;                   /* these: where a kind's frames start in stage_frames */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch, rider_set, dword_13D172[], dword_13D176[], dword_13D11E[], dword_13D16E[],
        player_distance, dword_13D2FE[], dword_13D302[], dword_13D306[], dword_13D1BE[];
extern char data_13D20E[], data_13D25E[], vile_intro_script[], data_13D2AE[];
extern unsigned short anim_arg_2, vile_scene;
extern void object_save_box(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_set_volume(int volume, int ms);
extern int dialog_run(int speaker, unsigned short page);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_flash(struct object *obj);
extern void vile_seat(struct object *obj);
extern short vile_catch_shot(struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void object_step(struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);

/* Vile in his ride armor, at the end of the intro. NOT YET MATCHING: 24 of 973 instructions
 * differ. */
void enemy_17_vile_intro(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part4;
    unsigned short hit;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    push_x = 0;
    push_y = 0;
    if (!me->flags.on_screen) {
        scratch = obj->type;
        palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
        *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
        FLAGS_LOW(me) &= F_IN_USE;
        FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
        *((unsigned char *)(((char *)(&me->state)) + 1)) = 0;
        *((unsigned char *)(&me->state)) &= 1;
        me->state.b.s5 = 1;
        me->aim_x = 0;
        object_reset(me, obj, obj->type, &stage_frames[rider_set + 3], 0);
        FLAGS_LOW(part2) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        part2->weapon = 3;
        part2->damage = 4;
        object_reset(part2, obj, obj->type, &stage_frames[rider_set], 64);
        part1->type = obj->type;
        FLAGS_LOW(part1) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        part1->weapon = 3;
        object_reset(part1, obj, obj->type, &stage_frames[rider_set + 10], 64);
        FLAGS(part3) |= F_DRAWN | F_ON_SCREEN | F_LIST_2;
        part3->damage = 4;
        object_reset(part3, obj, obj->type, &stage_frames[rider_set + 15], 0);
        vile_seat(obj);
    } else if (me->state.b.s5) {
        object_save_box(me);
        object_save_box(part1);
        object_save_box(part2);
        object_save_box(part3);
        if (me->state.b.s6) {
            if (!((unsigned char)(me->state.all & 6))) {
                me->state.b.s1 = 1;
                me->aim_y = -8;
                me->timer = 5;
            }
            if (!(me->timer--)) {
                me->state.b.s6 = 0;
                part4->flags.drawn = 0;
            }
        }
        if ((unsigned char)(me->status.all & 0x40)) {
            scratch = (me->steps++) * 3;
            if (dword_13D16E[scratch] >= 0) {
                object_set_frame(me, &stage_frames[rider_set + dword_13D16E[scratch]]);
                object_set_frame(part2, &stage_frames[rider_set + dword_13D172[scratch]]);
                object_set_frame(part3, &stage_frames[rider_set + dword_13D176[scratch]]);
            } else {
                *((unsigned char *)(&me->status.all)) &= ~0x40;
                me->steps = 0;
            }
            object_hurt_player(part3);
        }
        if (me->state.b.s9) {
            scratch = part1->steps++;
            if (((int *)data_13D20E)[scratch] >= 0) {
                object_set_frame(part1, &stage_frames[rider_set + ((int *)data_13D20E)[scratch]]);
                vile_seat(obj);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x6;
                me->state.b.s10 = 1;
                part1->steps = 0;
                sound_play(SND_ARMOR_DASH);
            }
        } else if (me->state.b.s10) {
            part1->x += (me->facing.b.left) ? (-8) : (8);
            object_set_frame(part1, part1->frame);
            vile_seat(obj);
            if (!((unsigned char)(me->timer & 3))) {
                if (part2->facing.b.left)
                    spawner.x = part2->right;
                else
                    spawner.x = part2->left;
                spawner.y = part2->bottom;
                spawner.facing.all = part2->facing.all;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if (!(me->timer--)) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0xC;
                me->state.b.s11 = 1;
                me->timer = 0;
            }
        } else if (me->state.b.s11) {
            scratch = part1->steps++;
            if (((int *)data_13D25E)[scratch] >= 0) {
                object_set_frame(part1, &stage_frames[rider_set + ((int *)data_13D25E)[scratch]]);
                vile_seat(obj);
            } else {
                me->state.b.s11 = 0;
                part1->steps = 0;
            }
        }
        if ((unsigned char)(me->status.all & 8)) {
            vile_seat(obj);
            part2->y += part2->steps;
            object_set_frame(part2, part2->frame);
            object_spawn_at(me, part2, 0, 0, me->frame);
            object_spawn_at(part3, part2, 0, 0, part3->frame);
            part2->steps++;
            if (part2->steps > (short)4) {
                if (part2->timer > (short)4) {
                    *((unsigned char *)(&me->status.all)) &= ~0x18;
                    *((unsigned char *)(&me->status.all)) |= 0x10;
                    vile_seat(obj);
                } else {
                    part2->timer++;
                    part2->steps = 0;
                }
            }
        } else if (me->state.b.s1) {
            push_x = (me->facing.b.left) ? (-me->aim_x) : (me->aim_x);
            push_y = me->aim_y;
            layer_render(part1, 1, 3);
            part1->x += push_x;
            part1->y += push_y;
            object_set_frame(part1, &stage_frames[rider_set + 9]);
            vile_seat(obj);
            me->flags.landed = 0;
            *((unsigned char *)(&me->state)) &= ~6;
            me->state.b.s2 = 1;
            sound_play(SND_ARMOR_JUMP);
        } else if (me->state.b.s2) {
            push_x = (me->facing.b.left) ? (-me->aim_x) : (me->aim_x);
            hit = layer_render(part1, 1, 3);
            part1->x += push_x;
            part1->y += push_y;
            object_set_frame(part1, &stage_frames[rider_set + 9]);
            vile_seat(obj);
            if (((unsigned short)(hit & MET_FLOOR)) || me->flags.landed) {
                part4->x = part2->boxes[4];
                part4->y = part2->boxes[5];
                part4->facing.all = part2->facing.all;
                object_spawn(part4, OBJ_RIDE_ARMOR_DUST);
                part4->x = part2->boxes[6];
                part4->y = part2->boxes[7];
                part4->facing.all = part2->facing.all;
                object_spawn(part4, OBJ_RIDE_ARMOR_DUST);
                *((unsigned char *)(&me->state)) &= ~0xC;
                me->state.b.s3 = 1;
                part1->steps = 0;
                sound_play(SND_ARMOR_STEP_2);
            }
        } else if (me->state.b.s3) {
            scratch = part1->steps++;
            if (dword_13D11E[scratch] >= 0) {
                object_set_frame(part1, &stage_frames[rider_set + dword_13D11E[scratch]]);
                vile_seat(obj);
            } else {
                me->state.b.s3 = 0;
                part1->steps = 0;
            }
        } else if (me->state.b.s4) {
            scratch = part1->steps >> 1;
            if (part1->steps > (short)13)
                part1->steps = 0;
            part1->x += (me->facing.b.left) ? (-2) : (2);
            object_set_frame(part1, &stage_frames[block_set + dword_13D1BE[scratch]]);
            vile_seat(obj);
            if (part1->steps == (short)0)
                sound_play(SND_ARMOR_STEP_1);
            else if (part1->steps == (short)6)
                sound_play(SND_ARMOR_STEP_2);
            part1->steps++;
            if (!(me->timer--)) {
                object_set_frame(part1, &stage_frames[rider_set + 10]);
                vile_seat(obj);
                me->state.b.s4 = 0;
                part1->steps = 0;
            }
        } else if (me->state.b.s7) {
            scratch = ((me->steps++) >> 2) * 3;
            if (dword_13D16E[scratch] >= 0) {
                object_set_frame(me, &stage_frames[rider_set + dword_13D16E[scratch]]);
                object_set_frame(part2, &stage_frames[rider_set + dword_13D172[scratch]]);
                object_set_frame(part3, &stage_frames[rider_set + dword_13D176[scratch]]);
            } else {
                me->state.b.s7 = 0;
                me->steps = 0;
            }
            if (object_hurt_player(part3))
                sound_play(SND_ARMOR_PUNCH);
        } else if (me->state.b.s8) {
            part1->facing.all ^= 0x80;
            object_set_frame(part1, &stage_frames[rider_set + 10]);
            vile_seat(obj);
            me->state.b.s8 = 0;
        } else if (me->state.b.s12) {
            if (!part4->state.b.s0) {
                object_spawn_at(part4, part2, 0, 0, &stage_frames[rider_set + 19]);
                FLAGS(part4) |= F_DRAWN | F_ONCE_SEEN;
                part4->state.b.s0 = 1;
                part4->steps = 0;
                me->steps = 0;
            }
            scratch = me->steps++;
            if (((int *)data_13D2AE)[scratch] >= 0) {
                object_set_frame(me, &stage_frames[rider_set + ((int *)data_13D2AE)[scratch]]);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x30;
                me->state.b.s13 = 1;
                me->steps = 0;
            }
        } else if (me->state.b.s13) {
            if (!part4->state.b.s0)
                me->state.b.s13 = 0;
        } else if ((unsigned char)(me->status.all & 2)) {
            part1->x += 8;
            object_set_frame(part1, &stage_frames[rider_set + 10]);
            vile_seat(obj);
            if ((me->timer--) == (short)0) {
                *((unsigned char *)(&me->status.all)) &= ~0x6;
                *((unsigned char *)(&me->status.all)) |= 0x4;
            }
        } else if ((unsigned char)(me->status.all & 0x20)) {
            player_distance = (player.x - part2->x < 0) ? (-(player.x - part2->x)) : (player.x - part2->x);
            if (player.x < me->x && (!me->facing.b.left))
                me->state.b.s8 = 1;
            else if (player.x > me->x && me->facing.b.left)
                me->state.b.s8 = 1;
            else if (me->state.b.s15)
                *((unsigned char *)(&me->status.all)) &= ~0x20;
            else if (!((unsigned short)(me->state.all & 0xE00))) {
                switch (rand() % 6) {
                case 0:
                    me->state.b.s4 = 1;
                    me->timer = 7;
                    break;
                case 1:
                    me->state.b.s9 = 1;
                    me->timer = player_distance / 8;
                    break;
                case 2:
                    me->state.b.s6 = 1;
                    me->aim_x = player_distance / 9;
                    break;
                default:
                    if (player_distance <= 32 && player.hits > (short)4)
                        me->state.b.s7 = 1;
                    if (player.hits <= (short)4 && (!(rand() % 2)) && (!part4->state.b.s0)
                            && (!me->state.b.s15))
                        me->state.b.s12 = 1;
                    break;
                }
            }
        } else {
            anim_run(vile_intro_script, me);
            switch (anim_cmd) {
            case 11:
                layer_render(part1, 1, 3);
                part1->x += push_x;
                part1->y += push_y;
                object_set_frame(part1, part1->frame);
                vile_seat(obj);
                if (!obj->state.b.s0)
                    me->anim_step++;
                break;
            case 9:
                me->state.b.s1 = 1;
                me->aim_y = -8;
                part1->speed_y = 0;
                sound_play(SND_ARMOR_JUMP);
                break;
            case 15:
                if ((unsigned char)(me->status.all & 0x10)) {
                    *((unsigned char *)(&me->status.all)) &= ~0x10;
                    player.type = XT_PLAY;
                    me->anim_step++;
                }
                break;
            case 13:
                me->timer = 40;
                me->state.b.s10 = 1;
                sound_play(SND_ARMOR_DASH);
                break;
            case 14:
                if (me->state.b.s10)
                    *((unsigned char *)(&me->status.all)) |= 0x40;
                else
                    me->anim_step++;
                break;
            case 10:
                *((unsigned char *)(&me->status.all)) |= 0x20;
                break;
            case 1:
                if (!((unsigned short)(me->state.all & 0xE00))) {
                    player_distance = player.x + 64 - part2->x;
                    if (player_distance >= 0 && me->facing.b.left)
                        me->state.b.s8 = 1;
                    else if (player_distance < 0 && (!me->facing.b.left)) {
                        me->state.b.s8 = 1;
                    } else {
                        me->state.b.s4 = 1;
                        me->timer = ((player_distance < 0) ? (-player_distance) : (player_distance)) / 2;
                        me->anim_step++;
                    }
                }
                break;
            case 2:
                if (player.x < me->x && (!me->facing.b.left))
                    me->state.b.s8 = 1;
                else if (player.x > me->x && me->facing.b.left)
                    me->state.b.s8 = 1;
                else
                    me->anim_step++;
                break;
            case 3:
                object_set_frame(me, &stage_frames[rider_set + dword_13D2FE[anim_args]]);
                object_set_frame(part2, &stage_frames[rider_set + dword_13D302[anim_args]]);
                object_set_frame(part3, &stage_frames[rider_set + dword_13D306[anim_args]]);
                break;
            case 4:
                player.type = XT_POSE;
                player.x = part3->boxes[4];
                player.y = part3->boxes[5];
                camera_sliding = 1;
                camera_target_x = player.x - 0xA0;
                music_set_volume(0, 0x7D0);
                break;
            case 5:
                if (camera_sliding == (unsigned short)0)
                    me->anim_step++;
                break;
            case 6:
                if (dialog_run(anim_args, anim_arg_2) & 0x8000)
                    me->anim_step++;
                break;
            case 7:
                *((unsigned char *)(&me->status.all)) |= 1;
                vile_scene = 1;
                break;
            case 8:
                if (part1->flags.pushed) {
                    object_spawn(part3, OBJ_EXPLOSION);
                    part3->aim_x = -16;
                    part3->aim_y = -10;
                    object_spawn(part3, OBJ_DEBRIS);
                    part2->flags.pushed = 0;
                    me->anim_step++;
                    *((unsigned char *)(&me->status.all)) |= 2;
                    me->timer = 12;
                    object_set_frame(me, &stage_frames[rider_set + 3]);
                    object_set_frame(part2, &stage_frames[rider_set]);
                    object_set_frame(part3, &stage_frames[rider_set + 14]);
                    part3->timer = 0;
                    player.type = XT_TALK;
                    player.state.x.let_go = 1;
                    player.anim_step = 0;
                    music_play(5, 0);
                }
                break;
            case 16:
                if ((unsigned short)(me->status.all & 0x80)) {
                    *((unsigned char *)(&me->status.all)) &= ~0x80;
                    me->state.b.s1 = 1;
                    me->aim_x = 0;
                    me->aim_y = -32;
                    part1->speed_x = 0;
                    part1->speed_y = 0;
                    me->anim_step++;
                } else {
                    hit = part3->timer;
                    part3->timer++;
                    if (!((unsigned char)(hit & 7))) {
                        spawner.x = part3->boxes[4];
                        spawner.y = part3->boxes[5];
                        spawner.facing.all = part3->facing.all;
                        spawner.aim_y = -4;
                        if ((unsigned char)(rand() & 1)) {
                            spawner.aim_x = -3;
                            spawner.y -= 8;
                        } else {
                            spawner.aim_x = 2;
                        }
                        object_spawn(&spawner, OBJ_SMOKE);
                    }
                }
                break;
            case 12:
                break;
            }
        }
        if (me->state.b.s6) {
            part4->x = part2->boxes[8];
            part4->y = part2->boxes[9];
            part4->facing.all = part2->facing.all;
            object_set_frame(part4, &stage_frames[block_set + 15]);
            part4->flags.drawn = 1;
        }
    } else {
        FLAGS(me) = 0;
        FLAGS(part2) = 0;
        FLAGS(part1) = 0;
        FLAGS(part3) = 0;
        FLAGS(part4) = 0;
    }
    part2->hits = 64;
    part1->hits = 64;
    object_hurt_player(part2);
    if (player.hits <= (short)0)
        player.hits = 1;
    if (part4->state.b.s0 && vile_catch_shot(part4))
        me->state.b.s15 = 1;
    if (part2->flags.hurt)
        object_flash(part2);
    else if (part1->flags.hurt)
        object_flash(part1);
}

/* Vile and his arm on the ride armor, where it is now */
void vile_seat(struct object *obj)
{
    struct object *part3;
    struct object *part2;
    struct object *part1;

    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part2->x = part1->x;
    part2->y = part1->top - part2->frame->boxes[3];
    part2->facing.all = part1->facing.all;
    object_set_frame(part2, part2->frame);
    object_spawn_at(obj, part2, 0, 0, obj->frame);
    object_spawn_at(part3, part2, 0, 0, part3->frame);
}

/* the shot that holds X; returns 1 when it has him */
short vile_catch_shot(struct object *obj)
{
    long v1;

    v1 = obj->steps >> 1;
    if (!v1) {
        obj->steps++;
        return 0;
    }
    if (!obj->flags.drawn)
        obj->state.b.s0 = 0;
    if (v1 == 1) {
        if (obj->steps == (short)2) {
            obj->x = obj->boxes[0];
            obj->y = obj->boxes[2];
            object_aim_at(obj, player.x, player.y, 4);
        }
        obj->frame = &stage_frames[block_set + 7];
        obj->steps++;
    } else {
        if (v1 == 2) {
            obj->frame = &stage_frames[block_set + 8];
            obj->steps++;
            goto L2;
        }
        if (v1 == 3) {
            obj->frame = &stage_frames[block_set + 7];
            obj->steps++;
        } else {
            obj->steps = 6;
            obj->frame = &stage_frames[block_set + 8];
        }
    }
L2:
    ;
    obj->x += obj->aim_x;
    obj->y += obj->aim_y;
    object_step(obj);
    object_set_frame(obj, obj->frame);
    if (((unsigned char)(hitbox_collide(&player, obj) & 2)) != 0) {
        obj->flags.drawn = 0;
        obj->state.b.s0 = 0;
        player.type = XT_DROP;
        object_spawn(&player, OBJ_STUN_FIELD);
        return 1;
    }
    return 0;
}
