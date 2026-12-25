/* The menus: options, the title, text, the opening, the ending, saved games. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mmx.h"

/* the options, as MMX.OPT keeps them (but for the names) */
#pragma pack(1)
struct key_name { unsigned char code; char name[7]; };
struct button { unsigned char id, code; char name[7]; };
struct speed { unsigned char id, ticks, skip; char name[27]; };
struct options {
    unsigned control:2;                 /* 0 the keyboard; a joystick; 2 a gamepad */
    unsigned unused:30;
    unsigned char speed, ticks, skip;
    char speed_name[27];
    struct button keys[5], joystick[5], gamepad[5];
};
struct save {                           /* a saved game */
    char name[13];
    long lives;
    unsigned short upgrades;
    long stages;                         /* the stages beaten, a bit each: so the weapons */
    long hearts, tanks;                  /* a bit each */
};
struct menu_item { int x, y, text_x, text_y; char text[33]; };
#pragma pack()

extern struct options options, options_default;
extern struct speed speeds[6];
extern struct key_name key_names[67], joystick_names[3], gamepad_names[5];
extern unsigned char key_codes[9], joystick_codes[5];
extern struct menu_item title_items[4];
extern char control_names[][31], button_names[][7];
extern struct save saves[10];
extern int bit_masks[13];

extern FILE *file;
extern struct object text_object;       /* what text is drawn with */
extern struct frame vram_frames[], lit_frames[];
extern char palette_sets[][48];
extern char sprite_memory[];
extern char lit_sprites[];
extern char *load_end;

extern volatile unsigned char scan_code, keys_held, keys2_held, keys_held_kbd, keys_held_joy, keys2_kbd,
    keys2_joy;
extern volatile int skip_key;       /* the keyboard interrupt sets it */
extern volatile unsigned ticks;
extern short screen_lit;                /* the picture is faded in */
extern int opening_sample_1, opening_sample_2;
extern int screen_fine_y;
extern int opening_step;
extern int layer0_x, layer0_y, layer1_x, layer1_y;
extern int light, light_next;           /* the screen's: 15 as it is, 0 dark */
extern signed char opening_model[], opening_text[], opening_arms[], opening_inside[], opening_warning[];
extern signed char ending_text_1[], ending_text_2[];

extern void load_stage_map(char *name, int layer, int flags);
extern void load_stage_blocks(char *name, int layer, int flags, char *colours);
extern void copy_layer(int to, int from);
extern char *music_load(char *name, int id, char *buf, int max);
extern char *sound_load(char *name, int id, char *buf, int max);
extern char *effects_end;
extern unsigned char palette[768];
extern char picture[];
extern int lit_most;
extern unsigned char pad;               /* the joystick's buttons, 0 when down */
extern struct object player;
extern int beam_floor, start_x;
extern void layer_draw(int x, int y, int layer, int a);
extern void palette_dim(int most, int light);
extern void palette_glow(int most, int light);
extern void palette_set_dim(int set, int light);

extern void open_game_file(char *name);
extern char *load_sprite_file(char *name, struct frame *frames, char *buf, int max, char *colours);
extern void screen_present(void);
extern void palette_fade_in(void);
extern void palette_fade_out(void);
struct sprite { char _[0x22]; };        /* one entry of a list: what sprite_setup fills in */
extern struct sprite sprites_2[], sprites_top[];
extern short sprite_setup(int camera_x, int camera_y, struct object *obj, struct frame *frame,
                          struct sprite *sprite);
extern void sprite_draw(int camera_x, struct sprite *sprite);
extern void music_play(int song, int loops);
extern void music_set_volume(int volume, int ms);
extern void music_stop(void);
extern void wait_ticks(int n, int no_skip);
extern void joystick_setup(void);
extern void picture_unpack(void);
extern void picture_read(char *to, int a);
extern void picture_draw(char *from, int a);
extern void back_draw(int x, int y, int a);
extern void glyph_draw(int x, int y, signed char c);
#define CH(c) (signed char)(c)

extern int text_x, text_y, text_pos, text_top, text_scan, text_line;
extern signed char *text;
extern short text_open;
extern int text_lines[10];

short options_check(void);
void text_draw(unsigned char *s, int x, int y, short lit);
short text_run(int x, int y, signed char *s, int mode);
void opening_sound_2(int sample);
void saves_read(void);
void saves_write(void);
void save_draw(int n, short lit, int cursor, short blink);

#define FLAGS(o) (*(unsigned short *)&(o)->flags)

#define KEYS_CLEAR() \
    skip_key = 0; \
    KEYS_CLEAR_2()
#define KEYS_CLEAR_2() \
    scan_code = 0; \
    keys_held &= K_JUMP_HELD | K_FIRE_HELD; \
    keys2_held = 0; \
    keys_held_kbd &= K_JUMP_HELD | K_FIRE_HELD; \
    keys_held_joy &= K_JUMP_HELD | K_FIRE_HELD; \
    keys2_kbd = 0; \
    keys2_joy = 0

/* puts right what isn't an option, and fills in the names; 1 if something was wrong */
short options_check(void)
{
    long i, j;
    long wrong;

    wrong = 0;
    if (options.control == 3) {
        options.control = 0;
        wrong = 1;
    }
    if (options.speed >= (unsigned char)6) {
        options.speed = 2;
        wrong = 1;
    }
    options.ticks = speeds[options.speed].ticks;
    options.skip = speeds[options.speed].skip;
    strcpy(options.speed_name, speeds[options.speed].name);
#define CHECK(buttons, count, names) \
    if (buttons[i].id >= (unsigned char)count) { \
        buttons[i].id = 0; \
        wrong = 1; \
    }
#define SAME(buttons, used, names) \
    for (j = i + 1; j < used; j++) \
        if (buttons[i].id == buttons[j].id) { \
            buttons[j].id = 0; \
            wrong = 1; \
        } \
    buttons[i].code = names[buttons[i].id].code; \
    strcpy(buttons[i].name, names[buttons[i].id].name)
    for (i = 0; i < 5; i++) {
        CHECK(options.keys, 67, key_names);
        SAME(options.keys, 5, key_names);
        CHECK(options.joystick, 3, joystick_names);
        SAME(options.joystick, 2, joystick_names);
        CHECK(options.gamepad, 5, gamepad_names);
        SAME(options.gamepad, 5, gamepad_names);
    }
    return wrong;
}

void options_defaults(void)
{
    memcpy(&options, &options_default, sizeof options);
    options_check();
}

/* where read_controls looks */
void options_apply(void)
{
    key_codes[0] = options.keys[0].code;
    key_codes[1] = options.keys[1].code;
    key_codes[2] = options.keys[2].code;
    key_codes[3] = options.keys[3].code;
    key_codes[4] = options.keys[4].code;
    key_codes[5] = 0x48;
    key_codes[6] = 0x50;
    key_codes[7] = 0x4B;
    key_codes[8] = 0x4D;
    if (options.control) {
        sound_flags |= 1;
        if (options.control == 1) {
            joystick_codes[0] = options.joystick[0].code;
            joystick_codes[1] = options.joystick[1].code;
            joystick_codes[2] = options.joystick[2].code;
            joystick_codes[3] = options.joystick[3].code;
            joystick_codes[4] = options.joystick[4].code;
        } else {
            joystick_codes[0] = options.gamepad[0].code;
            joystick_codes[1] = options.gamepad[1].code;
            joystick_codes[2] = options.gamepad[2].code;
            joystick_codes[3] = options.gamepad[3].code;
            joystick_codes[4] = options.gamepad[4].code;
        }
    } else
        sound_flags &= ~1;
}

