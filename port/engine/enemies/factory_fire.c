/* Made by tools/port_enemies.py from match/enemies/factory_fire.c: not to be edited. */
/* Factory fire: fire from the floor of stage 4: sparks first, then a column of seven flames that rises and
 * sinks; the first time, it breaks the blocks above. There is none once Chill Penguin is beaten. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int shake;                       /* the screen shakes this many frames */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern char factory_fire_script[];
extern int factory_fire_set, scratch;
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, short layer);
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, short type, struct frame *frame,
                         short hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "factory_fire.h"

/* its state */
#define burst           s0              /* it has broken the blocks above */

/* NOT YET MATCHING: 17 of 439 instructions differ. */
void enemy_51_factory_fire(struct object *obj)
{
    struct object *low_fire;            /* before the column */
    long i;
    struct object *me;
    long j;
    struct object *flame[7];
    int k;

    me = obj;
    low_fire = &obj[1];
    if (!(stages_done & DONE(STAGE_CHILL_PENGUIN))) {
        for (i = 0; 7 > i; i++)
            flame[i] = &(&obj[i])[2];
        if (0 != object_despawn_off(me, obj)) {
            me->flags.in_use = 1;
            return;
        } else if (!me->flags.on_screen) {
            if (spawn_in_view(obj) != (unsigned short)0) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                object_reset(me, obj, 81, &stage_frames[factory_fire_set], 1);
                me->flags.on_screen = 1;
                me->x += 8;
                me->damage = 2;
                flame[0]->x = me->x;
                flame[0]->y = me->y + 15;
                flame[0]->damage = 2;
                object_set_frame(flame[0], &stage_frames[factory_fire_set]);
                for (j = 0; j < (unsigned short)7; j++) {
                    flame[j]->x = me->x;
                    flame[j]->y = 15 + me->y + (flame[0]->bottom - flame[0]->points[5]) * j;
                    flame[j]->steps = j * 2 % 6;
                    flame[j]->damage = 2;
                }
            }
        } else {
            anim_run(factory_fire_script, me);
            switch (anim_cmd) {
            case 3:                     /* fire at the floor, with sparks and bits of rubble */
                switch ((unsigned short)me->steps) {
                case 1:
                    spawner.x = me->x + 15;
                    spawner.y = me->y - 10;
                    spawner.aim_x = -3;
                    spawner.aim_y = -5;
                    spawner.facing.b.left = 1;
                    KEEP(spawner.frame, &stage_frames[factory_fire_set + 6]);
                    object_spawn(&spawner, (short)OBJ_FACTORY_FIRE_PIECE);
                    break;
                case 3:
                    spawner.x = me->x + 15;
                    spawner.y = me->y - 8;
                    spawner.aim_x = 6;
                    spawner.aim_y = -5;
                    spawner.facing.b.left = 0;
                    KEEP(spawner.frame, &stage_frames[factory_fire_set + 7]);
                    object_spawn(&spawner, OBJ_FACTORY_FIRE_PIECE);
                    break;
                case 5:
                    spawner.x = me->x - 10;
                    spawner.y = me->y - 12;
                    spawner.aim_x = 12;
                    spawner.aim_y = -1;
                    spawner.facing.b.left = 0;
                    KEEP(spawner.frame, &stage_frames[12 + factory_fire_set]);
                    object_spawn(&spawner, (short)OBJ_FACTORY_FIRE_SPARK);
                    break;
                case 6:
                    spawner.x = me->x - 1;
                    spawner.y = me->y - 10;
                    spawner.aim_x = 10;
                    spawner.aim_y = -1;
                    spawner.facing.b.left = 0;
                    KEEP(spawner.frame, &stage_frames[factory_fire_set + 13]);
                    object_spawn(&spawner, OBJ_FACTORY_FIRE_SPARK);
                    break;
                case 7:
                    spawner.x = me->x + 7;
                    spawner.y = me->y - 9;
                    spawner.aim_x = 9;
                    spawner.aim_y = -1;
                    spawner.facing.b.left = 0;
                    KEEP(spawner.frame, &stage_frames[14 + factory_fire_set]);
                    object_spawn(&spawner, OBJ_FACTORY_FIRE_SPARK);
                    break;
                case 8:
                    spawner.x = 11 + me->x;
                    spawner.y = me->y - 7;
                    spawner.aim_x = 8;
                    spawner.aim_y = -1;
                    spawner.facing.b.left = 0;
                    KEEP(spawner.frame, &stage_frames[factory_fire_set + 15]);
                    object_spawn(&spawner, (short)OBJ_FACTORY_FIRE_SPARK);
                    break;
                case 10:
                    low_fire->flags.drawn = 1;
                    low_fire->facing.b.left = 0;
                    low_fire->x = me->x;
                    low_fire->y = me->y - 3;
                    object_set_frame(low_fire, &stage_frames[3 + factory_fire_set]);
                    break;
                case 12:
                    object_set_frame(low_fire, &stage_frames[4 + factory_fire_set]);
                    break;
                case 16:
                    object_set_frame(low_fire, &stage_frames[5 + factory_fire_set]);
                    break;
                case 20:
                    low_fire->flags.drawn = 0;
                    break;
                }
                me->steps++;
                if (me->steps > (short)20) {
                    me->steps = 0;
                    me->anim_step++;
                    sound_play(SND_FIRE_JET);
                }
                break;
            case 1:                     /* the column rises, once through what is above */
                for (j = 0; j < 7; j++) {
                    flame[j]->y -= 3;
                    object_set_frame(flame[j], &stage_frames[factory_fire_set + (flame[j]->steps >> 1) % 3]);
                    object_hurt_player(flame[j]);
                    flame[j]->steps++;
                    if (flame[j]->points[5] < me->y)
                        flame[j]->flags.drawn = 1;
                    else
                        flame[j]->flags.drawn = 0;
                }
                if (!me->state.b.burst) {
                    if ((unsigned char)(map_attr_at(flame[3]->x, flame[3]->y, 1).all & 0x81)) {
                        me->state.b.burst = 1;
                        spawner.x = flame[0]->x;
                        spawner.y = flame[0]->y;
                        spawner.facing.all = 0;
                        for (i = 0; 4 > i; i++) {
                            if (((short)(rand() & 1)) != 0) {
                                spawner.x = 16 + flame[0]->x;
                                k = rand() % 7;
                                spawner.aim_x = k;
                            } else {
                                spawner.x = flame[0]->x - 16;
                                k = -(rand() % 7);
                                spawner.aim_x = k;
                            }
                            spawner.aim_y = (rand() & 3) - 9;
                            KEEP(spawner.frame, &stage_frames[factory_fire_set + 8 + i]);
                            object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                        }
                        map_copy_area(0, 0, 4, 2, obj->range_left, obj->check_top, 1);
                        shake = 31;
                    }
                }
                me->steps++;
                if ((short)35 <= me->steps) {
                    me->steps = 0;
                    me->anim_step++;
                }
                break;
            case 2:                     /* and sinks back */
                for (k = 0; k < (short)7; k++) {
                    flame[k]->y += 3;
                    object_set_frame(flame[k], &stage_frames[(flame[k]->steps >> 1) % 3 + factory_fire_set]);
                    object_hurt_player(flame[k]);
                    flame[k]->steps++;
                    if (flame[k]->points[5] < me->y)
                        flame[k]->flags.drawn = 1;
                    else
                        flame[k]->flags.drawn = 0;
                }
                me->steps++;
                if ((short)35 <= me->steps) {
                    for (k = 0; k < (short)7; k++)
                        FLAGS_LOW(flame[k]) &= ~(F_DRAWN | F_ON_SCREEN);
                    me->steps = 0;
                    me->anim_step++;
                }
                break;
            }
        }
    }
}
