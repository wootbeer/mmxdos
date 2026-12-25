/* Made by tools/port_enemies.py from match/enemies/anglerge.c: not to be edited. */
/* Anglerge: a big machine like a fish, in stage 1. It rises out of the ground, and the
 * camera stops there. By turns it sucks X in with its mouth (or blows him away), and lets out four
 * chains, two over it and two under, which creep round corners at X with a claw at their front. */
#include "enemy.h"

extern int shake;                       /* the screen shakes this many frames */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int type_slots[];                /* objects in a group, by type */
extern int camera_x, ember_set, scratch, anglerge_old_left, anglerge_old_right, anglerge_propeller_frames[];
extern struct anim_step anglerge_back_script_1[], anglerge_back_script_2[], anglerge_front_script_2[],
        anglerge_front_script_1[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern short spawn_in_view_x(struct object *spot, short again);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void drop_random_item(struct object *obj);
extern void object_flash(struct object *obj);
#include "anglerge.h"

/* its state */
#define way_1        s0                 /* which of two ways the chains go */
#define camera_there s1
#define chains_out   s2                 /* else it sucks or blows */
#define done         s3                 /* with either: the next is chosen */
#define wrecked      s4
#define risen        s6                 /* it has come up to its place */
#define blowing      s7                 /* not sucking */
/* its lure's */
#define broken s4
#define loose  s5                       /* falling, with its stalk */

/* NOT YET MATCHING: 109 of 1238 instructions differ, 64 of them only in a local's stack slot. */
void enemy_5B_anglerge(struct object *obj)
{
    struct object *me;
    struct object *lure;
    long i;
    long j;
    struct object *links;
    long time;
    long flip;                          /* the claw is at the picture's other end */
    long n;
    struct object *propeller;
    struct object *stream;              /* in its mouth */
    struct object *stalk;               /* what the lure hangs from */
    long dir;                           /* the way a bend goes: 0 up, 1 down */
    long side;                          /* 0 the chains over it, 1 those under */
    long step;
    struct object *chain[4][3];         /* over, over, under, under it: the chain, its claw, its end */
    long k;

    me = obj;
    propeller = &obj[1];
    stream = &obj[2];
    stalk = &obj[3];
    lure = &obj[4];
    for (n = 0; n < 4; n++) {
        links = &obj[n * 3 + 5];
        for (k = 0; k < 3; k++)
            chain[n][k] = &links[k];
    }
    if (!me->flags.on_screen) {
        if (!spawn_in_view_x(obj, 0))
            return;
        scratch = obj->type;
        palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
        object_reset(me, obj, 0x5B, &stage_frames[ember_set], 64);
        me->spawn_x = me->x;
        me->spawn_y = me->y;
        me->y += 64;
        object_set_frame(me, HOST(me->frame));
        FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        me->weapon = 5;
        me->damage = 4;
        propeller->flags.drawn = 1;
        KEEP(propeller->frame, &stage_frames[ember_set + 1]);
        propeller->x = me->points[4];
        propeller->y = me->points[5];
        propeller->steps = 0;
        stream->flags.drawn = 1;
        KEEP(stream->frame, &stage_frames[ember_set + 4]);
        stalk->flags.drawn = 1;
        KEEP(stalk->frame, &stage_frames[ember_set + 9]);
        stalk->steps = 0;
        FLAGS_LOW(lure) |= F_SHOOTABLE | F_DRAWN;
        KEEP(lure->frame, &stage_frames[ember_set + 8]);
        lure->weapon = 5;
        lure->hits = 6;
        lure->damage = 4;
        anglerge_old_left = *((int *)INTO((stage_scroll + 24)));
        anglerge_old_right = *((int *)INTO((stage_scroll + 28)));
        *((int *)INTO((stage_scroll + 28))) = me->range_left + 0x140;
        sound_play(SND_ANGLERGE_WALL);
    } else {
        if ((!me->state.b.camera_there) || (!me->state.b.risen)) {
            if (!me->state.b.risen) {
                shake = 15;
                me->y -= 2;
                for (i = 0; i < 17; i++)
                    obj[i].flags.list_0 = 1;
                if (me->y <= me->spawn_y) {
                    me->y = me->spawn_y;
                    me->state.b.risen = 1;
                    me->weapon = 7;
                    lure->weapon = 7;
                    for (i = 0; i < 17; i++)
                        obj[i].flags.list_0 = 0;
                    for (n = 0; n < 4; n++) {
                        chain[n][0]->steps = 0;
                        chain[n][0]->y = me->points[2];
                        FLAGS(chain[n][0]) = 0;
                        chain[n][0]->weapon = 3;
                        chain[n][0]->hits = 0;
                        if (n % 2 == 0)
                            chain[n][0]->x = me->points[0];
                        else
                            chain[n][0]->x = me->points[1];
                        for (k = 0; k < 3; k++)
                            chain[n][k]->damage = 2;
                    }
                }
            }
            if (!me->state.b.camera_there) {
                if (camera_x == me->range_left) {
                    me->state.b.camera_there = 1;
                    *((int *)INTO((stage_scroll + 24))) = me->range_left;
                    me->state.b.chains_out = 1;
                } else {
                    camera_sliding = 1;
                    camera_free = 0;
                    camera_target_x = me->range_left;
                }
            }
            object_set_frame(me, HOST(me->frame));
            propeller->x = me->points[4];
            propeller->y = me->points[5];
            object_set_frame(propeller, HOST(propeller->frame));
            stream->x = me->points[6];
            stream->y = me->points[7];
            object_set_frame(stream, HOST(stream->frame));
            stalk->x = me->points[8];
            stalk->y = me->points[9];
            object_set_frame(stalk, HOST(stalk->frame));
            lure->x = stalk->points[4];
            lure->y = stalk->points[5];
            object_set_frame(lure, HOST(lure->frame));
            return;
        }
        if (me->hits > (short)0 && (!me->state.b.chains_out)) {
            if ((!player.flags.hurt) && player.y >= me->check_top && player.y <= me->check_bottom
                    && player.x < stream->x && me->timer < (short)0x70) {
                if (me->state.b.blowing)
                    player.speed_x -= 3;
                else
                    player.speed_x += 3;
                player.state.x.pulled = 1;
            }
            if (stream->timer < (short)0x80 && (!((unsigned char)(stream->timer & 3)))) {
                if (me->state.b.blowing) {
                    spawner.x = stream->x - 16;
                    spawner.y = stream->y - 8;
                    spawner.aim_x = me->range_left + (rand() & 0x3F);
                    spawner.aim_y = stream->y + ((rand() & 0x3F) - 32);
                } else {
                    spawner.x = me->range_left + (rand() & 0x3F);
                    spawner.y = stream->y + ((rand() & 0x3F) - 32);
                    spawner.aim_x = stream->x - 16;
                    spawner.aim_y = stream->y - 8;
                }
                object_spawn(&spawner, OBJ_ANGLERGE_SUCTION);
                if (!((unsigned char)(stream->timer & 7)))
                    sound_play(SND_SUCTION);
            }
            stream->steps = stream->timer % 12;
            KEEP(stream->frame, &stage_frames[ember_set + 4 + stream->steps / 3]);
            stream->timer++;
            if (stream->timer >= (short)0x90)
                me->state.b.done = 1;
        } else if (me->state.b.chains_out) {
            if (me->steps < (short)10) {
                me->steps++;
                me->timer = 0;
                if ((unsigned char)(rand() & 0x20))
                    me->state.b.way_1 = 1;
                else
                    me->state.b.way_1 = 0;
            } else {
                if (me->timer % 2 == 0) {
                    time = me->timer / 2;
                    for (n = 0; n < 4; n++) {
                        anim_cmd = 0;
                        flip = 0;
                        if (time < 10) {
                            chain[n][0]->flags.drawn = 1;
                            KEEP(chain[n][0]->frame, &stage_frames[ember_set + 31 + (n >> 1) * 7]);
                            if (!(time & 3))
                                chain[n][0]->x++;
                            else if ((time & 3) == 2)
                                chain[n][0]->x--;
                            chain[n][1]->flags.drawn = 1;
                            if (time < 7)
                                KEEP(chain[n][1]->frame, &stage_frames[ember_set + 12 + (time & 1)
                                        + (n >> 1) * 6]);
                            else
                                KEEP(chain[n][1]->frame, &stage_frames[(n >> 1) * 6 + (ember_set + 14)]);
                        } else if (time < 16) {
                            KEEP(chain[n][0]->frame, &stage_frames[(time - 10) / 2 + 1 + (ember_set + 31)
                                    + n / 2 * 7]);
                            chain[n][1]->flags.drawn = 1;
                            KEEP(chain[n][1]->frame, &stage_frames[ember_set + 17 + n / 2 * 6]);
                            if (time == 15) {
                                chain[n][0]->flags.shootable = 1;
                                chain[n][0]->flags.hurt = 0;
                                chain[n][0]->weapon = 3;
                                chain[n][0]->hits = 2;
                                chain[n][2]->flags.drawn = 1;
                                chain[n][2]->facing.b.left = 1;
                                if (n / 2 == 0)
                                    KEEP(chain[n][2]->frame, &stage_frames[ember_set + 27]);
                                else
                                    KEEP(chain[n][2]->frame, &stage_frames[ember_set + 25]);
                            }
                            chain[n][0]->anim_step = 0;
                        } else {
                            for (k = 0; k < 3; k++)
                                chain[n][k]->facing.b.left = 0;
                            dir = n >> 1;
                            side = dir;
                            if (me->state.b.way_1) {
                                if (!(n & 1))
                                    anim_run(anglerge_front_script_1, chain[n][0]);
                                else
                                    anim_run(anglerge_back_script_1, chain[n][0]);
                            } else if (!(n & 1))
                                anim_run(anglerge_front_script_2, chain[n][0]);
                            else
                                anim_run(anglerge_back_script_2, chain[n][0]);
                            if (chain[n][0]->hits <= (short)0 && chain[n][0]->flags.drawn) {
                                anim_cmd = 8;
                                spawner.x = chain[n][0]->x;
                                spawner.y = chain[n][0]->y;
                                KEEP(spawner.frame, HOST(chain[n][0]->frame));
                                object_spawn(&spawner, OBJ_EXPLOSION);
                            }
                            if (time == 16) {
                                chain[n][0]->x = chain[n][0]->points[8];
                                chain[n][0]->y = chain[n][0]->points[9];
                                KEEP(chain[n][0]->frame, &stage_frames[ember_set + 29]);
                                KEEP(chain[n][1]->frame, &stage_frames[ember_set + 17 + side * 6]);
                                KEEP(chain[n][2]->frame, &stage_frames[ember_set + 26]);
                            }
                            switch (anim_cmd) {
                            case 1: /* goes left */
                                KEEP(chain[n][0]->frame, &stage_frames[ember_set + 29]);
                                KEEP(chain[n][1]->frame, &stage_frames[ember_set + 17 + side * 6]);
                                KEEP(chain[n][2]->frame, &stage_frames[ember_set + 26]);
                                chain[n][0]->x -= 11;
                                chain[n][0]->steps = 0;
                                break;
                            case 2: /* outward: up, or down for the lower two */
                                KEEP(chain[n][0]->frame, &stage_frames[ember_set + 30]);
                                KEEP(chain[n][1]->frame, &stage_frames[side * 6 + (ember_set + 15)]);
                                KEEP(chain[n][2]->frame, &stage_frames[ember_set + 28]);
                                if (!side) {
                                    chain[n][0]->y -= 11;
                                } else {
                                    flip = 1;
                                    chain[n][0]->y += 11;
                                }
                                chain[n][0]->steps = 0;
                                break;
                            case 3: /* back inward */
                                KEEP(chain[n][0]->frame, &stage_frames[ember_set + 30]);
                                KEEP(chain[n][1]->frame, &stage_frames[(1 - side) * 6 + (ember_set + 15)]);
                                KEEP(chain[n][2]->frame, &stage_frames[ember_set + 24]);
                                if (!side) {
                                    flip = 1;
                                    chain[n][0]->y += 11;
                                } else {
                                    chain[n][0]->y -= 11;
                                }
                                chain[n][0]->steps = 0;
                                break;
                            case 5: /* from left to inward: the bend */
                                dir = 1 - side;
                            case 4: /* from left to outward: the bend */
                                step = chain[n][0]->steps;
                                chain[n][0]->facing.b.left = 0;
                                chain[n][2]->facing.b.left = 0;
                                switch (step) {
                                case 0:
                                    object_set_frame(chain[n][0], HOST(chain[n][0]->frame));
                                    chain[n][0]->x = chain[n][0]->points[4];
                                    KEEP(chain[n][0]->frame, &stage_frames[dir * 7 + (ember_set + 35) + step]);
                                    KEEP(chain[n][1]->frame, &stage_frames[ember_set + 16 + dir * 6]);
                                    KEEP(chain[n][2]->frame, &stage_frames[ember_set + 26]);
                                    break;
                                case 1:
                                    KEEP(chain[n][0]->frame, &stage_frames[dir * 7 + (step + (ember_set + 35))]);
                                    KEEP(chain[n][1]->frame, &stage_frames[dir * 6 + (ember_set + 15)]);
                                    KEEP(chain[n][2]->frame, &stage_frames[ember_set + 26]);
                                    break;
                                case 2:
                                    KEEP(chain[n][0]->frame, &stage_frames[dir * 7 + (ember_set + 35 + step)]);
                                    KEEP(chain[n][0]->frame, &stage_frames[ember_set + 30]);
                                    KEEP(chain[n][1]->frame, &stage_frames[dir * 6 + (ember_set + 15)]);
                                    if (!dir) {
                                        chain[n][0]->y -= 22;
                                        KEEP(chain[n][2]->frame, &stage_frames[ember_set + 27]);
                                    } else {
                                        flip = 1;
                                        chain[n][0]->y += 22;
                                        KEEP(chain[n][2]->frame, &stage_frames[ember_set + 25]);
                                    }
                                    break;
                                }
                                chain[n][0]->steps++;
                                if (chain[n][0]->steps >= (short)3) {
                                    chain[n][0]->steps = 0;
                                    chain[n][0]->anim_step++;
                                }
                                break;
                            case 7: /* from inward to left */
                                dir = 1 - side;
                            case 6: /* from outward to left */
                                flip = 1;
                                step = chain[n][0]->steps;
                                chain[n][0]->facing.b.left = 1;
                                chain[n][2]->facing.b.left = 0;
                                switch (step) {
                                case 0:
                                    object_set_frame(chain[n][0], HOST(chain[n][0]->frame));
                                    if (!dir)
                                        chain[n][0]->y = chain[n][0]->points[5];
                                    else
                                        chain[n][0]->y = chain[n][0]->points[7];
                                    KEEP(chain[n][0]->frame, &stage_frames[ember_set + 35 + (2 - step)
                                            + (1 - dir) * 7]);
                                    KEEP(chain[n][1]->frame, &stage_frames[ember_set + 16 + dir * 6]);
                                    if (!dir)
                                        KEEP(chain[n][2]->frame, &stage_frames[ember_set + 28]);
                                    else
                                        KEEP(chain[n][2]->frame, &stage_frames[ember_set + 24]);
                                    break;
                                case 1:
                                    KEEP(chain[n][0]->frame, &stage_frames[(1 - dir) * 7 + (ember_set + 35
                                            + (2 - step))]);
                                    KEEP(chain[n][1]->frame, &stage_frames[ember_set + 17 + dir * 6]);
                                    if (!dir)
                                        KEEP(chain[n][2]->frame, &stage_frames[ember_set + 28]);
                                    else
                                        KEEP(chain[n][2]->frame, &stage_frames[ember_set + 24]);
                                    break;
                                case 2:
                                    chain[n][0]->x -= 22;
                                    KEEP(chain[n][0]->frame, &stage_frames[ember_set + 35 + (2 - step)
                                            + (1 - dir) * 7]);
                                    KEEP(chain[n][1]->frame, &stage_frames[ember_set + 17 + dir * 6]);
                                    if (!dir)
                                        KEEP(chain[n][2]->frame, &stage_frames[ember_set + 27]);
                                    else
                                        KEEP(chain[n][2]->frame, &stage_frames[ember_set + 25]);
                                    break;
                                }
                                chain[n][0]->steps++;
                                if (chain[n][0]->steps >= (short)3) {
                                    chain[n][0]->steps = 0;
                                    chain[n][0]->anim_step++;
                                }
                                break;
                            case 8: /* gone, back in its hatch */
                                FLAGS(chain[n][0]) = 0;
                                chain[n][0]->facing.all = 0;
                                KEEP(chain[n][0]->frame, &stage_frames[ember_set + 31 + side * 7]);
                                chain[n][0]->hits = 0;
                                FLAGS(chain[n][1]) = 0;
                                chain[n][1]->facing.all = 0;
                                FLAGS(chain[n][2]) = 0;
                                chain[n][2]->facing.all = 0;
                                if (!(n & 1))
                                    chain[n][0]->x = me->points[0] + 1;
                                else
                                    chain[n][0]->x = me->points[1] + 1;
                                chain[n][0]->y = me->points[2];
                                break;
                            }
                            if (chain[n][0]->flags.drawn) {
                                object_hurt_player(chain[n][0]);
                                object_hurt_player(chain[n][1]);
                                object_hurt_player(chain[n][2]);
                            }
                        }
                        object_set_frame(chain[n][0], HOST(chain[n][0]->frame));
                        if (flip) {
                            chain[n][1]->x = chain[n][0]->points[6];
                            chain[n][1]->y = chain[n][0]->points[7];
                            chain[n][2]->x = chain[n][0]->points[4];
                            chain[n][2]->y = chain[n][0]->points[5];
                        } else {
                            chain[n][1]->x = chain[n][0]->points[4];
                            chain[n][1]->y = chain[n][0]->points[5];
                            chain[n][2]->x = chain[n][0]->points[6];
                            chain[n][2]->y = chain[n][0]->points[7];
                        }
                        object_set_frame(chain[n][1], HOST(chain[n][1]->frame));
                        object_set_frame(chain[n][2], HOST(chain[n][2]->frame));
                    }
                }
                me->timer++;
                k = 0;
                for (j = 0; j < 4; j++) {
                    if (chain[j][0]->flags.drawn)
                        k = 1;
                }
                if (!k) {
                    me->state.b.done = 1;
                    me->steps = 0;
                    me->timer = 0;
                }
            }
        }
    }
    if (me->hits <= (short)0) {
        if (!me->state.b.wrecked) {
            lure->flags.shootable = 0;
            lure->hits = 0;
            me->state.b.wrecked = 1;
            me->aim_x = 0;
            sound_play(SND_SUB_BLAST);
        }
        if (!(me->aim_x & 2))
            me->flags.drawn = 1;
        else
            me->flags.drawn = 0;
        if (!(me->aim_x & 3)) {
            n = me->x - 30 + (rand() & 0x3F);
            k = me->y - 10 + (rand() & 0xF);
            spawner.x = n;
            spawner.y = k;
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        if (me->aim_x == 51 && me->state.b.chains_out && (!me->state.b.done))
            me->aim_x = 47;
        me->aim_x++;
        if (me->aim_x == 52)
            drop_random_item(propeller);
        else if (me->aim_x == 56)
            drop_random_item(stream);
        else if (me->aim_x == 60)
            drop_random_item(me);
        else if (me->aim_x > 63) {
            *((int *)INTO((stage_scroll + 24))) = anglerge_old_left;
            *((int *)INTO((stage_scroll + 28))) = anglerge_old_right;
            for (n = 0; n < type_slots[obj->type]; n++) {
                FLAGS(&obj[n]) = 0;
                obj[n].state.all = 0;
            }
            camera_free = 1;
            return;
        }
    } else {
        object_hurt_player(me);
    }
    KEEP(propeller->frame, &stage_frames[ember_set + 1 + anglerge_propeller_frames[propeller->steps / 8]]);
    propeller->steps++;
    propeller->steps &= 0x1F;
    KEEP(stalk->frame, &stage_frames[ember_set + 9 + stalk->steps / 11]);
    stalk->steps++;
    stalk->steps %= (short)33;
    if (lure->hits <= (short)0 && (lure->flags.drawn || lure->state.b.loose)) {
        if (!lure->state.b.broken) {
            *((unsigned char *)(&lure->state)) |= BIT(loose) | BIT(broken);
            lure->steps = 0;
            object_spawn(stalk, OBJ_EXPLOSION);
            lure->aim_x = -4;
            lure->aim_y = -4;
            stalk->aim_x = -4;
            stalk->aim_y = -4;
        }
        lure->x += lure->aim_x;
        lure->y += lure->aim_y;
        lure->aim_y++;
        stalk->x += stalk->aim_x;
        stalk->y += stalk->aim_y;
        stalk->aim_y++;
        if (lure->steps / 2 % 2)
            lure->flags.drawn = 1;
        else
            lure->flags.drawn = 0;
        lure->steps++;
        if (lure->steps >= (short)25) {
            lure->state.b.loose = 0;
            FLAGS_LOW(lure) &= ~(F_DRAWN | F_HURT);
            FLAGS_LOW(stalk) &= ~(F_DRAWN | F_HURT);
        }
    } else {
        object_hurt_player(lure);
    }
    object_set_frame(me, HOST(me->frame));
    propeller->x = me->points[4];
    propeller->y = me->points[5];
    object_set_frame(propeller, HOST(propeller->frame));
    stream->x = me->points[6];
    stream->y = me->points[7];
    object_set_frame(stream, HOST(stream->frame));
    if (!lure->state.b.loose) {
        stalk->x = me->points[8];
        stalk->y = me->points[9];
    }
    object_set_frame(stalk, HOST(stalk->frame));
    lure->x = stalk->points[4];
    lure->y = stalk->points[5];
    object_set_frame(lure, HOST(lure->frame));
    if (me->hits > (short)0 && me->state.b.done) {
        me->state.b.done = 0;
        if ((!me->state.b.chains_out) || (!((unsigned char)(rand() & 3)))) {
            me->state.b.chains_out = 1;
            me->state.b.blowing = 0;
        } else {
            me->state.b.chains_out = 0;
            if (!((unsigned char)(rand() & 0x80)))
                me->state.b.blowing = 1;
            else
                me->state.b.blowing = 0;
        }
        stream->timer = 0;
    }
    if (me->flags.hurt && me->hits > (short)0)
        object_flash(me);
}
