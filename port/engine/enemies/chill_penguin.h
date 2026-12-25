/* Made by tools/port_enemies.py: where what chill_penguin.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_free_y            IN_GAME(camera_free_y, 0x082AD2)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define x_posed                  IN_GAME(x_posed, 0x082AEE)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define stage_load_boss          IN_GAME(stage_load_boss, 0x083BBA)
#define vent_frames              IN_GAME(vent_frames, 0x13C060)
#define chill_penguin_script     IN_GAME(chill_penguin_script, 0x13C180)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define boss_bar_frame           IN_GAME(boss_bar_frame, 0x288420)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define ice_set                  IN_GAME(ice_set, 0x29F0F4)
#define drip_set                 IN_GAME(drip_set, 0x29F10C)
#define the_weapon               IN_GAME(weapon, 0x29F19C)
#define sprites_loaded           IN_GAME(sprites_loaded, 0x29F1B4)
#define light_next               IN_GAME(light_next, 0x29F1C0)
#define stages_done              IN_GAME(stages_done, 0x29F1C8)
#define room_right               IN_GAME(room_right, 0x29F1DC)
#define stage                    IN_GAME(stage, 0x29F1F4)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)
#define penguin_wind             IN_GAME(penguin_wind, 0x2B2620)
#define penguin_wind_way         IN_GAME(penguin_wind_way, 0x2B2624)
#define penguin_wind_time        IN_GAME(penguin_wind_time, 0x2B2628)

static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_music_play(int p0, int p1) { e_music_play((uint32_t)p0, (uint32_t)p1); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_block_picture_copy(unsigned short p0, int p1, int p2) { return (int)CALL(0x0350E5, (uint32_t)p0, (uint32_t)p1, (uint32_t)p2); }
static inline void game_map_copy_area(int p0, int p1, int p2, int p3, int p4, int p5, int p6) { n_map_copy_area((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, (uint32_t)p4, (uint32_t)p5, (uint32_t)p6); }
static inline void game_anim_call(void *p0, void *p1, unsigned short p2) { n_anim_call(AT(p0), AT(p1), (uint32_t)p2); }
static inline short game_layer_render(void *p0, int p1, short p2) { return (short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline void game_meter_draw(int p0, int p1, int p2, int p3, void *p4) { n_meter_draw((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline void game_object_flash(void *p0) { e_object_flash(AT(p0)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_music_set_volume(int p0, int p1) { e_music_set_volume((uint32_t)p0, (uint32_t)p1); }
#define object_set_frame         game_object_set_frame
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define anim_run                 game_anim_run
#define music_play               game_music_play
#define rand                     game_rand
#define object_spawn             game_object_spawn
#define sound_play               game_sound_play
#define block_picture_copy       game_block_picture_copy
#define map_copy_area            game_map_copy_area
#define anim_call                game_anim_call
#define layer_render             game_layer_render
#define anim_goto                game_anim_goto
#define hitbox_collide           game_hitbox_collide
#define meter_draw               game_meter_draw
#define object_flash             game_object_flash
#define object_hurt_player       game_object_hurt_player
#define music_set_volume         game_music_set_volume
