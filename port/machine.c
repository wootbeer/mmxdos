/* The machine: runs the game's code, does the C library, DOS and sound library calls it makes,
 * and gives it its timer and keyboard interrupts.
 *
 * Time is the number of instructions run, IPS a second, so the same input always gives the same
 * game. It works as the test rig's (rig/run.py), step for step, and is checked against it. */
#include "machine.h"
#include "state.h"
#include <ctype.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILES 0x003F0000u           /* the FILE * values fopen gives the game */
#define MANY_FILES 16

#define MAIN 0x010010u

uint8_t *M;
uint64_t now, next_event = ~0ull;
event_fn *run_event;
int use_c, quiet, real_time;
static char folder[1024];
static FILE *files[MANY_FILES];
static uint32_t vectors[256], timer, timer_hz, key_port, main_ip;
static uint64_t next_tick;
uint8_t keys_down[0x200];

uint32_t arg(int n) { return mem32(cpu.r[ESP] + 4 + 4 * n); }
static const char *text(uint32_t a) { return a < MEM_SIZE ? (const char *)M + a : "?"; }

/* ---------------------------------------------------------------- files */

/* The path of a game file, whatever the case of its letters on the disk */
char *game_path(const char *name, char *out, size_t size)
{
    char part[64];

    snprintf(out, size, "%s", folder);
    while (*name) {
        size_t n = strcspn(name, "/\\"), len = strlen(out);
        DIR *dir;
        struct dirent *e;

        snprintf(part, sizeof part, "%.*s", (int)n, name);
        name += n;
        while (*name == '/' || *name == '\\')
            name++;
        if ((dir = opendir(out))) {
            while ((e = readdir(dir))) {
                const char *a = e->d_name, *b = part;
                while (*a && tolower((unsigned char)*a) == tolower((unsigned char)*b))
                    a++, b++;
                if (!*a && !*b) {
                    snprintf(part, sizeof part, "%.*s", (int)sizeof part - 1, e->d_name);
                    break;
                }
            }
            closedir(dir);
        }
        snprintf(out + len, size - len, "/%s", part);
    }
    return out;
}

static FILE *file(uint32_t handle)
{
    uint32_t i = (handle - FILES) / 0x40 - 1;
    return i < MANY_FILES ? files[i] : 0;
}

static uint32_t c_fopen(void)
{
    char path[1200], mode[8];
    const char *from = text(arg(1));
    size_t n = 0;
    int i;

    for (; *from && n < 5; from++)
        if (*from != 't' && *from != 'b')
            mode[n++] = *from;
    mode[n++] = 'b';
    mode[n] = 0;
    for (i = 0; i < MANY_FILES && files[i]; i++)
        ;
    if (i == MANY_FILES)
        return 0;
    files[i] = fopen(game_path(text(arg(0)), path, sizeof path), mode);
    return files[i] ? FILES + 0x40 * (i + 1) : 0;
}

static uint32_t c_fclose(void)
{
    FILE *f = file(arg(0));

    if (f) {
        fclose(f);
        files[(arg(0) - FILES) / 0x40 - 1] = 0;
    }
    return 0;
}

static int in_memory(uint32_t a, uint64_t n) { return a + n <= VGA; }

static uint32_t c_fread(void)
{
    uint64_t n = (uint64_t)arg(1) * arg(2);
    FILE *f = file(arg(3));

    if (!f || !arg(1))
        return 0;
    if (!in_memory(arg(0), n))
        n = arg(0) < VGA ? VGA - arg(0) : 0;
    return (uint32_t)(fread(M + arg(0), 1, n, f) / arg(1));
}

static uint32_t c_fwrite(void)
{
    uint64_t n = (uint64_t)arg(1) * arg(2);
    FILE *f = file(arg(3));

    if (!f || !arg(1) || !in_memory(arg(0), n))
        return 0;
    return (uint32_t)(fwrite(M + arg(0), 1, n, f) / arg(1));
}

