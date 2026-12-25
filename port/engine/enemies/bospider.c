/* Made by tools/port_enemies.py from match/enemies/bospider.c: not to be edited. */
/* Bospider: boss of Sigma 1, a spider that comes down one of its four strands, changing to the next one at
 * each thread between them, and goes back up. It can be hurt while its eye is open, on the floor and as it
 * starts; now and then it lets out four crawlers. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int light_next, crawler_set, probe_dy, probe_h, scratch;
extern unsigned char stages_done_high;
extern char bospider_script[], boss_bar_frame[];
extern unsigned short land_hit, camera_free_y;
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void music_set_volume(int volume, int ms);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
#include "bospider.h"

/* its state */
#define filling         s0              /* its energy fills */
#define lowering        s1              /* comes into view from above */
#define laying          s2              /* lets out four crawlers and goes back up */
#define webbing         s3              /* threads appear across its strands */
#define descending      s4              /* down a strand, across at each thread */
#define climbing        s5              /* shuts its eye, then goes back up */
#define crossing_left   s12             /* along a thread */
#define crossing_right  s13
#define pausing         s14             /* on its way down, to let out four crawlers */
#define ready           s15             /* this step is over: the script goes on */

void enemy_78_bospider(struct object *obj)
{
    struct object *me;
    struct object *thread[8];           /* each between two strands, 16 pixels apart */
    long n;

    me = obj;
    for (n = 0; n < 8; n++)
        thread[n] = &obj[n + 1];
    if (!me->flags.on_screen) {
        if (player.x > obj->range_left && (!camera_sliding)) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            object_reset(me, obj, 0x78, &stage_frames[crawler_set], 33);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
            me->state.all = 0;
            me->state.b.ready = 1;
            me->weapon = 10;
            me->damage = 8;
            me->steps = 0;
            me->timer = 0;
            me->facing.all = 0;
            for (n = 0; n < 8; n++) {
                FLAGS(thread[n]) = 0;
                thread[n]->flags.list_0 = 1;
                thread[n]->state.all = 0;
                thread[n]->facing.all = 0;
                thread[n]->y = obj->check_top + n * 16;
            }
            camera_free = 0;
            camera_free_y = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.ready) {
            anim_run(bospider_script, obj);
            switch (anim_cmd) {
            case 1:                     /* once X can move: he poses, the music */
                if (player.type == XT_PLAY) {
                    player.type = XT_SHOW;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:                     /* its energy fills */
                me->state.all &= ~(BIT(filling) | BIT(ready));
                me->state.b.filling = 1;
                me->steps = 0;
                break;
            case 3:                     /* the fight starts */
                player.type = XT_PLAY;
                music_play(7, 0);
                break;
            case 4:                     /* comes into view */
                me->state.all &= ~(BIT(lowering) | BIT(ready));
                me->state.b.lowering = 1;
                me->steps = 0;
                me->y = obj->spawn_y - 48;
                object_set_frame(me, &stage_frames[crawler_set]);
                break;
            case 5:                     /* after a while, one time in eight, goes to let out crawlers */
                if (me->timer > (short)0xFF && (!((unsigned char)(rand() & 7))))
                    anim_goto(bospider_script, obj, 0x8000);
                break;
            case 6:                     /* lets them out */
                me->state.all &= ~(BIT(laying) | BIT(ready));
                me->state.b.laying = 1;
                me->steps = 0;
                me->timer = 0;
                break;
            case 7:                     /* the threads appear */
                me->state.all &= ~(BIT(webbing) | BIT(ready));
                me->state.b.webbing = 1;
                me->steps = 0;
                break;
            case 8:                     /* goes down */
                me->state.all &= ~(BIT(descending) | BIT(ready));
                me->state.b.descending = 1;
                me->steps = 0;
                break;
            case 9:                     /* goes back up */
                me->state.all &= ~(BIT(climbing) | BIT(ready));
                me->state.b.climbing = 1;
                me->steps = 0;
                break;
            }
        }
        probe_dy = -12;
        probe_h = 12;
        push_x = 0;
        push_y = 0;
        if (me->state.b.filling) {
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.filling = 0;
                me->state.b.ready = 1;
                me->weapon = 0;
                player.type = XT_PLAY;
            }
            if (me->hits > (short)32 && me->steps > (short)7) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.lowering) {
            me->steps++;
            if (me->steps > (short)35) {
                me->state.b.lowering = 0;
                me->state.b.ready = 1;
            } else if (me->steps > (short)23) {
                me->flags.drawn = 1;
                me->y += 4;
                object_set_frame(me, &stage_frames[crawler_set]);
            }
        } else if (me->state.b.laying) {
            if (me->steps < (short)12) {
                if (!me->steps) {
                    KEEP(spawner.frame, &stage_frames[crawler_set + 8]);
                    spawner.x = obj->x;
                    spawner.y = obj->y;
                    spawner.facing.all = 0;
                    spawner.aim_y = 3;
                    spawner.aim_x = -2;
                    object_spawn(&spawner, OBJ_BOSPIDER_CRAWLER);
                    spawner.aim_x = 2;
                    object_spawn(&spawner, OBJ_BOSPIDER_CRAWLER);
                    spawner.aim_y = -3;
                    spawner.aim_x = -7;
                    object_spawn(&spawner, OBJ_BOSPIDER_CRAWLER);
                    spawner.aim_x = 7;
                    object_spawn(&spawner, OBJ_BOSPIDER_CRAWLER);
                }
                me->y -= 4;
                object_set_frame(me, &stage_frames[crawler_set]);
                me->steps++;
            } else {
                me->flags.drawn = 0;
                me->state.b.laying = 0;
                me->state.b.ready = 1;
                me->x = obj->spawn_x - ((rand() & 3) << 6);
            }
        } else if (me->state.b.webbing) {
            me->steps++;
            if (me->steps < (short)24)
                object_set_frame(me, &stage_frames[(me->steps >> 1 & 3) + crawler_set]);
            else if (me->steps < (short)40) {
                object_set_frame(me, &stage_frames[crawler_set]);
                if (me->steps == (short)24) {
                    for (n = 0; n < 8; n++) {
                        thread[n]->flags.drawn = 1;
                        thread[n]->x = obj->spawn_x - (rand() % 3 << 6);
                    }
                }
                for (n = 0; n < 8; n++)
                    object_set_frame(thread[n], &stage_frames[crawler_set + 15 + (me->steps - 24 >> 1)]);
            } else if (me->steps > (short)63) {
                me->state.all &= ~(BIT(webbing) | BIT(ready));
                me->state.b.ready = 1;
            }
        } else if (me->state.b.descending) {
            if (me->state.b.pausing) {
                if (me->timer == (short)8) {
                    KEEP(spawner.frame, &stage_frames[crawler_set + 8]);
                    spawner.x = obj->x;
                    spawner.y = obj->y;
                    spawner.facing.all = 0;
                    spawner.aim_y = 3;
                    spawner.aim_x = -2;
                    object_spawn(&spawner, OBJ_BOSPIDER_CRAWLER);
                    spawner.aim_x = 2;
                    object_spawn(&spawner, OBJ_BOSPIDER_CRAWLER);
                    spawner.aim_y = -3;
                    spawner.aim_x = -7;
                    object_spawn(&spawner, OBJ_BOSPIDER_CRAWLER);
                    spawner.aim_x = 7;
                    object_spawn(&spawner, OBJ_BOSPIDER_CRAWLER);
                } else if (me->timer > (short)15)
                    me->state.b.pausing = 0;
                land_hit = 0;
            } else if (me->state.b.crossing_left) {
                me->x -= 8;
                me->wreck_time--;
                if (me->wreck_time <= 0)
                    me->state.b.crossing_left = 0;
                land_hit = 0;
            } else if (me->state.b.crossing_right) {
                me->x += 8;
                me->wreck_time--;
                if (me->wreck_time <= 0)
                    me->state.b.crossing_right = 0;
                land_hit = 0;
            } else {
                push_x = 0;
                push_y = 8;
                land_hit = layer_render(me, 1, 0);
                me->y += push_y;
                for (n = 0; n < 8; n++) {
                    if (me->x >= thread[n]->left && me->x <= thread[n]->right && me->y >= thread[n]->top
                            && me->y < thread[n]->bottom) {
                        if (thread[n]->x - 32 > me->x)
                            me->state.b.crossing_right = 1;
                        else
                            me->state.b.crossing_left = 1;
                        me->wreck_time = 8;
                        break;
                    }
                }
            }
            if (!me->state.b.pausing)
                object_set_frame(me, &stage_frames[(me->steps >> 1 & 3) + crawler_set]);
            else
                object_set_frame(me, &stage_frames[crawler_set]);
            if ((!me->state.b.pausing) && (!((unsigned short)(land_hit & MET_FLOOR)))
                    && me->timer > (short)0xFF
                    && (!((unsigned char)(rand() & 0x3F)))) {
                me->state.b.pausing = 1;
                me->timer = 0;
            }
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.all &= ~(BIT(descending) | BIT(ready));
                me->state.b.ready = 1;
                me->weapon = 10;
                object_set_frame(me, &stage_frames[crawler_set + 7]);
            }
        } else if (me->state.b.climbing) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[crawler_set + 6]);
            else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[crawler_set + 5]);
            else if (me->steps < (short)12) {
                object_set_frame(me, &stage_frames[crawler_set + 4]);
            } else {
                me->weapon = 0;
                me->y -= 6;
                me->steps++;
                object_set_frame(me, &stage_frames[(me->steps >> 1 & 3) + crawler_set]);
                if (me->steps < (short)28) {
                    for (n = 0; n < 8; n++)
                        object_set_frame(thread[n], &stage_frames[crawler_set + 15 + (27 - me->steps >> 1)]);
                } else {
                    for (n = 0; n < 8; n++)
                        thread[n]->flags.drawn = 0;
                }
            }
            if (obj->spawn_y - 48 > me->y) {
                me->flags.drawn = 0;
                me->state.all &= ~(BIT(climbing) | BIT(ready));
                me->state.b.ready = 1;
                me->x = obj->spawn_x - ((rand() & 3) << 6);
            }
        }
        me->timer++;
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        for (n = 0; n < 8; n++)
            FLAGS(thread[n]) = 0;
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 96) {
        if (me->wreck_time > 79)
            me->flags.drawn = 0;
        else if (me->wreck_time > 47) {
            light_next = (79 - me->wreck_time >> 1) + 32;
            if (me->wreck_time == 56)
                sound_play(SND_BIG_EXPLOSION);
        } else {
            spawner.x = me->x + ((rand() & 0x7F) - 64);
            spawner.y = me->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
    } else if (me->wreck_time < 0x80) {
        light_next = (me->wreck_time - 96 >> 1) + 32;
        me->wreck_time++;
    } else {
        light_next = 15;
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&obj[n]) = 0;
            obj[n].state.all = 0;
        }
        stages_done_high |= DONE(STAGE_SIGMA_1) >> 8;
        player.type = XT_WIN;
        player.anim_step = 0;
    }
}
