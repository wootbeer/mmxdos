/* Made by tools/port_enemies.py from match/enemies/elevator.c: not to be edited. */
/* Elevator: the tower's (stage 6): starts as X steps on it, goes up faster in the middle, stops at the
 * top. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int elevator_started, elevator_sample, elevator_set, scratch;
extern unsigned short elevator_moving;
extern void object_save_box(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "elevator.h"

/* its state */
#define called        s0                /* X has stepped on it */
#define going         s1                /* up, once its first sound is over (or there is no sound) */

/* its first sound is over: the hum, on and on */
void elevator_sound_next(int sample)
{
    if (sound_effects_on && elevator_sample < 8 && (player.type == XT_PLAY || player.type == XT_SCRIPTED)) {
        sound_replay(sample, SND_ELEVATOR_HUM, ROUTINE(elevator_sound_next));
        elevator_started = 1;
    } else {
        elevator_sample = 8;
    }
}

/* the elevator; elevator_sample 8: no sound of its own plays */
void enemy_3B_elevator(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (player.y >= 0x10C0 && player.y < 0x1160) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 59, &stage_frames[elevator_set], 1);
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->state.b.called = 0;
            me->x -= 7;
            object_set_frame(me, &stage_frames[elevator_set]);
        }
        elevator_moving = 0;
        elevator_started = 0;
    } else {
        object_save_box(me);
        if (!me->state.b.called) {
            if (me->flags.ridden) {
                me->state.b.called = 1;
                elevator_moving = 1;
                elevator_started = 0;
            }
        } else if (!me->state.b.going) {
            if (elevator_started || (!(AS_INT(sound_flags) & 0x8)) || AS_INT(sound_flags) & 0x10)
                me->state.b.going = 1;
        } else if (me->top > me->check_top) {
            if (me->y <= 0xF50 && me->y >= 0xC50)
                me->y -= 4;
            else
                me->y -= 2;
            object_set_frame(me, &stage_frames[elevator_set]);
            if (me->top <= me->check_top) {
                me->y = me->check_top + (me->y - me->top);
                object_set_frame(me, &stage_frames[elevator_set]);
                elevator_moving = 0;
                sound_play(SND_ELEVATOR_STOPS);
            }
        }
    }
    if (elevator_moving && elevator_sample >= 8)
        elevator_sample = sound_play_then(SND_ELEVATOR, ROUTINE(elevator_sound_next));
    else if ((!elevator_moving) && elevator_sample < 8)
        elevator_sample = 8;
}
