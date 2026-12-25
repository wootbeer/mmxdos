/* The start of the game: from main and the game's loop down to reading files, the timer, the
 * keyboard and object_set_frame. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include "mmx.h"

extern volatile unsigned char keys2_held, keys2_kbd, keys2_joy;

struct scroll {                         /* where a layer is, and may go */
    long x, y;
    long width, height;
    long left_map, right_map;
    long left, right;
};
struct layer {                          /* one of the stage's layers */
    char *blocks;                       /* 16x16 pixels each */
    long block_count;
    short *map;                         /* rows of block numbers */
    struct scroll *scroll;
    int *rows;                          /* where each starts in map */
    int *attributes;
    long attribute_count;
    char *flags, *flags_end;
    long _24;
};
extern struct layer layer[];
extern struct scroll scrolls[];
extern short maps[];
extern int map_rows[][384], attributes[][170];
extern char block_pixels[], block_flags[][0x2A8];
extern short *maps_end;                 /* where the next layer's goes */
extern char *blocks_end, *common_blocks_end;
extern char *attributes_end;
extern char *block_flags_end;
extern int attribute_count;
extern int maps_most, blocks_most, attributes_most, block_flags_most;

extern FILE *game_file;
extern int packed_left;
extern char packed_buffer[0xD000];

extern volatile unsigned ticks_240, ticks, ticks_2;
extern unsigned ticks_3;
extern unsigned charge_time;
extern volatile unsigned special_count;
extern unsigned char timer_half;
extern int timer;
extern short charged, screen_lit;
extern volatile int skip_key;       /* the keyboard interrupt sets it */
extern int player_energy_max;
extern volatile unsigned char scan_code, keys_held_kbd, keys_held_joy, dash_taps;
extern volatile unsigned char keys_held;
extern int game_flags;
extern void (__interrupt __far *keyboard_old)(void);

extern void sound_shutdown(void);
extern void scs_unpack(int layer);
extern char *frs_unpack(struct frame *frames, char *buf, int max, char *colours);
extern int bls_unpack(int layer, int flags, char *colours);
extern void read_controls(void);
extern void keyboard_read(void);
extern char *getcwd(char *buf, int size);
extern int stricmp(const char *a, const char *b);

/* ---- main, and the game's loop ---- */

struct sprite { char _[0x22]; };        /* what sprite_setup fills in */
extern struct sprite sprites_0[], sprites_1[], sprites_top[], sprites_2[], sprites_3[], sprites_4[];
extern int sprite_count_0, sprite_count_1, sprite_count_top, sprite_count_2, sprite_count_3, sprite_count_4;
extern int sprite_single_set;
extern struct layer *layer_table[];
extern struct scroll *stage_scroll;
extern struct frame lit_frames[], fx_frames[], *leap_frames[3];
extern char *load_end, *effects_end, effects_buffer[];
extern int sounds_most;
extern short start_mode, game_on;
extern long clock_now;
extern int lives, stage_part, start_x, beam_floor, restart_x, restart_y;
extern int light, light_next, weapon, shot_level, shake, shake_time, shake_x, shake_y;
extern int stores_count, stores[], weapon_energy[], bit_masks[], hearts_got, tanks_got;
extern int stage, stages_done, frame_count, fade_time, charge_level;
extern struct object player_shots[];
extern short dying, fading, charge_flash, palette_changed, stage_leave, sound_effects_on;
extern int last_x, last_y, last_left, last_top, last_right, last_bottom;
extern unsigned short last_flags;
extern int camera_last_x, camera_last_y;
extern short camera_free, camera_free_y, camera_sliding, camera_sliding_y;
extern int layer2_x, layer2_y;
extern short layer2_shown;
extern int meter_later, weapon_bands[], screen_fine_y;
extern struct object spawner;
extern int back_drift_x, back_drift_y;  /* the clouds behind Storm Eagle's stage */
extern int room_left, room_right, sprites_loaded;
extern char cheats[12][6];              /* key codes */

/* how many frames are left out, by how long the last ones took (in 240ths of a second) */
extern unsigned frame_least, frame_most, frame_average;
extern int frames_timed, frames_run;
extern unsigned time_taken;
extern unsigned char skip_now, skip_even, skip_odd, skip_spare;
extern unsigned rate_drawn, rate_run;

extern int (*stage_load_sprites[])(void);
extern int (*stage_load_boss[])(void);
extern void (*stage_load_maps[])(void);
extern void (*player_types[])(void);

extern void set_mode_13h(void), set_text_mode(void), sound_tables_clear(void), options_load(void);
extern void keyboard_install(void), load_common_assets(void);
extern void picture_show(char *name, int time, int song, int loops);
extern void x_frames_load(int upgrades), weapon_load(int weapon);
extern void opening(void), options_menu(void), ending(void), credits(void);
extern short title_menu(void), load_screen(void);
extern void save_screen(short paused);
extern int stage_select(void);
extern void maverick_intro(void), status_screen(void), weapon_get(void), stage_colours(void),
    weapon_next(void);