static uint32_t c_fseek(void)
{
    FILE *f = file(arg(0));
    return f ? (uint32_t)fseek(f, (int32_t)arg(1), (int)arg(2)) : ~0u;
}
static uint32_t c_ftell(void)
{
    FILE *f = file(arg(0));
    return f ? (uint32_t)ftell(f) : ~0u;
}

/* ---------------------------------------------------------------- strings, memory */

static uint32_t c_strcat(void)
{
    size_t at = strlen(text(arg(0))), n = strlen(text(arg(1))) + 1;

    if (in_memory(arg(0), at + n))
        memmove(M + arg(0) + at, text(arg(1)), n);
    return arg(0);
}

static uint32_t c_memset(void)
{
    uint32_t to = arg(0), n = arg(2), i;

    if (in_memory(to, n))
        memset(M + to, (int)arg(1), n);
    else
        for (i = 0; i < n && to + i - VGA < 0x10000; i++)
            vga_write(to + i - VGA, arg(1) & 0xFF, 1);
    return to;
}

/* printf's formatting, its arguments on the game's stack from arg(n) on */
static size_t format(char *out, size_t size, const char *f, int n)
{
    size_t len = 0;

    while (*f && len + 1 < size) {
        char spec[24];
        size_t k = 0;
        if (*f != '%') {
            out[len++] = *f++;
            continue;
        }
        spec[k++] = *f++;
        while (*f && k < sizeof spec - 2 && strchr("-+ 0#.123456789", *f))
            spec[k++] = *f++;
        while (*f == 'l' || *f == 'h' || *f == 'L')
            f++;
        spec[k++] = *f;
        spec[k] = 0;
        if (!*f)
            break;
        switch (*f++) {
        case '%': out[len++] = '%'; continue;
        case 's': k = (size_t)snprintf(out + len, size - len, spec, text(arg(n++))); break;
        case 'c': case 'd': case 'i': case 'u': case 'x': case 'X': case 'o':
            k = (size_t)snprintf(out + len, size - len, spec, arg(n++)); break;
        default: k = 0; n++; break;
        }
        len += k < size - len ? k : size - len - 1;
    }
    out[len] = 0;
    return len;
}

static uint32_t c_sprintf(void)
{
    char s[1024];
    size_t n = format(s, sizeof s, text(arg(1)), 2);

    if (in_memory(arg(0), n + 1))
        memcpy(M + arg(0), s, n + 1);
    return (uint32_t)n;
}

static uint32_t c_printf(void)
{
    char s[1024];
    size_t n = format(s, sizeof s, text(arg(0)), 1);

    if (!quiet)
        printf("[game] %s", s);
    return (uint32_t)n;
}
static uint32_t c_puts(void)
{
    if (!quiet)
        printf("[game] %s\n", text(arg(0)));
    return 0;
}
static uint32_t c_exit(void) { cpu_stop("the game exited with %d", arg(0)); return 0; }

static uint32_t dos_getvect(void) { cpu.r[EDX] = 0; return vectors[arg(0) & 0xFF]; }
static uint32_t dos_setvect(void) { vectors[arg(0) & 0xFF] = arg(1); return 0; }
static uint32_t nothing(void) { return cpu.r[EAX]; }

static const struct { uint32_t address; uint32_t (*run)(void); } library[] = {
    { 0x072CEA, c_fopen }, { 0x072F4A, c_fclose }, { 0x072D99, c_fread }, { 0x0737C8, c_fwrite },
    { 0x0735C5, c_fseek }, { 0x073718, c_ftell }, { 0x073222, c_strcat }, { 0x072AE0, c_memset },
    { 0x0731C7, c_puts }, { 0x07374C, c_printf }, { 0x0739CE, c_sprintf }, { 0x072AA2, c_exit },
    { 0x07325B, dos_getvect }, { 0x072A6C, dos_setvect },
    { 0x07355C, nothing },          /* __restore_ds: segments are flat here */
};
static const struct { uint32_t address; const char *name; } ail[] = {
#include "ail.inc"
};

