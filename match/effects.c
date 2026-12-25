/* The objects others spawn: explosions, debris, the marks of shots, items. Each routine is its
 * type's (object_init_table): called once to start it and then every frame, until it clears its
 * flags. Matching the original byte for byte, but for object_50_capsule_light_end and
 * object_5A_slimer_foam (two registers swapped). */
#include <stdlib.h>
#include "mmx.h"

extern struct object objects[32];
extern struct object player_shots[5];
extern void (*object_init_table[])(struct object *obj);     /* each type's routine */
extern int probe_w, probe_dx, probe_h, probe_dy;
extern int game_flags;                  /* G_ in names.h */
extern int frame_count;
/* where these start in stage_frames: each belongs to one or two kinds of enemy */
extern int debris_set, effect_set, crusher_set, block_set, shot_set, arrow_set, star_set,
           grenade_set, puff_set, bolt_set, ring_set, hold_set, aimed_set, seeker_set, burst_set,
           drip_set, capsule_set, hop_set, rock_set, wave_set, gun_set, fuse_set, wisp_set,
           missile_set, drop_set, rise_set, wheel_set, leaf_set, flare_set, ice_set, blob_set, ember_set,
           ball_set, rise2_set, disc_set, dust_set, pillar_set, egg_set, foam_set, net_set,
           crawler_set, spit_set, flash_set, flame_set, beam_set, spike_set;
extern int enemy_count;
extern int stage;
extern int belt_left;                   /* the belt under a fight runs left */
extern struct { int left, right; } oil[4];          /* the floor each type 0x41 covers */
extern int oil_count, arena_left, arena_right;
extern volatile unsigned char keys_held; /* 3: left, right */
extern int blob_frames[4], ball_frames[5], bubble_frames[4];
extern struct { int dx, dy; } aim_directions[16];
extern unsigned short missile_frames[2][16];        /* by the way it faces, and its direction */
extern int zigzag_frames[8];
extern short land_hit;                  /* what layer_render said of an object that lands */
extern int block_patterns[3][4][4];     /* type 0xF's blocks: 0 none, else a frame + 1 */
extern int player_energy_max;
extern int stores_count, stores[];      /* X's energy stores (14 units each) */
extern int weapon_energy[9];
extern int lives;
extern short hitbox_collide(struct object *a, struct object *b);
extern short object_hurt_player(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern int object_aim_dir(struct object *obj, int x, int y);
extern void object_step(struct object *obj);
extern short layer_render(struct object *obj, int layer, int flags);
extern int sprite_list_0(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern int sprite_list_2(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern int sprite_list_3(int camera_x, int camera_y, struct object *obj, struct frame *frame);

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* a flags word written whole */
#define FLAGS(o) (*(unsigned short *)&(o)->flags)

/* run every object in use; when the screen goes dark, free them all */
void objects_restart(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        if (AS_INT(game_flags) & (G_HELD | G_CAMERA_JUMPS))
            FLAGS(&objects[i]) = 0;
        else if (objects[i].flags.in_use) {
            probe_w = 6;
            probe_dx = -16;
            probe_h = 3;
            probe_dy = -3;
            push_x = 0;
            push_y = 0;
            object_init_table[objects[i].type](&objects[i]);
        }
    }
}

/* start an object of a type where another is, facing and aimed as it is; none if all are in use */
void object_spawn(struct object *from, int type)
{
    long i;

    if (!(game_flags & G_HELD)) {
        for (i = 0; i < COUNT(objects); i++)
            if (!objects[i].flags.in_use) {
                objects[i].type = type;
                objects[i].facing = from->facing;
                objects[i].x = from->x;
                objects[i].y = from->y;
                objects[i].frame = from->frame;
                objects[i].aim_x = from->aim_x;
                objects[i].aim_y = from->aim_y;
                objects[i].speed_x = 0;
                objects[i].speed_y = 0;
                objects[i].state = 0;
                FLAGS(&objects[i]) = 0;
                objects[i].hits = 0;
                objects[i].damage = 0;
                objects[i].status.all = 0;
                object_init_table[type](&objects[i]);
                break;
            }
    }
}

/* into a sprite list, by priority; off the screen it is over */
void object_draw(struct object *obj, unsigned short priority)
{
    switch (priority) {
    case 0:
        if (!(short)sprite_list_0(camera_x, camera_y, obj, obj->frame))
            FLAGS(obj) = 0;
        break;
    case 1:
        if (!(short)sprite_list_1(camera_x, camera_y, obj, obj->frame))
            FLAGS(obj) = 0;
        break;
    case 2:
        if (!(short)sprite_list_2(camera_x, camera_y, obj, obj->frame))
            FLAGS(obj) = 0;
        break;
    case 3:
        if (!(short)sprite_list_3(camera_x, camera_y, obj, obj->frame))
            FLAGS(obj) = 0;
        break;
    }
}

/* an explosion */
void object_00_explosion(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0;
        obj->steps = 0;
        obj->facing.all = RIGHT;
        object_set_frame(obj, &fx_frames[FX_EXPLOSION]);
        sound_play(SND_EXPLOSION);
    } else {
        object_set_frame(obj, &fx_frames[(obj->steps >> 1) + FX_EXPLOSION]);
        obj->steps++;
        if (obj->steps >= (short)12)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 3);
}

/* thrown debris: it falls, slowing down sideways */
#define FALL(obj) \
    obj->speed_y++; \
    if (obj->speed_x > 0) \
        obj->speed_x--; \
    else if (obj->speed_x < 0) \
        obj->speed_x++; \
    obj->x += obj->speed_x; \
    obj->y += obj->speed_y

/* debris in its spawner's frame */
void object_01_debris(struct object *obj)
{
    push_x = 0;
    push_y = 0;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 1;
        obj->speed_x = obj->aim_x;
        obj->speed_y = obj->aim_y;
    } else {
        FALL(obj);
    }
    object_set_frame(obj, obj->frame);
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* debris, turning over in five frames */
void object_02_debris_turning(struct object *obj)
{
    push_x = 0;
    push_y = 0;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 2;
        obj->steps = 0;
        obj->speed_x = obj->aim_x;
        obj->speed_y = obj->aim_y;
        object_set_frame(obj, obj->frame);
    } else {
        obj->steps++;
        if (obj->steps > (short)4)
            obj->steps = 0;
        FALL(obj);
        obj->frame = &stage_frames[debris_set + 31 + obj->steps];
        object_set_frame(obj, obj->frame);
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* debris, two frames */
void object_03_debris_flickering(struct object *obj)
{
    push_x = 0;
    push_y = 0;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 3;
        obj->steps = 0;
        obj->speed_x = obj->aim_x;
        obj->speed_y = obj->aim_y;
    } else {
        obj->frame = &stage_frames[debris_set + 9 + (obj->steps & 1)];
        obj->steps ^= 1;
        FALL(obj);
    }
    object_set_frame(obj, obj->frame);
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* smoke, drifting by its aim two frames in four */
void object_04_smoke(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 4;
        obj->steps = 0;
        object_set_frame(obj, &x_frames[XF_SMOKE]);
    } else {
        if (AS_INT(obj->steps) & 2) {
            obj->x += obj->aim_x;
            obj->y += obj->aim_y;
        }
        object_set_frame(obj, &x_frames[(obj->steps >> 2) + XF_SMOKE]);
        obj->steps++;
        if (obj->steps >= (short)24)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 3);
}

/* a torpedo's trail */
void object_2E_torpedo_trail(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x2E;
        obj->steps = 0;
        object_set_frame(obj, &x_frames[XF_TRAIL]);
    } else {
        if (AS_INT(obj->steps) & 1) {
            obj->x += obj->aim_x;
            obj->y += obj->aim_y;
        }
        object_set_frame(obj, &x_frames[(obj->steps >> 1) + XF_TRAIL]);
        obj->steps++;
        if (obj->steps >= (short)8)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* the splash where X meets water, and bubbles (type 0x4D) at his feet for 24 frames while he
 * stands in it */
void object_4C_splash(struct object *obj)
{
    long i, n;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x4C;
        obj->steps = 1;
        obj->timer = 0;
        object_set_frame(obj, &x_frames[XF_SPLASH]);
        sound_play(SND_SPLASH);
        return;
    }
    if (obj->steps < (short)14) {
        object_set_frame(obj, &x_frames[(obj->steps >> 1) + XF_SPLASH]);
        sprite_list_2(camera_x, camera_y, obj, obj->frame);
        obj->steps++;
    }
    obj->timer++;
    if (obj->timer < (short)24 && AS_INT(player.status) & X_OFF_GROUND) {
        if (!(frame_count & 1) && map_attr_at(player.x, player.bottom - 1, 1).b.water) {
            n = (rand() & 1) + 1;
            for (i = 0; i < n; i++) {
                spawner.x = player.x + ((rand() & 0xF) - 8);
                spawner.y = player.bottom - 1;
                if (rand() & 1)
                    spawner.facing.all = LEFT;
                else
                    spawner.facing.all = RIGHT;
                object_spawn(&spawner, OBJ_BUBBLE);
            }
        }
    } else if (obj->steps >= (short)14)
        FLAGS(obj) = 0;
}

/* a bubble: up a pixel a frame, wavering, till it leaves the water */
void object_4D_bubble(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x4D;
        if (obj->facing.b.left)
            object_set_frame(obj, &x_frames[XF_BUBBLE]);
        else
            object_set_frame(obj, &x_frames[XF_BUBBLE + 1]);
        obj->steps = 0;
    } else {
        obj->steps++;
        if (AS_INT(obj->steps) & 2)
            obj->x++;
        else
            obj->x--;
        obj->y--;
        object_set_frame(obj, obj->frame);
    }
    if (map_attr_at(obj->x, obj->y, 1).b.water)
        object_draw(obj, 2);
    else
        FLAGS(obj) = 0;
}

