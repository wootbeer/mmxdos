/* Made by tools/port_enemies.py from match/enemies/battleship.c: not to be edited. */
/* Battleship: what ends the intro. It is the map's second layer, moved, and comes down over the road; its
 * lift lets out three cars, each again if it left the screen, and once all are destroyed Vile. It goes, comes
 * back to take him, and goes for good. What it lets out are the objects after its own three. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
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
extern char palette_sets[][48];         /* 16-colour sets for sprites */
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int set, int band, int unused);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void music_set_volume(int volume, int ms);
extern void object_save_box(struct object *obj);
extern void load_stage_blocks(char *name, int n, int flags, char *colours);
extern void load_stage_map(char *name, int n, int flags);
extern int stage_intro_boss(void);
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
struct scroll { int width; int unknown_04[5]; int left; int right; };
extern PTR_TO(struct scroll) stage_scroll;
extern void ship_engine(int sample);
#include "battleship.h"

/* its state */
#define waiting        s0               /* the camera slides to its place, the screen shakes */
#define arriving       s1               /* comes down, shaking */
#define here           s2               /* floats there, moving by its aim */
#define leaving        s3               /* goes up out of the screen */
#define send_car       s6               /* what the lift takes down next: a car */
#define send_vile      s7               /* or Vile */
#define following      s8               /* stays near X */
/* the lift's */
#define lowering       s0               /* comes out, with what it carries */
#define rising         s1               /* goes back in */
#define car_off        s2               /* the car on it may go: waits till it has */
#define vile_off       s3               /* the same with Vile */
#define lowering_more  s4               /* the last 16 pixels, to the road */
#define rising_back    s5               /* up those 16 */
/* a car's */
#define aboard         s0               /* (Vile's too) carried by the lift */
#define let_out        s1               /* it drives off the lift */
#define from_ship      s2               /* not put back in its place */
#define gone           s15              /* off the screen */
/* Vile's */
#define active         s5               /* cleared, his group is removed */
/* Zero's */
#define may_dash       s3               /* to X */
/* Vile's status: what he and the ship tell each other */
#define V_HOLDS_X      0x1              /* he has X: the ship sends Zero in */
#define V_ZERO_GOES    0x4              /* Zero's shot has pushed him back: Zero may dash to X */
#define V_BOBS         0x8              /* the ship is gone: his armor bobs, five times */
#define V_LEAVES       0x80             /* the ship is back: he jumps up to it */
/* Zero's status, the same with him */
#define Z_BY_X         0x1              /* he stands by X: the ship comes back for Vile */
#define Z_SHOOTS       0x2              /* Vile leaves: Zero stops charging and shoots */

/* the battleship.
 * NOT YET MATCHING: 27 of 611 instructions differ, 22 of them only in a local's stack slot. */