/* What each trapped address is: 1.. library, 0x100.. ail, 0x200.. a routine that is C */
static uint16_t *trapped;

static void trap(uint32_t address, uint16_t what)
{
    trapped[address - 0x10000] = what;
    M[address] = 0xCD;
    M[address + 1] = TRAP;
}

static uint32_t ail_call(const char *name)
{
    if (!strcmp(name, "AIL_register_timer")) {
        timer = arg(0);
        timer_hz = 0;
        return 1;
    }
    if (!strcmp(name, "AIL_set_timer_frequency"))
        timer_hz = arg(1);
    else if (!strcmp(name, "AIL_set_timer_period"))
        timer_hz = 1000000 / (arg(1) ? arg(1) : 1);
    return sound_call(name);
}

/* Checking: the original runs first, then the C from the same state, and everything they leave
 * is compared but the stack below the call. The game goes on from the original's result. The
 * C library and sound calls the C makes aren't made a second time. */
int check_c, in_check;
uint32_t c_checked[512], c_wrong[512], c_wrong_at[512];
static uint8_t before[VGA], wanted[VGA], first[4096][2];
static uint32_t check_calls[512];

static void untrap(uint32_t i, int off)
{
    uint8_t *at = M + c_address((int)i);
    at[0] = off ? first[i][0] : 0xCD;
    at[1] = off ? first[i][1] : TRAP;
}

static void checked_call(uint32_t i, const uint32_t *args)
{
    uint32_t esp = cpu.r[ESP], back = mem32(esp), n = ++check_calls[i], r = 0, a, k;
    int check = !in_check && (n <= 200 || n % 16 == 0), gives;
    int many = c_routines();
    struct cpu start = cpu;

    if (check)
        memcpy(before, M, VGA);
    for (k = 0; k < (uint32_t)many; k++)
        untrap(k, 1);
    cpu.ip = c_address((int)i);
    if (cpu_run(50000000, back) == RAN)
        cpu_stop("%#x didn't come back", c_address((int)i));
    if (check && !cpu_stopped) {
        struct cpu end = cpu;
        memcpy(wanted, M, VGA);
        memcpy(M + 0x10000, before + 0x10000, VGA - 0x10000);
        for (k = 0; k < (uint32_t)many; k++)
            untrap(k, 1);
        cpu = start;
        in_check = 1;
        gives = c_routine((int)i, args, esp, &r);
        in_check = 0;
        c_checked[i]++;
        for (a = 0x80000; a < VGA; a += 4)
            if (mem32(a) != *(uint32_t *)(wanted + a) && !(a >= esp - 0x2000 && a < esp))
                break;
        if (a >= VGA && gives && r != end.r[EAX])
            a = 1;
        if (a < VGA && !c_wrong[i]++)
            c_wrong_at[i] = a;
        memcpy(M + 0x10000, wanted + 0x10000, VGA - 0x10000);
        cpu = end;
    }
    for (k = 0; k < (uint32_t)many; k++)
        untrap(k, 0);
}

