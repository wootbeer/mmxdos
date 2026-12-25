/* Made by tools/port_enemies.py from match/enemies/storm_eagle.c: not to be edited. */
/* Storm Eagle, the boss of stage 5: on the ground he blows X away with his wings or shoots a long
 * stream of wind; in the air he lays an egg, or climbs out of sight and dives across the screen
 * a few times. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned char game_flags;        /* G_ in names.h */
extern int restart_x;                   /* where X comes back after losing a life */
extern int stage_load_boss[];           /* 13 routines */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int probe_dy, probe_h, egg_set, camera_x, scratch, light_next, room_right, restart_y,
        sprites_loaded;
extern char storm_eagle_script[], boss_bar_frame[];
extern unsigned short land_hit, camera_free_y;
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern int object_face_player();
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void music_set_volume(int volume, int ms);
#include "storm_eagle.h"

/* his state */
#define flying_in   s0                  /* down to the ground, as the fight begins */
#define filling     s1                  /* poses, his energy bar fills */
#define taking_off  s2                  /* up to his height in the air */
#define landing     s3                  /* at once, if he is on the ground */
#define flapping    s4                  /* his wings push X away */
#define shooting    s5                  /* the stream of wind, till it is gone */
#define laying      s6                  /* the egg */
#define climbing    s7                  /* out of sight, to dive */
#define diving      s8                  /* across the screen, down */
#define coming_down s9                  /* back into sight, after the last dive */
#define egg_laid    s13                 /* one egg at most before he dives or takes off again */
#define aloft       s14                 /* in the air, not on the ground */
#define ready       s15                 /* the step is over: the script goes on; set by the arena to start */

