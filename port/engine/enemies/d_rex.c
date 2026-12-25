/* Made by tools/port_enemies.py from match/enemies/d_rex.c: not to be edited. */
/* D-Rex, the boss of Sigma 3: a head that flies over its lower half. The lower half rams from wall to
 * wall, shaking the floor, and throws X off his feet; the head crosses the room, swoops, falls on the lower
 * half to crush X between them, or shoots a ball of lightning. Under 16 hits left, both are twice as fast. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern int shake_time;                  /* the frames the screen still shakes */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int light_next, camera_x, flash_set, frame_count, probe_dy, probe_h, probe_dx, scratch;
extern unsigned char stages_done_high;
extern char d_rex_script[], boss_bar_frame[], x_frame_75[];
extern unsigned short land_hit, camera_free_y;
extern void palette_set_band(int set, int band, short unused);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void music_set_volume(int volume, int ms);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void object_step(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_save_box(struct object *obj);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
#include "d_rex.h"

/* the head's state (obj itself) */
#define filling       s0                /* its energy bar fills */
#define dropping_in   s1                /* both halves fall into the room, the head onto the other */
#define venting       s2                /* a jolt, and smoke from its three vents */
#define rising        s3                /* to its height over the lower half */
#define choosing      s4                /* 16 frames, then one of three attacks */
#define crossing      s5                /* to the other side, level */
#define swooping      s6                /* down and across */
#define climbing_back s7                /* back up the way it swooped */
#define nearing       s8                /* down to just over the lower half */
#define charging      s9                /* the ball of lightning grows in its mouth */
#define firing        s10               /* the ball flies at X */
#define lining_up     s11               /* moves till it is right over the lower half */
#define slamming      s12               /* falls on the lower half */
#define ready         s15               /* the step is over: the script goes on */
/* the lower half's */
#define awake     s0                    /* the fight is on */
#define resting   s1                    /* 32 frames, between two charges */
#define ramming   s2                    /* runs till it meets a wall */
#define following s3                    /* keeps under the head */
#define shaking   s12                   /* the floor shakes: X falls if he stands or slides on a wall */
#define thrown    s13                   /* X is in the air, helpless, till the shaking ends */
#define bounced   s14                   /* he has landed once and bounced */

/* the group: the head (obj), the ball of lightning, the glow round it, the lower half */
void enemy_7A_d_rex(struct object *obj)
{
    struct object *me;
    struct object *ball;
    struct object *glow;
    struct object *lower;
    long n;
    long random;
    long i;

    me = obj;
    ball = &obj[1];
    glow = &obj[2];
    lower = &obj[3];
    if (!me->flags.on_screen) {
        if (player.x > obj->range_left && (!camera_sliding)) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band + 2, 3);
            object_reset(me, obj, 0x7A, &stage_frames[flash_set], 33);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->flags.list_2 = 1;
            me->state.all = 0;
            me->state.b.ready = 1;
            me->weapon = 6;
            me->damage = 4;
            me->facing.all = 0;
            me->speed_x = 0;
            me->speed_y = 0;
            me->steps = 0;
            me->timer = 0;
            object_reset(lower, obj, 0x7A, &stage_frames[flash_set + 3], 1);
            FLAGS_LOW(lower) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            lower->state.all = 0;
            lower->weapon = 0;
            lower->damage = 6;
            lower->facing.all = 0;
            lower->speed_x = 0;
            lower->speed_y = 0;
            lower->steps = 0;
            lower->timer = 0;
            ball->damage = 8;
            glow->timer = 0x80;
            camera_free = 0;
            camera_free_y = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.ready) {
            anim_run(d_rex_script, obj);
            switch (anim_cmd) {
            case 1:                     /* waits till X can act, then holds him */
                if (player.type == XT_PLAY) {
                    player.type = XT_SHOW;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:                     /* drops in */
                me->state.b.ready = 0;
                me->state.b.dropping_in = 1;
                me->steps = 0;
                break;
            case 3:                     /* its energy fills */
                me->state.b.ready = 0;
                me->state.b.filling = 1;
                me->steps = 0;
                break;
            case 4:                     /* the fight starts */
                player.type = XT_PLAY;
                *((unsigned char *)(&lower->state)) |= BIT(following) | BIT(awake);
                lower->steps = 0;
                music_play(7, 0);
                break;
            case 5:                     /* its vents smoke */
                me->state.b.ready = 0;
                me->state.b.venting = 1;
                me->steps = 0;
                break;
            case 6:                     /* the head rises, the lower half rests */
                me->state.b.ready = 0;
                me->state.b.rising = 1;
                me->steps = 0;
                lower->state.all &= ~(BIT(following) | BIT(resting));
                lower->state.b.resting = 1;
                lower->steps = 0;
                break;
            case 7:                     /* chooses an attack */
                me->state.b.ready = 0;
                me->state.b.choosing = 1;
                me->steps = 0;
                break;
            case 8:                     /* crosses the room */
                me->state.b.ready = 0;
                me->state.b.crossing = 1;
                me->steps = 0;
                me->aim_x = (camera_x + 0xA0 > me->x) ? (2) : (-2);
                if (me->hits < (short)16)
                    me->aim_x += me->aim_x;
                break;
            case 9:                     /* swoops */
                me->state.b.ready = 0;
                me->state.b.swooping = 1;
                me->steps = 0;
                me->aim_x = (camera_x + 0xA0 > me->x) ? (2) : (-3);
                if (me->hits < (short)16)
                    me->aim_x += me->aim_x;
                break;
            case 10:                    /* climbs back */
                me->state.all &= ~(BIT(ready) | BIT(climbing_back));
                me->state.b.climbing_back = 1;
                me->steps = 0;
                break;
            case 11:                    /* back to its side; the lower half comes along */
                if (me->x < obj->spawn_x) {
                    me->state.all &= ~(BIT(ready) | BIT(crossing));
                    me->state.b.crossing = 1;
                    me->steps = 0;
                    me->aim_x = 2;
                    if (me->hits < (short)16)
                        me->aim_x = 4;
                }
                lower->state.all &= ~(BIT(following) | BIT(ramming) | BIT(resting));
                lower->state.b.following = 1;
                if (me->hits < (short)16)
                    lower->aim_x = 4;
                else
                    lower->aim_x = 2;
                break;
            case 12:                    /* comes down to it, once it is there */
                if (lower->x == me->x) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(nearing)) >> 8);
                    me->state.b.nearing = 1;
                    me->steps = 0;
                    obj->anim_step++;
                }
                break;
            case 13:                    /* charges the ball */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(charging)) >> 8);
                me->state.b.charging = 1;
                me->steps = 0;
                ball->flags.drawn = 1;
                ball->x = me->points[10];
                ball->y = me->points[11];
                ball->facing.all = 0;
                object_set_frame(ball, &stage_frames[flash_set + 4]);
                glow->x = me->points[10];
                glow->y = me->points[11];
                glow->facing.all = 0;
                break;
            case 14:                    /* fires it at X */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(firing)) >> 8);
                me->state.b.firing = 1;
                me->steps = 0;
                glow->timer = 0;
                object_aim_at(ball, player.x, player.y, 14);
                sound_play(SND_FLOOR_SHOT);
                break;
            case 15:                    /* lines up with the lower half */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(lining_up)) >> 8);
                me->state.b.lining_up = 1;
                me->steps = 0;
                me->aim_x = 2;
                if (me->hits < (short)16)
                    me->aim_x = 4;
                lower->state.all &= ~(BIT(following) | BIT(ramming) | BIT(resting));
                lower->state.b.following = 1;
                if (me->hits < (short)16)
                    lower->aim_x = 4;
                else
                    lower->aim_x = 2;
                break;
            case 16:                    /* slams down on it */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(slamming)) >> 8);
                me->state.b.slamming = 1;
                me->steps = 0;
                me->timer = 0;
                me->damage = 10;
                me->speed_y = 0;
                break;
            }
        }
        n = frame_count & 0x7F;
        if (n < 4)
            KEEP(me->frame, &stage_frames[flash_set + 1]);
        else if (n < 8)
            KEEP(me->frame, &stage_frames[flash_set + 2]);
        else if (n < 12)
            KEEP(me->frame, &stage_frames[flash_set + 1]);
        else
            KEEP(me->frame, &stage_frames[flash_set]);
        probe_dy = -12;
        probe_h = 12;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.dropping_in) {
            lower->speed_x = 0;
            if (lower->y < obj->check_top) {
                lower->speed_y++;
                if (lower->speed_y > probe_w)
                    lower->speed_y = probe_w;
                push_y = lower->speed_y;
                land_hit = 0;
            } else {
                land_hit = layer_render(lower, 1, 3);
            }
            lower->y += push_y;
            object_set_frame(lower, &stage_frames[flash_set + 3]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                lower->timer++;
                if (lower->timer == (short)1)
                    lower->speed_y = -6;
                else if (lower->timer == (short)2)
                    lower->speed_y = -2;
                else
                    lower->timer = 2;
            }
            me->steps++;
            if (me->steps > (short)11) {
                me->speed_y++;
                if (me->speed_y > probe_w)
                    me->speed_y = probe_w;
                me->y += me->speed_y;
                object_set_frame(me, HOST(me->frame));
                if (me->speed_y > 0 && me->bottom >= lower->top) {
                    me->timer++;
                    if (me->timer > (short)2) {
                        me->state.all &= ~(BIT(ready) | BIT(dropping_in));
                        me->state.b.ready = 1;
                        me->steps = 0;
                        me->timer = 0;
                        me->speed_y = 0;
                        lower->timer = 0;
                        me->y += lower->top - me->bottom;
                        object_set_frame(me, HOST(me->frame));
                    } else if (me->timer == (short)1) {
                        me->speed_y = -7;
                        sound_play(SND_D_REX_ENGINE);
                    } else {
                        me->speed_y = -4;
                        sound_play(SND_D_REX_ENGINE);
                    }
                }
            }
        } else if (me->state.b.filling) {
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.filling = 0;
                me->state.b.ready = 1;
                player.type = XT_PLAY;
            }
            if (me->hits > (short)32 && me->steps > (short)7) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.venting) {
            me->steps++;
            if (me->steps == (short)1) {
                me->y--;
                object_set_frame(me, HOST(me->frame));
                spawner.x = me->points[4];
                spawner.y = me->points[5];
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_D_REX_VENT);
                spawner.x = me->points[6];
                spawner.y = me->points[7];
                object_spawn(&spawner, OBJ_D_REX_VENT);
                spawner.x = me->points[8];
                spawner.y = me->points[9];
                object_spawn(&spawner, OBJ_D_REX_VENT_2);
            } else if (me->steps < (short)4) {
                me->y++;
                object_set_frame(me, HOST(me->frame));
            } else {
                me->state.b.venting = 0;
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if ((unsigned char)(me->state.all & (BIT(rising) | BIT(venting)))) {
            if (obj->check_top + 42 < me->y) {
                me->y -= 2;
                object_set_frame(me, HOST(me->frame));
            } else {
                me->state.b.rising = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                me->y = obj->check_top + 40;
                object_set_frame(me, HOST(me->frame));
            }
        } else if (me->state.b.choosing) {
            me->steps++;
            if (me->steps > (short)15) {
                me->state.b.choosing = 0;
                me->state.b.ready = 1;
                if (glow->timer < (short)0x80)     /* no ball again within 128 frames */
                    random = rand() % 0xA0;
                else
                    random = rand() & 0xFF;
                if (random < 72)
                    anim_goto(d_rex_script, obj, 0x8003); /* cross */
                else if (random < 0xA0)
                    anim_goto(d_rex_script, obj, 0x8004); /* swoop */
                else
                    anim_goto(d_rex_script, obj, 0x8005); /* the ball */
            }
        } else if (me->state.b.crossing) {
            me->x += me->aim_x;
            object_set_frame(me, HOST(me->frame));
            if (me->aim_x < 0 && obj->range_left + 80 >= me->x) {
                me->state.b.crossing = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                me->x = obj->range_left + 80;
            } else if (me->aim_x > 0 && me->x >= obj->spawn_x) {
                me->state.all &= ~(BIT(ready) | BIT(crossing));
                me->state.b.ready = 1;
                me->steps = 0;
                me->x = obj->spawn_x;
            }
            if (((me->x - lower->x < 0) ? (-(me->x - lower->x)) : (me->x - lower->x)) <= 32
                    && (((me->x - player.x < 0) ? (-(me->x - player.x)) : (me->x - player.x)) <= 32
                    || ((lower->x - player.x < 0) ? (-(lower->x - player.x)) : (lower->x - player.x))
                    <= 32)) {
                me->state.all &= ~(BIT(ready) | BIT(crossing));
                me->state.b.ready = 1;
                me->steps = 0;
                anim_goto(d_rex_script, obj, 0x8006); /* slam */
            }
        } else if (me->state.b.swooping) {
            me->x += me->aim_x;
            me->y++;
            object_set_frame(me, HOST(me->frame));
            if (obj->check_bottom - 56 <= me->y || obj->range_left + 48 >= me->x || me->x >= obj->spawn_x) {
                me->state.all &= ~(BIT(ready) | BIT(swooping));
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if (me->state.b.climbing_back) {
            me->x -= me->aim_x;
            me->y--;
            object_set_frame(me, HOST(me->frame));
            if (obj->check_top + 40 >= me->y) {
                me->state.all &= ~(BIT(ready) | BIT(climbing_back));
                me->state.b.ready = 1;
                me->steps = 0;
                me->y = obj->check_top + 40;
                object_set_frame(me, HOST(me->frame));
            }
        } else if (me->state.b.nearing) {
            me->y++;
            object_set_frame(me, HOST(me->frame));
            if (lower->y - 64 <= me->y) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(nearing)) >> 8);
                me->state.b.ready = 1;
                me->steps = 0;
                me->y = lower->y - 64;
                object_set_frame(me, HOST(me->frame));
            }
        } else if (me->state.b.charging) {
            scratch = obj->type;
            if (me->steps < (short)24 || me->steps >= (short)64) {
                if (!((unsigned char)(me->steps & 6))) {
                    palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band, 3);
                    palette_set_band(type_bands[scratch].set + 3, type_bands[scratch].band + 1, 3);
                } else {
                    palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                    palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
                }
            } else if ((unsigned char)(me->steps & 2)) {
                palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 3, type_bands[scratch].band + 1, 3);
            } else {
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            }
            me->steps++;
            if (me->steps < (short)16)
                object_set_frame(ball, &stage_frames[flash_set + 4 + (me->steps >> 1 & 1)]);
            else if (me->steps < (short)32) {
                glow->flags.drawn = 1;
                object_set_frame(glow, &stage_frames[flash_set + 8 + (me->steps >> 1 & 1)]);
                object_set_frame(ball, &stage_frames[flash_set + 6 + (me->steps >> 1 & 1)]);
            } else if (me->steps < (short)48) {
                object_set_frame(glow, &stage_frames[flash_set + 8 + ((me->steps >> 1 & 1) + 2)]);
                object_set_frame(ball, &stage_frames[flash_set + 6 + (me->steps >> 1 & 1)]);
            } else if (me->steps < (short)64) {
                if ((unsigned char)(me->steps & 2))
                    glow->flags.drawn = 1;
                else
                    glow->flags.drawn = 0;
                object_set_frame(glow, &stage_frames[flash_set + 15]);
                object_set_frame(ball, &stage_frames[flash_set + 12 + (me->steps >> 2 & 1)]);
            } else if (me->steps < (short)80) {
                if ((unsigned char)(me->steps & 2))
                    glow->flags.drawn = 1;
                else
                    glow->flags.drawn = 0;
                object_set_frame(glow, &stage_frames[flash_set + 16]);
                object_set_frame(ball, &stage_frames[flash_set + 12 + ((me->steps >> 2 & 1) + 2)]);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(charging)) >> 8);
                me->state.b.ready = 1;
                me->steps = 0;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            }
            object_hurt_player(ball);
        } else if (me->state.b.firing) {
            ball->x += ball->aim_x;
            ball->y += ball->aim_y;
            object_step(ball);
            glow->x = ball->x;
            glow->y = ball->y;
            me->steps++;
            if ((unsigned char)(me->steps & 2))
                glow->flags.drawn = 1;
            else
                glow->flags.drawn = 0;
            object_set_frame(glow, &stage_frames[flash_set + 16]);
            object_set_frame(ball, &stage_frames[flash_set + 12 + ((me->steps >> 2 & 1) + 2)]);
            if (camera_x - view_left - 48 > ball->x || camera_x + view_right + 0x170 < ball->x) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(firing)) >> 8);
                me->state.b.ready = 1;
                me->steps = 0;
                ball->flags.drawn = 0;
                glow->flags.drawn = 0;
            }
            object_hurt_player(ball);
        } else if (me->state.b.lining_up) {
            if (lower->x - me->aim_x > me->x) {
                me->x += me->aim_x;
                object_set_frame(me, HOST(me->frame));
            } else if (lower->x + me->aim_x < me->x) {
                me->x -= me->aim_x;
                object_set_frame(me, HOST(me->frame));
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(lining_up)) >> 8);
                me->state.b.ready = 1;
                me->steps = 0;
                me->x = lower->x;
                object_set_frame(me, HOST(me->frame));
            }
        } else if (me->state.b.slamming) {
            me->speed_y++;
            if (me->speed_y > 16)
                me->speed_y = 16;
            me->y += me->speed_y;
            object_set_frame(me, HOST(me->frame));
            if (me->speed_y > 0 && me->bottom >= lower->top) {
                me->timer++;
                if (me->timer > (short)2) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(slamming)) >> 8);
                    me->state.b.ready = 1;
                    me->steps = 0;
                    me->timer = 0;
                    me->damage = 4;
                    me->speed_y = 0;
                    me->y += lower->top - me->bottom;
                    object_set_frame(me, HOST(me->frame));
                } else if (me->timer == (short)1) {
                    me->speed_y = -7;
                    sound_play(SND_D_REX_ENGINE);
                } else {
                    me->speed_y = -4;
                    sound_play(SND_D_REX_ENGINE);
                }
            }
        }
        object_save_box(lower);
        if (lower->state.b.awake) {
            if (lower->state.b.resting) {
                lower->steps++;
                if (lower->steps > (short)31) {
                    lower->state.all &= ~(BIT(ramming) | BIT(resting));
                    lower->state.b.ramming = 1;
                    lower->steps = 0;
                    lower->aim_x = (camera_x + 0xA0 > lower->x) ? (2) : (-2);
                    if (me->hits < (short)16)
                        lower->aim_x += lower->aim_x;
                }
            } else if (lower->state.b.ramming) {
                push_y = 0;
                push_x = lower->aim_x;
                lower->speed_x = 0;
                land_hit = layer_render(lower, 1, 1);
                lower->x += push_x;
                object_set_frame(lower, &stage_frames[flash_set + 3]);
                if ((unsigned short)(land_hit & MET_SIDE)) {
                    lower->state.all &= ~(BIT(shaking) | BIT(ramming) | BIT(resting));
                    lower->state.all |= BIT(shaking) | BIT(resting);
                    lower->steps = 0;
                    shake_time = 35;
                    sound_play(SND_HEAVY_LANDING);
                }
            } else if (lower->state.b.following) {
                if (me->x - lower->aim_x > lower->x)
                    lower->speed_x = lower->aim_x;
                else
                    lower->speed_x = (me->x + lower->aim_x < lower->x) ? (-lower->aim_x) : (me->x - lower->x);
                lower->x += lower->speed_x;
                object_set_frame(lower, &stage_frames[flash_set + 3]);
            }
        }
        lower->last_speed_x = lower->speed_x;
        glow->timer++;
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        object_hurt_player(me);
        if (player.bottom > lower->top)
            object_hurt_player(lower);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        ball->flags.drawn = 0;
        glow->flags.drawn = 0;
        shake_time = 0;
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 96) {
        if (me->wreck_time > 79) {
            me->flags.drawn = 0;
            lower->flags.drawn = 0;
        } else if (me->wreck_time > 47) {
            light_next = (79 - me->wreck_time >> 1) + 32;
            if (me->wreck_time == 56)
                sound_play(SND_BIG_EXPLOSION);
        } else if ((unsigned char)(me->wreck_time & 1)) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        } else {
            spawner.x = lower->x + ((rand() & 0x3F) - 32);
            spawner.y = lower->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
    } else if (me->wreck_time < 0x80) {
        light_next = (me->wreck_time - 96 >> 1) + 32;
        me->wreck_time++;
    } else {
        light_next = 15;
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        stages_done_high |= DONE(STAGE_SIGMA_3) >> 8;
        player.type = XT_WIN;
        player.anim_step = 0;
    }
    if (lower->state.b.shaking) {
        if (!shake_time) {
            if (lower->state.b.thrown) {
                *((unsigned char *)(((char *)(&lower->state)) + 1)) &= ~((BIT(bounced) | BIT(thrown)) >> 8);
                player.type = XT_PLAY;
                KEEP(player.frame, x_frames);
                player.speed_x = 0;
                player.speed_y = 0;
                x_posed = 0;
            }
            lower->state.b.shaking = 0;
        } else if (lower->state.b.thrown) {
            push_y = player.speed_y;
            if (!lower->state.b.bounced)
                push_x = (player.facing.b.left) ? (1) : (-1);
            land_hit = layer_render(&player, 1, 0);
            player.x += push_x;
            if (((unsigned short)(land_hit & MET_FLOOR)) && (!lower->state.b.bounced)) {
                player.speed_y = -4;
                lower->state.b.bounced = 1;
            }
            object_set_frame(&player, HOST(player.frame));
        } else if (player.type != XT_SCENE && (!player.flags.hurt)
                && ((!((unsigned short)(player.status.all & X_OFF_GROUND)))
                || ((unsigned short)(player.status.all & X_SLIDING))) && shake_time > 18) {
            lower->state.b.thrown = 1;
            lower->state.b.bounced = 0;
            player.type = XT_SCENE;
            player.speed_x = 0;
            player.speed_y = -6;
            player.y -= 12;
            object_set_frame(&player, x_frame_75);
            x_posed = 1;
        }
        object_set_frame(&player, HOST(player.frame));
    }
}