/* eight frames at X's place */
void object_52_x_sparkle(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x52;
        obj->x = player.x;
        obj->y = player.y;
        obj->facing = player.facing;
        object_set_frame(obj, &x_frames[XF_SPARKLE]);
        obj->steps = 0;
        sound_play(SND_CHOSEN);
    } else {
        object_set_frame(obj, &x_frames[(obj->steps >> 1) + XF_SPARKLE]);
        obj->steps++;
        if (obj->steps > (short)7)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* the marks of X's shots go when he changes weapon: their frames are the weapon's */

/* the buster */
void object_2F_buster_mark(struct object *obj)
{
    if (weapon != BUSTER) {
        FLAGS(obj) = 0;
        return;
    }
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x2F;
        obj->steps = 0;
        object_set_frame(obj, &fx_frames[FX_SHOT_MARK]);
    } else {
        obj->steps++;
        if (obj->steps < (short)4)
            object_set_frame(obj, &fx_frames[FX_SHOT_MARK]);
        else if (obj->steps < (short)6)
            object_set_frame(obj, &fx_frames[FX_SHOT_MARK + 1]);
        else if (obj->steps < (short)8)
            object_set_frame(obj, &fx_frames[FX_SHOT_MARK + 2]);
        else
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* a flame going out */
void object_45_fire_wave_end(struct object *obj)
{
    if (weapon != FIRE_WAVE) {
        FLAGS(obj) = 0;
        return;
    }
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x45;
        obj->steps = 0;
        object_set_frame(obj, &fx_frames[FX_FIRE_WAVE_END]);
    } else {
        object_set_frame(obj, &fx_frames[obj->steps + FX_FIRE_WAVE_END]);
        obj->steps++;
        if (obj->steps > (short)3)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* mist off the shotgun ice: up, slower each time */
void object_46_shotgun_ice_mist(struct object *obj)
{
    if (weapon != SHOTGUN_ICE) {
        FLAGS(obj) = 0;
        return;
    }
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x46;
        obj->speed_y = -2;
        obj->steps = 0;
        object_set_frame(obj, &fx_frames[FX_ICE_MIST]);
    } else {
        object_set_frame(obj, &fx_frames[((obj->steps & 0xF) >> 2) + FX_ICE_MIST]);
        if (!(AS_INT(obj->steps) & 3)) {
            obj->y += obj->speed_y;
            obj->speed_y++;
        }
        obj->steps++;
        if (obj->steps > (short)31)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* a chip of the ice sled (type 0x47, or 0x48: the other shape), thrown */
void object_47_ice_sled_chip(struct object *obj)
{
    if (weapon != SHOTGUN_ICE) {
        FLAGS(obj) = 0;
        return;
    }
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        if (obj->type == 0x47)
            object_set_frame(obj, &fx_frames[FX_ICE_SLED_CHIP]);
        else
            object_set_frame(obj, &fx_frames[FX_ICE_SLED_CHIP + 1]);
        obj->type = 0x47;
    } else {
        object_set_frame(obj, obj->frame);
        obj->steps++;
        if (!(AS_INT(obj->steps) & 1))
            obj->aim_y++;
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* the crusher's dust, 8 frames */
void object_05_crusher_dust(struct object *obj)
{
    long first;

    first = crusher_set + 14;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 5;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps >> 1)]);
        obj->steps++;
        if (obj->steps > (short)7)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* one of the stage's own, 8 frames */
void object_06_missile_trail(struct object *obj)
{
    long first;

    first = effect_set + 10;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 6;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps >> 1)]);
        obj->steps++;
        if (obj->steps >= (short)8)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* another, 4 frames */
void object_07_piece_landing(struct object *obj)
{
    long first;

    first = effect_set + 15;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 7;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + obj->steps]);
        obj->steps++;
        if (obj->steps >= (short)4)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a shot stopped */
void object_08_shot_stopped(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 8;
        obj->steps = 0;
        object_set_frame(obj, &fx_frames[FX_SHOT_STOPPED]);
    } else {
        object_set_frame(obj, &fx_frames[obj->steps + FX_SHOT_STOPPED]);
        obj->steps++;
        if (obj->steps > (short)2)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* a charged shot stopped */
void object_49_charged_shot_stopped(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x49;
        obj->steps = 0;
        object_set_frame(obj, &fx_frames[FX_CHARGE_STOPPED]);
    } else {
        object_set_frame(obj, &fx_frames[obj->steps + FX_CHARGE_STOPPED]);
        obj->steps++;
        if (obj->steps > (short)4)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* the second charge's mark */
void object_4A_charge_2_mark(struct object *obj)
{
    if (weapon != BUSTER) {
        FLAGS(obj) = 0;
        return;
    }
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x4A;
        obj->steps = 0;
        object_set_frame(obj, &fx_frames[FX_CHARGE_2_MARK]);
    } else {
        object_set_frame(obj, &fx_frames[obj->steps + FX_CHARGE_2_MARK]);
        obj->steps++;
        if (obj->steps > (short)4)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* the third charge's mark */
void object_4B_charge_3_mark(struct object *obj)
{
    if (weapon != BUSTER) {
        FLAGS(obj) = 0;
        return;
    }
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x4B;
        obj->steps = 0;
        object_set_frame(obj, &fx_frames[FX_CHARGE_3_MARK]);
    } else {
        object_set_frame(obj, &fx_frames[obj->steps + FX_CHARGE_3_MARK]);
        obj->steps++;
        if (obj->steps > (short)2)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* the kinds of item: what they give (bits of state) and how much, and a script of frames */
struct item_kind {
    unsigned short gives;               /* 2: X's energy, 4: the weapon's, 8: a life */
    short amount;
    struct {
        struct frame *frame;
        unsigned short does;            /* 5: go on by the way; 0x10: back from here; 0x20: on */
        char _6[12];
    } steps[10];
};
extern struct item_kind item_kinds[5];

/* an item an enemy dropped (types 9-0xD): it falls, lies there for 200 frames (the last 40
 * blinking), and gives a unit a frame once taken (state 1). timer is its kind, steps its place in
 * the script and aim_x the way it goes there. */
void item_update(struct object *obj)
{
    long i;
    short step;

    probe_w = 3;
    push_x = 0;
    push_y = 0;
    if (!obj->flags.on_screen) {
        short kind, does;
        struct frame *frame;

        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->count = 200;
        obj->timer = obj->type - 9;
        obj->steps = 0;
        obj->speed_y = -5;
        obj->aim_x = 1;
        obj->anim_step = 0;
        kind = obj->timer;
        step = obj->steps;
        frame = item_kinds[kind].steps[step].frame;
        does = item_kinds[kind].steps[step].does;
        object_set_frame(obj, frame);
        if ((short)(does & 0x20))
            obj->aim_x = 1;
        if ((short)(does & 0x10))
            obj->aim_x = -1;
        if ((short)(does & 5))
            obj->steps += obj->aim_x;
        sprite_list_2(camera_x, camera_y, obj, obj->frame);
    } else if (!(AS_INT(obj->state) & 1)) {
        short taken, kind, does, hit;
        struct frame *frame;

        layer_render(obj, 1, 3);
        obj->x += push_x;
        obj->y += push_y;
        kind = obj->timer;
        step = obj->steps;
        frame = item_kinds[kind].steps[step].frame;
        does = item_kinds[kind].steps[step].does;
        object_set_frame(obj, frame);
        taken = 0;
        if (hitbox_collide(&player, obj))
            taken = 1;
        else if (weapon == BOOMERANG_CUTTER) {
            for (hit = 0, i = 0; i < 3; i++)
                if (player_shots[i].flags.on_screen
                    && (hit = hitbox_collide(&player_shots[i], obj))) {
                    obj->x = player_shots[i].x;
                    obj->y = player_shots[i].y;
                    object_set_frame(obj, frame);
                    break;
                }
        }
        if (obj->count >= (short)40 || AS_INT(obj->count) & 2)
            sprite_list_2(camera_x, camera_y, obj, obj->frame);
        if ((short)(does & 0x20))
            obj->aim_x = 1;
        if ((short)(does & 0x10))
            obj->aim_x = -1;
        if ((short)(does & 5))
            obj->steps += obj->aim_x;
        if (taken) {
            obj->state |= 1;
            obj->state |= item_kinds[kind].gives;
            obj->count = item_kinds[kind].amount;
            sound_play(SND_ENERGY);
        } else if (obj->count-- <= (short)0)
            FLAGS(obj) = 0;
    } else if (obj->count > (short)0 && player.hits > (short)0) {
        if (AS_INT(obj->state) & 2) {
            if (player.hits < player_energy_max) {
                player.hits++;
                if (player.hits == player_energy_max)
                    FLAGS(obj) = 0;
                sound_play(SND_ENERGY);
            } else {
                for (i = 0; i < stores_count; i++)
                    if (stores[i] < 14) {
                        stores[i]++;
                        if (stores[i] == 14) {
                            sound_play(SND_TANK_FULL);
                            FLAGS(obj) = 0;
                        } else
                            sound_play(SND_TANK_FILLS);
                        break;
                    }
                if (obj->count < (short)6)
                    FLAGS(obj) = 0;
            }
        } else if (AS_INT(obj->state) & 4) {
            if (weapon_energy[weapon] < 28) {
                weapon_energy[weapon]++;
                sound_play(SND_ENERGY);
            } else {
                for (i = 1; i < COUNT(weapon_energy); i++)
                    if (weapon_energy[i] < 28) {
                        weapon_energy[i]++;
                        sound_play(SND_ENERGY);
                        break;
                    }
            }
        } else if (AS_INT(obj->state) & 8) {
            if (lives < 10)
                lives++;
            sound_play(SND_EXTRA_LIFE);
        }
        obj->count--;
    } else
        FLAGS(obj) = 0;
}

/* another of the stage's own, 10 frames */
void object_0E_ride_armor_dust(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 14;
        obj->steps = 0;
    }
    object_set_frame(obj, &stage_frames[block_set + 16 + (obj->steps >> 1)]);
    obj->steps++;
    if (obj->steps > (short)9)
        FLAGS(obj) = 0;
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a block of 4 by 4 pieces round X, three patterns in turn, till he is let go (state 1) */
void object_0F_stun_field(struct object *obj)
{
    struct object piece;
    long n, row, column;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
    } else if (!(AS_INT(player.state) & X_LET_GO)) {
        piece.y = player.y - 8;
        piece.facing.all = RIGHT;
        for (row = 0; row < 4; row++) {
            piece.x = player.x - 12;
            for (column = 0; column < 4; column++) {
                n = block_patterns[obj->steps][row][column];
                if (column < 2)
                    piece.facing.all = RIGHT;
                else
                    piece.facing.all = LEFT;
                if (n) {
                    object_set_frame(&piece, &stage_frames[block_set + 9 + (n - 1)]);
                    sprite_list_2(camera_x, camera_y, &piece, piece.frame);
                }
                piece.x += 8;
            }
            piece.y += 6;
        }
        obj->steps++;
        if (obj->steps > (short)2)
            obj->steps = 0;
    } else {
        FLAGS(obj) = 0;
        player.state &= ~X_LET_GO;
    }
}

/* a shot flying left, with a trail (type 0x1E) */
void object_10_gun_volt_shell(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->hits = 1;
        obj->weapon = 0;
        obj->damage = 2;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[shot_set + 17]);
        sound_play(SND_ROCKET);
    } else {
        if ((short)(obj->timer++ & 1))
            object_spawn(obj, OBJ_GUN_VOLT_TRAIL);
        obj->x -= 6;
        object_set_frame(obj, &stage_frames[shot_set + 17]);
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* a shot stopped, 8 frames */
void object_1D_gun_volt_flash(struct object *obj)
{
    long first;

    first = shot_set + 13;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->timer >> 1)]);
        obj->timer++;
        if (obj->timer > (short)7)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a shot's trail, 8 frames */
void object_1E_gun_volt_trail(struct object *obj)
{
    long first;

    first = shot_set + 18;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->timer >> 1)]);
        obj->timer++;
        if (obj->timer > (short)7)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a shot that comes down at a slant, then runs along the floor (state 1) */
