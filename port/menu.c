/* The settings menu: its pages, its letters (drawn for this, not the game's) and its picture. */
#include "menu.h"
#include "pack.h"
#include "wide.h"
#include "settings.h"
#include "extras.h"
#include "state.h"
#include "times.h"
#include "touch.h"
#include <SDL.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int menu_open, menu_quit;
char menu_corner[60];

enum { MAIN, GAME, DISPLAY, VIDEO, EFFECTS_PAGE, SOUND, SOUND_MORE, GAMEPAD, KEYBOARD, STATES, CHEATS, TIMES, TOUCH_PAGE, ABOUT, CODE_PAGE, PAGES };
enum { RESUME = -1, QUIT = -2, USUAL = -3, SAVE = -4, LOAD = -5, AGAIN = -6, GO = -7, SHARE = -8, ARRANGE = -9, PAGE = -10, CODE = -100 };   /* rows that aren't a setting */

static const struct page {
    const char *title;
    int first, last;                /* its settings */
} pages[PAGES] = {
    { "Settings", 0, -1 },
    { "Game", SPEED, MENDS_IT },
    { "Display", FULLSCREEN, SHOW_TIME },
    { "Enhanced video", UPSCALE, SAVE_ART },
    { "Effects", SHAKE, CALM_MOTION },
    { "Sound", VOLUME, LEVEL_BLASTS },
    { "Sound extras", CHANNELS, OWN_MUSIC },
    { "Gamepad", DEADZONE, PAD_RIGHT_STICK },
    { "Keyboard", KEY_FIRE, KEY_BACK },
    { "Save states", SLOT, CARRY_ON },
    { "Cheats", CHEAT_ENERGY, CHEAT_HADOUKEN },
    { "Best times", 0, -1 },
    { "Touch controls", TOUCH, TOUCH_SHOWN },
    { "About", 0, -1 },
    { "The game's own", 0, -1 },
};
static const int main_rows[] = { RESUME, PAGE - GAME, PAGE - DISPLAY, PAGE - VIDEO, PAGE - EFFECTS_PAGE, PAGE - SOUND, PAGE - SOUND_MORE, PAGE - GAMEPAD,
                                 PAGE - KEYBOARD, PAGE - TOUCH_PAGE, PAGE - STATES, PAGE - CHEATS, PAGE - TIMES, PAGE - ABOUT, QUIT };
static const int state_rows[] = { SLOT, SAVE, LOAD, STATE_KEYS, REWIND, CARRY_ON, USUAL };
static const int cheat_rows[] = { CHEAT_ENERGY, CHEAT_LIVES, CHEAT_WEAPON_ENERGY, CHEAT_WEAPONS, CHEAT_ARMOUR, CHEAT_TANKS, CHEAT_HADOUKEN,
                                  GO, PAGE - CODE_PAGE, USUAL };
#define OWN_ROW 8                   /* of those, the page of codes */

/* the original's cheat codes, in the order they're shown; `stays`: what it does goes into the game's saves */
static const struct { int code; const char *typed, *what, *hint; int stays; } codes[] = {
    { CODE_ALL, "XSTUF", "Everything", "All weapons, parts and tanks, 10 lives", 1 },
    { CODE_FILL, "XPOWR", "Fill it all up", "Energy, weapons and tanks", 0 },
    { CODE_UNBEATABLE, "XINVL", "Energy comes back", "Full again when it runs out. On and off", 0 },
    { CODE_HELMET, "XBOD1", "Helmet", "On and off", 1 },
    { CODE_LEGS, "XBOD2", "Legs", "On and off", 1 },
    { CODE_BODY, "XBOD3", "Body", "On and off", 1 },
    { CODE_ARMS, "XBOD4", "Arms", "On and off", 1 },
    { CODE_HADOUKEN, "XBOD5", "Hadouken", "On and off; on, it gives the arms too", 1 },
    { CODE_HALFWAY, "XSTTM", "To the halfway mark", "Not in the last three stages", 0 },
    { CODE_BOSS, "XSTTB", "To the boss", "The last place to start again from", 0 },
    { CODE_WIN, "XLVLF", "Win this stage", "As if its boss was beaten", 1 },
    { CODE_LEAVE, "XLVLX", "Leave this stage", "To the save screen", 0 },
};
#define MAIN_ROWS ((int)(sizeof main_rows / sizeof *main_rows))

