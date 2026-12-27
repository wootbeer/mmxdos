/* The settings and their file, mmxdos.ini. It is beside the program, unless that can't be written to
 * or there's one in the user's own folder already (a portable.txt beside the program says never to use that). */
#include "log.h"
#include "settings.h"
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#define remove_folder(p) _rmdir(p)
#else
#include <unistd.h>
#define remove_folder(p) rmdir(p)
#endif

static const char *const off_on[] = { "off", "on" };
static const char *const rates[] = { "own", "60", "90", "120", "highest" };
static const char *const aspects[] = { "4:3", "stretch", "integer" };
static const char *const wides[] = { "off", "dimmed", "bright", "wide" };
static const char *const filters[] = { "none", "lcd", "crt", "crt-curved", "scanlines", "smooth" };
static const char *const amounts[] = { "off", "soft", "strong" };
static const char *const rooms[] = { "off", "room", "hall", "cave" };
static const char *const actions[] = { "nothing", "fire", "jump", "dash", "weapon", "status",
                                       "settings", "save", "load", "rewind", "restart", "screenshot", "fast-forward", "weapon-back" };
static const char *const looks[] = { "none", "vivid", "warm", "cool", "cinematic", "muted", "grey", "by-stage" };
static const char *const ups[] = { "off", "2x", "3x", "smooth" };
static const char *const cards[] = { "sound-blaster", "general-midi", "midi-device" };
static const char *const fires[] = { "original", "rapid", "self-charging" };
static const char *const damages[] = { "original", "half", "double", "one-hit" };
static const char *const touches[] = { "auto", "always", "off" };
static const char *const huds[] = { "original", "edges", "small", "off" };

#ifdef __ANDROID__
#define FULL 1                      /* without its bars */
#else
#define FULL 0
#endif
#define LEVEL(name, label) { name, label, 100, 0, 100, 10, 0, "%", 0, 0 }
#define PAD(name, label, usual) { name, label, usual, 0, DO_BACK, 1, actions, 0, 0, 0 }
#define SWITCH(name, label) { name, label, 0, 0, 1, 1, off_on, 0, 0, 0 }
#define SPOT(name, label) { name, label, 0, 0, PLACED(1000, 1000, MOST_SIZE), 0, 0, 0, 0, 0 }
#define KEY(name, label) { name, label, 0, 0, SDL_NUM_SCANCODES - 1, 0, 0, 0, 0, 0 }

