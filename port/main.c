/* mmxdos: Mega Man X (DOS) as a native program. The window, the sound device, the keyboard and
 * gamepads (SDL2); the game itself is machine.c's. */
#include "machine.h"
#include "script.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>

#define KEY_CODES 0x09292Bu         /* the game's keys as set in its options: fire, jump, dash,
                                       weapon, status, then up, down, left, right */
enum { FIRE, JUMP, DASH, WEAPON, STATUS, UP, DOWN, LEFT, RIGHT, BUTTONS };

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *screen, *big;
static SDL_AudioDeviceID audio;
static SDL_GameController *pad;
static int big_scale;
static uint8_t down[0x200];         /* scan codes held, + 0x100 for the extended ones */
static int pad_code[SDL_CONTROLLER_BUTTON_MAX + 4];     /* what each gamepad control holds */

static void key(int code, int on)
{
    if (!code || down[code] == on)
        return;
    down[code] = (uint8_t)on;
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

/* ---------------------------------------------------------------- gamepad */

/* the scan code of a game button, as the game's options have it */
static int button_code(int b)
{
    static const uint8_t usual[BUTTONS] = { 0x39, 0x38, 0x1D, 0x0F, 1, 0x48, 0x50, 0x4B, 0x4D };
    int c = M[KEY_CODES + b];

    if (!c)
        c = usual[b];
    return b >= UP ? 0x100 + c : c;
}

/* A gamepad control (a button, or a stick's direction after them) goes on or off. It lets go of
 * the key it pressed, whatever the options say by then. */
static void pad_control(int control, int button, int on)
{
    int other;

    if (on == (pad_code[control] != 0))
        return;
    if (on) {
        pad_code[control] = button_code(button);
        key(pad_code[control], 1);
        return;
    }
    button = pad_code[control];
    pad_code[control] = 0;
    for (other = 0; other < (int)(sizeof pad_code / sizeof *pad_code); other++)
        if (pad_code[other] == button)          /* still held by another control */
            return;
    key(button, 0);
}

static void pad_button(int b, int on)
{
    int menu = machine_in_menu(), to = -1;      /* fire is what picks in the menus */

    switch (b) {
    case SDL_CONTROLLER_BUTTON_A: to = menu ? FIRE : JUMP; break;
    case SDL_CONTROLLER_BUTTON_B: to = menu ? STATUS : FIRE; break;
    case SDL_CONTROLLER_BUTTON_X: to = FIRE; break;
    case SDL_CONTROLLER_BUTTON_Y: to = STATUS; break;
    case SDL_CONTROLLER_BUTTON_START: to = menu ? FIRE : STATUS; break;
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: to = WEAPON; break;
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: to = DASH; break;
    case SDL_CONTROLLER_BUTTON_DPAD_UP: to = UP; break;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: to = DOWN; break;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: to = LEFT; break;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: to = RIGHT; break;
    }
    if (to >= 0)
        pad_control(b, to, on);
}

static void pad_axis(int axis, int v)
{
    if (axis == SDL_CONTROLLER_AXIS_LEFTX) {
        pad_control(SDL_CONTROLLER_BUTTON_MAX, LEFT, v < -12000);
        pad_control(SDL_CONTROLLER_BUTTON_MAX + 1, RIGHT, v > 12000);
    } else if (axis == SDL_CONTROLLER_AXIS_LEFTY) {
        pad_control(SDL_CONTROLLER_BUTTON_MAX + 2, UP, v < -16000);
        pad_control(SDL_CONTROLLER_BUTTON_MAX + 3, DOWN, v > 16000);
    }
}

static void let_go(void)
{
    int i;

    memset(pad_code, 0, sizeof pad_code);
    for (i = 0; i < (int)sizeof down; i++)
        key(i, 0);
}

/* ---------------------------------------------------------------- picture */

static void draw(void)
{
    static uint8_t index[320 * 200];
    uint32_t colour[256];
    void *pixels;
    int w, h, i, y, pitch, scale;
    SDL_Rect to;

    for (i = 0; i < 256; i++)
        colour[i] = 0xFF000000u | (uint32_t)(vga_dac[i * 3] * 255 / 63) << 16 |
                    (vga_dac[i * 3 + 1] * 255 / 63) << 8 | vga_dac[i * 3 + 2] * 255 / 63;
    vga_indexes(index);
    if (SDL_LockTexture(screen, 0, &pixels, &pitch) == 0) {
        for (y = 0; y < 200; y++) {
            uint32_t *row = (uint32_t *)((char *)pixels + y * pitch);
            for (i = 0; i < 320; i++)
                row[i] = colour[index[y * 320 + i]];
        }
        SDL_UnlockTexture(screen);
    }
    /* 4:3, as on the monitors it was made for. The pixels are made big first and then fitted,
     * so they stay sharp and even at any window size */
    SDL_GetRendererOutputSize(renderer, &w, &h);
    to.w = h * 4 / 3 < w ? h * 4 / 3 : w;
    to.h = to.w * 3 / 4;
    to.x = (w - to.w) / 2;
    to.y = (h - to.h) / 2;
    scale = to.h / 200 + 1;
    scale = scale > 6 ? 6 : scale;
    if (scale != big_scale) {
        if (big)
            SDL_DestroyTexture(big);
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
        big = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET,
                                320 * scale, 200 * scale);
        big_scale = scale;
    }
    if (big && SDL_SetRenderTarget(renderer, big) == 0) {
        SDL_RenderCopy(renderer, screen, 0, 0);
        SDL_SetRenderTarget(renderer, 0);
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, big ? big : screen, 0, &to);
    SDL_RenderPresent(renderer);
}

