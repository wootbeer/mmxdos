/* Made by tools/port_enemies.py: where what anglerge.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define shake                    IN_GAME(shake, 0x082AE6)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define anglerge_propeller_frames IN_GAME(anglerge_propeller_frames, 0x140748)
#define anglerge_front_script_1  IN_GAME(anglerge_front_script_1, 0x140758)
#define anglerge_back_script_1   IN_GAME(anglerge_back_script_1, 0x14089C)
#define anglerge_front_script_2  IN_GAME(anglerge_front_script_2, 0x140950)
#define anglerge_back_script_2   IN_GAME(anglerge_back_script_2, 0x140A28)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define ember_set                IN_GAME(ember_set, 0x29F13C)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)
#define anglerge_old_right       IN_GAME(anglerge_old_right, 0x2B28DC)
#define anglerge_old_left        IN_GAME(anglerge_old_left, 0x2B28E0)

static inline short game_spawn_in_view_x(void *p0, short p1) { return (short)n_spawn_in_view_x(AT(p0), (uint32_t)p1); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_drop_random_item(void *p0) { n_drop_random_item(AT(p0)); }
static inline void game_object_flash(void *p0) { e_object_flash(AT(p0)); }
#define spawn_in_view_x          game_spawn_in_view_x
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define sound_play               game_sound_play
#define rand                     game_rand
#define object_spawn             game_object_spawn
#define anim_run                 game_anim_run
#define object_hurt_player       game_object_hurt_player
#define drop_random_item         game_drop_random_item
#define object_flash             game_object_flash