void object_11_gun_volt_floor_shot(struct object *obj)
{
    short hit;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->damage = 2;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[shot_set + 22]);
        sound_play(SND_FLOOR_SHOT);
    } else {
        probe_h = 6;
        probe_dy = -6;
        if (AS_INT(obj->state) & 1) {
            push_x = -6;
            push_y = 0;
        } else {
            push_x = -4;
            push_y = 4;
            land_hit = hit = layer_render(obj, 1, 3);
            if ((short)(hit & MET_FLOOR))
                obj->state |= 1;
        }
        obj->x += push_x;
        obj->y += push_y;
        object_set_frame(obj, &stage_frames[shot_set + 22 + obj->steps++]);
        if (obj->steps > (short)2)
            obj->steps = 0;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* a shot flying left, flapping */
void object_12_ground_spark_shot(struct object *obj)
{
    struct frame *frame;

    frame = &stage_frames[arrow_set];
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, frame);
        obj->damage = 1;
        obj->steps = 0;
    } else {
        obj->x -= 8;
        if (obj->steps < (short)2)
            object_set_frame(obj, frame);
        else if (obj->steps < (short)4 || obj->steps > (short)5)
            object_set_frame(obj, &stage_frames[arrow_set + 1]);
        else
            object_set_frame(obj, &stage_frames[arrow_set + 2]);
        obj->steps++;
        if (obj->steps > (short)7)
            obj->steps = 0;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 0);
    }
}

/* a shot flying by its aim; it bursts on X (state 1) */
void object_13_turn_cannon_shot(struct object *obj)
{
    long first;
    struct frame *frame;

    first = star_set + 8;
    frame = &stage_frames[first];
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 1;
        obj->state = 0;
        object_set_frame(obj, frame);
    } else if (!(AS_INT(obj->state) & 1)) {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_set_frame(obj, frame);
        if (object_hurt_player(obj)) {
            obj->state |= 1;
            obj->steps = 0;
        }
    } else {
        object_set_frame(obj, &stage_frames[first + ((obj->steps++ >> 1) + 1)]);
        if (obj->steps > (short)3)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a grenade, thrown at X in 11 frames: it arcs, slows, and bursts (type 0x1F) on the floor or
 * on him */
void object_14_tortoise_grenade(struct object *obj)
{
    long first;
    unsigned short sum;

    probe_h = 32;
    probe_dy = -32;
    probe_w = 32;
    probe_dx = -32;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        obj->weapon = 3;
        obj->hits = 2;
        obj->damage = 4;
        object_set_frame(obj, &stage_frames[grenade_set + 8]);
        if (player.x < obj->x)
            obj->dir_x = -1;
        else if (player.x > obj->x)
            obj->dir_x = 1;
        else
            obj->dir_x = 0;
        if (obj->dir_x) {
            sum = ABS(player.x - obj->x) % 11;
            sum <<= 8;
            sum /= ABS(player.x - obj->x);
            obj->step_x = sum;
        } else
            obj->step_x = 0;
        obj->frac_x = 0;
        push_x = (player.x - obj->x) / 11;
        push_y = -11;
        layer_render(obj, 1, 1);
        obj->x += push_x;
        obj->y += push_y;
        object_set_frame(obj, &stage_frames[grenade_set + 8]);
        sound_play(SND_GRENADE_BOUNCE);
    } else {
        if (obj->speed_y >= 0) {
            if (obj->speed_x < 0) {
                obj->speed_x += 16;
                if (obj->speed_x > 0)
                    obj->speed_x = 0;
            } else if (obj->speed_x > 0) {
                obj->speed_x -= 16;
                if (obj->speed_x < 0)
                    obj->speed_x = 0;
            }
            probe_w = 2;
        }
        land_hit = layer_render(obj, 1, 1);
        obj->x += push_x;
        obj->y += push_y;
        if (obj->speed_x != 0) {
            sum = obj->frac_x + obj->step_x;
            obj->frac_x = sum;
            if ((unsigned short)(sum & 0xFF00))
                obj->x += obj->dir_x;
        }
        first = grenade_set + 8;
        if (obj->speed_y < 0)
            object_set_frame(obj, &stage_frames[first]);
        else if (obj->steps < (short)7)
            object_set_frame(obj, &stage_frames[first + (obj->steps++ >> 2)]);
        else
            object_set_frame(obj, &stage_frames[grenade_set + 10]);
        if (AS_INT(land_hit) & MET_FLOOR || object_hurt_player(obj)) {
            FLAGS(obj) = 0;
            obj->aim_x = obj->damage;
            object_spawn(obj, OBJ_GRENADE_EXPLOSION);
        }
    }
    if (object_despawn_off(obj, 0))
        FLAGS(obj) = 0;
    if (obj->flags.on_screen)
        sprite_list_1(camera_x, camera_y, obj, obj->frame);
}

/* 16 frames of the grenade thrower's */
void object_15_tortoise_smoke(struct object *obj)
{
    long first;

    first = grenade_set + 11;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps++ >> 2)]);
        if (obj->steps > (short)15)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* 16 frames */
void object_16_hotarion_trail(struct object *obj)
{
    long first;

    first = puff_set + 1;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps++ >> 2)]);
        if (obj->steps > (short)15)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a bolt flying the way it faces */
void object_17_ray_bit_bolt(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 1;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[bolt_set + 5]);
        sound_play(SND_ENEMY_SHOT);
    } else {
        obj->x += obj->facing.b.left ? -8 : 8;
        object_set_frame(obj, &stage_frames[bolt_set + 5 + (obj->timer >> 2)]);
        obj->timer++;
        if (obj->timer > (short)15)
            obj->timer = 8;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* 24 frames */
void object_18_batton_ring(struct object *obj)
{
    long first;

    first = ring_set + 9;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->timer >> 3)]);
        obj->timer++;
        if (obj->timer > (short)23)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* one picture, held 16 frames */
void object_19_snowball_mark(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[hold_set + 12]);
    } else {
        obj->timer++;
        if (obj->timer > (short)15)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* thrown, in its spawner's frame, falling 8 a frame at most */
void object_1A_snowball_piece(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN | F_ONCE_SEEN;
        obj->timer = 0;
        obj->speed_y = obj->aim_y;
    } else {
        obj->x += obj->aim_x;
        obj->speed_y++;
        if (obj->speed_y > 8)
            obj->speed_y = 8;
        obj->y += obj->speed_y;
        object_set_frame(obj, obj->frame);
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a shot at X; when he is more above or below than beside, at 45 degrees */
void object_1B_snow_shooter_shot(struct object *obj)
{
    long x, y;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 2;
        obj->timer = 0;
        if (abs(player.x - obj->x) < abs(player.y - obj->y)) {
            x = player.x < obj->x ? -8 : 8;
            y = player.y < obj->y ? -8 : 8;
            x += obj->x;
            y += obj->y;
        } else {
            x = player.x;
            y = player.y;
        }
        object_aim_at(obj, x, y, 8);
        sound_play(SND_ENEMY_SHOT);
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_step(obj);
    }
    object_set_frame(obj, &stage_frames[aimed_set + 12]);
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* that shot stopped, 6 frames */
void object_1C_snow_shooter_puff(struct object *obj)
{
    long first;

    first = aimed_set + 13;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->timer >> 1)]);
        obj->timer++;
        if (obj->timer > (short)5)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* an explosion that hurts X, by its spawner's aim_x; it calls itself type 0 */
void object_1F_grenade_explosion(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0;
        obj->steps = 0;
        obj->facing.all = RIGHT;
        obj->damage = obj->aim_x;
        object_set_frame(obj, &fx_frames[FX_EXPLOSION]);
        sound_play(SND_EXPLOSION);
    } else {
        object_set_frame(obj, &fx_frames[(obj->steps >> 1) + FX_EXPLOSION]);
        obj->steps++;
        if (obj->steps >= (short)12)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

/* a shot at X that X can shoot down: level if he is no higher than it, no steeper than 2 along
 * for 1 up if he is above */
void object_20_metall_shot(struct object *obj)
{
    long x, y;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->weapon = 0x13;
        obj->hits = 1;
        obj->damage = 1;
        if (player.y >= obj->y) {
            x = player.x;
            y = obj->y;
        } else if (abs(player.x - obj->x) < abs(player.y - obj->y) * 2) {
            x = player.x < obj->x ? -4 : 4;
            y = player.y < obj->y ? -2 : 2;
            x += obj->x;
            y += obj->y;
        } else {
            x = player.x;
            y = player.y;
        }
        object_aim_at(obj, x, y, 4);
    } else if (obj->hits > (short)0) {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_step(obj);
    } else
        FLAGS(obj) = 0;
    object_set_frame(obj, &stage_frames[seeker_set + 7]);
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* 4 frames */
void object_21_gulpfer_burst_1(struct object *obj)
{
    long first;

    first = burst_set + 15;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps++ >> 1)]);
        if (obj->steps > (short)3)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a burst, 6 frames */
void object_22_gulpfer_burst_2(struct object *obj)
{
    long first;

    first = burst_set + 12;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
        sound_play(SND_EXPLOSION);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps++ >> 1)]);
        if (obj->steps > (short)5)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a drop falling 8 pixels a frame, 6 frames */
void object_23_capsule_drop(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[drip_set + 30]);
    } else {
        obj->y += 8;
        object_set_frame(obj, obj->frame);
        obj->steps++;
        if (obj->steps > (short)5)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* another, 6 a frame, two pictures */
void object_24_capsule_drop_2(struct object *obj)
{
    long first;

    first = drip_set + 26;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + ((obj->steps >> 1) & 1)]);
        obj->y += 6;
        object_set_frame(obj, obj->frame);
        obj->steps++;
        if (obj->steps > (short)9)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* at X's place in stages 2, 5 and 8 (and another set for the rest), 14 frames; at their end he
 * shows again */
