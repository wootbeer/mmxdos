/* Made by tools/port_enemies.py from match/enemies/rangda_bangda.c: not to be edited. */
/* Rangda Bangda: boss of Sigma 2, a face in the wall: two eyes and a nose. An eye opens and shoots, or
 * flies at X; the nose comes out and bounces about while the side walls close in. Each has its own energy;
 * it is beaten when all three are out. The nose is the first object, then the eyes, then the walls. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int rangda_colors;               /* which of its palettes */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern char aim_directions[];           /* 16 moves at speed 2, x and y dwords */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int scratch, spit_set, light_next, probe_dy, probe_h;
extern char rangda_bangda_script[], aim_directions_y[], boss_bar_frame[];
extern unsigned short anim_arg_3, camera_free_y;
extern short anim_arg_2, anim_arg_4;
extern void palette_set_band(int set, int band, short unused);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void music_set_volume(int volume, int ms);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_aim_at(struct object *obj, int x, int y, short speed);
extern short object_aim_dir(struct object *obj, int x, int y);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void rangda_pieces(void);
extern void rangda_flash(struct object *obj);
#include "rangda_bangda.h"

/* its state (the nose's; it has the whole face's) */
#define lighting        s0              /* its colours come up, a set at a time */
#define filling         s1              /* its energy fills, the nose first */
#define eye_opens       s2
#define eye_shuts       s3
#define eye_flies       s4              /* at X, waits there, and goes back */
#define eye_shoots      s5
#define nose_out        s6              /* the nose opens and comes forward */
#define nose_back       s7              /* to its place, and shuts */
#define nose_bounces    s8              /* about the room */
#define walls_in        s9              /* the side walls close in */
#define walls_out       s10             /* and go back */
#define nose_dead       s14             /* the nose has no energy (set till the fight starts, too) */
#define ready           s15             /* this step is over: the script goes on */

/* the face's colours, white while a part of it is hit */
void rangda_flash(struct object *obj)
{
    long first;
    long colour;
    long type;

    if (obj->flags.hurt && ((unsigned short)obj->count)) {
        if (!(AS_INT(obj->count) & 0x2)) {
            type = obj->type;
            scratch = type;
            palette_set_band(type_bands[type].set + rangda_colors, type_bands[type].band, 3);
        } else {
            first = type_bands[obj->type].band << 4;
            colour = first;
            do {
                palette_set_color(colour, 63, 63, 63);
                colour++;
            } while (colour != first + 16);
        }
    }
}

/* eight pieces fly from a broken eye, or the nose */
void rangda_pieces(void)
{
    long i;

    spawner.facing.all = 0;
    for (i = 0; i < 8; i++) {
        KEEP(spawner.frame, &stage_frames[spit_set + 12 + (rand() & 3)]);
        spawner.aim_x = (rand() & 0xC) - 6;
        spawner.aim_y = (rand() & 7) - 5;
        object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    }
    sound_play(SND_HIT_BOSS);
}

