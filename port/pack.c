/* Replacement art. The dump writes each sprite's frame and each block of the stages it sees as a PNG,
 * named by its pixels, with the colours it had in colours.txt. Painted over, at the same size or 2, 3 or 4
 * times as large, they're drawn in the game's place. The game changes its colours all the time: it fades,
 * a hurt enemy flashes, X takes his weapon's. The painted colours change as the original's do. */
#include "machine.h"
#include "pack.h"
#include "decoders/stb_image.h"
#include "decoders/stb_image_write.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define make_folder(p) _mkdir(p)
#else
#define make_folder(p) mkdir(p, 0755)
#endif

#define PALETTE 0x1D80E8u           /* the colours as they are when it's not dimmed, 0 to 63 */
#define PATH 1200

int pack_on, pack_dump;

static char folder[2][PATH], dump_folder[PATH];

static struct file { uint64_t name; char *path; struct file *next; } *files[4096];
static struct colours { uint64_t name; uint32_t lit[256]; int from; struct colours *next; } *colours[4096];
static struct art *arts[4096];
static struct seen { uint64_t name; int black; struct seen *next; } *written[4096];
static int file_count, written_count, art_count, large = 1, dump_looked;

static void *need(size_t n) { return calloc(1, n); }

/* ---------------------------------------------------------------- the files */

static int name_read(const char *s, uint64_t *name)     /* 16 digits, then no more of them */
{
    int i;

    for (*name = 0, i = 0; i < 16; i++) {
        int c = s[i] | 0x20, d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
        if (d < 0)
            return 0;
        *name = *name << 4 | (unsigned)d;
    }
    return 1;
}

static struct seen *note_written(uint64_t name)
{
    struct seen *s = need(sizeof *s);

    if (!s)
        return 0;
    s->name = name;
    s->next = written[name & 4095];
    written[name & 4095] = s;
    return s;
}

static struct seen *was_written(uint64_t name)
{
    struct seen *s;

    for (s = written[name & 4095]; s; s = s->next)
        if (s->name == name)
            return s;
    return 0;
}

static struct colours *colours_of(uint64_t name)
{
    struct colours *c;

    for (c = colours[name & 4095]; c; c = c->next)
        if (c->name == name)
            return c;
    return 0;
}

/* a line: the name, then number=RRGGBB for each colour */
static void read_colours(const char *path)
{
    static char line[8192];
    FILE *f = fopen(path, "r");
    uint64_t name;
    static int count;

    count++;
    while (f && fgets(line, sizeof line, f)) {
        struct colours *c;
        char *s = line + 16;
        if (!name_read(line, &name) || ((c = colours_of(name)) && c->from != count))
            continue;                           /* the first file's goes before, but in that the last line */
        if (!c) {
            if (!(c = need(sizeof *c)))
                continue;
            c->name = name;
            c->from = count;
            c->next = colours[name & 4095];
            colours[name & 4095] = c;
        }
        while (*s) {
            char *end;
            long i = strtol(s, &end, 10);
            if (end == s || *end != '=' || i < 0 || i > 255)
                break;
            c->lit[i] = 0xFF000000u | (uint32_t)strtoul(end + 1, &s, 16);
        }
    }
    if (f)
        fclose(f);
}

/* `dumped`: only what's there already is noted */
static void look(const char *path, int depth, int dumped)
{
    DIR *d = path[0] ? opendir(path) : 0;
    struct dirent *e;

    while (d && (e = readdir(d))) {
        char below[PATH];
        size_t n = strlen(e->d_name);
        uint64_t name;
        struct stat what;
        if (e->d_name[0] == '.' || (size_t)snprintf(below, sizeof below, "%s/%s", path, e->d_name) >= sizeof below ||
            stat(below, &what))
            continue;
        if (S_ISDIR(what.st_mode)) {
            if (depth < 5)
                look(below, depth + 1, dumped);
        } else if (!strcmp(e->d_name, "colours.txt"))
            read_colours(below);
        else if (n == 20 && name_read(e->d_name, &name) && (!strcmp(e->d_name + 16, ".png") || !strcmp(e->d_name + 16, ".PNG"))) {
            struct file *f;
            if (dumped) {
                if (!was_written(name))
                    note_written(name);
                continue;
            }
            for (f = files[name & 4095]; f && f->name != name; f = f->next)
                ;
            if (f || !(f = need(sizeof *f)))    /* the first folder's goes before */
                continue;
            f->name = name;
            if (!(f->path = need(strlen(below) + 1))) {
                free(f);
                continue;
            }
            strcpy(f->path, below);
            f->next = files[name & 4095];
            files[name & 4095] = f;
            file_count++;
        }
    }
    if (d)
        closedir(d);
}