/* a row there before the page's last */
static const int more[PAGES] = { [GAME] = AGAIN, [TOUCH_PAGE] = ARRANGE };
static const char *const stages[] = {
    "Highway", "Launch Octopus", "Chill Penguin", "Armored Armadillo", "Flame Mammoth", "Storm Eagle",
    "Boomer Kuwanger", "Spark Mandrill", "Sting Chameleon", "Sigma 1", "Sigma 2", "Sigma 3", "Sigma 4",
};
#define STAGES ((int)(sizeof stages / sizeof *stages))

const char *stage_name(int i) { return i >= 0 && i < STAGES ? stages[i] : "Stage"; }

static int stage, page, at, main_at, waiting, sure;

static int rows(void)
{
    if (page == STATES)
        return (int)(sizeof state_rows / sizeof *state_rows);
    if (page == CHEATS)
        return (int)(sizeof cheat_rows / sizeof *cheat_rows);
    if (page == CODE_PAGE)
        return CODES;
    return page == MAIN ? MAIN_ROWS : page == ABOUT ? 1 : page == TIMES ? 0 : pages[page].last - pages[page].first + 2 + (more[page] != 0);
}

static int row(int i)
{
    if (page == MAIN)
        return main_rows[i];
    if (page == STATES)
        return state_rows[i];
    if (page == CHEATS)
        return cheat_rows[i];
    if (page == CODE_PAGE)
        return CODE - i;
    if (page == ABOUT)
        return SHARE;
    if (more[page] && i == rows() - 2)
        return more[page];
    return i == rows() - 1 ? USUAL : pages[page].first + i;
}

static void change(int i, int value)
{
    settings_change(i, value);
    if (i == SLOT)
        menu_slot_changed();
    setting_changed(i);
}

void menu_show(void)
{
    menu_open = 1;
    menu_slot_changed();
    page = MAIN;
    at = main_at = waiting = sure = touch_moving = 0;
}

static void back(void)
{
    if (page == MAIN)
        menu_open = 0;
    at = page == CODE_PAGE ? OWN_ROW : main_at;
    page = page == CODE_PAGE ? CHEATS : MAIN;
}

static void step(int i, int by)
{
    struct setting *s = &settings[i];
    int v = s->value + by * s->step;

    if (s->words)                   /* names go round, numbers stop at the ends */
        v = v > s->high ? s->low : v < s->low ? s->high : v;
    else
        v = v > s->high ? s->high : v < s->low ? s->low : v;
    if (v != s->value)
        change(i, v);
}

static void pick(int r)
{
    int i;

    if (r == RESUME)
        menu_open = 0;
    else if (r <= CODE) {
        if (!extras_playing())
            menu_say("Only while you play a stage");
        else if (codes[CODE - r].stays && !sure)
            sure = 1;
        else {
            extras_code(codes[CODE - r].code);
            menu_open = sure = 0;
        }
    } else if (r == QUIT) {
        menu_quit = sure;
        sure = 1;
    } else if (r == USUAL) {
        for (i = pages[page].first; i <= (page == TOUCH_PAGE ? PLACE_MENU : pages[page].last); i++)
            if (settings[i].value != settings[i].usual || settings[i].filed != settings[i].usual)
                change(i, settings[i].usual);
    } else if (r == SAVE || r == LOAD)
        state_do(r == SAVE ? DO_SAVE : DO_LOAD);
    else if (r == ARRANGE)
        touch_move_start();
    else if (r == SHARE)
        log_share();
    else if (r == AGAIN || r == GO) {
        if (extras_go(r == GO ? stage : -1))
            menu_open = 0;
        else
            menu_say("Only while you play a stage");
    } else if (r <= PAGE) {
        main_at = page == MAIN ? at : main_at;
        page = PAGE - r;
        at = 0;
    } else if (page == KEYBOARD)
        waiting = 1;
    else if (settings[r].words)
        step(r, 1);
}