void enemy_13_battleship(struct object *obj)
{
    struct object *me;
    struct object *lift;                /* the platform on two poles that carries them down */
    struct object *sleeves;             /* what the poles slide out of */
    struct object *vile;                /* Vile's group (vile_intro.c): its first */
    struct object *vile_legs;           /* his armor's legs */
    struct object *zero;                /* Zero's (zero_intro.c): its first */
    struct object *car;                 /* the car let out next (gun_car.c) */
    struct object *rear_dark;           /* this and those below: its nine objects */
    struct object *front_wheel;
    struct object *front_dark;
    struct object *car_body;
    struct object *rear_wheel;
    struct object *driver;
    struct object *cannon;
    struct object *copy_1;              /* these two do nothing but make the compiler's code the original's */
    struct object *exhaust;
    struct object *shot;
    struct object *zero_body;           /* and Zero himself */
    struct object *cars[3];
    struct object *copy_2;

    me = obj;
    lift = &me[1];
    sleeves = &lift[1];
    copy_1 = sleeves;
    sleeves = copy_1;
    copy_2 = sleeves;
    sleeves = copy_2;
    cars[0] = &me[3];
    cars[1] = &cars[0][type_slots[1]];
    cars[2] = &cars[0][type_slots[1] * 2];
    vile = &cars[0][type_slots[1] * 3];
    vile_legs = &vile[1];
    zero = &vile[type_slots[23]];
    zero_body = &zero[1];
    car = cars[ship_car];
    copy_1 = car;
    car = copy_1;
    copy_2 = car;
    car = copy_2;
    copy_2 = car;
    rear_dark = copy_2;
    front_dark = &car[1];
    copy_1 = front_dark;
    front_dark = copy_1;
    copy_2 = front_dark;
    front_dark = copy_2;
    front_wheel = car + 2;
    copy_1 = front_wheel;
    front_wheel = copy_1;
    copy_2 = front_wheel;
    front_wheel = copy_2;
    rear_wheel = &car[3];
    car_body = &car[4];
    driver = &rear_dark[5];
    copy_1 = driver;
    driver = copy_1;
    copy_2 = driver;
    driver = copy_2;
    cannon = &rear_dark[6];
    shot = &car[7];
    exhaust = &rear_dark[8];
    if ((!me->flags.on_screen) && player.x > me->spawn_x) {
        if (camera_x < me->spawn_x && (!me->state.b.waiting)) {
            camera_free = 0;
            HOST(stage_scroll)->left = me->spawn_x & (~15);
            HOST(stage_scroll)->right = (me->spawn_x & (~15)) + 640;
            FLAGS(me) &= F_IN_USE;
            me->state.all = 0;
            me->state.b.waiting = 1;
            me->timer = 0;
            ship_engine_on = 0;
            camera_sliding = 1;
            camera_target_x = me->spawn_x & (~15);
        } else if (camera_sliding != 0 && me->state.b.waiting) {
            if ((me->steps++) == (short)0)
                shake = 15;
            if (me->steps > (short)15)
                me->steps = 0;
        } else if (me->timer == (short)0) {
            load_stage_blocks(TEXT(0x082748, "SENK.BLS"), 2, 1, palette_sets[48]);
            load_stage_map(TEXT(0x082751, "SENK.SCS"), 2, 0);
            sprites_loaded = stage_intro_boss();
            palette_set_band(0x38, 6, 3);
            palette_set_band(0x39, 4, 3);
            palette_set_band(0x3A, 1, 3);
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            me->flags.on_screen = 1;
            me->state.all |= BIT(following) | BIT(arriving);
            me->anim_step = 0;
            me->x = obj->spawn_x;
            me->y = 0;
            me->steps = 0;
            me->timer = 0;
            me->aim_x = -4;
            game_flags |= G_LAYER2_OWN;
            camera_free = 1;
            sleeves->aim_x = 0;
            sleeves->aim_y = 0;
            lift->aim_x = 0;
            lift->aim_y = 0;
            ship_engine_on = 1;
        }
    } else if (me->flags.on_screen) {
        object_save_box(lift);
        if (me->state.b.arriving) {
            if (me->steps == (short)0 && me->timer < (short)3)
                shake = 15;
            if (me->y < 79) {
                me->y = me->y + 1;
                me->y += ((short)((me->steps++) & 1)) ? (-1) : (1);
            } else {
                me->state.all &= ~(BIT(arriving) | BIT(here));
                me->state.b.here = 1;
                sleeves->flags.drawn = 1;
                FLAGS_LOW(lift) |= F_SOLID | F_DRAWN;
                lift->type = 0x13;
                me->timer = 0;
            }
            if (me->steps == (short)15) {
                me->steps = 0;
                me->timer += 1;
            }
        } else if (me->state.b.leaving) {
            if (lift->flags.drawn) {
                sleeves->flags.drawn = 0;
                FLAGS_LOW(lift) &= ~(F_SOLID | F_DRAWN);
            }
            if (me->y > 0) {
                me->y = me->y - 1;
                me->y += ((short)((me->steps++) & 1)) ? (-1) : (1);
            } else {
                me->state.all &= ~(BIT(here) | BIT(leaving));
                me->y = 0;
            }
        } else {
            if (me->state.b.here) {
                me->y += ((short)(1 & (me->steps++))) ? (-1) : (1);
                if (me->y > 80)
                    me->y = 80;
                me->x += me->aim_x;
            }
            if (me->state.b.following) {
                if (me->x + 320 < player.x)
                    me->aim_x = 3;
                else if (me->x > player.x)
                    me->aim_x = -3;
            }
            lift->last_speed_x = me->aim_x;
            if (lift->state.b.rising) {
                if (lift->aim_y > 0) {
                    lift->aim_y--;
                    sleeves->aim_y--;
                } else {
                    lift->state.b.rising = 0;
                }
            } else if (lift->state.b.car_off) {
                if (!car->state.b.let_out)
                    car->state.b.let_out = 1;
                if (!lift->flags.ridden)
                    lift->state.b.car_off = 0;
            } else if (lift->state.b.vile_off) {
                if (vile->state.b.aboard)
                    vile->state.b.aboard = 0;
                if (!lift->flags.ridden)
                    lift->state.b.vile_off = 0;
            } else if (lift->state.b.lowering_more) {
                if (lift->aim_y < 64)
                    lift->aim_y++;
                else
                    lift->state.b.lowering_more = 0;
            } else if (lift->state.b.rising_back) {
                if (lift->aim_y > 48)
                    lift->aim_y--;
                else
                    lift->state.b.rising_back = 0;
            } else if (lift->state.b.lowering) {
                if (me->state.b.send_car) {
                    exhaust->last_bottom = shot->last_bottom = (cannon->last_bottom = (driver->last_bottom =
                            (car_body->last_bottom = (rear_wheel->last_bottom = (front_wheel->last_bottom =
                                    (front_dark->last_bottom = (rear_dark->last_bottom = lift->top)))))));
                    car->type = 1;
                    car->spawn_x = lift->x + 32;
                    car->spawn_y = lift->top + 4;
                    car->spawn_facing = 0x80;
                    car->flags.in_use = 1;
                    car->state.all |= BIT(aboard) | BIT(from_ship);
                    me->state.b.send_car = 0;
                } else if (me->state.b.send_vile) {
                    vile->type = 0x17;
                    vile->spawn_x = lift->x + 32;
                    vile->spawn_y = lift->top;
                    vile->spawn_facing = 0x80;
                    vile->flags.in_use = 1;
                    vile->state.b.aboard = 1;
                    me->state.b.send_vile = 0;
                }
                if (sleeves->aim_y < 48) {
                    sleeves->aim_y++;
                    lift->aim_y++;
                } else {
                    lift->state.b.lowering = 0;
                }
            } else {
                anim_run(ship_script, me);
                switch (anim_cmd) {
                case 1:                 /* the next is a car */
                    me->state.b.send_car = 1;
                    break;
                case 2:                 /* the next is Vile: X stands still, the camera is held on him */
                    me->state.b.send_vile = 1;
                    player.type = XT_STAND;
                    camera_sliding = 1;
                    camera_target_x = player.x - 32 & (~15);
                    HOST(stage_scroll)->left = camera_target_x;
                    HOST(stage_scroll)->right = camera_target_x + 320;
                    break;
                case 17:                /* stops following X; Vile's music */
                    me->state.b.following = 0;
                    music_play(3, 0);
                    break;
                case 8:                 /* flies till it is over the screen */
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
                case 10:                /* it is gone: Vile's armor bobs */
                    vile->status.all |= V_BOBS;
                    me->y = 0;
                    me->x &= ~15;
                    ship_engine_on = 0;
                    music_play(7, 0);
                    break;
                case 3:                 /* starts one of the lift's moves (its state) */
                    lift->state.all |= anim_args;
                    break;
                case 5:                 /* starts one of its own */
                    me->state.all |= anim_args;
                    if (anim_args == (short)BIT(leaving))
                        music_set_volume(0, 2000);
                    break;
                case 4:                 /* which car */
                    ship_car = anim_args;
                    break;
                case 6:                 /* when Vile has X: Zero comes in, left of the screen */
                    if ((unsigned char)(vile->status.all & V_HOLDS_X)) {
                        zero->flags.in_use = 1;
                        zero->type = 0x18;
                        zero->spawn_x = camera_x - 32;
                        zero->spawn_y = vile_legs->bottom;
                        zero->spawn_facing = 0;
                        me->anim_step++;
                        vile->status.all &= ~V_HOLDS_X;
                    }
                    break;
                case 7:                 /* when Vile is pushed off: Zero dashes to X */
                    if ((unsigned char)(V_ZERO_GOES & vile->status.all)) {
                        vile->status.all &= ~V_ZERO_GOES;
                        zero->state.b.may_dash = 1;
                        zero_body->steps = ((zero_body->x - (player.x + 32) < 0)
                                ? (-(zero_body->x - (player.x + 32))) : (zero_body->x - (player.x + 32))) / 8;
                        zero_body->aim_x = 8;
                        me->anim_step++;
                    }
                    break;
                case 9:                 /* a car that left the screen comes again; all destroyed: goes on */
                    if (cars[0]->state.b.gone) {
                        cars[0]->state.b.gone = 0;
                        anim_call(ship_script, me, 0x8000);
                    } else if (cars[1]->state.b.gone) {
                        cars[1]->state.b.gone = 0;
                        anim_call(ship_script, me, 0x8001);
                    } else if (cars[2]->state.b.gone) {
                        cars[2]->state.b.gone = 0;
                        anim_call(ship_script, me, 0x8002);
                    } else if ((!cars[0]->flags.in_use) && (!cars[1]->flags.in_use)
                            && (!cars[2]->flags.in_use))
                        me->anim_step += anim_args;
                    break;
                case 11:                /* when Zero stands by X: it comes back for Vile */
                    if ((unsigned char)(zero->status.all & Z_BY_X)) {
                        zero->status.all &= ~Z_BY_X;
                        me->state.b.arriving = 1;
                        me->x = camera_x;
                        ship_engine_on = 1;
                        me->anim_step++;
                    }
                    break;
                case 12:                /* he jumps up to the lift, Zero shoots */
                    vile->status.all |= V_LEAVES;
                    zero->status.all |= Z_SHOOTS;
                    break;
                case 13:                /* waits till he is on it */
                    if (lift->flags.ridden)
                        me->anim_step++;
                    break;
                case 14:                /* the lift is no longer solid */
                    lift->flags.solid = 0;
                    break;
                case 15:                /* Vile is gone */
                    vile->state.b.active = 0;
                    break;
                case 16:                /* it is gone for good: Zero's script goes on, the camera is free */
                    ++zero->anim_step;
                    HOST(stage_scroll)->left = 0;
                    HOST(stage_scroll)->right = HOST(stage_scroll)->width << 4;
                    me->y = 0;
                    me->x &= ~15;
                    stages_done |= DONE(STAGE_INTRO);
                    ship_engine_on = 0;
                    break;
                }
            }
        }
    }
    sleeves->x = me->x + 240;
    (&obj[2])->y = sleeves->aim_y + (camera_y + 32);
    object_set_frame(sleeves, &stage_frames[ship_set]);
    lift->x = 240 + me->x;
    lift->y = 32 + camera_y + lift->aim_y;
    object_set_frame(lift, &stage_frames[ship_set + 1]);
    layer2_x = camera_x - me->x + 640;
    layer2_y = camera_y - me->y + 80;
    if (ship_engine_on != 0 && ship_sample >= 8)
        ship_sample = sound_play_then(SND_SHIP_ENGINE, ROUTINE(ship_engine));
    else if (0 == ship_engine_on && ship_sample < 8)
        ship_sample = 8;
}