void interrupt_call(int n)
{
    uint32_t address = cpu.ip - 2, what, r;

    if (n == TRAP) {
        what = address - 0x10000 < code_size ? trapped[address - 0x10000] : 0;
        if (!what) {
            cpu_stop("a trap at %#x that isn't one", address);
            return;
        }
        if (what >= 0x200) {
            uint32_t args[8];
            int i;
            for (i = 0; i < 8; i++)
                args[i] = arg(i);
            if (check_c) {
                checked_call(what - 0x200, args);
                return;
            }
            if (c_routine(what - 0x200, args, cpu.r[ESP], &r))
                cpu.r[EAX] = r;
        } else if (in_check && what >= 0x100)
            cpu.r[EAX] = 0;
        else
            cpu.r[EAX] = what >= 0x100 ? ail_call(ail[what - 0x100].name) : library[what - 1].run();
        cpu.ip = mem32(cpu.r[ESP]);
        cpu.r[ESP] += 4;
        return;
    }
    if (n == 0x10 && (cpu.r[EAX] >> 8 & 0xFF) == 0)
        vga_set_mode(cpu.r[EAX] & 0xFF);
    else if (n == 0x21 && (cpu.r[EAX] >> 8 & 0xFF) == 0x4C)
        cpu_stop("the game exited (%d)", cpu.r[EAX] & 0xFF);
    else if (n == 0x1A && (cpu.r[EAX] >> 8 & 0xFF) == 0 && real_time) {     /* the time of day */
        time_t t = time(0);
        struct tm *d = localtime(&t);
        uint32_t ticks = (uint32_t)((d->tm_hour * 3600 + d->tm_min * 60 + d->tm_sec) * 18.2065);
        cpu.r[ECX] = (cpu.r[ECX] & 0xFFFF0000) | ticks >> 16;
        cpu.r[EDX] = (cpu.r[EDX] & 0xFFFF0000) | (ticks & 0xFFFF);
        cpu.r[EAX] &= 0xFFFFFF00;
    }
    cpu.cf = 0;                     /* the other DOS and DPMI calls: success */
}

uint32_t port_in(uint32_t port, int size)
{
    (void)size;
    return port == 0x60 ? key_port : vga_in(port);
}

void port_out(uint32_t port, uint32_t value, int size)
{
    if (size == 2) {
        vga_out(port, value & 0xFF);
        vga_out(port + 1, value >> 8);
    } else
        vga_out(port, value);
}

/* ---------------------------------------------------------------- running */

/* Runs a handler, as an interrupt would, and comes back: an IRQ's (popad, iretd) up to its iretd,
 * or a plain routine, with an argument or without */
void interrupt(uint32_t handler, int kind, uint32_t argument)
{
    struct cpu kept = cpu;
    uint32_t until = RETURN;

    if (kind == IRQ) {
        for (until = handler; !(M[until] == 0x61 && M[until + 1] == 0xCF); until++)
            if (until - handler > 0x400)
                return;
        until++;
    }
    cpu.r[ESP] -= 0x40;
    if (kind == WITH_ARGUMENT) {
        cpu.r[ESP] -= 4;
        set32(cpu.r[ESP], argument);
    }
    cpu.r[ESP] -= 4;
    set32(cpu.r[ESP], RETURN);
    cpu.ip = handler;
    if (cpu_run(5000000, until) == RAN)
        cpu_stop("an interrupt's handler (%#x) didn't come back", handler);
    cpu = kept;
}

/* The C calls a routine of the original: on the game's stack, below the C's own part of it */
uint32_t asm_call(uint32_t address, uint32_t n, const uint32_t *args)
{
    extern uint32_t rig_stack;
    struct cpu kept = cpu;
    uint32_t result, stack = rig_stack;

    cpu.r[ESP] = rig_stack;
    while (n) {
        cpu.r[ESP] -= 4;
        set32(cpu.r[ESP], args[--n]);
    }
    cpu.r[ESP] -= 4;
    set32(cpu.r[ESP], RETURN);
    cpu.ip = address;
    if (cpu_run(50000000, RETURN) == RAN)
        cpu_stop("%#x, called from the C, didn't come back", address);
    result = cpu.r[EAX];
    cpu = kept;
    rig_stack = stack;
    return result;
}

void machine_key(int scan, int extended, int down)
{
    keys_down[(extended ? 0x100 : 0) | (scan & 0xFF)] = (uint8_t)down;
    if (!vectors[9])
        return;
    if (extended) {
        key_port = 0xE0;
        interrupt(vectors[9], IRQ, 0);
    }
    key_port = scan | (down ? 0 : 0x80);
    interrupt(vectors[9], IRQ, 0);
}