void object_4F_capsule_light(struct object *obj)
{
    long second, third;

    second = capsule_set + 9;
    third = capsule_set + 27;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->x = player.x;
        obj->y = player.y;
        obj->facing = player.facing;
        obj->steps = 0;
        switch (stage) {
        case STAGE_STORM_EAGLE:
            obj->frame = &stage_frames[capsule_set];
            break;
        case STAGE_CHILL_PENGUIN:
            obj->frame = &stage_frames[second];
            break;
        case STAGE_STING_CHAMELEON:
            obj->frame = &stage_frames[third];
            break;
        default:
            obj->frame = &stage_frames[capsule_set + 18];
            break;
        }
        object_set_frame(obj, obj->frame);
    } else {
        switch (stage) {
        case STAGE_STORM_EAGLE:
            obj->frame = &stage_frames[(obj->steps >> 1) + capsule_set];
            break;
        case STAGE_CHILL_PENGUIN:
            obj->frame = &stage_frames[(obj->steps >> 1) + second];
            break;
        case STAGE_STING_CHAMELEON:
            obj->frame = &stage_frames[(obj->steps >> 1) + third];
            break;
        default:
            obj->frame = &stage_frames[capsule_set + 18 + (obj->steps >> 1)];
            break;
        }
        object_set_frame(obj, obj->frame);
        obj->steps++;
        if (obj->steps > (short)13) {
            FLAGS(obj) = 0;
            object_set_frame(&player, x_frames);
        }
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* the same, 6 frames */
void object_50_capsule_light_end(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->x = player.x;
        obj->y = player.y;
        obj->facing = player.facing;
        obj->steps = 0;
        switch (stage) {
        case STAGE_STORM_EAGLE:
            obj->frame = &stage_frames[capsule_set + 7];
            break;
        case STAGE_CHILL_PENGUIN:
            obj->frame = &stage_frames[capsule_set + 16];
            break;
        case STAGE_STING_CHAMELEON:
            obj->frame = &stage_frames[capsule_set + 34];
            break;
        default:
            obj->frame = &stage_frames[capsule_set + 25];
            break;
        }
        object_set_frame(obj, obj->frame);
    } else {
        switch (stage) {
        case STAGE_STORM_EAGLE:
            if (obj->steps < (short)2)
                obj->frame = &stage_frames[capsule_set + 7];
            else if (obj->steps < (short)4)
                obj->frame = &stage_frames[capsule_set + 6];
            else
                obj->frame = &stage_frames[capsule_set + 8];
            break;
        case STAGE_CHILL_PENGUIN:
            if (obj->steps < (short)2)
                obj->frame = &stage_frames[capsule_set + 16];
            else if (obj->steps < (short)4)
                obj->frame = &stage_frames[capsule_set + 15];
            else
                obj->frame = &stage_frames[capsule_set + 17];
            break;
        case STAGE_STING_CHAMELEON:
            if (obj->steps < (short)2)
                obj->frame = &stage_frames[capsule_set + 34];
            else if (obj->steps < (short)4)
                obj->frame = &stage_frames[capsule_set + 33];
            else
                obj->frame = &stage_frames[capsule_set + 35];
            break;
        default:
            if (obj->steps < (short)2)
                obj->frame = &stage_frames[capsule_set + 25];
            else if (obj->steps < (short)4)
                obj->frame = &stage_frames[capsule_set + 24];
            else
                obj->frame = &stage_frames[capsule_set + 26];
            break;
        }
        object_set_frame(obj, obj->frame);
        obj->steps++;
        if (obj->steps > (short)5)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* two pictures that fall 12 a frame for 6 frames, turning about each frame, then stay for 2 */
void object_51_capsule_beam(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        sound_play(SND_CAPSULE_BEAM);
    } else {
        if (obj->steps < (short)6)
            obj->y += 12;
        obj->facing.all ^= LEFT;
        obj->steps++;
        if (obj->steps > (short)7)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        sprite_list_2(camera_x, camera_y, obj, &stage_frames[drip_set + 31]);
        sprite_list_2(camera_x, camera_y, obj, &stage_frames[drip_set + 32]);
    }
}

/* thrown up; on the way down it sways, 4 pixels aside every third frame; gone on the floor */
void object_25_planty_seedling(struct object *obj)
{
    long n;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->speed_x = 0;
        obj->speed_y = obj->aim_y;
        obj->steps = 0;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[hop_set + 11]);
    } else {
        probe_w = 1;
        land_hit = layer_render(obj, 1, 3);
        obj->x += push_x;
        obj->y += push_y;
        if (push_y >= 0) {
            obj->steps++;
            if (obj->steps > (short)2) {
                obj->steps = 0;
                obj->timer++;
                if (obj->timer > (short)3)
                    obj->timer = 0;
                if (obj->timer == (short)0) {
                    n = 0;
                    obj->x -= 4;
                    obj->y += 2;
                } else if (obj->timer == (short)1) {
                    n = 1;
                    obj->x -= 4;
                    obj->y -= 2;
                } else if (obj->timer == (short)2) {
                    n = 0;
                    obj->x += 4;
                    obj->y += 2;
                } else {
                    n = 2;
                    obj->x += 4;
                    obj->y -= 2;
                }
                obj->frame = &stage_frames[hop_set + 11 + n];
            }
        }
        object_set_frame(obj, obj->frame);
        if (AS_INT(land_hit) & MET_FLOOR)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a rock: it starts at the place its spawner aims at, and falls for 18 frames, 12 a frame at
 * most */
void object_26_crag_man_rock(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->x = obj->aim_x;
        obj->y = obj->aim_y;
        obj->speed_y = 0;
        obj->steps = 18;
        object_set_frame(obj, &stage_frames[rock_set + 18]);
    } else {
        obj->speed_y++;
        if (obj->speed_y > 12)
            obj->speed_y = 12;
        obj->y += obj->speed_y;
        object_set_frame(obj, obj->frame);
        obj->steps--;
        if (obj->steps <= (short)0)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        sprite_list_2(camera_x, camera_y, obj, obj->frame);
}

/* the same rock thrown at X */
void object_27_crag_man_rock_thrown(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 1;
        object_aim_at(obj, player.x, player.y, 9);
        object_set_frame(obj, &stage_frames[rock_set + 18]);
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_step(obj);
        object_set_frame(obj, &stage_frames[rock_set + 18]);
        object_hurt_player(obj);
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* debris: thrown by its aim, falling */
void object_28_debris_falling(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        obj->aim_y++;
    }
    object_set_frame(obj, obj->frame);
    if (obj->flags.on_screen)
        object_draw(obj, 3);
}

/* a wave along the ground for 42 frames, starting six moves out */
void object_29_wall_cannon_wave(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 1;
        obj->steps = 42;
        obj->timer = 0;
        obj->x += obj->aim_x * 6;
        object_set_frame(obj, &stage_frames[obj->timer + (wave_set + 12)]);
    } else {
        obj->steps--;
        if (obj->steps <= (short)0) {
            FLAGS(obj) = 0;
            return;
        }
        obj->x += obj->aim_x;
        obj->timer++;
        if (obj->timer > (short)8)
            obj->timer = 0;
        object_set_frame(obj, &stage_frames[obj->timer / 3 + (wave_set + 12)]);
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* a shot that waits two frames at the muzzle, then flies right */
void object_2A_slide_cannon_shot(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 1;
        obj->x += 25;
        obj->steps = 2;
        object_set_frame(obj, &stage_frames[gun_set + 5]);
        sound_play(SND_ENEMY_SHOT);
    } else if (obj->steps == (short)0) {
        obj->x += 4;
        object_set_frame(obj, &stage_frames[gun_set + 6]);
    } else
        obj->steps--;
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* a shot by its aim, seven times over, till it meets the map; there it goes off (type 0x2C) */
void object_2B_ray_trap_ray(struct object *obj)
{
    long hit;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->aim_x *= 7;
        obj->aim_y *= 7;
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        obj->damage = 1;
    } else {
        push_x = obj->aim_x;
        push_y = obj->aim_y;
        hit = (unsigned short)layer_render(obj, 1, 0);
        obj->x += push_x;
        obj->y += push_y;
        if (hit & (MET_FLOOR | MET_SIDE)) {
            object_spawn(obj, OBJ_RAY_TRAP_RAY_END);
            FLAGS(obj) = 0;
        }
    }
    object_set_frame(obj, obj->frame);
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* that shot going off: up to the wall, then 20 frames */
void object_2C_ray_trap_ray_end(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[fuse_set + 7]);
        push_x = obj->aim_x;
        push_y = obj->aim_y;
        layer_render(obj, 1, 0);
        obj->x += push_x;
        obj->y += push_y;
        object_set_frame(obj, &stage_frames[fuse_set + 7]);
        obj->steps = 0;
    } else {
        obj->steps++;
        if (obj->steps >= (short)20)
            FLAGS(obj) = 0;
        obj->frame = &stage_frames[obj->steps / 5 + (fuse_set + 7)];
        object_set_frame(obj, obj->frame);
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* 8 frames */
void object_2D_cart_landing(struct object *obj)
{
    long first;

    first = wisp_set + 3;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps++ >> 2)]);
        if (obj->steps > (short)7)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a homing missile. aim_x is its direction (of 16), aim_y its speed, steps the direction it had:
 * every fifth frame it turns one step to X, and it speeds up when it needn't */
void object_30_octopus_missile(struct object *obj)
{
    unsigned short n;
    short from, speed, last, to, want;
    long turn;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->timer = 4;
        obj->steps = 0;
        obj->aim_y = 1;
        obj->weapon = 1;
        obj->hits = 1;
        obj->damage = 2;
        if (!obj->facing.b.left)
            n = missile_frames[0][obj->aim_x];
        else
            n = missile_frames[1][obj->aim_x];
        object_set_frame(obj, &stage_frames[n + (missile_set + 44)]);
        object_spawn(obj, OBJ_OCTOPUS_MISSILE_PUFF);
    } else if (obj->hits > (short)0) {
        if (obj->aim_y < 32 && obj->timer-- == (short)0) {
            from = obj->aim_x;
            speed = obj->aim_y;
            last = obj->steps;
            want = object_aim_dir(obj, player.x, player.y);
            obj->aim_x = from;
            obj->aim_y = speed;
            obj->steps = last;
            obj->timer = 4;
            to = want - 1;
            if (from != to) {
                if (to > from)
                    to -= 16;
                turn = from - to;
                if (turn >= 8)
                    obj->aim_x++;
                else if (turn < 8)
                    obj->aim_x--;
            }
            if (obj->aim_x > 15)
                obj->aim_x -= 16;
            if (obj->aim_x < 0)
                obj->aim_x += 16;
            if (obj->steps == obj->aim_x)
                obj->aim_y++;
        }
        turn = obj->steps = obj->aim_x;
        obj->x += aim_directions[turn].dx * obj->aim_y;
        obj->y += aim_directions[turn].dy * obj->aim_y;
        if (!obj->facing.b.left)
            n = missile_frames[0][obj->aim_x];
        else
            n = missile_frames[1][obj->aim_x];
        object_set_frame(obj, &stage_frames[n + (missile_set + 44)]);
    } else
        FLAGS(obj) = 0;
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