static void full_screen(void)
{
    int on = SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN_DESKTOP;

    SDL_SetWindowFullscreen(window, on ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
    SDL_ShowCursor(on ? SDL_ENABLE : SDL_DISABLE);
}

/* ---------------------------------------------------------------- sound */

static void play(void)
{
    int16_t out[2048][2];
    uint32_t queued = SDL_GetQueuedAudioSize(audio) / 4;
    int n;

    while ((n = sound_take(out[0], 2048)) > 0) {
        if (!audio || queued > SOUND_RATE / 8)
            continue;                           /* far behind (a debugger, a sleep): drop it */
        if (!queued) {                          /* starting, or run dry: 25 ms in hand first */
            static const int16_t silence[SOUND_RATE / 40][2];
            SDL_QueueAudio(audio, silence, sizeof silence);
        }
        SDL_QueueAudio(audio, out, (uint32_t)n * 4);
        queued += (uint32_t)n;
    }
}

/* ---------------------------------------------------------------- start */

static int failed(const char *what)
{
    fprintf(stderr, "mmxdos: %s\n", what);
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
    "mmxdos [--game FOLDER] [--fullscreen] [--scale N] [--original] [--script FILE] [--mute]\n"
    "  --game FOLDER   where your Mega Man X (DOS) is; else gamefiles/ beside the program\n"
    "  --fullscreen    start full screen (F11 or Alt+Enter changes it)\n"
    "  --scale N       the window's size, 1 to 8 times 320x240 (3)\n"
    "  --original      every routine from MMXRUN.EXE, none of the ones that are C\n"
    "  --script FILE   play an input script (tests/)\n"
    "  --mute          no sound\n";

int main(int argc, char **argv)
{
    const char *given = 0, *error;
    char folder[1024], message[1400];
    int i, scale = 3, full = 0, mute = 0, running = 1, bad;
    uint64_t last, clock = 0;
    SDL_AudioSpec want = { 0 };

    use_c = 1;
    real_time = 1;
    M = calloc(1, MEM_SIZE);
    if (!M)
        return 1;
    for (i = 1; i < argc; i++) {
        const char *a = argv[i], *value = i + 1 < argc ? argv[i + 1] : 0;
        if (!strcmp(a, "--fullscreen")) full = 1;
        else if (!strcmp(a, "--original")) use_c = 0;
        else if (!strcmp(a, "--mute")) mute = 1;
        else if (!strcmp(a, "--game") && value) given = argv[++i];
        else if (!strcmp(a, "--scale") && value) scale = atoi(argv[++i]);
        else if (!strcmp(a, "--script") && value) {
            real_time = 0;                      /* the same game every time */
            if ((bad = script_load(argv[++i]))) {
                fprintf(stderr, bad < 0 ? "no %s\n" : "%s: line %d is wrong\n", argv[i], bad);
                return 2;
            }
        } else {
            fputs(help, stderr);
            return strcmp(a, "--help") != 0;
        }
    }
    scale = scale < 1 ? 1 : scale > 8 ? 8 : scale;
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
    window = SDL_CreateWindow("Mega Man X", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              320 * scale, 240 * scale,
                              SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window)
        return failed(SDL_GetError());
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
    if (!renderer)
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer)
        return failed(SDL_GetError());
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                               320, 200);
    if (!screen)
        return failed(SDL_GetError());
    if (full)
        full_screen();
    if (!mute) {
        want.freq = SOUND_RATE;
        want.format = AUDIO_S16SYS;
        want.channels = 2;
        want.samples = 512;
        audio = SDL_OpenAudioDevice(0, 0, &want, 0, 0);
        if (audio)
            SDL_PauseAudioDevice(audio, 0);
        else
            fprintf(stderr, "mmxdos: no sound: %s\n", SDL_GetError());
    }
    machine_start(folder);
    if (audio && !sound_music())
        fprintf(stderr, "mmxdos: no music: SAMPLE.OPL isn't in the game's folder\n");
    last = SDL_GetPerformanceCounter();
    while (running && !cpu_stopped) {
        uint64_t at, second = SDL_GetPerformanceFrequency(), passed;
        SDL_Event e;

        while (SDL_PollEvent(&e))
            switch (e.type) {
            case SDL_QUIT:
                running = 0;
                break;
            case SDL_KEYDOWN:
                if (e.key.repeat)
                    break;
                if (e.key.keysym.scancode == SDL_SCANCODE_F11 ||
                    (e.key.keysym.scancode == SDL_SCANCODE_RETURN && (e.key.keysym.mod & KMOD_ALT)))
                    full_screen();
                else
                    key(scan_code(e.key.keysym.scancode), 1);
                break;
            case SDL_KEYUP:
                key(scan_code(e.key.keysym.scancode), 0);
                break;
            case SDL_WINDOWEVENT:
                if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST)
                    let_go();
                break;
            case SDL_CONTROLLERDEVICEADDED:
                if (!pad)
                    pad = SDL_GameControllerOpen(e.cdevice.which);
                break;
            case SDL_CONTROLLERDEVICEREMOVED:
                if (pad && e.cdevice.which ==
                    SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pad))) {
                    SDL_GameControllerClose(pad);
                    pad = SDL_NumJoysticks() ? SDL_GameControllerOpen(0) : 0;
                    let_go();
                }
                break;
            case SDL_CONTROLLERBUTTONDOWN:
            case SDL_CONTROLLERBUTTONUP:
                pad_button(e.cbutton.button, e.type == SDL_CONTROLLERBUTTONDOWN);
                break;
            case SDL_CONTROLLERAXISMOTION:
                pad_axis(e.caxis.axis, e.caxis.value);
                break;
            case SDL_RENDER_TARGETS_RESET:
            case SDL_RENDER_DEVICE_RESET:
                big_scale = 0;
                break;
            }
        at = SDL_GetPerformanceCounter();
        passed = at - last;
        last = at;
        if (passed > second / 15)               /* after a stall, don't race to catch up */
            passed = second / 15;
        clock += passed * IPS / second;
        machine_run(clock);
        play();
        draw();
        if (SDL_GetPerformanceCounter() - at < second / 500)
            SDL_Delay(2);                       /* no vsync (or a minimized window) */
    }
    if (cpu_stopped && !strstr(cpu_why, "exited") && !strstr(cpu_why, "ended")) {
        snprintf(message, sizeof message, "The game stopped: %s", cpu_why);
        return failed(message);
    }
    SDL_Quit();
    return 0;
}