void options_save(void)
{
    long i;

    file = fopen("MMX.OPT", "wb");
    if (file) {
        fwrite(&options, 4, 1, file);
        fwrite(&options.speed, 1, 1, file);
        for (i = 0; i < 5; i++) {
            fwrite(&options.keys[i].id, 1, 1, file);
            fwrite(&options.joystick[i].id, 1, 1, file);
            fwrite(&options.gamepad[i].id, 1, 1, file);
        }
        fclose(file);
    }
}

extern int frame_least, frame_most;
extern void sound_init(void);

void options_load(void)
{
    long i;

    file = fopen("MMX.OPT", "rb");
    if (file) {
        fread(&options, 4, 1, file);
        fread(&options.speed, 1, 1, file);
        for (i = 0; i < 5; i++) {
            fread(&options.keys[i].id, 1, 1, file);
            fread(&options.joystick[i].id, 1, 1, file);
            fread(&options.gamepad[i].id, 1, 1, file);
        }
        fclose(file);
        if (options_check()) {
            options_defaults();
            options_save();
        }
    } else {
        options_defaults();
        options_save();
    }
    options_apply();
    frame_least = options.ticks;
    frame_most = options.skip;
    joystick_setup();
    sound_init();
}

/* a line of text on the page */
void text_draw(unsigned char *s, int x, int y, short lit)
{
    text_object.x = x;
    text_object.y = y;
    text_object.facing.all = RIGHT;
    while (*s) {
        if (*s >= (unsigned char)0x21 && *s <= (unsigned char)0x7A) {
            if (lit)
                object_set_frame(&text_object, &lit_frames[*s - 0x20]);
            else
                object_set_frame(&text_object, &vram_frames[*s - 0x20]);
            sprite_setup(0, 0, &text_object, text_object.frame, sprites_2);
            sprite_draw(0, sprites_2);
        }
        text_object.x += 8;
        s++;
    }
}

/* a picture, until a key or for a time */
void picture_show(char *name, int time, int song, int loops)
{
    char path[20];
    unsigned end;

    strcpy(path, "STAT\\");
    strcat(path, name);
    open_game_file(path);
    music_stop();
    if (song >= 0)
        music_play(song, loops);
    picture_unpack();
    screen_present();
    palette_fade_in();
    KEYS_CLEAR();
    end = ticks + time;
    while (!KEY(keys_held, K_FIRE) && (time <= 0 || end > ticks))
        ;
    music_set_volume(0, 500);
    palette_fade_out();
}

/* the title's menu: 1-4, what is chosen; 0 when nobody does (the opening again) */
int title_menu(void)
{
    long choice;
    long x;
    long result;
    long y;
    short chosen;
    long held;
    unsigned idle;
    long i;

    open_game_file("STAT\\TITLE.STS");
    picture_read(sprite_memory, 0);
    load_end = load_sprite_file("VRAMG.FRS", lit_frames, lit_sprites, 0xC000, palette_sets[114]);
    palette_set_band(0, 8, 3);
    palette_set_band(1, 9, 3);
    palette_set_band(2, 10, 3);
    palette_set_band(114, 13, 3);
    music_stop();
    music_play(0, 0);
    choice = 0;
    KEYS_CLEAR();
    held = 0;
    chosen = 0;
    result = 0;
    x = 0;
    y = 0;
    idle = ticks;
    do {
        if (!chosen && KEY(keys_held, K_DOWN) && !(held & K_DOWN)) {
            sound_play(SND_CURSOR);
            held = 4;
            choice++;
            if (choice > 3)
                choice = 0;
            idle = ticks;
        } else if (!chosen && KEY(keys_held, K_UP) && !(held & K_UP)) {
            sound_play(SND_CURSOR);
            held = 8;
            choice--;
            if (choice < 0)
                choice = 3;
            idle = ticks;
        } else if (!KEY(keys_held, K_DOWN | K_UP))
            held = 0;
        screen_fine_y = 0;
        picture_draw(sprite_memory, 0);
        if (chosen) {
            text_object.x = x;
            text_object.y = y;
            text_object.facing.all = RIGHT;
            object_set_frame(&text_object, &fx_frames[(x >> 3) % 3 + FX_CHARGE_1_FLIES]);
            if (sprite_setup(0, 0, &text_object, text_object.frame, sprites_2))
                sprite_draw(0, sprites_2);
            x += 8;
        }
        text_object.x = title_items[choice].x;
        text_object.y = title_items[choice].y;
        text_object.facing.all = RIGHT;
        if (chosen)
            object_set_frame(&text_object, &x_frames[XF_STAND_SHOOT_2]);
        else
            object_set_frame(&text_object, &x_frames[XF_STAND]);
        sprite_setup(0, 0, &text_object, text_object.frame, sprites_2);
        sprite_draw(0, sprites_2);
        if (!chosen && screen_lit && KEY(keys_held, K_FIRE)) {
            keys_held &= ~K_FIRE;
            keys_held_kbd &= ~K_FIRE;
            keys_held_joy &= ~K_FIRE;
            scan_code = 0;
            sound_play(SND_X_SHOT_1);
            chosen = 1;
            result = choice + 1;
            x = text_object.points[4];
            y = text_object.points[5];
        }
        for (i = 0; i < 4; i++)
            text_draw(title_items[i].text, title_items[i].text_x, title_items[i].text_y, choice == i);
        screen_present();
        if (!screen_lit)
            palette_fade_in();
        if (skip_key == -1) {
            chosen = 1;
            x = 336;
        }
        if (!chosen && ticks - idle > 1000) {
            chosen = 1;
            x = 336;
        }
    } while (!chosen || x < 336);
    KEYS_CLEAR_2();
    scan_code = 0;
    palette_fade_out();
    music_set_volume(0, 500);
    options_save();
    return result;
}

/* text a letter at a time, on the world's screen. mode 1: starts one; 2: draws what is out; 3: one
 * letter more; 4: the rest of the line; 0x1000: with sounds.
 * 1: a line ended, 2: the text did, 3: a page did (\p). \u: the rest of the line at once; \1-\9:
 * a sound.
 * NOT YET MATCHING by one jump: past an empty letter the original goes on after `k = j`, this to it. */
