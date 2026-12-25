/* Made by tools/port_enemies.py from match/enemies/burner_platform.c: not to be edited. */
/* Burner platform: a platform that flies up and down between two heights, a Flamer standing on it. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int scratch, platform1_set, burner_set;
extern char burner_platform_script[];
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view_x(struct object *spot, short again);
extern short object_despawn_off_x(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
#include "burner_platform.h"

/* the platform's state */
#define rising    s0                    /* to check_top */
#define sinking   s1                    /* to check_bottom */
#define jet_dying s2                    /* it has stopped: the last of its jet */
/* the group's (obj) */
#define unseen s15                      /* off the screen: its colours are to be loaded again */

/* the group: the jet under it (obj too), the platform, its lamp, the display with its lines that run, and
 * the Flamer, which has its own routine */
void enemy_24_burner_platform(struct object *obj)
{
    struct object *jet;
    struct object *platform;
    struct object *lamp;
    struct object *display;
    struct object *flamer;

    jet = obj;
    platform = &obj[1];
    lamp = &obj[2];
    display = &obj[3];
    flamer = &obj[4];
    if (!platform->flags.on_screen) {
        scratch = obj->type;
        palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        object_reset(obj, obj, 36, &stage_frames[platform1_set + 5], 0);
        object_reset(platform, obj, 36, &stage_frames[platform1_set], 0);
        object_reset(lamp, obj, 36, &stage_frames[platform1_set + 1], 0);
        object_reset(display, obj, 36, &stage_frames[platform1_set + 2], 0);
        object_reset(flamer, obj, 37, &stage_frames[burner_set], 6);
        FLAGS_LOW(platform) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
        platform->weapon = 5;
        flamer->flags.in_use = 1;
        obj->state.b.unseen = 1;
        if (obj->spawn_y < obj->check_bottom)
            anim_goto(burner_platform_script, obj, 0x8001); /* down first */
    } else {
        if (obj->state.b.unseen && spawn_in_view_x(obj, 0) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            if (flamer->flags.in_use) {
                scratch = flamer->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            }
            obj->state.b.unseen = 0;
        }
        if (object_despawn_off_x(obj, NOTHING) != 0)
            obj->state.b.unseen = 1;
        object_save_box(platform);
        if (platform->state.b.rising) {
            platform->y -= 2;
            object_set_frame(platform, &stage_frames[platform1_set]);
            if (platform->steps < (short)6) {
                lamp->x = platform->points[4];
                lamp->y = platform->points[5];
            } else {
                lamp->x = platform->points[6];
                lamp->y = platform->points[7];
            }
            lamp->flags.drawn = 1;
            object_set_frame(lamp, &stage_frames[platform1_set + 1]);
            object_spawn_at(display, platform, 0, 0,
                    &stage_frames[platform1_set + 2 + (platform->steps % 6 >> 1)]);
            display->flags.drawn = 1;
            platform->steps++;
            if (platform->steps > (short)11)
                platform->steps = 0;
            if (platform->y < obj->check_top) {
                platform->state.b.rising = 0;
                jet->flags.drawn = 0;
                lamp->flags.drawn = 0;
                display->flags.drawn = 0;
            }
        } else if (platform->state.b.sinking) {
            platform->y += 2;
            object_set_frame(platform, &stage_frames[platform1_set]);
            if (platform->steps < (short)6) {
                lamp->x = platform->points[4];
                lamp->y = platform->points[5];
            } else {
                lamp->x = platform->points[4];
                lamp->y = platform->points[5];
            }
            lamp->flags.drawn = 1;
            object_set_frame(lamp, &stage_frames[platform1_set + 1]);
            object_spawn_at(display, platform, 0, 0,
                    &stage_frames[platform1_set + 2 + (2 - (platform->steps % 6 >> 1))]);
            display->flags.drawn = 1;
            platform->steps++;
            if (platform->steps > (short)11)
                platform->steps = 0;
            if (platform->y > obj->check_bottom) {
                platform->state.b.sinking = 0;
                jet->flags.drawn = 0;
                lamp->flags.drawn = 0;
                display->flags.drawn = 0;
            }
        } else {
            anim_run(burner_platform_script, obj);
            switch (anim_cmd) {
            case 1:                     /* goes up */
                platform->state.b.rising = 1;
                platform->steps = 0;
                jet->steps = 0;
                break;
            case 2:                     /* goes down */
                platform->state.b.sinking = 1;
                platform->steps = 0;
                jet->steps = 0;
                break;
            case 3:                     /* its jet goes out */
                platform->state.b.jet_dying = 1;
                jet->steps = 0;
                break;
            case 4:                     /* waits for that */
                if (!platform->state.b.jet_dying)
                    obj->anim_step++;
                break;
            }
        }
        if (platform->state.b.rising) {
            switch (jet->steps++) {
            case 0:
                object_spawn_at(jet, platform, 0, 0, &stage_frames[platform1_set + 6]);
                jet->flags.drawn = 1;
                break;
            case 2:
                object_spawn_at(jet, platform, 0, 0, &stage_frames[platform1_set + 7]);
                jet->flags.drawn = 1;
                break;
            case 1:
            case 3:
                jet->flags.drawn = 0;
                break;
            }
            if (jet->steps > (short)3)
                jet->steps = 0;
        } else if (platform->state.b.sinking) {
            switch (jet->steps++) {
            case 0:
                object_spawn_at(jet, platform, 0, 0, &stage_frames[platform1_set + 5]);
                jet->flags.drawn = 1;
                break;
            case 2:
                object_spawn_at(jet, platform, 0, 0, &stage_frames[platform1_set + 6]);
                jet->flags.drawn = 1;
                break;
            case 1:
            case 3:
                jet->flags.drawn = 0;
                break;
            }
            if (jet->steps > (short)3)
                jet->steps = 0;
        } else if (platform->state.b.jet_dying) {
            switch (jet->steps++) {
            case 0:
                object_spawn_at(jet, platform, 0, 0, &stage_frames[platform1_set + 8]);
                jet->flags.drawn = 1;
                break;
            case 2:
                object_spawn_at(jet, platform, 0, 0, &stage_frames[platform1_set + 9]);
                jet->flags.drawn = 1;
                break;
            case 1:
            case 3:
                jet->flags.drawn = 0;
                break;
            }
            if (jet->steps > (short)3)
                platform->state.b.jet_dying = 0;
        }
        flamer->x = platform->x;
        flamer->y = platform->y;
        object_set_frame(flamer, HOST(flamer->frame));
    }
}
