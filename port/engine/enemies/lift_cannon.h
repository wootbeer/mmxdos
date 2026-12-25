/* Made by tools/port_enemies.py: where what lift_cannon.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define lift_cannon_script       IN_GAME(lift_cannon_script, 0x1405C8)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define cannon_plate2_set        IN_GAME(cannon_plate2_set, 0x29F07C)
#define star_set                 IN_GAME(star_set, 0x29F088)
#define stage                    IN_GAME(stage, 0x29F1F4)

static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_spawn_in_view_x(void *p0, short p1) { return (short)n_spawn_in_view_x(AT(p0), (uint32_t)p1); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define spawn_in_view_x          game_spawn_in_view_x
#define object_save_box          game_object_save_box
#define anim_run                 game_anim_run