extern char *music_load(char *name, int id, char *buf, int max);
extern char *sound_load(char *name, int id, char *buf, int max);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void music_toggle(void), sound_effects_toggle(void);
extern unsigned _bios_timeofday(unsigned cmd, long *time);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int set, int band, int unused);
extern int palette_zones(void);
extern void palette_fade_out(void), palette_glow(int most, int light), palette_dim(int most, int light);
extern void camera_update(int push_y), camera_slide_x(void), camera_slide_y(void);
extern void enemies_update(void), enemies_touch(void), enemies_draw(void), objects_restart(void);
extern void player_update(void), shot_fire(int weapon, int level), shots_update(void);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void weapon_meter(void), meter_draw_later(void);
extern int sprite_list_3(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern void sprite_draw(int camera_x, struct sprite *sprite);
extern void back_draw(int x, int y, int a), layer_draw(int x, int y, int layer, int a);
extern void screen_present(void);
extern void game_loop(void);

#define KEYS_CLEAR_2() \
    scan_code = 0; \
    keys_held &= K_JUMP_HELD | K_FIRE_HELD; \
    keys2_held = 0; \
    keys_held_kbd &= K_JUMP_HELD | K_FIRE_HELD; \
    keys_held_joy &= K_JUMP_HELD | K_FIRE_HELD; \
    keys2_kbd = 0; \
    keys2_joy = 0
#define KEYS_CLEAR() \
    skip_key = 0; \
    KEYS_CLEAR_2()
#define MUSIC(id, file) load_end = music_load(file, id, load_end, (char *)lit_frames - load_end)
#define SOUND(id, file) load_end = sound_load(file, id, load_end, (char *)sound_table - load_end)
#define UPGRADES (*(unsigned short *)&upgrades)

/* skip_key: -1 F10, out of whatever runs; -2 back from a game */
int main(int argc, char **argv)
{
    short choice;
    unsigned rate;

    layer_table[0] = &layer[0];
    layer_table[1] = &layer[1];
    layer_table[2] = &layer[2];
    climb_frames[0] = &x_frames[XF_CLIMB];
    climb_frames[1] = &x_frames[XF_CLIMB + 1];
    climb_frames[2] = &x_frames[XF_CLIMB + 2];
    climb_frames[3] = &x_frames[XF_CLIMB + 3];
    climb_frames[4] = &x_frames[XF_CLIMB + 2];
    climb_frames[5] = &x_frames[XF_CLIMB + 1];
    leap_frames[0] = &x_frames[XF_RUN + 9];
    leap_frames[1] = &x_frames[XF_RUN_SHOOT];
    leap_frames[2] = &x_frames[XF_RUN_SHOOT + 1];
    set_mode_13h();
    light = 0;
    palette_fade_out();
    sound_tables_clear();
    options_load();
    keyboard_install();
    load_common_assets();
    skip_key = 0;
    start_mode = 2;
    picture_show("TRADE.STS", 200, -1, 0);
    if (!skip_key)
        picture_show("RLSGLOGO.STS", 200, -1, 0);
    if (!skip_key)
        picture_show("CAPCOM.STS", 300, -1, 0);
    while (skip_key != -1) {
        x_frames_load(0);
        weapon_load(0);
        music_stop();
        load_end = music_load("TITLE.XMI", 0, song_buffer, 0x5400);
        MUSIC(1, "S_DEMO.XMI");
        MUSIC(2, "PASS.XMI");
        load_end = sound_load("MMX9M.RAW", 48, effects_end, (char *)sound_table - effects_end);
        SOUND(49, "MMX9N.RAW");
        SOUND(50, "MMX9O.RAW");
        SOUND(51, "MMX9P.RAW");
        SOUND(52, "MMX9Q.RAW");
        SOUND(53, "MMX9S.RAW");
        SOUND(54, "MMX9T.RAW");
        SOUND(55, "MMX9U.RAW");
        SOUND(56, "MMX9V.RAW");
        SOUND(57, "MMX9W.RAW");
        SOUND(15, "MMX39.RAW");
        SOUND(17, "MMX38.RAW");
        SOUND(18, "MMX9B.RAW");
        SOUND(16, "MMX10.RAW");
        SOUND(19, "MMX9R.RAW");
        if (load_end - effects_buffer > sounds_most)
            sounds_most = load_end - effects_buffer;
        while (skip_key != -1) {
            if (!skip_key)
                opening();
            if (skip_key == -1)
                continue;
            choice = title_menu();
            if (skip_key != -1)
                skip_key = 0;
            if (choice == (short)4)
                skip_key = -1;
            else if (choice == (short)3) {
                options_menu();
                skip_key = 0;
            } else if (choice == (short)2) {
                if (load_screen())
                    break;
                skip_key = 0;
            } else if (choice == (short)1) {
                lives = -3;
                UPGRADES = 0;
                stages_done = 0;
                hearts_got = 0;
                tanks_got = 0;
                break;
            }
        }
        _bios_timeofday(0, &clock_now);
        srand(clock_now);
        if (skip_key != -1) {
            game_loop();
            if (skip_key == -1)
                skip_key = -2;
            else
                skip_key = 0;
        }
    }
    rate = frame_count * 10000 / ticks;
    set_text_mode();
    game_exit(0);
}

#define SPRITES_DRAW(list, count) \
    for (i = 0; i < count; i++) \
        sprite_draw(camera_x + shake_x, &list[i])

/* one stage after another, until the game's won or left; lives below 1: to the stage select first.
 * NOT YET MATCHING: 4 of 1248 instructions differ, all of them only in a local's stack slot. */
void game_loop(void)
{
    long n;
    unsigned char unbeatable;
    long i;
    int k;
    unsigned char key;
    char typed[12];
    int j;
    long tank;
    unsigned level;

    unbeatable = 0;
    charged = 0;
    stores[0] = 0;
    stores[1] = 0;
    stores[2] = 0;
    stores[3] = 0;
    game_on = 1;
    stage = STAGE_INTRO;
    stages_done &= 0x1FF;
    x_frames_load(UPGRADES & U_ALL);
    weapon_load(0);
    while (game_on && skip_key != -1) {
        if (lives <= 0) {
            game_flags = 0;
            stages_done &= ~DONE_EAGLE_AGAIN;
            lives = -lives;
            i = 0;
            do {
                weapon_energy[i] = 28;
                i++;
            } while (i < 10);
            for (;;) {
                stage = stage_select();
                if (skip_key != -1)
                    break;
                save_screen(1);
                if (skip_key == -1)
                    return;
            }
            maverick_intro();
            x_frames_load(UPGRADES & U_ALL);
            stage_part = 0;
            sprites_loaded = stage_load_sprites[stage]();
        }
        fading = 0;
        light_next = 15;
        for (i = 0; i < 350; i++)
            object_clear(&enemies[i]);
        for (j = 0; j < 5; j++)
            object_clear(&player_shots[j]);
        stage_load_maps[stage]();
        room_left = stage_scroll->left;
        room_right = stage_scroll->right;
        game_flags &= G_HALFWAY | G_AT_BOSS;
        game_flags |= G_CAMERA_JUMPS;
        if (stage > 8 && stage < 13)
            stage_load_sprites[stage]();
        if (game_flags & (G_HALFWAY | G_AT_BOSS)) {           /* half way: 2; at the boss: 4 */
            start_x = restart_x;
            beam_floor = restart_y;
            if (game_flags & G_AT_BOSS) {
                switch (stage) {
                case STAGE_STORM_EAGLE:
                    map_copy_area(0x1A00, 0, 48, 20, 0x1600, 0, 1);
                    stage_scroll->left = 0x1600;
                    stage_scroll->height = 56;
                    break;
                case STAGE_BOOMER_KUWANGER:
                    stage_scroll->left = start_x - 160;
                    stage_scroll->right = start_x + 160;
                    stage_scroll->height = 16;
                    palette_set_band(40, 0, 3);
                    palette_set_band(41, 1, 3);
                    palette_set_band(42, 2, 3);
                    palette_set_band(43, 3, 3);
                    palette_set_band(44, 4, 3);
                    palette_set_band(45, 5, 3);
                    palette_set_band(46, 6, 3);
                    palette_set_band(47, 7, 3);
                    break;
                default:
                    stage_scroll->left = start_x - 160;
                    stage_scroll->right = start_x + 160;
                    break;
                }
            } else {
                switch (stage) {
                case STAGE_INTRO: case STAGE_LAUNCH_OCTOPUS: case STAGE_SPARK_MANDRILL: case STAGE_SIGMA_2:
                    stage_scroll->left = start_x - 160;
                    break;
                case STAGE_BOOMER_KUWANGER:
                    stage_scroll->left = 0x5F0;
                    stage_scroll->right = 0x730;
                    break;
                }
            }
        }
        camera_x = camera_last_x = start_x - 160;
        camera_y = camera_last_y = beam_floor - 136;
        object_clear(&player);
        player.type = XT_BEAM_IN;
        *(short *)&player.flags = 0;
        player.state = 0;
        *(short *)&player.flags = 4;
        player.status.all = 0;
        player_energy_max = 16;
        for (i = 0; i < 13; i++)
            if (hearts_got & bit_masks[i])
                player_energy_max += 2;
        stores_count = 0;
        n = 0;
        for (tank = 0; tank < 13; tank++)
            if (tanks_got & bit_masks[tank]) {
                if (stores[n] > 14)
                    stores[n] = 0;
                n++;
                stores_count++;
            }
        for (i = 0; i < 4; i++)
            if (i >= stores_count)
                stores[i] = 0;
        player.hits = player_energy_max;
        player.speed_x = 0;
        player.speed_y = 0;
        player.timer = 0;
        player.steps = 0;
        player.count = 0;
        player.x = start_x;
        player.y = beam_floor - 136;
        if (player.y < 0)
            player.y = 0;
        player.facing.all = RIGHT;
        object_set_frame(&player, x_frames);
        last_flags = *(unsigned short *)&player.flags;
        last_x = player.x;
        last_y = player.y;
        last_left = player.left;
        last_top = player.top;
        last_right = player.right;
        last_bottom = player.bottom;
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        dying = 0;
        fade_time = 120;
        weapon = BUSTER;
        weapon_load(0);
        charged = 1;
        charge_time = 0;
        palette_changed = 0;
        palette_set_band(0, 8, 3);
        palette_set_band(1, 9, 3);
        palette_set_band(2, 10, 3);
        last_x = 0;
        do                              /* the zones' colours up to where he starts */
            last_x = palette_zones();
        while (last_x != player.x);
        shake_time = 0;
        shake_x = 0;
        shake = 0;
        shake_y = 0;
        camera_sliding = 0;
        camera_sliding_y = 0;
        camera_free = 0;
        camera_free_y = 0;
        camera_update(0);
        camera_free = 1;
        camera_free_y = 1;
        ticks = 0;
        frame_count = 0;
        frames_run = 0;
        frames_timed = 0;
        time_taken = 0;
        skip_spare = 0;
        skip_even = 0;
        skip_odd = 0;
        skip_now = 0;
        *(unsigned char *)&frame_parity = 0;
        n = 0;
        typed[0] = 0;
        stage_leave = 0;
        music_stop();
        music_play(0, 0);
        sound_effects_on = 1;
        KEYS_CLEAR();
        while (fade_time > 0 && !stage_leave) {
            ticks_240 = 0;
            ticks_2 = 0;
            meter_later = 0;
            sprite_count_0 = 0;
            sprite_count_1 = 0;
            sprite_single_set = 0;
            sprite_count_top = 0;
            sprite_count_2 = 0;
            sprite_count_3 = 0;
            sprite_count_4 = 0;
            last_x = player.x;
            last_left = player.left;
            last_right = player.right;
            last_y = player.y;
            last_top = player.top;
            last_bottom = player.bottom;
            last_flags = *(unsigned short *)&player.flags;
            enemies_update();
            camera_last_x = camera_x;
            camera_last_y = camera_y;
            if (unbeatable && player.hits <= 0 && player.type != XT_GONE)
                player.hits = player_energy_max;
            shot_level = -1;
            if (player_types[player.type] != player_update) {
                if (charge_flash & screen_lit)
                    palette_set_band(weapon_bands[weapon], 8, 3);
                charge_flash = 0;
                if (!(game_flags & G_HELD)) {
                    player.status.all &= NOT16(X_CHARGE);
                    charge_time = 0;
                    charge_level = 0;
                }
                if (player.type != XT_FROZEN_2 && player.type != XT_TRAPPED) {
                    *(unsigned short *)&player.flags &= 0xFFDF;
                    player.count = 0;
                }
            }
            player_types[player.type]();
            enemies_touch();
            player.last_left = player.x;
            if (camera_y + 200 < player.top && player.type != XT_GONE) {     /* down a hole */
                player.type = XT_GONE;
                player.hits = 0;
                fade_time = 60;
                sound_play(SND_X_DIES);
            }
            if (shot_level >= 0)
                shot_fire(weapon, shot_level);
            shots_update();
            stage_colours();
            if (camera_sliding)
                camera_slide_x();
            if (camera_sliding_y)
                camera_slide_y();
            enemies_draw();
            objects_restart();
            meter_draw(4, 56, player.hits, player_energy_max, fx_frames);
            weapon_meter();
            meter_draw_later();
            if (unbeatable) {
                spawner.x = camera_x + 288;
                spawner.y = camera_y + 32;
                spawner.facing.all = RIGHT;
                sprite_list_3(camera_x, camera_y, &spawner, &fx_frames[FX_LIFE]);
            }
            frame_count++;
            frames_run++;
            if (shake_time) {
                shake_x = *(unsigned char *)&frame_parity & 2;
                shake_time--;
            } else
                shake_x = 0;
            if (shake) {
                shake_y = *(unsigned char *)&frame_parity & 2;
                shake--;
            } else
                shake_y = 0;
            if (skip_now > (unsigned char)0) {
                time_taken += ticks_240;
                frames_timed++;
                skip_now--;
            } else {
                if ((camera_y & 15) + shake_y > 15 || (camera_y & 15) + shake_y < 0)
                    shake_y = -shake_y;
                screen_fine_y = (camera_y + shake_y) & 15;
                switch (stage) {
                case STAGE_LAUNCH_OCTOPUS: case STAGE_STING_CHAMELEON:
                    back_draw((camera_x + shake_x) / 2, camera_y + shake_y, 0);
                    break;
                case STAGE_STORM_EAGLE:
                    if (player.y < 0x500) {
                        back_drift_x += 2;
                        if (player.x > 0x1600)
                            back_drift_y += 12;
                        else if (player.x > 0x15F0)
                            back_drift_y += 8;
                        else if (player.x > 0x15E0)
                            back_drift_y += 4;
                        else
                            back_drift_y += 2;
                        back_draw(((camera_x + back_drift_x) & 255) + 768,
                                  ((camera_y - back_drift_y) & 255) + 768, 0);
                    } else
                        back_draw((camera_x + shake_x) / 2, (camera_y + shake_y) / 2, 0);
                    break;
                case STAGE_BOOMER_KUWANGER: case STAGE_SIGMA_3:
                    back_draw(camera_x + shake_x, camera_y + shake_y, 0);
                    break;
                default:
                    back_draw((camera_x + shake_x) / 2, (camera_y + shake_y) / 2, 0);
                    break;
                }
                for (k = 0; k < sprite_count_0; k++)
                    sprite_draw(camera_x + shake_x, &sprites_0[k]);
                if (sprite_single_set > 0 && player.flags.list_0)
                    sprite_draw(camera_x + shake_x, sprites_top);
                screen_fine_y = (camera_y + shake_y) & 15;
                layer_draw(camera_x + shake_x, camera_y + shake_y, 1, 0);
                SPRITES_DRAW(sprites_1, sprite_count_1);
                if (sprite_single_set > 0 && !player.flags.list_0)
                    sprite_draw(camera_x + shake_x, sprites_top);
                if (sprite_single_set > 1)
                    for (i = 1; i < sprite_single_set; i++)
                        sprite_draw(camera_x + shake_x, &sprites_top[i]);
                for (i = 0; i < sprite_count_top; i++)
                    sprite_draw(camera_x + shake_x, &sprites_top[i + 1]);
                SPRITES_DRAW(sprites_2, sprite_count_2);
                if (layer2_shown) {
                    screen_fine_y = (camera_y + shake_y) & 15;
                    if (!(game_flags & G_LAYER2_OWN)) {
                        layer2_x = camera_x;
                        layer2_y = camera_y;
                    }
                    if ((layer2_y & 15) + shake_y > 15 || (layer2_y & 15) + shake_y < 0)
                        shake_y = -shake_y;
                    layer2_x += shake_x;
                    layer2_y += shake_y;
                    switch (stage) {
                    case STAGE_LAUNCH_OCTOPUS:
                        if (!(game_flags & G_AT_BOSS))
                            layer_draw((camera_x + frame_count) % 640, layer2_y, 2, 1);
                        break;
                    case STAGE_SIGMA_3:
                        if (player.x >= 0x770 && player.x < 0xC70)
                            layer_draw((camera_x + frame_count) % 640, layer2_y, 2, 1);
                        break;
                    default:
                        layer_draw(layer2_x, layer2_y, 2, 1);
                        break;
                    }
                }
                SPRITES_DRAW(sprites_3, sprite_count_3);
                for (i = 0; i < sprite_count_4; i++)
                    sprite_draw(camera_x, &sprites_4[i]);
                screen_present();
                if (fading && screen_lit && fade_time < 16)
                    palette_glow(fade_time, fade_time);
                else if (!screen_lit || palette_changed || (light_next & 15) != light) {
                    level = light_next & 15;
                    if (!screen_lit) {
                        if (level > light) {
                            level = light + 1;
                            if (light_next < 16)
                                palette_dim(level, level);
                            else if (light_next < 32)
                                palette_glow(level, level);
                            else
                                palette_glow(level, level);
                        } else {
                            if (light_next < 16)
                                palette_dim(level, 15);
                            else if (light_next < 32)
                                palette_glow(level, 15);
                            else
                                palette_glow(level, level);
                            screen_lit = 1;
                        }
                    } else if (light_next < 16)
                        palette_dim(level, 15);
                    else if (light_next < 32)
                        palette_glow(level, 15);
                    else
                        palette_glow(level, level);
                    palette_changed = 0;
                }
                while (ticks_240 < frame_least)
                    ;
                time_taken += ticks_240;
                frames_timed++;
                frame_average = time_taken / frames_timed;
                if (frame_average > frame_most) {
                    if (skip_even != skip_odd)
                        skip_even++;
                    else if (skip_even < (unsigned char)2)
                        skip_odd++;
                } else if (frame_average < frame_least) {
                    if (skip_even != skip_odd)
                        skip_odd--;
                    else if (skip_even > (unsigned char)0)
                        skip_even--;
                }
                frames_timed = 0;
                time_taken = 0;
                (*(unsigned char *)&frame_parity)++;
                if (!(frame_parity & 1))
                    skip_now = skip_even;
                else
                    skip_now = skip_odd;
            }
            key = scan_code;
            switch (key) {
            case 0x0C:                  /* - */
                music_toggle();
                scan_code = 0;
                break;
            case 0x0D:                  /* = */
                sound_effects_toggle();
                scan_code = 0;
                break;
            case 0x44:                  /* F10 */
                skip_key = -1;
                scan_code = 0;
                break;
            case 0x0E:                  /* backspace */
                n = 0;
                typed[0] = 0;
                scan_code = 0;
                break;
            case 0x37:
                scan_code = 0;
                break;
            default:
                if (player.type != XT_PLAY)
                    break;
                if (key && !(char)(key & 0x80) && n < 11) {
                    typed[n] = key;
                    n++;
                    typed[n] = 0;
                }
                if (n == 5) {
                    for (n = 0, i = 0; n < 12; i++, n++)
                        if (!strcmp(cheats[i], typed)) {
                            switch (n) {
                            case 0:
                                UPGRADES ^= U_HELMET;
                                x_frames_load(UPGRADES & U_ALL);
                                break;
                            case 1:
                                UPGRADES ^= U_LEGS;
                                x_frames_load(UPGRADES & U_ALL);
                                break;
                            case 2:
                                UPGRADES ^= U_BODY;
                                x_frames_load(UPGRADES & U_ALL);
                                break;
                            case 3:
                                UPGRADES ^= U_ARMS;
                                x_frames_load(UPGRADES & U_ALL);
                                break;
                            case 4:     /* the stage is beaten */
                                if (stage == STAGE_INTRO)
                                    stages_done |= DONE(STAGE_INTRO);
                                else if (stage == STAGE_LAUNCH_OCTOPUS)
                                    stages_done |= DONE(STAGE_LAUNCH_OCTOPUS);
                                else if (stage == STAGE_CHILL_PENGUIN)
                                    stages_done |= DONE(STAGE_CHILL_PENGUIN);
                                else if (stage == STAGE_ARMORED_ARMADILLO)
                                    stages_done |= DONE(STAGE_ARMORED_ARMADILLO);
                                else if (stage == STAGE_FLAME_MAMMOTH)
                                    stages_done |= DONE(STAGE_FLAME_MAMMOTH);
                                else if (stage == STAGE_STORM_EAGLE)
                                    stages_done |= DONE(STAGE_STORM_EAGLE);
                                else if (stage == STAGE_BOOMER_KUWANGER)
                                    stages_done |= DONE(STAGE_BOOMER_KUWANGER);
                                else if (stage == STAGE_SPARK_MANDRILL)
                                    stages_done |= DONE(STAGE_SPARK_MANDRILL);
                                else if (stage == STAGE_STING_CHAMELEON)
                                    stages_done |= DONE(STAGE_STING_CHAMELEON);
                                else if (stage == STAGE_SIGMA_1)
                                    stages_done |= DONE(STAGE_SIGMA_1);
                                else if (stage == STAGE_SIGMA_2)
                                    stages_done |= DONE(STAGE_SIGMA_2);
                                else if (stage == STAGE_SIGMA_3)
                                    stages_done |= DONE(STAGE_SIGMA_3);
                                else if (stage == STAGE_SIGMA_4)
                                    stages_done |= DONE(STAGE_SIGMA_4);
                                if (stage > 0 && stage < 9)
                                    game_flags |= G_WON;
                            case 5:     /* left */
                                stage_leave = 1;
                                break;
                            case 6:     /* all full */
                                player.hits = player_energy_max;
                                for (j = 1; j < 9; j++)
                                    weapon_energy[j] = 28;
                                for (n = 0; n < stores_count; n++)
                                    stores[n] = 14;
                                n = 6;
                                break;
                            case 7:     /* to the first half-way mark */
                                if (stage > 9)
                                    break;
                                for (n = 0; n < enemy_count; n++)
                                    if (enemies[n].type == 0x5D) {
                                        game_flags |= G_HALFWAY;
                                        if (stage > 0 && stage < 10 && game_flags & G_AT_BOSS) {
                                            game_flags &= NOT16(G_AT_BOSS);
                                            sprites_loaded = stage_load_sprites[stage]();
                                        }
                                        if (stage == STAGE_SIGMA_1)
                                            stages_done |= DONE_ZERO_LEAVES | DONE_VILE_RUNS;
                                        restart_x = enemies[n].spawn_x - 8;
                                        restart_y = enemies[n].spawn_y;
                                        break;
                                    }
                                player.hits = 0;
                                fade_time = 0;
                                n = 7;
                                lives++;
                                break;
                            case 8:     /* to the last, the boss's */
                                for (n = enemy_count - 1; n >= 0; n--)
                                    if (enemies[n].type == 0x5D) {
                                        game_flags |= G_HALFWAY;
                                        if (stage > 0 && stage < 9) {
                                            game_flags |= G_AT_BOSS;
                                            sprites_loaded = stage_load_boss[stage]();
                                        } else if (stage > 8 && stage < 12) {
                                            game_flags |= G_AT_BOSS;
                                            sprites_loaded = stage_load_sprites[stage]();
                                        }
                                        restart_x = enemies[n].spawn_x - 8;
                                        restart_y = enemies[n].spawn_y;
                                        break;
                                    } else if (enemies[n].type == 0x6E) {
                                        game_flags |= G_HALFWAY | G_AT_BOSS;
                                        sprites_loaded = stage_load_boss[stage]();
                                        restart_x = 0x1688;
                                        restart_y = 0;
                                        break;
                                    }
                                player.hits = 0;
                                fade_time = 0;
                                n = 8;
                                lives++;
                                break;
                            case 9:
                                unbeatable ^= 1;
                                break;
                            case 10:    /* everything */
                                lives = 10;
                                for (n = 1; n < 9; n++)
                                    hearts_got |= bit_masks[n];
                                player_energy_max = 32;
                                player.hits = 32;
                                for (n = 1; n < 9; n++)
                                    stages_done |= bit_masks[n];
                                for (j = 1; j < 9; j++)
                                    weapon_energy[j] = 28;
                                tanks_got |= 0xB8;
                                stores_count = 4;
                                stores[0] = 14;
                                stores[1] = 14;
                                stores[2] = 14;
                                stores[3] = 14;
                                UPGRADES |= U_ALL | U_HADOUKEN;
                                x_frames_load(UPGRADES & U_ALL);
                                n = 10;
                                break;
                            case 11:
                                UPGRADES ^= U_HADOUKEN;
                                if (AS_INT(upgrades) & U_HADOUKEN)
                                    UPGRADES |= U_ARMS;
                                x_frames_load(UPGRADES & U_ALL);
                                break;
                            }
                            break;
                        }
                    if (n < 12)
                        sound_play(SND_EXTRA_LIFE);
                    n = 0;
                    typed[0] = 0;
                }
                scan_code = 0;
                break;
            }
            if (player.type == XT_PLAY) {
                if (KEY(keys2_held, K2_WEAPON)) {
                    keys2_held &= ~K2_WEAPON;
                    keys2_kbd &= ~K2_WEAPON;
                    keys2_joy &= ~K2_WEAPON;
                    weapon_next();
                } else if (KEY(keys2_held, K2_STATUS)) {
                    keys2_held &= ~K2_STATUS;
                    keys2_kbd &= ~K2_STATUS;
                    keys2_joy &= ~K2_STATUS;
                    charged = 0;
                    status_screen();
                    charged = 1;
                    frame_count = 0;
                    skip_key = 0;
                }
            }
            if (skip_key == -1) {
                rate_drawn = frames_timed * 14400 / ticks;
                rate_run = frames_run * 14400 / ticks;
                charged = 0;
                save_screen(1);
                charged = 1;
                frame_count = 0;
                if (skip_key == -1)
                    break;
            }
            if (game_flags & G_CAMERA_JUMPS)
                game_flags ^= 0x8000;
        }
        charged = 0;
        sound_effects_on = 0;
        music_set_volume(0, 500);
        palette_fade_out();
        fading = 0;
        light_next = 0;
        if (game_flags & G_WON)
            weapon_get();
        if (stage_leave) {
            if (!(stages_done & DONE(STAGE_SIGMA_4)))
                save_screen(0);
            lives = -lives;
        } else {
            lives--;
            if (lives <= 0)
                lives = -3;
        }
        if (stages_done & DONE(STAGE_SIGMA_4)) {
            ending();
            if (skip_key != -1)
                credits();
            return;
        }
    }
}

/* back to DOS */
void game_exit(int code)
{
    sound_shutdown();
    _dos_setvect(9, keyboard_old);
    exit(code);
}

void object_clear(struct object *obj)
{
    memset(obj, 0, sizeof *obj);
}

/* the game runs only from where it was installed */
void install_check(void)
{
    char there[81], here[81];
    long i;

    game_file = fopen("\\CPXPC001.HPF", "rb");
    if (game_file) {
        i = fread(there, 1, 80, game_file);
        there[i] = 0;
        fclose(game_file);
        while (i > 0)
            there[--i] += 10;
        getcwd(here, 81);
        if (!stricmp(there, here))
            return;
    }
    set_text_mode();
    game_exit(-1);
}

/* a file into packed_buffer; no file, no game */
void open_game_file(char *name)
{
    game_file = fopen(name, "rb");
    if (!game_file) {
        set_text_mode();
        puts(name);
        wait_key_or_time();
        game_exit(-1);
    } else {
        packed_left = fread(packed_buffer, 1, sizeof packed_buffer, game_file);
        fclose(game_file);
    }
}

/* a layer's map; flag 0x80: the first of a stage's */
void load_stage_map(char *name, int n, int flags)
{
    char path[20];

    strcpy(path, "LVL\\");
    strcat(path, name);
    open_game_file(path);
    if (AS_INT(flags) & 0x80)
        maps_end = maps;
    layer[n].map = maps_end;
    layer[n].scroll = &scrolls[n];
    layer[n].rows = map_rows[n];
    scs_unpack(n);
    if (maps_end - maps > maps_most)
        maps_most = maps_end - maps;
}

char *load_sprite_file(char *name, struct frame *frames, char *buf, int max, char *colours)
{
    char path[20];

    strcpy(path, "FRS\\");
    strcat(path, name);
    open_game_file(path);
    return frs_unpack(frames, buf, max, colours);
}

/* a layer's blocks; flag 0x80: the first of a stage's */
void load_stage_blocks(char *name, int n, int flags, char *colours)
{
    char path[20];
    long count;

    strcpy(path, "LVL\\");
    strcat(path, name);
    open_game_file(path);
    if (flags & 0x80) {
        blocks_end = block_pixels;
        attributes_end = (char *)attributes;
        block_flags_end = block_flags[0];
    }
    if (n == 2)
        blocks_end = common_blocks_end;
    layer[n].blocks = blocks_end;
    layer[n].attributes = attributes[n];
    layer[n].flags = block_flags[n];
    layer[n].flags_end = block_flags[n];
    count = bls_unpack(n, (unsigned char)(flags & 0x7F), colours);
    layer[n].block_count = count;
    layer[n].flags_end += count;
    layer[n].attribute_count = attribute_count;
    if (blocks_end - block_pixels > blocks_most)
        blocks_most = blocks_end - block_pixels;
    if (attributes_end - (char *)attributes > attributes_most)
        attributes_most = attributes_end - (char *)attributes;
    if (block_flags_end - block_flags[0] > block_flags_most)
        block_flags_most = block_flags_end - block_flags[0];
}

/* a layer with another's blocks */
void copy_layer(int to, int from)
{
    layer[to].blocks = layer[from].blocks;
    layer[to].block_count = layer[from].block_count;
    layer[to].attribute_count = layer[from].attribute_count;
    layer[to].attributes = layer[from].attributes;
    layer[to].flags = layer[from].flags;
    layer[to].flags_end = layer[from].flags_end;
}

extern int AILCALL AIL_register_timer(void (*fn)(void));
extern void AILCALL AIL_set_timer_frequency(int timer, unsigned hertz);
extern void AILCALL AIL_start_timer(int timer);

void timer_tick(void);

void timer_start(void)
{
    timer = AIL_register_timer(timer_tick);
    AIL_set_timer_frequency(timer, 240);
    AIL_start_timer(timer);
}

/* 240 times a second */
void timer_tick(void)
{
    ticks_240++;
    timer_half ^= 1;
    if (timer_half) {
        ticks++;
        ticks_2++;
        ticks_3++;
        if (ticks_3 > 32)
            dash_taps &= ~0xF;
        if (charged && screen_lit && !(AS_INT(game_flags) & G_HELD)) {
            charge_time++;
            if (charge_time > 967)
                charge_time = 960;
        }
        if (!(ticks & 3)) {
            read_controls();
            if (scan_code == (unsigned char)0x44)       /* F10 */
                skip_key = -1;
            else if ((KEY(keys_held_kbd, K_FIRE) || KEY(keys_held_joy, K_FIRE)) && skip_key != -1)
                skip_key = -2;
            else if ((KEY(keys_held_kbd, K_JUMP) || KEY(keys_held_joy, K_JUMP)) && skip_key != -1)
                skip_key = -3;
           
            /* the special shot's: down, down and forwards, forwards */
#define DIRECTIONS (unsigned char)(keys_held & (K_RIGHT | K_LEFT | K_DOWN | K_UP))
#define FIRE (KEY(keys_held, K_FIRE_HELD))
            if (special_count <= 0) {
                if (DIRECTIONS == (unsigned char)4)
                    special_count = 1;
            } else if (!(AS_INT(upgrades) & U_HADOUKEN) || player.hits < player_energy_max)
                special_count = 0;
            else {
                if (special_count < 16) {
                    if (FIRE)
                        special_count = 0;
                    else if (AS_INT(player.facing) & LEFT) {
                        if (DIRECTIONS == (unsigned char)2)
                            special_count = 32;
                        else if (KEY(keys_held, K_LEFT) && !KEY(keys_held, K_UP))
                            special_count = 16;
                        else if (DIRECTIONS == (unsigned char)4 && special_count < 15)
                            special_count++;
                        else
                            special_count = 0;
                    } else {
                        if (DIRECTIONS == (unsigned char)1)
                            special_count = 32;
                        else if (KEY(keys_held, K_RIGHT) && !KEY(keys_held, K_UP))
                            special_count = 16;
                        else if (DIRECTIONS == (unsigned char)4 && special_count < 15)
                            special_count++;
                        else
                            special_count = 0;
                    }
                } else if (special_count < 32) {
                    if (FIRE)
                        special_count = 0;
                    else if (AS_INT(player.facing) & LEFT) {
                        if (DIRECTIONS == (unsigned char)2)
                            special_count = 32;
                        else if (KEY(keys_held, K_LEFT) && !KEY(keys_held, K_UP) && special_count < 31)
                            special_count++;
                        else
                            special_count = 0;
                    } else {
                        if (DIRECTIONS == (unsigned char)1)
                            special_count = 32;
                        else if (KEY(keys_held, K_RIGHT) && !KEY(keys_held, K_UP) && special_count < 31)
                            special_count++;
                        else
                            special_count = 0;
                    }
                } else if (AS_INT(player.facing) & LEFT) {
                    if (DIRECTIONS == (unsigned char)2 && special_count < 47)
                        special_count++;
                    else
                        special_count = 0;
                } else if (DIRECTIONS == (unsigned char)1 && special_count < 47)
                    special_count++;
                else
                    special_count = 0;
            }
        }
    }
}

void __interrupt __far keyboard_isr(void);

void keyboard_install(void)
{
    keyboard_old = _dos_getvect(9);
    _dos_setvect(9, keyboard_isr);
}

void __interrupt __far keyboard_isr(void)
{
    keyboard_read();
}

int wait_key_or_time(void)
{
    unsigned char key;
    unsigned start;
    long nothing;

    start = ticks;
    key = keys_held;
    while (key == keys_held && ticks - start < 200)
        ;
    return nothing;
}

#define SET(side, sign, from) { \
    long n; \
    n = from; \
    obj->side = at sign n; \
}
/* an object's frame: its hitboxes go with it, turned when it faces left */
void object_set_frame(struct object *obj, struct frame *frame)
{
    long at;

    obj->frame = frame;
    at = obj->y;
    SET(top, +, frame->top);
    SET(bottom, +, frame->bottom);
    SET(points[2], +, frame->points[2]);
    SET(points[3], +, frame->points[3]);
    SET(points[5], +, frame->points[5]);
    SET(points[7], +, frame->points[7]);
    SET(points[9], +, frame->points[9]);
    SET(points[11], +, frame->points[11]);
    at = obj->x;
    if (AS_INT(obj->facing) & LEFT) {
        SET(left, -, frame->right);
        SET(right, -, frame->left);
        SET(points[0], -, frame->points[1]);
        SET(points[1], -, frame->points[0]);
        SET(points[4], -, frame->points[4]);
        SET(points[6], -, frame->points[6]);
        SET(points[8], -, frame->points[8]);
        SET(points[10], -, frame->points[10]);
    } else {
        SET(left, +, frame->left);
        SET(right, +, frame->right);
        SET(points[0], +, frame->points[0]);
        SET(points[1], +, frame->points[1]);
        SET(points[4], +, frame->points[4]);
        SET(points[6], +, frame->points[6]);
        SET(points[8], +, frame->points[8]);
        SET(points[10], +, frame->points[10]);
    }
}

