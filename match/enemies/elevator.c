/* Elevator: the tower's elevator. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int elevator_started, elevator_sample, elevator_set, scratch;
extern unsigned short elevator_moving;
extern void object_save_box(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* the elevator's sound, on and on */
void elevator_sound_next(int sample)
{
    if (sound_effects_on && elevator_sample < 8 && (player.type == XT_PLAY || player.type == XT_SCRIPTED)) {
        sound_replay(sample, SND_ELEVATOR_HUM, elevator_sound_next);
        elevator_started = 1;
    } else {
        elevator_sample = 8;
    }
}

/* the tower's elevator */
void enemy_3B_elevator(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (player.y >= 0x10C0 && player.y < 0x1160) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 59, &stage_frames[elevator_set], 1);
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->state.b.s0 = 0;
            me->x -= 7;
            object_set_frame(me, &stage_frames[elevator_set]);
        }
        elevator_moving = 0;
        elevator_started = 0;
    } else {
        object_save_box(me);
        if (!me->state.b.s0) {
            if (me->flags.ridden) {
                me->state.b.s0 = 1;
                elevator_moving = 1;
                elevator_started = 0;
            }
        } else if (!me->state.b.s1) {
            if (elevator_started || (!(AS_INT(sound_flags) & 0x8)) || AS_INT(sound_flags) & 0x10)
                me->state.b.s1 = 1;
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
        elevator_sample = sound_play_then(SND_ELEVATOR, elevator_sound_next);
    else if ((!elevator_moving) && elevator_sample < 8)
        elevator_sample = 8;
}
