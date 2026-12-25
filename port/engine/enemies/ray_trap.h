/* Made by tools/port_enemies.py: where what ray_trap.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define ray_trap_script          IN_GAME(ray_trap_script, 0x13A564)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define fuse_set                 IN_GAME(fuse_set, 0x29F0AC)
#define game_flags               IN_GAME(game_flags, 0x29F1B8)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_object_aim_at(void *p0, int p1, int p2, int p3) { n_object_aim_at(AT(p0), (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_save_box          game_object_save_box
#define anim_run                 game_anim_run
#define object_aim_at            game_object_aim_at
#define object_spawn             game_object_spawn
#define sound_play               game_sound_play
#define object_set_frame         game_object_set_frame
#define object_hurt_player       game_object_hurt_player
