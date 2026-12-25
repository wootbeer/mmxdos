/* Made by tools/port_enemies.py: where what airship_door.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_free_y            IN_GAME(camera_free_y, 0x082AD2)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define camera_sliding_y         IN_GAME(camera_sliding_y, 0x082AD6)
#define x_posed                  IN_GAME(x_posed, 0x082AEE)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define eagle_arena_script       IN_GAME(eagle_arena_script, 0x14116C)
#define airship_door_script      IN_GAME(airship_door_script, 0x1411A4)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define boss_door_set            IN_GAME(boss_door_set, 0x29F148)
#define game_flags               IN_GAME(game_flags, 0x29F1B8)
#define stages_done              IN_GAME(stages_done, 0x29F1C8)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define camera_target_y          IN_GAME(camera_target_y, 0x29F1E4)
#define stage                    IN_GAME(stage, 0x29F1F4)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline void game_map_copy_area(int p0, int p1, int p2, int p3, int p4, int p5, int p6) { n_map_copy_area((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, (uint32_t)p4, (uint32_t)p5, (uint32_t)p6); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_camera_update(int p0) { e_camera_update((uint32_t)p0); }
#define anim_run                 game_anim_run
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define object_spawn_at          game_object_spawn_at
#define object_save_box          game_object_save_box
#define hitbox_collide           game_hitbox_collide
#define map_copy_area            game_map_copy_area
#define sound_play               game_sound_play
#define camera_update            game_camera_update
