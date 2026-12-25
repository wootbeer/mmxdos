/* The stages' loaders: for each stage its maps (stage_load_maps), its music, sounds and sprites
 * (stage_load_sprites) and its boss's (stage_load_boss). Matching the original byte for byte. */
#include "mmx.h"

extern void set_text_mode(void);
extern int printf(const char *format, ...);
extern void wait_key_or_time(void);
extern void game_exit(int code);
extern void music_stop(void);
extern char *music_load(char *name, int id, char *buf, int max);
extern char *sound_load(char *name, int id, char *buf, int max);

extern void load_stage_map(char *name, int layer, int flags);
extern void load_stage_blocks(char *name, int layer, int flags, char *colours);
extern char *load_sprite_file(char *name, struct frame *frames, char *buf, int max, char *colours);
extern void copy_layer(int to, int from);
extern int scs_objects(struct object *list, void **types, int *slots);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);

extern char palette_sets[][48];         /* 16 colours each */
extern char sprite_memory[], sprite_memory_end[];
extern char common_memory_end[];         /* X's and the common sprites follow the stage's */
extern char *common_free;             /* the free part of it: the weapon's go there */
extern int common_most, x_sprites_size, weapon_sounds_most;
extern struct { char name[33]; } x_files[16];
#pragma pack(1)
extern struct { char name[33]; int colours; } weapon_files[9];
#pragma pack()
extern char weapon_sounds[];
void weapon_sounds_load(int id);
extern struct frame extra_frames[], fx_frames[], vram_frames[];
extern char effects_buffer[];
extern char *effects_end;               /* where the stage's own sounds start */
extern char *load_end;                  /* where the next file goes */
extern int slot_next;                   /* the next free frame in stage_frames */
extern int slots_most, enemies_most, sprites_most, sounds_most;
extern int enemy_count;
extern void *enemy_types[];
extern int type_slots[];
extern int start_x, beam_floor;         /* where X starts */
extern int start_x_kept, beam_floor_kept;
extern struct { int unknown_00[6], left, right; } *stage_scroll;
extern short layer2_shown;
extern int stages_done;                 /* a bit per boss beaten */
extern int game_flags;
extern int stage_part;                  /* the part of a fortress stage being loaded */

/* where a kind's frames start in stage_frames */
extern int aimed_set, arrow_set, axeman_set, ball_set, beam_set, blade2_set, blade3_set, blob_set;
extern int block_set, bolt_set, boomer_set, boss_bat_set, boss_door_set, boulders_set, burner_set;
extern int burst_set, cannon_plate2_set, cannon_plate_set, capsule_set, crawler_set, crusher_set;
extern int debris_set, democar1_set, democar2_set, democar3_set, disc_set, dragonfly_set;
extern int drip_set, drop_set, dust_set, eel_set, effect_set, egg_set, elevator_set, ember_set;
extern int enemy_set, etank_set, factory_fire_set, faller_set, flame_set, flare_set, flash_set;
extern int foam_set, fuse_set, grenade_set, gun_set, heart_set, hogan_set, hold_set, hop_set;
extern int ice_set, laser_h_set, laser_v_set, leaf_set, mineman_set, missile_set, mole_set;
extern int net_set, pecker_set, pillar_set, pipe_roller_set, platform1_set, platform2_set;
extern int press_set, puff_set, rider_set, ring_set, rise2_set, rise_set, roadster_set, rock_set;
extern int rocky_set, roller_set, rubble_set, seeker_set, shelter_set, ship_set, shot_set;
extern int skyclaw_set, spark_set, spike_set, spit_set, star_set, swooper_set, talk_icon_set;
extern int tori_set, walker_set, wave_set, wheel_set, whirl_set, wing_set, wisp_set, worm_set;
extern int yaddar_set, zero_set;

int stage_sigma1_part(void);
int stage_sigma2_part(void);
int stage_sigma3_part(void);

#define SONG_SPACE 0x5400
#define SONG_ROOM (song_buffer + SONG_SPACE - load_end)
#define MUSIC_FIRST(id, file) load_end = music_load(file, id, song_buffer, SONG_SPACE)
#define MUSIC(id, file) load_end = music_load(file, id, load_end, SONG_ROOM)

#define SOUNDS_CLEAR() \
    for (i = 0x30; i < (unsigned short)0x90; i++) { \
        sound_table[i].start = 0; \
        sound_table[i].len = 0; \
    }
#define SOUND_FIRST(id, file) \
    load_end = sound_load(file, id, effects_end, (char *)sound_table - effects_end)
#define SOUND(id, file) load_end = sound_load(file, id, load_end, (char *)sound_table - load_end)
#define SOUNDS_DONE() \
    if (load_end - effects_buffer > sounds_most) \
        sounds_most = load_end - effects_buffer

#define SPRITES_FIRST(set, colours, file) \
    load_end = load_sprite_file(file, &stage_frames[set], sprite_memory, 0x3DF00, palette_sets[colours])
#define SPRITES(set, colours, file) \
    load_end = load_sprite_file(file, &stage_frames[set], load_end, sprite_memory_end - load_end, \
                                palette_sets[colours])
#define SPRITES_LEFT (sprite_memory_end - load_end)
#define SPRITES_DONE() \
    if (load_end - sprite_memory > sprites_most) \
        sprites_most = load_end - sprite_memory; \
    return SPRITES_LEFT

/* a stage's maps: the walls behind (layer 0), those X walks on (1) and what is in front (2) */
#define LAYERS_1(stage, part) \
    load_stage_blocks(stage "L0.BLS", 0, 0x80, palette_sets[48]); \
    load_stage_map(stage "L0" part ".SCS", 0, 0x80); \
    load_stage_blocks(stage "L1.BLS", 1, 1, palette_sets[32]); \
    load_stage_map(stage "L1" part ".SCS", 1, 0); \
    start_x_kept = start_x; \
    beam_floor_kept = beam_floor
#define LAYERS_2(stage, part) \
    enemy_count = scs_objects(enemies, enemy_types, type_slots); \
    if (enemy_count >= 350) \
        too_many_sprites(); \
    else if (enemy_count > enemies_most) \
        enemies_most = enemy_count; \
    copy_layer(2, 1); \
    load_stage_map(stage "L2" part ".SCS", 2, 0); \
    layer2_shown = 1
#define BANDS() \
    for (i = 0; i < (unsigned short)8; i++) \
        palette_set_band(i + 32, i, 2)