/* ---- palettes ---- */

struct palette_zone_y { int y, from, to; short down, up; };
struct palette_zone_x { int x; short right, left; };
extern struct { int count; struct palette_zone_y at[4]; } palette_zones_y[];
extern struct { int count; struct palette_zone_x at[8]; } palette_zones_x[];
extern int stage, stages_done;
extern int last_x, last_y;
extern struct rgb { unsigned char r, g, b; } palette[256], palette_now[256], palette_kept[256],
    palette_sets[][16];
extern short palette_changed;
extern void palette_set_band(int set, int band, int unused);
#define ON ((unsigned)stage >= 0 ? 3 : 0)        /* always 3, but the compiler shows a test was there */

/* the bands to change as X crosses one of the stage's lines; where he crossed it */
int palette_zones(void)
{
    short set;
    long at;
    long n;
    long count;
    long count2;
    short down;
    long i;
    short one, up, other;
    long to, from;
    long crossed;

    set = 0;
    crossed = player.x;
    count = palette_zones_x[stage].count;
    for (i = 0; i < count; i++) {
        at = palette_zones_x[stage].at[i].x;
        one = palette_zones_x[stage].at[i].right & 0xFFFF;
        other = palette_zones_x[stage].at[i].left & 0xFFFF;
        if (at > last_x && at <= player.x) {
            set = one;
            crossed = at;
            break;
        }
        if (at <= last_x && at > player.x) {
            set = other;
            break;
        }
    }
    if (!set) {
        count2 = palette_zones_y[stage].count;
        for (i = 0; i < count2; i++) {
            at = palette_zones_y[stage].at[i].y;
            from = palette_zones_y[stage].at[i].from;
            to = palette_zones_y[stage].at[i].to;
            down = palette_zones_y[stage].at[i].down;
            up = palette_zones_y[stage].at[i].up & 0xFFFF;
            if (player.x >= from && player.x <= to) {
                if (at > last_y && at <= player.y) {
                    set = down;
                    crossed = at;
                    break;
                }
                if (at <= last_y && at > player.y) {
                    set = up;
                    break;
                }
            }
        }
    }
    switch (set) {
    case 3:
    case 6:
        palette_set_band(0x2A, 5, ON);
        palette_set_band(0x2B, 6, ON);
        palette_set_band(0x2C, 7, ON);
        break;
    case 1:
        palette_set_band(0x2C, 7, ON);
        break;
    case 4:
        palette_set_band(0x25, 5, ON);
        palette_set_band(0x26, 6, ON);
        palette_set_band(0x2C, 7, ON);
        break;
    case 5:
        palette_set_band(0x25, 5, ON);
        palette_set_band(0x28, 6, ON);
        palette_set_band(0x29, 7, ON);
        break;
    case 7:
        palette_set_band(0x2B, 1, ON);
        palette_set_band(0x29, 5, ON);
        palette_set_band(0x27, 7, ON);
        break;
    case 10:
        palette_set_band(0x29, 5, ON);
        palette_set_band(0x27, 7, ON);
        break;
    case 2:
        palette_set_band(0x27, 7, ON);
        break;
    case 8:
        palette_set_band(0x21, 1, ON);
        palette_set_band(0x25, 5, ON);
        palette_set_band(0x27, 7, ON);
        break;
    case 9:
        palette_set_band(0x2C, 5, ON);
        palette_set_band(0x2D, 7, ON);
        break;
    case 11:
        palette_set_band(0x28, 2, ON);
        palette_set_band(0x29, 4, ON);
        palette_set_band(0x2A, 6, ON);
        palette_set_band(0x2B, 7, ON);
        break;
    case 12:
        palette_set_band(0x28, 2, ON);
        palette_set_band(0x2C, 4, ON);
        palette_set_band(0x2E, 6, ON);
        palette_set_band(0x2F, 7, ON);
        break;
    case 64:
        palette_set_band(0x22, 2, 3);
        palette_set_band(0x24, 4, 3);
        palette_set_band(0x26, 6, 3);
        palette_set_band(0x27, 7, 3);
        break;
    case 13:
        palette_set_band(0x38, 2, ON);
        palette_set_band(0x29, 5, ON);
        palette_set_band(0x3C, 6, ON);
        break;
    case 14:
        palette_set_band(0x22, 2, ON);
        palette_set_band(0x25, 5, ON);
        palette_set_band(0x26, 6, ON);
        break;
    case 15:
        if (stages_done & DONE(STAGE_CHILL_PENGUIN)) {
            palette_set_band(0x30, 1, ON);
            palette_set_band(0x32, 2, ON);
            palette_set_band(0x34, n, n = ON);
            palette_set_band(0x31, 5, ON);
            palette_set_band(0x33, 6, ON);
        break;
        }
dark:
            palette_set_band(0x28, 5, ON);
            palette_set_band(0x26, 6, ON);
        break;
    case 16:
        if (stages_done & DONE(STAGE_CHILL_PENGUIN)) {
            palette_set_band(0x30, 1, ON);
            palette_set_band(0x32, 2, ON);
            palette_set_band(0x34, n, n = ON);
            palette_set_band(0x35, 5, ON);
            palette_set_band(0x36, 6, ON);
        } else {
            palette_set_band(0x2C, 5, ON);
            palette_set_band(0x2B, 6, ON);
        }
        break;
    case 17:
        if (stages_done & DONE(STAGE_CHILL_PENGUIN)) {
            palette_set_band(0x32, 2, ON);
            palette_set_band(0x28, 5, ON);
            palette_set_band(0x33, 6, ON);
        } else {
            goto dark;
        }
        break;
    case 18:
        palette_set_band(0x2F, 2, ON);
        palette_set_band(0x3B, 6, ON);
        palette_set_band(0x2E, 7, ON);
        break;
    case 19:
        palette_set_band(0x22, 2, ON);
        palette_set_band(0x26, 6, ON);
        palette_set_band(0x27, 7, ON);
        break;
    case 65:
        palette_set_band(0x20, 0, 3);
        palette_set_band(0x21, 1, 3);
        palette_set_band(0x22, 2, 3);
        palette_set_band(0x23, 3, 3);
        palette_set_band(0x24, 4, 3);
        palette_set_band(0x25, 5, 3);
        palette_set_band(0x26, 6, 3);
        palette_set_band(0x27, 7, 3);
        break;
    case 66:
        palette_set_band(0x28, 0, 3);
        palette_set_band(0x29, 1, 3);
        palette_set_band(0x2A, 2, 3);
        palette_set_band(0x2B, 3, 3);
        palette_set_band(0x2C, 4, 3);
        palette_set_band(0x2D, 5, 3);
        palette_set_band(0x2E, 6, 3);
        palette_set_band(0x2F, 7, 3);
        break;
    case 20:
        if (stages_done & DONE(STAGE_STORM_EAGLE)) {
            palette_set_band(0x38, 2, ON);
            palette_set_band(0x3A, n, n = (int)ON);
            palette_set_band(0x27, 7, ON);
        } else {
            palette_set_band(0x27, 7, ON);
        }
        break;
    case 21:
        if (stages_done & DONE(STAGE_STORM_EAGLE)) {
            palette_set_band(0x38, 2, 3);
            palette_set_band(0x23, 3, 3);
            palette_set_band(0x27, 7, 3);
        } else {
            palette_set_band(0x27, 7, 3);
        }
        break;
    case 22:
        if (!(stages_done & DONE(STAGE_STORM_EAGLE))) {
            palette_set_band(0x22, 2, 3);
            palette_set_band(0x2D, 7, 3);
        } else {
            palette_set_band(0x38, 2, 3);
            palette_set_band(0x23, 3, 3);
            palette_set_band(0x2D, 7, 3);
        }
        break;
    case 23:
        if (!(stages_done & DONE(STAGE_STORM_EAGLE))) {
            palette_set_band(0x2A, 2, 3);
            palette_set_band(0x26, 6, 3);
            palette_set_band(0x2D, 7, 3);
        } else {
            palette_set_band(0x39, 2, 3);
            palette_set_band(0x23, 3, 3);
            palette_set_band(0x26, 6, 3);
            palette_set_band(0x2D, 7, 3);
        }
        break;
    case 24:
        if (!(stages_done & DONE(STAGE_STORM_EAGLE))) {
            palette_set_band(0x2A, 2, 3);
            palette_set_band(0x2E, 6, 3);
            palette_set_band(0x2F, 7, 3);
        } else {
            palette_set_band(0x39, 2, 3);
            palette_set_band(0x23, 3, 3);
            palette_set_band(0x2E, 6, 3);
            palette_set_band(0x2F, 7, 3);
        }
        break;
    case 25:
        palette_set_band(0x22, 2, 3);
        palette_set_band(0x24, 4, 3);
        palette_set_band(0x25, 5, 3);
        palette_set_band(0x26, 6, 3);
        palette_set_band(0x27, 7, 3);
        break;
    case 26:
        palette_set_band(0x28, 2, 3);
        palette_set_band(0x23, 3, 3);
        palette_set_band(0x29, 4, 3);
        palette_set_band(0x2A, 5, 3);
        palette_set_band(0x2B, 6, 3);
        palette_set_band(0x2C, 7, 3);
        break;
    case 27:
        palette_set_band(0x2D, 2, 3);
        palette_set_band(0x2E, 3, 3);
        palette_set_band(0x2F, 5, 3);
        break;
    case 28:
        palette_set_band(0x20, 5, 3);
        break;
    case 32:
        palette_set_band(0x23, 3, 3);
        palette_set_band(0x25, 5, 3);
        palette_set_band(0x26, 6, 3);
        palette_set_band(0x27, 7, 3);
        break;
    case 33:
        palette_set_band(0x2D, 3, 3);
        palette_set_band(0x2E, 5, 3);
        palette_set_band(0x2F, 6, 3);
        palette_set_band(0x2A, 7, 3);
        break;
    case 34:
        palette_set_band(0x2D, 3, 3);
        palette_set_band(0x24, 4, 3);
        palette_set_band(0x2E, 5, 3);
        palette_set_band(0x2F, 6, 3);
        palette_set_band(0x2A, 7, 3);
        break;
    case 35:
        palette_set_band(0x25, 5, 3);
        palette_set_band(0x27, 7, 3);
        break;
    case 36:
        palette_set_band(0x2E, 5, 3);
        palette_set_band(0x2A, 7, 3);
        break;
    case 37:
        palette_set_band(0x23, 3, 3);
        palette_set_band(0x2F, 5, 3);
        palette_set_band(0x26, 6, 3);
        palette_set_band(0x2A, 7, 3);
        break;
    case 38:
        palette_set_band(0x2C, 3, 3);
        palette_set_band(0x24, 4, 3);
        palette_set_band(0x2B, 6, 3);
        break;
    case 39:
        palette_set_band(0x2D, 4, 3);
        break;
    case 40:
        palette_set_band(0x25, 5, 3);
        break;
    case 41:
        palette_set_band(0x2D, 5, 3);
        break;
    }
    return crossed;
}

void palette_get_color(int i, unsigned char *r, unsigned char *g, unsigned char *b)
{
    *r = palette_now[i].r;
    *g = palette_now[i].g;
    *b = palette_now[i].b;
}

