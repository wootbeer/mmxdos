/* Sends the songs to a MIDI device. The game runs a picture's time at once, so its notes come in bunches:
 * each waits in a ring until its own time, a little later than the game's, and a thread sends it then. */
#include "device.h"
#include "machine.h"
#include "midi.h"
#include <SDL.h>
#include <stdio.h>
#include <string.h>

#define RING 4096
#define LATER 0.03                  /* seconds: about what the sound effects take to be heard */

static struct { uint64_t due; uint8_t bytes[3], size; } ring[RING];
static SDL_atomic_t in, out, stopping, gone;
static SDL_Thread *thread;
static char name[80];
static uint64_t game_at, real_at;
static double game_rate = 1;

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
static HMIDIOUT handle;

static int opened(int which)
{
    MIDIOUTCAPSA caps;

    if (which < 1 || which > (int)midiOutGetNumDevs() ||
        midiOutGetDevCapsA((UINT_PTR)(which - 1), &caps, sizeof caps) != MMSYSERR_NOERROR)
        return 0;
    snprintf(name, sizeof name, "%.40s", caps.szPname);
    return midiOutOpen(&handle, (UINT)(which - 1), 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR;
}

static int send_now(const uint8_t *b, int size)
{
    MMRESULT m = midiOutShortMsg(handle, (DWORD)b[0] | (DWORD)b[1] << 8 | (size > 2 ? (DWORD)b[2] << 16 : 0));

    return m == MMSYSERR_NOERROR || m == MIDIERR_NOTREADY || m == MIDIERR_BADOPENMODE;
}

static void closed(void)
{
    midiOutReset(handle);
    midiOutClose(handle);
    handle = 0;
}
#elif defined(__ANDROID__)
static int opened(int which) { (void)which; return 0; }
static int send_now(const uint8_t *b, int size) { (void)b; (void)size; return 1; }
static void closed(void) { }
#else
/* the kernel's own, then a port of ALSA's that other programs can be joined to */
#include <errno.h>
#include <fcntl.h>
#include <glob.h>
#include <unistd.h>
static int file = -1;
static void *port, *library;
static long (*port_write)(void *, const void *, size_t);
static int (*port_close)(void *);

static int opened(int which)
{
    glob_t found;
    int n = 0;

    if (which < 1)
        return 0;
    if (!glob("/dev/snd/midiC*D*", 0, 0, &found)) {
        n = (int)found.gl_pathc;
        if (which <= n) {
            snprintf(name, sizeof name, "%.60s", found.gl_pathv[which - 1]);
            file = open(found.gl_pathv[which - 1], O_WRONLY | O_NONBLOCK);
        }
        globfree(&found);
    }
    if (which == n + 1) {
        int (*port_open)(void **, void **, const char *, int);
        snprintf(name, sizeof name, "ALSA port (join it with aconnect)");
        if (!library)
            library = SDL_LoadObject("libasound.so.2");
        if (!library)
            return 0;
        *(void **)&port_open = SDL_LoadFunction(library, "snd_rawmidi_open");
        *(void **)&port_write = SDL_LoadFunction(library, "snd_rawmidi_write");
        *(void **)&port_close = SDL_LoadFunction(library, "snd_rawmidi_close");
        if (!port_open || !port_write || !port_close || port_open(0, &port, "virtual", 2) < 0)
            port = 0;
    }
    return file >= 0 || port;
}

static int send_now(const uint8_t *b, int size)
{
    if (port)
        return port_write(port, b, (size_t)size) != -ENODEV;
    return write(file, b, (size_t)size) >= 0 || errno == EAGAIN || errno == EINTR;     /* else it was pulled out */
}

static void closed(void)
{
    if (port)
        port_close(port);
    else if (file >= 0)
        close(file);
    port = 0;
    file = -1;
}
#endif

static int sender(void *none)
{
    (void)none;
    SDL_SetThreadPriority(SDL_THREAD_PRIORITY_HIGH);
    for (;;) {
        int o = SDL_AtomicGet(&out);
        if (o == SDL_AtomicGet(&in)) {
            if (SDL_AtomicGet(&stopping))
                return 0;
        } else if (SDL_AtomicGet(&stopping) || SDL_GetPerformanceCounter() >= ring[o].due) {
            if (!SDL_AtomicGet(&gone) && !send_now(ring[o].bytes, ring[o].size))
                SDL_AtomicSet(&gone, 1);
            SDL_AtomicSet(&out, (o + 1) % RING);
            continue;
        }
        SDL_Delay(1);
    }
}

void device_time(uint64_t game, uint64_t real, double rate)
{
    game_at = game;
    real_at = real;
    game_rate = rate > 1 ? rate : 1;
}

static void put(int status, int a, int b)
{
    static uint64_t last;
    double second = (double)SDL_GetPerformanceFrequency(), after = now > game_at ? (double)(now - game_at) / game_rate : 0;
    int i = SDL_AtomicGet(&in), next = (i + 1) % RING;

    if (!thread)
        return;
    while (next == SDL_AtomicGet(&out))
        SDL_Delay(1);
    ring[i].due = real_at + (uint64_t)(((after < 0.2 ? after : 0.2) + LATER) * second);
    if (ring[i].due < last && last - ring[i].due < (uint64_t)second)
        ring[i].due = last;                     /* never before the one it follows */
    last = ring[i].due;
    ring[i].bytes[0] = (uint8_t)status;
    ring[i].bytes[1] = (uint8_t)a;
    ring[i].bytes[2] = (uint8_t)b;
    ring[i].size = (status & 0xF0) == 0xC0 ? 2 : 3;
    SDL_AtomicSet(&in, next);
}

int device_open(int which)
{
    if (thread) {
        midi_quiet();
        SDL_AtomicSet(&stopping, 1);            /* what's left goes at once */
        SDL_WaitThread(thread, 0);
        thread = 0;
        closed();
    }
    midi_send = 0;
    name[0] = 0;
    SDL_AtomicSet(&stopping, 0);
    SDL_AtomicSet(&gone, 0);
    if (!which)
        return 0;
    if (!opened(which)) {
        closed();
        return 0;
    }
    thread = SDL_CreateThread(sender, "midi", 0);
    if (!thread) {
        closed();
        return 0;
    }
    midi_send = put;
    return 1;
}

int device_gone(void) { return thread && SDL_AtomicGet(&gone); }

const char *device_name(void) { return name; }
