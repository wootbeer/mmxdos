/* Made by tools/port_enemies.py: where what moving_platform.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define moving_platform_script   IN_GAME(moving_platform_script, 0x13B428)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define platform2_set            IN_GAME(platform2_set, 0x29F094)
#define stage                    IN_GAME(stage, 0x29F1F4)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define anim_arg_2               IN_GAME(anim_arg_2, 0x2AF798)
#define anim_arg_3               IN_GAME(anim_arg_3, 0x2AF79A)
#define anim_arg_4               IN_GAME(anim_arg_4, 0x2AF79C)
#define anim_arg_5               IN_GAME(anim_arg_5, 0x2AF79E)

static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline short game_spawn_in_view_x(void *p0, short p1) { return (short)n_spawn_in_view_x(AT(p0), (uint32_t)p1); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline short game_object_despawn_off_x(void *p0, void *p1) { return (short)n_object_despawn_off_x(AT(p0), AT(p1)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
#define object_reset             game_object_reset
#define spawn_in_view_x          game_spawn_in_view_x
#define palette_set_band         game_palette_set_band
#define object_despawn_off_x     game_object_despawn_off_x
#define object_save_box          game_object_save_box
#define anim_run                 game_anim_run
#define anim_goto                game_anim_goto
#define object_set_frame         game_object_set_frame
#define object_spawn_at          game_object_spawn_at
