/* The machine: runs the game's code, does the C library, DOS and sound library calls it makes,
 * and gives it its timer and keyboard interrupts.
 *
 * Time is the number of instructions run, IPS a second, so the same input always gives the same
 * game. It works as the test rig's (rig/run.py), step for step, and is checked against it. */
#include "machine.h"
#include "extras.h"
#include "waits.h"
#include "state.h"
#include <ctype.h>
#include <dirent.h>
#include <setjmp.h>
#include <signal.h>
#ifndef SIGTRAP
#define SIGTRAP 5
#endif
#ifndef _WIN32
#include <unistd.h>
#endif
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILES 0x003F0000u           /* the FILE * values fopen gives the game */
#define MANY_FILES 16

#define MAIN 0x010010u

uint8_t *M;
uint64_t now, next_event = ~0ull;
event_fn *run_event;
int use_c, use_waits = 1, quiet, real_time;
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

static char missing[64];                    /* the last file the game looked for in vain */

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
    if (!files[i])
        snprintf(missing, sizeof missing, "%s", text(arg(0)));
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

/* The game's keyboard interrupt hands Ctrl, Alt and Delete, when they aren't among its own keys, on to the BIOS's,
 * which comes back to what was interrupted. Here there's none, so that's the interrupt's end. */
static uint32_t irq_end;
static uint32_t c_chain_intr(void)
{
    cpu.r[ESP] -= 4;
    set32(cpu.r[ESP], irq_end);
    return cpu.r[EAX];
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
    /* without a file it needs the game puts its name, on a screen of text the port hasn't, waits and ends */
    if (*text(arg(0)) && strlen(text(arg(0))) <= strlen(missing) &&
        !strcmp(missing + strlen(missing) - strlen(text(arg(0))), text(arg(0))))
        cpu_stop("%s isn't in the game's folder. It needs all of your copy's files", missing);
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
    { 0x073A02, c_chain_intr },
    { 0x07325B, dos_getvect }, { 0x072A6C, dos_setvect },
    { 0x07355C, nothing },          /* __restore_ds: segments are flat here */
    /* install_check: that the game is in the folder its installer wrote in \CPXPC001.HPF. There's no such
       drive here, and exe_load knows the player's MMXRUN.EXE by its sum: any folder will do. */
    { 0x011BA9, nothing },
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

/* ---------------------------------------------------------------- routines that wait
 *
 * One is entered as any routine is, by the call of the game's code or of C. It makes its frame on the game's
 * stack and runs up to its first call or wait; what it calls comes back to WAITS_BACK, with ebp as it was,
 * as the game's code keeps it. So nothing of it is on our own stack between two instructions. */

static void waits_go(int i)
{
    cpu.r[ESP] = cpu.r[EBP] - 8 - c_frame(i);
    c_wait_run(i, cpu.r[ESP]);
}

static void waits_enter(int i)
{
    uint32_t top = cpu.r[ESP] - 4, size = c_frame(i) + 8;

    if (call_log)
        fprintf(call_log, "> %s\n", c_name(i));
    set32(top, cpu.r[EBP]);
    memset(M + top - size, 0, size);
    set32(top - 4, WAITS_MARK | c_address(i));
    cpu.r[EBP] = top;
    waits_go(i);
}

/* the routine a frame is of, or -1 */
static int waits_of(uint32_t mark)
{
    uint32_t at = (mark ^ WAITS_MARK) - 0x10000;

    return at < code_size && trapped[at] >= 0x200 && c_waits(trapped[at] - 0x200) ? trapped[at] - 0x200 : -1;
}

static void waits_resume(void)
{
    uint32_t top = cpu.r[EBP];
    int i = top >= 0x80000 && top < VGA ? waits_of(mem32(top - 4)) : -1;

    if (i < 0)
        cpu_stop("no routine to go on with at %#x", top);
    else
        waits_go(i);
}

void waits_call(uint32_t place, uint32_t address, uint32_t n, const uint32_t *args)
{
    set32(cpu.r[EBP] - 8, place);
    while (n)
        set32(cpu.r[ESP] -= 4, args[--n]);
    set32(cpu.r[ESP] -= 4, WAITS_BACK);
    cpu.ip = address;
}

void waits_rest(uint32_t place)
{
    set32(cpu.r[EBP] - 8, place);
    cpu.ip = WAITS_BACK;
    cpu_rest = 1;
}

void waits_return(uint32_t result)
{
    uint32_t top = cpu.r[EBP];

    cpu.r[EAX] = result;
    cpu.r[EBP] = mem32(top);
    cpu.ip = mem32(top + 4);
    cpu.r[ESP] = top + 8;
}

uint32_t machine_caller(void)
{
    uint32_t to = mem32(cpu.r[ESP]);

    return to == WAITS_BACK ? mem32(cpu.r[EBP] - 4) ^ WAITS_MARK : to;
}

/* Checking: the original runs first, then the C from the same state, and everything they leave
 * is compared but the stack below the call. The game goes on from the original's result. The
 * C library and sound calls the C makes aren't made a second time. */
int check_c, in_check;
uint32_t c_checked[1024], c_wrong[1024], c_wrong_at[1024];
static uint8_t first[4096][2];
static uint32_t check_calls[1024];

static void untrap(uint32_t i, int off)
{
    uint8_t *at = M + c_address((int)i);
    if (c_waits((int)i) && !use_waits)
        return;
    at[0] = off ? first[i][0] : 0xCD;
    at[1] = off ? first[i][1] : TRAP;
}

/* The sound library's answers to the original, given again to the C, which has no part in the sound:
 * what was asked and the answer. */
static struct { uint32_t what, eax; } answers[4096];
static uint32_t answered, answer_at, answers_wrong;
static int original_run, trying;

static uint32_t answer_again(uint32_t what)
{
    uint32_t k = answer_at++;
    if (k >= answered || k >= 4096 || answers[k].what != what) {
        answers_wrong = 1;
        return 0;
    }
    return answers[k].eax;
}

/* The stack below the call is the routine's own, and so are its arguments (above the way back). */
static uint32_t mem_differs(const uint8_t *wanted, uint32_t esp, uint32_t arguments)
{
    uint32_t a;
    for (a = 0x80000; a < VGA; a += 4)
        if (mem32(a) != *(const uint32_t *)(wanted + a) && !(a >= esp - 0x2000 && a < esp + 4 + arguments * 4))
            break;
    return a;
}

/* The routines the original calls on the way are checked as well, each with its own copies. */
static void checked_call(uint32_t i, const uint32_t *args)
{
    static uint8_t *copies[64][2];
    uint32_t esp = cpu.r[ESP], back = mem32(esp), n = ++check_calls[i], r = 0, a, k, from, own;
    int check = original_run < 64 && (n <= 40 || n % 64 == 0), gives;
    int many = c_routines();
    struct cpu start = cpu;
    uint8_t **copy = copies[original_run & 63];

    if (check) {
        if (!copy[0]) {
            copy[0] = malloc(VGA);
            copy[1] = malloc(VGA);
        }
        memcpy(copy[0], M, VGA);
    }
    untrap(i, 1);
    cpu.ip = c_address((int)i);
    if (!original_run++)
        answered = 0;
    from = answered;
    own = WAITS_BACK + 0x10 * (uint32_t)original_run;   /* not `back`, which others below it may come to */
    set32(esp, own);
    if (cpu_run(50000000, own) == RAN)
        cpu_stop("%#x didn't come back", c_address((int)i));
    set32(esp, back);
    if (!cpu_stopped)
        cpu.ip = back;
    original_run--;
    if (check && !cpu_stopped) {
        struct cpu end = cpu;
        answer_at = from;
        answers_wrong = 0;
        memcpy(copy[1], M, VGA);
        memcpy(M + 0x10000, copy[0] + 0x10000, VGA - 0x10000);
        for (k = 0; k < (uint32_t)many; k++)
            untrap(k, 1);
        cpu = start;
        in_check = 1;
        gives = c_routine((int)i, args, esp, &r);
        in_check = 0;
        c_checked[i]++;
        a = mem_differs(copy[1], esp, c_arguments((int)i));
        r ^= end.r[EAX];                        /* as much of it as is the result */
        if (a >= VGA && gives && (gives == 1 ? r : gives == 2 ? r & 0xFFFF : r & 0xFF))
            a = 1;
        if (a >= VGA && (answers_wrong || answer_at != answered))
            a = 2;                              /* other calls of the sound library */
        if (a < VGA && !c_wrong[i]++)
            c_wrong_at[i] = a;
        memcpy(M + 0x10000, copy[1] + 0x10000, VGA - 0x10000);
        cpu = end;
    }
    untrap(i, 0);
}

/* One routine from the game as try_start found it (and what's been set in M since): the original,
 * then the C. The sound library's answers are made up, and files aren't there. */
static uint8_t *try_from, *try_set, *try_want;
static int try_long;
static jmp_buf try_out;            /* from the C when it's gone wrong */
static struct cpu try_cpu;

static void try_wild(int n)
{
    if (!in_check) {                /* the test's own fault */
        signal(n, SIG_DFL);
        return;
    }
    try_long = n == SIGSEGV ? 0 : n == SIGILL || n == SIGTRAP ? 2 : 1;
#ifndef _WIN32
    sigset_t s;
    sigemptyset(&s);
    sigaddset(&s, n);
    sigprocmask(SIG_UNBLOCK, &s, 0);
#endif
    longjmp(try_out, 1);
}

void try_start(void)
{
    int k;
    signal(SIGSEGV, try_wild);
    signal(SIGILL, try_wild);           /* built with BOUNDS: see CMakeLists.txt */
#ifndef _WIN32
    signal(SIGTRAP, try_wild);
    signal(SIGALRM, try_wild);
#endif
    for (k = 0; k < c_routines(); k++)
        untrap((uint32_t)k, 1);
    try_from = malloc(VGA);
    try_set = malloc(VGA);
    try_want = malloc(VGA);
    memcpy(try_from, M, VGA);
    try_cpu = cpu;
    trying = 1;
}


/* go_on: memory is left as the original left it, for the next */
uint32_t try_call(int i, const uint32_t *args, int go_on)
{
    uint32_t n = c_arguments(i), esp = (try_cpu.r[ESP] & ~3u) - 0x400, k, r = 0, a = 0, back = 0xFE04;
    int gives;
    const char *volatile broke = 0;

    memcpy(try_set, M, VGA);
    for (k = 0; k < n; k++)
        memcpy(M + esp + 4 + k * 4, &args[k], 4);
    memcpy(M + esp, &back, 4);
    cpu = try_cpu;
    cpu.r[ESP] = esp;
    cpu.ip = c_address(i);
    answered = 0;
    original_run = 1;
    cpu_past = 0;
    if (cpu_run(3000000, back) != RAN && !cpu_stopped && !cpu_past && answered <= 4096) {
        struct cpu end = cpu;
        memcpy(try_want, M, VGA);
        memcpy(M, try_set, VGA);
        cpu = try_cpu;
        cpu.r[ESP] = esp;
        original_run = 0;
        in_check = 1;
        answer_at = answers_wrong = 0;
        if (setjmp(try_out)) {
#ifndef _WIN32
            alarm(0);
#endif
            in_check = 0;
            broke = cpu_stopped ? cpu_why : try_long == 2 ? "past the end of an array" : try_long ? "no end" : "a wild address";
            cpu_stopped = 0;
            a = 4;
            goto broken;
        }
#ifndef _WIN32
        alarm(1);
#endif
        gives = c_routine((uint32_t)i, args, esp, &r);
#ifndef _WIN32
        alarm(0);
#endif
        in_check = 0;
        a = mem_differs(try_want, esp, n);
        if (getenv("DUMP") && a < VGA) { int q, m = 0; for (q = 0; q < (int)VGA && m < 12; q += 2) if (*(uint16_t*)(M+q) != *(uint16_t*)(try_want+q) && !(q > (int)esp - 0x2000 && q < (int)esp+40)) printf("   %x: was %x want %x got %x\n", q, *(uint16_t*)(try_set+q), *(uint16_t*)(try_want+q), *(uint16_t*)(M+q)), m++; }
        r ^= end.r[EAX];
        if (a < VGA)
            ;
        else if (gives && (gives == 1 ? r : gives == 2 ? r & 0xFFFF : r & 0xFF))
            a = 2;
        else if (answers_wrong || answer_at != answered)
            a = 3;
        else
            a = 1;
        if (a == 0x2AFE84 && mem32(a) < 0x10000 && *(uint32_t *)(try_want + a) < 0x10000)
            a = 1;          /* player_climb off any ladder sets no frame: what's in ebx then, keys */
    }
broken:
    if (a > 1) {                    /* does the original itself read what's never been set? With another stack, then: */
        uint32_t was = answered;
        memcpy(M, try_set, VGA);
        memset(M + esp - 0x1000, 0x5A, 0x1000);
        cpu = try_cpu;
        cpu.r[ESP] = esp;
        cpu.ip = c_address(i);
        answered = 0;
        original_run = 1;
        if (cpu_run(3000000, back) == RAN || cpu_stopped || answered != was || mem_differs(try_want, esp, n) < VGA)
            a = 0;
        else if (broke)
            printf("  %s: %s\n", c_name(i), broke);
    }
    original_run = 0;
    cpu_stopped = 0;
    memcpy(M, go_on && a == 1 ? try_want : try_from, VGA);
    return a;
}

/* The calls of the game's code, and of the C that waits: the same with either */
FILE *call_log;
static int in_interrupt;

static void log_call(uint32_t what)
{
    uint32_t i, many = what >= 0x200 ? c_arguments((int)what - 0x200) : what >= 0x100 ? 2 : 1;

    if (what >= 0x200)
        fputs(c_name((int)what - 0x200), call_log);
    else
        fprintf(call_log, "%s %X", what >= 0x100 ? ail[what - 0x100].name : "library", what);
    for (i = 0; i < many; i++)
        fprintf(call_log, " %X", arg((int)i));
    fputc('\n', call_log);
}

void interrupt_call(int n)
{
    uint32_t address = cpu.ip - 2, what, r;

    if (n == TRAP) {
        if (address == WAITS_BACK) {
            waits_resume();
            return;
        }
        what = address - 0x10000 < code_size ? trapped[address - 0x10000] : 0;
        if (!what) {
            cpu_stop("a trap at %#x that isn't one", address);
            return;
        }
        if (call_log && !in_interrupt && !(what >= 0x200 && c_waits((int)what - 0x200)))
            log_call(what);
        if (what >= 0x200) {
            uint32_t args[8];
            int i;
            if (c_waits((int)what - 0x200)) {
                waits_enter((int)what - 0x200);
                return;
            }
            for (i = 0; i < 8; i++)
                args[i] = arg(i);
            if (check_c) {
                checked_call(what - 0x200, args);
                return;
            }
            if (c_routine(what - 0x200, args, cpu.r[ESP], &r))
                cpu.r[EAX] = r;
        } else if (in_check && what >= 0x100)
            cpu.r[EAX] = answer_again(what);
        else if (trying && what < 0x100 && library[what - 1].run != c_memset && library[what - 1].run != c_strcat
                 && library[what - 1].run != c_sprintf && library[what - 1].run != nothing) {
            cpu_stop("a file, or the like");
            return;
        } else {
            cpu.r[EAX] = trying && what >= 0x100 ? ((cpu.r[ESP] / 4 + answered) & 3) : what >= 0x100 ? ail_call(ail[what - 0x100].name) : library[what - 1].run();
            if (original_run && what >= 0x100 && answered++ < 4096) {
                answers[answered - 1].what = what;
                answers[answered - 1].eax = cpu.r[EAX];
            }
        }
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
    } else if (n == 0x1A && call_log)           /* the same in both runs; else what's left, as in the rig */
        cpu.r[ECX] = cpu.r[EDX] = 0;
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
        irq_end = until;
    }
    cpu.r[ESP] -= 0x40;
    if (kind == WITH_ARGUMENT) {
        cpu.r[ESP] -= 4;
        set32(cpu.r[ESP], argument);
    }
    cpu.r[ESP] -= 4;
    set32(cpu.r[ESP], RETURN);
    cpu.ip = handler;
    in_interrupt++;
    if (cpu_run(5000000, until) == RAN)
        cpu_stop("an interrupt's handler (%#x) didn't come back", handler);
    in_interrupt--;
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
    if (cpu_stopped && trying && in_check)
        longjmp(try_out, 1);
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
    /* A new object can be drawn before it has a frame (Storm Eagle's wind): from address 0. There a PC has
       its interrupt vectors, as places far off the screen; zeros would be a sprite of no width, drawn on and on. */
    for (i = 0; i < 0x400; i += 4)
        set32((uint32_t)i, 0xF000FF53);
    M[RETURN] = 0xF4;
    M[WAITS_BACK] = 0xCD;
    M[WAITS_BACK + 1] = TRAP;
    trapped = calloc(code_size, sizeof *trapped);
    for (i = 0; i < sizeof library / sizeof *library; i++)
        trap(library[i].address, (uint16_t)(i + 1));
    for (i = 0; i < sizeof ail / sizeof *ail; i++)
        trap(ail[i].address, (uint16_t)(0x100 + i));
    c_start();
    if (use_c)
        for (i = 0; i < (size_t)c_routines(); i++) {
            if (c_waits((int)i) && !use_waits)
                continue;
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
            extras_timer(1);
            interrupt(timer, PLAIN_CALL, 0);
            extras_timer(0);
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
    int i, within = at == WAITS_BACK;       /* a routine that is C's frame, up to its mark */

    memcpy(&sp, M + 0x2B4954, 4);
    if (sp == 0x10443)                  /* main's call of game_loop */
        top = 0x2B4924;                 /* the end of game_loop's pushes */

    for (sp = cpu.r[ESP]; ; sp += 4) {
        uint32_t in = 0;
        if (within) {
            if ((i = waits_of(at)) >= 0) {
                in = c_address(i);
                within = 0;
            }
        } else if (at == WAITS_BACK)
            within = 1;
        for (i = 0; i < 4; i++)
            if (in >= screens[i][0] && in < screens[i][1])
                return 1;
            else if (!in && !within && at >= screens[i][0] && at < screens[i][1] &&
                (at == cpu.ip || M[at - 5] == 0xE8 || M[at - 6] == 0xFF))
                return 1;
        if (sp < 0x80000 || sp >= top)
            return 0;
        memcpy(&at, M + sp, 4);
    }
}