/* the puff it leaves at the launch, 12 frames */
void object_31_octopus_missile_puff(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
    } else {
        object_set_frame(obj, &stage_frames[missile_set + 58 + (obj->steps++ >> 2)]);
        if (obj->steps > (short)11)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* a shot by its aim, the way it faces, that X can shoot down */
void object_32_sea_attacker_missile(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->weapon = 1;
        obj->hits = 1;
        obj->damage = 2;
        object_set_frame(obj, &stage_frames[missile_set + 86]);
    } else if (obj->hits > (short)0) {
        obj->x += obj->facing.b.left ? -obj->aim_x : obj->aim_x;
        obj->y += obj->aim_y;
        object_set_frame(obj, &stage_frames[missile_set + 86]);
    } else
        FLAGS(obj) = 0;
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

/* a lump of ice that bounces along (state 1: a hop starts, 2: it rises or falls, 0: down); a
 * wall or an ice block (an enemy, 0x47) breaks it (flag 4) into four pieces */
void object_33_penguin_ice_bouncing(struct object *obj)
{
    struct object piece;
    long i;

    probe_dy = -32;
    probe_h = 32;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->state |= 1;
        obj->weapon = 0;
        obj->hits = 1;
        obj->damage = 2;
        object_set_frame(obj, &stage_frames[ice_set + 17]);
    } else if (!obj->flags.spent) {
        if (AS_INT(obj->state) & 1) {
            push_x = obj->facing.b.left ? -8 : 8;
            push_y = -4;
            land_hit = layer_render(obj, 1, 1);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[ice_set + 17]);
            obj->state &= ~3;
            obj->state |= 2;
        } else if (AS_INT(obj->state) & 2) {
            land_hit = layer_render(obj, 1, 1);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[ice_set + 17]);
            if (AS_INT(land_hit) & MET_FLOOR) {
                obj->state &= ~2;
                obj->speed_y = -4;
            }
        } else {
            land_hit = layer_render(obj, 1, 1);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[ice_set + 17]);
        }
        if (AS_INT(land_hit) & MET_SIDE)
            obj->flags.spent = 1;
        for (i = 0; i < enemy_count; i++)
            if (enemies[i].type == 0x47 && enemies[i].flags.on_screen
                && hitbox_collide(obj, &enemies[i]))
                obj->flags.spent = 1;
    } else {
        FLAGS(obj) = 0;
        obj->state = 0;
        piece.x = obj->x;
        piece.y = obj->y;
        piece.facing.all = RIGHT;
        piece.frame = &stage_frames[ice_set + 28];
        piece.aim_x = -8;
        piece.aim_y = -4;
        object_spawn(&piece, OBJ_DEBRIS);
        piece.aim_x = 8;
        piece.aim_y = -4;
        object_spawn(&piece, OBJ_DEBRIS);
        piece.aim_x = -4;
        piece.aim_y = 0;
        object_spawn(&piece, OBJ_DEBRIS);
        piece.aim_x = 4;
        piece.aim_y = 0;
        object_spawn(&piece, OBJ_DEBRIS);
        sound_play(SND_BREAK);
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* a lump of ice flying straight */
void object_34_penguin_ice_flying(struct object *obj)
{
    struct object piece;
    long i;

    probe_dy = -32;
    probe_h = 32;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->weapon = 0;
        obj->hits = 1;
        obj->damage = 2;
        object_set_frame(obj, &stage_frames[ice_set + 17]);
    } else if (!obj->flags.spent) {
        push_x = obj->facing.b.left ? -12 : 12;
        land_hit = layer_render(obj, 1, 0);
        obj->x += push_x;
        obj->y += push_y;
        object_set_frame(obj, &stage_frames[ice_set + 17]);
        if (AS_INT(land_hit) & MET_SIDE)
            obj->flags.spent = 1;
        for (i = 0; i < enemy_count; i++)
            if (enemies[i].type == 0x47 && enemies[i].flags.on_screen
                && hitbox_collide(obj, &enemies[i]))
                obj->flags.spent = 1;
    } else {
        FLAGS(obj) = 0;
        obj->state = 0;
        piece.x = obj->x;
        piece.y = obj->y;
        piece.facing.all = RIGHT;
        piece.frame = &stage_frames[ice_set + 28];
        piece.aim_x = -8;
        piece.aim_y = -4;
        object_spawn(&piece, OBJ_DEBRIS);
        piece.aim_x = 8;
        piece.aim_y = -4;
        object_spawn(&piece, OBJ_DEBRIS);
        piece.aim_x = -4;
        piece.aim_y = 0;
        object_spawn(&piece, OBJ_DEBRIS);
        piece.aim_x = 4;
        piece.aim_y = 0;
        object_spawn(&piece, OBJ_DEBRIS);
        sound_play(SND_BREAK);
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

/* a freezing breath, 31 frames: X touched turns to ice (his type 0x10) */
void object_35_penguin_breath(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        obj->timer = 30;
        object_set_frame(obj, &stage_frames[ice_set + 24]);
    } else {
        obj->x += obj->facing.b.left ? -obj->aim_x : obj->aim_x;
        object_set_frame(obj, &stage_frames[ice_set + 24 + (obj->steps++ >> 1)]);
        if (obj->steps > (short)7)
            obj->steps = 0;
        if (obj->timer-- == (short)0) {
            FLAGS(obj) = 0;
            obj->state = 0;
        }
        if (hitbox_collide(&player, obj))
            player.type = XT_FROZEN;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

void object_36_nothing(struct object *obj)
{
}

/* a piece falling 8 a frame */
void object_37_chameleon_ceiling_spike(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[drop_set + 45]);
        obj->damage = 2;
    } else {
        obj->y += 8;
        object_set_frame(obj, obj->frame);
        object_hurt_player(obj);
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* pieces that fly by their aim */
void object_38_chameleon_dart(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, obj->frame);
        obj->damage = 2;
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_set_frame(obj, obj->frame);
        object_hurt_player(obj);
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

void object_39_scrap_robo_shot(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, obj->frame);
        obj->damage = 2;
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_set_frame(obj, obj->frame);
        object_hurt_player(obj);
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* moves by its aim's y, for as many frames as its aim's x */
void object_3A_factory_fire_spark(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, obj->frame);
    } else {
        obj->y += obj->aim_y;
        object_set_frame(obj, obj->frame);
        obj->aim_x--;
        if (obj->aim_x <= 0)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* thrown up, at half speed, till it is back below where it started */
void object_3B_factory_fire_piece(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, obj->frame);
        obj->spawn_y = obj->y;
        obj->steps = 0;
    } else {
        obj->steps++;
        if (obj->steps % 2) {
            obj->x += obj->aim_x;
            obj->y += obj->aim_y;
            obj->aim_y++;
        }
        object_set_frame(obj, obj->frame);
        if (obj->y > obj->spawn_y)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* rises a pixel a frame, 20 frames */
void object_3C_lava_steam(struct object *obj)
{
    long first;

    first = rise_set + 9;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[first]);
        obj->steps = 0;
        sound_play(SND_OIL);
    } else {
        obj->y--;
        object_set_frame(obj, &stage_frames[obj->steps / 5 + first]);
        obj->steps++;
        if (obj->steps >= (short)20)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a shot along the ground the way it faces, turning in three pictures */
void object_3D_armadillo_shot(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->steps = 0;
        obj->damage = 2;
        object_set_frame(obj, &stage_frames[wheel_set + 30]);
    } else {
        obj->x += obj->facing.b.left ? -obj->aim_x : obj->aim_x;
        object_set_frame(obj, &stage_frames[wheel_set + 30 + (obj->steps++ >> 1)]);
        if (obj->steps > (short)5)
            obj->steps = 0;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

/* a leaf drifting down in a zigzag for 60 to 109 frames, a move every fourth */
void object_3E_leaf(struct object *obj)
{
    long n, d;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[leaf_set]);
        obj->steps = rand() % 50 + 60;
        obj->timer = 0;
    } else {
        if (obj->steps % 4 == 0) {
            obj->timer++;
            n = obj->steps / 3 % 8;
            switch (n % 4) {
            case 0:
                d = 2;
                break;
            case 1:
                d = 5;
                obj->y += 3;
                break;
            case 2:
                d = 5;
                obj->y += 2;
                break;
            case 3:
                d = 2;
                obj->y++;
                break;
            }
            if (n >= 4)
                obj->x -= d;
            else
                obj->x += d;
            if (n >= 3 && n <= 6)
                obj->facing.b.left = 1;
            else
                obj->facing.b.left = 0;
            object_set_frame(obj, &stage_frames[leaf_set + zigzag_frames[n]]);
        }
        obj->steps--;
        if (obj->steps <= (short)0)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a flare that stays where it is for as many frames as its aim's x */
void object_3F_oil_flame(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 2;
        obj->steps = 0;
        obj->x += belt_left ? -1 : 1;
        object_set_frame(obj, &stage_frames[flare_set + 43]);
    } else {
        object_set_frame(obj, &stage_frames[flare_set + 35 + ((obj->steps >> 1) % 3 + 8)]);
        obj->steps++;
        if (--obj->aim_x == 0)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* a flare that falls, three moves a frame; on the floor it goes out (state 1) unless it lands in
 * oil (type 0x41): there it burns that up, and rides the belt trailing flames (state 2) */
void object_40_mammoth_flame(struct object *obj)
{
    long i, j, hit, first;

    first = flare_set + 35;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->damage = 2;
        obj->steps = 0;
        obj->timer = 0;
        obj->speed_x = obj->aim_x;
        object_set_frame(obj, &stage_frames[first]);
        sound_play(SND_FLAME);
    } else if (obj->state == (unsigned short)0) {
        obj->timer++;
        obj->frame = &stage_frames[first + (obj->timer >> 1) % 3];
        for (hit = 0, i = 0; i < 3; i++) {
            push_x = 0;
            push_y = 0;
            obj->steps++;
            hit = (unsigned short)layer_render(obj, 1, 1);
            obj->x += push_x;
            obj->speed_y--;
            if (hit & MET_FLOOR || hit & MET_SIDE) {
                obj->state = 1;
                obj->timer = 0;
                if (hit & MET_FLOOR) {
                    for (j = 0; j < 4; j++)
                        if (obj->x >= oil[j].left && obj->x <= oil[j].right) {
                            oil[j].left = 0;
                            oil[j].right = 0;
                            object_set_frame(obj, &stage_frames[flare_set + 38]);
                            obj->state = 2;
                            sound_play(SND_BURNING);
                        }
                }
                break;
            }
        }
        while (obj->steps >= obj->aim_y) {
            obj->steps -= obj->aim_y;
            obj->speed_y++;
            obj->y += push_y;
        }
        object_set_frame(obj, obj->frame);
        object_hurt_player(obj);
    } else {
        obj->timer++;
        if (obj->state == (unsigned short)1) {
            if (obj->timer >= (short)16) {
                FLAGS(obj) = 0;
                return;
            }
            if (obj->timer >= (short)8)
                obj->y--;
            obj->frame = &stage_frames[flare_set + 35 + ((obj->timer >> 2) + 4)];
            object_set_frame(obj, obj->frame);
            if (obj->timer < (short)2)
                object_hurt_player(obj);
        } else {
            push_y = 0;
            layer_render(obj, 1, 1);
            obj->y += push_y;
            obj->x += belt_left ? -1 : 1;
            if (obj->timer >= (short)2 && obj->timer <= (short)6 && !(AS_INT(obj->timer) & 1)) {
                obj->y -= (obj->timer >> 1) * 12;
                obj->aim_x = 16 - obj->timer * 2;
                object_spawn(obj, OBJ_OIL_FLAME);
                obj->y += (obj->timer >> 1) * 12;
            }
            obj->frame = &stage_frames[flare_set + 35 + (((obj->timer - 2) >> 1) % 3 + 8)];
            if (obj->timer >= (short)90 || obj->right <= arena_left || obj->left >= arena_right)
                FLAGS(obj) = 0;
            object_set_frame(obj, obj->frame);
            if (obj->flags.on_screen)
                object_hurt_player(obj);
        }
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a gob of oil (four at most, count is its place in oil): it falls by its aim, spreads on the
 * floor (state 1) and rides the belt to the arena's end, or till a flare burns it up */
void object_41_mammoth_oil(struct object *obj)
{
    long i, hit;

    if (!obj->flags.on_screen) {
        for (i = 0; i < COUNT(oil); i++)
            if (!oil[i].left)
                break;
        if (i >= 4)
            return;
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN | F_LIST_2;
        obj->steps = 0;
        obj->timer = 0;
        obj->state = 0;
        obj->count = i;
        obj->speed_x = obj->aim_x;
        obj->speed_y = obj->aim_y;
        obj->frame = &stage_frames[flare_set + 27];
    } else if (obj->state == (unsigned short)0) {
        obj->timer++;
        obj->frame = &stage_frames[flare_set + 27 + (obj->timer >> 2) % 3];
        probe_dy = -10;
        probe_h = 10;
        hit = (unsigned short)layer_render(obj, 1, 1);
        obj->x += push_x;
        obj->y += push_y;
        if (hit & MET_SIDE) {
            FLAGS(obj) = 0;
            oil[obj->count].left = 0;
            oil[obj->count].right = 0;
            oil_count--;
            return;
        }
        if (hit & MET_FLOOR) {
            obj->state = 1;
            obj->timer = 0;
            sound_play(SND_OIL);
        }
    } else {
        obj->timer++;
        if (obj->timer <= (short)13)
            obj->frame = &stage_frames[flare_set + 30 + (obj->timer >> 2)];
        object_set_frame(obj, obj->frame);
        obj->x += belt_left ? -1 : 1;
        push_y = 1;
        layer_render(obj, 1, 0);
        obj->y += push_y;
    }
    object_set_frame(obj, obj->frame);
    oil[obj->count].left = obj->left;
    oil[obj->count].right = obj->right;
    if (!oil[obj->count].left || obj->right <= arena_left || obj->left >= arena_right) {
        FLAGS(obj) = 0;
        oil[obj->count].left = 0;
        oil[obj->count].right = 0;
        oil_count--;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a bomb thrown by its aim, that explodes on X, on the floor or after 140 to 171 frames; in
 * water it sinks straight down, but now and then (count) bobs up */
void object_42_cruiziler_bomb(struct object *obj)
{
    long hit;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->weapon = 0;
        obj->hits = 1;
        obj->damage = 3;
        obj->speed_x = obj->aim_x;
        obj->speed_y = obj->aim_y;
        obj->frame = &stage_frames[blob_set + 14];
        obj->steps = 0;
        obj->count = 0;
        obj->timer = (rand() & 0x1F) + 140;
    } else if (obj->timer != (short)0) {
        push_y = 0;
        obj->timer--;
        if (map_attr_at(obj->x, obj->y, 1).b.water) {
            if (obj->count == (short)0 && !(rand() & 0x7F))
                obj->count = 1;
            if (obj->count != (short)0 && obj->speed_y > -3)
                push_y = -1;
            else
                obj->count = 0;
        } else
            obj->count = 0;
        probe_dy = -10;
        probe_h = 10;
        hit = (unsigned short)layer_render(obj, 1, 1);
        if (map_attr_at(obj->x, obj->y, 1).b.water) {
            push_x = 0;
            obj->speed_x = 0;
            if (push_y != 0)
                push_y = 2;
        }
        obj->x += push_x;
        obj->y += push_y;
        obj->frame = &stage_frames[blob_set + 14 + blob_frames[obj->steps / 2]];
        obj->steps++;
        obj->steps %= (short)8;
        if (hit & MET_FLOOR)
            obj->timer = 0;
    } else {
        if ((short)sprite_list_1(camera_x, camera_y, obj, obj->frame))
            object_spawn(obj, OBJ_EXPLOSION);
        FLAGS(obj) = 0;
    }
    object_set_frame(obj, obj->frame);
    if (obj->flags.on_screen) {
        if (object_hurt_player(obj))
            obj->timer = 0;
        sprite_list_1(camera_x, camera_y, obj, obj->frame);
    }
}

/* to the place it is aimed at, for as many frames as its spawner left in steps */
void object_43_anglerge_suction(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->frame = &stage_frames[ember_set + 45];
        object_aim_at(obj, obj->aim_x, obj->aim_y, 4);
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_step(obj);
        if (--obj->steps == 0)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        object_set_frame(obj, obj->frame);
        object_draw(obj, 1);
    }
}

/* a mine: over the floor it waits 190 to 207 frames and drops (state 1), else 62; then, or when X
 * touches it, it explodes */
void object_44_amenhopper_mine(struct object *obj)
{
    long hit;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 1;
        obj->frame = &stage_frames[ball_set + 8];
        object_set_frame(obj, obj->frame);
        if ((unsigned short)(map_attr_at(obj->x, obj->bottom,
                                         1).all & (A_SLOPE | A_SLOPE_KIND | A_WALL | A_FLOOR))) {
            obj->state &= ~1;
            obj->timer = 62;
        } else {
            obj->state |= 1;
            obj->timer = rand() % 18 + 190;
        }
        obj->steps = 0;
    } else if (obj->timer != (short)0) {
        obj->timer--;
        if (AS_INT(obj->state) & 1) {
            hit = (unsigned short)layer_render(obj, 1, 1);
            obj->y += push_y;
            obj->frame = &stage_frames[ball_set + 8 + ball_frames[obj->steps >> 1]];
            obj->steps++;
            if (obj->steps > (short)9)
                obj->steps = 6;
            if (hit & MET_FLOOR)
                obj->timer = 0;
        }
    } else {
        object_spawn(obj, OBJ_EXPLOSION);
        FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        object_set_frame(obj, obj->frame);
        if (object_hurt_player(obj))
            obj->timer = 0;
        object_draw(obj, 1);
    }
}

/* the same as 0x43 */
void object_65_gulpfer_suction(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->frame = &stage_frames[burst_set + 17];
        object_aim_at(obj, obj->aim_x, obj->aim_y, 4);
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_step(obj);
        if (--obj->steps == 0)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        object_set_frame(obj, obj->frame);
        object_draw(obj, 1);
    }
}

/* a bubble rising 2 pixels a frame, till it has been in water and leaves it */
void object_64_gulpfer_bubble(struct object *obj)
{
    struct frame *frame;

    frame = &stage_frames[burst_set + 18];
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x64;
        obj->steps = 0;
        obj->timer = 0;
        object_set_frame(obj, frame);
    } else {
        obj->steps++;
        if (!(AS_INT(obj->steps) & 6))
            obj->frame = frame;
        else if ((short)(obj->steps & 6) == (short)4)
            obj->frame = &stage_frames[burst_set + 20];
        else
            obj->frame = &stage_frames[burst_set + 19];
        obj->y -= 2;
        object_set_frame(obj, obj->frame);
    }
    if (map_attr_at(obj->x, obj->top, 1).b.water) {
        sprite_list_0(camera_x, camera_y, obj, obj->frame);
        obj->timer = 1;
    } else if (obj->timer == (short)0) {
        if (obj->flags.on_screen)
            sprite_list_0(camera_x, camera_y, obj, obj->frame);
    } else
        FLAGS(obj) = 0;
}

/* the same */
void object_4E_sea_attacker_bubble(struct object *obj)
{
    struct frame *frame;

    frame = &stage_frames[rise2_set + 8];
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x4E;
        obj->steps = 0;
        obj->timer = 0;
        object_set_frame(obj, frame);
    } else {
        obj->steps++;
        if (!(AS_INT(obj->steps) & 6))
            obj->frame = frame;
        else if ((short)(obj->steps & 6) == (short)4)
            obj->frame = &stage_frames[rise2_set + 10];
        else
            obj->frame = &stage_frames[rise2_set + 9];
        obj->y -= 2;
        object_set_frame(obj, obj->frame);
    }
    if (map_attr_at(obj->x, obj->top, 1).b.water) {
        sprite_list_0(camera_x, camera_y, obj, obj->frame);
        obj->timer = 1;
    } else if (obj->timer == (short)0) {
        if (obj->flags.on_screen)
            sprite_list_0(camera_x, camera_y, obj, obj->frame);
    } else
        FLAGS(obj) = 0;
}

/* a disc flying by its aim's x for 64 frames; then it explodes */
void object_53_cannon_disc(struct object *obj)
{
    long first;

    first = disc_set + 5;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[first]);
        obj->damage = 2;
        obj->steps = 0;
    } else {
        obj->x += obj->aim_x;
        object_set_frame(obj, &stage_frames[first + ((obj->steps >> 2) & 3)]);
        object_hurt_player(obj);
        obj->steps++;
        if (obj->steps > (short)63) {
            FLAGS(obj) = 0;
            object_spawn(obj, OBJ_EXPLOSION);
        }
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* 12 frames */
void object_54_airship_blast(struct object *obj)
{
    long first;

    first = dust_set + 7;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[first]);
        obj->steps = 0;
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps >> 2)]);
        obj->steps++;
        if (obj->steps > (short)11)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* two pictures, 0x20 and 0x50 below where it starts, 15 frames */