void menu_press(int what)
{
    int n = rows(), r = n ? row(at) : RESUME;

    if (touch_moving) {
        if (what == MENU_BACK || what == MENU_PICK)
            touch_moving = 0;
        return;
    }
    if (what != MENU_PICK)
        sure = 0;
    if (waiting) {
        if (what == MENU_BACK)
            waiting = 0;
        return;
    }
    switch (what) {
    case MENU_UP: at = n ? (at + n - 1) % n : 0; break;
    case MENU_DOWN: at = n ? (at + 1) % n : 0; break;
    case MENU_LEFT: case MENU_RIGHT:
        if (r == GO)
            stage = (stage + (what == MENU_LEFT ? STAGES - 1 : 1)) % STAGES;
        if (r >= 0 && page != KEYBOARD)
            step(r, what == MENU_LEFT ? -1 : 1);
        break;
    case MENU_PICK:
        if (n) pick(r); else back();
        break;
    case MENU_BACK: back(); break;
    case MENU_CLEAR:
        if (r >= 0 && page == KEYBOARD)
            change(r, 0);
        break;
    }
}

int menu_wants_key(void)
{
    return menu_open && waiting;
}

void menu_key(int scancode)
{
    int i;

    waiting = 0;
    if (!scancode)
        return;
    for (i = KEY_FIRE; i <= KEY_BACK; i++)     /* a key does one thing */
        if (settings[i].value == scancode && i != row(at))
            change(i, 0);
    change(row(at), scancode);
}

int menu_sound_page(void)
{
    return menu_open && (page == SOUND || page == SOUND_MORE);
}

/* ---------------------------------------------------------------- the picture */

