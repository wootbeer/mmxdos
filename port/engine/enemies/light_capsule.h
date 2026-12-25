/* Made by tools/port_enemies.py: where what light_capsule.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_free_y            IN_GAME(camera_free_y, 0x082AD2)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define camera_sliding_y         IN_GAME(camera_sliding_y, 0x082AD6)
#define player_energy_max        IN_GAME(player_energy_max, 0x082AD8)
#define shake_time               IN_GAME(shake_time, 0x082AEA)
#define weapon_bands             IN_GAME(weapon_bands, 0x082AF2)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define bit_masks                IN_GAME(bit_masks, 0x083AD6)
#define keys2_held               IN_GAME(keys2_held, 0x09291D)
#define vent_frames              IN_GAME(vent_frames, 0x13C060)
#define light_capsule_script     IN_GAME(light_capsule_script, 0x13C070)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define x_frame_80               IN_GAME(x_frame_80, 0x292298)
#define weapon_energy            IN_GAME(weapon_energy, 0x29EBF8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define drip_set                 IN_GAME(drip_set, 0x29F10C)
#define the_weapon               IN_GAME(weapon, 0x29F19C)
#define charge_level             IN_GAME(charge_level, 0x29F1BC)
#define stages_done              IN_GAME(stages_done, 0x29F1C8)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define camera_target_y          IN_GAME(camera_target_y, 0x29F1E4)
#define lives                    IN_GAME(lives, 0x29F1F0)
#define stage                    IN_GAME(stage, 0x29F1F4)
#define upgrade_bits             IN_GAME(upgrade_bits, 0x2AF790)
#define upgrades                 IN_GAME(upgrades, 0x2AF790)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define anim_arg_2               IN_GAME(anim_arg_2, 0x2AF798)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)
#define script_keys2             IN_GAME(script_keys2, 0x2AFFE5)
#define script_keys              IN_GAME(script_keys, 0x2AFFE7)

static inline short game_object_despawn_off_x(void *p0, void *p1) { return (short)n_object_despawn_off_x(AT(p0), AT(p1)); }
static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view_x(void *p0, short p1) { return (short)n_spawn_in_view_x(AT(p0), (uint32_t)p1); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_music_play(int p0, int p1) { e_music_play((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_dialog_run(int p0, unsigned short p1) { return (int)CALL(0x015248, (uint32_t)p0, (uint32_t)p1); }
static inline void game_x_frames_load(int p0) { e_x_frames_load((uint32_t)p0); }
static inline void game_weapon_load(int p0) { CALL(0x033276, (uint32_t)p0); }
static inline void game_win_sound_load(void) { CALL0(0x0334EA); }
static inline void game_weapon_sounds_load(int p0) { CALL(0x03330D, (uint32_t)p0); }
#define object_despawn_off_x     game_object_despawn_off_x
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view_x          game_spawn_in_view_x
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_save_box          game_object_save_box
#define anim_run                 game_anim_run
#define sound_play               game_sound_play
#define rand                     game_rand
#define object_spawn             game_object_spawn
#define music_play               game_music_play
#define object_set_frame         game_object_set_frame
#define dialog_run               game_dialog_run
#define x_frames_load            game_x_frames_load
#define weapon_load              game_weapon_load
#define win_sound_load           game_win_sound_load
#define weapon_sounds_load       game_weapon_sounds_load