void palette_set_color(int i, unsigned char r, unsigned char g, unsigned char b)
{
    palette[i].r = r;
    palette[i].g = g;
    palette[i].b = b;
    palette_changed = 1;
}

/* a set's 16 colours into a band; set -1: black */
void palette_set_band(int set, int band, int unused)
{
    long i;

    if (set >= 0) {
        for (i = 0; i < 16; i++) {
            palette[band * 16 + i].r = palette_sets[set][i].r;
            palette[band * 16 + i].g = palette_sets[set][i].g;
            palette[band * 16 + i].b = palette_sets[set][i].b;
        }
    } else {
        for (i = 0; i < 16; i++) {
            palette[band * 16 + i].r = 0;
            palette[band * 16 + i].g = 0;
            palette[band * 16 + i].b = 0;
        }
    }
    palette_changed = 1;
}

/* ---- the camera ---- */

extern int camera_last_x, camera_last_y, camera_target_x, camera_target_y;
extern short camera_free, camera_free_y, camera_sliding, camera_sliding_y;
#define SCROLL layer[1].scroll
extern struct camera_areas {
    long count;
    struct { int from, to, least, most; } at[13];
} camera_areas_x[], camera_areas_y[];
extern int sprite_single(int camera_x, int camera_y, struct object *obj, struct frame *frame);
#define ABS(x) ((x) < 0 ? -(x) : (x))

/* after X, 10 pixels a frame at most */
void camera_follow_x(void)
{
    long x, away;

    x = player.x - 160;
    away = x - camera_x;
    if (away > 10)
        camera_x += 10;
    else if (away < -10)
        camera_x -= 10;
    else
        camera_x = x;
}

/* after X, by his speed (push_y) */
void camera_follow_y(int push_y)
{
    long to, d, away;

    if (player.bottom < camera_y + 96 && !(game_flags & G_CAMERA_JUMPS)) {
        away = player.bottom - 96 - camera_y;
        if (away > ABS(push_y))
            camera_y += 4;
        else if (away < -ABS(push_y))
            camera_y -= 4;
        else
            camera_y = player.bottom - 96;
    } else if (player.bottom > camera_y + 160 && !(game_flags & G_CAMERA_JUMPS)) {
        away = player.bottom - 160 - camera_y;
        if (away > ABS(push_y))
            camera_y += 4;
        else if (away < -ABS(push_y))
            camera_y -= 4;
        else
            camera_y = player.bottom - 160;
    } else if (!(AS_INT(player.status) & X_OFF_GROUND)) {
        to = player.bottom - 136;
        d = to - camera_y;
        if (d > 4)
            camera_y += 4;
        else if (d < -4)
            camera_y -= 4;
        else
            camera_y = to;
    }
}

/* to camera_target_x, 4 pixels a frame */
void camera_slide_x(void)
{
    if (camera_x > camera_target_x) {
        camera_x -= 4;
        if (camera_x <= camera_target_x) {
            camera_x = camera_target_x;
            camera_sliding = 0;
        }
    } else if (camera_x < camera_target_x) {
        camera_x += 4;
        if (camera_x >= camera_target_x) {
            camera_x = camera_target_x;
            camera_sliding = 0;
        }
    } else
        camera_sliding = 0;
    sprite_single(camera_x, camera_y, &player, player.frame);
}

void camera_slide_y(void)
{
    if (camera_y > camera_target_y) {
        camera_y -= 4;
        if (camera_y <= camera_target_y) {
            camera_y = camera_target_y;
            camera_sliding_y = 0;
        }
    } else if (camera_y < camera_target_y) {
        camera_y += 4;
        if (camera_y >= camera_target_y) {
            camera_y = camera_target_y;
            camera_sliding_y = 0;
        }
    } else
        camera_sliding_y = 0;
    sprite_single(camera_x, camera_y, &player, player.frame);
}

/* where a stage's area depends on more than X's height */
void camera_area_x(int *least, int *most, int from, int to)
{
    switch (stage) {
    case STAGE_BOOMER_KUWANGER:
        if (player.y >= 0x1160 && player.y <= 0x11FF && player.x <= 0x500)
            *most = 0x500;
        else if (AS_INT(game_flags) & G_AT_BOSS) {
            *least = SCROLL->left;
            *most = SCROLL->right;
        } else if (AS_INT(game_flags) & G_HALFWAY && player.y >= 0x450)
            *least = 0x5F0;
        break;
    case STAGE_SIGMA_1:
        if (from == 0x400) {
            if (player.x < 0x900)
                *most = 0x900;
            else if (player.x < 0xEC0) {
                *least = SCROLL->left;
                *most = SCROLL->right;
            } else
                *least = SCROLL->left;
        }
        break;
    case STAGE_SIGMA_2:
        if (from == 0x500) {
            if (player.x < 0x600)
                *most = 0x600;
            else if (player.x < 0xD00) {
                *least = SCROLL->left;
                *most = SCROLL->right;
            } else
                *least = SCROLL->left;
        } else if (from == 0x200) {
            if (player.x >= 0xE40) {
                *least = SCROLL->left;
                *most = SCROLL->right;
            }
        }
        break;
    case STAGE_SIGMA_3:
        if (from == 0x200) {
            if (player.x < 0x140)
                *most = 0x140;
            else if (player.x < 0xA00) {
                *least = 0x750;
                *most = 0xA00;
            } else if (player.x < 0xB30) {
                *least = SCROLL->left;
                *most = SCROLL->right;
            } else if (player.y < 0x280)
                *least = 0xB30;
            else
                *least = SCROLL->left;
        } else if (from == 0x100) {
            if (player.x < 0x140)
                *most = 0x140;
            else if (player.x < 0x270) {
                *least = SCROLL->left;
                *most = SCROLL->right;
            } else if (player.x < 0x3B0 && player.y >= 0x170) {
                *least = SCROLL->left;
                *most = 0x3B0;
            } else if (player.x < 0x3B0) {
                *least = 0x270;
                *most = 0x3B0;
            } else if (player.x < 0x620) {
                *least = SCROLL->left;
                *most = 0x620;
            } else if (player.x < 0x750) {
                *least = SCROLL->left;
                *most = SCROLL->right;
            } else if (player.x < 0x890 && player.y >= 0x1C0) {
                *least = 0x750;
                *most = 0x890;
            } else if (player.x < 0x890) {
                *least = SCROLL->left;
                *most = 0x890;
            } else if (player.x < 0xC70 && player.y >= 0x1C0) {
                *least = 0xB30;
                *most = 0xC70;
            } else if (player.x < 0xF40) {
                *least = 0xB30;
                *most = 0xF40;
            } else {
                *least = SCROLL->left;
                *most = SCROLL->right;
            }
        } else if (from == 0xB0) {
            if (player.x < 0x3B0)
                *most = 0x3B0;
            else
                *least = 0x4E0;
        } else if (from == 0) {
            if (player.x < 0x3B0)
                *most = 0x3B0;
            else if (player.x < 0x4E0) {
                *least = SCROLL->left;
                *most = SCROLL->right;
            } else
                *least = SCROLL->left;
        }
        break;
    }
}

void camera_area_y(int *least, int *most, int from, int to)
{
    switch (stage) {
    case STAGE_BOOMER_KUWANGER:
        if (AS_INT(game_flags) & G_AT_BOSS) {
            SCROLL->height = 16;
            *least = 16;
            *most = 216;
        }
        break;
    }
}

/* the camera after X, within the stage's areas */
void camera_update(int push_y)
{
    long i, count;
    long from, to, least, most;

    if (camera_free)
        camera_follow_x();
    count = camera_areas_x[stage].count;
    for (i = 0; i < count; i++) {
        from = camera_areas_x[stage].at[i].from;
        to = camera_areas_x[stage].at[i].to;
        if (player.y >= from && player.y <= to) {
            least = camera_areas_x[stage].at[i].least;
            most = camera_areas_x[stage].at[i].most;
            camera_area_x(&least, &most, from, to);
            if (camera_x < least) {
                if (camera_last_x < least && !(game_flags & G_CAMERA_JUMPS)) {
                    camera_x = camera_last_x + 8;
                    if (camera_x >= least) {
                        SCROLL->left = least;
                        camera_x = least;
                    }
                } else {
                    SCROLL->left = least;
                    camera_x = least;
                }
            } else
                SCROLL->left = least;
            if (camera_x + 320 > most) {
                if (camera_last_x + 320 > most && !(game_flags & G_CAMERA_JUMPS)) {
                    camera_x = camera_last_x - 8;
                    if (most - 320 >= camera_x) {
                        SCROLL->right = most;
                        camera_x = most - 320;
                    }
                } else {
                    SCROLL->right = most;
                    camera_x = most - 320;
                }
            } else
                SCROLL->right = most;
            break;
        }
    }
    if (!camera_sliding) {
        if (scrolls[1].right - 320 < camera_x)
            camera_x = scrolls[1].right - 320;
        if (camera_x < scrolls[1].left)
            camera_x = scrolls[1].left;
    }
    if (camera_x < 0)
        camera_x = 0;
    if (camera_free_y)
        camera_follow_y(push_y);
    count = camera_areas_y[stage].count;
    for (i = 0; i < count; i++) {
        least = camera_areas_y[stage].at[i].from;
        most = camera_areas_y[stage].at[i].to;
        if (player.x >= least && player.x <= most) {
            from = camera_areas_y[stage].at[i].least;
            to = camera_areas_y[stage].at[i].most;
            camera_area_y(&from, &to, least, most);
            if (camera_y < from) {
                if (camera_last_y < from && !(game_flags & G_CAMERA_JUMPS)) {
                    camera_y = camera_last_y + 6;
                    if (camera_y >= from)
                        camera_y = from;
                } else
                    camera_y = from;
            }
            if (camera_y + 200 > to) {
                if (camera_last_y + 200 > to && !(game_flags & G_CAMERA_JUMPS)) {
                    camera_y = camera_last_y - 6;
                    if (to - 200 >= camera_y)
                        camera_y = to - 200;
                } else
                    camera_y = to - 200;
            }
            break;
        }
    }
    if (!camera_sliding_y) {
        if (camera_y > scrolls[1].height)
            camera_y = scrolls[1].height;
    }
    if (camera_y < 0)
        camera_y = 0;
}

/* ---- the stage select ---- */

extern int sprite_setup(int camera_x, int camera_y, struct object *obj, struct frame *frame, void *out);
extern void sprite_draw(int camera_x, void *sprite);
extern void screen_present(void);
extern void wait_vretrace(void);
extern void palette_fade_in(void);
extern void palette_fade_out(void);
extern void palette_dim(int most, int light);
extern void palette_glow(int most, int light);
extern void picture_read(char *to, int a);
extern void picture_draw(char *from, int a);
extern char *music_load(char *name, int id, char *buf, int max);
extern char *sound_load(char *name, int id, char *buf, int max);
extern void music_play(int song, int loops);
extern void music_set_volume(int volume, int ms);
extern void music_fade(int volume, int ms);
extern void music_unfade(int ms);
extern void music_stop(void);
extern void wait_ticks(int n, short no_skip);
extern char *load_end, *effects_end;
extern char sprite_memory[], sprite_memory_end[];
extern struct frame lit_frames[], x_frames[];
extern int screen_fine_y;

extern struct { int x, y, item; } select_cells[4][4];   /* 1-8 a stage; -1 to -3 the pages; -4 the end */
extern struct { int x, y; } select_dots[8];             /* a stage's place on the map */
extern char *boss_texts[8][10];
extern struct object select_dot, select_button, select_portrait, select_corner;
extern int select_column, select_row;
extern int select_x, select_y, select_item;
extern int select_stage;                /* the last one pointed at */
extern int select_glow, select_frames;
extern short select_portrait_new;

#define SPRITE(o) \
    sprite_setup(camera_x, camera_y, &o, o.frame, sprites_top); \
    sprite_draw(camera_x, sprites_top)
#define SPRITE_1(o) \
    sprite_setup(camera_x, camera_y, &o, o.frame, sprites_1); \
    sprite_draw(camera_x, sprites_1)
#define SPRITES(file, set, colours) \
    load_end = load_sprite_file(file, &stage_frames[set], load_end, sprite_memory_end - load_end, \
                                (char *)palette_sets[colours])

/* a letter of what's said of a boss */
void boss_text_draw(int boss, unsigned column, int line)
{
    struct object letter;

    line += boss * 10;
    if (boss_texts[0][line][column] != (char)' ' && strlen(boss_texts[0][line]) > column) {
        letter.frame = &stage_frames[(unsigned char)boss_texts[0][line][column] - 8];
        letter.facing.b.left = 0;
        letter.x = column * 10 + 112;
        letter.y = line % 10 * 7 + 72;
        SPRITE(letter);
    }
}

/* the stage chosen: 1-8, 9-12 the fortress; 0 before the intro's done.
 * NOT YET MATCHING: 77 of 1005 instructions differ, 59 of them only in a local's stack slot. */