static void forget_art(void)
{
    int i;

    for (i = 0; i < 4096; i++)
        while (arts[i]) {
            struct art *a = arts[i];
            arts[i] = a->next;
            free(a->pixels);
            free(a->under);
            stbi_image_free(a->paint);
            free(a);
        }
    art_count = 0;
}

void pack_folders(const char *first, const char *second, const char *dump)
{
    snprintf(folder[0], PATH, "%s", first);
    snprintf(folder[1], PATH, "%s", second);
    snprintf(dump_folder, PATH, "%s", dump);
}

void pack_look(void)
{
    int i;

    for (i = 0; i < 4096; i++)
        while (files[i]) {
            struct file *f = files[i];
            files[i] = f->next;
            free(f->path);
            free(f);
        }
    file_count = 0;
    forget_art();
    large = 1;
    if (pack_on)
        for (i = 0; i < 2; i++)
            look(folder[i], 0, 0);
}

int pack_files(void) { return file_count; }
int pack_dumped(void) { return written_count; }
int pack_large(void) { return large; }

/* ---------------------------------------------------------------- one of them */

static void *whole_file(const char *path, int *size)
{
    FILE *f = fopen(path, "rb");
    void *data = 0;
    long n;

    if (!f)
        return 0;
    if (!fseek(f, 0, SEEK_END) && (n = ftell(f)) > 0 && n < 64 << 20 && !fseek(f, 0, SEEK_SET) && (data = malloc((size_t)n))) {
        *size = (int)n;
        if (fread(data, 1, (size_t)n, f) != (size_t)n) {
            free(data);
            data = 0;
        }
    }
    fclose(f);
    return data;
}

static void load(struct art *a)
{
    struct file *f;
    uint8_t *data, *p;
    int size, w, h, n, i, k;

    for (f = files[a->name & 4095]; f && f->name != a->name; f = f->next)
        ;
    if (!f || !(data = whole_file(f->path, &size)))
        return;
    if (stbi_info_from_memory(data, size, &w, &h, &n)) {
        k = w / a->w;
        if (k < 1 || k > 4 || w != a->w * k || h != a->h * k)
            fprintf(stderr, "mmxdos: %s is %d x %d: it can be %d x %d, or 2, 3 or 4 times that\n", f->path, w, h, a->w, a->h);
        else if ((p = stbi_load_from_memory(data, size, &w, &h, &n, 4))) {
            a->paint = (uint32_t *)(void *)p;
            for (i = 0; i < w * h; i++, p += 4)
                a->paint[i] = (uint32_t)p[3] << 24 | (uint32_t)p[0] << 16 | (uint32_t)p[1] << 8 | p[2];
            a->k = k;
            if (k > large)
                large = k;
        } else
            fprintf(stderr, "mmxdos: %s can't be read: %s\n", f->path, stbi_failure_reason());
    }
    free(data);
}

/* the colours outside the original's outline are taken as changing with the nearest's */
static void fill_under(struct art *a)
{
    int n = a->w * a->h, i, k, found = 1, any = 0;

    if (!(a->under = malloc((size_t)n * 2)))
        return;
    memcpy(a->under, a->pixels, (size_t)n * 2);
    while (found)
        for (found = 0, k = 0; k < 2; k++)      /* there, then back */
            for (i = k ? n - 1 : 0; i >= 0 && i < n; i += k ? -1 : 1) {
                int x = i % a->w;
                if (a->under[i] >= 0)
                    continue;
                if (x && a->under[i - 1] >= 0)
                    a->under[i] = a->under[i - 1];
                else if (x < a->w - 1 && a->under[i + 1] >= 0)
                    a->under[i] = a->under[i + 1];
                else if (i >= a->w && a->under[i - a->w] >= 0)
                    a->under[i] = a->under[i - a->w];
                else if (i < n - a->w && a->under[i + a->w] >= 0)
                    a->under[i] = a->under[i + a->w];
                else
                    continue;
                found = 1;
            }
    for (i = 0; i < n; i++)
        any |= a->under[i] < 0;
    if (any)
        memset(a->under, 0, (size_t)n * 2);
}

static void set_lit(struct art *a)
{
    int i;

    for (i = 0; i < 256; i++) {
        const uint8_t *p = M + PALETTE + i * 3;
        a->lit[i] = 0xFF000000u | (uint32_t)((p[0] & 63) * 255 / 63) << 16 | (uint32_t)((p[1] & 63) * 255 / 63) << 8 |
                    (uint32_t)((p[2] & 63) * 255 / 63);
    }
}

static void to_file(void *f, void *data, int size) { fwrite(data, 1, (size_t)size, (FILE *)f); }

/* how many of its colours are black now */
static int blacks(const struct art *a)
{
    int i, n = 0;

    for (i = 0; i < 256; i++) {
        const uint8_t *p = M + PALETTE + i * 3;
        n += a->used[i] && !((p[0] | p[1] | p[2]) & 63);
    }
    return n;
}

