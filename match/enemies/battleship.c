/* Battleship. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int game_flags;                  /* G_ in names.h */
extern int ship_set;                    /* the stage's first frames for the battleship's parts */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern short camera_sliding;            /* (word) set while it slides there */
extern short ship_engine_on;            /* (word) its engine sound wanted */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int layer2_x;                    /* where the second layer is drawn from */
extern int ship_sample;                 /* the sample its engine sound is on; 8 or more: none */
extern int ship_car;                    /* which of its three cars it lets out next */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int shake;                       /* the screen shakes this many frames */
extern int type_slots[];                /* objects in a group, by type */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern struct anim_step ship_script[];  /* the battleship's animation script */
extern int camera_x, scratch, sprites_loaded, layer2_y;
extern char dword_245A10[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int band, int count, int set);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void music_set_volume(int volume, int ms);
extern void object_save_box(struct object *obj);
extern void load_stage_blocks(char *name, int n, int flags, char *colours);
extern void load_stage_map(char *name, int n, int flags);
extern int stage_intro_boss(void);
extern struct { unsigned short first; unsigned short count; } type_bands[];
struct scroll { int width; int unknown_04[5]; int left; int right; };
extern struct scroll *stage_scroll;
extern void ship_engine(int sample);

/* NOT YET MATCHING: 27 of 611 instructions differ, 22 of them only in a local's stack slot. */
void enemy_13_battleship(struct object *obj)
{
    struct object *me;
    struct object *hatch;
    struct object *deck;
    struct object *vile;
    struct object *vile1;
    struct object *ride;
    struct object *car;
    struct object *p0;
    struct object *p2;
    struct object *p1;
    struct object *p4;
    struct object *p3;
    struct object *p5;
    struct object *p6;
    struct object *w0;
    struct object *p8;
    struct object *p7;
    struct object *ride1;
    struct object *cars[3];
    struct object *w1;

    me = obj;
    hatch = &me[1];
    deck = &hatch[1];
    w0 = deck;
    deck = w0;
    w1 = deck;
    deck = w1;
    cars[0] = &me[3];
    cars[1] = &cars[0][type_slots[1]];
    cars[2] = &cars[0][type_slots[1] * 2];
    vile = &cars[0][type_slots[1] * 3];
    vile1 = &vile[1];
    ride = &vile[type_slots[23]];
    ride1 = &ride[1];
    car = cars[ship_car];
    w0 = car;
    car = w0;
    w1 = car;
    car = w1;
    w1 = car;
    p0 = w1;
    p1 = &car[1];
    w0 = p1;
    p1 = w0;
    w1 = p1;
    p1 = w1;
    p2 = car + 2;
    w0 = p2;
    p2 = w0;
    w1 = p2;
    p2 = w1;
    p3 = &car[3];
    p4 = &car[4];
    p5 = &p0[5];
    w0 = p5;
    p5 = w0;
    w1 = p5;
    p5 = w1;
    p6 = &p0[6];
    p7 = &car[7];
    p8 = &p0[8];
    if ((!me->flags.on_screen) && player.x > me->spawn_x) {
        if (camera_x < me->spawn_x && (!me->state.b.s0)) {
            camera_free = 0;
            stage_scroll->left = me->spawn_x & (~15);
            stage_scroll->right = (me->spawn_x & (~15)) + 640;
            FLAGS(me) &= F_IN_USE;
            me->state.all = 0;
            me->state.b.s0 = 1;
            me->timer = 0;
            ship_engine_on = 0;
            camera_sliding = 1;
            camera_target_x = me->spawn_x & (~15);
        } else if (camera_sliding != 0 && me->state.b.s0) {
            if ((me->steps++) == (short)0)
                shake = 15;
            if (me->steps > (short)15)
                me->steps = 0;
        } else if (me->timer == (short)0) {
            load_stage_blocks("SENK.BLS", 2, 1, dword_245A10);
            load_stage_map("SENK.SCS", 2, 0);
            sprites_loaded = stage_intro_boss();
            palette_set_band(0x38, 6, 3);
            palette_set_band(0x39, 4, 3);
            palette_set_band(0x3A, 1, 3);
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            me->flags.on_screen = 1;
            me->state.all |= 0x102;
            me->anim_step = 0;
            me->x = obj->spawn_x;
            me->y = 0;
            me->steps = 0;
            me->timer = 0;
            me->aim_x = -4;
            game_flags |= G_LAYER2_OWN;
            camera_free = 1;
            deck->aim_x = 0;
            deck->aim_y = 0;
            hatch->aim_x = 0;
            hatch->aim_y = 0;
            ship_engine_on = 1;
        }
    } else if (me->flags.on_screen) {
        object_save_box(hatch);
        if (me->state.b.s1) {
            if (me->steps == (short)0 && me->timer < (short)3)
                shake = 15;
            if (me->y < 79) {
                me->y = me->y + 1;
                me->y += ((short)((me->steps++) & 1)) ? (-1) : (1);
            } else {
                me->state.all &= ~6;
                me->state.b.s2 = 1;
                deck->flags.drawn = 1;
                FLAGS_LOW(hatch) |= F_SOLID | F_DRAWN;
                hatch->type = 0x13;
                me->timer = 0;
            }
            if (me->steps == (short)15) {
                me->steps = 0;
                me->timer += 1;
            }
        } else if (me->state.b.s3) {
            if (hatch->flags.drawn) {
                deck->flags.drawn = 0;
                FLAGS_LOW(hatch) &= ~(F_SOLID | F_DRAWN);
            }
            if (me->y > 0) {
                me->y = me->y - 1;
                me->y += ((short)((me->steps++) & 1)) ? (-1) : (1);
            } else {
                me->state.all &= ~12;
                me->y = 0;
            }
        } else {
            if (me->state.b.s2) {
                me->y += ((short)(1 & (me->steps++))) ? (-1) : (1);
                if (me->y > 80)
                    me->y = 80;
                me->x += me->aim_x;
            }
            if (me->state.b.s8) {
                if (me->x + 320 < player.x)
                    me->aim_x = 3;
                else if (me->x > player.x)
                    me->aim_x = -3;
            }
            hatch->last_speed_x = me->aim_x;
            if (hatch->state.b.s1) {
                if (hatch->aim_y > 0) {
                    hatch->aim_y--;
                    deck->aim_y--;
                } else {
                    hatch->state.b.s1 = 0;
                }
            } else if (hatch->state.b.s2) {
                if (!car->state.b.s1)
                    car->state.b.s1 = 1;
                if (!hatch->flags.ridden)
                    hatch->state.b.s2 = 0;
            } else if (hatch->state.b.s3) {
                if (vile->state.b.s0)
                    vile->state.b.s0 = 0;
                if (!hatch->flags.ridden)
                    hatch->state.b.s3 = 0;
            } else if (hatch->state.b.s4) {
                if (hatch->aim_y < 64)
                    hatch->aim_y++;
                else
                    hatch->state.b.s4 = 0;
            } else if (hatch->state.b.s5) {
                if (hatch->aim_y > 48)
                    hatch->aim_y--;
                else
                    hatch->state.b.s5 = 0;
            } else if (hatch->state.b.s0) {
                if (me->state.b.s6) {
                    p8->last_bottom = p7->last_bottom = (p6->last_bottom = (p5->last_bottom = (p4->last_bottom = (p3->last_bottom = (p2->last_bottom = (p1->last_bottom = (p0->last_bottom = hatch->top)))))));
                    car->type = 1;
                    car->spawn_x = hatch->x + 32;
                    car->spawn_y = hatch->top + 4;
                    car->spawn_facing = 0x80;
                    car->flags.in_use = 1;
                    car->state.all |= 5;
                    me->state.b.s6 = 0;
                } else if (me->state.b.s7) {
                    vile->type = 0x17;
                    vile->spawn_x = hatch->x + 32;
                    vile->spawn_y = hatch->top;
                    vile->spawn_facing = 0x80;
                    vile->flags.in_use = 1;
                    vile->state.b.s0 = 1;
                    me->state.b.s7 = 0;
                }
                if (deck->aim_y < 48) {
                    deck->aim_y++;
                    hatch->aim_y++;
                } else {
                    hatch->state.b.s0 = 0;
                }
            } else {
                anim_run(ship_script, me);
                switch (anim_cmd) {
                case 1:
                    me->state.b.s6 = 1;
                    break;
                case 2:
                    me->state.b.s7 = 1;
                    player.type = XT_STAND;
                    camera_sliding = 1;
                    camera_target_x = player.x - 32 & (~15);
                    stage_scroll->left = camera_target_x;
                    stage_scroll->right = camera_target_x + 320;
                    break;
                case 17:
                    me->state.b.s8 = 0;
                    music_play(3, 0);
                    break;
                case 8:
                    if (camera_sliding == 0) {
                        if (camera_x - 8 < me->x && camera_x + 8 > me->x) {
                            me->x = camera_x;
                            me->aim_x = 0;
                            me->anim_step++;
                        } else if (me->x < camera_x)
                            me->aim_x = 4;
                        else if (me->x > camera_x)
                            me->aim_x = -4;
                    }
                    break;
                case 10:
                    vile->status.all |= 8;
                    me->y = 0;
                    me->x &= ~15;
                    ship_engine_on = 0;
                    music_play(7, 0);
                    break;
                case 3:
                    hatch->state.all |= anim_args;
                    break;
                case 5:
                    me->state.all |= anim_args;
                    if (anim_args == (short)8)
                        music_set_volume(0, 2000);
                    break;
                case 4:
                    ship_car = anim_args;
                    break;
                case 6:
                    if ((unsigned char)(vile->status.all & 1)) {
                        ride->flags.in_use = 1;
                        ride->type = 0x18;
                        ride->spawn_x = camera_x - 32;
                        ride->spawn_y = vile1->bottom;
                        ride->spawn_facing = 0;
                        me->anim_step++;
                        vile->status.all &= ~1;
                    }
                    break;
                case 7:
                    if ((unsigned char)(4 & vile->status.all)) {
                        vile->status.all &= ~4;
                        ride->state.b.s3 = 1;
                        ride1->steps = ((ride1->x - (player.x + 32) < 0) ? (-(ride1->x - (player.x + 32))) : (ride1->x - (player.x + 32))) / 8;
                        ride1->aim_x = 8;
                        me->anim_step++;
                    }
                    break;
                case 9:
                    if (cars[0]->state.b.s15) {
                        cars[0]->state.b.s15 = 0;
                        anim_call(ship_script, me, 0x8000);
                    } else if (cars[1]->state.b.s15) {
                        cars[1]->state.b.s15 = 0;
                        anim_call(ship_script, me, 0x8001);
                    } else if (cars[2]->state.b.s15) {
                        cars[2]->state.b.s15 = 0;
                        anim_call(ship_script, me, 0x8002);
                    } else if ((!cars[0]->flags.in_use) && (!cars[1]->flags.in_use)
                            && (!cars[2]->flags.in_use))
                        me->anim_step += anim_args;
                    break;
                case 11:
                    if ((unsigned char)(ride->status.all & 1)) {
                        ride->status.all &= ~1;
                        me->state.b.s1 = 1;
                        me->x = camera_x;
                        ship_engine_on = 1;
                        me->anim_step++;
                    }
                    break;
                case 12:
                    vile->status.all |= 0x80;
                    ride->status.all |= 2;
                    break;
                case 13:
                    if (hatch->flags.ridden)
                        me->anim_step++;
                    break;
                case 14:
                    hatch->flags.solid = 0;
                    break;
                case 15:
                    vile->state.b.s5 = 0;
                    break;
                case 16:
                    ++ride->anim_step;
                    stage_scroll->left = 0;
                    stage_scroll->right = stage_scroll->width << 4;
                    me->y = 0;
                    me->x &= ~15;
                    stages_done |= DONE(STAGE_INTRO);
                    ship_engine_on = 0;
                    break;
                }
            }
        }
    }
    deck->x = me->x + 240;
    (&obj[2])->y = deck->aim_y + (camera_y + 32);
    object_set_frame(deck, &stage_frames[ship_set]);
    hatch->x = 240 + me->x;
    hatch->y = 32 + camera_y + hatch->aim_y;
    object_set_frame(hatch, &stage_frames[ship_set + 1]);
    layer2_x = camera_x - me->x + 640;
    layer2_y = camera_y - me->y + 80;
    if (ship_engine_on != 0 && ship_sample >= 8)
        ship_sample = sound_play_then(SND_SHIP_ENGINE, ship_engine);
    else if (0 == ship_engine_on && ship_sample < 8)
        ship_sample = 8;
}