int stage_select(void)
{
    long page;
    short done;
    long last_column;
    long last_row;
    long boss;
    unsigned short k;
    long colour;
    long held;
    long typed;
    long band;
    long row;
    long set;
    long n;
    long y;
    long dot;
    unsigned char all;
    long line;
    unsigned char beaten;
    long j;

    page = 0;
    last_row = 1;
    last_column = 1;
    held = 0;
    camera_x = 0;
    camera_y = 0;
    select_column = 1;
    select_row = 0;
    select_portrait_new = 0;
    palette_fade_out();
    done = 0;
    select_glow = 0;
    if (!(AS_INT(stages_done) & DONE(STAGE_INTRO)))
        return 0;
    install_check();
    open_game_file("STAT\\WBOSSHED.STS");
    picture_read(block_pixels, 0);
    open_game_file("STAT\\BOSSCRN2.OVS");
    picture_read(block_pixels + 0x10000, 1);
    load_end = load_sprite_file("STGSLT.FRS", stage_frames, sprite_memory, 0x3DF00, (char *)palette_sets[32]);
    SPRITES("CORNER.FRS", 2, 40);
    SPRITES("STGSCN.FRS", 10, 3);
    SPRITES("DOT.FRS", 20, 13);
    SPRITES("VRAM2.FRS", 24, 13);
    load_end = sound_load("MMX33.RAW", 0x30, effects_end, (char *)sound_table - effects_end);
    SOUND(0x31, "MMXA6.RAW");
    SOUND(0x32, "MMXA7.RAW");
    SOUND(0x0F, "MMX39.RAW");
    SOUND(0x11, "MMX38.RAW");
    /* the beaten bosses' faces, darker */
    set = 2;
    all = 1;
    for (boss = 0; boss < 8; boss++) {
        if (stages_done & set) {
            for (colour = 0; colour < 48; colour++)
                ((unsigned char *)palette)[boss * 48 + colour]
                    = ((unsigned char (*)[16][3])palette_sets)[boss + 32][colour / 3][colour % 3] * 2 / 3;
        } else
            all = 0;
        set <<= 1;
    }
    music_stop();
    if (all)
        load_end = music_load("S_SELB.XMI", 0, song_buffer, 0x5400);
    else
        load_end = music_load("S_SEL.XMI", 0, song_buffer, 0x5400);
    load_end = music_load("S_DEMO.XMI", 1, load_end, (char *)lit_frames - load_end);
    music_play(0, 0);
    KEYS_CLEAR();
    for (band = 8; band < 16; band++)
        palette_set_band(band + 32, band, 3);
    if (all) {
        select_column = 3;
        select_row = 3;
    } else {
        for (colour = 0; colour < 16; colour++) {
            if (select_cells[colour >> 2][colour & 3].item == stage)
                break;
        }
        if (stage < 1 || stage > 8 || colour > 15) {
            select_column = 1;
            select_row = 0;
        } else {
            select_column = colour & 3;
            select_row = colour >> 2;
        }
    }
    do {
        beaten = 0;
        /* the middle's two by two cells are one, the page's buttons */
        if (KEY(keys_held, K_RIGHT | K_LEFT) && !done) {
            if (KEY(keys_held, K_RIGHT) && !(AS_INT(held) & K_RIGHT)) {
                sound_play(SND_CURSOR);
                typed = 0;
                line = 0;
                held = 1;
                if (select_row == 0 || select_row == 3) {
                    if (select_column < 3)
                        select_column++;
                    else
                        select_column = 0;
                } else if (select_row == 1 && select_column == 1) {
                    select_column = 3;
                    select_row = last_row;
                } else if (select_column == 0) {
                    last_row = select_row;
                    select_column = 1;
                    select_row = 1;
                } else
                    select_column = 0;
            } else if (KEY(keys_held, K_LEFT) && !(AS_INT(held) & K_LEFT)) {
                sound_play(SND_CURSOR);
                typed = 0;
                line = 0;
                held = 2;
                if (select_row == 0 || select_row == 3) {
                    if (select_column > 0)
                        select_column--;
                    else
                        select_column = 3;
                } else if (select_row == 1 && select_column == 1) {
                    select_column = 0;
                    select_row = last_row;
                } else if (select_column == 3) {
                    last_row = select_row;
                    select_column = 1;
                    select_row = 1;
                } else
                    select_column = 3;
            }
        } else if (KEY(keys_held, K_DOWN | K_UP) && !done) {
            if (KEY(keys_held, K_DOWN) && !(AS_INT(held) & K_DOWN)) {
                sound_play(SND_CURSOR);
                typed = 0;
                line = 0;
                held = 4;
                if (select_column == 0 || select_column == 3) {
                    if (select_row < 3)
                        select_row++;
                    else
                        select_row = 0;
                } else if (select_row == 1 && select_column == 1) {
                    select_row = 3;
                    select_column = last_column;
                } else if (select_row == 0) {
                    last_column = select_column;
                    select_column = 1;
                    select_row = 1;
                } else
                    select_row = 0;
            } else if (KEY(keys_held, K_UP) && !(AS_INT(held) & K_UP)) {
                sound_play(SND_CURSOR);
                typed = 0;
                line = 0;
                held = 8;
                if (select_column == 0 || select_column == 3) {
                    if (select_row > 0)
                        select_row--;
                    else
                        select_row = 3;
                } else if (select_row == 1 && select_column == 1) {
                    select_row = 0;
                    select_column = last_column;
                } else if (select_row == 3) {
                    last_column = select_column;
                    select_column = 1;
                    select_row = 1;
                } else
                    select_row = 3;
            }
        } else
            held = 0;
        if (!done) {
            select_x = select_cells[select_row][select_column].x;
            select_y = select_cells[select_row][select_column].y;
            select_item = select_cells[select_row][select_column].item;
            if (select_item > 0)
                select_stage = select_item;
            else if (all && select_item == -4)
                select_stage = 9;
        }
        screen_fine_y = 0;
        picture_draw(block_pixels, 0);
        select_portrait.x = 104;
        select_portrait.y = 59;
        select_portrait.facing.all = RIGHT;
        /* the corners: three pages' buttons, and the way to the fortress */
        for (band = 0; band < 4; band++) {
            switch (band) {
            case 0:
                j = select_cells[0][0].x;
                y = select_cells[0][0].y;
                break;
            case 1:
                j = select_cells[0][3].x;
                y = select_cells[0][3].y;
                break;
            case 2:
                j = select_cells[3][0].x;
                y = select_cells[3][0].y;
                break;
            case 3:
                j = select_cells[3][3].x;
                y = select_cells[3][3].y;
                break;
            }
            select_button.x = j;
            select_button.y = y;
            select_button.facing.b.left = 0;
            if (band < 3) {
                object_set_frame(&select_button, &stage_frames[page == band ? band * 2 + 3 : band * 2 + 2]);
            } else {
                if (all)
                    object_set_frame(&select_button, &stage_frames[9]);
                else
                    object_set_frame(&select_button, &stage_frames[8]);
            }
            SPRITE(select_button);
        }
        switch (page) {
        case 0:                         /* the boss */
            if (select_item > 0 && select_item < 9) {
                object_set_frame(&select_portrait, &stage_frames[select_item + 9]);
                select_portrait_new = 1;
                if (stages_done & (2 << (select_item - 1)))
                    beaten = 1;
                set = select_item - 1;
            } else if (select_item > 8 || (select_item == -4 && all)) {
                object_set_frame(&select_portrait, &stage_frames[19]);
                select_portrait_new = 1;
                set = 9;
            }
            SPRITE(select_portrait);
            break;
        case 1:                         /* the map */
            object_set_frame(&select_portrait, &stage_frames[18]);
            select_portrait_new = 1;
            set = 8;
            SPRITE(select_portrait);
            if (select_item > 0 && select_item < 9) {
                select_dot.x = select_portrait.x + select_dots[select_item - 1].x;
                select_dot.y = select_portrait.y;
                select_dot.y += select_dots[select_item - 1].y;
                select_dot.facing.b.left = 0;
                dot++;
                dot %= 3;
                object_set_frame(&select_dot, &stage_frames[dot + 20]);
                SPRITE(select_dot);
            }
            break;
        case 2:                         /* what's known of the boss */
            if (select_item > 0 && select_item < 9) {
                for (row = 0; row <= line; row++) {
                    for (j = 0; j < 10; j++) {
                        if (row != line || j <= typed)
                            boss_text_draw(select_item - 1, j, row);
                    }
                }
                n = (select_item - 1) * 10 + line;
                if (++typed >= strlen(boss_texts[0][n])) {
                    if (line < 9) {
                        typed = 0;
                        line++;
                    } else
                        typed--;
                }
            }
            break;
        }
        if (!done && KEY(keys_held, K_FIRE) && select_item < 0 && select_item >= -3
            && -select_item - 1 != page) {
            keys_held &= ~K_FIRE;
            keys_held_kbd &= ~K_FIRE;
            keys_held_joy &= ~K_FIRE;
            sound_play(SND_SELECT_PAGE);
            page = -select_item - 1;
            if (select_item == -1) {
                object_set_frame(&select_portrait, &stage_frames[10]);
                select_portrait_new = 1;
                set = 0;
            } else if (select_item == -2) {
                object_set_frame(&select_portrait, &stage_frames[18]);
                select_portrait_new = 1;
                set = 8;
            }
            SPRITE(select_portrait);
        }
#define CORNER(x_wide, y_wide, x_small, y_small, way, f) \
        if (select_row == 1 && select_column == 1) { \
            select_corner.x = select_x + x_wide; \
            select_corner.y = select_y + y_wide; \
        } else { \
            select_corner.x = select_x + x_small; \
            select_corner.y = select_y + y_small; \
        } \
        select_corner.facing.all = way; \
        object_set_frame(&select_corner, &stage_frames[f]); \
        SPRITE(select_corner)
        CORNER(1, 2, 0, 0, 0, 0);
        CORNER(111, 2, 53, 0, 0x80, 0);
        CORNER(1, 80, 0, 37, 0, 1);
        CORNER(111, 80, 53, 37, 0x80, 1);
        palette_set_color(0xD1, palette_sets[45][1].r, palette_sets[45][1].g, palette_sets[45][1].b);
        palette_set_color(0xD2, palette_sets[45][(select_frames & 3) * 2 + 2].r,
                          palette_sets[45][(select_frames & 3) * 2 + 2].g,
                          palette_sets[45][(select_frames & 3) * 2 + 2].b);
        palette_set_color(0xD3, palette_sets[45][(select_frames & 3) * 2 + 3].r,
                          palette_sets[45][(select_frames & 3) * 2 + 3].g,
                          palette_sets[45][(select_frames & 3) * 2 + 3].b);
        if (select_portrait_new) {
            n = set + 3;
            if (beaten) {
                for (k = 0; k < 48; k++)
                    ((unsigned char *)palette)[14 * 48 + k]
                        = ((unsigned char (*)[16][3])palette_sets)[n][k / 3][k % 3] * 3 / 4;
            } else
                palette_set_band(n, 14, 3);
            select_portrait_new = 0;
        }
        picture_draw(block_pixels + 0x10000, 1);
        wait_vretrace();
        screen_present();
        if (!screen_lit)
            palette_fade_in();
        else if (done) {
            if (select_glow == 0 || select_glow == 5)
                palette_glow(8, 8);
            else if (select_glow == 1 || select_glow == 6)
                palette_glow(0, 0);
            else if (select_glow == 2 || select_glow == 7)
                palette_glow(15, 15);
            else
                palette_dim(15, 15);
            select_glow++;
        } else
            palette_dim(15, 15);
        if (!done && KEY(keys_held, K_FIRE) && (select_item < -3 || select_item >= 0)) {
            keys_held &= ~K_FIRE;
            keys_held_kbd &= ~K_FIRE;
            keys_held_joy &= ~K_FIRE;
            if ((all && select_item == -4) || (select_item == 0 && page == 0 && select_stage > 8)) {
                if (stages_done & DONE(STAGE_SIGMA_3))
                    select_item = 12;
                else if (stages_done & DONE(STAGE_SIGMA_2))
                    select_item = 11;
                else if (stages_done & DONE(STAGE_SIGMA_1))
                    select_item = 10;
                else
                    select_item = 9;
            } else if (select_item == 0 && page == 0 && select_stage > 0)
                select_item = select_stage;
            if (select_item > 0) {
                sound_play(SND_CHOSEN);
                done = 1;
            }
        }
        if (!done && skip_key == -1) {
            select_glow = 8;
            done = 1;
        }
        select_frames++;
    } while (!done || select_glow < 8);
    music_set_volume(0, 500);
    wait_ticks(100, 0);
    palette_fade_out();
    return select_item;
}

/* the weapons on the status screen (9: the way out of the stage) */
extern struct { int x, y, stages, colours; } weapon_items[10];
extern int weapon;
extern int weapon_bands[];
extern struct object player_shots[5];
extern void weapon_load(int weapon);

/* the next weapon X has */
void weapon_next(void)
{
    long next, i, done;

    next = weapon;
    done = stages_done;
    do {
        next++;
        if (next > 8)
            next = 0;
    } while (weapon_items[next].stages && !(weapon_items[next].stages & done));
    if (next != weapon) {
        weapon = next;
        for (i = 0; i < 5; i++) {
            *(short *)&player_shots[i].flags = 0;
            player_shots[i].state = 0;
        }
        weapon_load(weapon);
        palette_set_band(weapon_bands[weapon], 8, 3);
        palette_set_band(weapon_bands[weapon] + 2, 10, 3);
    }
}

/* ---- the status screen: weapons, stores, leaving the stage ---- */

extern struct object status_object;
/* WPNSEL.FRS, at lit_frames: X's lives (10), then these */
extern struct frame bar_frames[], store_frames[], weapon_frames[];
extern struct { int x, y; } store_places[4];
extern int stores_count, stores[];
extern int weapon_energy[];
extern int lives;
extern int bit_masks[];
extern int lit_most;
extern char lit_sprites[];
extern short sound_effects_on, stage_leave;
extern int sprite_count_0, sprite_count_1, sprite_count_2, sprite_count_3, sprite_count_4, sprite_count_top;
extern void status_sounds_load(void);
extern void picture_unpack_fine(void);
extern void weapon_sounds_load(int weapon);
void status_bar(int x, int y, int have, int most, int off);

#define HAVE_WEAPON(n) (!weapon_items[n].stages || weapon_items[n].stages & stages_done)

/* NOT YET MATCHING: 49 of 616 instructions differ, 46 of them only in a local's stack slot. */
void status_screen(void)
{
    long column;
    unsigned char using;
    long held;
    long x;
    long any;
    short done;
    long sel;
    long row;
    long two;
    long y;
    long i;

    done = 0;
    using = 0;
    sound_effects_on = 0;
    music_fade(90, 500);
    for (i = 0; i < 256; i++) {
        palette_kept[i].r = palette[i].r;
        palette_kept[i].g = palette[i].g;
        palette_kept[i].b = palette[i].b;
    }
    palette_fade_out();
    load_end = load_sprite_file("WPNSEL.FRS", lit_frames, lit_sprites, 0xC000, (char *)palette_sets[96]);
    if (load_end - lit_sprites > lit_most)
        lit_most = load_end - lit_sprites;
    status_sounds_load();
    open_game_file("STAT\\WPNSEL.STS");
    picture_unpack_fine();
    sel = weapon;
    row = sel / 5;
    column = sel % 5;
    KEYS_CLEAR();
    held = 0;
    do {
        sprite_count_0 = 0;
        sprite_count_1 = 0;
        sprite_single_set = 0;
        sprite_count_top = 0;
        sprite_count_2 = 0;
        sprite_count_3 = 0;
        sprite_count_4 = 0;
        for (i = 0; i < 10; i++) {
            if (!weapon_items[i].stages || stages_done & weapon_items[i].stages) {
                x = weapon_items[i].x;
                y = weapon_items[i].y;
                status_object.x = camera_x + x;
                status_object.y = camera_y + y;
                status_object.facing.all = RIGHT;
                if (sel == i)
                    object_set_frame(&status_object, &weapon_frames[i * 2]);
                else
                    object_set_frame(&status_object, &weapon_frames[i * 2] + 1);
                SPRITE_1(status_object);
                status_bar(x + 24, y, weapon_energy[i], 28, sel != i);
            }
        }
        for (i = 0; i < 4; i++) {
            if (i < stores_count) {
                x = store_places[i].x;
                y = store_places[i].y;
                status_object.x = x + camera_x;
                status_object.y = y + camera_y;
                status_object.facing.all = RIGHT;
                if (sel == i + 10)
                    object_set_frame(&status_object, &store_frames[stores[i]]);
                else
                    object_set_frame(&status_object, &store_frames[stores[i]] + 15);
                SPRITE_1(status_object);
            }
        }
        if (!using && KEY(keys_held, K_RIGHT | K_LEFT)) {
            if (KEY(keys_held, K_RIGHT) && !(AS_INT(held) & K_RIGHT)) {
                held = 1;
                sel = row;
                row++; if (row > 1) row = 0;
                for (;;) {
                    if (column < 5) {
                        if (!weapon_items[row * 5 + column].stages
                            || stages_done & weapon_items[row * 5 + column].stages)
                            goto right_found;
                    } else if (column == 5) {
                        if (row < stores_count && stores[row] > 0)
                            goto right_found;
                    } else if (column == 6) {
                        if (row + 2 < stores_count && stores[row + 2] > 0)
                            goto right_found;
                    }
                    if (column >= 5) {
                        row++; if (row > 1) row = 0;
                    } else {
                        column++;
                        if (column > 4)
                            column = 0;
                    }
                }
right_found:
                if (row != sel)
                    sound_play(SND_CURSOR);
            } else if (KEY(keys_held, K_LEFT) && !(AS_INT(held) & K_LEFT)) {
                held = 2;
                sel = row;
                row--; if (row < 0) row = 1;
                for (;;) {
                    if (column < 5) {
                        if (!weapon_items[row * 5 + column].stages
                            || stages_done & weapon_items[row * 5 + column].stages)
                            goto left_found;
                    } else if (column == 5) {
                        if (row < stores_count && stores[row] > 0)
                            goto left_found;
                    } else if (column == 6) {
                        if (row + 2 < stores_count && stores[row + 2] > 0)
                            goto left_found;
                    }
                    if (column >= 5) {
                        row--; if (row < 0) row = 1;
                    } else {
                        column++;
                        if (column > 4)
                            column = 0;
                    }
                }
left_found:
                if (row != sel)
                    sound_play(SND_CURSOR);
            }
        } else if (!using && KEY(keys_held, K_DOWN | K_UP)) {
            if (KEY(keys_held, K_DOWN) && !(AS_INT(held) & K_DOWN)) {
                held = 4;
                sel = column;
                two = stores[2] + stores[3];
                any = stores[0] + stores[1] + stores[2] + stores[3];
                for (;;) {
                    column++;
                    if (column > 6) {
                        column = 0;
                        if (sel > 4)
                            row = 0;
                    }
                    if (column < 5) {
                        if (!weapon_items[row * 5 + column].stages
                            || (stages_done) & weapon_items[row * 5 + column].stages)
                            break;
                    } else if ((sel > 4 || row == 0) && stores_count > 0 && any > 0) {
                        if (column == 5)
                            break;
                        if (stores_count > 2 && two > 0) {
                            if (stores_count < 4 || stores[3] <= 0)
                                row = 0;
                            break;
                        }
                    }
                }
                if (column != sel)
                    sound_play(SND_CURSOR);
            } else if (KEY(keys_held, K_UP) && !(AS_INT(held) & K_UP)) {
                held = 8;
                sel = column;
                two = stores[2] + stores[3];
                any = stores[0] + stores[1] + stores[2] + stores[3];
                for (;;) {
                    column--;
                    if (column < 0)
                        column = 6;
                    if (column < 5) {
                        if (sel > 4)
                            row = 0;
                        if (!weapon_items[row * 5 + column].stages
                            || (stages_done) & weapon_items[row * 5 + column].stages)
                            break;
                    } else if ((sel > 4 || row == 0) && stores_count > 0 && any > 0) {
                        if (column == 5) {
                            if (stores_count < 2 || stores[1] <= 0)
                                row = 0;
                            break;
                        }
                        if (stores_count > 2 && two > 0)
                            break;
                    }
                }
                if (column != sel)
                    sound_play(SND_CURSOR);
            }
        } else
            held = 0;
        if (column < 5)
            sel = row * 5 + column;
        else
            sel = column * 2 + row;
        if (KEY(keys2_held, K2_STATUS) || KEY(keys_held, K_FIRE) || using) {
            keys_held &= ~K_FIRE;
            keys_held_kbd &= ~K_FIRE;
            keys_held_joy &= ~K_FIRE;
            keys2_held &= ~K2_STATUS;
            keys2_kbd &= ~K2_STATUS;
            keys2_joy &= ~K2_STATUS;
            scan_code = 0;
            if (sel < 9)
                done = 1;
            else if (sel == 9) {
                if (stages_done & bit_masks[stage]) {
                    sound_play(SND_CHOSEN);
                    done = 1;
                } else
                    sound_play(SND_REFUSED);
            } else if (using || player.hits < player_energy_max) {
                if (player.hits < player_energy_max)
                    player.hits++;
                using++;
                if (using > (unsigned char)2) {
                    weapon_energy[sel]--;
                    if (weapon_energy[sel] <= 0) {
                        sel -= 10;
                        for (; sel < 3; sel++)
                            stores[sel] = stores[sel + 1];
                        stores[3] = 0;
                        sel = weapon;
                        row = sel / 5;
                        column = sel % 5;
                        using = 0;
                    } else
                        using = 1;
                }
                sound_play(SND_ENERGY);
            }
        }
        status_object.x = camera_x + 160;
        status_object.y = camera_y + 150;
        status_object.facing.all = LEFT;
        object_set_frame(&status_object, x_frames);
        SPRITE_1(status_object);
        status_bar(120, 184, player.hits, player_energy_max, 0);
        status_object.x = camera_x + 256;
        status_object.y = camera_y + 176;
        status_object.facing.all = RIGHT;
        object_set_frame(&status_object, lives > 0 ? &lit_frames[lives - 1] : lit_frames);
        SPRITE_1(status_object);
        screen_present();
        if (!screen_lit)
            palette_fade_in();
        else if (sel >= 0 && sel < 10 && weapon_items[sel].colours >= 0) {
            palette_set_band(weapon_items[sel].colours, 8, 3);
            wait_vretrace();
            palette_dim(15, 15);
        }
    } while (!done);
    wait_ticks(100, 1);
    KEYS_CLEAR_2();
    palette_fade_out();
    for (i = 0; i < 256; i++) {
        palette[i].r = palette_kept[i].r;
        palette[i].g = palette_kept[i].g;
        palette[i].b = palette_kept[i].b;
    }
    if (sel < 9) {
        if (sel != weapon) {
            for (i = 0; i < 5; i++) {
                *(short *)&player_shots[i].flags = 0;
                player_shots[i].state = 0;
            }
            weapon_load(sel);
        }
        weapon = sel;
    } else if (sel == 9)
        stage_leave = 1;
    palette_set_band(weapon_bands[weapon], 8, 3);
    palette_set_band(weapon_bands[weapon] + 2, 10, 3);
    weapon_sounds_load(weapon);
    music_unfade(500);
    sound_effects_on = 1;
}

