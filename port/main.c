/* mmxdos: Mega Man X (DOS) as a native program. The window, the sound device, the keyboard and
 * gamepads (SDL2); the game itself is machine.c's. */
#include "extras.h"
#include "device.h"
#include "filter.h"
#include "log.h"
#include "machine.h"
#include "menu.h"
#include "rich.h"
#include "script.h"
#include "settings.h"
#include "state.h"
#include "stretch.h"
#include "times.h"
#include "touch.h"
#include "midi.h"
#include "music.h"
#include "tracks.h"
#include "visual.h"
#include "pack.h"
#include "phone.h"
#include "wide.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "decoders/stb_image_write.h"
#ifdef _WIN32
#include <direct.h>
#define make_folder(p) _mkdir(p)
#else
#include <sys/stat.h>
#define make_folder(p) mkdir(p, 0755)
#endif

#define KEY_CODES 0x09292Bu         /* the game's keys as set in its options: fire, jump, dash,
                                       weapon, status, then up, down, left, right */

#define ENTER 0x1C
static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *over;
static SDL_AudioDeviceID audio;
static SDL_GameController *pad;

/* What can be held: the keyboard's keys, then the gamepad's buttons, the left stick's four ways and
 * the triggers */
enum { PAD = SDL_NUM_SCANCODES, STICK = PAD + SDL_CONTROLLER_BUTTON_MAX, TRIGGERS = STICK + 4,
       TOUCHED = TRIGGERS + 2, CONTROLS = TOUCHED + TOUCHES };
static int held[CONTROLS];          /* the scan code each holds */
static uint8_t pad_on[CONTROLS];
static int rewinding, rewinder;     /* the gamepad control that does it */
static int wanted;                  /* DO_SAVE or DO_LOAD to be done */
static int fast, faster;            /* going forward fast, and the gamepad control that does it */
static int away;                    /* another window is in front, and the game waits */
#define FAST 400
static int speed(void) { return fast ? FAST : SET(SPEED); }
static unsigned touched;            /* what the fingers hold */
static int shot_wanted;             /* a screenshot */
static int running = 1, mute;
static uint64_t due;                /* the moment of the game that's to be reached */
static int tone;                    /* samples left of the sound page's */

static void key(int code, int on)
{
    if (!code || keys_down[code] == on)
        return;
    machine_key(code & 0xFF, code >> 8, on);
}

static int scan_code(SDL_Scancode s)
{
    static const uint8_t row[] = { 0x1E, 0x30, 0x2E, 0x20, 0x12, 0x21, 0x22, 0x23, 0x17, 0x24, 0x25,
        0x26, 0x32, 0x31, 0x18, 0x19, 0x10, 0x13, 0x1F, 0x14, 0x16, 0x2F, 0x11, 0x2D, 0x15, 0x2C,
        2, 3, 4, 5, 6, 7, 8, 9, 10, 11,                         /* A to Z, 1 to 0 */
        0x1C, 1, 0x0E, 0x0F, 0x39, 0x0C, 0x0D, 0x1A, 0x1B, 0x2B, 0x2B, 0x27, 0x28, 0x29, 0x33,
        0x34, 0x35, 0x3A };                                     /* Enter, Esc... to Caps Lock */

    if (s >= SDL_SCANCODE_A && s < SDL_SCANCODE_A + (int)sizeof row)
        return row[s - SDL_SCANCODE_A];
    if (s >= SDL_SCANCODE_F1 && s <= SDL_SCANCODE_F10)
        return 0x3B + s - SDL_SCANCODE_F1;
    switch (s) {
    case SDL_SCANCODE_UP: return 0x148;
    case SDL_SCANCODE_DOWN: return 0x150;
    case SDL_SCANCODE_LEFT: return 0x14B;
    case SDL_SCANCODE_RIGHT: return 0x14D;
    case SDL_SCANCODE_INSERT: return 0x152;
    case SDL_SCANCODE_DELETE: return 0x153;
    case SDL_SCANCODE_HOME: return 0x147;
    case SDL_SCANCODE_END: return 0x14F;
    case SDL_SCANCODE_PAGEUP: return 0x149;
    case SDL_SCANCODE_PAGEDOWN: return 0x151;
    case SDL_SCANCODE_LCTRL: return 0x1D;
    case SDL_SCANCODE_RCTRL: return 0x11D;
    case SDL_SCANCODE_LALT: return 0x38;
    case SDL_SCANCODE_RALT: return 0x138;
    case SDL_SCANCODE_LSHIFT: return 0x2A;
    case SDL_SCANCODE_RSHIFT: return 0x36;
    case SDL_SCANCODE_KP_ENTER: return 0x11C;
    case SDL_SCANCODE_KP_0: return 0x52;
    case SDL_SCANCODE_KP_1: return 0x4F;
    case SDL_SCANCODE_KP_2: return 0x50;
    case SDL_SCANCODE_KP_3: return 0x51;
    case SDL_SCANCODE_KP_4: return 0x4B;
    case SDL_SCANCODE_KP_5: return 0x4C;
    case SDL_SCANCODE_KP_6: return 0x4D;
    case SDL_SCANCODE_KP_7: return 0x47;
    case SDL_SCANCODE_KP_8: return 0x48;
    case SDL_SCANCODE_KP_9: return 0x49;
    default: return 0;
    }
}

/* ---------------------------------------------------------------- controls */

/* the scan code of a game button, as the game's options have it */
static int button_code(int b)
{
    static const uint8_t usual[BUTTONS] = { 0x39, 0x38, 0x1D, 0x0F, 1, 0x48, 0x50, 0x4B, 0x4D };
    int c = M[KEY_CODES + b];

    if (!c)
        c = usual[b];
    return b >= UP ? 0x100 + c : c;
}

const char *own_key_name(int button)
{
    int code = button_code(button) & 0xFF, s, ways;

    for (ways = button >= UP ? 0x100 : 0; ways <= 0x100; ways += 0x100)
        for (s = 0; s < SDL_NUM_SCANCODES; s++)
            if (scan_code((SDL_Scancode)s) == ways + code)
                return SDL_GetScancodeName((SDL_Scancode)s);
    return 0;
}

/* A control goes down with a scan code, or up. It lets go of the key it pressed, whatever the
 * settings and the game's options say by then. */
static void hold(int control, int code, int on)
{
    int other;

    if (on == (held[control] != 0))
        return;
    if (on) {
        held[control] = code;
        key(code, 1);
        return;
    }
    code = held[control];
    held[control] = 0;
    for (other = 0; other < CONTROLS; other++)
        if (held[other] == code)                /* still held by another control */
            return;
    key(code, 0);
}

static void let_go(void)
{
    int i;

    memset(held, 0, sizeof held);
    touch_let_go();
    touched = 0;
    for (i = 0; i < (int)sizeof keys_down; i++)
        key(i, 0);
}

/* ---------------------------------------------------------------- save states */

void slot_path(char *out, size_t size)
{
    char name[30];

    snprintf(name, sizeof name, "mmxdos-%d.state", SET(SLOT));
    settings_beside(name, out, size);
}

/* The game goes on from another time: the keys as they were then, made what is held now */
static void keys_again(void)
{
    uint8_t now_held[sizeof keys_down] = { 0 };
    int i;

    script_seek();
    visual_forget();
    for (i = 0; i < CONTROLS; i++)
        now_held[held[i]] = 1;
    for (i = 1; i < (int)sizeof keys_down; i++)
        key(i, now_held[i]);
}

void state_do(int what)
{
    wanted = what;
}

/* it may be reading a file: lets it */
static int ready_now(void)
{
    int i;

    for (i = 0; i < 1000 && !state_ready(); i++)
        machine_run(now + IPS / 1000);
    return state_ready();
}

/* Where the player was, kept as the program closes and there again when it starts */
static void leave_off(void)
{
    char path[1300];

    settings_beside("mmxdos-last.state", path, sizeof path);
    if (cpu_stopped)
        remove(path);                           /* the game itself has ended */
    else if (SET(CARRY_ON) && (!ready_now() || !state_save(path)))
        note("can't keep where the game was");
}

