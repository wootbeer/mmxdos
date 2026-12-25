/* Made by tools/port_enemies.py: where what zero_dies.c uses is in the game. */
#define x_posed                  IN_GAME(x_posed, 0x082AEE)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define zero_dies_script         IN_GAME(zero_dies_script, 0x142588)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define x_frame_76               IN_GAME(x_frame_76, 0x292138)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define zero_set                 IN_GAME(zero_set, 0x29F158)
#define stages_done_high         IN_GAME(stages_done_high, 0x29F1C9)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define anim_arg_2               IN_GAME(anim_arg_2, 0x2AF798)
#define player                   IN_GAME(player, 0x2AFE67)
#define zero_talk_frame          IN_GAME(zero_talk_frame, 0x2B28E4)

static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_music_play(int p0, int p1) { e_music_play((uint32_t)p0, (uint32_t)p1); }
static inline int game_dialog_run(int p0, unsigned short p1) { return (int)CALL(0x015248, (uint32_t)p0, (uint32_t)p1); }
#define object_set_frame         game_object_set_frame
#define object_spawn_at          game_object_spawn_at
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define anim_run                 game_anim_run
#define music_play               game_music_play
#define dialog_run               game_dialog_run
