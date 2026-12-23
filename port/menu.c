/* The settings menu: its pages, its letters (drawn for this, not the game's) and its picture. */
#include "menu.h"
#include "settings.h"
#include <SDL.h>
#include <stdio.h>
#include <string.h>

int menu_open, menu_quit;

enum { MAIN, DISPLAY, SOUND, GAMEPAD, KEYBOARD, ABOUT, PAGES };
enum { RESUME = -1, QUIT = -2, USUAL = -3, PAGE = -10 };   /* rows that aren't a setting */

static const struct page {
    const char *title;
    int first, last;                /* its settings */
} pages[PAGES] = {
    { "Settings", 0, -1 },
    { "Display", FULLSCREEN, ASPECT },
    { "Sound", VOLUME, EFFECTS },
    { "Gamepad", DEADZONE, PAD_RIGHT_STICK },
    { "Keyboard", KEY_FIRE, KEY_RIGHT },
    { "About", 0, -1 },
};
static const int main_rows[] = { RESUME, PAGE - DISPLAY, PAGE - SOUND, PAGE - GAMEPAD,
                                 PAGE - KEYBOARD, PAGE - ABOUT, QUIT };
#define MAIN_ROWS ((int)(sizeof main_rows / sizeof *main_rows))

static int page, at, main_at, waiting, sure;

static int rows(void)
{
    return page == MAIN ? MAIN_ROWS : page == ABOUT ? 0 : pages[page].last - pages[page].first + 2;
}

static int row(int i)
{
    if (page == MAIN)
        return main_rows[i];
    return i == rows() - 1 ? USUAL : pages[page].first + i;
}

static void change(int i, int value)
{
    settings_change(i, value);
    setting_changed(i);
}

void menu_show(void)
{
    menu_open = 1;
    page = MAIN;
    at = main_at = waiting = sure = 0;
}

static void back(void)
{
    if (page == MAIN)
        menu_open = 0;
    page = MAIN;
    at = main_at;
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
    else if (r == QUIT) {
        menu_quit = sure;
        sure = 1;
    } else if (r == USUAL) {
        for (i = pages[page].first; i <= pages[page].last; i++)
            if (settings[i].value != settings[i].usual || settings[i].filed != settings[i].usual)
                change(i, settings[i].usual);
    } else if (r <= PAGE) {
        main_at = at;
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
    for (i = KEY_FIRE; i <= KEY_RIGHT; i++)     /* a key does one thing */
        if (settings[i].value == scancode && i != row(at))
            change(i, 0);
    change(row(at), scancode);
}

int menu_sound_page(void)
{
    return menu_open && page == SOUND;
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

static int width(const char *s)
{
    int n = 0;

    for (; *s; s++)
        n += (*s & 0xC0) != 0x80;
    return n * 6;
}

static void key_text(int i, char *out, size_t size)
{
    const char *own = own_key_name(i - KEY_FIRE);
    int k;

    for (k = KEY_FIRE; k <= KEY_RIGHT && own; k++)      /* another button has taken it */
        if (settings[k].value && !strcmp(own, SDL_GetScancodeName((SDL_Scancode)settings[k].value)))
            own = 0;
    if (settings[i].value)
        snprintf(out, size, "%s%s%s", own ? own : "", own ? " or " : "",
                 SDL_GetScancodeName((SDL_Scancode)settings[i].value));
    else
        snprintf(out, size, "%s", own ? own : "none");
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
    else if (r == QUIT)
        write_at(LEFT_EDGE, y, sure ? "Really quit? Pick again" : "Quit the game",
                 sure ? RED : colour, 1);
    else if (r == USUAL)
        write_at(LEFT_EDGE, y, "Reset this page", colour, 1);
    else if (r <= PAGE)
        write_at(LEFT_EDGE, y, pages[PAGE - r].title, colour, 1);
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

void menu_draw(uint32_t *out)
{
    static const char *const about[] = {
        "Mega Man X for DOS, as a native program.", "",
        "A fan project. It plays from your own", "copy of the game and has none of it inside.", "",
        "github.com/wootbeer/mmxdos", "GPL-3.0. Uses SDL2.", "",
        "Mega Man X is Capcom's. This isn't", "made or approved by them.", 0,
    };
    const char *hint = "Up/Down: choose   Left/Right: change";
    int i, n = rows(), gap = n > 8 ? 12 : 16, y;

    to = out;
    box(0, 0, MENU_W, MENU_H_, 0);
    box(24, 14, 272, 212, 0xFF78BEFFu);
    box(25, 15, 270, 210, 0xF20A1230u);
    write_at((MENU_W - width(pages[page].title) * 2) / 2, 22, pages[page].title, WHITE, 2);
    box(44, 40, 232, 1, 0xFF24407Au);
    y = 49;
    for (i = 0; page == ABOUT && about[i]; i++)
        centred(y + i * 14, about[i], i == 5 ? BLUE : WHITE);
    for (i = 0; i < n; i++)
        draw_row(i, y + i * gap, i == at);
    if (page == KEYBOARD)
        hint = waiting ? "Esc: never mind" : "Enter: add a key   Del: take it off";
    else if (page == MAIN)
        hint = "Up/Down: choose   Enter or A: pick";
    else if (page == ABOUT)
        hint = "";
    centred(203, hint, GREY);
    if (!waiting)
        centred(213, page == MAIN ? "Esc or B: resume" : "Esc or B: back", GREY);
}