/* an energy bar on its side, 4 units a piece; off: the darker one */
void status_bar(int x, int y, int have, int most, int off)
{
    long drawn, left;

    status_object.x = camera_x + x;
    status_object.y = camera_y + y;
    status_object.facing.all = RIGHT;
    object_set_frame(&status_object, &bar_frames[0] + off * 10);
    SPRITE_1(status_object);
    status_object.x += 8;
    for (drawn = 0; drawn + 3 < most; drawn += 4) {
        if (have - drawn >= 4)
            object_set_frame(&status_object, &bar_frames[5] + off * 10);
        else if (have - drawn > 0)
            object_set_frame(&status_object, &bar_frames[have - drawn + 1] + off * 10);
        else
            object_set_frame(&status_object, &bar_frames[1] + off * 10);
        SPRITE_1(status_object);
        status_object.x += 8;
    }
    left = most - drawn;
    if (left > 0) {
        left = have - drawn;
        if (left >= 2)
            object_set_frame(&status_object, &bar_frames[9] + off * 10);
        else if (left > 0)
            object_set_frame(&status_object, &bar_frames[left + 7] + off * 10);
        else
            object_set_frame(&status_object, &bar_frames[7] + off * 10);
    } else
        object_set_frame(&status_object, &bar_frames[6] + off * 10);
    SPRITE_1(status_object);
}

/* ---- dialogs ---- */

extern struct dialog {
    unsigned short block;               /* the box's first block */
    long left, top, right, bottom;       /* the box, from layer 2's corner */
    long talk_x, talk_y;                 /* from the camera's */
    long speaker;                        /* 0x80: none */
    long speaker_x, speaker_y;
    unsigned char speaker_facing;
    long pages, lines[12];
    char text[12][5][30];
} dialogs[];
struct anim_step {
    struct frame *frame;
    unsigned short label;               /* 0x8000 and up: only a place to go to */
    unsigned short cmd;
    short args[5];
};
extern struct { struct anim_step at[36]; } speaker_scripts[];