#define START_BACK() \
    start_x = start_x_kept; \
    beam_floor = beam_floor_kept

void too_many_sprites(void)
{
    set_text_mode();
    printf("Maximum Sprites Exceeded at %li\n\n", enemy_count);
    wait_key_or_time();
    game_exit(-1);
}

/* room for a kind's frames in stage_frames */
void slot_alloc(int count, int *first)
{
    *first = slot_next;
    slot_next += count;
    if (slots_most < slot_next)
        slots_most = slot_next;
}

void stage_intro_maps(void)
{
    unsigned short i;

    LAYERS_1("STG0", "");
    LAYERS_2("STG0", "");
    BANDS();
    START_BACK();
}

int stage_intro_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "OPENING.XMI");
    MUSIC(3, "BOSS_APP.XMI");
    MUSIC(7, "OP_BOSS.XMI");
    MUSIC(5, "ZERO.XMI");
    MUSIC(6, "OP_TALK.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x30, "MMX26.RAW");
    SOUND(0x31, "MMX60.RAW");
    SOUND(0x32, "MMX24.RAW");
    SOUND(0x33, "MMX25.RAW");
    SOUND(0x34, "MMX31.RAW");
    SOUND(0x35, "MMX28.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(36, &debris_set);
    slot_alloc(12, &walker_set);
    slot_alloc(8, &swooper_set);
    slot_alloc(12, &enemy_set);
    slot_alloc(32, &roller_set);
    slot_alloc(18, &crusher_set);
    slot_alloc(25, &shot_set);
    slot_alloc(5, &democar1_set);
    slot_alloc(5, &democar2_set);
    slot_alloc(7, &democar3_set);
    slot_alloc(14, &effect_set);
    slot_alloc(12, &blade2_set);
    slot_alloc(2, &blade3_set);
    SPRITES_FIRST(debris_set, 7, "GUNCAR.FRS");
    SPRITES(walker_set, 3, "SPIKEY.FRS");
    SPRITES(swooper_set, 4, "PRO.FRS");
    SPRITES(enemy_set, 5, "BOMBEE.FRS");
    SPRITES(roller_set, 6, "BALLD.FRS");
    SPRITES(crusher_set, 8, "PRESS.FRS");
    SPRITES(shot_set, 9, "GUNBOLT.FRS");
    SPRITES(democar1_set, 10, "DEMOCAR1.FRS");
    SPRITES(democar2_set, 11, "DEMOCAR2.FRS");
    SPRITES(democar3_set, 12, "DEMOCAR3.FRS");
    SPRITES(blade2_set, 13, "BBLADE02.FRS");
    SPRITES(blade3_set, 13, "BBLADE03.FRS");
    SPRITES(effect_set, 14, "BBLADE01.FRS");
    SPRITES_DONE();
}

int stage_intro_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x36, "MMX20.RAW");
    SOUND(0x37, "MMX21.RAW");
    SOUND(0x38, "MMX49.RAW");
    SOUND(0x39, "MMX50.RAW");
    SOUND(0x3A, "MMX51.RAW");
    SOUND(0x3B, "MMX65.RAW");
    SOUND(0x3C, "MMX52.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(36, &debris_set);
    slot_alloc(22, &rider_set);
    slot_alloc(21, &block_set);
    slot_alloc(37, &zero_set);
    slot_alloc(2, &ship_set);
    slot_alloc(13, &talk_icon_set);
    SPRITES_FIRST(debris_set, 7, "GUNCAR.FRS");
    SPRITES(rider_set, 13, "RB_BSS01.FRS");
    SPRITES(block_set, 13, "RB_BSS02.FRS");
    SPRITES(zero_set, 14, "ZERO.FRS");
    SPRITES(ship_set, 18, "CARDOOR.FRS");
    SPRITES(talk_icon_set, 112, "TALKICON.FRS");
    SPRITES_DONE();
}

void stage_octopus_maps(void)
{
    unsigned short i;

    LAYERS_1("STG1", "");
    LAYERS_2("STG1", "");
    stage_scroll->right = 0x1c00;
    BANDS();
    START_BACK();
}

int stage_octopus_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "OCEAN.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(4, "S_CLR.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x3D, "MMX56.RAW");
    SOUND(0x41, "MMX26.RAW");
    SOUND(0x42, "MMX27.RAW");
    SOUND(0x43, "MMX41.RAW");
    SOUND(0x44, "MMX42.RAW");
    SOUND(0x45, "MMX9C.RAW");
    SOUND(0x46, "MMX31.RAW");
    SOUND(0x47, "MMX30.RAW");
    SOUND(0x48, "MMX46.RAW");
    SOUND(0x49, "MMX47.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(11, &rise2_set);
    slot_alloc(21, &burst_set);
    slot_alloc(15, &grenade_set);
    slot_alloc(14, &eel_set);
    slot_alloc(4, &heart_set);
    slot_alloc(13, &ball_set);
    slot_alloc(7, &skyclaw_set);
    slot_alloc(6, &whirl_set);
    slot_alloc(46, &ember_set);
    slot_alloc(17, &blob_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(rise2_set, 3, "SEAHORSE.FRS");
    SPRITES(burst_set, 4, "GULPER.FRS");
    SPRITES(grenade_set, 5, "MEGATRTL.FRS");
    SPRITES(eel_set, 6, "EEL.FRS");
    SPRITES(heart_set, 8, "HEART.FRS");
    SPRITES(ball_set, 9, "HOPPER.FRS");
    SPRITES(skyclaw_set, 10, "SKYCLAW.FRS");
    SPRITES(whirl_set, 11, "WHIRL.FRS");
    SPRITES(ember_set, 12, "MISSUB.FRS");
    SPRITES(blob_set, 14, "WHALE.FRS");
    SPRITES_DONE();
}

int stage_octopus_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x3E, "MMX57.RAW");
    SOUND(0x4A, "MMX26.RAW");
    SOUND(0x4B, "MMX45.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(99, &missile_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(missile_set, 8, "OCTOBOSS.FRS");
    SPRITES_DONE();
}

void stage_penguin_maps(void)
{
    unsigned short i;

    LAYERS_1("STG2", "");
    LAYERS_2("STG2", "");
    stage_scroll->right = 0x1d00;
    BANDS();
    START_BACK();
}

