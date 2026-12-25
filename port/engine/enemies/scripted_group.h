/* Made by tools/port_enemies.py: where what scripted_group.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define anim_scripts             IN_GAME(anim_scripts, 0x13D8B4)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define anim_frame               IN_GAME(anim_frame, 0x29F1B0)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define anim_arg_1               IN_GAME(anim_arg_1, 0x2AF796)
#define anim_arg_2               IN_GAME(anim_arg_2, 0x2AF798)
#define anim_arg_3               IN_GAME(anim_arg_3, 0x2AF79A)

static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define anim_run                 game_anim_run
#define object_despawn_off       game_object_despawn_off
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define object_spawn             game_object_spawn