extern struct rgb dialog_palette[16];   /* indexed 208-223: the game writes past its end */
extern int dialog_page, dialog_line;
extern unsigned short dialog_step;
extern int dialog_state, dialog_speaker;
extern int cursor_x, cursor_y;
extern struct object speaker;
extern struct object text_object;
extern struct frame vram_frames[];
extern char *talk_lines[];
extern int talk_x, talk_y, talk_line, talk_chars, talk_speed;
extern unsigned short box_block;
extern int box_left, box_top, box_x, box_y, box_w, box_h;
extern int layer2_x, layer2_y;
extern int frame_count;
extern struct frame *anim_frame;
extern unsigned short anim_label, anim_cmd;
extern short anim_args[5];
extern int sprite_list_3(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern unsigned short map_get_block(int x, int y, int layer);
extern void map_set_block(int x, int y, int layer, unsigned short block);
extern void talk_sounds_load(void);
extern void weapon_sounds_load(int weapon);

void dialog_text_start(int x, int y, char *text, int speaker);
void dialog_text_line(char *text);
short dialog_text(void);
void dialog_speaker_draw(void);
short dialog_wait(void);
void dialog_box_start(int left, int top, int right, int bottom, unsigned short block);
short dialog_box_open(void);
short dialog_box_close(void);
void dialog_box_set(int x, int y);
void dialog_box_clear(int x, int y);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_return(struct object *obj);

/* a dialog's frame: start it (go 0), then go on; 0x8000 once it's over, 0x4000 and the
 * speaker's own.
 * NOT YET MATCHING: 13 of 201 instructions differ. */
int dialog_run(int n, short go)
{
    struct dialog *d;
    long i;

    dialog_state = 0;
    d = &dialogs[n];
    if (!go) {
        dialog_box_start(d->left, d->top, d->right, d->bottom, d->block);
        talk_sounds_load();
        dialog_step = 0;
        dialog_line = 0;
        dialog_page = 0;
        for (i = 208; i < 224; i++)
            palette_get_color(i, &dialog_palette[i].r, &dialog_palette[i].g, &dialog_palette[i].b);
        palette_set_band(114, 13, 3);
        cursor_x = camera_x + ((d->left + d->right) >> 1);
        *(short *)&speaker.flags = 0;
        dialog_speaker = d->speaker;
        if (dialog_speaker != 0x80) {
            speaker.anim_step = 0;
            speaker.x = camera_x + d->speaker_x;
            speaker.y = camera_y + d->speaker_y;
            speaker.facing.all = d->speaker_facing;
            anim_goto(speaker_scripts[dialog_speaker].at, &speaker, 0x8000);
            dialog_speaker_draw();
        }
        sound_play(SND_DIALOG);
        return dialog_state;
    } else {
        switch (dialog_step) {
        case 0:
            if (dialog_box_open()) {
                skip_key = 0;
                scan_code = 0;
                keys_held &= K_JUMP_HELD | K_FIRE_HELD;
                keys2_held = 0;
                keys_held_kbd &= K_JUMP_HELD | K_FIRE_HELD;
                keys_held_joy &= K_JUMP_HELD | K_FIRE_HELD;
                keys2_kbd = 0;
                keys2_joy = 0;
                dialog_step++;
            }
            dialog_speaker_draw();
            break;
        case 1:
            dialog_text_start(d->talk_x, d->talk_y, d->text[dialog_page][dialog_line], d->speaker);
            speaker.flags.list_2 = 0;
            dialog_step++;
            if (dialog_speaker != 0x80) {
                anim_goto(speaker_scripts[dialog_speaker].at, &speaker, 0x8001);
                dialog_speaker_draw();
            }
            break;
        case 2:
            if (dialog_text()) {
                dialog_line++;
                if (dialog_line < d->lines[dialog_page])
                    dialog_text_line(d->text[dialog_page][dialog_line]);
                else {
                    if (!speaker.flags.list_2) {
                        if (dialog_speaker != 0x80)
                            anim_goto(speaker_scripts[dialog_speaker].at, &speaker, 0x8002);
                        speaker.flags.list_2 = 1;
                    }
                    if (dialog_wait()) {
                        dialog_page++;
                        if (dialog_page < d->pages) {
                            dialog_line = 0;
                            dialog_step = 1;
                        } else {
                            speaker.flags.list_0 = 0;
                            dialog_step++;
                            if (dialog_speaker != 0x80)
                                anim_goto(speaker_scripts[dialog_speaker].at, &speaker, 0x8000);
                        }
                    }
                }
            } else
                sound_play(SND_LETTER);
            break;
        case 3:
            if (dialog_box_close())
                dialog_step++;
            dialog_speaker_draw();
            break;
        case 4:
            for (i = 208; i < 224; i++)
                palette_set_color(i, dialog_palette[i].r, dialog_palette[i].g,
                                  dialog_palette[i].b);
            weapon_sounds_load(weapon);
            dialog_state |= 0x8000;
            dialog_speaker_draw();
            break;
        }
    }
    return dialog_state;
}

void dialog_text_start(int x, int y, char *text, int speaker)
{
    talk_x = camera_x + x;
    talk_y = camera_y + y;
    talk_lines[0] = text;
    talk_chars = 0;
    talk_line = 0;
}

void dialog_text_line(char *text)
{
    talk_chars = 0;
    talk_line++;
    talk_lines[talk_line] = text;
}

#define GLYPH \
    if (c >= (unsigned char)33 && c <= (unsigned char)122) { \
        object_set_frame(&text_object, &vram_frames[c - 32]); \
        sprite_list_3(camera_x, camera_y, &text_object, text_object.frame); \
    } \
    text_object.x += 8

/* the page's lines so far, the last a character at a time; 1 at its end */
short dialog_text(void)
{
    long i, j;
    unsigned char c;

    text_object.x = talk_x;
    text_object.y = talk_y;
    text_object.facing.all = RIGHT;
    for (i = 0; i < talk_line; i++) {
        for (j = 0; ; j++) {
            c = talk_lines[i][j];
            if (!c)
                break;
            GLYPH;
        }
        text_object.x = talk_x;
        text_object.y += 16;
    }
    for (j = 0; ; j++) {
        c = talk_lines[talk_line][j];
        if (!c || j >= talk_chars)
            break;
        GLYPH;
    }
    cursor_y = text_object.y + 16;
    dialog_speaker_draw();
    if (!c)
        return 1;
    if (KEY(keys_held, K_FIRE_HELD))
        talk_chars += 4;
    else if (!(frame_count % talk_speed))
        talk_chars++;
    return 0;
}

void dialog_speaker_draw(void)
{
    if (dialog_speaker == 0x80)
        return;
    anim_run(speaker_scripts[dialog_speaker].at, &speaker);
    switch (anim_cmd) {
    case 0x7FFF:
        speaker.flags.list_0 = 1;
        object_set_frame(&speaker, anim_frame);
        dialog_state |= (short)((anim_args[1] & 0x3FFF) | 0x4000);
        break;
    case 0x7FFE:
        speaker.flags.list_0 = 1;
        object_set_frame(&speaker, &stage_frames[*(int *)anim_frame + anim_args[0]]);
        dialog_state |= (short)((anim_args[1] & 0x3FFF) | 0x4000);
        break;
    case 0x7FFD:
        dialog_state |= (short)((anim_args[0] & 0x3FFF) | 0x4000);
        break;
    case 0x7FFC:
        speaker.flags.list_0 = 0;
        break;
    }
    if (speaker.flags.list_0)
        sprite_list_3(camera_x, camera_y, &speaker, speaker.frame);
}

/* a cursor that blinks till the shot key */
short dialog_wait(void)
{
    struct object cursor;

    cursor.x = cursor_x;
    cursor.y = cursor_y;
    cursor.facing.all = RIGHT;
    object_set_frame(&cursor, vram_frames);
    if (!(AS_INT(frame_count) & 8))
        sprite_list_3(camera_x, camera_y, &cursor, cursor.frame);
    return KEY(keys_held, K_FIRE_HELD) != 0;
}

void dialog_box_start(int left, int top, int right, int bottom, unsigned short block)
{
    box_block = block;
    box_left = layer2_x + left;
    box_top = layer2_y + top;
    box_x = layer2_x + ((right - left) / 2 + left);
    box_y = layer2_y + (top + (bottom - top) / 2);
    box_w = 0;
    box_h = 0;
}

/* from its middle, 8 pixels a side a frame; 1 when it's whole */
short dialog_box_open(void)
{
    short wide;
    long i, j;
    short high;

    wide = 0;
    high = 0;
    if (box_x > box_left) {
        box_x -= 8;
        box_w += 2;
    } else
        wide = 1;
    if (box_y > box_top) {
        box_y -= 8;
        box_h += 2;
    } else
        high = 1;
    for (i = 0; i < box_h; i++) {
        for (j = 0; j < box_w; j++)
            dialog_box_set(box_x + j * 8, box_y + i * 8);
    }
    return wide & high;
}

short dialog_box_close(void)
{
    long closed;
    long i, j;

    closed = 0;
    if (box_h > 0) {
        for (i = 0; i < box_w; i++) {
            dialog_box_clear(box_x + i * 8, box_y);
            dialog_box_clear(box_x + i * 8, box_y + (box_h - 1) * 8);
        }
        for (j = 0; j < box_h; j++) {
            dialog_box_clear(box_x, box_y + j * 8);
            dialog_box_clear(box_x + (box_w - 1) * 8, box_y + j * 8);
        }
        box_x += 8;
        box_w -= 2;
        if (box_h >= box_w) {
            box_y += 8;
            box_h -= 2;
        }
    } else
        closed = 1;
    return closed;
}

/* a quarter of a block: a block number has a bit for each */
void dialog_box_set(int x, int y)
{
    unsigned short block;

    block = map_get_block(x, y, 2) - box_block;
    if (!(x & 8) && !(y & 8))
        block |= 1;
    else if (x & 8 && !(y & 8))
        block |= 2;
    else if (!(x & 8) && y & 8)
        block |= 4;
    else if (x & 8 && y & 8)
        block |= 8;
    map_set_block(x, y, 2, block + box_block);
}

void dialog_box_clear(int x, int y)
{
    unsigned short block;

    block = map_get_block(x, y, 2) - box_block;
    if (!(x & 8) && !(y & 8))
        block &= 14;
    else if (x & 8 && !(y & 8))
        block &= 13;
    else if (!(x & 8) && y & 8)
        block &= 11;
    else if (x & 8 && y & 8)
        block &= 7;
    map_set_block(x, y, 2, block + box_block);
}

/* ---- animation scripts ---- */

/* the script's steps up to one that ends the frame, its command left in anim_cmd */
void anim_run(struct anim_step *script, struct object *obj)
{
    struct anim_step *step;
    long n;
    int *set;                           /* a set and its first frame */

    for (;;) {
        n = obj->anim_step;
        step = &script[n];
        if (AS_INT(step->label) & 0x8000)
            obj->anim_step = n + 1;
        else {
            anim_frame = step->frame;
            anim_label = step->label;
            anim_cmd = step->cmd;
            anim_args[0] = step->args[0];
            anim_args[1] = step->args[1];
            anim_args[2] = step->args[2];
            anim_args[3] = step->args[3];
            anim_args[4] = step->args[4];
            switch (anim_label) {
            case 1:                     /* go to a label */
                anim_goto(script, obj, anim_args[0]);
                break;
            case 0x7FFF:                /* a part's frame */
                object_set_frame(&obj[anim_args[0]], anim_frame);
                obj->anim_step++;
                return;
            case 0x7FFE:                /* one of the stage's */
                set = (int *)anim_frame;
                object_set_frame(&obj[anim_args[0]], &stage_frames[*set + anim_args[1]]);
                obj->anim_step++;
                return;
            case 8:                     /* a part's timer */
                obj[anim_args[0]].timer = anim_args[1];
            case 5:
                obj->anim_step++;
                return;
            case 2:
                anim_call(script, obj, anim_args[0]);
                break;
            case 6:
                anim_return(obj);
                break;
            case 9:                     /* wait */
                if (!obj->anim_waiting) {
                    obj->anim_waiting = 1;
                    obj->anim_wait = anim_args[0];
                } else {
                    if (obj->anim_wait--)
                        return;
                    obj->anim_waiting = 0;
                    obj->anim_step++;
                }
                break;
            case 16:                    /* a loop's count, its end */
                obj->anim_loops = anim_args[0];
                obj->anim_step++;
                break;
            case 17:
                if (--obj->anim_loops)
                    anim_goto(script, obj, anim_args[0]);
                else
                    obj->anim_step++;
                break;
            default:
                return;
            }
        }
    }
}

void anim_call(struct anim_step *script, struct object *obj, unsigned short label)
{
    struct anim_step *step;
    long i;

    obj->anim_waiting = 0;
    obj->anim_wait = 0;
    obj->anim_return = obj->anim_step;
    i = 0;
    step = script;
    while (1) {
        if (step->label == label)
            break;
        step++;
        i++;
    }
    obj->anim_step = i;
}

void anim_goto(struct anim_step *script, struct object *obj, unsigned short label)
{
    struct anim_step *step;
    long i;

    obj->anim_waiting = 0;
    obj->anim_wait = 0;
    i = 0;
    step = script;
    while (1) {
        if (step->label == label)
            break;
        step++;
        i++;
    }
    obj->anim_step = i;
}

void anim_return(struct object *obj)
{
    obj->anim_waiting = 0;
    obj->anim_wait = 0;
    obj->anim_step = obj->anim_return + 1;
}

extern short fading;

/* some of a set's colours into the palette, while the picture is up */
void palette_set_colors(int set, unsigned short from, unsigned short to, unsigned short count)
{
    unsigned short i;
    unsigned char r, g, b;

    if (screen_lit && !fading) {
        for (i = 0; i < count; i++) {
            r = palette_sets[set][i + from].r;
            g = palette_sets[set][i + from].g;
            b = palette_sets[set][i + from].b;
            ((unsigned char *)palette)[to * 3 + i * 3 + 0] = r;
            ((unsigned char *)palette)[to * 3 + i * 3 + 1] = g;
            ((unsigned char *)palette)[to * 3 + i * 3 + 2] = b;
        }
    }
}

/* ---- a stage's moving colours, the boss's introduction, the new weapon ---- */

extern int frame_count, light_next, shake_time;
extern int colours_time_3, colours_time_4, colours_time_5, colours_time_5b, colours_time_7;

#define X player.x
#define BAND(set, band) palette_set_band(set, band, 3)
#define BANDS(set, band, set2, band2) BAND(set, band); palette_set_band(set2, band2, set3 = 3)

/* the colours that a stage changes as X goes along: lights, water, machines, darkness */
void stage_colours(void)
{
    long n, set3;

    palette_zones();
    switch (stage) {
    case STAGE_ARMORED_ARMADILLO:
        colours_time_3++;
        if (X < 0x1F60) {
            BANDS(34, 2, 38, 6);
        } else {
            switch (colours_time_3 >> 2 & 3) {
            case 0: BANDS(56, 2, 60, 6); break;
            case 1: BANDS(57, 2, 61, 6); break;
            case 2: BANDS(58, 2, 62, 6); break;
            case 3: BANDS(59, 2, 63, 6); break;
            }
        }
        break;
    case STAGE_FLAME_MAMMOTH:
        colours_time_4++;
        if (X < 0x860 || (X >= 0x1080 && X < 0x1590) || X >= 0x1D70) {
            if (stages_done & DONE(STAGE_CHILL_PENGUIN) && X < 0x1D70) {
                colours_time_4 %= 24;
                n = colours_time_4 / 6;
                if (n == 0)
                    BAND(49, 5);
                else if (n == 1)
                    BAND(55, 5);
                else if (n == 2)
                    BAND(32, 5);
                else
                    BAND(39, 5);
            } else {
                colours_time_4 %= 18;
                n = colours_time_4 / 6;
                if (n == 0)
                    BAND(40, 5);
                else if (n == 1)
                    BAND(41, 5);
                else
                    BAND(42, 5);
            }
        } else if (!(stages_done & DONE(STAGE_CHILL_PENGUIN))) {
            colours_time_4 %= 72;
            n = colours_time_4 / 6;
            if (n < 4)
                BAND(n + 44, 5);
            else
                BAND(n + 52, 5);
        } else
            BAND(53, 5);
        break;
    case STAGE_STORM_EAGLE:
        if (X > 0x1600 && !shake_time && !(rand() & 31))
            shake_time = 32;
        colours_time_5++;
        colours_time_5 &= 15;
        n = colours_time_5 >> 1;
        colours_time_5b++;
        if (n < 2)
            BAND(33, 1);
        else if (n < 3)
            BAND(56, 1);
        else if (n < 4)
            BAND(57, 1);
        else if (n < 6)
            BAND(58, 1);
        else if (n < 7)
            BAND(57, 1);
        else
            BAND(56, 1);
        if (X < 0x480) {
            colours_time_5b &= 3;
            n = colours_time_5b;
            if (n < 1) {
                BANDS(37, 5, 34, 2);
            } else if (n < 2) {
                BANDS(40, 5, 43, 2);
            } else if (n < 3) {
                BANDS(41, 5, 44, 2);
            } else {
                BANDS(42, 5, 45, 2);
            }
        }
        break;
    case STAGE_SPARK_MANDRILL:
        colours_time_7++;
        if (colours_time_7 > 5)
            colours_time_7 = 0;
        n = colours_time_7 >> 1;
        if (X < 0x1200) {
            if (!(stages_done & DONE(STAGE_STORM_EAGLE))) {
                if (n == 0)
                    BAND(34, 2);
                else if (n == 1)
                    BAND(40, 2);
                else
                    BAND(41, 2);
            }
        } else if (X < 0x1CC0) {
            if (!(stages_done & DONE(STAGE_STORM_EAGLE))) {
                if (n == 0)
                    BAND(42, 2);
                else if (n == 1)
                    BAND(43, 2);
                else
                    BAND(44, 2);
            }
        }
        /* the lights: down in the dark parts, up while something shines (game_flags 0x10) */
        if (!(stages_done & DONE(STAGE_STORM_EAGLE))) {
            if ((X >= 0x4E0 && X < 0xA00) || (X >= 0x1880 && X < 0x1B40)) {
                if (game_flags & G_SEEN) {
                    if ((light_next < 15) & !(frame_count & 1))
                        light_next++;
                } else {
                    if ((light_next > 6) & !(frame_count & 3))
                        light_next--;
                }
            } else if (X < 0x1C40 && light_next < 15 && !(frame_count & 3))
                light_next++;
        } else {
            if ((X >= 0x200 && X < 0xA00) || (X >= 0xEE0 && X < 0x1B40)) {
                if (game_flags & G_SEEN) {
                    if ((light_next < 15) & !(frame_count & 1))
                        light_next++;
                } else {
                    if ((light_next > 6) & !(frame_count & 3))
                        light_next--;
                    else if (frame_count & 0x80 && light_next > 0 && !(frame_count & 3))
                        light_next--;
                    else if (!(frame_count & 0x80) && light_next < 6 && !(frame_count & 3))
                        light_next++;
                }
            } else if (X < 0x1C40 && light_next < 15 && !(frame_count & 3))
                light_next++;
        }
        game_flags &= NOT16(G_SEEN);
        break;
    case STAGE_STING_CHAMELEON:
        switch (frame_count >> 2 & 3) {
        case 0: BAND(56, 1); break;
        case 1: BAND(57, 1); break;
        case 2: BAND(58, 1); break;
        case 3: BAND(59, 1); break;
        }
        break;
    case STAGE_SIGMA_1:
        n = frame_count >> 2 & 3;
        if (X < 0x7D0) {
            switch (n) {
            case 0: BAND(39, 7); break;
            case 1: BAND(40, 7); break;
            case 2: BAND(41, 7); break;
            case 3: BAND(40, 7); break;
            }
        } else {
            switch (n) {
            case 0: BAND(42, 7); break;
            case 1: BAND(43, 7); break;
            case 2: BAND(44, 7); break;
            case 3: BAND(43, 7); break;
            }
        }
        break;
    case STAGE_SIGMA_2:
        switch ((frame_count >> 1) % 3) {
        case 0: BAND(34, 2); break;
        case 1: BAND(40, 2); break;
        case 2: BAND(41, 2); break;
        }
        break;
    case STAGE_SIGMA_3:
        if (X > 0x750) {
            switch ((frame_count >> 1) % 3) {
            case 0: BAND(37, 5); break;
            case 1: BAND(40, 5); break;
            case 2: BAND(41, 5); break;
            }
        }
        if (X > 0xC80) {
            switch (frame_count >> 1 & 3) {
            case 0: BAND(38, 6); break;
            case 1: BAND(42, 6); break;
            case 2: BAND(43, 6); break;
            case 3: BAND(44, 6); break;
            }
        }
        break;
    }
}

#undef X
#undef BAND
#undef BANDS

extern int missile_set, ice_set, wheel_set, flare_set, egg_set, boomer_set, spark_set, drop_set;
extern char common_memory_end[];
extern void back_draw(int x, int y, int a);
extern void layer_draw(int x, int y, int layer, int a);
extern short (*boss_poses[])(int x, int y, int time);      /* by stage; 0 when the pose is struck */
extern unsigned char boss_names[][30];

#define SPRITE_AT(x, y, o) \
    sprite_setup(x, y, &o, o.frame, sprites_1); \
    sprite_draw(x, sprites_1)
#define BOSS(done, set, file) \
    if (stages_done & done) \
        return; \
    set = 0; \
    load_end = load_sprite_file(file, stage_frames, sprite_memory, 0x3DF00, (char *)palette_sets[8])

void boss_name_draw(int x, int y);

/* the screen before a Maverick's stage: a gate closes in, the boss comes down and strikes a pose.
 * NOT YET MATCHING: 8 of 534 instructions differ. */
void maverick_intro(void)
{
    short more;
    long y;
    struct object bottom_left;
    long n;
    struct object top_left;
    long sky_y;
    long start;
    short shining;
    long sky_x;
    long j;
    long i;
    long x;
    struct object name;
    struct object bottom_right;
    struct object top_right;
    long k;

    shining = 0;
    music_stop();
    switch (stage) {
    case STAGE_LAUNCH_OCTOPUS: BOSS(2, missile_set, "OCTOBOSS.FRS"); break;
    case STAGE_CHILL_PENGUIN: BOSS(4, ice_set, "PENGBOSS.FRS"); break;
    case STAGE_ARMORED_ARMADILLO: BOSS(8, wheel_set, "DILOBOSS.FRS"); break;
    case STAGE_FLAME_MAMMOTH: BOSS(0x10, flare_set, "FLAMBOSS.FRS"); break;
    case STAGE_STORM_EAGLE: BOSS(0x20, egg_set, "EAGLBOSS.FRS"); break;
    case STAGE_BOOMER_KUWANGER: BOSS(0x40, boomer_set, "BOOMER.FRS"); break;
    case STAGE_SPARK_MANDRILL: BOSS(0x80, spark_set, "SPRKBOSS.FRS"); break;
    case STAGE_STING_CHAMELEON: BOSS(0x100, drop_set, "STNGBOSS.FRS"); break;
    default: return;
    }
    load_sprite_file("BOSSOPEN.FRS", &stage_frames[100], load_end, sprite_memory_end - load_end,
                     (char *)palette_sets[48]);
    load_stage_blocks("BOSSDEMO.BLS", 0, 0x80, (char *)palette_sets[32]);
    load_stage_map("BSSDML0.SCS", 0, 0x80);
    load_stage_blocks("BOSSDEMO.BLS", 1, 1, (char *)palette_sets[32]);
    load_stage_map("BSSDML1.SCS", 1, 0);
    open_game_file("STAT\\BLANK.STS");
    picture_read(common_memory_end, 0);
    music_play(1, 1);
    memset(palette, 0, 0x300);
    palette_set_band(48, 8, 3);
    screen_fine_y = y & 15;             /* y isn't set yet */
    picture_draw(common_memory_end, 0);
    KEYS_CLEAR();
    screen_present();
    palette_fade_in();
    sky_x = 0;
    sky_y = 400;
    x = 0;
    y = 0;
    for (i = 0; i < 3; i++) {
        start = ticks;
        top_left.x = 32;
        top_left.y = 0;
        top_left.facing.all = RIGHT;
        top_right.x = 288;
        top_right.y = 0;
        top_right.facing.all = RIGHT;
        bottom_left.x = 32;
        bottom_left.y = 200;
        bottom_left.facing.all = RIGHT;
        bottom_right.x = 288;
        bottom_right.y = 200;
        bottom_right.facing.all = RIGHT;
        sound_play(SND_SELECT_CHOSEN);
        for (j = 0; j < 8; j++) {
            top_left.x += 32;
            top_left.y += 24;
            top_right.x -= 32;
            top_right.y += 24;
            bottom_left.x += 32;
            bottom_left.y -= 24;
            bottom_right.x -= 32;
            bottom_right.y -= 24;
            if (j < 14) {
                object_set_frame(&top_left, &stage_frames[100]);
                object_set_frame(&top_right, &stage_frames[101]);
                object_set_frame(&bottom_left, &stage_frames[102]);
                object_set_frame(&bottom_right, &stage_frames[103]);
            } else {
                object_set_frame(&top_left, &stage_frames[104]);
                object_set_frame(&top_right, &stage_frames[105]);
                object_set_frame(&bottom_left, &stage_frames[106]);
                object_set_frame(&bottom_right, &stage_frames[107]);
            }
            screen_fine_y = 0;
            picture_draw(common_memory_end, 0);
            if (j < 4) {
                SPRITE_AT(0, 0, top_left);
                SPRITE_AT(0, 0, top_right);
                SPRITE_AT(0, 0, bottom_left);
                SPRITE_AT(0, 0, bottom_right);
            }
            if (j >= 4) {
                name.x = 160;
                name.y = 100;
                object_set_frame(&name, &stage_frames[108]);
                SPRITE_AT(0, 0, name);
            }
            boss_poses[stage](0, 0, 0);
            screen_present();
            if (shining && (unsigned)n <= 15) {
                palette_glow(n, n);
                n--;
            }
        }
        screen_fine_y = 0;
        picture_draw(common_memory_end, 0);
        screen_present();
        while (shining && n) {
            wait_vretrace();
            palette_glow(n, n);
            n--;
        }
        if (i < 1) {
            while (ticks - start < 50 && ticks >= start)
                ;
        } else if (i < 2) {
            while (ticks - start < 75 && ticks >= start)
                ;
        }
        if (i == 1) {
            n = 15;
            shining = 1;
        }
    }
    for (k = 0; k < 8; k++)
        palette_set_band(k + 32, k, 2);
    palette_set_band(8, 11, 2);
    palette_set_band(114, 13, 2);
    for (i = 0; i < 16; i++) {
        screen_fine_y = y & 15;
        back_draw(sky_x, sky_y, 0);
        layer_draw(x, y, 1, 0);
        boss_poses[stage](x, y, 0);
        screen_fine_y = y & 15;
        screen_present();
        palette_glow(i, i);
    }
    while (y < 232) {
        sky_y -= 4;
        y += 4;
        screen_fine_y = y & 15;
        back_draw(sky_x, sky_y, 0);
        layer_draw(x, y, 1, 0);
        boss_poses[stage](x, y, 0);
        screen_fine_y = y & 15;
        screen_present();
    }
    while (y != 200) {
        sky_y += 4;
        y -= 4;
        screen_fine_y = y & 15;
        back_draw(sky_x, sky_y, 0);
        layer_draw(x, y, 1, 0);
        boss_poses[stage](x, y, 0);
        screen_fine_y = y & 15;
        screen_present();
    }
    sound_play(SND_SELECT_BOSS);
    i = 0;
    do {
        screen_fine_y = y & 15;
        back_draw(sky_x, sky_y, 0);
        layer_draw(x, y, 1, 0);
        more = boss_poses[stage](x, y, i);
        boss_name_draw(x, y);
        screen_fine_y = y & 15;
        screen_present();
        if (i < 24)
            palette_set_band((i >> 2) + 40, 2, 3);
        i++;
    } while (more);
    wait_ticks(400, 0);
    music_set_volume(0, 500);
    palette_fade_out();
}

/* n / 120 s, or till a key that skips */
void wait_ticks(int n, short no_skip)
{
    unsigned start;

    start = ticks;
    while (ticks - start < n && start <= ticks && (!skip_key || no_skip))
        ;
}

/* ---- how a boss stands in his introduction ---- */

extern void object_attach(struct object *part, struct object *to, struct frame *frame, short place);

/* Launch Octopus: his arms at the four places his frame gives */
short octopus_pose(int x, int y, int time)
{
    struct object back, left1, left2, body, right1, right2;
    short more;

    more = 1;
    back.x = x + 160;
    back.y = y + 100;
    back.facing.all = LEFT;
    object_set_frame(&back, &stage_frames[missile_set + 1]);
    body.x = x + 160;
    body.y = y + 100;
    body.facing.all = LEFT;
    object_set_frame(&body, &stage_frames[missile_set]);
    switch (time >> 1) {
    case 0:
        object_attach(&right1, &body, &stage_frames[missile_set + 19], 1);
        object_attach(&left1, &body, &stage_frames[missile_set + 19], 2);
        object_attach(&right2, &body, &stage_frames[missile_set + 61], 3);
        object_attach(&left2, &body, &stage_frames[missile_set + 61], 4);
        break;
    case 1: case 2: case 3:
        object_attach(&right1, &body, &stage_frames[missile_set + 26 + ((time - 2) >> 1)], 1);
        object_attach(&left1, &body, &stage_frames[missile_set + 26 + ((time - 2) >> 1)], 2);
        object_attach(&right2, &body, &stage_frames[missile_set + 68 + ((time - 2) >> 1)], 3);
        object_attach(&left2, &body, &stage_frames[missile_set + 68 + ((time - 2) >> 1)], 4);
        /* and on: these are drawn over */
    case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        object_attach(&right1, &body, &stage_frames[missile_set + 29 + ((time - 8) >> 1)], 1);
        object_attach(&left1, &body, &stage_frames[missile_set + 29 + ((time - 8) >> 1)], 2);
        object_attach(&right2, &body, &stage_frames[missile_set + 71 + ((time - 8) >> 1)], 3);
        object_attach(&left2, &body, &stage_frames[missile_set + 71 + ((time - 8) >> 1)], 4);
        break;
    default:
        more = 0;
        object_attach(&right1, &body, &stage_frames[missile_set + 19], 1);
        object_attach(&left1, &body, &stage_frames[missile_set + 19], 2);
        object_attach(&right2, &body, &stage_frames[missile_set + 61], 3);
        object_attach(&left2, &body, &stage_frames[missile_set + 61], 4);
        break;
    }
    SPRITE_AT(x, y, back);
    SPRITE_AT(x, y, left1);
    SPRITE_AT(x, y, left2);
    SPRITE_AT(x, y, body);
    SPRITE_AT(x, y, right1);
    SPRITE_AT(x, y, right2);
    return more;
}

#define POSE(n) object_set_frame(&boss, &stage_frames[n])

short penguin_pose(int x, int y, int time)
{
    struct object boss;
    short more;

    more = 1;
    boss.x = x + 170;
    boss.y = y + 100;
    boss.facing.all = LEFT;
    switch (time >> 3) {
    case 0: POSE(ice_set); break;
    case 1: POSE(ice_set + 1); break;
    case 2: POSE(ice_set + 2); break;
    case 3: POSE(ice_set + 10); break;
    case 4: POSE(ice_set + 16); more = 0; break;
    }
    SPRITE_AT(x, y, boss);
    return more;
}

short armadillo_pose(int x, int y, int time)
{
    struct object boss;
    short more;

    more = 1;
    boss.x = x + 160;
    boss.y = y + 100;
    boss.facing.all = LEFT;
    switch (time >> 3) {
    case 0: POSE(wheel_set); break;
    case 1: POSE(wheel_set + 2); break;
    case 2: POSE(wheel_set + 3); break;
    case 3: more = 0; POSE(wheel_set + 4); break;
    }
    SPRITE_AT(x, y, boss);
    return more;
}

/* Flame Mammoth: his trunk's a sprite of its own */
short mammoth_pose(int x, int y, int time)
{
    struct object boss, trunk;
    short more;

    more = 1;
    boss.x = x + 160;
    boss.y = y + 100;
    boss.facing.all = LEFT;
    switch (time >> 2) {
    case 0: case 1: case 2:
        boss.frame = &stage_frames[flare_set + 6];
        trunk.frame = &stage_frames[flare_set + 15];
        break;
    case 3: case 4:
        boss.frame = &stage_frames[flare_set + 6];
        trunk.frame = &stage_frames[flare_set + 19];
        break;
    case 5:
        boss.frame = &stage_frames[flare_set + 6];
        trunk.frame = &stage_frames[flare_set + 21];
        break;
    case 6:
        boss.frame = &stage_frames[flare_set + 12];
        trunk.frame = &stage_frames[flare_set + 16];
        break;
    case 7:
        more = 0;
        boss.frame = &stage_frames[flare_set + 12];
        trunk.frame = &stage_frames[flare_set + 17];
        break;
    }
    object_set_frame(&boss, boss.frame);
    trunk.facing.all = boss.facing.all;
    trunk.x = boss.points[4];
    trunk.y = boss.points[5];
    SPRITE_AT(x, y, boss);
    SPRITE_AT(x, y, trunk);
    return more;
}

short eagle_pose(int x, int y, int time)
{
    struct object boss;
    short more;

    more = 1;
    boss.x = x + 156;
    boss.y = y + 100;
    boss.facing.all = LEFT;
    switch (time >> 2) {
    case 0: case 1: POSE(egg_set); break;
    case 2: case 3: POSE(egg_set + 2); break;
    case 4: POSE(egg_set + 14); break;
    case 5: more = 0; POSE(egg_set + 15); break;
    }
    SPRITE_AT(x, y, boss);
    return more;
}

short kuwanger_pose(int x, int y, int time)
{
    struct object boss;
    short more;

    more = 1;
    boss.x = x + 164;
    boss.y = y + 100;
    boss.facing.all = LEFT;
    switch (time >> 2) {
    case 0: case 1: POSE(boomer_set); break;
    case 2: POSE(boomer_set + 1); break;
    case 3: POSE(boomer_set + 2); break;
    case 4: POSE(boomer_set + 3); break;
    case 5: POSE(boomer_set + 4); break;
    case 6: more = 0; POSE(boomer_set + 5); break;
    }
    SPRITE_AT(x, y, boss);
    return more;
}

short mandrill_pose(int x, int y, int time)
{
    struct object boss;
    short more;

    more = 1;
    boss.x = x + 158;
    boss.y = y + 100;
    boss.facing.all = LEFT;
    switch (time >> 2) {
    case 0: case 1: POSE(spark_set + 2); break;
    case 2: POSE(spark_set + 3); break;
    case 3: POSE(spark_set + 4); break;
    case 4: POSE(spark_set + 3); break;
    case 5: POSE(spark_set + 2); break;
    case 6: more = 0; POSE(spark_set + 5); break;
    }
    SPRITE_AT(x, y, boss);
    return more;
}

#undef POSE

/* Sting Chameleon: his tongue comes out and goes back, twice */
short chameleon_pose(int x, int y, int time)
{
    struct object boss, tongue;
    short more;

#define POSE(n) boss.frame = &stage_frames[drop_set + n]
#define TONGUE(n) tongue.frame = &stage_frames[drop_set + n]
    more = 1;
    boss.x = x + 160;
    boss.y = y + 100;
    boss.facing.all = LEFT;
    tongue.frame = 0;
    switch (time >> 2) {
    case 0: POSE(15); break;
    case 1: POSE(16); break;
    case 2: POSE(17); break;
    case 3: POSE(18); break;
    case 4: case 5: POSE(19); break;
    case 6: POSE(18); break;
    case 7: case 8: POSE(16); break;
    case 9: POSE(17); break;
    case 10: case 11: POSE(20); break;
    case 12: POSE(17); break;
    case 13: case 14: POSE(21); break;
    case 15: case 16: POSE(16); break;
    case 17: POSE(22); TONGUE(23); break;
    case 18: POSE(22); TONGUE(24); break;
    case 19: POSE(22); TONGUE(25); break;
    case 20: POSE(22); TONGUE(24); break;
    case 21: POSE(22); TONGUE(23); break;
    case 22: POSE(17); break;
    case 23: POSE(22); TONGUE(23); break;
    case 24: POSE(22); TONGUE(24); break;
    case 25: POSE(22); TONGUE(25); break;
    case 26: POSE(22); TONGUE(24); break;
    case 27: POSE(22); TONGUE(23); break;
    case 28: more = 0; POSE(16); break;
    }
#undef POSE
#undef TONGUE
    object_set_frame(&boss, boss.frame);
    SPRITE_AT(x, y, boss);
    if (tongue.frame) {
        tongue.facing.all = boss.facing.all;
        tongue.x = boss.points[4];
        tongue.y = boss.points[5];
        SPRITE_AT(x, y, tongue);
    }
    return more;
}

/* his name under him, in the middle */
void boss_name_draw(int x, int y)
{
    unsigned char *s, c;

    s = boss_names[stage];
    text_object.x = x + (160 - strlen((char *)s) * 8 / 2);
    text_object.y = y + 184;
    text_object.facing.all = RIGHT;
    while ((c = *s++) != 0) {
        if (c != (unsigned char)' ') {
            object_set_frame(&text_object, &vram_frames[c - 32]);
            SPRITE_AT(x, y, text_object);
        }
        text_object.x += 8;
    }
}

/* a band of the picture's colours kept as a set */
void palette_keep_band(int band)
{
    long i;

    for (i = 0; i < 16; i++) {
        palette_sets[115][i].r = ((unsigned char *)palette)[band * 48 + i * 3 + 0];
        palette_sets[115][i].g = ((unsigned char *)palette)[band * 48 + i * 3 + 1];
        palette_sets[115][i].b = ((unsigned char *)palette)[band * 48 + i * 3 + 2];
    }
}

extern int capsule_x, capsule_y;        /* where the new weapon's picture is drawn from (layer 1) */
extern int gun_x, gun_y;                /* the floor X tries it on (layer 2) */
extern int sky_x, sky_y;                /* and behind them */
extern int shake_x;
extern int trying;                      /* he has fired */
extern signed char weapons_given[8];           /* by stage, from 1 */
extern char *weapon_titles[8][2];
extern int weapon, beam_floor, shot_level;
extern unsigned char script_keys, script_keys2;
extern void weapon_load(int weapon);
extern int weapon_bands[];
extern void player_update(void);
extern void shot_fire(int weapon, int level);
extern void shots_update(void);
extern void objects_restart(void);

#define VIEW_DRAW() \
    screen_fine_y = capsule_y & 15; \
    back_draw(sky_x, sky_y, 0); \
    layer_draw(capsule_x, capsule_y, 1, 0)
#define VIEW_SHOW() \
    screen_fine_y = capsule_y & 15; \
    screen_present()
#define VIEW_CAMERA() \
    camera_x = capsule_x; \
    camera_y = capsule_y
#define SPRITE_LIST(list, count) \
    for (i = 0; i < count; i++) \
        sprite_draw(camera_x + shake_x, &list[i])

short weapon_x_lands(void);
short weapon_x_leaves(void);
void weapon_x_tries(void);

/* after a Maverick: X in his capsule gets the weapon, then comes down and tries it */
void weapon_get(void)
{
    long i, j;

    load_stage_blocks("SUIT.BLS", 0, 0x80, (char *)palette_sets[32]);
    load_stage_map("SUIT.SCS", 0, 0x80);
    load_stage_blocks("GUN.BLS", 1, 1, (char *)palette_sets[32]);
    load_stage_map("GUN.SCS", 1, 0);
    copy_layer(2, 1);
    load_stage_map("WPNGL2.SCS", 2, 0);
    for (i = 0; i < 8; i++)
        palette_set_band(i + 32, i, 2);
    music_stop();
    load_end = music_load("WEP_GET.XMI", 1, song_buffer, 0x5400);
    load_end = sound_load("MMX39.RAW", 15, effects_end, (char *)sound_table - effects_end);
    music_play(1, 0);
    palette_keep_band(8);
    palette_set_band(43, 11, 2);
    palette_set_colors(115, 5, 37, 5);
    palette_set_band(114, 13, 2);
    KEYS_CLEAR();
    sky_x = 0;
    sky_y = 208;
    capsule_x = 0;
    capsule_y = 0;
    for (i = 0; i < 27; i++) {
        VIEW_DRAW();
        VIEW_CAMERA();
        VIEW_SHOW();
        if (!screen_lit)
            palette_fade_in();
        sky_y -= 8;
        capsule_y += 8;
    }
    sky_y += 8;
    capsule_y -= 8;
    wait_ticks(100, 0);
    if (skip_key < -1)
        goto end;
    sound_play(SND_CHOSEN);
    for (i = 0; i < 16; i++) {
        wait_vretrace();
        palette_glow(i ^ 15, 15);
    }
    /* the picture with the armour X has */
    sky_x += (*(unsigned short *)&upgrades & 15) * 320 + 320;
    if (upgrades.arms)
        capsule_x += 640;
    else
        capsule_x += 320;
    VIEW_DRAW();
    VIEW_CAMERA();
    VIEW_SHOW();
    for (i = 0; i < 16; i++) {
        wait_vretrace();
        palette_glow(i, 15);
    }
    text_type(216, 24, "YOU GET");
    text_type(216, 40, weapon_titles[stage - 1][0]);
    text_type(216, 48, weapon_titles[stage - 1][1]);
    wait_ticks(100, 0);
    if (skip_key < -1)
        goto end;
    i = stage;
    weapon = weapons_given[i - 1];
    weapon_load(weapon);
    palette_set_band(weapon_bands[weapon], 8, 3);
    palette_set_band(weapon_bands[weapon] + 2, 10, 3);
    for (i = 0; i < 16; i++)
        palette_glow(i ^ 15, 15);
    palette_set_colors(weapon_bands[weapon], 5, 37, 5);
    for (i = 0; i < 16; i++)
        palette_glow(i, 15);
    wait_ticks(400, 0);
    if (skip_key < -1)
        goto end;
    for (i = 0; i < 12; i++) {
        wait_vretrace();
        palette_dim(i ^ 15, 15);
    }
    gun_x = 320;
    gun_y = 208;
    for (i = 0; i < 41; i++) {
        VIEW_DRAW();
        layer_draw(gun_x, gun_y, 2, 1);
        VIEW_CAMERA();
        VIEW_SHOW();
        gun_x -= 8;
    }
    VIEW_CAMERA();
    gun_x += 8;
    beam_floor = capsule_y + 120;
    player.x = capsule_x + 32;
    player.y = capsule_y - 16;
    player.steps = 0;
    player.facing.all = RIGHT;
    object_set_frame(&player, &x_frames[XF_BEAM]);
    sprite_single_set = 0;
    sound_play(SND_BEAM_IN);
    while (!weapon_x_lands()) {
        VIEW_DRAW();
        layer_draw(gun_x, gun_y, 2, 1);
        if (sprite_single_set > 0)
            for (j = 0; j < sprite_single_set; j++)
                sprite_draw(camera_x + shake_x, &sprites_top[j]);
        VIEW_SHOW();
        sprite_single_set = 0;
    }
    weapon_x_tries();
    VIEW_CAMERA();
    sprite_single_set = 0;
    player.steps = 4;
    sound_play(SND_BEAM_OUT);
    while (!weapon_x_leaves()) {
        VIEW_DRAW();
        layer_draw(gun_x, gun_y, 2, 1);
        if (sprite_single_set > 0)
            for (i = 0; i < sprite_single_set; i++)
                sprite_draw(j = camera_x + shake_x, &sprites_top[i]);
        VIEW_SHOW();
        sprite_single_set = 0;
    }
    music_set_volume(0, 500);
    for (i = 0; i < 27; i++) {
        VIEW_DRAW();
        layer_draw(gun_x, gun_y, 2, 1);
        VIEW_SHOW();
        sky_y += 8;
        capsule_y += 8;
        gun_y -= 8;
    }
end:
    palette_fade_out();
    game_flags &= NOT16(G_WON);
}

/* X beams down: 1 once he stands */
short weapon_x_lands(void)
{
    short done;

    done = 0;
    if (player.steps == 0) {
        push_y = 16;
        if (player.bottom + 16 >= beam_floor) {
            sound_play(SND_LAND);
            player.steps++;
            player.y += push_y;
        } else
            player.y += 16;
        object_set_frame(&player, &x_frames[XF_BEAM]);
    } else if (player.steps < (short)2)
        object_set_frame(&player, &x_frames[player.steps++ + XF_BEAM]);
    else if (player.steps <= (short)4)
        object_set_frame(&player, &x_frames[player.steps++ + (XF_BEAM_FORMS - 2)]);
    else
        done = 1;
    sprite_single(camera_x, camera_y, &player, player.frame);
    return done;
}

/* and up again: 1 once he's gone */
short weapon_x_leaves(void)
{
    short done;

    done = 0;
    if (player.bottom >= camera_y) {
        if (player.steps == 0) {
            player.y -= 16;
            object_set_frame(&player, &x_frames[XF_BEAM]);
        } else if (player.steps < (short)2)
            object_set_frame(&player, &x_frames[player.steps-- + XF_BEAM]);
        else if (player.steps <= (short)4)
            object_set_frame(&player, &x_frames[player.steps-- + (XF_BEAM_FORMS - 2)]);
    } else
        done = 1;
    sprite_single(camera_x, camera_y, &player, player.frame);
    return done;
}

/* he fires it twice (the Fire Wave eight times), full of energy before and after */
void weapon_x_tries(void)
{
    long k, j, tries, i, times;

    player.type = XT_WIN_WALK;
    player.anim_step = 0;
    for (i = 0; i < 5; i++) {
        *(short *)&player_shots[i].flags = 0;
        player_shots[i].state = 0;
    }
    weapon_energy[stage] = 28;
    if (stage == STAGE_FLAME_MAMMOTH)
        times = 8;
    else
        times = 2;
    trying = 0;
    for (tries = 0; tries < times; tries++) {
        do {
            sprite_single_set = 0;
            sprite_count_2 = 0;
            sprite_count_3 = 0;
            shot_level = -1;
            VIEW_DRAW();
            layer_draw(gun_x, gun_y, 2, 1);
            player.state |= X_HELD;
            script_keys2 = 0;
            if (!trying) {
                script_keys = K_FIRE_HELD | K_FIRE;
                trying = 1;
            } else if (stage == STAGE_FLAME_MAMMOTH)
                script_keys = K_FIRE_HELD;
            else
                script_keys = 0;
            player_update();
            VIEW_CAMERA();
            if (shot_level >= 0)
                shot_fire(weapon, shot_level);
            shots_update();
            objects_restart();
            sprite_single(camera_x, camera_y, &player, player.frame);
            if (sprite_single_set > 0)
            for (i = 0; i < sprite_single_set; i++)
                sprite_draw(camera_x + shake_x, &sprites_top[i]);
            for (j = 0; j < sprite_count_2; j++)
                sprite_draw(camera_x + shake_x, &sprites_2[j]);
            for (k = 0; k < sprite_count_3; k++)
                sprite_draw(camera_x + shake_x, &sprites_3[k]);
            VIEW_SHOW();
            frame_count++;
            (*(unsigned char *)&frame_parity)++;
        } while (player_shots[0].flags.on_screen);
        trying = 0;
    }
    weapon_energy[stage] = 28;
}

void glyph_draw(int x, int y, signed char c);

/* text a character at a time */
void text_type(int x, int y, signed char *s)
{
    signed char *p;
    long at;

    for (p = s, at = x; *p; p++, at += 8) {
        glyph_draw(at, y, *p);
        screen_present();
        wait_ticks(12, 0);
    }
}

void glyph_draw(int x, int y, signed char c)
{
    text_object.x = camera_x + x;
    text_object.y = camera_y + y;
    text_object.facing.all = RIGHT;
    if (c >= (signed char)33 && c <= (signed char)122) {
        object_set_frame(&text_object, &vram_frames[c - 32]);
        if ((short)sprite_setup(camera_x, camera_y, &text_object, text_object.frame, sprites_top))
            sprite_draw(camera_x, sprites_top);
    }
}