/* 5 x 7, a byte a row; ' ' to '_', small letters are drawn as capitals */
static const uint8_t font[64][7] = {
    { 0, 0, 0, 0, 0, 0, 0 },                    { 4, 4, 4, 4, 4, 0, 4 },
    { 10, 10, 0, 0, 0, 0, 0 },                  { 10, 10, 31, 10, 31, 10, 10 },
    { 4, 15, 20, 14, 5, 30, 4 },                { 24, 25, 2, 4, 8, 19, 3 },
    { 12, 18, 20, 8, 21, 18, 13 },              { 4, 4, 0, 0, 0, 0, 0 },
    { 2, 4, 8, 8, 8, 4, 2 },                    { 8, 4, 2, 2, 2, 4, 8 },
    { 0, 10, 4, 31, 4, 10, 0 },                 { 0, 4, 4, 31, 4, 4, 0 },
    { 0, 0, 0, 0, 4, 4, 8 },                    { 0, 0, 0, 31, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 4 },                    { 1, 1, 2, 4, 8, 16, 16 },
    { 14, 17, 19, 21, 25, 17, 14 },             { 4, 12, 4, 4, 4, 4, 14 },
    { 14, 17, 1, 6, 8, 16, 31 },                { 30, 1, 1, 14, 1, 1, 30 },
    { 2, 6, 10, 18, 31, 2, 2 },                 { 31, 16, 30, 1, 1, 17, 14 },
    { 6, 8, 16, 30, 17, 17, 14 },               { 31, 1, 2, 4, 8, 8, 8 },
    { 14, 17, 17, 14, 17, 17, 14 },             { 14, 17, 17, 15, 1, 2, 12 },
    { 0, 0, 4, 0, 0, 4, 0 },                    { 0, 0, 4, 0, 0, 4, 8 },
    { 2, 4, 8, 16, 8, 4, 2 },                   { 0, 0, 31, 0, 31, 0, 0 },
    { 8, 4, 2, 1, 2, 4, 8 },                    { 14, 17, 1, 2, 4, 0, 4 },
    { 14, 17, 23, 21, 23, 16, 14 },             { 14, 17, 17, 31, 17, 17, 17 },
    { 30, 17, 17, 30, 17, 17, 30 },             { 14, 17, 16, 16, 16, 17, 14 },
    { 30, 17, 17, 17, 17, 17, 30 },             { 31, 16, 16, 30, 16, 16, 31 },
    { 31, 16, 16, 30, 16, 16, 16 },             { 14, 17, 16, 23, 17, 17, 14 },
    { 17, 17, 17, 31, 17, 17, 17 },             { 14, 4, 4, 4, 4, 4, 14 },
    { 1, 1, 1, 1, 17, 17, 14 },                 { 17, 18, 20, 24, 20, 18, 17 },
    { 16, 16, 16, 16, 16, 16, 31 },             { 17, 27, 21, 21, 17, 17, 17 },
    { 17, 25, 21, 19, 17, 17, 17 },             { 14, 17, 17, 17, 17, 17, 14 },
    { 30, 17, 17, 30, 16, 16, 16 },             { 14, 17, 17, 17, 21, 18, 13 },
    { 30, 17, 17, 30, 20, 18, 17 },             { 15, 16, 16, 14, 1, 1, 30 },
    { 31, 4, 4, 4, 4, 4, 4 },                   { 17, 17, 17, 17, 17, 17, 14 },
    { 17, 17, 17, 17, 10, 10, 4 },              { 17, 17, 17, 21, 21, 27, 17 },
    { 17, 17, 10, 4, 10, 17, 17 },              { 17, 17, 10, 4, 4, 4, 4 },
    { 31, 1, 2, 4, 8, 16, 31 },                 { 14, 8, 8, 8, 8, 8, 14 },
    { 16, 16, 8, 4, 2, 1, 1 },                  { 14, 2, 2, 2, 2, 2, 14 },
    { 4, 10, 17, 0, 0, 0, 0 },                  { 0, 0, 0, 0, 0, 0, 31 },
};

#define WHITE 0xFFF0F6FFu
#define GREY  0xFF8C9AB8u
#define BLUE  0xFF78BEFFu
#define RED   0xFFFF5A46u

static uint32_t *to;

static void box(int x, int y, int w, int h, uint32_t colour)
{
    int i, j;

    for (j = y; j < y + h; j++)
        for (i = x; i < x + w; i++)
            to[j * MENU_W + i] = colour;
}

static void write_at(int x, int y, const char *s, uint32_t colour, int size)
{
    int i, j, c;

    for (; (c = (unsigned char)*s); s++, x += 6 * size) {
        if ((c & 0xC0) == 0x80) {               /* the rest of a letter that isn't ASCII */
            x -= 6 * size;
            continue;
        }
        if (c >= 'a' && c <= 'z')
            c -= 32;
        if (c < 32 || c > 95)
            c = '?';
        for (j = 0; j < 7; j++)
            for (i = 0; i < 5; i++)
                if (font[c - 32][j] >> (4 - i) & 1 && x + (i + 1) * size <= MENU_W)
                    box(x + i * size, y + j * size, size, size, colour);
    }
}

int menu_letter(int c, int j)
{
    c = c >= 'a' && c <= 'z' ? c - 32 : c;
    return c < 32 || c > 95 ? 0 : font[c - 32][j];
}

static int width(const char *s)
{
    int n = 0;

    for (; *s; s++)
        n += (*s & 0xC0) != 0x80;
    return n * 6;
}