int state_ready(void)
{
    int i;

    for (i = 0; i < MANY_FILES; i++)
        if (files[i])
            return 0;
    return !cpu_stopped;
}

/* between two runs: no routine that is C is under way */
void machine_state(state_part *part, int loading)
{
    int i;

    for (i = 0; loading && i < MANY_FILES; i++)
        if (files[i]) {
            fclose(files[i]);
            files[i] = 0;
        }
#define PART(x) part(&x, sizeof x)
    PART(cpu);
    PART(now);
    PART(vectors);
    PART(timer);
    PART(timer_hz);
    PART(next_tick);
    PART(key_port);
    PART(main_ip);
    PART(keys_down);
}

void machine_start(const char *game_folder)
{
    size_t i;

    snprintf(folder, sizeof folder, "%s", game_folder);
    M[RETURN] = 0xF4;
    trapped = calloc(code_size, sizeof *trapped);
    for (i = 0; i < sizeof library / sizeof *library; i++)
        trap(library[i].address, (uint16_t)(i + 1));
    for (i = 0; i < sizeof ail / sizeof *ail; i++)
        trap(ail[i].address, (uint16_t)(0x100 + i));
    c_start();
    if (use_c)
        for (i = 0; i < (size_t)c_routines(); i++) {
            memcpy(first[i], M + c_address((int)i), 2);
            trap(c_address((int)i), (uint16_t)(0x200 + i));
        }
    vga_start();
    cpu.r[ESP] = stack_top - 4;
    set32(cpu.r[ESP], RETURN);
    main_ip = MAIN;
}

void machine_run(uint64_t until)
{
    while (now < until && !cpu_stopped) {
        uint64_t stop = until, due, n;
        uint32_t period = 0;

        if (timer && timer_hz) {
            period = IPS / timer_hz;
            if (!next_tick)
                next_tick = now + period;
            if (next_tick < stop)
                stop = next_tick;
        }
        if (next_event < stop)
            stop = next_event;
        due = sound_due();
        if (due > now && due < stop)
            stop = due;
        n = stop > now ? stop - now : 1;
        cpu.ip = main_ip;
        if (cpu_run((uint32_t)n, RETURN) == REACHED)
            cpu_stop("the game ended");
        main_ip = cpu.ip;
        now += n;
        if (cpu_stopped)
            break;
        while (next_event <= now)
            run_event();
        sound_update();
        sound_callbacks();
        if (next_tick && now >= next_tick) {
            next_tick += period;
            interrupt(timer, PLAIN_CALL, 0);
        }
    }
}

/* Is one of the game's screens running? Its routine is then on the stack: a word that points into
 * it, just after a call. In game_loop only what it calls counts: its own unused locals still hold
 * the title's. */
int machine_in_menu(void)
{
    static const uint32_t screens[][2] = {
        { 0x134F0, 0x145D1 },           /* stage_select */
        { 0x1466B, 0x1507F },           /* status_screen */
        { 0x165EE, 0x16E56 },           /* maverick_intro */
        { 0x29215, 0x2C944 },           /* pictures, title, opening, options, ending, saves */
    };
    uint32_t at = cpu.ip, sp, top = 0x2B4960;       /* main's */
    int i;

    memcpy(&sp, M + 0x2B4954, 4);
    if (sp == 0x10443)                  /* main's call of game_loop */
        top = 0x2B4924;                 /* the end of game_loop's pushes */

    for (sp = cpu.r[ESP]; ; sp += 4) {
        for (i = 0; i < 4; i++)
            if (at >= screens[i][0] && at < screens[i][1] &&
                (at == cpu.ip || M[at - 5] == 0xE8 || M[at - 6] == 0xFF))
                return 1;
        if (sp < 0x80000 || sp >= top)
            return 0;
        memcpy(&at, M + sp, 4);
    }
}