void object_55_gun_volt_wall(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->aim_y = obj->y;
        obj->steps = 0;
    } else {
        obj->steps++;
        if (obj->steps > (short)14)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        obj->y = obj->aim_y + 0x20;
        object_set_frame(obj, &stage_frames[(obj->steps >> 1) + pillar_set]);
        object_draw(obj, 3);
        obj->y = obj->aim_y + 0x50;
        object_set_frame(obj, &stage_frames[pillar_set + 8 + (obj->steps >> 1)]);
        object_draw(obj, 3);
    }
}

/* the same, 3 frames */
void object_56_glass_breaking(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->aim_y = obj->y;
        obj->steps = 0;
    } else {
        obj->steps++;
        if (obj->steps > (short)2)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        obj->y = obj->aim_y + 0x20;
        object_set_frame(obj, &stage_frames[pillar_set + 16 + (obj->steps >> 1)]);
        object_draw(obj, 3);
        obj->y = obj->aim_y + 0x50;
        object_set_frame(obj, &stage_frames[pillar_set + 18 + (obj->steps >> 1)]);
        object_draw(obj, 3);
    }
}

/* an egg: thrown the way it faces, slowing; on the floor it breaks into three pieces of shell and
 * four small enemies (type 0x58) */
void object_57_eagle_egg(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->speed_y = 0;
        obj->aim_x = obj->facing.b.left ? -6 : 6;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[egg_set + 16]);
    } else {
        obj->speed_x = 0;
        if ((short)(obj->steps++ & 1)) {
            if (obj->aim_x > 0)
                obj->aim_x--;
            if (obj->aim_x < 0)
                obj->aim_x++;
        }
        push_y = 0;
        push_x = obj->aim_x;
        land_hit = layer_render(obj, 1, 1);
        obj->x += push_x;
        obj->y += push_y;
        object_set_frame(obj, &stage_frames[egg_set + 16]);
        if (AS_INT(land_hit) & MET_FLOOR) {
            spawner.x = obj->x;
            spawner.y = obj->y;
            spawner.aim_x = (rand() & 7) - 4;
            spawner.aim_y = (rand() & 3) - 5;
            spawner.frame = &stage_frames[egg_set + 17];
            object_spawn(&spawner, OBJ_DEBRIS_FALLING);
            spawner.aim_x = (rand() & 7) - 4;
            spawner.aim_y = (rand() & 3) - 5;
            object_spawn(&spawner, OBJ_DEBRIS_FALLING);
            spawner.aim_x = (rand() & 7) - 4;
            spawner.aim_y = (rand() & 3) - 5;
            object_spawn(&spawner, OBJ_DEBRIS_FALLING);
            spawner.x = obj->x;
            spawner.y = obj->y;
            spawner.facing.all = LEFT;
            spawner.aim_x = -4;
            spawner.aim_y = -3;
            object_spawn(&spawner, OBJ_EAGLE_CHICK);
            spawner.facing.all = RIGHT;
            spawner.aim_x = 4;
            spawner.aim_y = -3;
            object_spawn(&spawner, OBJ_EAGLE_CHICK);
            spawner.facing.all = LEFT;
            spawner.aim_x = -4;
            spawner.aim_y = 3;
            object_spawn(&spawner, OBJ_EAGLE_CHICK);
            spawner.facing.all = RIGHT;
            spawner.aim_x = 4;
            spawner.aim_y = 3;
            object_spawn(&spawner, OBJ_EAGLE_CHICK);
            FLAGS(obj) = 0;
        }
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* what comes out: seven frames by its aim, then at X. One shot kills it, and so does hitting X */
void object_58_eagle_chick(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->hits = 1;
        obj->weapon = 1;
        obj->damage = 1;
        obj->steps = 0;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[egg_set + 18]);
    } else if (obj->hits > (short)0) {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        obj->timer++;
        if (obj->timer > (short)7) {
            if (obj->timer == (short)8) {
                object_aim_at(obj, player.x, player.y, 4);
                if (obj->x > player.x)
                    obj->facing.all = LEFT;
                else
                    obj->facing.all = RIGHT;
            } else
                obj->timer = 8;
            object_step(obj);
        }
        obj->steps++;
        if (obj->steps > (short)5)
            obj->steps = 0;
        object_set_frame(obj, &stage_frames[egg_set + 18 + (obj->steps >> 1)]);
    } else
        FLAGS(obj) = 0;
    if (obj->flags.on_screen) {
        if (object_hurt_player(obj))
            FLAGS(obj) = 0;
        object_draw(obj, 2);
    }
}

