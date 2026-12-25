/* Made by tools/port_enemies.py: where what burner_platform.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define burner_platform_script   IN_GAME(burner_platform_script, 0x13AECC)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define platform1_set            IN_GAME(platform1_set, 0x29F060)
#define burner_set               IN_GAME(burner_set, 0x29F0B4)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)

static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
static inline short game_spawn_in_view_x(void *p0, short p1) { return (short)n_spawn_in_view_x(AT(p0), (uint32_t)p1); }
static inline short game_object_despawn_off_x(void *p0, void *p1) { return (short)n_object_despawn_off_x(AT(p0), AT(p1)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define anim_goto                game_anim_goto
#define spawn_in_view_x          game_spawn_in_view_x
#define object_despawn_off_x     game_object_despawn_off_x
#define object_save_box          game_object_save_box
#define object_set_frame         game_object_set_frame
#define object_spawn_at          game_object_spawn_at
#define anim_run                 game_anim_run