static int another;                 /* below */
static int load_slot, begin_stage = -1;        /* --load, --stage */

static void carry_on(void)
{
    char path[1300];
    const char *wrong;
    FILE *f;

    if (load_slot) {
        wanted = DO_LOAD;
        return;
    }
    if (begin_stage >= 0) {
        extras_begin(begin_stage);
        return;
    }
    settings_beside("mmxdos-last.state", path, sizeof path);
    if (!SET(CARRY_ON) || !(f = fopen(path, "rb")))
        return;
    fclose(f);
    if ((wrong = state_load(path)))
        note("can't carry on: %s", wrong);
    else
        keys_again();
    another = !wrong;
    menu_say(wrong ? "Can't carry on: from the start" : "Where you left off");
}

static void state_now(void)
{
    char path[1300], text[80];
    const char *wrong;
    int what = wanted;

    wanted = 0;
    slot_path(path, sizeof path);
    if (what == DO_SAVE) {
        if (!ready_now())
            snprintf(text, sizeof text, "Can't save just now: try again");
        else
            snprintf(text, sizeof text, state_save(path) ? "Saved in slot %d"
                                                         : "Can't write slot %d", SET(SLOT));
        menu_slot_changed();
    } else if ((wrong = state_load(path)))
        snprintf(text, sizeof text, "Slot %d: %s", SET(SLOT), wrong);
    else {
        keys_again();
        another = 1;
        menu_open = 0;
        settings_save();
        snprintf(text, sizeof text, "Slot %d", SET(SLOT));
    }
    menu_say(text);
}

static void slot_step(int by)
{
    char text[30];

    settings_change(SLOT, (SET(SLOT) - 1 + by + 9) % 9 + 1);
    snprintf(text, sizeof text, "Slot %d", SET(SLOT));
    menu_say(text);
}

/* F3 to F9 and Backspace, when they are on; 0: not one of them, so it's the game's */
static int state_key(int s, int on)
{
    if (s == SDL_SCANCODE_BACKSPACE && SET(REWIND)) {
        rewinding = on;
        return 1;
    }
    if (((s < SDL_SCANCODE_F3 || s > SDL_SCANCODE_F9)) || !SET(STATE_KEYS)) {
        if (s == SDL_SCANCODE_F4 && !on)        /* they were switched off meanwhile */
            fast = 0;
        return 0;
    }
    if (s == SDL_SCANCODE_F4)
        fast = on;
    if (on)
        switch (s) {
        case SDL_SCANCODE_F3: extras_go(-1); break;
        case SDL_SCANCODE_F5: wanted = DO_SAVE; break;
        case SDL_SCANCODE_F6: slot_step(-1); break;
        case SDL_SCANCODE_F7: wanted = DO_LOAD; break;
        case SDL_SCANCODE_F8: slot_step(1); break;
        case SDL_SCANCODE_F9: shot_wanted = 1; break;
        }
    return 1;
}

static void menu_toggle(void)
{
    if (menu_open) {
        menu_open = 0;
        settings_save();
    } else {
        rewinding = fast = 0;
        let_go();
        menu_show();
    }
}

static void menu_do(int what)
{
    menu_press(what);
    if (!menu_open)
        settings_save();
}

static void game_key(int s, int on)
{
    int code = scan_code((SDL_Scancode)s), i;

    for (i = 0; i < BUTTONS; i++)
        if (s && SET(KEY_FIRE + i) == s)
            code = button_code(i);
    if (s && SET(KEY_BACK) == s) {
        code = button_code(WEAPON);
        if (on)
            extras_weapon_back();
    }
    hold(s, code, on);
}

static void menu_keyboard(int s, int repeat)
{
    if (menu_wants_key()) {
        if (!repeat)
            menu_key(s == SDL_SCANCODE_ESCAPE ? 0 : s);
        return;
    }
    switch (s) {
    case SDL_SCANCODE_UP: menu_do(MENU_UP); break;
    case SDL_SCANCODE_DOWN: menu_do(MENU_DOWN); break;
    case SDL_SCANCODE_LEFT: menu_do(MENU_LEFT); break;
    case SDL_SCANCODE_RIGHT: menu_do(MENU_RIGHT); break;
    case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: case SDL_SCANCODE_SPACE:
        if (!repeat) menu_do(MENU_PICK);
        break;
    case SDL_SCANCODE_ESCAPE:
        if (!repeat) menu_do(MENU_BACK);
        break;
    case SDL_SCANCODE_DELETE: case SDL_SCANCODE_BACKSPACE: menu_do(MENU_CLEAR); break;
    }
}

/* what a gamepad control does in the game: 0, a button of it + 1, OPEN_SETTINGS and on (these are
 * the settings' values), or WAY + a direction */
#define WAY 100
static int pad_action(int control)
{
    static const struct { int control, setting; } set[] = {
        { PAD + SDL_CONTROLLER_BUTTON_A, PAD_A },
        { PAD + SDL_CONTROLLER_BUTTON_B, PAD_B },
        { PAD + SDL_CONTROLLER_BUTTON_X, PAD_X },
        { PAD + SDL_CONTROLLER_BUTTON_Y, PAD_Y },
        { PAD + SDL_CONTROLLER_BUTTON_LEFTSHOULDER, PAD_LEFT },
        { PAD + SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, PAD_RIGHT },
        { PAD + SDL_CONTROLLER_BUTTON_LEFTSTICK, PAD_LEFT_STICK },
        { PAD + SDL_CONTROLLER_BUTTON_RIGHTSTICK, PAD_RIGHT_STICK },
        { TRIGGERS, PAD_LEFT_TRIGGER },
        { TRIGGERS + 1, PAD_RIGHT_TRIGGER },
    };
    int i, menu = machine_in_menu();            /* fire is what picks in the game's menus */

    switch (control) {
    case PAD + SDL_CONTROLLER_BUTTON_BACK: return OPEN_SETTINGS;
    case PAD + SDL_CONTROLLER_BUTTON_START: return (menu ? FIRE : STATUS) + 1;
    case PAD + SDL_CONTROLLER_BUTTON_A: if (menu) return FIRE + 1; break;
    case PAD + SDL_CONTROLLER_BUTTON_B: if (menu) return STATUS + 1; break;
    case PAD + SDL_CONTROLLER_BUTTON_DPAD_UP: case STICK: return WAY + UP;
    case PAD + SDL_CONTROLLER_BUTTON_DPAD_DOWN: case STICK + 1: return WAY + DOWN;
    case PAD + SDL_CONTROLLER_BUTTON_DPAD_LEFT: case STICK + 2: return WAY + LEFT;
    case PAD + SDL_CONTROLLER_BUTTON_DPAD_RIGHT: case STICK + 3: return WAY + RIGHT;
    }
    for (i = 0; i < (int)(sizeof set / sizeof *set); i++)
        if (set[i].control == control)
            return SET(set[i].setting);
    return 0;
}

