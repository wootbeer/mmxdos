/* Made by tools/port_enemies.py: where what battleship.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define shake                    IN_GAME(shake, 0x082AE6)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define ship_script              IN_GAME(ship_script, 0x13CA9C)
#define ship_engine_on           IN_GAME(ship_engine_on, 0x13CE9E)
#define ship_sample              IN_GAME(ship_sample, 0x13CEA0)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define palette_sets             IN_GAME(palette_sets, 0x245110)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define ship_set                 IN_GAME(ship_set, 0x29F154)
#define layer2_y                 IN_GAME(layer2_y, 0x29F1A4)
#define layer2_x                 IN_GAME(layer2_x, 0x29F1A8)
#define sprites_loaded           IN_GAME(sprites_loaded, 0x29F1B4)
#define game_flags               IN_GAME(game_flags, 0x29F1B8)
#define stages_done              IN_GAME(stages_done, 0x29F1C8)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define player                   IN_GAME(player, 0x2AFE67)
#define ship_car                 IN_GAME(ship_car, 0x2B262C)

#define AT_ship_engine           0x05268E

static inline void game_load_stage_blocks(void *p0, int p1, int p2, void *p3) { e_load_stage_blocks(AT(p0), (uint32_t)p1, (uint32_t)p2, AT(p3)); }
static inline void game_load_stage_map(void *p0, int p1, int p2) { e_load_stage_map(AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline int game_stage_intro_boss(void) { return (int)CALL0(0x02CF3C); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_music_play(int p0, int p1) { e_music_play((uint32_t)p0, (uint32_t)p1); }
static inline void game_music_set_volume(int p0, int p1) { e_music_set_volume((uint32_t)p0, (uint32_t)p1); }
static inline void game_anim_call(void *p0, void *p1, unsigned short p2) { n_anim_call(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_sound_play_then(int p0, void *p1) { return (int)e_sound_play_then((uint32_t)p0, AT(p1)); }
static inline void game_ship_engine(int p0) { e_ship_engine((uint32_t)p0); }
#define load_stage_blocks        game_load_stage_blocks
#define load_stage_map           game_load_stage_map
#define stage_intro_boss         game_stage_intro_boss
#define palette_set_band         game_palette_set_band
#define object_save_box          game_object_save_box
#define anim_run                 game_anim_run
#define music_play               game_music_play
#define music_set_volume         game_music_set_volume
#define anim_call                game_anim_call
#define object_set_frame         game_object_set_frame
#define sound_play_then          game_sound_play_then
#define ship_engine              game_ship_engine