/* 4 frames */
void object_59_slimer_flash(struct object *obj)
{
    long first;

    first = foam_set + 16;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps >> 1)]);
        obj->steps++;
        if (obj->steps > (short)3)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* foam falling 32 pixels a frame; on the floor it splashes up (type 0x5B) and goes in 6 frames */
void object_5A_slimer_foam(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->damage = 4;
        obj->steps = 0;
        obj->speed_x = 0;
        obj->speed_y = 0;
        object_set_frame(obj, &stage_frames[foam_set + 18]);
        sound_play(SND_FLOOR_SHOT);
    } else {
        probe_w = 32;
        push_y = 32;
        push_x = 0;
        obj->speed_y = 0;
        land_hit = layer_render(obj, 1, 0);
        obj->x += push_x;
        obj->y += push_y;
        if (!(short)(land_hit & MET_FLOOR)) {
            obj->state |= 1;
            obj->steps ^= 1;
            object_set_frame(obj, &stage_frames[foam_set + 18 + obj->steps]);
        } else {
            if (obj->steps < (short)2) {
                obj->steps = 2;
                obj->aim_y = -1;
                object_spawn(obj, OBJ_SLIMER_SPLASH);
            }
            object_set_frame(obj, &stage_frames[foam_set + 18 + (obj->steps >> 1)]);
            obj->steps++;
            if (obj->steps > (short)7)
                FLAGS(obj) = 0;
        }
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* a splash moving by its aim's y, 10 frames */
void object_5B_slimer_splash(struct object *obj)
{
    long first;

    first = foam_set + 11;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        obj->y += obj->aim_y;
        object_set_frame(obj, &stage_frames[first + (obj->steps >> 1)]);
        obj->steps++;
        if (obj->steps > (short)9)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a drop thrown by its aim, falling 12 a frame at most */
void object_5C_slimer_drop(struct object *obj)
{
    struct frame *frame;

    frame = &stage_frames[foam_set + 23];
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->speed_y = obj->aim_y;
        object_set_frame(obj, frame);
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->speed_y;
        object_set_frame(obj, frame);
        obj->speed_y++;
        if (obj->speed_y > 12)
            obj->speed_y = 12;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* foam that holds X (his type 0x15): it falls, bounces off walls, and lies 72 frames on the
 * floor, half that if he keeps pushing left or right; then it goes and he is free */
void object_5D_slimer_foam_trap(struct object *obj)
{
    short hit;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->steps = 2;
        obj->timer = 0;
        obj->speed_y = obj->aim_y;
        object_set_frame(obj, &stage_frames[foam_set + 23]);
    } else if (obj->steps < (short)8) {
        probe_dy = -6;
        probe_h = 6;
        push_y = 0;
        push_x = obj->aim_x;
        obj->speed_x = 0;
        land_hit = hit = layer_render(obj, 1, 1);
        obj->x += push_x;
        obj->y += push_y;
        if (!((short)(hit & MET_FLOOR))) {
            if ((short)(hit & MET_SIDE))
                obj->aim_x = -obj->aim_x;
            if ((short)(hitbox_collide(&player, obj) & 2)) {
                if (player.type == XT_PLAY) {
                    obj->x = player.x;
                    obj->y = player.y;
                    obj->aim_x = 0;
                    player.type = XT_TRAPPED;
                    if (AS_INT(player.status) & X_OFF_GROUND)
                        obj->speed_y = player.speed_y;
                }
                object_set_frame(obj, &stage_frames[foam_set + 31]);
            } else if (obj->speed_y < 0)
                object_set_frame(obj, &stage_frames[foam_set + 23]);
            else
                object_set_frame(obj, &stage_frames[foam_set + 22]);
        } else {
            object_set_frame(obj, &stage_frames[foam_set + 22 + (obj->steps >> 1)]);
            obj->steps++;
        }
    } else if (obj->timer < (short)72) {
        if ((short)(hitbox_collide(&player, obj) & 2)) {
            if (player.type == XT_PLAY) {
                player.type = XT_TRAPPED;
                obj->x = player.x;
            }
            object_set_frame(obj, &stage_frames[foam_set + 29 + ((obj->timer >> 2) & 1)]);
        } else
            object_set_frame(obj, &stage_frames[foam_set + 26
                                                + bubble_frames[(obj->timer >> 2) & 3]]);
        obj->timer++;
        if (player.type == XT_TRAPPED && (short)(hitbox_collide(&player, obj) & 2)
            && KEY(keys_held, K_RIGHT | K_LEFT))
            obj->timer++;
    } else {
        if (player.type == XT_TRAPPED && (short)(hitbox_collide(&player, obj) & 2))
            player.type = XT_PLAY;
        object_set_frame(obj, &stage_frames[foam_set + 31 + ((obj->timer - 72) >> 1)]);
        obj->timer++;
        if (obj->timer > (short)81)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* flies by its aim, two pictures */
void object_5E_vile_field_piece(struct object *obj)
{
    long first;

    first = net_set + 12;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[first]);
        obj->steps = 0;
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_set_frame(obj, &stage_frames[first + ((obj->steps >> 1) & 1)]);
        obj->steps++;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* the same, level; X touched is caught (his type 0x16), in a block (type 0xF) */
void object_5F_vile_stun_shot(struct object *obj)
{
    long first;

    first = net_set + 12;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[first]);
        obj->steps = 0;
    } else {
        obj->x += obj->aim_x;
        object_set_frame(obj, &stage_frames[first + ((obj->steps >> 1) & 1)]);
        obj->steps++;
        if ((short)(hitbox_collide(&player, obj) & 2) && player.type != XT_STUNNED) {
            FLAGS(obj) = 0;
            player.type = XT_STUNNED;
            player.timer = 0;
            object_spawn(&player, OBJ_STUN_FIELD);
            if (player.flags.hurt) {
                player.flags.hurt = 0;
                player.count = 0;
            }
        }
    }
    if (obj->flags.on_screen)
        object_draw(obj, 2);
}

/* falls, moving by its aim the way it faces; on the floor it parts into two (type 0x61) */
void object_60_vile_bomb(struct object *obj)
{
    push_x = 0;
    push_y = 0;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        object_set_frame(obj, &stage_frames[net_set + 14]);
        obj->speed_y = 0;
        if (obj->facing.b.left)
            obj->aim_x = -obj->aim_x;
    } else {
        push_x = obj->aim_x;
        obj->speed_x = 0;
        land_hit = layer_render(obj, 1, 3);
        obj->x += push_x;
        obj->y += push_y;
        object_set_frame(obj, &stage_frames[net_set + 14]);
        if (AS_INT(land_hit) & MET_FLOOR) {
            spawner.x = obj->x;
            spawner.y = obj->y;
            spawner.facing = obj->facing;
            spawner.aim_x = 8;
            object_spawn(&spawner, OBJ_VILE_FLOOR_FIRE);
            spawner.aim_x = -8;
            object_spawn(&spawner, OBJ_VILE_FLOOR_FIRE);
            FLAGS(obj) = 0;
        }
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* and these run along the ground */
void object_61_vile_floor_fire(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 4;
        object_set_frame(obj, &fx_frames[FX_CHARGE_STOPPED]);
        obj->steps = 0;
    } else {
        obj->x += obj->aim_x;
        obj->steps++;
        if (obj->steps < (short)2)
            object_set_frame(obj, &fx_frames[FX_CHARGE_STOPPED]);
        else
            object_set_frame(obj, &stage_frames[net_set + 10 + ((obj->steps >> 1) & 1)]);
        object_hurt_player(obj);
    }
    if (obj->flags.on_screen)
        object_draw(obj, 1);
}

/* a crawler: it falls (state 0), lands (1: 12 frames, then it turns to X), crosses the floor (2)
 * and climbs the wall it meets there (3); X can shoot it down */
void object_62_bospider_crawler(struct object *obj)
{
    long step;

    push_x = 0;
    push_y = 0;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_SHOOTABLE | F_IN_USE | F_ON_SCREEN;
        obj->state = 0;
        obj->hits = 2;
        obj->weapon = 3;
        obj->damage = 4;
        obj->facing.all = RIGHT;
        obj->speed_y = obj->aim_y;
        obj->steps = 0;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[crawler_set + 8]);
    } else if (obj->hits <= (short)0) {
        FLAGS(obj) = 0;
        obj->state = 0;
    } else if (obj->state == (unsigned short)0) {
        push_x = obj->aim_x;
        obj->speed_x = 0;
        land_hit = layer_render(obj, 1, 3);
        obj->x += push_x;
        obj->y += push_y;
        object_set_frame(obj, &stage_frames[crawler_set + 8]);
        if (AS_INT(land_hit) & MET_FLOOR) {
            obj->state = 1;
            obj->steps = 0;
        }
    } else if (obj->state == (unsigned short)1) {
        obj->steps++;
        if (obj->steps < (short)6)
            object_set_frame(obj, &stage_frames[crawler_set + 9]);
        else if (obj->steps < (short)8)
            object_set_frame(obj, &stage_frames[crawler_set + 10]);
        else if (obj->steps < (short)10)
            object_set_frame(obj, &stage_frames[crawler_set + 11]);
        else if (obj->steps < (short)12)
            object_set_frame(obj, &stage_frames[crawler_set + 10]);
        else {
            if (player.x < obj->x) {
                obj->facing.all = LEFT;
                step = -ABS(obj->aim_x);
                obj->aim_x = step;
            } else {
                obj->facing.all = RIGHT;
                step = ABS(obj->aim_x);
                obj->aim_x = step;
            }
            object_set_frame(obj, &stage_frames[crawler_set + 9]);
            obj->state = 2;
            obj->steps = 0;
        }
    } else if (obj->state == (unsigned short)2) {
        push_x = obj->aim_x;
        obj->speed_x = 0;
        land_hit = layer_render(obj, 1, 3);
        obj->x += push_x;
        obj->y += push_y;
        obj->steps++;
        object_set_frame(obj, &stage_frames[crawler_set + 9 + ((obj->steps >> 1) & 1)]);
        if (AS_INT(land_hit) & MET_SIDE) {
            if (obj->timer++ < (short)2)
                object_set_frame(obj, &stage_frames[crawler_set + 12]);
            else {
                object_set_frame(obj, &stage_frames[crawler_set + 13]);
                obj->state = 3;
                obj->steps = 0;
            }
        }
    } else {
        obj->y -= ABS(obj->aim_x);
        obj->steps++;
        object_set_frame(obj, &stage_frames[crawler_set + 13 + ((obj->steps >> 1) & 1)]);
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        if (!(short)sprite_list_1(camera_x, camera_y, obj, obj->frame) && obj->state != (unsigned short)0)
            FLAGS(obj) = 0;
    }
}