static void pad_control(int control, int on)
{
    int pressed = on && !pad_on[control], action;

    pad_on[control] = (uint8_t)on;
    if (!on) {
        if (rewinder == control)                /* what it does may be another thing by now */
            rewinding = rewinder = 0;
        if (faster == control)
            fast = faster = 0;
        hold(control, 0, 0);
        return;
    }
    if (menu_open) {
        if (!pressed)
            return;
        switch (control) {
        case PAD + SDL_CONTROLLER_BUTTON_BACK: menu_toggle(); break;
        case PAD + SDL_CONTROLLER_BUTTON_A:
        case PAD + SDL_CONTROLLER_BUTTON_START: menu_do(MENU_PICK); break;
        case PAD + SDL_CONTROLLER_BUTTON_B: menu_do(MENU_BACK); break;
        case PAD + SDL_CONTROLLER_BUTTON_X: menu_do(MENU_CLEAR); break;
        case PAD + SDL_CONTROLLER_BUTTON_DPAD_UP: case STICK: menu_do(MENU_UP); break;
        case PAD + SDL_CONTROLLER_BUTTON_DPAD_DOWN: case STICK + 1: menu_do(MENU_DOWN); break;
        case PAD + SDL_CONTROLLER_BUTTON_DPAD_LEFT: case STICK + 2: menu_do(MENU_LEFT); break;
        case PAD + SDL_CONTROLLER_BUTTON_DPAD_RIGHT: case STICK + 3: menu_do(MENU_RIGHT); break;
        }
        return;
    }
    if (held[control])
        return;
    action = pad_action(control);
    if (action == OPEN_SETTINGS) {
        if (pressed)
            menu_toggle();
    } else if (action == DO_REWIND) {
        rewinding = SET(REWIND);
        rewinder = control;
        if (pressed && !rewinding)
            menu_say("Rewind is off: Settings, Save states");
    } else if (action == DO_RESTART) {
        if (pressed)
            extras_go(-1);
    } else if (action == DO_FAST) {
        fast = 1;
        faster = control;
    } else if (action == DO_SHOT) {
        shot_wanted |= pressed;
    } else if (action == DO_BACK) {
        if (pressed)
            extras_weapon_back();
        hold(control, button_code(WEAPON), 1);
    } else if (action == DO_SAVE || action == DO_LOAD) {
        if (pressed)
            wanted = action;
    } else if (action == FIRE + 1 && naming_now()) {
        hold(control, ENTER, 1);                /* space would be a letter */
    } else if (action)
        hold(control, button_code(action >= WAY ? action - WAY : action - 1), 1);
}

static void pad_axis(SDL_JoystickID which, int axis, int v)
{
    static SDL_JoystickID mover[SDL_CONTROLLER_AXIS_MAX];
    int x = SET(DEADZONE) * 32767 / 100, y = x + (32767 - x) / 5;   /* up and down take more */

    if (axis < 0 || axis >= SDL_CONTROLLER_AXIS_MAX)
        return;
    if (mover[axis] != which && abs(v) < 12000)
        return;                                 /* another gamepad's stick, lying there */
    mover[axis] = which;
    if (axis == SDL_CONTROLLER_AXIS_LEFTX) {
        pad_control(STICK + 2, v < -x);
        pad_control(STICK + 3, v > x);
    } else if (axis == SDL_CONTROLLER_AXIS_LEFTY) {
        pad_control(STICK, v < -y);
        pad_control(STICK + 1, v > y);
    } else if (axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT)
        pad_control(TRIGGERS, v > 12000);
    else if (axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT)
        pad_control(TRIGGERS + 1, v > 12000);
}

#ifdef __ANDROID__
#define TOUCH_FIRST 1
#else
#define TOUCH_FIRST 0
#endif
static int touching = TOUCH_FIRST;              /* a finger was the last to do something */
static SDL_Rect menu_place;         /* of the menu in the window */

static int touch_on(void) { return SET(TOUCH) == 1 || (SET(TOUCH) == 0 && touching); }

static void touch_event(const SDL_TouchFingerEvent *f, int down)
{
    int first = !touch_on(), w, h, x, y;

    touching = 1;
    if (menu_open && touch_moving) {
        SDL_GetRendererOutputSize(renderer, &w, &h);
        touch_move(f->fingerId, f->x, f->y, f->type, w, h);
        return;
    }
    if (SET(TOUCH) == 2)
        return;
    if (menu_open) {
        touch_let_go();
        if (f->type != SDL_FINGERDOWN || !menu_place.w || !menu_place.h)
            return;
        SDL_GetRendererOutputSize(renderer, &w, &h);
        x = (int)(f->x * (float)w - (float)menu_place.x) * MENU_W / menu_place.w;
        y = (int)(f->y * (float)h - (float)menu_place.y) * MENU_H_ / menu_place.h;
        menu_tap(x, y);
        if (!menu_open)
            settings_save();
    } else if (!first || !down)                 /* the first only brings them up */
        touch_finger(f->fingerId, f->x, f->y, down);
}

/* the mouse moves the buttons as a finger does */
static void mouse_event(const SDL_Event *e)
{
    int button = e->type != SDL_MOUSEMOTION, x = button ? e->button.x : e->motion.x, y = button ? e->button.y : e->motion.y;
    int w, h, out_w, out_h;

    if (!menu_open || !touch_moving || (button ? e->button.which : e->motion.which) == SDL_TOUCH_MOUSEID ||
        (button && e->button.button != SDL_BUTTON_LEFT))
        return;
    SDL_GetWindowSize(window, &w, &h);
    SDL_GetRendererOutputSize(renderer, &out_w, &out_h);
    if (w && h)
        touch_move(-1, (float)x / (float)w, (float)y / (float)h, e->type == SDL_MOUSEBUTTONDOWN ? SDL_FINGERDOWN :
                   button ? SDL_FINGERUP : SDL_FINGERMOTION, out_w, out_h);
}

/* the cursor is there while the buttons are moved, and they're kept after */
static void moving_ends(void)
{
    static int was;

    if (!menu_open)
        touch_moving = 0;
    if (touch_moving == was)
        return;
    was = touch_moving;
    SDL_ShowCursor(was || !SET(FULLSCREEN) ? SDL_ENABLE : SDL_DISABLE);
    if (!was)
        settings_save();
}

/* what the fingers hold now, each frame: they slide from one to the next */
static void touch_now(void)
{
    unsigned held_now = 0;
    int w, h, i;

    if (touch_on() && !menu_open) {
        SDL_GetRendererOutputSize(renderer, &w, &h);
        held_now = touch_held(w, h, SET(TOUCH_SIZE), machine_in_menu());
    }
    for (i = 0; i < TOUCH_MENU; i++)
        if ((held_now ^ touched) >> i & 1)
            hold(TOUCHED + i, i == TOUCH_FIRE && naming_now() ? ENTER : button_code(i), held_now >> i & 1);
    i = (held_now & ~touched) >> TOUCH_MENU & 1;
    touched = held_now;
    if (i) {
        touch_let_go();
        touched = 0;
        menu_toggle();
    }
}

/* ---------------------------------------------------------------- picture */

/* Where the picture goes in a window of w x h, and how much there is of it on each side of the
 * game's 320 pixels: what fits the window's shape, with widescreen on */
static SDL_Rect place(int w, int h, int *side)
{
    SDL_Rect to = { 0, 0, w, h };
    int x, y, most = SET(WIDESCREEN) ? WIDE_SIDE : 0;

    if (SET(ASPECT) == AS_INTEGER && w >= 320 && h >= 200) {
        /* every pixel the same whole size, with a shape as near to 4:3 as that allows */
        y = h / 200;
        x = (y * 12 + 5) / 10;
        x = x > w / 320 ? w / 320 : x;
        while (y > 1 && y > (x * 3 + 1) / 2)    /* a narrow window */
            y--;
        *side = (w / x - 320) / 2;
        *side = *side > most ? most : *side;
        to.w = (320 + 2 * *side) * x;
        to.h = 200 * y;
    } else {
        *side = h ? (240 * w / h - 320) / 2 : 0;
        *side = *side < 0 ? 0 : *side > most ? most : *side;
        if (SET(ASPECT) != AS_STRETCH) {        /* 4:3, as on the monitors it was made for */
            int all = 320 + 2 * *side;
            to.w = h * all / 240 < w ? h * all / 240 : w;
            to.h = to.w * 240 / all;
        }
    }
    to.x = (w - to.w) / 2;
    to.y = (h - to.h) / 2;
    return to;
}

/* the settings menu over the game, at a whole size so its letters are even */
static void draw_menu(int w, int h)
{
    static uint32_t pixels[MENU_W * MENU_H_];
    int size = w / MENU_W < h / MENU_H_ ? w / MENU_W : h / MENU_H_;
    SDL_Rect to;

    if (!over) {
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
        over = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                 MENU_W, MENU_H_);
        if (!over)
            return;
        SDL_SetTextureBlendMode(over, SDL_BLENDMODE_BLEND);
    }
    menu_draw(pixels);
    SDL_UpdateTexture(over, 0, pixels, MENU_W * 4);
    to.w = size ? MENU_W * size : w;            /* smaller than the menu: squeezed in */
    to.h = size ? MENU_H_ * size : h;
    to.x = (w - to.w) / 2;
    to.y = (h - to.h) / 2;
    SDL_RenderCopy(renderer, over, 0, &to);
    menu_place = to;
}