static void key_text(int i, char *out, size_t size)
{
    const char *own = i > KEY_RIGHT ? 0 : own_key_name(i - KEY_FIRE);
    int k;

    for (k = KEY_FIRE; k <= KEY_BACK && own; k++)      /* another button has taken it */
        if (settings[k].value && !strcmp(own, SDL_GetScancodeName((SDL_Scancode)settings[k].value)))
            own = 0;
    if (settings[i].value)
        snprintf(out, size, "%s%s%s", own ? own : "", own ? " or " : "",
                 SDL_GetScancodeName((SDL_Scancode)settings[i].value));
    else
        snprintf(out, size, "%s", own ? own : "none");
}

/* ---------------------------------------------------------------- messages, slots */

static char said[60];
static uint32_t said_at;

void menu_say(const char *what)
{
    snprintf(said, sizeof said, "%s", what);
    said_at = SDL_GetTicks();
}

int menu_saying(void)
{
    if (said[0] && SDL_GetTicks() - said_at > 1500)
        said[0] = 0;
    return said[0] != 0;
}

/* the slot's picture and time, read once */
static int slot_known, slot_used;
static uint32_t slot_shot[SHOT_W * SHOT_H];
static char slot_when[40];

void menu_slot_changed(void) { slot_known = 0; }

static void draw_slot(int x, int y)
{
    char path[1300];
    int64_t when;
    time_t t;
    int j;

    if (!slot_known) {
        slot_known = 1;
        slot_path(path, sizeof path);
        slot_used = state_look(path, &when, slot_shot);
        if (slot_used) {
            t = (time_t)when;
            strftime(slot_when, sizeof slot_when, "%Y-%m-%d %H:%M", localtime(&t));
        }
    }
    box(x - 1, y - 1, SHOT_W + 2, SHOT_H + 2, 0xFF24407Au);
    if (!slot_used) {
        box(x, y, SHOT_W, SHOT_H, 0xFF050A1Cu);
        write_at(x + (SHOT_W - 30) / 2, y + SHOT_H / 2 - 3, "empty", GREY, 1);
        return;
    }
    for (j = 0; j < SHOT_H; j++)
        memcpy(to + (y + j) * MENU_W + x, slot_shot + j * SHOT_W, SHOT_W * 4);
    box(x, y + SHOT_H - 11, SHOT_W, 11, 0xFF0A1230u);
    write_at(x + (SHOT_W - width(slot_when)) / 2, y + SHOT_H - 9, slot_when, WHITE, 1);
}

#define LEFT_EDGE  56
#define RIGHT_EDGE 264

