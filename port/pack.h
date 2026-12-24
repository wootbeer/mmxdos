/* The player's own art in place of the game's: PNG files, each named by what it takes the place of. */
#ifndef PACK_H
#define PACK_H
#include <stdint.h>

/* a picture of the game's: a sprite's frame, or a block of 16 x 16 */
struct art {
    uint64_t name;                  /* made from its pixels, so it's the same in every copy of the game */
    int w, h, k;                    /* k: how many times larger the painted one is; 0: there's none */
    int16_t *pixels;                /* its colour numbers, -1 for nothing */
    int16_t *under;                 /* the painted one's: the same, with the nearest number for nothing */
    uint32_t *paint;                /* 0xAARRGGBB, w * k by h * k */
    uint32_t lit[256];              /* what its colours were when it was painted over */
    uint8_t used[256];              /* its colours, */
    struct seen *file;              /* and what it was written to */
    struct art *next;
};

extern int pack_on, pack_dump;      /* the settings: use the files; write what's seen as files */
void pack_folders(const char *first, const char *second, const char *dump);     /* "" for none */
void pack_look(void);               /* the files are looked for again */
int pack_files(void);               /* how many there are to use */
int pack_dumped(void);              /* written so far */
int pack_large(void);               /* how many times larger the art is than the game's, 1 to 4 */
void pack_frame(void);              /* a new frame: the art of those before the last may go */
/* The art for these pixels, w x h; `group`: the folder that it's written to, 0: not now, its
 * colours aren't its own */
const struct art *pack_art(const int16_t *pixels, int w, int h, const char *group);
/* A colour painted when its original was `was`, now that it's `is` */
uint32_t pack_tint(uint32_t painted, uint32_t was, uint32_t is);
#endif