int stage_penguin_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "SNOW.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(3, "DR_2.XMI");
    MUSIC(4, "S_CLR.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x3D, "MMX56.RAW");
    SOUND(0x4C, "MMX44.RAW");
    SOUND(0x4D, "MMX9K.RAW");
    SOUND(0x4E, "MMX79.RAW");
    SOUND(0x3F, "MMX67.RAW");
    SOUND(0x40, "MMXA6.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(12, &walker_set);
    slot_alloc(8, &swooper_set);
    slot_alloc(12, &enemy_set);
    slot_alloc(14, &axeman_set);
    slot_alloc(4, &heart_set);
    slot_alloc(12, &ring_set);
    slot_alloc(21, &tori_set);
    slot_alloc(9, &bolt_set);
    slot_alloc(36, &capsule_set);
    slot_alloc(33, &drip_set);
    slot_alloc(25, &dragonfly_set);
    slot_alloc(16, &hold_set);
    slot_alloc(16, &aimed_set);
    slot_alloc(9, &shelter_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(walker_set, 3, "SPIKEY.FRS");
    SPRITES(swooper_set, 4, "PRO.FRS");
    SPRITES(enemy_set, 5, "BOMBEE.FRS");
    SPRITES(axeman_set, 6, "AXEMAN.FRS");
    SPRITES(heart_set, 8, "HEART.FRS");
    SPRITES(ring_set, 9, "MECHBAT.FRS");
    SPRITES(tori_set, 10, "TORI.FRS");
    SPRITES(bolt_set, 11, "RAYBIT.FRS");
    SPRITES(capsule_set, 12, "POWERUP.FRS");
    SPRITES(drip_set, 12, "LITE.FRS");
    SPRITES(dragonfly_set, 18, "DRGNFLY.FRS");
    SPRITES(hold_set, 19, "SNOWBALL.FRS");
    SPRITES(aimed_set, 20, "SNOWSHOT.FRS");
    SPRITES(shelter_set, 21, "SHELTER.FRS");
    SPRITES_DONE();
}

int stage_penguin_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x3E, "MMX57.RAW");
    SOUND(0x4F, "MMX99.RAW");
    SOUND(0x50, "MMX9A.RAW");
    SOUND(0x51, "MMX66.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(30, &ice_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(ice_set, 3, "PENGBOSS.FRS");
    SPRITES_DONE();
}

void stage_armadillo_maps(void)
{
    unsigned short i;

    LAYERS_1("STG3", "A");
    LAYERS_2("STG3", "A");
    stage_scroll->right = 0x3100;
    BANDS();
    START_BACK();
}

int stage_armadillo_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "ROAD.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(3, "DR_2.XMI");
    MUSIC(4, "S_CLR.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x3D, "MMX56.RAW");
    SOUND(0x52, "MMX48.RAW");
    SOUND(0x53, "MMX59.RAW");
    SOUND(0x54, "MMX58.RAW");
    SOUND(0x3F, "MMX67.RAW");
    SOUND(0x40, "MMXA6.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(12, &walker_set);
    slot_alloc(2, &etank_set);
    slot_alloc(8, &seeker_set);
    slot_alloc(5, &wisp_set);
    slot_alloc(4, &heart_set);
    slot_alloc(12, &ring_set);
    slot_alloc(21, &tori_set);
    slot_alloc(7, &rocky_set);
    slot_alloc(36, &capsule_set);
    slot_alloc(33, &drip_set);
    slot_alloc(13, &mineman_set);
    slot_alloc(10, &rubble_set);
    slot_alloc(9, &boss_bat_set);
    slot_alloc(24, &wing_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(walker_set, 3, "SPIKEY.FRS");
    SPRITES(etank_set, 4, "ETANK.FRS");
    SPRITES(seeker_set, 5, "HATMAN.FRS");
    SPRITES(wisp_set, 6, "HANDCAR.FRS");
    SPRITES(heart_set, 8, "HEART.FRS");
    SPRITES(ring_set, 9, "MECHBAT.FRS");
    SPRITES(tori_set, 10, "TORI.FRS");
    SPRITES(rocky_set, 11, "ROCKY.FRS");
    SPRITES(capsule_set, 12, "POWERUP.FRS");
    SPRITES(drip_set, 12, "LITE.FRS");
    SPRITES(mineman_set, 18, "MINEMAN.FRS");
    SPRITES(rubble_set, 19, "EXPBLOCK.FRS");
    SPRITES(boss_bat_set, 23, "BOSBAT.FRS");
    SPRITES(wing_set, 24, "MTLWING.FRS");
    SPRITES_DONE();
}

int stage_armadillo_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x3E, "MMX57.RAW");
    SOUND(0x55, "MMX44.RAW");
    SOUND(0x56, "MMX64.RAW");
    SOUND(0x57, "MMX63.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(36, &wheel_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(wheel_set, 8, "DILOBOSS.FRS");
    SPRITES_DONE();
}

void stage_mammoth_maps(void)
{
    unsigned short i;

    LAYERS_1("STG4", "");
    LAYERS_2("STG4", "");
    stage_scroll->right = 0x1d00;
    BANDS();
    START_BACK();
    if (stages_done & DONE(STAGE_CHILL_PENGUIN))
        map_copy_area(0, 0x300, 0x10, 0x10, 0, 0x200, 1);
}

int stage_mammoth_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "FACTORY.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(3, "DR_2.XMI");
    MUSIC(4, "S_CLR.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x3D, "MMX56.RAW");
    SOUND(0x58, "MMX53.RAW");
    SOUND(0x59, "MMX54.RAW");
    SOUND(0x5A, "MMX77.RAW");
    SOUND(0x5B, "MMX55.RAW");
    SOUND(0x5C, "MMX78.RAW");
    SOUND(0x3F, "MMX67.RAW");
    SOUND(0x40, "MMXA6.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(16, &factory_fire_set);
    slot_alloc(2, &etank_set);
    slot_alloc(8, &seeker_set);
    slot_alloc(13, &rise_set);
    slot_alloc(4, &heart_set);
    slot_alloc(7, &pipe_roller_set);
    slot_alloc(7, &skyclaw_set);
    slot_alloc(9, &hogan_set);
    slot_alloc(36, &capsule_set);
    slot_alloc(33, &drip_set);
    slot_alloc(13, &mineman_set);
    slot_alloc(10, &rubble_set);
    slot_alloc(21, &press_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(factory_fire_set, 3, "FACTFIRE.FRS");
    SPRITES(etank_set, 4, "ETANK.FRS");
    SPRITES(seeker_set, 5, "HATMAN.FRS");
    SPRITES(rise_set, 6, "DRIPS.FRS");
    SPRITES(heart_set, 8, "HEART.FRS");
    SPRITES(pipe_roller_set, 9, "PIPERLR.FRS");
    SPRITES(skyclaw_set, 10, "SKYCLAW.FRS");
    SPRITES(hogan_set, 11, "HOGANMER.FRS");
    SPRITES(capsule_set, 12, "POWERUP.FRS");
    SPRITES(drip_set, 12, "LITE.FRS");
    SPRITES(mineman_set, 18, "MINEMAN.FRS");
    SPRITES(rubble_set, 19, "EXPBLOCK.FRS");
    SPRITES(press_set, 23, "PRESMACH.FRS");
    SPRITES_DONE();
}

int stage_mammoth_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x3E, "MMX57.RAW");
    SOUND(0x5D, "MMX83.RAW");
    SOUND(0x5E, "MMX84.RAW");
    SOUND(0x5F, "MMX69.RAW");
    SOUND(0x60, "MMXA3.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(46, &flare_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(flare_set, 4, "FLAMBOSS.FRS");
    SPRITES_DONE();
}

void stage_eagle_maps(void)
{
    unsigned short i;

    LAYERS_1("STG5", "");
    LAYERS_2("STG5", "");
    stage_scroll->right = 0x1900;
    BANDS();
    START_BACK();
}

int stage_eagle_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "SKY.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(3, "DR_2.XMI");
    MUSIC(4, "S_CLR.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x3D, "MMX56.RAW");
    SOUND(0x30, "MMX26.RAW");
    SOUND(0x31, "MMX60.RAW");
    SOUND(0x3F, "MMX67.RAW");
    SOUND(0x40, "MMXA6.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(11, &star_set);
    slot_alloc(2, &cannon_plate_set);
    slot_alloc(2, &etank_set);
    slot_alloc(8, &seeker_set);
    slot_alloc(32, &roller_set);
    slot_alloc(4, &heart_set);
    slot_alloc(25, &shot_set);
    slot_alloc(7, &skyclaw_set);
    slot_alloc(9, &hogan_set);
    slot_alloc(36, &capsule_set);
    slot_alloc(33, &drip_set);
    slot_alloc(10, &rubble_set);
    slot_alloc(6, &platform2_set);
    slot_alloc(10, &platform1_set);
    slot_alloc(10, &burner_set);
    slot_alloc(2, &ship_set);
    slot_alloc(10, &dust_set);
    slot_alloc(13, &disc_set);
    slot_alloc(20, &pillar_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(star_set, 3, "TCANNON.FRS");
    SPRITES(cannon_plate_set, 3, "TCANPLAT.FRS");
    SPRITES(etank_set, 4, "ETANK.FRS");
    SPRITES(seeker_set, 5, "HATMAN.FRS");
    SPRITES(roller_set, 6, "BALLD.FRS");
    SPRITES(heart_set, 8, "HEART.FRS");
    SPRITES(shot_set, 9, "GUNBOLT.FRS");
    SPRITES(skyclaw_set, 10, "SKYCLAW.FRS");
    SPRITES(hogan_set, 11, "HOGANMER.FRS");
    SPRITES(capsule_set, 12, "POWERUP.FRS");
    SPRITES(drip_set, 12, "LITE.FRS");
    SPRITES(rubble_set, 19, "EXPBLOCK.FRS");
    SPRITES(platform2_set, 23, "PLATFRM2.FRS");
    SPRITES(platform1_set, 24, "PLATFRM1.FRS");
    SPRITES(burner_set, 25, "BURNER.FRS");
    SPRITES(ship_set, 26, "CARDOOR.FRS");
    SPRITES(dust_set, 27, "SHIPIECE.FRS");
    SPRITES(disc_set, 28, "CANNON.FRS");
    SPRITES(pillar_set, 96, "GLASS.FRS");
    SPRITES_DONE();
}

int stage_eagle_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x3E, "MMX57.RAW");
    SOUND(0x62, "MMX80.RAW");
    SOUND(0x61, "MMX81.RAW");
    SOUND(0x63, "MMX82.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(33, &egg_set);
    SPRITES_FIRST(egg_set, 4, "EAGLBOSS.FRS");
    SPRITES_DONE();
}

void stage_kuwanger_maps(void)
{
    unsigned short i;

    LAYERS_1("STG6", "");
    LAYERS_2("STG6", "");
    BANDS();
    START_BACK();
}

int stage_kuwanger_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "TOWER.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(4, "S_CLR.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x3D, "MMX56.RAW");
    SOUND(0x5A, "MMX77.RAW");
    SOUND(0x41, "MMX26.RAW");
    SOUND(0x64, "MMX86.RAW");
    SOUND(0x65, "MMX87.RAW");
    SOUND(0x66, "MMX85.RAW");
    SOUND(0x4C, "MMX44.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(11, &star_set);
    slot_alloc(4, &cannon_plate2_set);
    slot_alloc(8, &swooper_set);
    slot_alloc(15, &grenade_set);
    slot_alloc(15, &wave_set);
    slot_alloc(4, &heart_set);
    slot_alloc(12, &fuse_set);
    slot_alloc(4, &laser_h_set);
    slot_alloc(4, &laser_v_set);
    slot_alloc(5, &faller_set);
    slot_alloc(9, &hogan_set);
    slot_alloc(3, &yaddar_set);
    slot_alloc(1, &elevator_set);
    slot_alloc(7, &gun_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(star_set, 3, "TCANNON.FRS");
    SPRITES(cannon_plate2_set, 3, "CANPLAT.FRS");
    SPRITES(swooper_set, 4, "PRO.FRS");
    SPRITES(grenade_set, 5, "MEGATRTL.FRS");
    SPRITES(wave_set, 6, "WALCANON.FRS");
    SPRITES(heart_set, 8, "HEART.FRS");
    SPRITES(fuse_set, 9, "LZRTRAP.FRS");
    SPRITES(laser_h_set, 9, "LAZERH.FRS");
    SPRITES(laser_v_set, 9, "LAZERV.FRS");
    SPRITES(faller_set, 10, "FALLER.FRS");
    SPRITES(hogan_set, 11, "HOGANMER.FRS");
    SPRITES(yaddar_set, 12, "YADDAR.FRS");
    SPRITES(elevator_set, 13, "ELEVATOR.FRS");
    SPRITES(gun_set, 14, "SLDCANON.FRS");
    SPRITES_DONE();
}

int stage_kuwanger_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x3E, "MMX57.RAW");
    SOUND(0x67, "MMX72.RAW");
    SOUND(0x68, "MMX75.RAW");
    SOUND(0x69, "MMX74.RAW");
    SOUND(0x6A, "MMX73.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(41, &boomer_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(boomer_set, 3, "BOOMER.FRS");
    SPRITES_DONE();
}

void stage_mandrill_maps(void)
{
    unsigned short i;

    LAYERS_1("STG7", "");
    LAYERS_2("STG7", "");
    stage_scroll->right = 0x1c40;
    BANDS();
    if (stages_done & DONE(STAGE_STORM_EAGLE))
        map_copy_area(0, 0x200, 0x10, 0x10, 0, 0x100, 1);
    START_BACK();
}

int stage_mandrill_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "POWER.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(4, "S_CLR.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x3D, "MMX56.RAW");
    SOUND(0x30, "MMX26.RAW");
    SOUND(0x31, "MMX60.RAW");
    SOUND(0x4C, "MMX44.RAW");
    SOUND(0x6B, "MMX61.RAW");
    SOUND(0x6C, "MMX62.RAW");
    SOUND(0x6D, "MMX27.RAW");
    SOUND(0x41, "MMX26.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(11, &star_set);
    slot_alloc(2, &etank_set);
    slot_alloc(15, &grenade_set);
    slot_alloc(32, &roller_set);
    slot_alloc(4, &heart_set);
    slot_alloc(25, &shot_set);
    slot_alloc(21, &tori_set);
    slot_alloc(7, &mole_set);
    slot_alloc(3, &arrow_set);
    slot_alloc(5, &puff_set);
    slot_alloc(39, &foam_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(star_set, 3, "TCANNON.FRS");
    SPRITES(etank_set, 4, "ETANK.FRS");
    SPRITES(grenade_set, 5, "MEGATRTL.FRS");
    SPRITES(roller_set, 6, "BALLD.FRS");
    SPRITES(heart_set, 8, "HEART.FRS");
    SPRITES(shot_set, 9, "GUNBOLT.FRS");
    SPRITES(tori_set, 10, "TORI.FRS");
    SPRITES(mole_set, 11, "MOLEBORE.FRS");
    SPRITES(arrow_set, 12, "SPARK.FRS");
    SPRITES(puff_set, 13, "LIGHTBUG.FRS");
    SPRITES(foam_set, 14, "SLIMER.FRS");
    SPRITES_DONE();
}

int stage_mandrill_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x3E, "MMX57.RAW");
    SOUND(0x5F, "MMX69.RAW");
    SOUND(0x6F, "MMX68.RAW");
    SOUND(0x70, "MMX9G.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(22, &spark_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(spark_set, 3, "SPRKBOSS.FRS");
    SPRITES_DONE();
}

void stage_chameleon_maps(void)
{
    unsigned short i;

    LAYERS_1("STG8", "");
    stage_scroll->right = 0x1e00;
    LAYERS_2("STG8", "");
    BANDS();
    if (stages_done & DONE(STAGE_LAUNCH_OCTOPUS)) {
        map_copy_area(0x110, 0x200, 8, 3, 0x110, 0x1b0, 1);
        map_copy_area(0x110, 0x200, 8, 3, 0x110, 0x1b0, 2);
        map_copy_area(0x250, 0x200, 0xc, 3, 0x250, 0x1a0, 1);
        map_copy_area(0x250, 0x200, 0xc, 3, 0x250, 0x1a0, 2);
        map_copy_area(0x350, 0x200, 0xa, 3, 0x410, 0x1a0, 1);
        map_copy_area(0x350, 0x200, 0xa, 3, 0x410, 0x1a0, 2);
        map_copy_area(0x800, 0x230, 0x30, 0xd, 0x400, 0x230, 1);
        map_copy_area(0x800, 0x230, 0x38, 0xd, 0x400, 0x230, 2);
    }
    START_BACK();
}

int stage_chameleon_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "FOREST.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(3, "DR_2.XMI");
    MUSIC(4, "S_CLR.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x3D, "MMX56.RAW");
    SOUND(0x4D, "MMX9K.RAW");
    SOUND(0x62, "MMX80.RAW");
    SOUND(0x71, "MMX32.RAW");
    SOUND(0x72, "MMX30.RAW");
    SOUND(0x3F, "MMX67.RAW");
    SOUND(0x40, "MMXA6.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(12, &pecker_set);
    slot_alloc(8, &swooper_set);
    slot_alloc(22, &rock_set);
    slot_alloc(14, &axeman_set);
    slot_alloc(4, &heart_set);
    slot_alloc(13, &ball_set);
    slot_alloc(14, &hop_set);
    slot_alloc(9, &hogan_set);
    slot_alloc(36, &capsule_set);
    slot_alloc(33, &drip_set);
    slot_alloc(3, &leaf_set);
    slot_alloc(10, &rubble_set);
    slot_alloc(20, &roadster_set);
    slot_alloc(5, &boulders_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(pecker_set, 3, "PECKER.FRS");
    SPRITES(swooper_set, 4, "PRO.FRS");
    SPRITES(rock_set, 5, "ROCKMAN.FRS");
    SPRITES(axeman_set, 6, "AXEMAN.FRS");
    SPRITES(heart_set, 8, "HEART.FRS");
    SPRITES(ball_set, 9, "HOPPER.FRS");
    SPRITES(hop_set, 10, "PLANTY.FRS");
    SPRITES(hogan_set, 11, "HOGANMER.FRS");
    SPRITES(capsule_set, 12, "POWERUP.FRS");
    SPRITES(drip_set, 12, "LITE.FRS");
    SPRITES(leaf_set, 18, "LEAVES.FRS");
    SPRITES(rubble_set, 19, "EXPBLOCK.FRS");
    SPRITES(roadster_set, 23, "RT_55J.FRS");
    SPRITES(boulders_set, 24, "BOULDERS.FRS");
    SPRITES_DONE();
}

int stage_chameleon_boss(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    SOUND_FIRST(0x3E, "MMX57.RAW");
    SOUND(0x63, "MMX82.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(8, &boss_door_set);
    slot_alloc(46, &drop_set);
    SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
    SPRITES(drop_set, 3, "STNGBOSS.FRS");
    SPRITES_DONE();
}

void stage_sigma1_maps(void)
{
    unsigned short i;

    LAYERS_1("BOS0", "");
    stage_scroll->right = 0x1540;
    LAYERS_2("BOS0", "");
    BANDS();
    START_BACK();
}

int stage_sigma1_sprites(void)
{
    music_stop();
    MUSIC_FIRST(0, "UNDER.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(5, "ZERO.XMI");
    MUSIC(6, "OP_TALK.XMI");
    MUSIC(7, "OP_BOSS.XMI");
    MUSIC(4, "S_CLR.XMI");
    if (!(game_flags & (G_HALFWAY | G_AT_BOSS)))
        stage_part = 0;
    else if (!(game_flags & G_AT_BOSS) && !(stages_done & DONE_ZERO_DIES))
        stage_part = 0;
    else if (!(game_flags & G_AT_BOSS))
        stage_part = 1;
    else
        stage_part = 2;
    return stage_sigma1_part();
}

int stage_sigma1_part(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    slot_next = 0;
    switch (stage_part) {
    case 0:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x41, "MMX26.RAW");
        SOUND(0x31, "MMX60.RAW");
        SOUND(0x30, "MMX26.RAW");
        SOUND(0x38, "MMX49.RAW");
        SOUND(0x39, "MMX50.RAW");
        SOUND(0x3A, "MMX51.RAW");
        SOUND(0x3B, "MMX65.RAW");
        SOUND(0x3C, "MMX52.RAW");
        SOUND(0x73, "MMX27.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(11, &star_set);
        slot_alloc(4, &cannon_plate2_set);
        slot_alloc(8, &swooper_set);
        slot_alloc(15, &grenade_set);
        slot_alloc(32, &roller_set);
        slot_alloc(25, &shot_set);
        slot_alloc(22, &rider_set);
        slot_alloc(21, &block_set);
        slot_alloc(18, &net_set);
        slot_alloc(49, &zero_set);
        slot_alloc(13, &talk_icon_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(star_set, 3, "TCANNON.FRS");
        SPRITES(cannon_plate2_set, 3, "CANPLAT.FRS");
        SPRITES(swooper_set, 4, "PRO.FRS");
        SPRITES(grenade_set, 5, "MEGATRTL.FRS");
        SPRITES(roller_set, 6, "BALLD.FRS");
        SPRITES(shot_set, 9, "GUNBOLT.FRS");
        SPRITES(rider_set, 13, "RB_BSS01.FRS");
        SPRITES(block_set, 13, "RB_BSS02.FRS");
        SPRITES(net_set, 13, "VILE.FRS");
        SPRITES(zero_set, 14, "ZERO.FRS");
        SPRITES(zero_set + 37, 12, "ZCAP.FRS");
        SPRITES(talk_icon_set, 112, "TALKICON.FRS");
        break;
    case 1:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x5A, "MMX77.RAW");
        SOUND(0x67, "MMX72.RAW");
        SOUND(0x68, "MMX75.RAW");
        SOUND(0x69, "MMX74.RAW");
        SOUND(0x6A, "MMX73.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(15, &wave_set);
        slot_alloc(12, &fuse_set);
        slot_alloc(4, &laser_h_set);
        slot_alloc(4, &laser_v_set);
        slot_alloc(5, &faller_set);
        slot_alloc(9, &hogan_set);
        slot_alloc(41, &boomer_set);
        slot_alloc(37, &zero_set);
        slot_alloc(13, &talk_icon_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(wave_set, 6, "WALCANON.FRS");
        SPRITES(fuse_set, 9, "LZRTRAP.FRS");
        SPRITES(laser_h_set, 9, "LAZERH.FRS");
        SPRITES(laser_v_set, 9, "LAZERV.FRS");
        SPRITES(faller_set, 10, "FALLER.FRS");
        SPRITES(hogan_set, 11, "HOGANMER.FRS");
        SPRITES(boomer_set, 3, "BOOMER.FRS");
        SPRITES(zero_set, 14, "ZERO.FRS");
        SPRITES(talk_icon_set, 112, "TALKICON.FRS");
        break;
    case 2:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x73, "MMX27.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(12, &walker_set);
        slot_alloc(8, &swooper_set);
        slot_alloc(8, &seeker_set);
        slot_alloc(23, &crawler_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(walker_set, 3, "SPIKEY.FRS");
        SPRITES(swooper_set, 4, "PRO.FRS");
        SPRITES(seeker_set, 5, "HATMAN.FRS");
        SPRITES(crawler_set, 8, "BOSSPDR.FRS");
        break;
    }
    stage_part++;
    SPRITES_DONE();
}

void stage_sigma2_maps(void)
{
    unsigned short i;

    LAYERS_1("BOS1", "");
    stage_scroll->right = 0x1340;
    LAYERS_2("BOS1", "");
    BANDS();
    START_BACK();
}

int stage_sigma2_sprites(void)
{
    long part;

    music_stop();
    MUSIC_FIRST(0, "CITY.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(7, "OP_BOSS.XMI");
    MUSIC(4, "S_CLR.XMI");
    part = stage_part;
    if (!(game_flags & (G_HALFWAY | G_AT_BOSS)))
        stage_part = 0;
    else if (!(game_flags & G_AT_BOSS))
        stage_part = part - 1;
    else
        stage_part = 2;
    return stage_sigma2_part();
}

int stage_sigma2_part(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    slot_next = 0;
    switch (stage_part) {
    case 0:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x4F, "MMX99.RAW");
        SOUND(0x50, "MMX9A.RAW");
        SOUND(0x51, "MMX66.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(12, &ring_set);
        slot_alloc(21, &tori_set);
        slot_alloc(6, &platform2_set);
        slot_alloc(30, &ice_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(ring_set, 9, "MECHBAT.FRS");
        SPRITES(tori_set, 10, "TORI.FRS");
        SPRITES(platform2_set, 23, "PLATFRM2.FRS");
        SPRITES(ice_set, 3, "PENGBOSS.FRS");
        break;
    case 1:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x62, "MMX80.RAW");
        SOUND(0x61, "MMX81.RAW");
        SOUND(0x63, "MMX82.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(11, &star_set);
        slot_alloc(4, &cannon_plate2_set);
        slot_alloc(33, &egg_set);
        slot_alloc(15, &wave_set);
        slot_alloc(5, &faller_set);
        slot_alloc(13, &mineman_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(star_set, 3, "TCANNON.FRS");
        SPRITES(cannon_plate2_set, 3, "CANPLAT.FRS");
        SPRITES(egg_set, 4, "EAGLBOSS.FRS");
        SPRITES(wave_set, 6, "WALCANON.FRS");
        SPRITES(faller_set, 10, "FALLER.FRS");
        SPRITES(mineman_set, 18, "MINEMAN.FRS");
        break;
    case 2:
        SOUNDS_CLEAR();
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x73, "MMX27.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(12, &walker_set);
        slot_alloc(12, &ring_set);
        slot_alloc(9, &hogan_set);
        slot_alloc(17, &spit_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(walker_set, 3, "SPIKEY.FRS");
        SPRITES(ring_set, 9, "MECHBAT.FRS");
        SPRITES(hogan_set, 11, "HOGANMER.FRS");
        SPRITES(spit_set, 12, "EYEBOSS.FRS");
        break;
    }
    stage_part++;
    SPRITES_DONE();
}

void stage_sigma3_maps(void)
{
    unsigned short i;

    LAYERS_1("BOS2", "");
    stage_scroll->right = 0x1280;
    LAYERS_2("BOS2", "");
    BANDS();
    START_BACK();
}

int stage_sigma3_sprites(void)
{
    long part;

    music_stop();
    MUSIC_FIRST(0, "BOSS.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(7, "OP_BOSS.XMI");
    MUSIC(4, "S_CLR.XMI");
    part = stage_part;
    if (!(game_flags & (G_HALFWAY | G_AT_BOSS)))
        stage_part = 0;
    else if (!(game_flags & G_AT_BOSS))
        stage_part = part - 1;
    else
        stage_part = 5;
    return stage_sigma3_part();
}

int stage_sigma3_part(void)
{
    unsigned short i;

    SOUNDS_CLEAR();
    slot_next = 0;
    switch (stage_part) {
    case 0:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x41, "MMX26.RAW");
        SOUND(0x55, "MMX44.RAW");
        SOUND(0x56, "MMX64.RAW");
        SOUND(0x57, "MMX63.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(11, &star_set);
        slot_alloc(15, &grenade_set);
        slot_alloc(36, &wheel_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(star_set, 3, "TCANNON.FRS");
        SPRITES(grenade_set, 5, "MEGATRTL.FRS");
        SPRITES(wheel_set, 8, "DILOBOSS.FRS");
        break;
    case 1:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(12, &ring_set);
        slot_alloc(13, &mineman_set);
        slot_alloc(46, &drop_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(ring_set, 9, "MECHBAT.FRS");
        SPRITES(mineman_set, 18, "MINEMAN.FRS");
        SPRITES(drop_set, 3, "STNGBOSS.FRS");
        break;
    case 2:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x5F, "MMX69.RAW");
        SOUND(0x6F, "MMX68.RAW");
        SOUND(0x70, "MMX9G.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(13, &mineman_set);
        slot_alloc(7, &mole_set);
        slot_alloc(22, &spark_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(mole_set, 11, "MOLEBORE.FRS");
        SPRITES(mineman_set, 18, "MINEMAN.FRS");
        SPRITES(spark_set, 3, "SPRKBOSS.FRS");
        break;
    case 3:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x4A, "MMX26.RAW");
        SOUND(0x4B, "MMX45.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(21, &burst_set);
        slot_alloc(99, &missile_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(burst_set, 4, "GULPER.FRS");
        SPRITES(missile_set, 8, "OCTOBOSS.FRS");
        break;
    case 4:
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x5C, "MMX78.RAW");
        SOUND(0x5D, "MMX83.RAW");
        SOUND(0x5E, "MMX84.RAW");
        SOUND(0x5F, "MMX69.RAW");
        SOUND(0x60, "MMXA3.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(11, &star_set);
        slot_alloc(46, &flare_set);
        slot_alloc(12, &fuse_set);
        slot_alloc(4, &laser_h_set);
        slot_alloc(4, &laser_v_set);
        slot_alloc(5, &faller_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(star_set, 3, "TCANNON.FRS");
        SPRITES(flare_set, 4, "FLAMBOSS.FRS");
        SPRITES(fuse_set, 9, "LZRTRAP.FRS");
        SPRITES(laser_h_set, 9, "LAZERH.FRS");
        SPRITES(laser_v_set, 9, "LAZERV.FRS");
        SPRITES(faller_set, 10, "FALLER.FRS");
        break;
    case 5:
        SOUNDS_CLEAR();
        SOUND_FIRST(0x3D, "MMX56.RAW");
        SOUND(0x3E, "MMX57.RAW");
        SOUND(0x31, "MMX60.RAW");
        SOUND(0x56, "MMX64.RAW");
        SOUND(0x74, "MMXA7.RAW");
        SOUND(0x73, "MMX27.RAW");
        SOUNDS_DONE();
        slot_alloc(8, &boss_door_set);
        slot_alloc(25, &flash_set);
        SPRITES_FIRST(boss_door_set, 7, "BOSSDOOR.FRS");
        SPRITES(flash_set, 3, "DREX.FRS");
        break;
    }
    stage_part++;
    SPRITES_DONE();
}

void stage_sigma4_maps(void)
{
    unsigned short i;

    LAYERS_1("BOS3", "");
    stage_scroll->right = 0x140;
    LAYERS_2("BOS3", "");
    BANDS();
    START_BACK();
}

int stage_sigma4_sprites(void)
{
    unsigned short i;

    music_stop();
    MUSIC_FIRST(0, "LAST.XMI");
    MUSIC(1, "BOSS_APP.XMI");
    MUSIC(3, "ST_B_PRE.XMI");
    MUSIC(2, "ST_BOSS.XMI");
    MUSIC(7, "SHIGMA_A.XMI");
    MUSIC(5, "LABO.XMI");
    MUSIC(6, "SHIGMA_B.XMI");
    SOUNDS_CLEAR();
    SOUND_FIRST(0x75, "MMX9L.RAW");
    SOUND(0x5E, "MMX9E.RAW");
    SOUND(0x76, "MMXA4.RAW");
    SOUND(0x4C, "MMX44.RAW");
    SOUND(0x57, "MMX63.RAW");
    SOUND(0x73, "MMX27.RAW");
    SOUND(0x6C, "MMX62.RAW");
    SOUND(0x40, "MMXA6.RAW");
    SOUNDS_DONE();
    slot_next = 0;
    slot_alloc(9, &worm_set);
    slot_alloc(35, &flame_set);
    slot_alloc(19, &beam_set);
    slot_alloc(48, &spike_set);
    SPRITES_FIRST(worm_set, 3, "WORM.FRS");
    SPRITES(flame_set, 4, "DOG.FRS");
    SPRITES(beam_set, 6, "SIGMA.FRS");
    SPRITES(spike_set, 9, "SIGHEAD.FRS");
    SPRITES_DONE();
}

int stage_no_boss(void)
{
    slot_next = 0;
    return SPRITES_LEFT;
}

/* X's own frames, the effects', the energy bars' and the sounds every stage has */
void load_common_assets(void)
{
    load_end = load_sprite_file("MEGAXTRA.FRS", extra_frames, sprite_memory_end, 0x1F400, palette_sets[0]);
    load_end = load_sprite_file("MMX_ICN.FRS", fx_frames, load_end, common_memory_end - load_end,
                                palette_sets[0]);
    load_end = load_sprite_file("VRAM.FRS", vram_frames, load_end, common_memory_end - load_end,
                                palette_sets[114]);
    common_free = load_end;
    load_end = sound_load("MMX00.RAW", 1, effects_buffer, 0x3B800);
    SOUND(0x02, "MMX01.RAW");
    SOUND(0x14, "MMX02.RAW");
    SOUND(0x15, "MMX02A.RAW");
    SOUND(0x29, "MMXA5.RAW");
    SOUND(0x16, "MMX05.RAW");
    SOUND(0x17, "MMX06.RAW");
    SOUND(0x18, "MMX07.RAW");
    SOUND(0x19, "MMX08.RAW");
    SOUND(0x1A, "MMX40.RAW");
    SOUND(0x1B, "MMX09.RAW");
    SOUND(0x1C, "MMX13.RAW");
    SOUND(0x1D, "MMX15.RAW");
    SOUND(0x1E, "MMX11.RAW");
    SOUND(0x1F, "MMX12.RAW");
    SOUND(0x20, "MMX37.RAW");
    SOUND(0x21, "MMX34.RAW");
    SOUND(0x22, "MMX35.RAW");
    SOUND(0x23, "MMX16.RAW");
    SOUND(0x24, "MMX17.RAW");
    SOUND(0x25, "MMX18.RAW");
    SOUND(0x26, "MMX29.RAW");
    SOUND(0x27, "MMX23.RAW");
    SOUND(0x28, "MMX32.RAW");
    effects_end = load_end;
}

/* X's frames, by the armour he has (a bit per part) */
void x_frames_load(int armour)
{
    if (armour >= 0 && armour < 16) {
        load_end = load_sprite_file(x_files[armour].name, x_frames, common_memory_end, 0x1D200,
                                    palette_sets[0]);
        x_sprites_size = load_end - common_memory_end;
    }
}

/* a weapon's frames and sounds */
void weapon_load(int id)
{
    if (id >= 0 && id < 9 && weapon_files[id].name[0]) {
        load_end = load_sprite_file(weapon_files[id].name, &fx_frames[61], common_free,
                                    common_memory_end - common_free,
                                    palette_sets[weapon_files[id].colours]);
        if (load_end - sprite_memory_end > common_most)
            common_most = load_end - sprite_memory_end;
    }
    weapon_sounds_load(id);
}

#define WEAPON_SOUNDS_CLEAR() \
    for (i = 3; i < 19; i++) { \
        sound_table[i].start = 0; \
        sound_table[i].len = 0; \
    }
#define WEAPON_SOUND_FIRST(id, file) load_end = sound_load(file, id, weapon_sounds, 0x4000)
#define WEAPON_SOUND(id, file) \
    load_end = sound_load(file, id, load_end, (char *)song_table - load_end)
#define WEAPON_SOUNDS_DONE() \
    if (load_end - weapon_sounds > weapon_sounds_most) \
        weapon_sounds_most = load_end - weapon_sounds

void weapon_sounds_load(int id)
{
    long i;

    WEAPON_SOUNDS_CLEAR();
    switch (id) {
    case 0:
        WEAPON_SOUND_FIRST(3, "MMX03.RAW");
        WEAPON_SOUND(4, "MMX04.RAW");
        break;
    case 1:
        WEAPON_SOUND_FIRST(5, "MMX88.RAW");
        break;
    case 2:
        WEAPON_SOUND_FIRST(13, "MMX94.RAW");
        break;
    case 3:
        WEAPON_SOUND_FIRST(6, "MMX93.RAW");
        WEAPON_SOUND(7, "MMX36.RAW");
        WEAPON_SOUND(8, "MMX92.RAW");
        break;
    case 4:
        WEAPON_SOUND_FIRST(9, "MMX89.RAW");
        break;
    case 5:
        WEAPON_SOUND_FIRST(10, "MMX91.RAW");
        break;
    case 6:
        WEAPON_SOUND_FIRST(12, "MMX96.RAW");
        break;
    case 7:
        WEAPON_SOUND_FIRST(11, "MMX90.RAW");
        break;
    case 8:
        load_end = weapon_sounds;
        break;
    }
    WEAPON_SOUNDS_DONE();
}

/* for talking (dialog_run) */
void talk_sounds_load(void)
{
    long i;

    WEAPON_SOUNDS_CLEAR();
    WEAPON_SOUND_FIRST(14, "MMX36.RAW");
    WEAPON_SOUND(16, "MMX10.RAW");
    WEAPON_SOUNDS_DONE();
}

/* the winning pose's, in place of the weapon's */
void win_sound_load(void)
{
    long i;

    WEAPON_SOUNDS_CLEAR();
    WEAPON_SOUND_FIRST(15, "MMX39.RAW");
    WEAPON_SOUNDS_DONE();
}

/* for the save screen */
void save_sounds_load(void)
{
    long i;

    WEAPON_SOUNDS_CLEAR();
    WEAPON_SOUND_FIRST(15, "MMX39.RAW");
    WEAPON_SOUND(17, "MMX38.RAW");
    WEAPON_SOUND(19, "MMX9R.RAW");
    WEAPON_SOUNDS_DONE();
}

/* for the status screen */
void status_sounds_load(void)
{
    long i;

    WEAPON_SOUNDS_CLEAR();
    WEAPON_SOUND_FIRST(15, "MMX39.RAW");
    WEAPON_SOUND(17, "MMX38.RAW");
    WEAPON_SOUND(18, "MMX9B.RAW");
    WEAPON_SOUNDS_DONE();
}
