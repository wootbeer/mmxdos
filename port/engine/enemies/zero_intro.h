/* Made by tools/port_enemies.py: where what zero_intro.c uses is in the game. */
#define sound_effects_on         IN_GAME(sound_effects_on, 0x082ABC)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define zero_intro_script        IN_GAME(zero_intro_script, 0x13E30C)
#define zero_charging            IN_GAME(zero_charging, 0x13E4E0)
#define zero_sample              IN_GAME(zero_sample, 0x13E4E2)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define zero_set                 IN_GAME(zero_set, 0x29F158)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define anim_arg_2               IN_GAME(anim_arg_2, 0x2AF798)
#define player                   IN_GAME(player, 0x2AFE67)

#define AT_zero_sound_next       0x05A5E9

static inline void game_sound_replay(int p0, int p1, void *p2) { e_sound_replay((uint32_t)p0, (uint32_t)p1, AT(p2)); }
static inline void game_palette_set_band(int p0, int p1, short p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, short p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_music_play(int p0, int p1) { e_music_play((uint32_t)p0, (uint32_t)p1); }
static inline int game_dialog_run(short p0, unsigned short p1) { return (int)CALL(0x015248, (uint32_t)p0, (uint32_t)p1); }
static inline int game_sound_play_then(int p0, void *p1) { return (int)e_sound_play_then((uint32_t)p0, AT(p1)); }
#define sound_replay             game_sound_replay
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define sound_play               game_sound_play
#define object_spawn_at          game_object_spawn_at
#define anim_run                 game_anim_run
#define music_play               game_music_play
#define dialog_run               game_dialog_run
#define sound_play_then          game_sound_play_then
