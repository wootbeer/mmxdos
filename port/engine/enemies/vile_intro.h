/* Made by tools/port_enemies.py: where what vile_intro.c uses is in the game. */
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define vile_intro_land          IN_GAME(vile_intro_land, 0x13D11E)
#define vile_intro_punch         IN_GAME(vile_intro_punch, 0x13D16E)
#define vile_intro_punch_body    IN_GAME(vile_intro_punch_body, 0x13D172)
#define vile_intro_punch_arm     IN_GAME(vile_intro_punch_arm, 0x13D176)
#define vile_intro_walk          IN_GAME(vile_intro_walk, 0x13D1BE)
#define vile_intro_crouch        IN_GAME(vile_intro_crouch, 0x13D20E)
#define vile_intro_rise          IN_GAME(vile_intro_rise, 0x13D25E)
#define vile_intro_fire          IN_GAME(vile_intro_fire, 0x13D2AE)
#define vile_intro_hold          IN_GAME(vile_intro_hold, 0x13D2FE)
#define vile_intro_hold_body     IN_GAME(vile_intro_hold_body, 0x13D302)
#define vile_intro_hold_arm      IN_GAME(vile_intro_hold_arm, 0x13D306)
#define vile_intro_script        IN_GAME(vile_intro_script, 0x13D34E)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define player_distance          IN_GAME(player_distance, 0x29EFDC)
#define block_set                IN_GAME(block_set, 0x29F160)
#define rider_set                IN_GAME(rider_set, 0x29F174)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define anim_arg_2               IN_GAME(anim_arg_2, 0x2AF798)
#define vile_scene               IN_GAME(vile_scene, 0x2AF7AE)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_music_set_volume(int p0, int p1) { e_music_set_volume((uint32_t)p0, (uint32_t)p1); }
static inline int game_dialog_run(int p0, unsigned short p1) { return (int)CALL(0x015248, (uint32_t)p0, (uint32_t)p1); }
static inline void game_music_play(int p0, int p1) { e_music_play((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_flash(void *p0) { e_object_flash(AT(p0)); }
static inline void game_object_aim_at(void *p0, int p1, int p2, int p3) { n_object_aim_at(AT(p0), (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline void game_object_step(void *p0) { n_object_step(AT(p0)); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_save_box          game_object_save_box
#define object_set_frame         game_object_set_frame
#define object_hurt_player       game_object_hurt_player
#define sound_play               game_sound_play
#define object_spawn             game_object_spawn
#define object_spawn_at          game_object_spawn_at
#define layer_render             game_layer_render
#define rand                     game_rand
#define anim_run                 game_anim_run
#define music_set_volume         game_music_set_volume
#define dialog_run               game_dialog_run
#define music_play               game_music_play
#define object_flash             game_object_flash
#define object_aim_at            game_object_aim_at
#define object_step              game_object_step
#define hitbox_collide           game_hitbox_collide