short text_run(int x, int y, signed char *s, int mode)
{
    signed char *p;
    long voice;
    long px;
    long i;
    long py;
    long k;
    signed char end;
    signed char *c;
    long j;

    end = 0;
    voice = 0;
    if ((mode & 0xFFF) == 1) {
        text_x = x;
        text_y = y;
        text_top = 0;
        text_pos = 0;
        text = s;
        for (i = 0; i < COUNT(text_lines); i++)
            text_lines[i] = 0;
        text_line = 0;
        text_open = 0;
    } else {
        px = text_x;
        py = text_y;
        for (i = text_top; i < text_pos; ) {
            if (text[i] == CH('\\') && text[i + 1] == CH('u')) {
                k = i + 2;
                while (text[i++] != CH('\n'))
                    ;
                if (i > text_pos) {
                    do {
                        if (text[k] == CH('\\') && text[k + 1] == CH('p'))
                            k += 2;
                        else if (text[k] == CH('\\') && text[k + 1] >= CH('0') && text[k + 1] <= CH('9'))
                            k += 2;
                        else {
                            c = &text[k];
                            j = ++k;
                            if (*c) {
                                glyph_draw(px, py, *c);
                                px += 8;
                            }
                            k = j;
                        }
                    } while (text[k] != CH('\n'));
                }
            } else if (text[i] == CH('\\') && text[i + 1] == CH('p'))
                i += 2;
            else if (text[i] == CH('\\') && text[i + 1] >= CH('0') && text[i + 1] <= CH('9'))
                i += 2;
            else {
                c = &text[i];
                i++;
                if (*c == CH('\n')) {
                    px = text_x;
                    py += 8;
                } else if (*c) {
                    glyph_draw(px, py, *c);
                    px += 8;
                }
            }
        }
        if ((mode & 0xFFF) == 2)
            return 0;
        do {
            c = &text[text_pos];
            if (*c == CH('\t')) {
                end = 2;
                break;
            } else if (*c == CH('\n')) {
                end = 1;
                py += 8;
                if (py >= 200) {
                    if (text_y >= 8)
                        text_y -= 8;
                    else {
                        text_scan = text_top;
                        while (text[text_scan] != CH('\n'))
                            text_scan++;
                        do
                            text_scan++;
                        while (!text[text_scan]);
                        text_top = text_scan;
                    }
                }
                if ((mode & 0xFFF) == 4) {
                    if (text_open)
                        text_lines[text_line]++;
                    text_open = 1;
                } else if (text_open) {
                    text_open = 0;
                    text_line++;
                }
                text_pos++;
                break;
            } else if (*c == CH('\\') && c[1] == CH('p')) {
                end = 3;
                text_pos += 2;
                break;
            } else if (text[text_pos] == CH('\\') && text[text_pos + 1] == CH('u')) {
                mode = (mode & 0xF000) | 4;
                text_pos += 2;
            } else {
                p = &text[text_pos];
                if (*p == CH('\\') && p[1] >= CH('0') && p[1] <= CH('9')) {
                    voice = p[1] - '0';
                    text_pos += 2;
                } else {
                    p = &text[text_pos];
                    if (*p) {
                        if (!voice && mode & 0x1000 && *p != CH(' '))
                            voice = (rand() & 3) + 11;
                        glyph_draw(px, py, text[text_pos]);
                        px += 8;
                    }
                    text_pos++;
                }
            }
        } while ((mode & 0xFFF) == 3 || (mode & 0xFFF) == 4);
        switch (voice) {
        case 1:
            sound_play(SND_LETTER);
            break;
        case 2:
            sound_play(SND_OPENING_TEXT);
            break;
        case 11:
            sound_play(SND_OPENING_KEY_1);
            break;
        case 12:
            sound_play(SND_OPENING_KEY_2);
            break;
        case 13:
            sound_play(SND_OPENING_KEY_3);
            break;
        case 14:
            sound_play(SND_OPENING_KEY_4);
            break;
        }
    }
    return end;
}

/* the opening's X: turning, or lit up (from 18) */
void opening_x_draw(int x, int y, int n)
{
    struct object obj;

    obj.x = camera_x + x;
    obj.y = camera_y + y;
    obj.facing.all = RIGHT;
    object_set_frame(&obj, &stage_frames[n < 5 ? n + 6 : n < 10 ? n + 1 : n < 14 ? 15 - n : n < 18
                                         ? n & 1 : n - 16]);
    if (sprite_setup(camera_x, camera_y, &obj, obj.frame, &sprites_top[0]))
        sprite_draw(camera_x, &sprites_top[0]);
    if (n == 0)
        sound_play(SND_OPENING_X_TURNS);
    else if (n == 13)
        sound_play(SND_OPENING_X_STOPS);
    else if (n == 15)
        sound_play(SND_OPENING_X_LIT);
}

#define OPENING_FRAME(mode) \
    screen_fine_y = layer1_y & 0xF; \
    back_draw(layer0_x, layer0_y, 0); \
    text_run(0, 0, opening_text, mode)

void opening_x(int x, int y, int time, int close)
{
    long i;
    short end;

    for (end = 0, i = 0; i < 16; i++) {
        OPENING_FRAME(2);
        opening_x_draw(x, y, i);
        screen_fine_y = layer1_y & 0xF;
        screen_present();
        wait_ticks(6, 0);
        if (skip_key)
            return;
    }
    opening_step = 0;
    do {
        screen_fine_y = layer1_y & 0xF;
        back_draw(layer0_x, layer0_y, 0);
        end = text_run(0, 0, opening_text, 3);
        opening_x_draw(x, y, ((opening_step & 7) >> 2) + 16);
        screen_fine_y = layer1_y & 0xF;
        opening_step++;
        screen_present();
        if (skip_key)
            return;
    } while (end != (short)3 && end != (short)2);
    for (i = 0; i < time; i++) {
        OPENING_FRAME(2);
        opening_x_draw(x, y, ((opening_step & 7) >> 2) + 16);
        screen_fine_y = layer1_y & 0xF;
        opening_step++;
        screen_present();
        if (skip_key)
            return;
    }
    if (close == 1) {
        for (end = 0, i = 18; i < 22; i++) {
            OPENING_FRAME(2);
            opening_x_draw(x, y, i);
            screen_fine_y = layer1_y & 0xF;
            screen_present();
            wait_ticks(6, 0);
            if (skip_key)
                return;
        }
        OPENING_FRAME(2);
        screen_fine_y = layer1_y & 0xF;
        screen_present();
    }
}

extern short sound_effects_on;
extern void sound_replay(int sample, int id, void (*done)(int));

/* two of the opening's sounds, again and again */
void opening_sound_1(int sample)
{
    if (sound_effects_on && opening_sample_1 < 8)
        sound_replay(sample, 0x35, opening_sound_1);
    else
        opening_sample_1 = 8;
}

void opening_sound_2(int sample)
{
    if (sound_effects_on && opening_sample_2 < 8)
        sound_replay(sample, SND_OPENING_2, opening_sound_2);
    else
        opening_sample_2 = 8;
}

#define SCREEN() \
    screen_fine_y = layer1_y & 0xF; \
    screen_present()
#define BACK() \
    screen_fine_y = layer1_y & 0xF; \
    back_draw(layer0_x, layer0_y, 0)
#define AT(x, y, x1, y1) \
    layer0_x = x; \
    layer0_y = y; \
    layer1_x = x1; \
    layer1_y = y1; \
    camera_x = x1; \
    camera_y = y1
#define IF_SKIPPED() \
    if (skip_key) { \
        palette_fade_out(); \
        return; \
    }

