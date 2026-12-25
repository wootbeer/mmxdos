/* X's main routine and what follows it: the second of X's source files (from 01AE0F). It
 * declares the map's attributes as a 32-bit union (see ATTR_INT in mmx.h): its two calls'
 * results are ORed whole, where player.c's own routines hold them as 16-bit words. */
#define ATTR_INT
#include "mmx.h"

extern unsigned charge_time;            /* frames since the charge was full */
extern struct object sparkles[16];      /* the buster's charge sparkles, round X */
extern int weapon_bands[];              /* each weapon's colours (a palette band) */
extern unsigned sparkle_time;           /* counts the sparkles out, 2 a frame on even ones */
extern short charge_flash;              /* X flashes with the charge */
extern int charge_level;                /* 1-3: the sparkles' colour, the shot's strength */
extern volatile unsigned char keys_held, keys_held_kbd, keys_held_joy, dash_taps;

/* player.c */
extern void rubble_throw(int x, int y);
extern void buster_charge(struct keys keys, struct keys keys2);
extern void player_hurt(void);
extern void player_climb(struct keys keys, struct keys keys2);
extern void player_air(unsigned keys, unsigned keys2);
extern void player_shot_pose(void);

/* the key bytes as X's routines take them */
union keys_byte {
    unsigned char all;
    struct keys b;
};
extern unsigned char script_keys, script_keys2;  /* the keys while X walks by himself */
extern int probe_w, probe_dx, probe_h, probe_dy;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern int stage, stages_done, frame_count, shot_level, shake_time;
extern short x_posed;
extern int last_x, last_y, last_bottom;   /* X's place the frame before */
extern int game_flags;
extern int sprite_single(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern void camera_update(int push_y);
extern void player_ground(unsigned keys, unsigned keys2);
void player_grabbed(unsigned keys, unsigned keys2);
void buster_sparkles(void);

/* X each frame: the keys (none in a cutscene, the script's when he walks by himself), his
 * state's routine, the map's push and what he hits (spikes, a block overhead), the charge
 * sparkles, shots, falling off a ledge, and splashes and bubbles in water.
 * NOT YET MATCHING by two instructions: for the bubbles' x the original loads X's x into edx,
 * this into esi. */
void player_update(void)
{
    union keys_byte keys, keys2;
    unsigned short status;
    struct frame *frame;
    unsigned short hit;

    frame = player.frame;
    keys.all = keys_held;
    keys2.all = dash_taps;
    if (player.hits <= (short)0)
        player.type = XT_DIE;
    if (player.type == XT_SCENE) {
        keys.all = 0;
        keys2.all = 0;
    } else if (player.type == XT_BEAM_OUT_WALK || player.type == XT_WIN_WALK || player.type == XT_SCRIPTED) {
        keys.all = script_keys;
        keys2.all = script_keys2;
    }
    if (map_attr_at(player.x, player.y, 1).b.water)
        probe_w = 4;
    else
        probe_w = 6;
    probe_dx = -16;
    if (AS_INT(player.state) & X_LIFTED) {
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        probe_h = 2;
        probe_dy = -2;
    } else {
        probe_h = player_speed_limit[1];
        probe_dy = player_speed_limit[0];
    }
    push_x = 0;
    push_y = 0;
    status = player.status.all;
    sprite_single_set = 1;
    if (shooting)
        shooting--;
    if (AS_INT(status) & X_CHARGE)
        buster_charge(keys.b, keys2.b);
    if (AS_INT(player.state) & X_GRABBED)
        player_grabbed(keys.all, keys2.all);
    else if (player.count >= (short)0x30)
        player_hurt();
    else if (AS_INT(status) & X_LADDER)
        player_climb(keys.b, keys2.b);
    else if (AS_INT(status) & X_OFF_GROUND)
        player_air(keys.all, keys2.all);
    else if (shooting > 9)
        player_shot_pose();
    else
        player_ground(keys.all, keys2.all);
    if (player.count > (short)0 && player.count < (short)0x30)
        player_hurt();
    if (player.count != (short)0)
        player.count--;
    if (player.type == XT_TRAPPED) {
        push_x = 0;
        if (push_y < 0)
            push_y = 0;
    }
    if (AS_INT(player.state) & X_HELD) {
        push_x = 0;
        push_y = 0;
        hit = 0;
    } else if ((AS_INT(player.status.all) & X_CLIMBING) || (AS_INT(player.state) & X_GRABBED))
        hit = layer_render(&player, 1, 0);
    else if (AS_INT(player.state) & (X_PULLED | X_LIFTED)) {
        hit = layer_render(&player, 1, 1);
        player.state &= ~(X_PULLED | X_LIFTED);
    } else
        hit = layer_render(&player, 1, 3);
    if ((AS_INT(status) & X_OFF_GROUND) && (AS_INT(hit) & MET_FLOOR)) {
        player.status.all |= X_LANDING;
        player.steps = 0;
        sound_play(SND_LAND);
    }
    if (!(AS_INT(player.flags) & (F_HURT | F_SHIELDED)) && (AS_INT(hit) & (MET_SPIKES | MET_PIT))
        && (!(stages_done & DONE(STAGE_CHILL_PENGUIN)) || stage != STAGE_FLAME_MAMMOTH)) {
        player.flags.hurt = 1;
        if (AS_INT(hit) & MET_PIT)
            player.hits = 0;
        else if (upgrades.body)
            player.hits -= 4;
        else
            player.hits -= 8;
    }
    player.x += push_x;
    player.y += push_y;
    object_set_frame(&player, player.frame);
    if (AS_INT(hit) & MET_BREAKABLE) {
        if (!shake_time)
            shake_time = 15;
        sound_play(SND_THUD);
        if (map_attr_at(player.left, player.top, 1).b.breakable) {
            map_set_block(player.left, player.top, 1, map_get_block(player.left, player.top, 1) + 1);
            rubble_throw(player.left, player.top);
        }
        if (map_attr_at(player.x, player.top, 1).b.breakable) {
            map_set_block(player.x, player.top, 1, map_get_block(player.x, player.top, 1) + 1);
            rubble_throw(player.x, player.top);
        }
        if (map_attr_at(player.right, player.top, 1).b.breakable) {
            map_set_block(player.right, player.top, 1, map_get_block(player.right, player.top, 1) + 1);
            rubble_throw(player.right, player.top);
        }
    }
    camera_update(push_y);
    if ((keys.b.fire_held || player.type == XT_SCENE)
        && (unsigned short)(status & X_CHARGE) == (unsigned short)X_CHARGING)
        buster_sparkles();
    if (player.type != XT_SCENE && !(AS_INT(hit) & MET_FLOOR) && !(AS_INT(player.flags) & F_LANDED)
        && !(AS_INT(player.status.all) & (X_OFF_GROUND | X_CLIMBING)) && !(AS_INT(player.state) & X_HELD)) {
        union attr a;

        a = map_attr_at(player.left, player.bottom + 8, 1);
        if (!((map_attr_at(player.right, player.bottom + 8, 1).all | a.all) & (A_SLOPE | A_SLOPE_KIND
                                                            | A_WALL | A_FLOOR))) {
            player.status.all &= X_CHARGE;
            player.status.all |= X_AIR;
            dash_taps &= DASH_KEY;
        }
    }
    if (player.count == (short)0 && player.flags.hurt) {
        player.state &= X_HURT_LEFT;
        player.facing.all ^= player.state;
        player_hurt();
    }
    if (shooting == 28) {
        shot_level = 4;
        charge_level = 0;
    } else if (shooting == 9) {
        shot_level = charge_level;
        charge_level = 0;
    } else if (weapon == FIRE_WAVE && keys.b.fire_held && charge_level < 3) {
        shot_level = charge_level;
        shooting = 9;
    }
    if (player.type == XT_SCENE && x_posed)
        object_set_frame(&player, frame);
    if (sprite_single_set)
        sprite_single(camera_x, camera_y, &player, player.frame);
    if ((AS_INT(player.status.all) & X_OFF_GROUND) && push_y > 0
        && !map_attr_at(last_x, last_bottom - 1, 1).b.water
        && map_attr_at(player.x, player.bottom - 1, 1).b.water) {
        spawner.x = (player.x + last_x) >> 1;
        spawner.y = (player.bottom - 1) & ~0xF;
        spawner.facing.all = RIGHT;
        object_spawn(&spawner, OBJ_SPLASH);
    } else if ((AS_INT(player.status.all) & X_OFF_GROUND) && push_y < 0
        && map_attr_at(last_x, last_y, 1).b.water
        && !map_attr_at(player.x, player.y, 1).b.water) {
        spawner.x = (player.x + last_x) >> 1;
        spawner.y = last_y & ~0xF;
        spawner.facing.all = RIGHT;
        object_spawn(&spawner, OBJ_SPLASH);
    }
    if (map_attr_at(player.x, player.y - 16, 1).b.water && !(frame_count & 0x3F) && !(game_flags & G_WON)) {
        spawner.x = (player.facing.b.left ? -6 : 6) + player.x;
        spawner.y = player.y - 8;
        spawner.facing.all = RIGHT;
        object_spawn(&spawner, OBJ_BUBBLE);
    }
}

/* 0x80 if a pixel is inside a solid enemy (a platform X stands on or walks into) */
int solid_at(int x, int y)
{
    long i, solid;

    solid = 0;
    for (i = 0; i < enemy_count; i++)
        solid = (enemies[i].flags.solid && x >= enemies[i].left && x <= enemies[i].right
                 && y >= enemies[i].top && y <= enemies[i].bottom) ? 0x80 : solid;
    return solid;
}

/* X shoots: the fire keys taken, and his shooting pose for 9 frames */
void player_shoot(void)
{
    keys_held &= ~K_FIRE;
    keys_held_kbd &= ~K_FIRE;
    keys_held_joy &= ~K_FIRE;
    charge_level = 0;
    shooting = 9;
}

/* a frame swapped for its shooting form while X shoots */
struct frame *shooting_frame(struct frame *frame)
{
    if (shooting > 6)
        return &x_frames[XF_STAND_SHOOT];
    if (shooting > 3)
        return &x_frames[XF_STAND_SHOOT_2];
    if (shooting)
        return &x_frames[XF_STAND_SHOOT];
    return frame;
}

/* the eight places the sparkles start, by pairs (the second of each mirrored), and their moves */
struct sparkle_start { int x, y, aim_x, aim_y; };
extern struct sparkle_start sparkle_starts[8];

/* The buster's charge sparkles: the level from the charge time, the sparkles drawn in round X
 * and moving, two more each other frame, and X's colours flashing every fourth frame. */
void buster_sparkles(void)
{
    long i;
    long n;
    unsigned char r, g, b;

    if (charge_level < 1)
        charge_level = 1;
    if (charge_time >= 120 && charge_level < 2)
        charge_level = 2;
    if (charge_time >= 280 && charge_level < 3 && upgrades.arms)
        charge_level = 3;
    for (i = 0; i < 16; i++) {
        if (sparkles[i].flags.on_screen) {
            if (!(sparkle_time & 1)) {
                sparkles[i].speed_x += sparkles[i].aim_x;
                sparkles[i].speed_y += sparkles[i].aim_y;
                sparkles[i].timer++;
            }
            sparkles[i].x = player.x + sparkles[i].speed_x;
            sparkles[i].y = player.y + sparkles[i].speed_y;
            if (sparkles[i].timer < (short)4) {
                if (charge_level > 2)
                    object_set_frame(&sparkles[i], &fx_frames[sparkles[i].timer + FX_SPARKLE_3]);
                else if (charge_level > 1)
                    object_set_frame(&sparkles[i], &fx_frames[sparkles[i].timer + FX_SPARKLE_2]);
                else if (charge_level > 0)
                    object_set_frame(&sparkles[i], &fx_frames[(sparkles[i].timer >> 1) + FX_SPARKLE]);
            } else
                sparkles[i].flags.on_screen = 0;
        }
    }
    if (sparkle_time < 16 && !(sparkle_time & 1)) {
        n = sparkle_time >> 1;
        sparkles[sparkle_time].flags.on_screen = 1;
        sparkles[sparkle_time].x = player.x + sparkle_starts[n].x;
        sparkles[sparkle_time].y = player.y + sparkle_starts[n].y;
        sparkles[sparkle_time].speed_x = sparkle_starts[n].x;
        sparkles[sparkle_time].speed_y = sparkle_starts[n].y;
        sparkles[sparkle_time].aim_x = sparkle_starts[n].aim_x;
        sparkles[sparkle_time].aim_y = sparkle_starts[n].aim_y;
        sparkles[sparkle_time].facing.all = RIGHT;
        sparkles[sparkle_time].timer = 0;
        if (charge_level > 2)
            object_set_frame(&sparkles[sparkle_time], &fx_frames[FX_SPARKLE_3]);
        else if (charge_level > 1)
            object_set_frame(&sparkles[sparkle_time], &fx_frames[FX_SPARKLE_2]);
        else if (charge_level > 0)
            object_set_frame(&sparkles[sparkle_time], &fx_frames[FX_SPARKLE]);
        sparkles[sparkle_time + 1].flags.on_screen = 1;
        sparkles[sparkle_time + 1].x = player.x - sparkle_starts[n].x;
        sparkles[sparkle_time + 1].y = player.y - sparkle_starts[n].y;
        sparkles[sparkle_time + 1].speed_x = -sparkle_starts[n].x;
        sparkles[sparkle_time + 1].speed_y = -sparkle_starts[n].y;
        sparkles[sparkle_time + 1].aim_x = -sparkle_starts[n].aim_x;
        sparkles[sparkle_time + 1].aim_y = -sparkle_starts[n].aim_y;
        sparkles[sparkle_time + 1].facing.all = RIGHT;
        sparkles[sparkle_time + 1].timer = 0;
        if (charge_level > 2)
            object_set_frame(&sparkles[sparkle_time + 1], &fx_frames[FX_SPARKLE_3]);
        else if (charge_level > 1)
            object_set_frame(&sparkles[sparkle_time + 1], &fx_frames[FX_SPARKLE_2]);
        else if (charge_level > 0)
            object_set_frame(&sparkles[sparkle_time + 1], &fx_frames[FX_SPARKLE]);
    }
    if (++sparkle_time > 19) {
        if (!sparkles[15].flags.on_screen)
            sparkle_time = 0;
        else
            sparkle_time = 16;
    }
    for (i = 0; i < 16; i++)
        if (sparkles[i].flags.on_screen)
            sprite_list_extra(camera_x, camera_y, &sparkles[i], sparkles[i].frame);
    if (!(sparkle_time & 3)) {
        charge_flash = 1;
        if (charge_level < 3)
            palette_get_color(0xAD, &r, &g, &b);
        else
            palette_get_color(0xAA, &r, &g, &b);
        palette_set_color(0x8F, r, g, b);
    } else
        palette_set_band(weapon_bands[weapon], 8, 3);
}

/* X held (by an enemy): slow, losing energy every 128 frames, and he can still shoot */
void player_grabbed(unsigned keys, unsigned keys2)
{
    player_speed_limit[0] = -3;
    player_speed_limit[1] = 3;
    if (!(frame_count & 0x7F)) {
        if (upgrades.body)
            player.hits -= 2;
        else
            player.hits -= 4;
        sound_play(SND_X_HURT);
    }
    if (keys & K_FIRE) {
        player.status.all &= ~(X_CHARGED | X_STANDING);
        player.status.all |= X_CHARGED;
        keys_held &= ~K_FIRE;
        keys_held_kbd &= ~K_FIRE;
        keys_held_joy &= ~K_FIRE;
        shot_level = charge_level;
        charge_level = 0;
    }
    sprite_single_set = 0;
}
