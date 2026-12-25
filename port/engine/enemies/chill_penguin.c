/* Made by tools/port_enemies.py from match/enemies/chill_penguin.c: not to be edited. */
/* Chill Penguin, boss of stage 2 (and once more in Sigma 2): throws ice, slides on his belly, jumps at X,
 * breathes a mist that freezes him and leaves two statues of ice in it, and starts a blizzard by a pull
 * at the ring under the ceiling. Fire Wave sets him alight. Also Dr. Light's capsule, drawn. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int penguin_wind;                /* Chill Penguin's blizzard: how hard it pushes X */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int drip_set, probe_dy, probe_h, scratch, camera_x, penguin_wind_time, penguin_wind_way,
        ice_set, light_next, room_right, sprites_loaded, vent_frames[];
extern char chill_penguin_script[], boss_bar_frame[];
extern unsigned short land_hit, camera_free_y;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern int block_picture_copy(unsigned short tile, int at, int layer);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern short layer_render(struct object *obj, int layer, short flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short hitbox_collide(struct object *a, struct object *b);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void music_set_volume(int volume, int ms);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "chill_penguin.h"

/* his state */
#define coming_in     s0                /* falls into the room */
#define bar_fills     s1                /* he poses as his energy bar fills */
#define belly_slide   s2                /* turning at walls; slower and slower */
#define taking_off    s3                /* a jump's first frame */
#define going_up      s4
#define coming_down   s5                /* till he lands */
#define breathing     s6                /* the mist that freezes X; the two statues */
#define hanging       s7                /* gets hold of the ring */
#define blizzard      s8                /* it blows (with any of the others) */
#define knocked       s9                /* a hit throws him back, till he lands */
#define unbraced      s10               /* a hit throws him back, and ends what he did */
#define throwing      s13               /* his ice: a hit only pushes him back */
#define burning       s14               /* by Fire Wave: he stays down till it is out */
#define ready         s15               /* the step is over: the script goes on */

/* Dr. Light's capsule: four objects */
void capsule_draw(struct object *obj)
{
    struct object *glass;               /* and later Dr. Light himself */
    struct object *light;               /* on the lid, going bright and dark */
    struct object *lid;
    struct object *me;                  /* its foot */

    me = obj;
    lid = &me[1];
    light = &me[2];
    glass = &me[3];
    object_set_frame(me, &stage_frames[drip_set + 17]);
    lid->speed_x = me->speed_x;
    lid->speed_y = me->speed_y;
    lid->x = me->points[4];
    lid->y = me->points[5];
    object_set_frame(lid, &stage_frames[drip_set + 18]);
    light->x = me->points[4];
    light->y = me->points[5];
    object_set_frame(light, &stage_frames[drip_set + 23 + (vent_frames[light->timer >> 2])]);
    light->timer++;
    if (light->timer > (short)15)
        light->timer = 0;
    glass->speed_x = me->speed_x;
    glass->speed_y = me->speed_y;
    glass->x = me->points[6];
    glass->y = me->points[7];
    object_set_frame(glass, HOST(glass->frame));
}

void enemy_46_chill_penguin(struct object *obj)
{
    int i;
    struct object *ring;                /* under the ceiling; and the group's first */
    struct object *me;
    struct object *statues[2];
    long n;
    struct object *gate;                /* the next enemy, in Sigma 2: opened once he is beaten */

    ring = obj;
    me = &obj[1];
    gate = &obj[4];
    statues[0] = &obj[2];
    statues[1] = &obj[3];
    probe_dy = -20;
    probe_h = 20;
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!((unsigned char)(stages_done & DONE(STAGE_CHILL_PENGUIN))))
                    || stage > STAGE_STING_CHAMELEON) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
                object_reset(me, obj, 70, &stage_frames[ice_set + 9], 33);
                object_reset(ring, obj, 70, &stage_frames[ice_set + 29], 0);
                ring->x = obj->range_left + 0x90;
                ring->y = obj->check_top + 8;
                ring->facing.all = RIGHT;
                object_set_frame(ring, &stage_frames[ice_set + 29]);
                ring->flags.drawn = 1;
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.b.ready = 1;
                me->weapon = 9;
                me->damage = 6;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(ring) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
            }
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.ready) {
            anim_run(chill_penguin_script, obj);
            switch (anim_cmd) {
            case 15:                    /* from here on a hit throws him back */
                me->state.b.unbraced = 1;
                me->state.b.throwing = 0;
                break;
            case 16:                    /* no longer */
                me->state.b.unbraced = 0;
                break;
            case 1:                     /* waits till X can act, then holds him */
                if (player.type == XT_PLAY) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    x_posed = 0;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:                     /* falls into the room */
                me->state.b.ready = 0;
                me->state.b.coming_in = 1;
                me->steps = 0;
                break;
            case 3:                     /* his bar fills */
                me->state.b.ready = 0;
                me->state.b.bar_fills = 1;
                me->steps = 0;
                break;
            case 4:                     /* the fight starts */
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 7:                     /* throws ice, that flies or bounces */
                me->state.b.throwing = 1;
                spawner.x = me->points[4];
                spawner.y = me->points[5];
                spawner.facing.all = me->facing.all;
                if ((unsigned char)(rand() & 1))
                    object_spawn(&spawner, OBJ_PENGUIN_ICE_BOUNCING);
                else
                    object_spawn(&spawner, OBJ_PENGUIN_ICE_FLYING);
                if (player.x > me->x)
                    me->facing.all = RIGHT;
                else
                    me->facing.all = LEFT;
                break;
            case 6:                     /* slides */
                me->state.b.ready = 0;
                me->state.b.belly_slide = 1;
                me->steps = 16;
                me->aim_x = 14;
                sound_play(SND_ARMOR_DASH);
                break;
            case 8:                     /* jumps at X */
                me->state.b.ready = 0;
                me->state.b.taking_off = 1;
                me->aim_x = (player.x - me->x) / 33;
                me->aim_y = -16;
                break;
            case 11:                    /* goes up */
                me->state.all &= ~(BIT(ready) | BIT(going_up));
                me->state.b.going_up = 1;
                break;
            case 12:                    /* comes down */
                me->state.all &= ~(BIT(ready) | BIT(coming_down));
                me->state.b.coming_down = 1;
                break;
            case 13:                    /* breathes */
                me->state.all &= ~(BIT(ready) | BIT(breathing));
                me->state.b.breathing = 1;
                me->steps = 0;
                me->timer = 0;
                sound_play(SND_PENGUIN_JUMP);
                break;
            case 9:                     /* jumps to the ring */
                me->state.all &= ~(BIT(ready) | BIT(taking_off));
                me->state.b.taking_off = 1;
                me->aim_x = (camera_x + 0xA0 - me->x) / 16;
                me->aim_y = -16;
                if (camera_x + 0xA0 < me->x)
                    me->facing.all = LEFT;
                else
                    me->facing.all = RIGHT;
                object_set_frame(me, HOST(me->frame));
                break;
            case 10:                    /* holds on to it */
                me->state.all &= ~(BIT(ready) | BIT(hanging));
                me->state.b.hanging = 1;
                break;
            case 14:                    /* the blizzard starts, the way he looks */
                me->state.b.blizzard = 1;
                penguin_wind_time = 60;
                penguin_wind_way = (me->facing.b.left) ? (-1) : (1);
                penguin_wind = 0;
                if (stage < STAGE_SIGMA_1) {
                    block_picture_copy(0, 0x29F, 1);
                    map_copy_area(camera_x, camera_y + 0xD0, 20, 13, camera_x, camera_y, 2);
                } else {
                    block_picture_copy(0, 0x245, 1);
                    map_copy_area(camera_x, camera_y + 0x100, 20, 13, camera_x, camera_y, 2);
                }
                sound_play(SND_PENGUIN_WIND);
                break;
            case 5:                     /* turns to X, chooses */
                me->state.b.unbraced = 1;
                me->weapon = 9;
                if (player.x > me->x)
                    me->facing.all = RIGHT;
                else
                    me->facing.all = LEFT;
                object_set_frame(me, HOST(me->frame));
                scratch = rand() & 0xFF;
                if ((!((unsigned char)(scratch & 3))) && (!me->state.b.blizzard)
                        && (!statues[0]->flags.in_use)
                        && (!statues[1]->flags.in_use)
                        && ((camera_x + 0xA0 - me->x < 0) ?
                                (-(camera_x + 0xA0 - me->x)) : (camera_x + 0xA0 - me->x)) < 32) {
                    me->state.b.unbraced = 0;
                    anim_call(chill_penguin_script, obj, 0x8005); /* mist and statues */
                } else if (scratch < 48)
                    anim_call(chill_penguin_script, obj, 0x8001); /* ice, four times */
                else if (scratch < 80) {
                    me->state.b.unbraced = 0;
                    me->weapon = 0; /* shots bounce off */
                    anim_call(chill_penguin_script, obj, 0x8002); /* slides */
                } else if (scratch < 96) {
                    me->state.b.unbraced = 0;
                    anim_call(chill_penguin_script, obj, 0x8003); /* jumps at X */
                } else if (scratch < 0x90 && (!me->state.b.blizzard)) {
                    me->state.b.unbraced = 0;
                    anim_call(chill_penguin_script, obj, 0x8006); /* the ring, the blizzard */
                } else {
                    anim_call(chill_penguin_script, obj, 0x8007); /* waits a moment */
                }
                break;
            }
        }
        if (me->flags.hurt && (!me->state.b.knocked) && me->count == (short)23) {
            if (me->state.b.unbraced) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(knocked)) >> 8);
                me->state.b.knocked = 1;
                me->speed_x = (me->facing.b.left) ? (4) : (-4);
                if (me->speed_y < (-4) || (!me->speed_y))
                    me->speed_y = -4;
                if (the_weapon == FIRE_WAVE) {
                    me->state.b.burning = 1;
                    sound_play(SND_PENGUIN_BURNS);
                }
            } else if (me->state.b.throwing) {
                me->state.b.knocked = 1;
                me->speed_x = (me->facing.b.left) ? (4) : (-4);
            }
        }
        if (me->state.b.blizzard) {
            if (penguin_wind_way < 0) {
                if (stage < STAGE_SIGMA_1)
                    block_picture_copy((penguin_wind_time & 2) ? (0x29B) : (0x29B + 1), 0x29F, 1);
                else
                    block_picture_copy((penguin_wind_time & 2) ? (0x241) : (0x241 + 1), 0x245, 1);
            } else if (stage < STAGE_SIGMA_1)
                block_picture_copy(((unsigned short)(penguin_wind_time & 2)) ? (0x29D) : (0x29D + 1),
                        0x29F, 1);
            else
                block_picture_copy((penguin_wind_time & 2) ? (0x243) : (0x243 + 1), 0x245, 1);
            if (((penguin_wind < 0) ? (-penguin_wind) : (penguin_wind)) < 4)
                penguin_wind += penguin_wind_way;
            if (statues[0]->flags.on_screen)
                statues[0]->speed_x += penguin_wind * 2;
            if (statues[1]->flags.on_screen)
                statues[1]->speed_x += penguin_wind * 2;
            player.state.x.pulled = 1;
            player.speed_x += penguin_wind;
            penguin_wind_time--;
            if (penguin_wind_time <= 0) {
                me->state.b.blizzard = 0;
                if (stage < STAGE_SIGMA_1) {
                    block_picture_copy(0, 0x29F, 1);
                    map_copy_area(camera_x, camera_y + 0x1A0, 20, 13, camera_x, camera_y, 2);
                } else {
                    block_picture_copy(0, 0x245, 1);
                    map_copy_area(camera_x, camera_y - 0x100, 20, 13, camera_x, camera_y, 2);
                }
            }
        }
        push_x = 0;
        push_y = 0;
        if (me->state.b.coming_in) {
            me->speed_x = 0;
            if (me->y < obj->check_top) {
                me->speed_y = 4;
                push_y = 4;
                land_hit = 0;
            } else {
                land_hit = layer_render(me, 1, 3);
            }
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[ice_set + 9]);
            if ((unsigned char)(land_hit & MET_FLOOR)) {
                me->state.all &= ~(BIT(ready) | BIT(coming_in));
                me->state.b.ready = 1;
            }
        } else if (me->state.b.bar_fills) {
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[ice_set]);
            else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[ice_set + 1]);
            else if (me->steps < (short)12)
                object_set_frame(me, &stage_frames[ice_set + 2]);
            else if (me->steps < (short)16)
                object_set_frame(me, &stage_frames[ice_set + 10]);
            else if (me->steps < (short)42)
                object_set_frame(me, &stage_frames[ice_set + 16]);
            else if (me->steps < (short)44)
                object_set_frame(me, &stage_frames[ice_set + 1]);
            else if (me->steps < (short)46)
                object_set_frame(me, &stage_frames[ice_set + 2]);
            else
                object_set_frame(me, &stage_frames[ice_set]);
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.ready = 1;
                me->state.b.bar_fills = 0;
            }
            if (me->hits > (short)32) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.breathing) {
            if (me->state.b.knocked) {
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(knocked) | BIT(burning)) >> 8);
            }
            object_set_frame(me, &stage_frames[ice_set + 11]);
            me->timer--;
            if (me->timer <= (short)0) {
                spawner.x = me->points[4];
                spawner.y = me->points[5];
                spawner.facing.all = me->facing.all;
                spawner.aim_x = 4;
                object_spawn(&spawner, OBJ_PENGUIN_BREATH);
                me->timer = 4;
                me->steps++;
            }
            if (me->steps == (short)4) {
                for (i = 0; i < 2; i++) {
                    statues[i]->type = 71;
                    statues[i]->spawn_x = me->points[4]
                            + ((me->facing.b.left) ? (-(i * 32 + 32)) : (i * 32 + 32));
                    statues[i]->spawn_y = me->points[5];
                    statues[i]->spawn_facing = me->facing.all;
                    statues[i]->flags.in_use = 1;
                }
            }
            if (me->steps == (short)12) {
                me->state.b.ready = 1;
                me->state.b.breathing = 0;
            }
        } else if (me->state.b.knocked) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (me->state.b.burning && (!((unsigned char)(me->count & 2))))
                object_set_frame(me, &stage_frames[ice_set + 15]);
            else
                object_set_frame(me, &stage_frames[ice_set + 14]);
            if ((unsigned char)(land_hit & MET_FLOOR)) {
                me->speed_x = 0;
                me->speed_y = 0;
                if ((!me->state.b.burning) || me->count <= (short)0) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(knocked) | BIT(burning)) >> 8);
                    if (me->state.b.unbraced) {
                        me->state.b.ready = 1;
                        anim_goto(chill_penguin_script, obj, 0x8000); /* chooses again */
                    }
                }
            }
        } else if (me->state.b.belly_slide) {
            me->speed_x = (me->facing.b.left) ? (-me->aim_x) : (me->aim_x);
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->steps--;
            if (me->steps <= (short)0) {
                me->aim_x--;
                if (me->aim_x <= 0) {
                    me->state.b.ready = 1;
                    me->state.b.belly_slide = 0;
                    me->weapon = 9;
                } else {
                    me->steps = 1;
                }
            }
            if ((unsigned short)(land_hit & MET_LEFT))
                me->facing.all = RIGHT;
            else if ((unsigned char)(land_hit & MET_RIGHT))
                me->facing.all = LEFT;
            object_set_frame(me, &stage_frames[ice_set + 13]);
            if (hitbox_collide(statues[0], me) != 0 && statues[0]->flags.on_screen)
                statues[0]->hits = 0;
            if (hitbox_collide(statues[1], me) != 0 && statues[1]->flags.on_screen)
                statues[1]->hits = 0;
        } else if (me->state.b.taking_off) {
            me->speed_x = 0;
            me->speed_y = 0;
            push_x = me->aim_x;
            push_y = me->aim_y;
            layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[ice_set + 3]);
            me->state.b.ready = 1;
            me->state.b.taking_off = 0;
        } else if (me->state.b.going_up) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (me->speed_y >= 0) {
                me->state.b.ready = 1;
                me->state.b.going_up = 0;
                object_set_frame(me, &stage_frames[ice_set + 5]);
            } else {
                object_set_frame(me, (me->speed_y <= (-8)) ? (&stage_frames[ice_set + 4])
                        : (&stage_frames[ice_set + 5]));
            }
        } else if (me->state.b.coming_down) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.b.ready = 1;
                me->state.b.coming_down = 0;
                object_set_frame(me, &stage_frames[ice_set]);
            } else {
                object_set_frame(me, &stage_frames[ice_set + 9]);
            }
        } else if (me->state.b.hanging) {
            if (me->facing.b.left)
                me->x = ring->points[4] + (*((int *)(((char *)stage_frames) + 32 + (ice_set + 6) * 88)));
            else
                me->x = ring->points[4] - (*((int *)(((char *)stage_frames) + 32 + (ice_set + 6) * 88)));
            me->y = ring->points[5] - (*((int *)(((char *)stage_frames) + 36 + (ice_set + 6) * 88)));
            object_set_frame(me, &stage_frames[ice_set + 6]);
            me->state.b.ready = 1;
            me->state.b.hanging = 0;
            me->speed_x = 0;
            me->speed_y = 0;
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        if (!me->state.b.burning)
            object_flash(me);
        if (!me->state.b.breathing)
            object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        ring->flags.drawn = 0;
        if (me->state.b.blizzard) {
            me->state.b.blizzard = 0;
            if (stage < STAGE_SIGMA_1)
                block_picture_copy(0, 0x29F, 1);
            else
                block_picture_copy(0, 0x245, 1);
        }
        if (statues[0]->flags.on_screen)
            statues[0]->hits = 0;
        if (statues[1]->flags.on_screen)
            statues[1]->hits = 0;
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
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&obj[n]) = 0;
            obj[n].state.all = 0;
        }
        if (stage > STAGE_STING_CHAMELEON) {
            *((int *)INTO((stage_scroll + 28))) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            gate->flags.spent = 1;
            sprites_loaded = GAME(stage_load_boss[stage]);
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_CHILL_PENGUIN);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