static void dump(const struct art *a, const char *group, int again)
{
    char path[PATH + 100];
    uint32_t *out;
    FILE *f;
    int i;

    if (!dump_folder[0] || !(out = malloc((size_t)(a->w * a->h) * 4)))
        return;
    for (i = 0; i < a->w * a->h; i++) {
        uint32_t c = a->pixels[i] < 0 ? 0 : a->lit[a->pixels[i]];
        uint8_t *p = (uint8_t *)&out[i];
        p[0] = (uint8_t)(c >> 16);
        p[1] = (uint8_t)(c >> 8);
        p[2] = (uint8_t)c;
        p[3] = (uint8_t)(c >> 24);
    }
    make_folder(dump_folder);
    snprintf(path, sizeof path, "%s/%s", dump_folder, group);
    make_folder(path);
    snprintf(path, sizeof path, "%s/%s/%016llx.png", dump_folder, group, (unsigned long long)a->name);
    if ((f = fopen(path, "wb"))) {
        i = stbi_write_png_to_func(to_file, f, a->w, a->h, 4, out, a->w * 4);
        if (!fclose(f) && i && !again)
            written_count++;
        snprintf(path, sizeof path, "%s/colours.txt", dump_folder);
        if ((again || !colours_of(a->name)) && (f = fopen(path, "a"))) {
            fprintf(f, "%016llx", (unsigned long long)a->name);
            for (i = 0; i < 256; i++)
                if (a->used[i])
                    fprintf(f, " %d=%06x", i, a->lit[i] & 0xFFFFFF);
            fprintf(f, "\n");
            fclose(f);
        }
    }
    free(out);
}

void pack_frame(void)
{
    if (art_count > 6000)
        forget_art();
}

const struct art *pack_art(const int16_t *pixels, int w, int h, const char *group)
{
    uint64_t name = 0xCBF29CE484222325u ^ (uint64_t)w << 32 ^ (uint64_t)h;
    struct colours *c;
    struct art *a;
    int i, any = 0;

    for (i = 0; i < w * h; i++) {
        name = (name ^ (uint16_t)pixels[i]) * 0x100000001B3u;
        any |= pixels[i] >= 0;
    }
    name ^= name >> 29;
    if (!any)
        return 0;
    for (a = arts[name & 4095]; a; a = a->next)
        if (a->name == name && a->w == w && a->h == h)
            break;
    if (!a) {
        if (!(a = need(sizeof *a)) || !(a->pixels = malloc((size_t)(w * h) * 2))) {
            free(a);
            return 0;
        }
        a->name = name;
        a->w = w;
        a->h = h;
        memcpy(a->pixels, pixels, (size_t)(w * h) * 2);
        for (i = 0; i < w * h; i++)
            if (pixels[i] >= 0)
                a->used[pixels[i]] = 1;
        set_lit(a);
        if (pack_on) {
            load(a);
            if (a->paint)
                fill_under(a);
            if (a->paint && !a->under) {
                stbi_image_free(a->paint);
                a->paint = 0;
            }
            if (a->paint && (c = colours_of(name)))
                for (i = 0; i < 256; i++)
                    if (c->lit[i])
                        a->lit[i] = c->lit[i];
        }
        a->next = arts[name & 4095];
        arts[name & 4095] = a;
        art_count++;
    }
    if (pack_dump && group && !a->paint) {
        if (!dump_looked) {
            dump_looked = 1;
            look(dump_folder, 0, 1);
        }
        if (!a->file && !(a->file = was_written(name)) && (a->file = note_written(name))) {
            set_lit(a);
            a->file->black = blacks(a);
            dump(a, group, 0);
        } else if (a->file && a->file->black && (i = blacks(a)) < a->file->black) {
            a->file->black = i;                 /* a screen's colours may come after its picture */
            set_lit(a);
            dump(a, group, 1);
        }
    }
    return a;
}

/* Where the original got darker, so does the painted one, by as many parts; where it got lighter, it goes
 * as far of its way to white. So black stays black, white white, and where nothing changed it's as painted. */
uint32_t pack_tint(uint32_t painted, uint32_t was, uint32_t is)
{
    uint32_t out = painted & 0xFF000000u;
    int shift;

    if (!((was ^ is) & 0xFFFFFF))
        return painted;
    for (shift = 0; shift < 24; shift += 8) {
        int p = painted >> shift & 0xFF, a = was >> shift & 0xFF, b = is >> shift & 0xFF;
        if (b < a)
            p = p * b / a;
        else if (b > a)
            p += (255 - p) * (b - a) / (255 - a);
        out |= (uint32_t)p << shift;
    }
    return out;
}