static void draw_row(int i, int y, int lit)
{
    char text[100], shown[120];
    uint32_t colour = lit ? WHITE : GREY;
    int r = row(i);

    if (lit) {
        box(LEFT_EDGE - 12, y - 3, RIGHT_EDGE - LEFT_EDGE + 24, 13, 0xFF24407Au);
        write_at(LEFT_EDGE - 9, y, ">", RED, 1);
    }
    if (r == RESUME)
        write_at(LEFT_EDGE, y, "Resume", colour, 1);
    else if (r <= CODE) {
        int on = extras_code_on(codes[CODE - r].code);
        write_at(LEFT_EDGE, y, lit && sure ? "Sure? Pick again" : codes[CODE - r].what, lit && sure ? RED : colour, 1);
        snprintf(shown, sizeof shown, "%s%s", on < 0 ? "" : on ? "on   " : "off   ", codes[CODE - r].typed);
        write_at(RIGHT_EDGE - width(shown), y, shown, lit ? WHITE : BLUE, 1);
    } else if (r == QUIT)
        write_at(LEFT_EDGE, y, sure ? "Really quit? Pick again" : "Quit the game",
                 sure ? RED : colour, 1);
    else if (r == USUAL)
        write_at(LEFT_EDGE, y, "Reset this page", colour, 1);
    else if (r == SAVE || r == LOAD)
        write_at(LEFT_EDGE, y, r == SAVE ? "Save here" : "Load this", colour, 1);
    else if (r == SHARE)
#ifdef __ANDROID__
        write_at(LEFT_EDGE, y, "Share the log", colour, 1);
#else
        write_at(LEFT_EDGE, y, "Copy the log", colour, 1);
#endif
    else if (r == ARRANGE)
        write_at(LEFT_EDGE, y, "Move and size the buttons", colour, 1);
    else if (r == AGAIN)
        write_at(LEFT_EDGE, y, "Start this stage again", colour, 1);
    else if (r == GO) {
        write_at(LEFT_EDGE, y, "Go to", colour, 1);
        snprintf(shown, sizeof shown, lit ? "< %s >" : "%s", stages[stage]);
        write_at(RIGHT_EDGE - width(shown), y, shown, lit ? WHITE : BLUE, 1);
    } else if (r <= PAGE)
        write_at(LEFT_EDGE, y, r == PAGE - CODE_PAGE ? "The game's own cheats" : pages[PAGE - r].title, colour, 1);
    else {
        write_at(LEFT_EDGE, y, settings[r].label, colour, 1);
        if (page == KEYBOARD) {
            if (lit && waiting)
                snprintf(shown, sizeof shown, "Press a key");
            else
                key_text(r, shown, sizeof shown);
        } else {
            settings_text(r, settings[r].value, text, sizeof text);
            snprintf(shown, sizeof shown, lit ? "< %s%s >" : "%s%s", text,
                     settings[r].unit ? settings[r].unit : "");
        }
        write_at(RIGHT_EDGE - width(shown), y, shown, lit && waiting ? RED : lit ? WHITE : BLUE, 1);
    }
}

static void centred(int y, const char *s, uint32_t colour)
{
    write_at((MENU_W - width(s)) / 2, y, s, colour, 1);
}

static int row_gap(void)
{
    int n = rows();

    return n > 14 ? 10 : n > 12 || page == STATES ? 11 : n > 8 ? 12 : 16;
}

#define ABOUT_H 134                 /* its text, over its row */

static int rows_top(void)
{
    return 49 + (page == STATES ? SHOT_H + 9 : page == ABOUT ? ABOUT_H : 0);
}

void menu_tap(int x, int y)
{
    int top = rows_top(), gap = row_gap(), i = (y - top + 3) / gap, r;

    if (x < 24 || x >= 296 || y < 14 || y >= 226 || y >= 200 || !rows()) {     /* beside it, or the line that says back */
        menu_press(MENU_BACK);
        return;
    }
    if (waiting || y < top - 3 || i >= rows())
        return;
    r = row(i);
    if (i != at) {
        sure = 0;
        at = i;
        if (r >= 0)                             /* a setting: first which, then what */
            return;
    }
    if ((r >= 0 && page != KEYBOARD) || r == GO)
        menu_press(r == GO && x < 160 ? MENU_PICK : x > 210 || settings[r < 0 ? 0 : r].high == 1 ? MENU_RIGHT : MENU_LEFT);
    else
        menu_press(MENU_PICK);
}

