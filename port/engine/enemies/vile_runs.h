/* Made by tools/port_enemies.py: where what vile_runs.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define vile_runs_script         IN_GAME(vile_runs_script, 0x141E08)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define net_set                  IN_GAME(net_set, 0x29F03C)
#define zero_set                 IN_GAME(zero_set, 0x29F158)
#define stages_done_high         IN_GAME(stages_done_high, 0x29F1C9)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define anim_arg_2               IN_GAME(anim_arg_2, 0x2AF798)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_palette_set_band(int p0, int p1, short p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline int game_dialog_run(int p0, unsigned short p1) { return (int)CALL(0x015248, (uint32_t)p0, (uint32_t)p1); }
static inline void game_music_set_volume(int p0, int p1) { e_music_set_volume((uint32_t)p0, (uint32_t)p1); }
#define palette_set_band         game_palette_set_band
#define object_set_frame         game_object_set_frame
#define object_spawn_at          game_object_spawn_at
#define sound_play               game_sound_play
#define anim_run                 game_anim_run
#define layer_render             game_layer_render
#define dialog_run               game_dialog_run
#define music_set_volume         game_music_set_volume