/* the opening: what X is */
void opening(void)
{
    long i, step;
    short end;

    load_stage_blocks("OPD.BLS", 0, 0x80, palette_sets[32]);
    load_stage_map("OPD.SCS", 0, 0x80);
    load_stage_blocks("OPDL1.BLS", 1, 1, palette_sets[48]);
    load_stage_map("OPDL1.SCS", 1, 0);
    load_sprite_file("CURSOR.FRS", stage_frames, sprite_memory, 0x3DF00, palette_sets[8]);
    memset(palette, 0, 768);
    palette_set_band(114, 13, 3);
    AT(320, 0, 320, 0);
    text_run(0, 0x10, opening_model, 1);
    sound_play(SND_OPENING_STARTS);
    do {
        BACK();
        end = text_run(0, 0, opening_model, 3);
        SCREEN();
        if (!screen_lit)
            palette_fade_in();
        if (end == (short)3)
            wait_ticks(50, 0);
        else
            wait_ticks(12, 0);
    } while (end != (short)2 && !skip_key);
    IF_SKIPPED();
    palette_fade_out();
    palette_set_band(8, 15, 3);
    palette_set_band(47, 2, 3);
    AT(320, 0, 320, 0);
    text_run(0xA0, 0x10, opening_text, 1);
    do {
        BACK();
        do
            end = text_run(0, 0, opening_text, 0);
        while (!end);
        SCREEN();
        if (!screen_lit)
            palette_fade_in();
    } while (end != (short)3 && !skip_key);
    IF_SKIPPED();
    BACK();
    text_run(0, 0, opening_text, 2);
    SCREEN();
    IF_SKIPPED();
    for (end = 0, i = 41; i < 47; i++) {
        palette_set_band(i, 2, 3);
        palette_dim(light, light);
        wait_ticks(50, 0);
        if (skip_key)
            break;
    }
    IF_SKIPPED();
    opening_x(0x60, 0x20, 30, 1);
    wait_ticks(100, 0);
    IF_SKIPPED();
    opening_x(0x60, 0x48, 90, 1);
    IF_SKIPPED();
    for (end = 0, i = 0; i < 18; i++) {
        screen_fine_y = layer1_y & 0xF;
        layer0_x -= 8;
        layer1_x -= 8;
        back_draw(layer0_x, layer0_y, 0);
        SCREEN();
        wait_ticks(6, 0);
        if (skip_key)
            break;
    }
    IF_SKIPPED();
    BACK();
    SCREEN();
    IF_SKIPPED();
    camera_x = layer1_x;
    camera_y = layer1_y;
    text_run(0, 0x10, opening_arms, 1);
    opening_x(0xC8, 0x60, 30, 1);
    IF_SKIPPED();
    opening_x(0x108, 0x98, 90, 2);
    IF_SKIPPED();
    do {
        BACK();
        end = text_run(0, 0, opening_arms, 3);
        opening_x_draw(0x108, 0x98, ((opening_step & 7) >> 2) + 16);
        screen_fine_y = layer1_y & 0xF;
        opening_step++;
        screen_present();
    } while (end != (short)2 && !skip_key);
    IF_SKIPPED();
    for (end = 0, i = 18; i < 22; i++) {
        BACK();
        opening_x_draw(0x108, 0x98, i);
        SCREEN();
        wait_ticks(6, 0);
        if (skip_key)
            break;
    }
    IF_SKIPPED();
    BACK();
    SCREEN();
    IF_SKIPPED();
    text_run(0, 0x10, opening_inside, 1);
    BACK();
    SCREEN();
    IF_SKIPPED();
    palette_set_band(53, 5, 2);
    sound_effects_on = 1;
    opening_sample_1 = sound_play_then(0x35, opening_sound_1);
    for (end = 0, i = 0; i < 16; i++) {
        BACK();
        layer_draw(layer1_x, layer1_y, 1, 0);
        text_run(0, 0, opening_inside, 3);
        SCREEN();
        palette_set_dim(5, i);
        if (skip_key)
            break;
    }
    if (skip_key) {
        sound_stop(opening_sample_1);
        opening_sample_1 = 8;
        sound_effects_on = 0;
        palette_fade_out();
        return;
    }
    do {
        BACK();
        layer_draw(layer1_x, layer1_y, 1, 0);
        end = text_run(0, 0, opening_inside, 3);
        SCREEN();
    } while (end != (short)2 && !skip_key);
    wait_ticks(400, 0);
    sound_stop(opening_sample_1);
    opening_sample_1 = 8;
    sound_effects_on = 0;
    palette_fade_out();
    if (skip_key)
        return;
    load_stage_map("OPDLIGHT.SCS", 0, 0);
    layer0_x = 0;
    layer0_y = 0;
    camera_x = 0;
    camera_y = 0;
    text_run(0x20, 0x10, opening_warning, 1);
    light_next = 15;
    step = -1;
    sound_effects_on = 1;
    opening_sample_2 = sound_play_then(SND_OPENING_2, opening_sound_2);
#define LIGHT() \
    palette_dim(light_next, 15); \
    light_next += step; \
    if (!light_next) \
        step = 1; \
    else if (light_next == 15) \
        step = -1
    do {
        do {
            screen_fine_y = layer0_y & 0xF;
            back_draw(layer0_x, layer0_y, 0);
            end = text_run(0, 0, opening_warning, 0x1000);
            screen_fine_y = layer0_y & 0xF;
            screen_present();
            if (!screen_lit)
                palette_fade_in();
            LIGHT();
        } while (end != (short)3 && end != (short)2 && !skip_key);
        if (skip_key) {
            sound_stop(opening_sample_2);
            opening_sample_2 = 8;
            sound_effects_on = 0;
            palette_fade_out();
            return;
        }
        for (i = 0; i < 60; i++) {
            screen_fine_y = layer0_y & 0xF;
            text_run(0, 0, opening_warning, 2);
            screen_fine_y = layer0_y & 0xF;
            screen_present();
            LIGHT();
        }
    } while (end != (short)2 && !skip_key);
    sound_stop(opening_sample_2);
    opening_sample_2 = 8;
    sound_effects_on = 0;
    palette_fade_out();
}

void options_buttons_draw(int line)
{
    char s[32];
    long i;

    text_draw(control_names[options.control], 0x28, 0x38, line == 0);
    for (i = 0; i < 5; i++) {
        switch (options.control) {
        case 1:
            sprintf(s, "%s      %s    %s", button_names[i], options.joystick[i].name, options.keys[i].name);
            break;
        case 2:
            sprintf(s, "%s      %s    %s", button_names[i], options.gamepad[i].name, options.keys[i].name);
            break;
        default:
            sprintf(s, "%s      %s    %s", button_names[i], "      ", options.keys[i].name);
            break;
        }
        text_draw(s, 0x30, i * 8 + 0x50, line == i + 1);
    }
    text_draw("RESTORE DEFAULTS", 0x30, 0x88, line == 6);
}

void options_other_draw(int line)
{
    char s[44];

    sprintf(s, "SPEED   %s", options.speed_name);
    text_draw(s, 0x68, 0xA0, line == 7);
    text_draw("ACCEPT CONFIGURATION", 0x50, 0xB0, line == 8);
}

#define KEY_USED() \
    keys_held &= ~K_FIRE; \
    keys_held_kbd &= ~K_FIRE; \
    keys_held_joy &= ~K_FIRE; \
    scan_code = 0
/* gives a button's line another key; one that had it gets this line's */
#define CHANGE(buttons, n) \
    if (i < n && buttons[line - 1].id != i) { \
        for (j = 0; j < COUNT(buttons); j++) \
            if (buttons[j].id == i) \
                buttons[j].id = buttons[line - 1].id; \
        sound_play(SND_CHANGED); \
        buttons[line - 1].id = i; \
        options_check(); \
        options_apply(); \
    }