void menu_draw(uint32_t *out)
{
    static const char *const about[] = {
        "Mega Man X for DOS, as a native program.", "",
        "A fan project. It plays from your own", "copy of the game and has none of it inside.", "",
        "github.com/wootbeer/mmxdos", "GPL-3.0. With SDL2, stb, dr_flac,", "minimp3 and TinySoundFont.", "",
        "Mega Man X is Capcom's. This isn't", "made or approved by them.", 0,
    };
    const char *hint = "Up/Down: choose   Left/Right: change";
    int i, n = rows(), gap = row_gap(), y;

    to = out;
    box(0, 0, MENU_W, MENU_H_, 0);
    if (menu_saying()) {
        box(0, MENU_H_ - 12, width(said) + 7, 12, 0xFF0A1230u);
        write_at(4, MENU_H_ - 9, said, WHITE, 1);
    }
    if (menu_corner[0]) {
        box(MENU_W - width(menu_corner) - 7, 0, width(menu_corner) + 7, 12, 0xFF0A1230u);
        write_at(MENU_W - width(menu_corner) - 3, 3, menu_corner, WHITE, 1);
    }
    if (!menu_open || touch_moving)
        return;
    box(24, 14, 272, 212, 0xFF78BEFFu);
    box(25, 15, 270, 210, 0xF20A1230u);
    write_at((MENU_W - width(pages[page].title) * 2) / 2, 22, pages[page].title, WHITE, 2);
    box(44, 40, 232, 1, 0xFF24407Au);
    y = 49;
    for (i = 0; page == ABOUT && about[i]; i++)
        centred(y + i * 11, about[i], i == 5 ? BLUE : WHITE);
    for (i = 0; page == TIMES && i < STAGES; i++) {
        char time[20];
        write_at(LEFT_EDGE, y + i * 11, stages[i], GREY, 1);
        times_text(times_best(i), time, sizeof time);
        write_at(RIGHT_EDGE - width(time), y + i * 11, time, BLUE, 1);
    }
    if (page == STATES) {
        draw_slot((MENU_W - SHOT_W) / 2, y);
    }
    y = rows_top();
    for (i = 0; i < n; i++)
        draw_row(i, y + i * gap, i == at);
    if (page == KEYBOARD)
        hint = waiting ? "Esc: never mind" : "Enter: add a key   Del: take it off";
    else if (page == MAIN)
        hint = "Up/Down: choose   Enter or A: pick";
    else if (page == TIMES)
        hint = SET(SHOW_TIME) ? "" : "Kept while Show stage time is on";
    else if (page == ABOUT)
        hint = version();
    else if (row(at) == SCREEN_RATE)
        hint = SET(SCREEN_RATE) == 4 ? "The most the screen can" : SET(SCREEN_RATE) ? "Pictures a second, if the screen can" :
               "As the screen is set";
    else if (page == CODE_PAGE)
        hint = sure ? "It goes into your saved games" : codes[at].hint;
    else if (row(at) == PAGE - CODE_PAGE)
        hint = "The codes its makers left in";
    else if (row(at) == ARRANGE)
        hint = "By finger or mouse";
    else if (row(at) == GO)
        hint = "Left/Right: which   Enter or A: go";
    else if (row(at) == OWN_MUSIC)
        hint = own_music_text();
    else if (row(at) == CARD || row(at) == DEVICE)
        hint = card_text();
    else if (row(at) == FIRE_BUTTON)
        hint = SET(FIRE_BUTTON) == 1 ? "Hold it to shoot on; it doesn't charge" : SET(FIRE_BUTTON) ?
               "The buster charges until you press it" : "Hold it to charge";
    else if (row(at) == MENDS_IT)
        hint = "Those of the original: see the manual";
    else if (row(at) == DAMAGE)
        hint = SET(DAMAGE) == 3 ? "Any hit is the last" : "What a hit costs X";
    else if (row(at) == AWAY)
        hint = "While another window is in front";
    else if (row(at) == CARRY_ON)
        hint = "Starts where you were when it closed";
    else if (row(at) == QUICK)
        hint = "Around the bosses, weapons and menus";
    else if (row(at) == HUD && SET(HUD) == WIDE_HUD_EDGES && !SET(WIDESCREEN))
        hint = "The edges are farther out with Widescreen on";
    else if (row(at) == UPSCALE && SET(UPSCALE) && SET(ART) && pack_files())
        hint = "Your own art is shown in its place";
    else if (row(at) == ART || row(at) == SAVE_ART)
        hint = art_text(row(at) == SAVE_ART);
    centred(203, hint, GREY);
    if (!waiting)
        centred(213, page == MAIN ? "Esc or B: resume" : "Esc or B: back", GREY);
}
