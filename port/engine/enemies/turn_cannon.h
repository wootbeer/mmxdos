/* Made by tools/port_enemies.py: where what turn_cannon.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define turn_cannon_script       IN_GAME(turn_cannon_script, 0x13F63C)
#define turn_cannon_hung_script  IN_GAME(turn_cannon_hung_script, 0x13F87C)
#define turn_cannon_lift_script  IN_GAME(turn_cannon_lift_script, 0x13FABC)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define star_set                 IN_GAME(star_set, 0x29F088)
#define anim_frame               IN_GAME(anim_frame, 0x29F1B0)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define spawner                  IN_GAME(spawner, 0x2AF92E)

static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define anim_run                 game_anim_run
#define object_spawn             game_object_spawn
#define object_hurt_player       game_object_hurt_player