/* the options: line 0 the control, 1-5 the buttons, 6 the defaults, 7 the speed, 8 done */
void options_menu(void)
{
    long held;
    long line, i, j;
    unsigned char button, last, key, down;
    short done;

    open_game_file("STAT\\OPTION.STS");
    picture_read(picture, 0);
    load_end = load_sprite_file("VRAMG.FRS", lit_frames, lit_sprites, 0xC000, palette_sets[114]);
    if (load_end - lit_sprites > lit_most)
        lit_most = load_end - lit_sprites;
    palette_set_band(114, 13, 3);
    music_stop();
    line = 8;
    KEYS_CLEAR();
    held = 0;
    done = 0;
    last = 0;
    do {
        if (KEY(keys_held, K_DOWN) && !(short)(held & K_DOWN)) {
            sound_play(SND_CURSOR);
            held = 4;
            line++;
            if (line > 8)
                line = 0;
        } else if (KEY(keys_held, K_UP) && !(short)(held & K_UP)) {
            sound_play(SND_CURSOR);
            held = 8;
            line--;
            if (line < 0)
                line = 8;
        } else if (!KEY(keys_held, K_DOWN | K_UP)) {
            if (KEY(keys_held, K_LEFT) && !(short)(held & K_LEFT)) {
                held = 2;
                switch (line) {
                case 0:
                    sound_play(SND_CHANGED);
                    if (options.control == 1)
                        options.control = 0;
                    else if (options.control == 2)
                        options.control = 1;
                    else
                        options.control = 2;
                    options_check();
                    options_apply();
                    if (options.control == 2)
                        joystick_setup();
                    break;
                case 7:
                    sound_play(SND_CHANGED);
                    if (options.speed > (unsigned char)0)
                        options.speed--;
                    else
                        options.speed = 5;
                    options_check();
                    break;
                }
            } else if (KEY(keys_held, K_RIGHT) && !(short)(held & K_RIGHT)) {
                held = 1;
                switch (line) {
                case 0:
                    sound_play(SND_CHANGED);
                    if (options.control == 1)
                        options.control = 2;
                    else if (options.control == 2)
                        options.control = 0;
                    else
                        options.control = 1;
                    options_check();
                    options_apply();
                    if (options.control == 1)
                        joystick_setup();
                    break;
                case 7:
                    sound_play(SND_CHANGED);
                    options.speed++;
                    if (options.speed >= (unsigned char)6)
                        options.speed = 0;
                    options_check();
                    break;
                }
            } else if (!KEY(keys_held, K_RIGHT | K_LEFT | K_DOWN | K_UP))
                held = 0;
        }
        if (line >= 1 && line <= 5) {
            key = scan_code;
            if (key) {
                for (i = 0; i < COUNT(key_names); i++)
                    if (key == key_names[i].code)
                        break;
                CHANGE(options.keys, 67);
                scan_code = 0;
            }
            down = pad;
            if (!(unsigned char)(down & PAD_1))
                button = PAD_1;
            else if (!(unsigned char)(down & PAD_2))
                button = PAD_2;
            else if (AS_INT(options) & 2 && !(unsigned char)(down & PAD_3))
                button = PAD_3;
            else if (AS_INT(options) & 2 && !(unsigned char)(down & PAD_4))
                button = PAD_4;
            else
                button = 0;
            if (button != last && button && AS_INT(options) & 1) {
                for (i = 0; i < COUNT(joystick_names); i++)
                    if (button == joystick_names[i].code)
                        break;
                if (line > 2) {
                    sound_play(SND_REFUSED);
                    i = 3;
                }
                if (i < 3 && options.joystick[line - 1].id != i) {
                    for (j = 0; j < (unsigned)2; j++)
                        if (options.joystick[j].id == i)
                            options.joystick[j].id = options.joystick[line - 1].id;
                    sound_play(SND_CHANGED);
                    options.joystick[line - 1].id = i;
                    options_check();
                    options_apply();
                }
            }
            last = button;
            if (button && AS_INT(options) & 2) {
                for (i = 0; i < COUNT(gamepad_names); i++)
                    if (button == gamepad_names[i].code)
                        break;
                if (i < 5) {
                    for (key = 0, j = 0; j < 5; j++)
                        if (options.gamepad[j].id == i) {
                            if (j < 2 && !options.gamepad[line - 1].id) {
                                sound_play(SND_REFUSED);
                                i = 5;
                                break;
                            }
                            options.gamepad[j].id = options.gamepad[line - 1].id;
                        }
                    if (i < 5) {
                        sound_play(SND_CHANGED);
                        options.gamepad[line - 1].id = i;
                        options_check();
                        options_apply();
                    }
                }
            }
        }
        if (KEY(keys_held, K_FIRE) && line == 6) {
            KEY_USED();
            options_defaults();
            options_apply();
        }
        screen_fine_y = 0;
        picture_draw(picture, 0);
        options_buttons_draw(line);
        options_other_draw(line);
        screen_present();
        if (!screen_lit)
            palette_fade_in();
        if (screen_lit && KEY(keys_held, K_FIRE) && line == 8) {
            KEY_USED();
            sound_play(SND_CHOSEN);
            done = 1;
        }
    } while (!done);
    palette_fade_out();
    options_apply();
    frame_least = options.ticks;
    frame_most = options.skip;
    joystick_setup();
    KEYS_CLEAR_2();
    skip_key = 0;
}

