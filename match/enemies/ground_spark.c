/* Ground spark: a spark along the ground; gone once its stage's power is off. */
#include "enemy.h"

extern char spark_script[];             /* anim_run scripts */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern int scratch, arrow_set;
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a spark along the ground; gone once its stage's power is off */
void enemy_1D_ground_spark(struct object *obj)
{
    if (object_despawn_off(obj, obj) != 0)
        obj->flags.in_use = 1;
    else if (!obj->flags.on_screen) {
        if ((!(AS_INT(stages_done) & DONE(STAGE_STORM_EAGLE))) && spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            *((unsigned char *)(&obj->spawn_x)) &= 0xF0;
            object_reset(obj, obj, 29, &stage_frames[arrow_set], 0);
            FLAGS(obj) |= F_DRAWN | F_ON_SCREEN | F_LIST_0;
            obj->damage = 1;
        }
    } else {
        anim_run(spark_script, obj);
        switch (anim_cmd) {
        case 1:
            object_spawn(obj, OBJ_GROUND_SPARK_SHOT);
            break;
        }
        object_hurt_player(obj);
    }
}