/* a shot by its aim, two pictures */
void object_63_rangda_shot(struct object *obj)
{
    long first;

    first = spit_set + 10;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 2;
        obj->steps = 0;
        obj->facing.all = RIGHT;
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        obj->steps++;
        first += (obj->steps >> 1) & 1;
    }
    object_set_frame(obj, &stage_frames[first]);
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

/* 16 frames */
void object_66_d_rex_vent(struct object *obj)
{
    long first;

    first = flash_set + 17;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x66;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps >> 2)]);
        obj->steps++;
        if (obj->steps >= (short)16)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 3);
}

/* and 16 of another */
void object_67_d_rex_vent_2(struct object *obj)
{
    long first;

    first = flash_set + 21;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x67;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else {
        object_set_frame(obj, &stage_frames[first + (obj->steps >> 2)]);
        obj->steps++;
        if (obj->steps >= (short)16)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen)
        object_draw(obj, 3);
}

/* a flame by its aim, rising faster and faster (8 a frame at most); it may start off the
 * screen */
void object_68_velguarder_flame(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x68;
        obj->damage = 4;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[flame_set + 32]);
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        obj->aim_y--;
        if (obj->aim_y < -8)
            obj->aim_y = -8;
        object_set_frame(obj, &stage_frames[flame_set + 32 + (obj->steps >> 1)]);
        obj->steps++;
        if (obj->steps > (short)5)
            obj->steps = 0;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        if (!(short)sprite_list_2(camera_x, camera_y, obj, obj->frame) && obj->aim_y < -7)
            FLAGS(obj) = 0;
    }
}

/* another, falling, 16 a frame at most */
void object_69_velguarder_flame_2(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x69;
        obj->damage = 4;
        obj->steps = 0;
        object_set_frame(obj, &stage_frames[flame_set + 28]);
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        obj->aim_y++;
        if (obj->aim_y > 16)
            obj->aim_y = 16;
        obj->steps++;
        object_set_frame(obj, &stage_frames[flame_set + 28 + ((obj->steps >> 1) & 3)]);
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

/* a beam: it opens for 6 frames, then flies to the place it is aimed at */
void object_6A_sigma_shot(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->type = 0x6A;
        obj->damage = 8;
        obj->steps = 0;
        object_aim_at(obj, obj->aim_x, obj->aim_y, 9);
        object_set_frame(obj, &stage_frames[beam_set + 18]);
        sound_play(SND_ENEMY_SHOT);
    } else {
        obj->steps++;
        if (obj->steps < (short)2)
            object_set_frame(obj, &stage_frames[beam_set + 18]);
        else if (obj->steps < (short)4)
            object_set_frame(obj, &stage_frames[beam_set + 17]);
        else if (obj->steps < (short)6)
            object_set_frame(obj, &stage_frames[beam_set + 16]);
        else {
            obj->x += obj->aim_x;
            obj->y += obj->aim_y;
            object_step(obj);
            object_set_frame(obj, &stage_frames[beam_set + 16]);
        }
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

/* it shows for 16 frames, then shoots up to its aim's y, and goes */
void object_6B_wolf_hand_beam_up(struct object *obj)
{
    long first;

    first = spike_set + 3;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 12;
        obj->steps = 0;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else if (obj->timer == (short)0) {
        object_set_frame(obj, &stage_frames[first + ((obj->steps >> 2) & 1)]);
        obj->steps++;
        if (obj->steps > (short)15) {
            obj->steps = 0;
            obj->timer = 1;
            sound_play(SND_CAPSULE_BEAM);
        }
    } else if (obj->timer == (short)1) {
        if (obj->steps < (short)9) {
            object_set_frame(obj, &stage_frames[first + ((obj->steps >> 1) + 2)]);
            obj->steps++;
        } else {
            obj->y -= 12;
            object_set_frame(obj, &stage_frames[spike_set + 9]);
        }
        if (obj->top <= obj->aim_y) {
            obj->y += obj->aim_y - obj->top;
            object_set_frame(obj, &stage_frames[spike_set + 10]);
            obj->steps = 0;
            obj->timer = 2;
        }
        object_hurt_player(obj);
    } else if (obj->timer == (short)2) {
        obj->steps++;
        if (obj->steps < (short)10)
            object_set_frame(obj, &stage_frames[spike_set + 10 + (obj->steps >> 1)]);
        else
            FLAGS(obj) = 0;
        if (obj->steps < (short)8)
            object_hurt_player(obj);
    }
    if (obj->flags.on_screen)
        sprite_list_1(camera_x, camera_y, obj, obj->frame);
}

/* the same, down */
void object_6C_wolf_hand_beam_down(struct object *obj)
{
    long first;

    first = spike_set + 15;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 12;
        obj->steps = 0;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[first]);
    } else if (obj->timer == (short)0) {
        object_set_frame(obj, &stage_frames[first + ((obj->steps >> 2) & 1)]);
        obj->steps++;
        if (obj->steps > (short)15) {
            obj->steps = 0;
            obj->timer = 1;
        }
    } else if (obj->timer == (short)1) {
        if (obj->steps < (short)9) {
            object_set_frame(obj, &stage_frames[first + ((obj->steps >> 1) + 2)]);
            obj->steps++;
        } else {
            obj->y += 12;
            object_set_frame(obj, &stage_frames[spike_set + 21]);
        }
        if (obj->bottom >= obj->aim_y) {
            obj->y -= obj->bottom - obj->aim_y;
            object_set_frame(obj, &stage_frames[spike_set + 22]);
            obj->steps = 0;
            obj->timer = 2;
        }
        object_hurt_player(obj);
    } else if (obj->timer == (short)2) {
        obj->steps++;
        if (obj->steps < (short)10)
            object_set_frame(obj, &stage_frames[spike_set + 22 + (obj->steps >> 1)]);
        else
            FLAGS(obj) = 0;
        if (obj->steps < (short)8)
            object_hurt_player(obj);
    }
    if (obj->flags.on_screen)
        sprite_list_1(camera_x, camera_y, obj, obj->frame);
}

/* a shot aimed from where it is (its aim's x is relative), 9 frames */
void object_6D_wolf_sigma_flame(struct object *obj)
{
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 8;
        obj->steps = 0;
        obj->timer = 0;
        object_set_frame(obj, &stage_frames[spike_set + 34]);
        object_aim_at(obj, obj->x + obj->aim_x, obj->aim_y, 12);
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_step(obj);
        object_set_frame(obj, &stage_frames[spike_set + 34 + obj->timer]);
        obj->timer++;
        if (obj->timer > (short)8)
            FLAGS(obj) = 0;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

/* the same after 8 frames' wait, until it leaves the screen */
void object_6E_wolf_sigma_shot(struct object *obj)
{
    long first;

    first = spike_set + 27;
    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_IN_USE | F_ON_SCREEN;
        obj->damage = 8;
        obj->steps = 0;
        obj->timer = 0;
        obj->count = 0;
        object_set_frame(obj, &stage_frames[first]);
        object_aim_at(obj, obj->x + obj->aim_x, obj->aim_y, 12);
    } else if (obj->count < (short)8) {
        object_set_frame(obj, &stage_frames[first + (obj->count >> 1)]);
        obj->count++;
    } else {
        obj->x += obj->aim_x;
        obj->y += obj->aim_y;
        object_step(obj);
        object_set_frame(obj, &stage_frames[spike_set + 31 + (obj->timer >> 1)]);
        obj->timer++;
        if (obj->timer > (short)5)
            obj->timer = 0;
    }
    if (obj->flags.on_screen) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}