/* The colours of the look chosen, and the brightness */
static uint32_t looked(const uint8_t *dac, int k)
{
    /* how much colour is left, and of red, green and blue; cinematic also has deeper darks */
    static const struct { double colour, part[3], deep; } looks[] = {
        { 1, { 1, 1, 1 }, 0 }, { 1.35, { 1, 1, 1 }, 0.15 }, { 1.05, { 1.06, 1, 0.84 }, 0 },
        { 1, { 0.88, 0.98, 1.08 }, 0 }, { 0.85, { 1.05, 1, 0.93 }, 0.45 }, { 0.55, { 1, 1, 1 }, 0 },
        { 0, { 1, 1, 1 }, 0 },
    };
    double grey = (dac[0] * 0.299 + dac[1] * 0.587 + dac[2] * 0.114) / 63, v;
    uint32_t all = 0xFF;
    int i;

    if (!k && SET(BRIGHTNESS) == 100)
        return 0xFF000000u | (uint32_t)(dac[0] * 255 / 63) << 16 | dac[1] * 255 / 63 << 8 | dac[2] * 255 / 63;
    for (i = 0; i < 3; i++) {
        v = (grey + (dac[i] / 63.0 - grey) * looks[k].colour) * looks[k].part[i];
        v = v < 0 ? 0 : v > 1 ? 1 : v;
        v += (v * v * (3 - 2 * v) - v) * looks[k].deep;
        v = v * SET(BRIGHTNESS) / 100;
        all = all << 8 | (uint32_t)((v > 1 ? 1 : v) * 255 + 0.5);
    }
    return all;
}

/* the colours' look: "by stage" has one for each, and none on the other screens */
static int look(void)
{
    static const uint8_t each[13] = { 4, 3, 3, 2, 2, 1, 4, 1, 1, 4, 4, 5, 4 };     /* as in the settings' words */
    uint32_t stage = mem32(0x29F1F4);

    return SET(LOOK) <= 6 ? SET(LOOK) : stage < 13 && !machine_in_menu() ? each[stage] : 0;
}

/* The drawing that the stages' pictures need beyond the game's own, and who notes where things are */
static void wide_set(void)
{
    wide_smooth = SET(MOTION);
    wide_hud = SET(HUD);
    wide_art = SET(ART) || SET(SAVE_ART);
    wide_on(SET(WIDESCREEN) ? SET(WIDESCREEN) : wide_smooth || wide_hud || wide_art ? WIDE_BRIGHT : WIDE_OFF);
    vga_shown = wide_smooth ? 0 : visual_note;
    wide_finished = wide_smooth ? visual_note : 0;
}

/* the player's own art, or files of the game's, or neither */
static void card_set(void)
{
    midi_use(MIDI_OFF);
    device_open(SET(CARD) == MIDI_DEVICE ? SET(DEVICE) : 0);
    midi_use(SET(CARD));
    midi_level(SET(VOLUME) * SET(MUSIC) / 100);
    music_midi();
}

/* a MIDI device plays by itself: it's told when the game waits, and when a file of the player's plays */
static void device_mind(void)
{
    static int waited, covered;
    int waits = menu_open || rewinding || (away && SET(AWAY)), covers = track_on();

    if (SET(CARD) != MIDI_DEVICE)
        return;
    if (device_gone()) {
        note("the MIDI device is gone");
        card_set();                             /* another in its place, or the Sound Blaster */
        menu_say("The MIDI device is gone");
    }
    if (covers != covered)
        midi_level(covers ? 0 : SET(VOLUME) * SET(MUSIC) / 100);
    covered = covers;
    if (waits != waited) {
        midi_wait(waits);
        if (!waits)
            music_midi();
    }
    waited = waits;
}

/* Runs the game, unheard, until it has made a new picture (1/35 s): after a change to how it's drawn, or
 * a jump in time, what's kept of the last one isn't enough. */
static int another;

static void another_picture(void)
{
    static int16_t unheard[2048][2];
    uint32_t pictures = vga_pictures;
    int i;

    another = 0;
    for (i = 0; i < 150 && vga_pictures - pictures < 3 && !machine_in_menu() && !(wide_ready() && visual_ready()); i++)
        machine_run(now + IPS / 1000);
    while (i && sound_take(unheard[0], 2048) > 0)
        ;
}

static void art_set(void)
{
    pack_on = SET(ART);
    pack_dump = SET(SAVE_ART);
    wide_forget();
    pack_look();
    wide_set();
}

static void fill(uint32_t *to, int w, int x, int y, int wide, int high, uint32_t colour)
{
    int i;

    for (; high--; y++)
        for (i = 0; i < wide; i++)
            to[y * w + x + i] = colour;
}

/* the small energy bars: X's, his weapon's below, and the boss's on the right */
static void small_bars(uint32_t *to, int w, int k)
{
    int i;

    for (i = 0; i < WIDE_BARS; i++) {
        const struct wide_bar *b = &wide_bars[i];
        int right = b->x > 160, own = b->x < 12, most = b->most, units, x, y = right || own ? 6 : 12;
        if (most < 1 || most > 64)
            continue;
        units = b->units < 0 ? 0 : b->units > most ? most : b->units;
        x = right ? w - 6 - most * 2 : 6;
        fill(to, w * k, (x - 1) * k, (y - 1) * k, (most * 2 + 2) * k, 5 * k, 0xFF101018u);
        fill(to, w * k, (x + (right ? (most - units) * 2 : 0)) * k, y * k, units * 2 * k, 3 * k,
             right ? 0xFFF05048u : !own ? 0xFF58B8F8u : units * 4 <= most ? 0xFFF07038u : 0xFFF8D858u);
    }
}

/* The picture as `shown` and before the effects as `was`, `k` times as large with the player's own art */
static const uint32_t *with_art(const uint32_t *was, const uint32_t *shown, int side, int left, int right, const int active[2],
                                const uint32_t *colour, int k)
{
    static uint32_t *large;
    static int size;
    int w = 320 + 2 * side, x, y, i, j, part = SET(WIDESCREEN) == WIDE_BRIGHT ? 256 : 141;

    if (size < w * 200 * k * k) {
        free(large);
        large = malloc((size_t)(size = w * 200 * k * k) * 4);
    }
    if (!large) {
        size = 0;
        return 0;
    }
    wide_large(large, side, k, colour, 0);
    for (y = 0; y < 200 * k; y++)               /* the sides, as in draw */
        for (x = 0; x < w; x++) {
            uint32_t *to = large + (y * w + x) * k;
            int none = x < left || x >= w - right, dim = x < side - active[0] || x >= side + 320 + active[1];
            for (i = 0; (none || dim) && i < k; i++)
                to[i] = none ? 0xFF000000u : 0xFF000000u | ((to[i] & 0xFF00FF) * (uint32_t)part >> 8 & 0xFF00FF) |
                                             ((to[i] & 0xFF00) * (uint32_t)part >> 8 & 0xFF00);
        }
    wide_large(large, side, k, colour, 1);
    for (y = 0; y < 200; y++)                   /* the effects, as they changed each pixel */
        for (x = 0; x < w; x++) {
            uint32_t a = was[y * w + x], b = shown[y * w + x];
            if (a != b)
                for (j = 0; j < k; j++)
                    for (i = 0; i < k; i++) {
                        uint32_t *to = large + ((y * k + j) * w + x) * k + i;
                        *to = pack_tint(*to, a, b);
                    }
        }
    visual_move(large, w * k, 200 * k, k);
    return large;
}