/* the group: he (obj) and the wind he shoots; arena, checkpoint: the next two spots, in Sigma 2 */
void enemy_6B_storm_eagle(struct object *obj)
{
    struct object *wind;
    struct object *arena;
    struct object *me;
    struct object *checkpoint;
    long random;
    long i;

    me = obj;
    wind = &obj[1];
    arena = &obj[2];
    checkpoint = &obj[3];
    probe_dy = -32;
    probe_h = 32;
    if (!me->flags.on_screen) {
        if (me->state.b.ready) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            object_reset(me, obj, 0x6B, &stage_frames[egg_set + 5], 33);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->state.b.ready = 1;
            me->weapon = 7;
            me->damage = 4;
            camera_free = 0;
            camera_free_y = 0;
            player.type = XT_SCENE;
            music_play(1, 0);
        }
    } else if (me->hits > (short)0) {
        push_x = 0;
        push_y = 0;
        if (me->state.b.ready) {
            anim_run(storm_eagle_script, obj);
            switch (anim_cmd) {
            case 1:                     /* flies in */
                me->state.b.ready = 0;
                me->state.b.flying_in = 1;
                me->steps = 0;
                break;
            case 2:                     /* his energy fills */
                me->state.b.ready = 0;
                me->state.b.filling = 1;
                me->steps = 0;
                break;
            case 3:                     /* the fight starts */
                player.type = XT_PLAY;
                me->timer = 0;
                me->aim_y = 0;          /* the attacks since he landed */
                camera_free = 1;
                music_play(2, 0);
                break;
            case 6:                     /* lands */
                me->state.all &= ~(BIT(ready) | BIT(landing));
                me->state.b.landing = 1;
                break;
            case 7:                     /* flaps his wings */
                me->state.all &= ~(BIT(ready) | BIT(flapping));
                me->state.b.flapping = 1;
                me->steps = 0;
                me->timer = ((unsigned short)(rand() & 0x1F)) + 64;
                me->aim_y++;
                if (me->aim_y > 1)
                    me->timer >>= 1;
                break;
            case 8:                     /* shoots the wind */
                me->state.all &= ~(BIT(ready) | BIT(shooting));
                me->state.b.shooting = 1;
                me->steps = 0;
                me->aim_y++;
                break;
            case 5:                     /* takes off */
                me->state.all &= ~(BIT(ready) | BIT(egg_laid) | BIT(taking_off));
                me->state.b.taking_off = 1;
                me->steps = 0;
                me->aim_y = 0;
                break;
            case 9:                     /* lays an egg */
                me->state.all &= ~(BIT(ready) | BIT(egg_laid) | BIT(laying));
                me->state.all |= BIT(egg_laid) | BIT(laying);
                me->steps = 0;
                break;
            case 10:                    /* climbs out of sight */
                me->state.all &= ~(BIT(ready) | BIT(egg_laid) | BIT(climbing));
                me->state.b.climbing = 1;
                me->timer = ((unsigned short)(rand() & 3)) + 3;     /* the dives */
                break;
            case 11:                    /* dives, from the left or the right, till timer runs out */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(diving)) >> 8);
                me->state.b.diving = 1;
                if ((unsigned char)(rand() & 1)) {
                    me->x = camera_x - view_left - 96;
                    me->facing.all = 0;
                    me->aim_x = 10;
                } else {
                    me->x = camera_x + view_right + 0x19F;
                    me->facing.all = 0x80;
                    me->aim_x = -10;
                }
                me->y = obj->spawn_y;
                me->steps = 0;
                sound_play(SND_BEAM_IN);
                break;
            case 12:                    /* comes down again */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(coming_down)) >> 8);
                me->state.b.coming_down = 1;
                if ((unsigned char)(rand() & 1))
                    me->x = obj->range_left;
                else
                    me->x = obj->range_right;
                me->y = obj->spawn_y;
                me->steps = 0;
                break;
            case 4:                     /* after 12 frames, chooses an attack */
                if (me->timer > (short)11) {
                    random = rand() & 0xFF;
                    if (me->state.b.aloft) {
                        if (random < 40)
                            anim_call(storm_eagle_script, obj, 0x8001); /* land, flap */
                        else if (random < 80)
                            anim_call(storm_eagle_script, obj, 0x8002); /* land, shoot */
                        else if (random < 0x90 && (!me->state.b.egg_laid))
                            anim_call(storm_eagle_script, obj, 0x8003); /* lay an egg */
                        else if (random < 0xF0)
                            anim_call(storm_eagle_script, obj, 0x8004); /* climb, dive */
                        else
                            me->timer = 0;
                    } else if (me->aim_y == 1) {
                        me->timer = 0;
                        me->aim_y++;
                    } else if (me->aim_y > 2)
                        anim_call(storm_eagle_script, obj, 0x8005); /* take off */
                    else if (random < 56)
                        anim_call(storm_eagle_script, obj, 0x8001); /* land, flap */
                    else if (random < 0x70)
                        anim_call(storm_eagle_script, obj, 0x8002); /* land, shoot */
                    else if (me->aim_y > 0 && random < 0xF0)
                        anim_call(storm_eagle_script, obj, 0x8005); /* take off */
                    else
                        me->timer = 8;
                }
                if (me->timer < (short)12) {
                    object_face_player(me);
                    if (me->state.b.aloft) {
                        me->steps++;
                        if (me->steps > (short)11) {
                            me->steps = 0;
                            sound_play(SND_EAGLE_WINGS);
                        }
                        object_set_frame(me, &stage_frames[egg_set + 5 + (me->steps >> 2)]);
                    } else {
                        object_set_frame(me, &stage_frames[egg_set]);
                    }
                    me->timer++;
                }
                break;
            }
        }
        push_x = 0;
        push_y = 0;
        if (me->state.b.flying_in) {
            me->speed_x = 0;
            me->speed_y = 0;
            push_y = 2;
            land_hit = layer_render(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            me->steps++;
            if (me->steps > (short)11) {
                me->steps = 0;
                sound_play(SND_EAGLE_WINGS);
            }
            object_set_frame(me, &stage_frames[egg_set + 5 + (me->steps >> 2)]);
            if ((unsigned char)(land_hit & MET_FLOOR)) {
                object_set_frame(me, &stage_frames[egg_set]);
                me->state.all &= ~(BIT(ready) | BIT(aloft) | BIT(flying_in));
                me->state.b.ready = 1;
            }
        } else if (me->state.b.filling) {
            if (me->steps < (short)4)
                KEEP(me->frame, &stage_frames[egg_set]);
            else if (me->steps < (short)8)
                KEEP(me->frame, &stage_frames[egg_set + 2]);
            else if (me->steps < (short)10)
                KEEP(me->frame, &stage_frames[egg_set + 14]);
            else if (me->steps < (short)12)
                KEEP(me->frame, &stage_frames[egg_set + 15]);
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.ready = 1;
                me->state.b.filling = 0;
            }
            if (me->hits > (short)32) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.landing) {
            me->speed_x = 0;
            me->speed_y = 0;
            push_y = 2;
            land_hit = layer_render(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            object_face_player(me);
            me->steps++;
            if (me->steps > (short)11) {
                me->steps = 0;
                sound_play(SND_EAGLE_WINGS);
            }
            object_set_frame(me, &stage_frames[egg_set + 5 + (me->steps >> 2)]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                object_set_frame(me, &stage_frames[egg_set]);
                me->state.all &= ~(BIT(ready) | BIT(aloft) | BIT(landing));
                me->state.b.ready = 1;
            }
        } else if (me->state.b.flapping) {
            object_face_player(me);
            me->steps += 2;
            if (me->steps > (short)11) {
                me->steps = 0;
                sound_play(SND_EAGLE_WIND);
            }
            object_set_frame(me, &stage_frames[egg_set + 2 + (me->steps >> 2)]);
            me->timer--;
            if (me->timer <= (short)0) {
                object_set_frame(me, &stage_frames[egg_set]);
                me->state.all &= ~(BIT(ready) | BIT(aloft) | BIT(flapping));
                me->state.b.ready = 1;
                me->timer = 0;
            } else {
                if ((unsigned char)(me->timer & 1)) {
                    spawner.x = (rand() & 0x3F) * 6;
                    spawner.y = me->bottom - 12 + (rand() & 7);
                    spawner.aim_x = (rand() & 3) + 2;
                    spawner.aim_y = 0;
                    if (me->facing.b.left) {
                        spawner.x = me->x - spawner.x - 32;
                        spawner.aim_x = -spawner.aim_x;
                    } else {
                        spawner.x = me->x + spawner.x + 32;
                    }
                    object_spawn(&spawner, OBJ_SMOKE);
                }
                player.speed_x += (me->facing.b.left) ? (-3) : (3);
                player.state.x.pulled = 1;
            }
        } else if (me->state.b.shooting) {
            me->steps++;
            if (me->steps < (short)4) {
                object_face_player(me);
                object_set_frame(me, &stage_frames[egg_set]);
            } else {
                object_set_frame(me, &stage_frames[egg_set + 1]);
                if (me->steps == (short)4) {
                    wind->type = 0x6C;
                    FLAGS(wind) = F_IN_USE;
                    wind->x = me->points[4];
                    wind->y = me->points[5];
                    wind->facing.all = me->facing.all;
                }
                me->steps = 5;
            }
            if (me->steps > (short)4 && (!wind->flags.in_use)) {
                object_set_frame(me, &stage_frames[egg_set]);
                me->state.all &= ~(BIT(ready) | BIT(aloft) | BIT(shooting));
                me->state.b.ready = 1;
                me->timer = 0;
            }
        } else if (me->state.b.taking_off) {
            me->speed_x = 0;
            me->speed_y = 0;
            me->y -= 2;
            object_face_player(me);
            me->steps++;
            if (me->steps > (short)11) {
                me->steps = 0;
                sound_play(SND_EAGLE_WINGS);
            }
            object_set_frame(me, &stage_frames[egg_set + 5 + (me->steps >> 2)]);
            if (me->y <= obj->check_top) {
                me->y = obj->check_top;
                object_set_frame(me, &stage_frames[egg_set + 5 + (me->steps >> 2)]);
                me->state.all &= ~(BIT(ready) | BIT(aloft) | BIT(taking_off));
                *((unsigned char *)(((char *)(&me->state)) + 1)) |= ((BIT(ready) | BIT(aloft)) >> 8);
                me->timer = 0;
            }
        } else if (me->state.b.laying) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[egg_set + 8]);
            else if (me->steps < (short)10)
                object_set_frame(me, &stage_frames[egg_set + 9]);
            else if (me->steps < (short)14)
                object_set_frame(me, &stage_frames[egg_set + 10]);
            else if (me->steps < (short)20) {
                object_set_frame(me, &stage_frames[egg_set + 11]);
                if (me->steps == (short)14) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.facing.all = me->facing.all;
                    object_spawn(&spawner, OBJ_EAGLE_EGG);
                }
            } else {
                me->state.all &= ~(BIT(ready) | BIT(laying));
                me->state.b.ready = 1;
                me->timer = 0;
            }
        } else if (me->state.b.climbing) {
            me->speed_x = 0;
            me->speed_y = 0;
            me->y -= 2;
            object_face_player(me);
            me->steps++;
            if (me->steps > (short)11) {
                me->steps = 0;
                sound_play(SND_EAGLE_WINGS);
            }
            object_set_frame(me, &stage_frames[egg_set + 5 + (me->steps >> 2)]);
            if (me->y <= obj->spawn_y) {
                me->state.all &= ~(BIT(ready) | BIT(climbing));
                me->state.b.ready = 1;
            }
        } else if (me->state.b.diving) {
            me->speed_x = 0;
            me->speed_y = 0;
            me->x += me->aim_x;
            me->y += 7;
            me->steps++;
            if ((unsigned char)(me->steps & 2))
                object_set_frame(me, &stage_frames[egg_set + 12]);
            else
                object_set_frame(me, &stage_frames[egg_set + 13]);
            if (camera_y + 0x148 <= me->y) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(diving)) >> 8);
                me->state.b.ready = 1;
                me->timer--;
                if (me->timer <= (short)0) {
                    obj->anim_step++;
                    me->timer = 0;
                }
            }
        } else if (me->state.b.coming_down) {
            me->speed_x = 0;
            me->speed_y = 0;
            me->y += 2;
            object_face_player(me);
            me->steps++;
            if (me->steps > (short)11) {
                me->steps = 0;
                sound_play(SND_EAGLE_WINGS);
            }
            object_set_frame(me, &stage_frames[egg_set + 5 + (me->steps >> 2)]);
            if (me->y >= obj->check_top) {
                me->y = obj->check_top;
                object_set_frame(me, &stage_frames[egg_set + 5 + (me->steps >> 2)]);
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(coming_down)) >> 8);
                me->state.b.ready = 1;
                me->timer = 0;
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        FLAGS(wind) = 0;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].band, 3);
        palette_set_band(-1, type_bands[scratch].band + 1, 3);
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 96) {
        spawner.x = me->x + ((rand() & 0x7F) - 64);
        spawner.y = me->y + ((rand() & 0x3F) - 32);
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
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        if (stage > STAGE_STING_CHAMELEON) {
            *((int *)INTO((stage_scroll + 28))) = room_right;     /* the way on */
            camera_free = 1;
            camera_free_y = 1;
            stages_done |= DONE_EAGLE_AGAIN;
            arena->flags.spent = 1;
            game_flags |= G_HALFWAY;
            restart_x = checkpoint->spawn_x - 8;
            restart_y = checkpoint->spawn_y;
            sprites_loaded = GAME(stage_load_boss[stage]);
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_STORM_EAGLE);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