struct setting settings[SETTINGS] = {
    { "fullscreen", "Full screen", FULL, 0, 1, 1, off_on, 0, 0, 0 },
    { "scale", "Window size", 3, 1, 8, 1, 0, "x", 0, 0 },
    { "widescreen", "Widescreen", 0, 0, 3, 1, wides, 0, 0, 0 },
    { "aspect", "Picture", AS_4_3, 0, 2, 1, aspects, 0, 0, 0 },
    { "filter", "Filter", 0, 0, 5, 1, filters, 0, 0, 0 },
    { "brightness", "Brightness", 100, 50, 150, 10, 0, "%", 0, 0 },
    { "look", "Colours", 0, 0, 7, 1, looks, 0, 0, 0 },
    { "screenrate", "Screen rate", 0, 0, 4, 1, rates, 0, 0, 0 },
    SWITCH("showfps", "Show frame rate"),
    SWITCH("showtime", "Show stage time"),
    { "upscale", "Upscale", 0, 0, 3, 1, ups, 0, 0, 0 },
    SWITCH("motion", "Smooth motion"),
    { "hud", "Energy bars", 0, 0, 3, 1, huds, 0, 0, 0 },
    SWITCH("art", "Your own art"),
    SWITCH("saveart", "Save the game's art"),
    LEVEL("volume", "Volume"),
    LEVEL("music", "Music"),
    LEVEL("effects", "Sound effects"),
    LEVEL("level_x", "X's sounds"),
    LEVEL("level_others", "Other sounds"),
    LEVEL("level_blasts", "Explosions"),
    SWITCH("channels", "More channels"),
    SWITCH("stereo", "Stereo effects"),
    SWITCH("variety", "Sound variety"),
    { "reverb", "Reverb", 0, 0, 3, 1, rooms, 0, 0, 0 },
    { "bass", "Bass boost", 0, 0, 12, 3, 0, " dB", 0, 0 },
    SWITCH("duck", "Music makes room"),
    { "card", "Music card", 0, 0, 2, 1, cards, 0, 0, 0 },
    { "mididevice", "MIDI device", 1, 1, 16, 1, 0, 0, 0, 0 },
    SWITCH("ownmusic", "Your own music"),
    { "shake", "Screen shake", 0, 0, 2, 1, amounts, 0, 0, 0 },
    SWITCH("rumble", "Gamepad rumble"),
    SWITCH("damageflash", "Flash when hurt"),
    SWITCH("sparks", "Sparks from hits"),
    SWITCH("muzzle", "Muzzle flash"),
    SWITCH("blasts", "Bigger explosions"),
    SWITCH("light", "Light from shots"),
    { "bloom", "Glow", 0, 0, 2, 1, amounts, 0, 0, 0 },
    SWITCH("shadows", "Shadows"),
    SWITCH("enemybars", "Energy over enemies"),
    SWITCH("calmflashes", "Reduce flashing"),
    SWITCH("calmmotion", "Reduce motion"),
    { "deadzone", "Stick dead zone", 35, 10, 90, 5, 0, "%", 0, 0 },
    PAD("pad_a", "A", JUMP + 1),
    PAD("pad_b", "B", FIRE + 1),
    PAD("pad_x", "X", FIRE + 1),
    PAD("pad_y", "Y", STATUS + 1),
    PAD("pad_lb", "Left shoulder", WEAPON + 1),
    PAD("pad_rb", "Right shoulder", DASH + 1),
    PAD("pad_lt", "Left trigger", 0),
    PAD("pad_rt", "Right trigger", 0),
    PAD("pad_ls", "Left stick click", 0),
    PAD("pad_rs", "Right stick click", 0),
    { "touch", "Touch controls", 0, 0, 2, 1, touches, 0, 0, 0 },
    { "touchsize", "Their size", 100, 60, 150, 10, 0, "%", 0, 0 },
    { "touchopacity", "How solid they are", 50, 10, 100, 10, 0, "%", 0, 0 },
    SPOT("touch_fire", "Fire on the screen"),
    SPOT("touch_jump", "Jump on the screen"),
    SPOT("touch_dash", "Dash on the screen"),
    SPOT("touch_weapon", "Weapon on the screen"),
    SPOT("touch_status", "Status on the screen"),
    SPOT("touch_pad", "Pad on the screen"),
    SPOT("touch_menu", "Menu on the screen"),
    { "slot", "Slot", 1, 1, 9, 1, 0, 0, 0, 0 },
    SWITCH("statekeys", "Quick keys"),
    SWITCH("rewind", "Rewind"),
    SWITCH("carryon", "Carry on next time"),
    { "speed", "Game speed", 100, 50, 150, 10, 0, "%", 0, 0 },
    SWITCH("pauseaway", "Pause in background"),
    SWITCH("skipintro", "Skip the opening"),
    SWITCH("quick", "Shorter pauses"),
    { "firebutton", "Fire button", 0, 0, 2, 1, fires, 0, 0, 0 },
    { "damage", "Damage X takes", 0, 0, 3, 1, damages, 0, 0, 0 },
    SWITCH("bugfixes", "Fix the game's bugs"),
    SWITCH("cheat_energy", "Never lose energy"),
    SWITCH("cheat_lives", "Never lose lives"),
    SWITCH("cheat_weaponenergy", "Full weapon energy"),
    SWITCH("cheat_weapons", "All weapons"),
    SWITCH("cheat_armour", "All armour parts"),
    SWITCH("cheat_tanks", "All hearts and tanks"),
    SWITCH("cheat_hadouken", "Hadouken any time"),
    KEY("key_fire", "Fire"),
    KEY("key_jump", "Jump"),
    KEY("key_dash", "Dash"),
    KEY("key_weapon", "Weapon"),
    KEY("key_status", "Status screen"),
    KEY("key_up", "Up"),
    KEY("key_down", "Down"),
    KEY("key_left", "Left"),
    KEY("key_right", "Right"),
    KEY("key_weaponback", "Weapon before"),
};

static char path[1200];
static int changed;

static int is_key(int i)
{
    return i >= KEY_FIRE;
}

static int is_spot(int i)
{
    return i >= PLACE_FIRE && i <= PLACE_MENU;
}

int settings_find(const char *name)
{
    int i;

    for (i = 0; i < SETTINGS; i++)
        if (!SDL_strcasecmp(settings[i].name, name))
            return i;
    return -1;
}

void settings_text(int i, int value, char *out, size_t size)
{
    const struct setting *s = &settings[i];

    if (is_key(i))
        snprintf(out, size, "%s", value ? SDL_GetScancodeName((SDL_Scancode)value) : "none");
    else if (is_spot(i) && value)
        snprintf(out, size, "%d,%d,%d", PLACED_X(value), PLACED_Y(value), PLACED_SIZE(value));
    else if (is_spot(i))
        snprintf(out, size, "usual");
    else if (s->words)
        snprintf(out, size, "%s", s->words[value]);
    else
        snprintf(out, size, "%d", value);
}

int settings_read(int i, const char *text)
{
    struct setting *s = &settings[i];
    char *end;
    long n;

    if (is_key(i)) {
        n = SDL_GetScancodeFromName(text);
        if (!n && SDL_strcasecmp(text, "none"))
            return 0;
        s->value = (int)n;
        return 1;
    }
    if (is_spot(i)) {
        int x, y, big, used = 0;

        if (!SDL_strcasecmp(text, "usual"))
            s->value = 0;
        else if (sscanf(text, "%d ,%d ,%d%n", &x, &y, &big, &used) == 3 && !text[used] && x >= 0 && x <= 1000 &&
                 y >= 0 && y <= 1000 && big >= LEAST_SIZE && big <= MOST_SIZE)
            s->value = PLACED(x, y, big);
        else
            return 0;
        return 1;
    }
    for (n = 0; s->words && n <= s->high; n++)
        if (!SDL_strcasecmp(s->words[n], text)) {
            s->value = (int)n;
            return 1;
        }
    n = strtol(text, &end, 10);
    if (end == text || *end || n < s->low || n > s->high)
        return 0;
    s->value = (int)n;
    return 1;
}