/* the game's pictures and ours, over the last half second */
static void rate(void)
{
    static uint32_t since, pictures, ours;
    static char rates[30];
    uint32_t t = SDL_GetTicks();
    int time = SET(SHOW_TIME) ? extras_time() : -1;

    ours++;
    if (t - since >= 500) {
        snprintf(rates, sizeof rates, "Game %d  Screen %d",
                 (int)((vga_pictures - pictures) * 1000.0 / (t - since) + 0.5), (int)(ours * 1000.0 / (t - since) + 0.5));
        since = t;
        pictures = vga_pictures;
        ours = 0;
    }
    menu_corner[0] = 0;
    if (time >= 0) {
        char spent[20], best[20];
        times_text(time ? time : 1, spent, sizeof spent);
        times_text(times_best(extras_stage()), best, sizeof best);
        snprintf(menu_corner, sizeof menu_corner, "%s%s%s%s", spent, best[0] == '-' ? "" : " / ", best[0] == '-' ? "" : best,
                 SET(SHOW_FPS) ? "  " : "");
    }
    if (SET(SHOW_FPS))
        snprintf(menu_corner + strlen(menu_corner), sizeof menu_corner - strlen(menu_corner), "%s", rates);
}

static void to_file(void *f, void *data, int size) { fwrite(data, 1, (size_t)size, (FILE *)f); }

/* what's in the window, as a PNG in the folder `screenshots` */
static void screenshot(int w, int h)
{
    char path[1300], name[60], text[80];
    time_t t = time(0);
    uint8_t *pixels = malloc((size_t)w * (size_t)h * 3);
    int n, done = 0;
    FILE *f = 0;

    settings_beside("screenshots", path, sizeof path);
    make_folder(path);
    for (n = 1; n < 100; n++) {                 /* another in the same second */
        size_t at = strftime(name, sizeof name, "screenshots/mmxdos-%Y%m%d-%H%M%S", localtime(&t));
        snprintf(name + at, sizeof name - at, n > 1 ? "-%d.png" : ".png", n);
        settings_beside(name, path, sizeof path);
        if (!(f = fopen(path, "rb")))
            break;
        fclose(f);
        f = 0;
    }
    if (pixels && n < 100 && !SDL_RenderReadPixels(renderer, 0, SDL_PIXELFORMAT_RGB24, pixels, w * 3) && (f = fopen(path, "wb"))) {
        done = stbi_write_png_to_func(to_file, f, w, h, 3, pixels, w * 3);
        if (fclose(f))
            done = 0;
    }
    free(pixels);
    snprintf(text, sizeof text, done ? "Saved %s" : "The screenshot can't be written", name + 12);
    menu_say(text);
}

/* a stage has been cleared: its time, when the times are shown */
static void cleared(void)
{
    char text[60], spent[20];
    int stage, time = extras_cleared(&stage), best;

    if (!time || !SET(SHOW_TIME))
        return;
    if (time < 0) {
        menu_say("With cheats: the time isn't kept");
        return;
    }
    best = times_new(stage, time);
    times_text(time, spent, sizeof spent);
    snprintf(text, sizeof text, "%s: %s%s", stage_name(stage), spent, best ? " - your best" : "");
    menu_say(text);
}

/* the seconds since the last picture that the game has run, for the effects */
static float moving(void)
{
    static uint32_t last;
    uint32_t t = SDL_GetTicks(), passed = t - last;

    last = t;
    return menu_open || (away && SET(AWAY)) ? 0 : (float)(passed > 100 ? 100 : passed) / 1000 * (float)speed() / 100;
}

static void draw(void)
{
    static uint8_t index[WIDE_W * 200], bright[WIDE_W * 200];
    static uint32_t picture[WIDE_W * 200], before[WIDE_W * 200];
    const uint32_t *large = 0;
    uint32_t colour[256], dim[256];
    int w, h, i, x, y, side, left, right, all, active[2], how = look(), shown;
    float seconds = moving(), strong;
    SDL_Rect to;

    for (i = 0; i < 256; i++)
        colour[i] = looked(vga_dac + i * 3, how);
    visual_calm(colour, menu_open ? 0.05f : seconds);  /* the game waits, but a new look or brightness is to be seen */
    for (i = 0; i < 256; i++) {
        int r, g, b, part = SET(WIDESCREEN) == WIDE_BRIGHT ? 100 : 55;
        r = colour[i] >> 16 & 0xFF;
        g = colour[i] >> 8 & 0xFF;
        b = colour[i] & 0xFF;
        dim[i] = 0xFF000000u | (uint32_t)(r * part / 100) << 16 | (g * part / 100) << 8 | b * part / 100;
    }
    SDL_GetRendererOutputSize(renderer, &w, &h);
    to = place(w, h, &side);
    all = 320 + 2 * side;
    shown = wide_indexes(index, side, &left, &right, active, bright);
    for (y = 0; y < 200; y++)
        for (x = 0; x < all; x++) {
            i = y * all + x;
            picture[i] = bright[i] ? colour[index[i]] : x < left || x >= all - right ? 0xFF000000u
                         : (x < side - active[0] || x >= side + 320 + active[1] ? dim : colour)[index[i]];
        }
    visual_part = wide_part;
    if (SET(ART))
        memcpy(before, picture, sizeof before);
    visual_draw(picture, all, side, !machine_in_menu(), seconds);
    if (shown >= 2 && SET(ART) && pack_files())
        large = with_art(before, picture, side, left, right, active, colour, pack_large());
    if (!large)
        visual_move(picture, all, 200, 1);
    if (shown == 2 && SET(HUD) == WIDE_HUD_SMALL)
        small_bars(large ? (uint32_t *)large : picture, all, large ? pack_large() : 1);
    if ((strong = visual_rumble()) > 0 && pad)
        SDL_GameControllerRumble(pad, (uint16_t)(strong * 65535), (uint16_t)(strong * 40000), (uint32_t)(100 + strong * 220));
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    filter_draw(renderer, picture, all, 200, SET(FILTER), SET(UPSCALE), large, pack_large(), to, SET(ASPECT) == AS_INTEGER);
    if (touch_on() && !menu_open)
        touch_draw(renderer, w, h, SET(TOUCH_SIZE), SET(TOUCH_SHOWN), machine_in_menu(), touched);
    if (menu_open && touch_moving)
        touch_move_draw(renderer, w, h);
    rate();
    if (menu_open || menu_saying() || menu_corner[0])
        draw_menu(w, h);
    if (shot_wanted) {
        shot_wanted = 0;
        screenshot(w, h);
    }
    SDL_RenderPresent(renderer);
}

/* the window's width at a size of 1: 4:3, or 16:9 */
static int window_width(void)
{
    return SET(WIDESCREEN) ? 426 : 320;
}

