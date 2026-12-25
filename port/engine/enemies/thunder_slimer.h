/* Made by tools/port_enemies.py: where what thunder_slimer.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_free_y            IN_GAME(camera_free_y, 0x082AD2)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define camera_sliding_y         IN_GAME(camera_sliding_y, 0x082AD6)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define thunder_slimer_script    IN_GAME(thunder_slimer_script, 0x141528)
#define slimer_bob               IN_GAME(slimer_bob, 0x1416FC)
#define slimer_blink_frames      IN_GAME(slimer_blink_frames, 0x14171C)
#define slimer_land_frames       IN_GAME(slimer_land_frames, 0x141734)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define foam_set                 IN_GAME(foam_set, 0x29F044)
#define stages_done              IN_GAME(stages_done, 0x29F1C8)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define room_right               IN_GAME(room_right, 0x29F1DC)
#define camera_target_y          IN_GAME(camera_target_y, 0x29F1E4)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define frame_count              IN_GAME(frame_count, 0x29F248)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline void game_palette_set_band(int p0, int p1, short p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, short p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline unsigned short game_layer_render(void *p0, int p1, short p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_anim_call(void *p0, void *p1, unsigned short p2) { n_anim_call(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
#define object_set_frame         game_object_set_frame
#define object_spawn_at          game_object_spawn_at
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define layer_render             game_layer_render
#define anim_run                 game_anim_run
#define sound_play               game_sound_play
#define rand                     game_rand
#define anim_call                game_anim_call
#define object_spawn             game_object_spawn
#define object_hurt_player       game_object_hurt_player
