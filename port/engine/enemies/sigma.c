/* Made by tools/port_enemies.py from match/enemies/sigma.c: not to be edited. */
/* Sigma, the last fight: three in a row, each with a full energy bar. First his dog Velguarder, as he
 * leaves; then Sigma himself, with his saber; then Wolf Sigma, a big head and two hands, woken by Sigma's
 * own head that flies into it. sigma_progress has which are beaten. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned char script_keys;       /* the keys while X walks by himself (types 0A, 0F, 14) */
extern unsigned char sigma_progress;    /* 0x20 Velguarder beaten, 0x40 Sigma beaten, 0x80 the wolf */
extern int type_slots[];                /* objects in a group, by type */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int scratch, probe_dy, probe_h, probe_dx, flame_set, beam_set, light_next, spike_set,
        camera_target_y, sigma_arrival_y[];
extern char sigma_script[], boss_bar_frame[], sigma_script3[], sigma_script2[];
extern unsigned short camera_sliding_y, anim_arg_2, land_hit, camera_free_y, sigma_saber_y;
extern unsigned char script_keys2, stages_done_high;
extern void palette_set_band(int set, int band, short unused);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_run(struct anim_step *script, struct object *obj);
extern int dialog_run(int speaker, unsigned short page);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void music_set_volume(int volume, int ms);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_save_box(struct object *obj);
extern void object_step(struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void object_step_back(struct object *obj);
extern void sigma_piece(int dx, int dy, struct frame *frame);
extern int object_face_player();
extern void sigma_flash(struct object *obj, long set, long band);
extern int sigma_hand_x[][2], sigma_hand_y[][2];
#include "sigma.h"

/* Velguarder's state, and then Sigma's */
#define x_walks       s0                /* X is made to walk to his place, as the scene starts */
#define bar_fills     s1                /* his energy bar; Sigma leaves, or throws off his cape and draws */
#define arriving      s2                /* comes down to his place, four times over */
#define choosing      s3                /* turns to X, then picks what to do next */
#define breaking      s14               /* beaten: the dog bursts, Sigma blows up */
/* Velguarder's */
#define leaping       s4                /* crouches, then leaps, till he lands or meets a wall */
#define on_wall       s5                /* holds on to the wall, then leaps off it */
#define spinning      s6                /* has hit X off the wall: spins away till he lands */
#define running       s7                /* along the floor, to beyond X */
#define breathing     s8                /* six flames, that curve up */
#define howling       s9                /* four fireballs, that fall on X */
#define off_wall      s12               /* with leaping: this leap is off a wall */
#define knocked_up    s13               /* beaten: thrown up, till he lands */
/* Sigma's */
#define rushing       s4                /* runs at X, his saber back */
#define slashing      s5                /* his saber, which hurts more then */
#define guarding      s6                /* his saber before him: shots bounce off */
#define to_wall       s7                /* jumps to the wall and turns on it */
#define coming_down   s8                /* off the wall, to the floor or the other wall */
#define five_shots    s9                /* each aimed higher */
/* Wolf Sigma's: the head's */
#define wolf_bar      s0                /* the energy bar fills */
#define waking        s1                /* Sigma's head flies into it, and it lights up */
#define eyes_flash    s2                /* before each attack */
#define flaming       s3                /* a stream of fire, across the floor */
#define firing        s4                /* nine shots, across the floor */
/* and a hand's; with none set it goes round in a circle */
#define striking      s8                /* opens, then flies at where X was */
#define going_back    s9                /* waits there, then goes back the same way */
#define hand_beams    s10               /* its lightning, up and down */
/* the three of them */
#define ready         s15               /* the step is over: the script goes on */

/* its colours (set: the first after its type's own; band: where in the palette), white while it's hit */
void sigma_flash(struct object *obj, long set, long band)
{
    long n;
    long colour;
    long type;

    if (obj->flags.hurt && ((unsigned short)obj->count)) {
        if (!(AS_INT(obj->count) & 0x2)) {
            type = obj->type;
            scratch = type;
            palette_set_band(type_bands[type].set + set, band, 3);
        } else {
            n = band << 4;
            colour = n;
            do {
                palette_set_color(colour, 63, 63, 63);
                colour++;
            } while (colour != n + 16);
        }
    }
}

/* throws a piece: its speed x, y, its frame */
void sigma_piece(int dx, int dy, struct frame *frame)
{
    KEEP(spawner.frame, frame);
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
}

/* NOT YET MATCHING: 18 of 2632 instructions differ. */
void enemy_7C_sigma(struct object *obj)
{
    struct object *sigma_head;          /* the same object, for Wolf Sigma */
    struct object *me;                  /* Velguarder, Sigma, the wolf's head */
    int n;
    int h;
    int piece;
    struct object *beside;              /* Sigma by his dog; then his cape; then his head */
    long random;
    struct object *hands[2];
    int slot;

    me = obj;
    beside = &obj[1];
    sigma_head = beside;
    hands[0] = &obj[2];
    hands[1] = &obj[3];
    if (!obj->flags.on_screen) {
        if (obj->check_bottom + 1 >= player.bottom) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            palette_set_band(type_bands[scratch].set + 3, type_bands[scratch].band + 3, 3);
            palette_set_band(type_bands[scratch].set + 4, type_bands[scratch].band + 4, 3);
            object_reset(obj, obj, 0x7C, &stage_frames[flame_set + 3], 33);
            FLAGS_LOW(obj) |= F_SHOOTABLE | F_ON_SCREEN;
            obj->state.all = 0;
            obj->state.b.ready = 1;
            obj->weapon = 10;
            obj->damage = 6;
            beside->flags.list_0 = 1;
            KEEP(beside->frame, &stage_frames[beam_set + 3]);
            hands[0]->type = obj->type;
            hands[1]->type = obj->type;
            player.type = XT_SHOW;
            player.anim_step = 0;
            camera_free = 0;
            camera_free_y = 0;
            camera_sliding_y = 1;
            camera_target_y = obj->check_top;
            music_set_volume(0, 0x3E8);
            sigma_saber_y = 0;
        }
    } else if (!((unsigned char)(sigma_progress & 0x20))) {
        if ((!obj->flags.spent) && obj->hits <= (short)0) {
            obj->flags.spent = 1;
            obj->state.all = BIT(ready);
            player.type = XT_SCENE;
            player.anim_step = 0;
            x_posed = 0;
            anim_goto(sigma_script, obj, 0x8009); /* beaten */
        }
        if (me->state.b.ready) {
            anim_run(sigma_script, obj);
            switch (anim_cmd) {
            case 1:                     /* waits for the camera, then X walks */
                if (!camera_sliding_y) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~(BIT(ready) >> 8);
                    me->state.b.x_walks = 1;
                    me->steps = 0;
                    obj->anim_step++;
                }
                break;
            case 2:                     /* Velguarder comes down */
                me->state.all &= ~(BIT(ready) | BIT(arriving));
                me->state.b.arriving = 1;
                me->steps = 0;
                me->aim_x = me->x;
                me->aim_y = me->y;
                music_play(3, 0);
                break;
            case 3:                     /* they talk */
                if (dialog_run(anim_args, anim_arg_2) & 0x8000) {
                    me->steps = 0;
                    obj->anim_step++;
                }
                break;
            case 4:                     /* his bar fills */
                me->state.all &= ~(BIT(ready) | BIT(bar_fills));
                me->state.b.bar_fills = 1;
                me->steps = 0;
                break;
            case 5:                     /* the fight starts */
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 6:                     /* chooses */
                me->state.all &= ~(BIT(ready) | BIT(choosing));
                me->state.b.choosing = 1;
                me->steps = 0;
                break;
            case 7:                     /* leaps to just beyond X */
                me->state.all &= ~(BIT(ready) | BIT(leaping));
                me->state.b.leaping = 1;
                me->speed_x = (((me->facing.b.left) ? (player.x - 64) : (player.x + 64)) - me->x) / 17;
                me->speed_y = -9;
                me->steps = 0;
                break;
            case 8:                     /* leaps far, for the wall */
                me->state.all &= ~(BIT(ready) | BIT(leaping));
                me->state.b.leaping = 1;
                me->steps = 0;
                me->speed_x = (me->facing.b.left) ? (-18) : (18);
                me->speed_y = -10;
                break;
            case 9:                     /* on the wall, then off it */
                me->state.all &= ~(BIT(ready) | BIT(on_wall));
                me->state.b.on_wall = 1;
                me->steps = 0;
                break;
            case 10:                    /* hit X: spins back */
                me->state.all &= ~(BIT(ready) | BIT(spinning));
                me->state.b.spinning = 1;
                random = me->speed_x / 4;
                random = -random;
                me->speed_x = random;
                me->speed_y = -6;
                me->steps = 0;
                break;
            case 11:                    /* runs past X */
                me->state.all &= ~(BIT(ready) | BIT(running));
                me->state.b.running = 1;
                me->steps = 0;
                if (me->facing.b.left) {
                    random = player.x - 64 - me->x;
                    me->timer = ((random < 0) ? (-random) : (random)) / 6;
                } else {
                    random = player.x + 64 - me->x;
                    me->timer = ((random < 0) ? (-random) : (random)) / 6;
                }
                break;
            case 12:                    /* breathes fire */
                me->state.all &= ~(BIT(ready) | BIT(breathing));
                me->state.b.breathing = 1;
                me->aim_x = (player.x - me->x) / 19;
                me->steps = 0;
                break;
            case 13:                    /* howls: fireballs from above */
                me->state.all &= ~(BIT(ready) | BIT(howling));
                me->state.b.howling = 1;
                me->steps = 0;
                break;
            case 14:                    /* beaten: thrown up, away from where he looks */
                me->state.all &= ~(BIT(ready) | BIT(knocked_up));
                me->state.b.knocked_up = 1;
                me->steps = 0;
                me->speed_y = -10;
                me->aim_x = (me->facing.b.left) ? (6) : (-6);
                break;
            case 15:                    /* and breaks up */
                me->state.all &= ~(BIT(ready) | BIT(breaking));
                me->state.b.breaking = 1;
                me->steps = 0;
                break;
            }
        }
        probe_dy = -16;
        probe_h = 16;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.x_walks) {
            me->steps++;
            if (me->steps == (short)3) {
                map_set_block(0x80, 0xD0, 1, 0x33);    /* the shaft X came up by shuts */
                map_set_block(0xB0, 0xD0, 1, 0x36);
            } else if (me->steps == (short)7) {
                map_set_block(0x90, 0xD0, 1, 0x34);
                map_set_block(0xA0, 0xD0, 1, 0x35);
                player.type = XT_SCRIPTED;
                player.anim_step = 0;
                script_keys = 0;
                script_keys2 = 0;
            } else if (me->steps > (short)7) {
                if (obj->range_left + 48 < player.x) {
                    script_keys = K_LEFT;
                } else {
                    me->state.b.x_walks = 0;
                    me->state.b.ready = 1;
                    me->steps = 0;
                    script_keys = 0;
                    player.type = XT_SCENE;
                    player.facing.all = RIGHT;
                    player.anim_step = 0;
                    x_posed = 0;
                }
            }
        } else if (me->state.b.arriving) {
            me->flags.drawn = 1;
            beside->flags.drawn = 1;
            if (me->steps < (short)32) {
                me->y = me->aim_y + sigma_arrival_y[me->steps >> 1];
                me->facing.all = LEFT;
                beside->x = me->x + 8;
                beside->y = me->bottom - stage_frames[beam_set + 3].bottom;
                beside->facing.all = LEFT;
                object_set_frame(me, &stage_frames[flame_set + 3]);
                object_set_frame(beside, &stage_frames[beam_set]);
                me->steps++;
            } else {
                me->state.b.arriving = 0;
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if (me->state.b.bar_fills) {
            me->steps++;
            if (me->steps < (short)8) {
                beside->y -= 32;
                object_set_frame(beside, &stage_frames[beam_set]);
            } else if (me->steps < (short)8) {
                beside->y -= 32;
                object_set_frame(beside, &stage_frames[beam_set]);
            } else if (me->steps < (short)32) {
                if (me->steps == (short)8) {
                    beside->flags.drawn = 0;
                    sound_play(SND_SIGMA_CLOAK);
                }
                object_set_frame(me, &stage_frames[flame_set + (me->steps >> 2 & 1)]);
            } else if (me->steps < (short)36)
                object_set_frame(me, &stage_frames[flame_set + 2]);
            else if (me->steps < (short)64) {
                if (((short)(me->steps & 0xF)) < (short)2)
                    object_set_frame(me, &stage_frames[flame_set + 5]);
                else
                    object_set_frame(me, &stage_frames[flame_set + 3 + (me->steps >> 2 & 1)]);
            } else if (me->steps < (short)68) {
                object_set_frame(me, &stage_frames[flame_set + 2]);
            } else {
                me->state.b.bar_fills = 0;
                me->state.b.ready = 1;
                me->steps = 0;
            }
            if (me->hits > (short)32 && me->steps > (short)31) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.choosing) {
            object_face_player(me);
            me->steps++;
            if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[flame_set + 2]);
            else if (me->steps < (short)12)
                object_set_frame(me, &stage_frames[flame_set + 3]);
            else if (me->steps < (short)20) {
                object_set_frame(me, &stage_frames[flame_set + 2]);
            } else {
                me->state.b.choosing = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                random = rand() & 0xFF;
                if (((player.y - me->y < 0) ? (-(player.y - me->y)) : (player.y - me->y)) > 40 || random < 32)
                    anim_goto(sigma_script, obj, 0x8002); /* for the wall */
                else if (random < 0x70)
                    anim_goto(sigma_script, obj, 0x8001); /* leaps at X */
                else if (random < 0xC0)
                    anim_goto(sigma_script, obj, 0x8005); /* runs */
                else if (random < 0xE0)
                    anim_goto(sigma_script, obj, 0x8006); /* fire */
                else
                    anim_goto(sigma_script, obj, 0x8007); /* howls */
            }
        } else if (me->state.b.leaping) {
            if (me->steps < (short)2) {
                object_set_frame(me, &stage_frames[flame_set + 3]);
                me->steps++;
            } else if (me->steps < (short)4) {
                object_set_frame(me, &stage_frames[flame_set + 6]);
                me->steps++;
            } else {
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
                if ((unsigned short)(land_hit & MET_SIDE)) {
                    me->state.b.ready = 1;
                    me->state.b.leaping = 0;
                    object_set_frame(me, &stage_frames[flame_set + 11]);
                    anim_goto(sigma_script, obj, 0x8003); /* holds on to it */
                } else if ((unsigned short)(land_hit & MET_FLOOR)) {
                    me->speed_x = 0;
                    me->steps++;
                    if (me->steps < (short)7) {
                        object_set_frame(me, &stage_frames[flame_set + 9]);
                    } else {
                        me->state.b.ready = 1;
                        me->state.all &= ~(BIT(leaping) | BIT(off_wall));
                        object_set_frame(me, &stage_frames[flame_set + 2]);
                    }
                } else if (me->speed_y <= 0)
                    object_set_frame(me, &stage_frames[flame_set + 7]);
                else
                    object_set_frame(me, &stage_frames[flame_set + 8]);
            }
        } else if (me->state.b.on_wall) {
            me->steps++;
            if (me->steps < (short)12) {
                object_set_frame(me, &stage_frames[flame_set + 11 + (me->steps >> 2)]);
            } else {
                me->state.b.on_wall = 0;
                me->state.all |= BIT(leaping) | BIT(off_wall);
                me->steps = 4;
                if (me->facing.b.left) {
                    me->facing.all = RIGHT;
                    me->speed_x = 18;
                } else {
                    me->facing.all = LEFT;
                    me->speed_x = -18;
                }
                random = player.y - me->y;
                if (random <= (-8))
                    me->speed_y = -12;
                else if (random < 32)
                    me->speed_y = -8;
                else
                    me->speed_y = -4;
            }
        } else if (me->state.b.spinning) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->steps++;
            object_set_frame(me, &stage_frames[flame_set + 15 + (me->steps >> 1 & 7)]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->speed_x = 0;
                me->state.b.ready = 1;
                me->state.b.spinning = 0;
                object_set_frame(me, &stage_frames[flame_set + 2]);
            }
        } else if (me->state.b.running) {
            push_x = (me->facing.b.left) ? (-6) : (6);
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[(me->steps >> 1) + (flame_set + 6)]);
            me->steps++;
            if (me->steps > (short)9)
                me->steps = 0;
            me->timer--;
            if (me->timer <= (short)0 || ((unsigned char)(land_hit & MET_SIDE))) {
                me->state.b.ready = 1;
                me->state.b.running = 0;
                object_set_frame(me, &stage_frames[flame_set + 2]);
            }
        } else if (me->state.b.breathing) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[(me->steps >> 1) + (flame_set + 3)]);
            else if (me->steps < (short)16) {
                object_set_frame(me, &stage_frames[flame_set + 5]);
                if (!((unsigned char)(me->steps & 1))) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.facing.all = me->facing.all;
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = 7;
                    object_spawn(&spawner, OBJ_VELGUARDER_FLAME);
                }
            } else if (me->steps < (short)24) {
                object_set_frame(me, &stage_frames[flame_set + 3 + (me->steps >> 1 & 1)]);
            } else {
                me->state.b.breathing = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                sound_play(SND_BURNING);
            }
        } else if (me->state.b.howling) {
            me->steps++;
            if (me->steps < (short)32) {
                object_set_frame(me, &stage_frames[1 - (me->steps >> 2 & 1) + flame_set]);
                if (((unsigned short)(me->steps & 7)) == (unsigned short)6) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.facing.all = me->facing.all;
                    spawner.aim_x = (player.x - me->x) / 19;
                    spawner.aim_y = -8;
                    object_spawn(&spawner, OBJ_VELGUARDER_FLAME_2);
                }
            } else {
                me->state.b.howling = 0;
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if (me->state.b.knocked_up) {
            push_x = me->aim_x;
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[flame_set + 14]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.b.knocked_up = 0;
                me->state.b.ready = 1;
                me->steps = 0;
            } else if ((unsigned short)(land_hit & MET_SIDE))
                me->aim_x = -me->aim_x;
        } else if (me->state.b.breaking) {
            me->flags.drawn = 0;
            me->steps++;
            if (me->steps == (short)1) {
                spawner.facing.all = me->facing.all;
                spawner.x = me->x;
                spawner.y = me->y;
                for (piece = 0; piece < 5; piece++)
                    {
                        long y = (rand() & 7) - 8;
                        sigma_piece((rand() & 0xF) - 8, y, &stage_frames[flame_set + 23 + piece]);
                    }
                sound_play(SND_BREAK);
            } else if (me->steps < (short)32) {
                spawner.x = me->x + ((rand() & 0x3F) - 32);
                spawner.y = me->y + ((rand() & 0x3F) - 32);
                object_spawn(&spawner, OBJ_EXPLOSION);
            } else {
                me->flags.spent = 0;
                me->state.all = 0;
                me->state.b.ready = 1;
                me->hits = 33;
                me->steps = 0;
                obj->anim_step = 0;
                music_set_volume(0, 0x3E8);
                sigma_progress |= 0x20;
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        sigma_flash(me, 0, 11);
        if (object_hurt_player(me) && me->state.b.off_wall) {
            me->state.b.ready = 1;
            me->state.all &= ~(BIT(leaping) | BIT(off_wall));
            anim_goto(sigma_script, obj, 0x8004); /* spins back */
        }
    } else if (!((unsigned char)(sigma_progress & 0x40))) {
        if ((!obj->flags.spent) && obj->hits <= (short)0) {
            obj->flags.spent = 1;
            obj->state.all = BIT(ready);
            player.type = XT_SCENE;
            player.anim_step = 0;
            x_posed = 0;
            anim_goto(sigma_script2, obj, 0x8009); /* beaten */
        }
        if (me->state.b.ready) {
            anim_run(sigma_script2, obj);
            switch (anim_cmd) {
            case 1:                     /* the next fight: X walks to his place */
                object_reset(me, obj, 0x7C, &stage_frames[beam_set], 33);
                me->weapon = 18;
                me->damage = 10;
                me->state.all &= ~(BIT(ready) | BIT(x_walks));
                me->state.b.x_walks = 1;
                me->steps = 0;
                beside->flags.list_0 = 0;
                player.type = XT_SCRIPTED;
                player.anim_step = 0;
                script_keys = 0;
                script_keys2 = 0;
                obj->anim_step++;
                break;
            case 2:                     /* Sigma comes down */
                me->state.all &= ~(BIT(ready) | BIT(arriving));
                me->state.b.arriving = 1;
                me->steps = 0;
                me->aim_x = me->x;
                me->aim_y = me->y;
                music_play(1, 0);
                break;
            case 3:                     /* they talk */
                if (dialog_run(anim_args, anim_arg_2) & 0x8000) {
                    me->steps = 0;
                    obj->anim_step++;
                }
                break;
            case 4:                     /* throws off his cape, draws the saber; his bar fills */
                me->state.all &= ~(BIT(ready) | BIT(bar_fills));
                me->state.b.bar_fills = 1;
                me->steps = 0;
                break;
            case 5:                     /* the fight starts */
                player.type = XT_PLAY;
                music_play(7, 0);
                break;
            case 6:                     /* chooses */
                me->state.all &= ~(BIT(ready) | BIT(choosing));
                me->state.b.choosing = 1;
                me->steps = 0;
                break;
            case 7:                     /* dashes at X */
                me->state.all &= ~(BIT(ready) | BIT(rushing));
                me->state.b.rushing = 1;
                me->steps = 0;
                break;
            case 8:                     /* slashes */
                me->state.all &= ~(BIT(ready) | BIT(slashing));
                me->state.b.slashing = 1;
                me->steps = 0;
                me->damage = 14;
                sound_play(SND_ROLLING);
                break;
            case 9:                     /* guards, or not (5 in 16) */
                if ((rand() & 0xFF) < 0x50) {
                    me->state.all &= ~(BIT(ready) | BIT(guarding));
                    me->state.b.guarding = 1;
                    me->steps = 0;
                    me->weapon = 0;     /* shots bounce off */
                }
                break;
            case 10:                    /* jumps to the wall */
                me->state.all &= ~(BIT(ready) | BIT(to_wall));
                me->state.b.to_wall = 1;
                me->steps = 0;
                break;
            case 11:                    /* comes down from it, if X is lower */
                if (player.y > me->y) {
                    me->state.all &= ~(BIT(ready) | BIT(coming_down));
                    me->state.b.coming_down = 1;
                    me->steps = 0;
                } else {
                    anim_goto(sigma_script2, obj, 0x8003); /* to the other wall */
                }
                break;
            case 12:                    /* shoots */
                me->state.all &= ~(BIT(ready) | BIT(five_shots));
                me->state.b.five_shots = 1;
                me->steps = 0;
                me->aim_x = player.x;
                me->aim_y = player.y;
                break;
            case 13:                    /* beaten: blows up */
                me->state.all &= ~(BIT(ready) | BIT(breaking));
                me->state.b.breaking = 1;
                me->steps = 0;
                music_set_volume(0, 0x3E8);
                object_set_frame(me, &stage_frames[beam_set + 15]);
                player.type = XT_SCRIPTED;
                player.anim_step = 0;
                script_keys = 0;
                script_keys2 = 0;
                sound_play(SND_BIG_EXPLOSION);
                break;
            }
        }
        probe_dy = -16;
        probe_h = 16;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.x_walks) {
            if (obj->range_left + 52 < player.x)
                script_keys = K_LEFT;
            else if (obj->range_left + 44 > player.x) {
                script_keys = K_RIGHT;
            } else {
                me->state.b.x_walks = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                script_keys = 0;
                player.type = XT_SCENE;
                player.facing.all = RIGHT;
                player.anim_step = 0;
                x_posed = 0;
            }
        } else if (me->state.b.arriving) {
            me->flags.drawn = 1;
            if (me->steps < (short)32) {
                me->y = sigma_arrival_y[me->steps >> 1] + me->aim_y;
                me->facing.all = LEFT;
                object_set_frame(me, &stage_frames[beam_set]);
                me->steps++;
            } else {
                me->state.b.arriving = 0;
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if (me->state.b.bar_fills) {
            me->steps++;
            if (me->steps < (short)2) {
                object_set_frame(me, &stage_frames[beam_set]);
                beside->x = me->x;
                beside->y = me->y;
                beside->facing.all = me->facing.all;
                object_set_frame(beside, &stage_frames[beam_set + 2]);
            } else if (me->steps < (short)64) {
                if ((unsigned char)(me->steps & 1))
                    beside->x++;
                if (!((unsigned char)(me->steps & 2))) {
                    beside->flags.drawn = 1;
                    if ((unsigned char)(me->steps & 1))
                        beside->y--;
                    object_set_frame(beside, &stage_frames[beam_set + 2]);
                } else {
                    beside->flags.drawn = 0;
                }
                if (me->steps < (short)8)
                    object_set_frame(me, &stage_frames[beam_set + 1]);
                else if (me->steps < (short)12)
                    object_set_frame(me, &stage_frames[beam_set + 3]);
                else if (me->steps < (short)16) {
                    object_set_frame(me, &stage_frames[beam_set + 4]);
                    if (me->steps == (short)12)
                        sound_play(SND_SABER);
                } else if (me->steps < (short)18)
                    object_set_frame(me, &stage_frames[beam_set + 5]);
                else if (me->steps < (short)20)
                    object_set_frame(me, &stage_frames[beam_set + 6]);
                else
                    object_set_frame(me, &stage_frames[beam_set + 7]);
            } else {
                me->state.b.bar_fills = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                beside->flags.drawn = 0;
            }
            if (me->hits > (short)32 && me->steps > (short)31) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.choosing) {
            object_face_player(me);
            me->steps++;
            if (me->steps < (short)4) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
            } else {
                me->steps++;
                if (me->steps < (short)8) {
                    object_set_frame(me, &stage_frames[beam_set + 8]);
                } else {
                    me->steps++;
                    if (me->steps < (short)12) {
                        object_set_frame(me, &stage_frames[beam_set + 7]);
                    } else {
                        me->state.b.choosing = 0;
                        me->state.b.ready = 1;
                        me->steps = 0;
                        random = rand() & 0xFF;
                        if (player.y - me->y < (-40) || random < 0x80)
                            anim_goto(sigma_script2, obj, 0x8002); /* to a wall, then the other */
                        else if (random < 0xD0)
                            anim_goto(sigma_script2, obj, 0x8001); /* dashes, slashes */
                        else
                            anim_goto(sigma_script2, obj, 0x8005); /* shoots */
                    }
                }
            }
        } else if (me->state.b.rushing) {
            push_x = (me->facing.b.left) ? (-8) : (8);
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[beam_set + 12]);
            if ((unsigned short)(land_hit & MET_SIDE)) {
                me->state.all &= ~(BIT(ready) | BIT(rushing));
                me->state.b.ready = 1;
                me->steps = 0;
                anim_goto(sigma_script2, obj, 0x8000); /* chooses again */
            } else {
                random = me->x - player.x;
                if (((random < 0) ? (-random) : (random)) < 40) {
                    me->state.all &= ~(BIT(ready) | BIT(rushing));
                    me->state.b.ready = 1;
                    me->steps = 0;
                }
            }
        } else if (me->state.b.slashing) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[beam_set + 13]);
            else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[beam_set + 10]);
            else if (me->steps < (short)16) {
                object_set_frame(me, &stage_frames[beam_set + 11]);
            } else {
                me->state.b.slashing = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                me->damage = 10;
            }
        } else if (me->state.b.guarding) {
            object_face_player(me);
            object_set_frame(me, &stage_frames[beam_set + 9]);
            me->steps++;
            if (me->steps > (short)39) {
                me->state.b.guarding = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                me->weapon = 18;
            }
        } else if (me->state.b.to_wall) {
            if (me->steps <= (short)0) {
                push_x = (me->facing.b.left) ? (-8) : (8);
                push_y = -1;
                land_hit = layer_render(me, 1, 0);
                me->x += push_x;
                me->y += push_y;
                object_set_frame(me, &stage_frames[beam_set + 12]);
                if ((unsigned short)(land_hit & MET_SIDE))
                    me->steps++;
            } else if ((me->steps++) < (short)4) {
                object_set_frame(me, &stage_frames[beam_set + 14]);
            } else {
                me->state.b.to_wall = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                if (me->facing.b.left)
                    me->facing.all = RIGHT;
                else
                    me->facing.all = LEFT;
                object_set_frame(me, &stage_frames[beam_set + 12]);
            }
        } else if (me->state.b.coming_down) {
            if (me->steps <= (short)0) {
                push_x = (me->facing.b.left) ? (-8) : (8);
                push_y = 2;
                land_hit = layer_render(me, 1, 0);
                me->x += push_x;
                me->y += push_y;
                object_set_frame(me, &stage_frames[beam_set + 12]);
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    me->state.b.coming_down = 0;
                    me->state.b.ready = 1;
                    me->steps = 0;
                } else if ((unsigned short)(land_hit & MET_SIDE))
                    me->steps++;
            } else if ((me->steps++) < (short)4) {
                object_set_frame(me, &stage_frames[beam_set + 14]);
            } else {
                me->state.b.coming_down = 0;
                me->state.b.ready = 1;
                me->steps = 0;
                if (me->facing.b.left)
                    me->facing.all = RIGHT;
                else
                    me->facing.all = LEFT;
                object_set_frame(me, &stage_frames[beam_set + 12]);
                anim_goto(sigma_script2, obj, 0x8004); /* and down once more */
            }
        } else if (me->state.b.five_shots) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)6) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)5) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y + 64;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else if (me->steps < (short)10)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)12) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)11) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y + 32;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else if (me->steps < (short)16)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)18) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)17) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else if (me->steps < (short)22)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)24) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)23) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y - 20;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else if (me->steps < (short)28)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)30) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)29) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y - 40;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else {
                me->state.b.five_shots = 0;
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if (me->state.b.breaking) {
            if (obj->range_left + 52 < player.x)
                script_keys = K_LEFT;
            else if (obj->range_left + 44 > player.x) {
                script_keys = K_RIGHT;
            } else {
                script_keys = 0;
                player.type = XT_SCENE;
                player.facing.all = RIGHT;
                player.anim_step = 0;
                x_posed = 0;
            }
            if (me->steps < (short)96) {
                spawner.x = me->x + ((rand() & 0x7F) - 64);
                spawner.y = me->y + ((rand() & 0x3F) - 32);
                object_spawn(&spawner, OBJ_EXPLOSION);
            }
            if (me->steps > (short)63 && me->steps < (short)96)
                light_next = (95 - me->steps >> 1) + 32;
            else if (me->steps == (short)96) {
                palette_set_band(type_bands[scratch].set + 5, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 10, type_bands[scratch].band + 1, 3);
                palette_set_band(0x28, 4, 3);
                palette_set_band(0x29, 5, 3);
                palette_set_band(0x2A, 6, 3);
                palette_set_band(0x2B, 7, 3);
                me->x = obj->range_left + 143;
                me->y = obj->check_top + 44;
                me->facing.all = RIGHT;
                object_set_frame(me, &stage_frames[spike_set + 43]);
                sigma_head->flags.drawn = 1;
                sigma_head->x = obj->range_left + 143;
                sigma_head->y = obj->check_bottom + 6;
                sigma_head->facing.all = RIGHT;
                object_set_frame(sigma_head, &stage_frames[spike_set + 47]);
                FLAGS_LOW(hands[0]) |= F_SOLID | F_DRAWN;
                hands[0]->facing.all = RIGHT;
                *((unsigned short *)hands[0]->_0d) = 16;
                hands[0]->x = obj->range_left + 44 + sigma_hand_x[*((unsigned short *)hands[0]->_0d)][0];
                hands[0]->y = obj->check_top + 96 + sigma_hand_y[*((unsigned short *)hands[0]->_0d)][0];
                object_set_frame(hands[0], &stage_frames[spike_set]);
                FLAGS_LOW(hands[1]) |= F_SOLID | F_DRAWN;
                hands[1]->facing.all = RIGHT;
                *((unsigned short *)hands[1]->_0d) = 16;
                hands[1]->x = obj->range_right - 45 + sigma_hand_x[*((unsigned short *)hands[1]->_0d)][0];
                hands[1]->y = obj->check_top + 96 + sigma_hand_y[*((unsigned short *)hands[1]->_0d)][0];
                object_set_frame(hands[1], &stage_frames[spike_set]);
            } else if (me->steps >= (short)112 && me->steps < (short)144)
                light_next = (me->steps - 112 >> 1) + 32;
            else if (me->steps > (short)143) {
                light_next = 15;
                me->flags.spent = 0;
                me->state.all = 0;
                me->state.b.ready = 1;
                me->hits = 33;
                me->steps = 0;
                obj->anim_step = 0;
                music_set_volume(0, 0x3E8);
                sigma_progress |= 0x40;
            }
            me->steps++;
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        sigma_flash(me, 3, 14);
        object_hurt_player(me);
    } else if (!((unsigned char)(sigma_progress & 0x80))) {
        if (obj->hits <= (short)0) {
            obj->state.all = 0;
            obj->steps = 0;
            player.type = XT_SCENE;
            player.anim_step = 0;
            x_posed = 0;
            sigma_progress |= 0x80;
        }
        if (me->state.b.ready) {
            anim_run(sigma_script3, obj);
            switch (anim_cmd) {
            case 1:                     /* the last fight: the hands start their circles */
                me->weapon = 19;
                me->damage = 10;
                me->steps = 0;
                hands[0]->state.all = 0;
                hands[0]->damage = 8;
                hands[1]->state.all = 0;
                hands[1]->damage = 8;
                break;
            case 2:                     /* Sigma's head flies into the wolf */
                me->state.all &= ~(BIT(ready) | BIT(waking));
                me->state.b.waking = 1;
                me->steps = 0;
                music_play(5, 1);
                break;
            case 3:                     /* the bar fills */
                me->state.all &= ~(BIT(ready) | BIT(wolf_bar));
                me->state.b.wolf_bar = 1;
                me->steps = 0;
                break;
            case 4:                     /* the fight starts */
                player.type = XT_PLAY;
                music_play(6, 0);
                break;
            case 5:                     /* mostly waits; 2 frames in 256 attack */
                random = rand() & 0xFF;
                if (random < 1)
                    anim_goto(sigma_script3, obj, 0x8001); /* fire */
                else if (random < 2)
                    anim_goto(sigma_script3, obj, 0x8002); /* shots */
                break;
            case 6:                     /* its eyes flash */
                me->state.all &= ~(BIT(ready) | BIT(eyes_flash));
                me->state.b.eyes_flash = 1;
                me->steps = 0;
                break;
            case 7:                     /* fire, from the left or the right */
                me->state.all &= ~(BIT(ready) | BIT(flaming));
                me->state.b.flaming = 1;
                me->steps = 0;
                me->timer = (unsigned short)(rand() & 1);
                break;
            case 9:                     /* shots, from the left or the right */
                me->state.all &= ~(BIT(ready) | BIT(firing));
                me->state.b.firing = 1;
                me->steps = 0;
                me->timer = (unsigned short)(rand() & 1);
                break;
            }
        }
        probe_dy = -16;
        probe_h = 16;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.waking) {
            if (sigma_head->y > me->y) {
                sigma_head->y--;
                object_set_frame(sigma_head, &stage_frames[spike_set + 47]);
            } else {
                me->steps++;
                if (me->steps < (short)16) {
                    object_set_frame(me, &stage_frames[spike_set + 43 + (me->steps >> 2)]);
                    if (me->steps == (short)12)
                        sound_play(SND_LIGHTNING);
                } else if (me->steps == (short)17) {
                    palette_set_band(type_bands[scratch].set + 6, type_bands[scratch].band, 3);
                    palette_set_band(0x2C, 4, 3);
                    palette_set_band(0x2D, 5, 3);
                    palette_set_band(0x2E, 6, 3);
                    palette_set_band(0x2F, 7, 3);
                } else if (me->steps == (short)33) {
                    palette_set_band(type_bands[scratch].set + 7, type_bands[scratch].band, 3);
                    palette_set_band(0x34, 4, 3);
                    palette_set_band(0x35, 5, 3);
                    palette_set_band(0x36, 6, 3);
                    palette_set_band(0x37, 7, 3);
                } else if (me->steps == (short)49) {
                    palette_set_band(type_bands[scratch].set + 8, type_bands[scratch].band, 3);
                    palette_set_band(0x38, 4, 3);
                    palette_set_band(0x39, 5, 3);
                    palette_set_band(0x3A, 6, 3);
                    palette_set_band(0x3B, 7, 3);
                } else if (me->steps == (short)65) {
                    palette_set_band(type_bands[scratch].set + 9, type_bands[scratch].band, 3);
                    palette_set_band(0x3C, 4, 3);
                    palette_set_band(0x3D, 5, 3);
                    palette_set_band(0x3E, 6, 3);
                    palette_set_band(0x3F, 7, 3);
                } else if (me->steps > (short)79) {
                    me->state.all &= ~(BIT(ready) | BIT(waking));
                    me->state.b.ready = 1;
                    me->steps = 0;
                }
            }
        } else if (me->state.b.wolf_bar) {
            me->steps++;
            if (me->steps >= (short)2 && me->steps >= (short)64) {
                me->state.all &= ~(BIT(ready) | BIT(wolf_bar));
                me->state.b.ready = 1;
                me->steps = 0;
            }
            if (me->hits > (short)32 && me->steps > (short)31) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.eyes_flash) {
            if ((unsigned char)(me->steps & 2))
                object_set_frame(me, &stage_frames[spike_set + 46]);
            else
                object_set_frame(me, &stage_frames[spike_set + 43]);
            me->steps++;
            if (me->steps > (short)31) {
                me->state.all &= ~(BIT(ready) | BIT(eyes_flash));
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if (me->state.b.flaming) {
            me->steps++;
            if (me->steps < (short)114) {
                if ((unsigned char)(me->steps & 1)) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.aim_x = ((me->steps >> 1) - 28) * 3;
                    if (me->timer)
                        spawner.aim_x = -spawner.aim_x;
                    spawner.aim_y = obj->check_bottom;
                    object_spawn(&spawner, OBJ_WOLF_SIGMA_FLAME);
                }
            } else {
                me->state.all &= ~(BIT(ready) | BIT(flaming));
                me->state.b.ready = 1;
                me->steps = 0;
            }
        } else if (me->state.b.firing) {
            if (me->steps < (short)65) {
                if (!((unsigned char)(me->steps & 7))) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.aim_x = (me->steps >> 1 << 3) - 128;
                    if (me->timer)
                        spawner.aim_x = -spawner.aim_x;
                    spawner.aim_y = obj->check_bottom;
                    object_spawn(&spawner, OBJ_WOLF_SIGMA_SHOT);
                }
                me->steps++;
            } else {
                me->state.all &= ~(BIT(ready) | BIT(firing));
                me->state.b.ready = 1;
                me->steps = 0;
            }
        }
        for (h = 0; h < 2; h++) {
            object_save_box(hands[h]);
            if (hands[h]->state.b.striking) {
                if (hands[h]->wreck_time < 12) {
                    object_set_frame(hands[h], &stage_frames[spike_set + (hands[h]->wreck_time >> 2)]);
                    hands[h]->wreck_time++;
                } else {
                    hands[h]->x += hands[h]->aim_x;
                    hands[h]->y += hands[h]->aim_y;
                    object_step(hands[h]);
                    object_set_frame(hands[h], &stage_frames[spike_set + 2]);
                    if ((--hands[h]->steps) <= (short)0) {
                        hands[h]->state.b.striking = 0;
                        hands[h]->state.b.going_back = 1;
                    }
                }
            } else if (hands[h]->state.b.going_back) {
                if ((--hands[h]->steps) > (-32))
                    object_set_frame(hands[h], &stage_frames[spike_set + 2]);
                else if (hands[h]->timer > (short)0) {
                    hands[h]->x -= hands[h]->aim_x;
                    hands[h]->y -= hands[h]->aim_y;
                    object_step_back(hands[h]);
                    object_set_frame(hands[h], &stage_frames[spike_set + 2]);
                    hands[h]->timer--;
                } else {
                    hands[h]->state.b.going_back = 0;
                    hands[h]->state.b.hand_beams = 1;
                    hands[h]->steps = 11;
                }
            } else if (hands[h]->state.b.hand_beams) {
                if ((++hands[h]->steps) < (short)12)
                    object_set_frame(hands[h], &stage_frames[(hands[h]->steps >> 2) + spike_set]);
                else if (hands[h]->steps == (short)12) {
                    spawner.x = hands[h]->points[6];
                    spawner.y = hands[h]->points[7];
                    spawner.aim_y = obj->check_top;
                    object_spawn(&spawner, OBJ_WOLF_HAND_BEAM_UP);
                    spawner.x = hands[h]->points[4];
                    spawner.y = hands[h]->points[5];
                    spawner.aim_y = obj->check_bottom + 1;
                    object_spawn(&spawner, OBJ_WOLF_HAND_BEAM_DOWN);
                } else if (hands[h]->steps > (short)63) {
                    hands[h]->state.b.hand_beams = 0;
                    hands[h]->steps = 0;
                }
            } else {
                if (!h) {
                    *((unsigned short *)hands[h]->_0d) = (*((unsigned short *)hands[h]->_0d)) - 1 & 0x3F;
                    hands[h]->x = obj->range_left + 44 + sigma_hand_x[*((unsigned short *)hands[h]->_0d)][0];
                } else {
                    *((unsigned short *)hands[h]->_0d) = (*((unsigned short *)hands[h]->_0d)) + 1 & 0x3F;
                    hands[h]->x = obj->range_right - 45 + sigma_hand_x[*((unsigned short *)hands[h]->_0d)][0];
                }
                hands[h]->y = obj->check_top + 96 + sigma_hand_y[*((unsigned short *)hands[h]->_0d)][0];
                object_set_frame(hands[h], &stage_frames[spike_set]);
                random = rand() & 0xFF;
                if (player.type != XT_PLAY)
                    random = 0xFF;
                if (random < 1) {
                    hands[h]->state.b.striking = 1;
                    hands[h]->wreck_time = 0;
                    object_aim_at(hands[h], player.x, player.y, 10);
                    hands[h]->timer = hands[h]->steps;
                } else if (random < 3) {
                    hands[h]->state.b.hand_beams = 1;
                    hands[h]->steps = 0;
                }
            }
            hands[h]->speed_x = hands[h]->left - hands[h]->last_left;
            hands[h]->speed_y = hands[h]->top - hands[h]->last_top;
            hands[h]->last_speed_x = hands[h]->speed_x;
            if (player.bottom > hands[h]->last_top)
                object_hurt_player(hands[h]);
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        sigma_flash(me, 9, 11);
        object_hurt_player(me);
    } else if (!obj->flags.spent) {
        obj->wreck_time = 0;
        obj->flags.spent = 1;
        music_set_volume(0, 0x3E8);
    } else if (obj->wreck_time < 188) {
        if (obj->wreck_time > 95) {
            push_x = 0;
            push_y = 0;
            obj->speed_x = 0;
            land_hit = layer_render(obj, 1, 1);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[spike_set + 46]);
            beside->x = obj->x;
            beside->y = obj->y;
            object_set_frame(beside, &stage_frames[spike_set + 47]);
        }
        if ((me->wreck_time & 3) == 3) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        for (n = 0; 2 > n; n++) {
            push_x = 0;
            push_y = 0;
            hands[n]->speed_x = 0;
            land_hit = layer_render(hands[n], 1, 1);
            hands[n]->x += push_x;
            hands[n]->y += push_y;
            object_set_frame(hands[n], &stage_frames[spike_set]);
            if (((unsigned short)(land_hit & MET_FLOOR)) && (me->wreck_time & 3) == n) {
                spawner.x = hands[n]->x + ((rand() & 0x3F) - 32);
                spawner.y = (rand() & 0x3F) - 32 + hands[n]->y;
                object_spawn(&spawner, OBJ_EXPLOSION);
            }
        }
        me->wreck_time++;
    } else if (obj->wreck_time < 189) {
        FLAGS(hands[0]) = 0;
        FLAGS(hands[1]) = 0;
        dialog_run(0x13, 0);
        sound_play(SND_BIG_EXPLOSION);
        obj->wreck_time++;
    } else if (obj->wreck_time < 192) {
        if ((obj->wreck_time & 3) == 3) {
            spawner.x = obj->x + ((rand() & 0x3F) - 32);
            spawner.y = obj->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
        if (me->wreck_time > 191)
            me->wreck_time = 190;
        if (dialog_run(0x13, 1) & 0x8000)
            me->wreck_time = 192;
    } else if (obj->wreck_time < 224) {
        if ((unsigned char)(obj->wreck_time & 1)) {
            spawner.x = obj->x + ((rand() & 0x7F) - 64);
            spawner.y = obj->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        light_next = (223 - me->wreck_time >> 1) + 32;
        me->wreck_time++;
    } else {
        for (slot = 0; slot < type_slots[obj->type]; slot++) {
            FLAGS(&obj[slot]) = 0;
            obj[slot].state.all = 0;
        }
        stages_done_high |= 0x10;
        player.type = XT_BEAM_OUT_WALK;
        player.anim_step = 1;
    }
}