static void full_screen(int on)
{
    SDL_SetWindowFullscreen(window, on ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
    SDL_ShowCursor(on ? SDL_DISABLE : SDL_ENABLE);
}

/* the largest window size that fits the display */
static int fitting(int scale)
{
    SDL_Rect room;
    int on = SDL_GetWindowDisplayIndex(window);

    if (SDL_GetDisplayUsableBounds(on < 0 ? 0 : on, &room) == 0)
        while (scale > 1 && (window_width() * scale > room.w || 240 * scale > room.h))
            scale--;
    return scale;
}

static void screen_rate(void)
{
#ifdef __ANDROID__
    static const int hz[] = { 0, 60, 90, 120, 1000 };
    phone_rate(hz[SET(SCREEN_RATE)]);
#endif
}

/* waits so that there aren't more pictures a second than the setting says; a screen with that many does it itself */
static void hold_rate(uint64_t second)
{
    static const int most[] = { 0, 60, 90, 120, 0 };
    static uint64_t next;
    static uint32_t looked;
    static int screen;
    int hz = most[SET(SCREEN_RATE)];
    uint32_t t = SDL_GetTicks();
    uint64_t at;
    SDL_DisplayMode mode;

    if (!hz)
        return;
    if (!looked || t - looked > 1000) {
        looked = t | 1;
        screen = SDL_GetWindowDisplayMode(window, &mode) ? 0 : mode.refresh_rate;
    }
    at = SDL_GetPerformanceCounter();
    if (screen && screen <= hz + 3) {
        next = at;
        return;
    }
    next += second / (uint64_t)hz;
    if (next > at && next - at <= second / 10)
        SDL_Delay((uint32_t)((next - at) * 1000 / second));
    else if (next + second / 20 < at || next > at)
        next = at;
}

void setting_changed(int i)
{
    int w, h;

    switch (i) {
    case FULLSCREEN:
        full_screen(SET(i));
        break;
    case SCREEN_RATE:
        screen_rate();
        break;
    case REWIND:
        if (!SET(i))
            rewind_forget();
        break;
    case WIDESCREEN:
        wide_set();
        another = 1;
        /* fall through */
    case SCALE:
        if (i == SCALE && fitting(SET(i)) != SET(i))
            settings_change(i, fitting(SET(i)));
        if (!SET(FULLSCREEN)) {
            SDL_GetWindowSize(window, &w, &h);
            if (i == WIDESCREEN && 240 * w / (h ? h : 1) == window_width())
                break;                          /* dimmed to bright */
            SDL_SetWindowSize(window, window_width() * fitting(SET(SCALE)), 240 * fitting(SET(SCALE)));
            SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        }
        break;
    case ART: case SAVE_ART:
        art_set();
        another = 1;
        break;
    case MOTION: case HUD:
        wide_set();
        another = 1;
        break;
    case LEVEL_X: case LEVEL_OTHERS: case LEVEL_BLASTS: case CHANNELS: case STEREO: case VARIETY: case REVERB: case BASS: case DUCK:
        rich[i - LEVEL_X] = SET(i);
        if (!rich_on())
            rich_silence();
        if (i <= LEVEL_BLASTS || i >= REVERB)
            tone = SOUND_RATE / 10;
        sound_tone_x = i == LEVEL_X;
        break;
    case SHAKE: case RUMBLE: case FLASH: case SPARKS: case MUZZLE: case BLASTS: case LIGHT: case BLOOM:
    case SHADOWS: case BARS: case CALM_FLASHES: case CALM_MOTION:
        visual[i - SHAKE] = SET(i);
        another = 1;
        break;
    case CARD: case DEVICE:
        card_set();
        break;
    case OWN_MUSIC:
        sound_own_music(SET(i));
        break;
    case EFFECTS: case VOLUME:
        tone = SOUND_RATE / 10;
        sound_tone_x = 0;
        /* fall through */
    case MUSIC:
        sound_level[i - VOLUME] = SET(i);
        midi_level(SET(VOLUME) * SET(MUSIC) / 100);
        break;
    case SPEED:
        stretch_forget();
        break;
    default:
        if (i >= SKIP_INTRO && i < SKIP_INTRO + EXTRAS) {
            extra[i - SKIP_INTRO] = SET(i);
            extras_changed();
        }
    }
}

/* ---------------------------------------------------------------- sound */

const char *card_text(void)
{
    static char text[80];

    if (!SET(CARD))
        return "General MIDI needs a .sf2 file: see README";
    if (SET(CARD) == MIDI_DEVICE) {
        snprintf(text, sizeof text, midi_on() ? "To %.36s" : device_name()[0] ? "Can't open %.30s" : "There's no MIDI device %.0s%d",
                 device_name(), SET(DEVICE));
        return text;
    }
    snprintf(text, sizeof text, "%s%.36s", midi_on() ? "With " : "No .sf2 file found: see README", midi_name());
    return text;
}

const char *own_music_text(void)
{
    static char text[80];

    if (!SET(OWN_MUSIC))
        return "Files in a folder named music: see README";
    snprintf(text, sizeof text, "%s%s", track_on() ? "Playing " : "No file for this song: see README",
             track_on() ? track_name() : "");
    return text;
}

const char *art_text(int saving)
{
    static char text[80];

    if (saving && SET(SAVE_ART))
        snprintf(text, sizeof text, "%d saved, in a folder named art", pack_dumped());
    else if (!saving && SET(ART))
        snprintf(text, sizeof text, pack_files() ? "%d files, up to %dx as large" : "No files in a folder named pack", pack_files(), pack_large());
    else
        return saving ? "As you play: PNG files, to paint over" : "PNG files in a folder named pack: see README";
    return text;
}

static int sound_lost;              /* the device is gone, or has stopped: another is to be opened */

static int open_sound(void)
{
    SDL_AudioSpec want = { 0 };

    if (audio)
        SDL_CloseAudioDevice(audio);
    want.freq = SOUND_RATE;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 512;
    audio = SDL_OpenAudioDevice(0, 0, &want, 0, 0);
    if (audio)
        SDL_PauseAudioDevice(audio, 0);
    return audio != 0;
}

/* Changing the screen's mode or the headphones can take the sound device away: tries every second until there's one */
static void sound_back(void)
{
    static uint32_t tried, moved, was, called;
    uint32_t t = SDL_GetTicks(), queued = audio ? SDL_GetQueuedAudioSize(audio) : 0;

    if (queued != was || !queued || t - called > 500)       /* or the program itself stood still */
        moved = t;
    called = t;
    was = queued;
    if (audio && t - moved > 1000 && !sound_lost) {
        note("the sound device has stopped");
        sound_lost = 1;
    }
    if (!sound_lost || t - tried < 1000)
        return;
    tried = moved = t;
    if (open_sound()) {
        sound_lost = 0;
        note("sound again");
    }
}

static void queue(const int16_t *out, int n)
{
    uint32_t queued = SDL_GetQueuedAudioSize(audio) / 4;

    if (!audio || queued > SOUND_RATE / 8)
        return;                                 /* far behind (a debugger, a sleep): drop it */
    if (!queued) {                              /* starting, or run dry: 25 ms in hand first */
        static const int16_t silence[SOUND_RATE / 40][2];
        SDL_QueueAudio(audio, silence, sizeof silence);
    }
    SDL_QueueAudio(audio, out, (uint32_t)n * 4);
}

static void play(void)
{
    static int16_t out[2048][2], longer[STRETCH_ROOM][2];
    static int before;
    int n, k;

    sound_back();
    if (before != speed())
        stretch_forget();
    before = speed();

    while ((n = sound_take(out[0], 2048)) > 0)
        if (speed() == 100)
            queue(out[0], n);
        else if ((k = stretch(out, n, speed(), longer)))
            queue(longer[0], k);
    if (menu_sound_page() && audio) {
        n = SOUND_RATE / 20 - (int)(SDL_GetQueuedAudioSize(audio) / 4);
        if (n > 0) {
            sound_preview(out[0], n > 2048 ? 2048 : n, &tone);
            queue(out[0], n > 2048 ? 2048 : n);
        }
    } else
        tone = 0;
}

/* ---------------------------------------------------------------- the log */

const char *version(void) { return "Version " VERSION; }

/* What's needed to know why something went wrong, and nothing of whose it is: no folders */
static const char *log_text(void)
{
    static char text[20000];
    char value[100];
    SDL_version sdl;
    SDL_RendererInfo r;
    SDL_DisplayMode mode;
    int w = 0, h = 0, i, n = 0;

#define ADD(...) do { n += snprintf(text + n, sizeof text - (size_t)n, __VA_ARGS__); if (n >= (int)sizeof text) n = (int)sizeof text - 1; } while (0)
    SDL_GetVersion(&sdl);
    ADD("mmxdos %s, %s %d-bit%s\n", VERSION, SDL_GetPlatform(), (int)sizeof(void *) * 8, use_c ? "" : ", --original");
    ADD("SDL %d.%d.%d, %d processors\n", sdl.major, sdl.minor, sdl.patch, SDL_GetCPUCount());
    if (window) {
        SDL_GetWindowSize(window, &w, &h);
        ADD("Window %d x %d", w, h);
        if (!SDL_GetWindowDisplayMode(window, &mode))
            ADD(", screen %d x %d at %d Hz", mode.w, mode.h, mode.refresh_rate);
        ADD("\n");
    }
    if (renderer && !SDL_GetRendererInfo(renderer, &r))
        ADD("Drawn by %s%s\n", r.name, r.flags & SDL_RENDERER_PRESENTVSYNC ? "" : ", without vsync");
    ADD("Sound %s%s\n", audio ? SDL_GetCurrentAudioDriver() : "none", sound_music() ? "" : ", no SAMPLE.OPL");
    ADD("Gamepad %s\n", pad ? SDL_GameControllerName(pad) : "none");
    ADD("%.1f seconds in, stage %d%s\n", (double)now / IPS, extras_stage(), machine_in_menu() ? ", in a menu" : "");
    if (cpu_stopped)
        ADD("Stopped: %s\n", cpu_why);
    for (i = 0; i < SETTINGS; i++)
        if (SET(i) != settings[i].usual) {
            settings_text(i, SET(i), value, sizeof value);
            ADD("%s = %s\n", settings[i].name, value);
        }
    ADD("%s", log_notes());
#undef ADD
    return text;
}

static int log_write(void)
{
    char path[1300];
    FILE *f;

    settings_beside("mmxdos-log.txt", path, sizeof path);
    f = fopen(path, "w");
    if (!f)
        return 0;
    fputs(log_text(), f);
    return !fclose(f);
}

void log_share(void)
{
#ifdef __ANDROID__
    if (!phone_share(log_text()))
        menu_say("The log can't be shared");
#else
    int copied = !SDL_SetClipboardText(log_text()), kept = log_write();

    menu_say(copied && kept ? "Copied. In mmxdos-log.txt too" : copied ? "Copied: paste it where it's asked for" :
             kept ? "It's in mmxdos-log.txt" : "The log can't be written");
#endif
}

/* ---------------------------------------------------------------- start */

static int failed(const char *what)
{
    note("%s", what);
    log_write();
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Mega Man X", what, window);
    SDL_Quit();
    return 1;
}

/* Finds the game: the folder given, gamefiles/ beside the program or here, or those themselves */
static const char *find_game(const char *given, char *folder, size_t size)
{
    char *base = SDL_GetBasePath(), path[1200];
    const char *places[] = { base ? base : "", "gamefiles", ".", "" };
    static const char *in[] = { "gamefiles", "", "../gamefiles" };
    const char *error = "MMXRUN.EXE isn't there";
    int i, k;

    for (i = 0; i < 3; i++)
        for (k = 0; k < (i ? 1 : 3); k++) {
            if (given)
                snprintf(folder, size, "%s", given);
            else
                snprintf(folder, size, "%s%s", places[i], i ? "" : in[k]);
            snprintf(path, sizeof path, "%s/MMXRUN.EXE", folder);
            error = exe_load(path);
            if (!error || given || strstr(error, "version")) {
                SDL_free(base);
                return error;
            }
        }
    SDL_free(base);
    return error;
}

static const char help[] =
    "mmxdos [--game FOLDER] [--original] [--script FILE] [--mute] [--SETTING VALUE ...]\n"
    "  --game FOLDER   where your Mega Man X (DOS) is; else gamefiles/ beside the program\n"
    "  --original      every routine from MMXRUN.EXE, none of the ones that are C\n"
    "  --script FILE   play an input script (tests/)\n"
    "  --mute          no sound\n"
    "  --stage STAGE   a new game, straight in a stage: 0 to 12, highway, chillpenguin... sigma.4\n"
    "  --load SLOT     go on from a save state: 1 to 9\n"
    "Settings, for this run only (F12 in the game changes them for good):\n";

static void print_help(void)
{
    char usual[100], values[200];
    int i, k;

    fputs(help, stderr);
    for (i = 0; i < SETTINGS; i++) {
        const struct setting *s = &settings[i];
        if (i >= KEY_FIRE)
            snprintf(values, sizeof values, "a key's name");
        else if (i >= PLACE_FIRE && i <= PLACE_MENU)
            snprintf(values, sizeof values, "X,Y,SIZE");
        else if (s->words)
            for (k = 0, values[0] = 0; k <= s->high; k++)
                snprintf(values + strlen(values), sizeof values - strlen(values), "%s%s",
                         k ? ", " : "", s->words[k]);
        else
            snprintf(values, sizeof values, "%d to %d", s->low, s->high);
        settings_text(i, s->usual, usual, sizeof usual);
        fprintf(stderr, "  --%-12s  %s: %s (%s)\n", s->name, s->label, values, usual);
    }
}

/* a stage by its name or number; -1: there's none */
static int stage_named(const char *s)
{
    int stage = stage_find(s);

    if (stage < 0 && *s && strlen(s) <= 2 && !s[strspn(s, "0123456789")] && atoi(s) <= 12)
        stage = atoi(s);
    return stage;
}

/* The command line. -1: go on; else the program's exit code */
static int read_arguments(int argc, char **argv, const char **given)
{
    int i, k, bad;

    for (i = 1; i < argc; i++) {
        const char *a = argv[i], *value = i + 1 < argc ? argv[i + 1] : 0;
        if (!strcmp(a, "--original")) use_c = 0;
        else if (!strcmp(a, "--mute")) mute = 1;
        else if (!strcmp(a, "--game") && value) *given = argv[++i];
        else if (!strcmp(a, "--stage") && value) {
            if ((begin_stage = stage_named(argv[++i])) < 0) {
                fprintf(stderr, "mmxdos: there's no stage \"%s\" (0 to 12, highway, launchoctopus, chillpenguin... sigma.4)\n", value);
                return 2;
            }
        } else if (!strcmp(a, "--load") && value) {
            if (value[0] < '1' || value[0] > '9' || value[1]) {
                fprintf(stderr, "mmxdos: --load takes a slot, 1 to 9\n");
                return 2;
            }
            SET(SLOT) = load_slot = value[0] - '0';
            i++;
        } else if (!strcmp(a, "--script") && value) {
            real_time = 0;                      /* the same game every time */
            if ((bad = script_load(argv[++i]))) {
                fprintf(stderr, bad < 0 ? "no %s\n" : "%s: line %d is wrong\n", argv[i], bad);
                return 2;
            }
        } else if (!strncmp(a, "--", 2) && (k = settings_find(a + 2)) >= 0) {
            if (settings[k].words && settings[k].high == 1 && (!value || !strncmp(value, "--", 2)))
                SET(k) = 1;                     /* --fullscreen, alone */
            else if (value && settings_read(k, value))
                i++;
            else {
                fprintf(stderr, "mmxdos: %s can't be \"%s\" (--help lists the values)\n", a,
                        value ? value : "");
                return 2;
            }
        } else {
            print_help();
            return strcmp(a, "--help") ? 1 : 0;
        }
    }
    return -1;
}

static int open_window(void)
{
    window = SDL_CreateWindow("Mega Man X", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              window_width() * SET(SCALE), 240 * SET(SCALE),
                              SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window)
        return 0;
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
    if (!renderer)
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer)
        return 0;
    if (fitting(SET(SCALE)) != SET(SCALE)) {
        SET(SCALE) = fitting(SET(SCALE));
        SDL_SetWindowSize(window, window_width() * SET(SCALE), 240 * SET(SCALE));
        SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
    if (SET(FULLSCREEN))
        full_screen(1);
    screen_rate();
    return 1;
}

/* the folders of the player's own files: beside the settings, or in the game's */
static void own_folders(void)
{
    char beside[1400], own_art[1400], path[1200];

    settings_beside("music", beside, sizeof beside);
    tracks_folders(beside, game_path("music", path, sizeof path));
    midi_folders(beside, game_path("music", path, sizeof path));
    settings_beside("pack", beside, sizeof beside);
    settings_beside("art", own_art, sizeof own_art);
    pack_folders(beside, game_path("pack", path, sizeof path), own_art);
}

static void key_down(const SDL_KeyboardEvent *e)
{
    int k = e->keysym.scancode;

    touching = 0;
    if (k == SDL_SCANCODE_AC_BACK) {
        if (e->repeat)
            return;
        if (menu_open)
            menu_do(MENU_BACK);
        else
            menu_toggle();
        touching = 1;                           /* Android's Back */
        return;
    }
    if (k == SDL_SCANCODE_F11 || (k == SDL_SCANCODE_RETURN && (e->keysym.mod & KMOD_ALT))) {
        if (!e->repeat) {
            settings_change(FULLSCREEN, !SET(FULLSCREEN));
            setting_changed(FULLSCREEN);
            if (!menu_open)
                settings_save();
        }
    } else if (k == SDL_SCANCODE_F12) {
        if (!e->repeat)
            menu_toggle();
    } else if (menu_open)
        menu_keyboard(k, e->repeat);
    else if (!e->repeat && !state_key(k, 1))
        game_key(k, 1);
}

/* All that are plugged in can be played with */
static void pad_gone(SDL_JoystickID which)
{
    SDL_GameController *gone = SDL_GameControllerFromInstanceID(which);
    int i;

    if (!gone)
        return;
    SDL_GameControllerClose(gone);
    memset(pad_on, 0, sizeof pad_on);
    rewinding = fast = 0;
    let_go();
    if (pad != gone)
        return;
    pad = 0;
    for (i = 0; i < SDL_NumJoysticks() && !pad; i++)
        pad = SDL_GameControllerFromInstanceID(SDL_JoystickGetDeviceInstanceID(i));
}

static void event(const SDL_Event *e)
{
    SDL_GameController *from;

    switch (e->type) {
    case SDL_QUIT:
        running = 0;
        break;
    case SDL_FINGERDOWN: case SDL_FINGERMOTION: case SDL_FINGERUP:
        touch_event(&e->tfinger, e->type != SDL_FINGERUP);
        break;
    case SDL_MOUSEBUTTONDOWN: case SDL_MOUSEBUTTONUP: case SDL_MOUSEMOTION:
        mouse_event(e);
        break;
    case SDL_KEYDOWN:
        key_down(&e->key);
        break;
    case SDL_KEYUP:
        state_key(e->key.keysym.scancode, 0);
        game_key(e->key.keysym.scancode, 0);
        break;
    case SDL_APP_WILLENTERBACKGROUND:   /* Android may end it there */
        settings_save();
        let_go();
        leave_off();
        due = due > now ? due : now;
        break;
    case SDL_WINDOWEVENT:
        if (e->window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            let_go();
            rewinding = fast = 0;
            away = 1;
        } else if (e->window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {
            away = 0;
            if (SET(CARD) == MIDI_DEVICE && !midi_on())
                card_set();                     /* it may have been switched on meanwhile */
        }
        break;
    case SDL_AUDIODEVICEREMOVED:
        if (audio && !e->adevice.iscapture && e->adevice.which == audio && !sound_lost) {
            note("the sound device is gone");
            sound_lost = 1;
        }
        break;
    case SDL_AUDIODEVICEADDED:
        if (!audio && !mute && !e->adevice.iscapture)
            sound_lost = 1;                     /* there was none before */
        break;
    case SDL_CONTROLLERDEVICEADDED:
        if ((from = SDL_GameControllerOpen(e->cdevice.which)) && !pad)
            pad = from;
        break;
    case SDL_CONTROLLERDEVICEREMOVED:
        pad_gone(e->cdevice.which);
        break;
    case SDL_CONTROLLERBUTTONDOWN:
        if ((from = SDL_GameControllerFromInstanceID(e->cbutton.which)))
            pad = from;                         /* the one played with is the one that shakes */
        /* fall through */
    case SDL_CONTROLLERBUTTONUP:
        touching = 0;
        pad_control(PAD + e->cbutton.button, e->type == SDL_CONTROLLERBUTTONDOWN);
        break;
    case SDL_CONTROLLERAXISMOTION:
        pad_axis(e->caxis.which, e->caxis.axis, e->caxis.value);
        break;
    case SDL_RENDER_TARGETS_RESET:
    case SDL_RENDER_DEVICE_RESET:
        filter_reset();
        touch_draw(0, 0, 0, 0, 0, 0, 0);
        if (over)
            SDL_DestroyTexture(over);
        over = 0;
        break;
    }
}

/* The game goes on (or back) by the time that has passed */
static void step(uint64_t passed, uint64_t at, uint64_t second)
{
    static uint64_t back_to;

    if (rewinding) {                    /* as fast back as it went forward */
        due = due > passed * IPS / second ? due - passed * IPS / second : 0;
        if (back_to > due) {
            while (rewind_back() && now > due)
                ;
            back_to = now;              /* the picture is of a moment later */
            keys_again();
            another_picture();
            if (back_to > due)          /* no further */
                due = back_to;
        }
    } else {
        device_time(due, at, (double)IPS * speed() / 100);
        due += passed * IPS / second;
        machine_run(due);
        back_to = now;
    }
    if (SET(REWIND) && !rewinding)
        rewind_keep();
    cleared();
}

static void frame(void)
{
    static uint64_t last;
    uint64_t at, passed, second = SDL_GetPerformanceFrequency();

    moving_ends();
    touch_now();
    at = SDL_GetPerformanceCounter();
    passed = last ? at - last : 0;
    last = at;
    if (passed > second / 15)               /* after a stall, don't race to catch up */
        passed = second / 15;
    if (menu_quit)
        running = 0;
    passed = passed * (uint64_t)speed() / 100;
    device_mind();
    if (!menu_open && !(away && SET(AWAY)))         /* the game waits while the settings are open */
        step(passed, at, second);
    if (wanted) {
        state_now();
        due = now;
    }
    if (another) {
        another_picture();
        due = due > now ? due : now;
    }
    play();
    if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED) {
        SDL_Delay(8);                           /* nobody sees it */
        return;
    }
    draw();
    if (SDL_GetPerformanceCounter() - at < second / 500)
        SDL_Delay(2);                       /* no vsync (or a minimized window) */
    hold_rate(second);
}

int main(int argc, char **argv)
{
    const char *given = 0, *error;
    char folder[1024], message[1400];
    int i, code;
    SDL_Event e;

    use_c = 1;
    real_time = 1;
    M = calloc(1, MEM_SIZE);
    if (!M)
        return 1;
    settings_load();
    if ((code = read_arguments(argc, argv, &given)) >= 0)
        return code;
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SDL_SetHint(SDL_HINT_WINDOWS_NO_CLOSE_ON_ALT_F4, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) &&
        SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
        return failed(SDL_GetError());
    if ((error = find_game(given, folder, sizeof folder))) {
        snprintf(message, sizeof message, "%s.\n\nPut your own copy of Mega Man X for DOS in a "
                 "folder named gamefiles beside this program, or start it with --game FOLDER.",
                 error);
        return failed(message);
    }
    if (!open_window())
        return failed(SDL_GetError());
    if (!mute && !open_sound())
        note("no sound: %s", SDL_GetError());
    machine_start(folder);
    for (i = 0; i < 3; i++)
        sound_level[i] = SET(VOLUME + i);
    own_folders();
    sound_own_music(SET(OWN_MUSIC));
    card_set();
    for (i = 0; i < RICHES; i++)
        rich[i] = SET(LEVEL_X + i);
    for (i = 0; i < VISUALS; i++)
        visual[i] = SET(SHAKE + i);
    art_set();
    for (i = 0; i < EXTRAS; i++)
        extra[i] = SET(SKIP_INTRO + i);
    extras_start();
    times_load();
    if (audio && !sound_music())
        note("no music: SAMPLE.OPL isn't in the game's folder");
    carry_on();
    due = now;
    while (running && !cpu_stopped) {
        while (SDL_PollEvent(&e))
            event(&e);
        frame();
    }
    device_open(0);
    settings_save();
    leave_off();
    if (cpu_stopped && !strstr(cpu_why, "exited") && !strstr(cpu_why, "ended")) {
        snprintf(message, sizeof message, "The game stopped: %s", cpu_why);
        return failed(message);
    }
    SDL_Quit();
    return 0;
}