/* NOT YET MATCHING: 29 of 1285 instructions differ. */
void enemy_79_rangda_bangda(struct object *obj)
{
    struct object *wall[4];             /* two on the left, two on the right */
    struct object *eye[2];              /* left, right */
    long n;
    long dir;
    long i;
    long random;
    long total;
    struct object *me;                  /* the nose */

    me = obj;
    for (n = 0; n < 2; n++)
        eye[n] = &obj[n + 1];
    for (n = 0; n < 4; n++)
        wall[n] = &obj[n + 3];
    if (!me->flags.on_screen) {
        if (player.x > obj->range_left && (!camera_sliding)) {
            scratch = obj->type;
            palette_set_band(-1, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 6, type_bands[scratch].band + 1, 3);
            object_reset(me, obj, 0x79, &stage_frames[spit_set], 33);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            *((unsigned char *)(((char *)(&me->state)) + 1)) |= (BIT(nose_dead) | BIT(ready)) >> 8;
            me->weapon = 7;
            me->damage = 6;
            me->x = obj->spawn_x & 0xFFFFFFF0;
            me->y = obj->spawn_y;
            me->facing.all = 0;
            object_set_frame(me, &stage_frames[spit_set + 3]);
            eye[0]->type = 0x79;
            FLAGS_LOW(eye[0]) |= F_DRAWN | F_ON_SCREEN;
            eye[0]->state.all = 0;
            eye[0]->weapon = 7;
            eye[0]->hits = 0;
            eye[0]->damage = 6;
            eye[0]->count = 0;
            eye[0]->flags.spent = 1;
            eye[0]->x = (obj->spawn_x & 0xFFFFFFF0) - 60;
            eye[0]->y = obj->spawn_y - 44;
            eye[0]->facing.all = 0;
            object_set_frame(eye[0], &stage_frames[spit_set]);
            eye[1]->type = 0x79;
            FLAGS_LOW(eye[1]) |= F_DRAWN | F_ON_SCREEN;
            eye[1]->state.all = 0;
            eye[1]->weapon = 7;
            eye[1]->hits = 0;
            eye[1]->count = 0;
            eye[1]->damage = 6;
            eye[1]->flags.spent = 1;
            eye[1]->x = (obj->spawn_x & 0xFFFFFFF0) + 60;
            eye[1]->y = obj->spawn_y - 44;
            eye[1]->facing.all = 0;
            object_set_frame(eye[1], &stage_frames[spit_set]);
            wall[0]->type = 0x79;
            FLAGS(wall[0]) = 0;
            wall[0]->state.all = 0;
            wall[0]->x = obj->range_left - 96;
            wall[0]->y = obj->check_top;
            wall[0]->facing.all = 0;
            wall[0]->right = obj->range_left + 95;
            wall[1]->type = 0x79;
            FLAGS(wall[1]) = 0;
            wall[1]->state.all = 0;
            wall[1]->x = obj->range_left - 96;
            wall[1]->y = obj->check_top + 80;
            wall[1]->facing.all = 0;
            wall[2]->type = 0x79;
            FLAGS(wall[2]) = 0;
            wall[2]->state.all = 0;
            wall[2]->x = obj->range_right + 96;
            wall[2]->y = obj->check_top;
            wall[2]->facing.all = 0x80;
            wall[2]->left = obj->range_right - 95;
            wall[3]->type = 0x79;
            FLAGS(wall[3]) = 0;
            wall[3]->state.all = 0;
            wall[3]->x = obj->range_right + 96;
            wall[3]->y = obj->check_top + 80;
            wall[3]->facing.all = 0x80;
            camera_free = 0;
            camera_free_y = 0;
        }
    } else if (me->hits > (short)0 || eye[0]->hits > (short)0 || eye[1]->hits > (short)0) {
        if (me->hits <= (short)0 && me->flags.hurt && (!me->state.b.nose_dead)) {
            FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_HURT);
            me->state.b.nose_dead = 1;
            me->count = 0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set + rangda_colors, type_bands[scratch].band, 3);
            spawner.x = me->x;
            spawner.y = me->y;
            rangda_pieces();
            *((unsigned char *)(&me->state)) = 0;
            *((unsigned char *)(((char *)(&me->state)) + 1)) &= BIT(nose_dead) >> 8;
            me->state.b.ready = 1;
            anim_goto(rangda_bangda_script, obj, 0x8007);   /* the walls go back, then on */
        }
        if (eye[0]->hits <= (short)0 && eye[0]->flags.hurt && (!eye[0]->flags.spent)) {
            FLAGS_LOW(eye[0]) &= ~(F_SHOOTABLE | F_DRAWN | F_SPENT | F_HURT);
            eye[0]->flags.spent = 1;
            eye[0]->count = 0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set + rangda_colors, type_bands[scratch].band, 3);
            spawner.x = eye[0]->x;
            spawner.y = eye[0]->y;
            rangda_pieces();
            *((unsigned char *)(&me->state)) = 0;
            *((unsigned char *)(((char *)(&me->state)) + 1)) &= BIT(nose_dead) >> 8;
            me->state.b.ready = 1;
            anim_goto(rangda_bangda_script, obj, 0x8000);
        }
        if (eye[1]->hits <= (short)0 && eye[1]->flags.hurt && (!eye[1]->flags.spent)) {
            FLAGS_LOW(eye[1]) &= ~(F_SHOOTABLE | F_DRAWN | F_SPENT | F_HURT);
            eye[1]->flags.spent = 1;
            eye[1]->count = 0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set + rangda_colors, type_bands[scratch].band, 3);
            spawner.x = eye[1]->x;
            spawner.y = eye[1]->y;
            rangda_pieces();
            *((unsigned char *)(&me->state)) = 0;
            *((unsigned char *)(((char *)(&me->state)) + 1)) &= BIT(nose_dead) >> 8;
            me->state.b.ready = 1;
            anim_goto(rangda_bangda_script, obj, 0x8000);
        }
        if (me->state.b.ready) {
            anim_run(rangda_bangda_script, obj);
            switch (anim_cmd) {
            case 1:                     /* once X can move: he poses, the music */
                if (player.type == XT_PLAY) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    x_posed = 0;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:                     /* the face lights up */
                me->state.all &= ~(BIT(lighting) | BIT(ready));
                me->state.b.lighting = 1;
                me->steps = 0;
                break;
            case 3:                     /* its energy fills */
                me->state.all &= ~(BIT(filling) | BIT(ready));
                me->state.b.filling = 1;
                me->steps = 0;
                break;
            case 4:                     /* the fight starts */
                player.type = XT_PLAY;
                music_play(7, 0);
                break;
            case 5:                     /* chooses what to do next */
                if (eye[0]->hits <= (short)0 && eye[1]->hits <= (short)0)
                    random = 0xA0;
                else if (me->hits <= (short)0)
                    random = rand() % 0xA0;
                else
                    random = rand() & 0xFF;
                if (random < 32)
                    anim_call(rangda_bangda_script, obj, 0x8001);
                else if (random < 80)
                    anim_call(rangda_bangda_script, obj, 0x8002);
                else if (random < 0x70)
                    anim_call(rangda_bangda_script, obj, 0x8003);
                else if (random < 0xA0)
                    anim_call(rangda_bangda_script, obj, 0x8004);
                else
                    anim_call(rangda_bangda_script, obj, 0x8005);
                break;
            case 6:                     /* an eye opens, in the colour of what it will do */
                me->state.all &= ~(BIT(eye_opens) | BIT(ready));
                me->state.b.eye_opens = 1;
                me->steps = 0;
                if (eye[1]->hits <= (short)0)
                    me->timer = 0;
                else if (eye[0]->hits <= (short)0)
                    me->timer = 1;
                else
                    me->timer = (unsigned short)(rand() & 1);
                object_set_frame(eye[me->timer], &stage_frames[spit_set + 1]);
                scratch = obj->type;
                palette_set_band(anim_args + type_bands[scratch].set + 3, type_bands[scratch].band,
                        1);
                rangda_colors = anim_args + 3;
                break;
            case 7:                     /* the eye shuts */
                me->state.all &= ~(BIT(eye_shuts) | BIT(ready));
                me->state.b.eye_shuts = 1;
                me->steps = 0;
                eye[me->timer]->flags.shootable = 0;
                object_set_frame(eye[me->timer], &stage_frames[spit_set + 1]);
                break;
            case 8:                     /* the eye flies at X */
                me->state.all &= ~(BIT(eye_flies) | BIT(ready));
                me->state.b.eye_flies = 1;
                long y = (anim_args & rand()) - anim_arg_2 + player.y;
                object_aim_at(eye[me->timer], (anim_args & rand()) - anim_arg_2 + player.x, y, anim_arg_3);
                eye[me->timer]->timer = eye[me->timer]->steps;
                eye[me->timer]->wreck_time = anim_arg_4;
                break;
            case 9:                     /* the eye shoots: how many, how long it takes */
                me->state.all &= ~(BIT(eye_shoots) | BIT(ready));
                me->state.b.eye_shoots = 1;
                me->steps = 0;
                dir = object_aim_dir(eye[me->timer], player.x, player.y);
                n = dir - 1;
                if (anim_args == (short)1) {
                    n = rand() % 3;
                    n += dir - 2;
                } else if (anim_args == (short)2) {
                    n = rand() & 1;
                    n += dir - 2;
                }
                eye[me->timer]->steps = n & 0xF;
                eye[me->timer]->timer = anim_args;
                eye[me->timer]->wreck_time = anim_arg_2;
                break;
            case 10:                    /* the nose comes out */
                me->state.all &= ~(BIT(nose_out) | BIT(ready));
                me->state.b.nose_out = 1;
                me->steps = 0;
                object_set_frame(me, &stage_frames[spit_set + 4]);
                break;
            case 11:                    /* the nose goes back */
                me->state.all &= ~(BIT(nose_back) | BIT(ready));
                me->state.b.nose_back = 1;
                me->steps = 0;
                me->flags.shootable = 0;
                me->x = obj->spawn_x & 0xFFFFFFF0;
                break;
            case 12:                    /* the nose bounces about */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(nose_bounces) | BIT(ready)) >> 8);
                me->state.b.nose_bounces = 1;
                if ((unsigned char)(rand() & 1))
                    me->aim_x = 4;
                else
                    me->aim_x = -4;
                me->aim_y = -4;
                me->steps = 0;
                break;
            case 13:                    /* the walls close in */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(walls_in) | BIT(ready)) >> 8);
                me->state.b.walls_in = 1;
                me->steps = 0;
                FLAGS_LOW(wall[0]) |= F_SOLID | F_DRAWN;
                FLAGS_LOW(wall[1]) |= F_SOLID | F_DRAWN;
                FLAGS_LOW(wall[2]) |= F_SOLID | F_DRAWN;
                FLAGS_LOW(wall[3]) |= F_SOLID | F_DRAWN;
                break;
            case 14:                    /* the walls go back, if an eye is left; or the nose again */
                if (eye[0]->hits > (short)0 || eye[1]->hits > (short)0) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(walls_out) | BIT(ready)) >> 8);
                    me->state.b.walls_out = 1;
                    me->steps = 0;
                } else {
                    anim_goto(rangda_bangda_script, obj, 0x8006);
                }
                break;
            }
        }
        probe_dy = -12;
        probe_h = 12;
        push_x = 0;
        push_y = 0;
        if (me->state.b.lighting) {
            scratch = obj->type;
            me->steps++;
            if (me->steps < (short)4) {
                palette_set_band(57, 3, 1);
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 1);
            } else if (me->steps < (short)8) {
                palette_set_band(58, 3, 1);
                palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band, 1);
            } else if (me->steps < (short)12) {
                palette_set_band(59, 3, 1);
                palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band, 1);
            } else if (me->steps < (short)16) {
                palette_set_band(60, 3, 1);
                palette_set_band(type_bands[scratch].set + 5, type_bands[scratch].band, 1);
                rangda_colors = 5;
            } else {
                me->state.b.lighting = 0;
                me->state.b.ready = 1;
            }
        } else if (me->state.b.filling) {
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.filling = 0;
                me->state.b.ready = 1;
                player.type = XT_PLAY;
                me->state.b.nose_dead = 0;
                eye[0]->flags.spent = 0;
                eye[1]->flags.spent = 0;
            }
            if (me->hits > (short)32 && me->steps > (short)7) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)12) {
                me->hits++;
                sound_play(SND_ENERGY);
            } else if (eye[0]->hits < (short)10) {
                eye[0]->hits++;
                sound_play(SND_ENERGY);
            } else if (eye[1]->hits < (short)10) {
                eye[1]->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.eye_opens) {
            me->steps++;
            if (me->steps < (short)8)
                object_set_frame(eye[me->timer], &stage_frames[spit_set + 1]);
            else if (me->steps < (short)16) {
                object_set_frame(eye[me->timer], &stage_frames[spit_set + 2]);
            } else {
                me->state.b.eye_opens = 0;
                me->state.b.ready = 1;
                eye[me->timer]->flags.shootable = 1;
            }
        } else if (me->state.b.eye_shuts) {
            me->steps++;
            if (me->steps < (short)8)
                object_set_frame(eye[me->timer], &stage_frames[spit_set + 1]);
            else if (me->steps < (short)16) {
                object_set_frame(eye[me->timer], &stage_frames[spit_set]);
            } else {
                me->state.b.eye_shuts = 0;
                me->state.b.ready = 1;
                eye[me->timer]->count = 0;
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set + rangda_colors, type_bands[scratch].band,
                        3);
            }
        } else if (me->state.b.eye_flies) {
            if (eye[me->timer]->steps > (short)0) {
                eye[me->timer]->x += eye[me->timer]->aim_x;
                eye[me->timer]->y += eye[me->timer]->aim_y;
                eye[me->timer]->steps--;
            } else if (eye[me->timer]->wreck_time > 0)
                eye[me->timer]->wreck_time--;
            else if (eye[me->timer]->timer > (short)0) {
                eye[me->timer]->x -= eye[me->timer]->aim_x;
                eye[me->timer]->y -= eye[me->timer]->aim_y;
                eye[me->timer]->timer--;
            } else {
                me->state.b.eye_flies = 0;
                me->state.b.ready = 1;
                if (me->timer == (short)0)
                    eye[0]->x = (obj->spawn_x & 0xFFFFFFF0) - 60;
                else
                    eye[1]->x = (obj->spawn_x & 0xFFFFFFF0) + 60;
                eye[me->timer]->y = obj->spawn_y - 44;
            }
            object_set_frame(eye[me->timer], HOST(eye[me->timer]->frame));
        } else if (me->state.b.eye_shoots) {
            me->steps++;
            if (me->steps == (short)4) {
                spawner.x = eye[me->timer]->x;
                spawner.y = eye[me->timer]->y;
                for (i = 0; i < eye[me->timer]->timer; i++) {
                    spawner.aim_x = (*((int *)(aim_directions + eye[me->timer]->steps * 8))) * 5;
                    spawner.aim_y = (*((int *)(aim_directions_y + eye[me->timer]->steps * 8))) * 5;
                    object_spawn(&spawner, OBJ_RANGDA_SHOT);
                    eye[me->timer]->steps = (unsigned short)(eye[me->timer]->steps + 1 & 0xF);
                }
            } else if (me->steps >= eye[me->timer]->wreck_time) {
                me->state.b.eye_shoots = 0;
                me->state.b.ready = 1;
            }
        } else if (me->state.b.nose_out) {
            me->steps++;
            if (me->steps < (short)6)
                object_set_frame(obj, &stage_frames[spit_set + 4]);
            else if (me->steps < (short)12)
                object_set_frame(me, &stage_frames[spit_set + 5]);
            else if (me->steps < (short)18)
                object_set_frame(me, &stage_frames[spit_set + 6]);
            else if (me->steps < (short)20)
                object_set_frame(me, &stage_frames[spit_set + 5]);
            else if (me->steps < (short)26) {
                me->y += 2;
                object_set_frame(me, &stage_frames[spit_set + 6]);
            } else if (me->steps < (short)28) {
                me->flags.shootable = 1;
                object_set_frame(me, &stage_frames[spit_set + 7]);
            } else if (me->steps < (short)30) {
                object_set_frame(me, &stage_frames[spit_set + 8]);
            } else {
                me->state.b.nose_out = 0;
                me->state.b.ready = 1;
                object_set_frame(obj, &stage_frames[spit_set + 6]);
            }
        } else if (me->state.b.nose_back) {
            if (me->y < obj->spawn_y) {
                me->y++;
                object_set_frame(me, &stage_frames[spit_set + 6]);
            } else if (me->y > obj->spawn_y) {
                me->y--;
                object_set_frame(me, &stage_frames[spit_set + 6]);
            } else {
                me->steps++;
                if (me->steps < (short)6)
                    object_set_frame(me, &stage_frames[spit_set + 5]);
                else if (me->steps < (short)12)
                    object_set_frame(me, &stage_frames[spit_set + 4]);
                else if (me->steps < (short)18)
                    object_set_frame(me, &stage_frames[spit_set + 3]);
                else if (me->steps < (short)20) {
                    object_set_frame(me, &stage_frames[spit_set + 4]);
                } else {
                    me->state.b.nose_back = 0;
                    me->state.b.ready = 1;
                    object_set_frame(me, &stage_frames[spit_set + 3]);
                }
            }
        } else if (me->state.b.nose_bounces) {
            me->x += me->aim_x;
            me->y += me->aim_y;
            object_set_frame(me, &stage_frames[spit_set + 6]);
            if (me->aim_x < 0 && me->left <= wall[0]->right || me->aim_x > 0 && me->right >= wall[2]->left) {
                me->aim_x = -me->aim_x;
                me->steps++;
            }
            if (me->aim_y < 0 && me->top <= obj->check_top || me->aim_y > 0
                    && obj->check_bottom + 8 <= me->bottom) {
                me->aim_y = -me->aim_y;
                me->steps++;
            }
            if ((obj->spawn_x & 0xFFFFFFF0) - 3 < me->x && (obj->spawn_x & 0xFFFFFFF0) + 3 > me->x
                    && me->steps > (short)5) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(nose_bounces) | BIT(ready)) >> 8);
                me->state.b.ready = 1;
                me->x = obj->spawn_x & 0xFFFFFFF0;
            }
        } else if (me->state.b.walls_in) {
            wall[0]->x += 2;
            object_set_frame(wall[0], &stage_frames[spit_set + 16]);
            wall[1]->x += 2;
            object_set_frame(wall[1], &stage_frames[spit_set + 16]);
            wall[2]->x -= 2;
            object_set_frame(wall[2], &stage_frames[spit_set + 16]);
            wall[3]->x -= 2;
            object_set_frame(wall[3], &stage_frames[spit_set + 16]);
            me->steps++;
            if (me->steps >= (short)48) {
                me->state.b.walls_in = 0;
                me->state.b.ready = 1;
            }
        } else if (me->state.b.walls_out) {
            wall[0]->x -= 2;
            object_set_frame(wall[0], &stage_frames[spit_set + 16]);
            wall[1]->x -= 2;
            object_set_frame(wall[1], &stage_frames[spit_set + 16]);
            wall[2]->x += 2;
            object_set_frame(wall[2], &stage_frames[spit_set + 16]);
            wall[3]->x += 2;
            object_set_frame(wall[3], &stage_frames[spit_set + 16]);
            me->steps++;
            if (me->steps >= (short)48) {
                me->state.b.walls_out = 0;
                me->state.b.ready = 1;
                FLAGS_LOW(wall[0]) &= ~(F_SOLID | F_DRAWN);
                FLAGS_LOW(wall[1]) &= ~(F_SOLID | F_DRAWN);
                FLAGS_LOW(wall[2]) &= ~(F_SOLID | F_DRAWN);
                FLAGS_LOW(wall[3]) &= ~(F_SOLID | F_DRAWN);
            }
        }
        if (me->hits < (short)0)
            me->hits = 0;
        if (eye[0]->hits < (short)0)
            eye[0]->hits = 0;
        if (eye[1]->hits < (short)0)
            eye[1]->hits = 0;
        total = me->hits + eye[0]->hits + eye[1]->hits;
        if (total <= 32)
            meter_draw(0x12C, 56, total, 32, boss_bar_frame);
        rangda_flash(me);
        rangda_flash(eye[0]);
        rangda_flash(eye[1]);
        object_hurt_player(me);
        if (eye[0]->flags.shootable)
            object_hurt_player(eye[0]);
        if (eye[1]->flags.shootable)
            object_hurt_player(eye[1]);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        me->flags.drawn = 0;
        eye[0]->flags.drawn = 0;
        eye[1]->flags.drawn = 0;
        map_copy_area(obj->range_left + 0x60, obj->check_bottom + 0x60, 6, 1, obj->range_left + 0x60,
                obj->check_bottom + 0x20, 1);
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 0x60) {
        if (me->wreck_time < 0x50 && me->wreck_time > 0x2F) {
            light_next = (79 - me->wreck_time >> 1) + 32;
            if (me->wreck_time == 56)
                sound_play(SND_BIG_EXPLOSION);
        } else if (me->wreck_time < 0x30) {
            spawner.x = obj->spawn_x + ((rand() & 0x7F) - 64);
            spawner.y = obj->spawn_y + ((rand() & 0x4F9) - 64);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
    } else if (me->wreck_time < 0x80) {
        light_next = (me->wreck_time - 96 >> 1) + 32;
        me->wreck_time++;
    } else {
        light_next = 15;
        FLAGS(obj) = 0;
        stages_done |= DONE(STAGE_SIGMA_2);
        player.type = XT_WIN;
        player.anim_step = 0;
    }
}