void settings_change(int i, int value)
{
    if (settings[i].filed != value)
        changed = 1;
    settings[i].value = settings[i].filed = value;
}

void settings_beside(const char *name, char *out, size_t size)
{
    size_t n = strlen(path) - strlen("mmxdos.ini");

    snprintf(out, size, "%.*s%s", (int)n, path, name);
}

#ifndef __ANDROID__
static int exists(const char *name)
{
    FILE *f = fopen(name, "rb");

    if (f)
        fclose(f);
    return f != 0;
}

/* a file beside mmxdos.ini, wherever that is now */
static int there(const char *name)
{
    char at[1300];

    settings_beside(name, at, sizeof at);
    return exists(at);
}

/* settings, times or save states are there */
static int used(void)
{
    char name[30];
    int i;

    for (i = 1; i <= 9; i++) {
        snprintf(name, sizeof name, "mmxdos-%d.state", i);
        if (there(name))
            return 1;
    }
    return there("mmxdos.ini") || there("mmxdos-times.txt") || there("mmxdos-last.state");
}

static int writable(const char *beside)
{
    char at[1300];
    FILE *f;

    snprintf(at, sizeof at, "%s.try", beside);
    if (!(f = fopen(at, "wb")))
        return 0;
    fclose(f);
    remove(at);
    return 1;
}
#endif

static void find_path(void)
{
#ifdef __ANDROID__
    const char *files = SDL_AndroidGetExternalStoragePath();

    if (!files)
        files = SDL_AndroidGetInternalStoragePath();
    snprintf(path, sizeof path, "%s/mmxdos.ini", files ? files : ".");
#else
    char *base = SDL_GetBasePath(), *own;

    snprintf(path, sizeof path, "%smmxdos.ini", base ? base : "");
    if (!exists(path) && !there("portable.txt") && (own = SDL_GetPrefPath(0, "mmxdos"))) {
        char beside[sizeof path];
        snprintf(beside, sizeof beside, "%s", path);
        snprintf(path, sizeof path, "%smmxdos.ini", own);
        if (!used() && writable(beside)) {
            snprintf(path, sizeof path, "%s", beside);
            remove_folder(own);                 /* SDL has made it; it stays if there's anything in it */
        }
        SDL_free(own);
    }
    SDL_free(base);
#endif
}

static char *trim(char *s)
{
    size_t n;

    while (*s == ' ' || *s == '\t')
        s++;
    for (n = strlen(s); n && strchr(" \t\r\n", s[n - 1]); n--)
        s[n - 1] = 0;
    return s;
}

void settings_load(void)
{
    char line[300], *equals, *name, *value;
    const char *deck;
    int i;
    FILE *f;

    if ((deck = getenv("SteamDeck")) && !strcmp(deck, "1"))
        settings[FULLSCREEN].usual = 1;
    for (i = 0; i < SETTINGS; i++)
        settings[i].value = settings[i].usual;
    find_path();
    f = fopen(path, "r");
    while (f && fgets(line, sizeof line, f)) {
        name = trim(line);
        if (!*name || *name == '#' || *name == ';' || !(equals = strchr(name, '=')))
            continue;
        *equals = 0;
        name = trim(name);
        value = trim(equals + 1);
        i = settings_find(name);
        if (i < 0 || !settings_read(i, value))
            note("mmxdos.ini: can't use \"%s = %s\"", name, value);
    }
    if (f)
        fclose(f);
    for (i = 0; i < SETTINGS; i++)
        settings[i].filed = settings[i].value;
}

/* a file is written beside the old one, which goes only when the new one is whole: the disk may be full */
FILE *file_renew(const char *name)
{
    char part[1400];

    snprintf(part, sizeof part, "%s.part", name);
    return fopen(part, "w");
}

int file_renewed(FILE *f, const char *name)
{
    char part[1400];
    int good = !ferror(f);

    snprintf(part, sizeof part, "%s.part", name);
    good = fclose(f) == 0 && good;
    if (good) {
#ifdef _WIN32
        remove(name);
#endif
        good = rename(part, name) == 0;
    } else
        remove(part);
    return good;
}

void settings_save(void)
{
    char text[100];
    int i;
    FILE *f;

    if (!changed)
        return;
    f = file_renew(path);
    if (!f) {
        note("can't write %s", short_path(path));
        return;
    }
    fputs("# mmxdos settings. F12 in the game changes them; delete this file for the usual ones.\n", f);
    for (i = 0; i < SETTINGS; i++) {
        settings_text(i, settings[i].filed, text, sizeof text);
        fprintf(f, "%s = %s\n", settings[i].name, text);
    }
    if (file_renewed(f, path))
        changed = 0;
    else
        note("can't write %s", short_path(path));
}