/* X beams down to the ending; 1 when he stands */
int ending_x(void)
{
    long stands;

    stands = 0;
    if (player.steps == (short)0) {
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
    else {
        object_set_frame(&player, &x_frames[XF_STAND]);
        stands = 1;
    }
    if (sprite_setup(camera_x, camera_y, &player, player.frame, sprites_top))
        sprite_draw(camera_x, sprites_top);
    return stands;
}

/* one of the ending's explosions, around (x, y) */
void ending_boom(int x, int y, struct object *boom, int going)
{
    long n;
    struct frame *frame;

    if (!going) {
        FLAGS(boom) |= F_ON_SCREEN;
        boom->aim_x = (rand() & 0x7F) - 64;
        n = -(rand() & 0x1F);
        boom->aim_y = n;
        boom->steps = rand() & 1;
        boom->timer = 0;
        sound_play(SND_EXPLOSION);
    }
    boom->x = x + boom->aim_x;
    boom->y = y + boom->aim_y;
    boom->facing.all = RIGHT;
    n = boom->timer++ >> 1;
    switch (n) {
    case 0:
        frame = &stage_frames[1];
set:
        object_set_frame(boom, frame);
        break;
    case 1:
        if (AS_INT(boom->steps) & 1) {
            frame = &stage_frames[2];
            goto set;
        } else
            object_set_frame(boom, &stage_frames[3]);
        break;
    case 2:
    case 4:
    case 6:
        if (AS_INT(boom->steps) & 1)
            object_set_frame(boom, &stage_frames[3]);
        else
            object_set_frame(boom, &stage_frames[4]);
        break;
    case 3:
        if (AS_INT(boom->steps) & 1)
            object_set_frame(boom, &stage_frames[2]);
        else
            object_set_frame(boom, &stage_frames[3]);
        break;
    case 5:
    case 7:
        if (AS_INT(boom->steps) & 1)
            object_set_frame(boom, &stage_frames[2]);
        else
            object_set_frame(boom, &stage_frames[3]);
        break;
    case 8:
        if (AS_INT(boom->steps) & 1)
            object_set_frame(boom, &stage_frames[5]);
        else
            object_set_frame(boom, &stage_frames[8]);
        break;
    case 9:
        if (AS_INT(boom->steps) & 1)
            object_set_frame(boom, &stage_frames[6]);
        else
            object_set_frame(boom, &stage_frames[9]);
        break;
    case 10:
        if (AS_INT(boom->steps) & 1)
            object_set_frame(boom, &stage_frames[7]);
        else
            object_set_frame(boom, &stage_frames[10]);
        break;
    case 11:
        FLAGS(boom) &= ~F_ON_SCREEN;
        return;
    }
    sprite_setup(0, 0, boom, boom->frame, sprites_top);
    sprite_draw(0, sprites_top);
}

#define ENDING_SCREEN() \
    screen_fine_y = camera_y & 0xF; \
    screen_present()
#define ENDING_BACK() \
    screen_fine_y = camera_y & 0xF; \
    back_draw(0, 0, 0)

/* the ending: the fortress goes down, and X watches.
 * NOT YET MATCHING: 6 of 470 instructions differ. */
void ending(void)
{
    struct object ship;
    struct object booms[10];
    long count;
    long y;
    long flash;
    long dark;
    long step;
    long wait;
    long x;
    long n;
    long part;
    long i;
    long set;

    part = 0;
    count = 0;
    wait = 0;
    flash = 0;
    dark = 15;
    x = 0;
    y = 0;
    load_stage_blocks("ENDL0.BLS", 0, 0x80, palette_sets[32]);
    load_stage_map("ENDL0.SCS", 0, 0x80);
    load_stage_blocks("ENDL1.BLS", 1, 1, palette_sets[32]);
    load_stage_map("ENDL1.SCS", 1, 0);
    copy_layer(2, 1);
    load_stage_map("ENDL2.SCS", 2, 0);
    music_stop();
    load_end = music_load("ENDING.XMI", 0, song_buffer, 0x5400);
    for (i = 0x30; i < 0x90; i++) {
        sound_table[i].start = 0;
        sound_table[i].len = 0;
    }
    load_end = sound_load("MMX27.RAW", 0x73, effects_end, (char *)sound_table - effects_end);
    load_sprite_file("CASTMEG.FRS", stage_frames, sprite_memory, 0x3DF00, palette_sets[8]);
    for (i = 0, set = 32; i < 6; set++, i++)
        palette_set_band(set, i, 3);
    palette_set_band(8, 6, 3);
    palette_set_band(9, 7, 3);
    palette_set_band(43, 11, 3);
    palette_set_band(0, 8, 3);
    KEYS_CLEAR();
    camera_x = 0x40;
    camera_y = 0;
    step = 0;
    ship.x = 0x60;
    ship.y = 0x40;
    ship.facing.all = RIGHT;
    ship.steps = 0;
    object_set_frame(&ship, &stage_frames[0]);
    for (i = 0; i < 10; i++) {
        booms[i].state = 0;
        FLAGS(&booms[i]) = 0;
    }
    start_x = 0xB8;
    beam_floor = 0x60;
    player.x = 0xF8;
    player.y = -16;
    player.facing.all = LEFT;
    object_set_frame(&player, &x_frames[XF_BEAM]);
    player.steps = 0;
    light_next = 15;
    while (part < 5 || dark >= 0) {
        ENDING_BACK();
        if (ship.steps++ > (short)8) {
            ship.steps = 0;
            ship.y++;
        }
        object_set_frame(&ship, &stage_frames[0]);
        sprite_setup(0, 0, &ship, ship.frame, sprites_top);
        sprite_draw(0, sprites_top);
        for (i = 0; i < count; i++)
            if (AS_INT(FLAGS(&booms[i])) & F_ON_SCREEN)
                ending_boom(ship.x, ship.y, &booms[i], 1);
        if (wait > 3) {
            wait = 0;
            if (count < 10) {
                ending_boom(ship.x, ship.y, &booms[++count - 1], 0);
                flash = 1;
            } else
                for (i = 0; i < count; i++)
                    if (!(AS_INT(FLAGS(&booms[i])) & F_ON_SCREEN)) {
                        ending_boom(ship.x, ship.y, &booms[i], 0);
                        flash = 1;
                        break;
                    }
        } else
            wait++;
        ending_x();
        layer_draw(camera_x, camera_y, 1, 0);
        if (ship.points[5] == 0xB0 && part < 1) {
            part = 1;
            n = 0;
        } else if (ship.points[7] == 0xB0 && part < 2) {
            part = 2;
            n = 0;
        } else if (ship.points[9] == 0xB0 && part < 3) {
            part = 3;
            n = 0;
        } else if (ship.points[11] == 0xB0 && part < 4) {
            part = 4;
            n = 0;
        }
        if (part > 0) {
            struct object words;

            words.x = ship.points[4];
            words.y = 0xB0;
            words.facing.all = RIGHT;
            switch (part) {
            case 1:
                object_set_frame(&words, &stage_frames[(n >> 2) + 11]);
                if (n < 11)
                    n++;
                else
                    n = 0;
                break;
            case 2:
                object_set_frame(&words, &stage_frames[(n >> 2) + 14]);
                if (n < 11)
                    n++;
                else
                    n = 0;
                break;
            case 3:
                object_set_frame(&words, &stage_frames[(n >> 2) + 17]);
                if (n < 11)
                    n++;
                else
                    n = 0;
                break;
            case 4:
                object_set_frame(&words, &stage_frames[(n >> 2) + 20]);
                if (n < 23)
                    n++;
                else {
                    part++;
                    sound_play(SND_TITLE);
                }
                break;
            case 5:
                light_next = dark + 16;
                flash = 1;
                dark--;
                break;
            }
            sprite_setup(0, 0, &words, words.frame, sprites_top);
            sprite_draw(0, sprites_top);
        }
        ENDING_SCREEN();
        if (!screen_lit)
            palette_fade_in();
        else {
            palette_set_band(flash + 43, 11, 3);
            palette_set_band(flash + 45, 8, 3);
            if (light_next < 16)
                palette_dim(light_next & 0xF, light_next & 0xF);
            else
                palette_glow(light_next & 0xF, light_next & 0xF);
            flash = 0;
        }
        if (step > 3 && camera_x > 0)
            camera_x--;
        if (step > 3)
            step = 0;
        else
            step++;
        if (skip_key && screen_lit && part < 5)
            break;
    }
    wait_ticks(100, 1);
    if (!skip_key) {
        palette_set_band(44, 11, 1);
        palette_set_band(46, 8, 1);
        for (n = 0; n < 16; n++) {
            ENDING_BACK();
            ending_x();
            layer_draw(camera_x, camera_y, 1, 0);
            ENDING_SCREEN();
            palette_glow(n, 15);
        }
        music_play(0, 0);
        n = 0;
        while (y < 0x2E0) {
            ENDING_BACK();
            ending_x();
            layer_draw(camera_x, camera_y, 1, 0);
            layer_draw(x, y, 2, 1);
            ENDING_SCREEN();
            if (n > 3) {
                n = 0;
                y++;
            } else
                n++;
            if (skip_key)
                break;
        }
        music_set_volume(0, 500);
    }
    palette_fade_out();
}

extern short palette_changed;

/* who made it; then the last words of Sigma */
void credits(void)
{
    long y, i;
    short end;

    y = 0;
    load_stage_blocks("MONITOR.BLS", 0, 0x80, palette_sets[32]);
    load_stage_map("MONITOR.SCS", 0, 0x80);
    load_stage_blocks("CREDITS.BLS", 1, 1, palette_sets[48]);
    load_stage_map("CREDITS.SCS", 1, 0);
    music_stop();
    load_end = music_load("STAFF.XMI", 0, song_buffer, 0x5400);
    load_end = music_load("LAST.XMI", 1, load_end, (char *)lit_frames - load_end);
    for (i = 0x30; i < 0x90; i++) {
        sound_table[i].start = 0;
        sound_table[i].len = 0;
    }
    palette_set_band(48, 0, 3);
    palette_set_band(33, 1, 3);
    palette_set_band(34, 2, 3);
    palette_set_band(35, 3, 3);
    KEYS_CLEAR();
    camera_x = 0;
    camera_y = 0;
    music_play(0, 0);
    while (y < 0x620) {
        ENDING_BACK();
        layer_draw(0, y, 1, 1);
        ENDING_SCREEN();
        if (!screen_lit)
            palette_fade_in();
        y++;
        if (skip_key)
            break;
    }
    wait_ticks(400, 0);
    if (!skip_key) {
        music_set_volume(0, 500);
        wait_ticks(50, 1);
        music_play(1, 0);
        for (i = 0; i < 128; i++) {
            ENDING_BACK();
            ENDING_SCREEN();
            switch (i) {
            case 0x00: palette_set_band(36, 2, 3); break;
            case 0x10: palette_set_band(37, 2, 3); break;
            case 0x20: palette_set_band(38, 2, 3); break;
            case 0x30: palette_set_band(39, 2, 3); break;
            case 0x40: palette_set_band(40, 3, 3); break;
            case 0x48: palette_set_band(41, 3, 3); break;
            case 0x50: palette_set_band(42, 3, 3); break;
            case 0x58: palette_set_band(43, 3, 3); break;
            case 0x60: palette_set_band(44, 3, 3); break;
            case 0x68: palette_set_band(45, 3, 3); break;
            case 0x70: palette_set_band(46, 3, 3); break;
            case 0x78: palette_set_band(47, 3, 3); break;
            }
            if (palette_changed)
                palette_dim(light, light);
        }
        if (!skip_key) {
            palette_set_band(114, 13, 3);
            palette_dim(light, light);
            text_run(0x40, 0x98, ending_text_1, 1);
            do {
                ENDING_BACK();
                end = text_run(0, 0, ending_text_1, 0);
                ENDING_SCREEN();
                wait_ticks(12, 0);
            } while (end != (short)2 && !skip_key);
            wait_ticks(300, 0);
            if (!skip_key) {
                text_run(0x40, 0x98, ending_text_2, 1);
                do {
                    ENDING_BACK();
                    end = text_run(0, 0, ending_text_2, 0);
                    ENDING_SCREEN();
                    wait_ticks(12, 0);
                } while (end != (short)2 && !skip_key);
                wait_ticks(800, 0);
                music_set_volume(0, 500);
            }
        }
    }
    palette_fade_out();
}

void saves_read(void)
{
    file = fopen("MMX.GMS", "rb");
    if (!file) {
        memset(saves, 0, sizeof saves);
        file = fopen("MMX.GMS", "wb");
        if (!file)
            return;
        fwrite(saves, sizeof saves, 1, file);
    } else
        fread(saves, sizeof saves, 1, file);
    fclose(file);
}

void saves_write(void)
{
    file = fopen("MMX.GMS", "wb");
    if (file) {
        fwrite(saves, sizeof saves, 1, file);
        fclose(file);
    }
}

/* a saved game's line: its name, and what X has in it */
void save_draw(int n, short lit, int cursor, short blink)
{
    char s[44];
    long has, i, count;

    sprintf(s, "%2i: %-12s  3HBAW OPAFEBSC 0H0E", n + 1, saves[n].name);
    if (cursor >= 0 && lit && blink)
        s[cursor + 4] = '_';
    s[18] = '0' + abs(saves[n].lives - 1);
    has = saves[n].upgrades;
    if (!(has & U_HELMET))
        s[19] = '-';
    if (!(has & U_LEGS))
        s[20] = '-';
    if (!(has & U_BODY))
        s[21] = '-';
    if (!(has & U_ARMS))
        s[22] = '-';
    has = saves[n].stages;
    if (!(has & DONE(STAGE_LAUNCH_OCTOPUS)))
        s[24] = '-';
    if (!(has & DONE(STAGE_CHILL_PENGUIN)))
        s[25] = '-';
    if (!(has & DONE(STAGE_ARMORED_ARMADILLO)))
        s[26] = '-';
    if (!(has & DONE(STAGE_FLAME_MAMMOTH)))
        s[27] = '-';
    if (!(has & DONE(STAGE_STORM_EAGLE)))
        s[28] = '-';
    if (!(has & DONE(STAGE_BOOMER_KUWANGER)))
        s[29] = '-';
    if (!(has & DONE(STAGE_SPARK_MANDRILL)))
        s[30] = '-';
    if (!(has & DONE(STAGE_STING_CHAMELEON)))
        s[31] = '-';
    has = saves[n].hearts;
    count = 0;
    for (i = 0; i < 13; i++)
        if (has & bit_masks[i])
            count++;
    s[33] = '0' + count;
    has = saves[n].tanks;
    count = 0;
    for (i = 0; i < 13; i++)
        if (has & bit_masks[i])
            count++;
    s[35] = '0' + count;
    text_draw(s, 0x10, 0x50 + n * 12, lit);
}

struct rgb { unsigned char r, g, b; };
extern struct rgb palette_kept[256];
extern struct { unsigned char key, letter; } letters[48];
extern int lives, stages_done, hearts_got, tanks_got;
extern void music_fade(int volume, int ms);
extern void music_unfade(int ms);
extern void save_sounds_load(void);
extern void weapon_sounds_load(int n);
extern void screen_fill(int colour);

#define COLOURS ((struct rgb *)palette)
#define NAME(n) saves[line - 2].name[n]
#define MOST_LIT() \
    if (load_end - lit_sprites > lit_most) \
        lit_most = load_end - lit_sprites

/* saves the game: between stages, or paused (when it can also be left). line 0 is to go on, 1 to
 * leave, 2-11 the saved games; cursor is the letter of its name being written, or -1.
 * NOT YET MATCHING: 20 of 518 instructions differ, all of them only in a local's stack slot. */
void save_screen(short paused)
{
    int i;
    long line;
    long held;
    long cursor;
    struct save old;
    unsigned char last;
    long level;
    long n;
    unsigned step;
    short done;

    done = 0;
    sound_effects_on = 0;
    if (!paused) {
        music_stop();
        load_end = music_load("PASS.XMI", 1, song_buffer, 0x5400);
    } else
        music_fade(0, 500);
    for (i = 0; i < 256; i++) {
        palette_kept[i].r = COLOURS[i].r;
        palette_kept[i].g = COLOURS[i].g;
        palette_kept[i].b = COLOURS[i].b;
    }
    palette_fade_out();
    level = 31;
    step = -1;
    saves_read();
    if (!paused) {
        open_game_file("STAT\\SAVEGAME.STS");
        picture_read(picture, 0);
    } else
        memset(palette, 0, 768);
    load_end = load_sprite_file("VRAMG.FRS", lit_frames, lit_sprites, 0xC000, palette_sets[114]);
    MOST_LIT();
    palette_set_band(114, 13, 3);
    save_sounds_load();
    if (paused) {
        palette[0] = 0x3F;
        palette[1] = 0;
        palette[2] = 0;
    }
    cursor = -1;
    line = 0;
    KEYS_CLEAR();
    last = 0;
    held = 0;
    n = 0;
    if (!paused)
        music_play(1, 0);
    else {
        sound_effects_on = 1;
        opening_sample_2 = sound_play_then(SND_OPENING_2, opening_sound_2);
    }
    do {
        if (scan_code != last) {
            last = scan_code;
            held = 2;
            if (last == (unsigned char)14 && cursor >= 0) {
                sound_play(SND_CURSOR);
                if (cursor > 0)
                    NAME(cursor--) = 0;
                else
                    NAME(cursor) = ' ';
            } else if (cursor >= 0 && cursor < 11) {
                for (i = 0; i < COUNT(letters); i++)
                    if (letters[i].key == last)
                        break;
                if (i < 48) {
                    sound_play(SND_CURSOR);
                    NAME(cursor) = letters[i].letter;
                    if (cursor < 11) {
                        cursor++;
                        NAME(cursor) = ' ';
                        NAME(cursor + 1) = 0;
                    }
                } else
                    sound_play(SND_CHANGED);
            }
        } else if (KEY(keys_held, K_DOWN) && !(held & K_DOWN)) {
            held = 4;
            if (cursor < 0) {
                sound_play(SND_CURSOR);
                line++;
                if (!paused && line == 1)
                    line = 2;
                else if (line > 11)
                    line = 0;
            } else {
                sound_play(SND_CHANGED);
                if (NAME(cursor) == (char)' ')
                    NAME(cursor) = 'Z';
                else if (NAME(cursor) == (char)'0')
                    NAME(cursor) = ' ';
                else if (NAME(cursor) == (char)'A')
                    NAME(cursor) = '9';
                else
                    NAME(cursor)--;
            }
        } else if (KEY(keys_held, K_UP) && !(held & K_UP)) {
            held = 8;
            if (cursor < 0) {
                sound_play(SND_CURSOR);
                line--;
                if (!paused && line == 1)
                    line = 0;
                else if (line < 0)
                    line = 11;
            } else {
                sound_play(SND_CHANGED);
                if (NAME(cursor) == (char)' ')
                    NAME(cursor) = '0';
                else if (NAME(cursor) == (char)'9')
                    NAME(cursor) = 'A';
                else if (NAME(cursor) == (char)'Z')
                    NAME(cursor) = ' ';
                else
                    NAME(cursor)++;
            }
        } else if (KEY(keys_held, K_LEFT) && !(held & K_LEFT)) {
            held = 2;
            if (cursor >= 0) {
                sound_play(SND_CURSOR);
                if (cursor > 0)
                    NAME(cursor--) = 0;
                else
                    NAME(cursor) = ' ';
            }
        } else if (KEY(keys_held, K_RIGHT) && !(held & K_RIGHT)) {
            held = 1;
            if (cursor >= 0 && cursor < 11) {
                sound_play(SND_CURSOR);
                NAME(++cursor) = ' ';
                NAME(cursor + 1) = 0;
            }
        } else if (!KEY(keys_held, K_RIGHT | K_LEFT | K_DOWN | K_UP))
            held = 0;
        if (screen_lit && line > 1 && (KEY(keys_held, K_FIRE) || scan_code == (unsigned char)0x1C)) {
            KEY_USED();
            if (cursor >= 0) {
                sound_play(SND_CHOSEN);
                saves_write();
                cursor = -1;
                line = 0;
            } else {
                sound_play(SND_CHOSEN);
                memcpy(&old, &saves[line - 2], sizeof old);
                saves[line - 2].lives = lives;
                saves[line - 2].upgrades = *(unsigned short *)&upgrades & U_ALL;
                saves[line - 2].stages = stages_done & 0x1FF;
                saves[line - 2].hearts = hearts_got;
                saves[line - 2].tanks = tanks_got;
                for (cursor = 0; cursor < 11; cursor++)
                    if (!NAME(cursor))
                        break;
                if (!cursor) {
                    NAME(cursor) = ' ';
                    NAME(cursor + 1) = 0;
                } else
                    cursor--;
            }
        } else if (screen_lit && line > 1 && cursor >= 0 && scan_code == (unsigned char)1) {
            scan_code = 0;
            sound_play(SND_CHOSEN);
            memcpy(&saves[line - 2], &old, sizeof old);
            cursor = -1;
            line = 0;
        }
        screen_fine_y = 0;
        if (!paused) {
            picture_draw(picture, 0);
            text_draw("CONTINUE GAME", 0x68, 0x30, line == 0);
        } else {
            screen_fill(0);
            text_draw("CONTINUE GAME", 0x68, 0x10, line == 0);
            text_draw("EXIT GAME", 0x78, 0x28, line == 1);
            text_draw("----SAVED GAMES----", 0x50, 0x40, 0);
        }
        for (i = 0; i < 10; i++)
            save_draw(i, line == i + 2, cursor, !(n & 3));
        n++;
        screen_present();
        if (!screen_lit)
            palette_fade_in();
        else if (paused) {
            palette_dim(level >> 1, 15);
            level += step;
            if (!level)
                step = 1;
            else if (level == 31)
                step = -1;
        }
        if (screen_lit && line < 2 && (KEY(keys_held, K_FIRE) || scan_code == (unsigned char)0x1C)) {
            KEY_USED();
            sound_play(SND_CHOSEN);
            done = 1;
            if (!line)
                skip_key = 0;
            else
                skip_key = -1;
        }
    } while (!done);
    if (!paused)
        music_set_volume(0, 500);
    else {
        sound_stop(opening_sample_2);
        opening_sample_2 = 8;
        sound_effects_on = 0;
        if (skip_key != -1)
            music_unfade(500);
    }
    wait_ticks(100, 1);
    KEYS_CLEAR_2();
    palette_fade_out();
    for (i = 0; i < 256; i++) {
        COLOURS[i].r = palette_kept[i].r;
        COLOURS[i].g = palette_kept[i].g;
        COLOURS[i].b = palette_kept[i].b;
    }
    weapon_sounds_load(weapon);
    sound_effects_on = 1;
}

/* starts from a saved game; 0 when none was chosen */
short load_screen(void)
{
    short done;
    long tanks, beaten;
    short held;
    long hearts, i, stages, u, line;

    done = 0;
    music_stop();
    saves_read();
    open_game_file("STAT\\LOADGAME.STS");
    picture_read(picture, 0);
    load_end = load_sprite_file("VRAMG.FRS", lit_frames, lit_sprites, 0xC000, palette_sets[114]);
    MOST_LIT();
    palette_set_band(114, 13, 3);
    music_play(2, 0);
    line = 0;
    KEYS_CLEAR();
    held = 0;
    do {
        if (KEY(keys_held, K_DOWN) && !(short)(held & K_DOWN)) {
            held = 4;
            sound_play(SND_CURSOR);
            line++;
            if (line > 10)
                line = 0;
        } else if (KEY(keys_held, K_UP) && !(short)(held & K_UP)) {
            held = 8;
            sound_play(SND_CURSOR);
            line--;
            if (line < 0)
                line = 10;
        } else if (!KEY(keys_held, K_RIGHT | K_LEFT | K_DOWN | K_UP))
            held = 0;
        screen_fine_y = 0;
        picture_draw(picture, 0);
        text_draw("CONTINUE GAME", 0x68, 0x30, line == 0);
        for (i = 0; i < 10; i++)
            save_draw(i, line == i + 1, -1, 0);
        screen_present();
        if (!screen_lit)
            palette_fade_in();
        if (screen_lit && KEY(keys_held, K_FIRE)) {
            KEY_USED();
            sound_play(SND_CHOSEN);
            if (line > 0) {
                stages = -saves[line - 1].lives;
                lives = stages;
                u = saves[line - 1].upgrades;
                *(unsigned short *)&upgrades = (i = u);
                stages = saves[line - 1].stages;
                beaten = stages;
                stages_done = beaten;
                hearts = saves[line - 1].hearts;
                hearts_got = hearts;
                tanks = saves[line - 1].tanks;
                tanks_got = tanks;
            }
            done = 1;
            skip_key = 0;
        }
    } while (!done);
    music_set_volume(0, 500);
    palette_fade_out();
    KEYS_CLEAR_2();
    return line > 0;
}
