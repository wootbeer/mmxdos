/* The start of the game: from main and the game's loop down to reading files, the timer, the
 * keyboard and object_set_frame. main and game_loop aren't written yet. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include "mmx.h"

struct scroll {                         /* where a layer is, and may go */
    int x, y;
    int width, height;
    int left_map, right_map;
    int left, right;
};
struct layer {                          /* one of the stage's layers */
    char *blocks;                       /* 16x16 pixels each */
    int block_count;
    short *map;                         /* rows of block numbers */
    struct scroll *scroll;
    int *rows;                          /* where each starts in map */
    int *attributes;
    int attribute_count;
    char *flags, *flags_end;
    int _24;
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
extern int skip_key;
extern int player_energy_max;
extern unsigned char scan_code, byte_09291F, byte_092920, byte_2AFFE6;
extern unsigned char last_key;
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
    int i;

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
    int count;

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
            byte_2AFFE6 &= ~0xF;
        if (charged && screen_lit && !(AS_INT(game_flags) & 8)) {
            charge_time++;
            if (charge_time > 967)
                charge_time = 960;
        }
        if (!(ticks & 3)) {
            read_controls();
            if (scan_code == (unsigned char)0x44)       /* F10 */
                skip_key = -1;
            else if ((AS_INT(byte_09291F) & 0x80 || AS_INT(byte_092920) & 0x80) && skip_key != -1)
                skip_key = -2;
            else if ((AS_INT(byte_09291F) & 0x40 || AS_INT(byte_092920) & 0x40) && skip_key != -1)
                skip_key = -3;
           
            /* the special shot's: down, down and forwards, forwards */
#define DIRECTIONS (unsigned char)(last_key & 0xF)
#define FIRE (AS_INT(last_key) & 0x20)
            if (special_count <= 0) {
                if (DIRECTIONS == (unsigned char)4)
                    special_count = 1;
            } else if (!(AS_INT(upgrades) & 0x10) || player.hits < player_energy_max)
                special_count = 0;
            else {
                if (special_count < 16) {
                    if (FIRE)
                        special_count = 0;
                    else if (AS_INT(player.facing) & 0x80) {
                        if (DIRECTIONS == (unsigned char)2)
                            special_count = 32;
                        else if (AS_INT(last_key) & 2 && !(AS_INT(last_key) & 8))
                            special_count = 16;
                        else if (DIRECTIONS == (unsigned char)4 && special_count < 15)
                            special_count++;
                        else
                            special_count = 0;
                    } else {
                        if (DIRECTIONS == (unsigned char)1)
                            special_count = 32;
                        else if (AS_INT(last_key) & 1 && !(AS_INT(last_key) & 8))
                            special_count = 16;
                        else if (DIRECTIONS == (unsigned char)4 && special_count < 15)
                            special_count++;
                        else
                            special_count = 0;
                    }
                } else if (special_count < 32) {
                    if (FIRE)
                        special_count = 0;
                    else if (AS_INT(player.facing) & 0x80) {
                        if (DIRECTIONS == (unsigned char)2)
                            special_count = 32;
                        else if (AS_INT(last_key) & 2 && !(AS_INT(last_key) & 8) && special_count < 31)
                            special_count++;
                        else
                            special_count = 0;
                    } else {
                        if (DIRECTIONS == (unsigned char)1)
                            special_count = 32;
                        else if (AS_INT(last_key) & 1 && !(AS_INT(last_key) & 8) && special_count < 31)
                            special_count++;
                        else
                            special_count = 0;
                    }
                } else if (AS_INT(player.facing) & 0x80) {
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
    unsigned start;
    unsigned char key;
    int nothing;

    start = ticks;
    key = last_key;
    while (key == last_key && ticks - start < 200)
        ;
    return nothing;
}

#define SET(side, sign, from) { \
    int n; \
    n = from; \
    obj->side = at sign n; \
}
/* an object's frame: its hitboxes go with it, turned when it faces left */
void object_set_frame(struct object *obj, struct frame *frame)
{
    int at;

    obj->frame = frame;
    at = obj->y;
    SET(top, +, frame->top);
    SET(bottom, +, frame->bottom);
    SET(boxes[2], +, frame->boxes[2]);
    SET(boxes[3], +, frame->boxes[3]);
    SET(boxes[5], +, frame->boxes[5]);
    SET(boxes[7], +, frame->boxes[7]);
    SET(boxes[9], +, frame->boxes[9]);
    SET(boxes[11], +, frame->boxes[11]);
    at = obj->x;
    if (AS_INT(obj->facing) & 0x80) {
        SET(left, -, frame->right);
        SET(right, -, frame->left);
        SET(boxes[0], -, frame->boxes[1]);
        SET(boxes[1], -, frame->boxes[0]);
        SET(boxes[4], -, frame->boxes[4]);
        SET(boxes[6], -, frame->boxes[6]);
        SET(boxes[8], -, frame->boxes[8]);
        SET(boxes[10], -, frame->boxes[10]);
    } else {
        SET(left, +, frame->left);
        SET(right, +, frame->right);
        SET(boxes[0], +, frame->boxes[0]);
        SET(boxes[1], +, frame->boxes[1]);
        SET(boxes[4], +, frame->boxes[4]);
        SET(boxes[6], +, frame->boxes[6]);
        SET(boxes[8], +, frame->boxes[8]);
        SET(boxes[10], +, frame->boxes[10]);
    }
}

/* ---- palettes ---- */

struct palette_zone_y { int y, from, to; short down, up; };
struct palette_zone_x { int x; short right, left; };
extern struct { int count; struct palette_zone_y at[4]; } palette_zones_y[];
extern struct { int count; struct palette_zone_x at[8]; } palette_zones_x[];
extern int stage, stages_done;
extern int last_x, last_y;
extern struct rgb { unsigned char r, g, b; } palette[256], palette_now[256], palette_sets[][16];
extern short palette_changed;
extern void palette_set_band(int set, int band, int unused);
#define ON ((unsigned)stage >= 0 ? 3 : 0)        /* always 3, but the compiler shows a test was there */

/* the bands to change as X crosses one of the stage's lines; where he crossed it */
int palette_zones(void)
{
    int i, count, count2, at;
    int from, to;
    short set, one, other, down, up;
    int crossed;
    int n;

    set = 0;
    crossed = player.x;
    count = palette_zones_x[stage].count;
    for (i = 0; i < count; i++) {
        at = palette_zones_x[stage].at[i].x;
        one = palette_zones_x[stage].at[i].right;
        other = palette_zones_x[stage].at[i].left;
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
            up = palette_zones_y[stage].at[i].up;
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
        if (stages_done & 4) {
            palette_set_band(0x30, 1, ON);
            palette_set_band(0x32, 2, ON);
            palette_set_band(0x34, n, n = ON);
            palette_set_band(0x31, 5, ON);
            palette_set_band(0x33, 6, ON);
        } else {
            palette_set_band(0x28, 5, ON);
            palette_set_band(0x26, 6, ON);
        }
        break;
    case 16:
        if (stages_done & 4) {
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
        if (stages_done & 4) {
            palette_set_band(0x32, 2, ON);
            palette_set_band(0x28, 5, ON);
            palette_set_band(0x33, 6, ON);
        } else {
            palette_set_band(0x28, 5, ON);
            palette_set_band(0x26, 6, ON);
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
        if (stages_done & 0x20) {
            palette_set_band(0x38, 2, ON);
            palette_set_band(0x3A, n, n = ON);
            palette_set_band(0x27, 7, ON);
        } else {
            palette_set_band(0x27, 7, ON);
        }
        break;
    case 21:
        if (stages_done & 0x20) {
            palette_set_band(0x38, 2, 3);
            palette_set_band(0x23, 3, 3);
            palette_set_band(0x27, 7, 3);
        } else {
            palette_set_band(0x27, 7, 3);
        }
        break;
    case 22:
        if (!(stages_done & 0x20)) {
            palette_set_band(0x22, 2, 3);
            palette_set_band(0x2D, 7, 3);
        } else {
            palette_set_band(0x38, 2, 3);
            palette_set_band(0x23, 3, 3);
            palette_set_band(0x2D, 7, 3);
        }
        break;
    case 23:
        if (!(stages_done & 0x20)) {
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
        if (!(stages_done & 0x20)) {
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
    int i;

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
    int count;
    struct { int from, to, least, most; } at[13];
} camera_areas_x[], camera_areas_y[];
extern int sprite_single(int camera_x, int camera_y, struct object *obj, struct frame *frame);
#define ABS(x) ((x) < 0 ? -(x) : (x))

/* after X, 10 pixels a frame at most */
void camera_follow_x(void)
{
    int x, away;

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
    int y, to, away;

    y = camera_y;
    if (y + 96 > player.bottom && !(game_flags & 0x8000)) {
        away = player.bottom - 96 - y;
        if (away > ABS(push_y))
            y += 4;
        else if (away < -ABS(push_y))
            y -= 4;
        else
            y = player.bottom - 96;
    } else if (y + 160 < player.bottom && !(game_flags & 0x8000)) {
        away = player.bottom - 160 - y;
        if (away > ABS(push_y))
            y += 4;
        else if (away < -ABS(push_y))
            y -= 4;
        else
            y = player.bottom - 160;
    } else if (!(AS_INT(player.status) & 0x1F)) {
        to = player.bottom - 136;
        away = to - y;
        if (away > 4)
            y += 4;
        else if (away < -4)
            y -= 4;
        else
            y = to;
    }
    camera_y = y;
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
    case 6:
        if (player.y >= 0x1160 && player.y <= 0x11FF && player.x <= 0x500)
            *most = 0x500;
        else if (AS_INT(game_flags) & 4) {
            *least = SCROLL->left;
            *most = SCROLL->right;
        } else if (AS_INT(game_flags) & 2 && player.y >= 0x450)
            *least = 0x5F0;
        break;
    case 9:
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
    case 10:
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
    case 11:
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
    case 6:
        if (AS_INT(game_flags) & 4) {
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
    int i, count;
    int from, to, least, most;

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
                if (camera_last_x < least && !(game_flags & 0x8000)) {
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
                if (camera_last_x + 320 > most && !(game_flags & 0x8000)) {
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
                if (camera_last_y < from && !(game_flags & 0x8000)) {
                    camera_y = camera_last_y + 6;
                    if (camera_y >= from)
                        camera_y = from;
                } else
                    camera_y = from;
            }
            if (camera_y + 200 > to) {
                if (camera_last_y + 200 > to && !(game_flags & 0x8000)) {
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

/* stage_select, sub_013C74 */

extern struct weapon_item { int stages; int _4[3]; } weapon_items[];
extern int weapon;
extern int weapon_bands[];
extern struct object player_shots[5];
extern void weapon_load(int weapon);

/* the next weapon X has */
void weapon_next(void)
{
    int next, i, done;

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

/* status_screen, sub_01507F */

/* ---- dialogs ---- */

extern struct dialog {
    unsigned short block;               /* the box's first block */
    int left, top, right, bottom;       /* the box, from layer 2's corner */
    int talk_x, talk_y;                 /* from the camera's */
    int speaker;                        /* 0x80: none */
    int speaker_x, speaker_y;
    unsigned char speaker_facing;
    int pages, lines[12];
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
extern unsigned char byte_09291D, byte_092921, byte_092922;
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
 * speaker's own */
int dialog_run(int n, short go)
{
    struct dialog *d;
    int i;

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
        sound_play(14);
        return dialog_state;
    } else {
        switch (dialog_step) {
        case 0:
            if (dialog_box_open()) {
                skip_key = 0;
                scan_code = 0;
                last_key &= 0x30;
                byte_09291D = 0;
                byte_09291F &= 0x30;
                byte_092920 &= 0x30;
                byte_092921 = 0;
                byte_092922 = 0;
                dialog_step++;
            }
            dialog_speaker_draw();
            break;
        case 1:
            dialog_text_start(d->talk_x, d->talk_y, d->text[dialog_page][dialog_line], d->speaker);
            speaker.flags.f14 = 0;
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
                    if (!speaker.flags.f14) {
                        if (dialog_speaker != 0x80)
                            anim_goto(speaker_scripts[dialog_speaker].at, &speaker, 0x8002);
                        speaker.flags.f14 = 1;
                    }
                    if (dialog_wait()) {
                        dialog_page++;
                        if (dialog_page < d->pages) {
                            dialog_line = 0;
                            dialog_step = 1;
                        } else {
                            speaker.flags.f15 = 0;
                            dialog_step++;
                            if (dialog_speaker != 0x80)
                                anim_goto(speaker_scripts[dialog_speaker].at, &speaker, 0x8000);
                        }
                    }
                }
            } else
                sound_play(16);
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
    int i, j;
    unsigned char c;

    text_object.x = talk_x;
    text_object.y = talk_y;
    text_object.facing.all = 0;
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
    if (AS_INT(last_key) & 0x20)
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
        speaker.flags.f15 = 1;
        object_set_frame(&speaker, anim_frame);
        dialog_state |= (short)((anim_args[1] & 0x3FFF) | 0x4000);
        break;
    case 0x7FFE:
        speaker.flags.f15 = 1;
        object_set_frame(&speaker, &stage_frames[*(int *)anim_frame + anim_args[0]]);
        dialog_state |= (short)((anim_args[1] & 0x3FFF) | 0x4000);
        break;
    case 0x7FFD:
        dialog_state |= (short)((anim_args[0] & 0x3FFF) | 0x4000);
        break;
    case 0x7FFC:
        speaker.flags.f15 = 0;
        break;
    }
    if (speaker.flags.f15)
        sprite_list_3(camera_x, camera_y, &speaker, speaker.frame);
}

/* a cursor that blinks till the shot key */
short dialog_wait(void)
{
    struct object cursor;

    cursor.x = cursor_x;
    cursor.y = cursor_y;
    cursor.facing.all = 0;
    object_set_frame(&cursor, vram_frames);
    if (!(AS_INT(frame_count) & 8))
        sprite_list_3(camera_x, camera_y, &cursor, cursor.frame);
    return (AS_INT(last_key) & 0x20) != 0;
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
    int high, wide;
    int i, j;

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
    int closed;
    int i, j;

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
    int n;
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
    int i;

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
    int i;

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

/* sub_015F04, maverick_intro */

/* n / 120 s, or till a key that skips */
void wait_ticks(int n, short no_skip)
{
    unsigned start;

    start = ticks;
    while (ticks - start < n && start <= ticks && (!skip_key || no_skip))
        ;
}

/* 016E85-018388 */

extern int sprites_top[];
extern int sprite_setup(int camera_x, int camera_y, struct object *obj, struct frame *frame, int *out);
extern void sprite_draw(int camera_x, int *sprite);
extern void screen_present(void);
void glyph_draw(int x, int y, signed char c);

/* text a character at a time */
void text_type(int x, int y, signed char *s)
{
    signed char *p;
    int at;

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
    text_object.facing.all = 0;
    if (c >= (signed char)33 && c <= (signed char)122) {
        object_set_frame(&text_object, &vram_frames[c - 32]);
        if ((short)sprite_setup(camera_x, camera_y, &text_object, text_object.frame, sprites_top))
            sprite_draw(camera_x, sprites_top);
    }
}
