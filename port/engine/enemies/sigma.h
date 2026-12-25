/* Made by tools/port_enemies.py: where what sigma.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_free_y            IN_GAME(camera_free_y, 0x082AD2)
#define camera_sliding_y         IN_GAME(camera_sliding_y, 0x082AD6)
#define x_posed                  IN_GAME(x_posed, 0x082AEE)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define sigma_script             IN_GAME(sigma_script, 0x142D70)
#define sigma_script2            IN_GAME(sigma_script2, 0x142FD4)
#define sigma_script3            IN_GAME(sigma_script3, 0x1431F0)
#define sigma_arrival_y          IN_GAME(sigma_arrival_y, 0x1432FE)
#define sigma_hand_x             IN_GAME(sigma_hand_x, 0x14333E)
#define sigma_hand_y             IN_GAME(sigma_hand_y, 0x143342)
#define sigma_saber_y            IN_GAME(sigma_saber_y, 0x14353E)
#define sigma_progress           IN_GAME(sigma_progress, 0x14353F)
#define boss_bar_frame           IN_GAME(boss_bar_frame, 0x288420)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define spike_set                IN_GAME(spike_set, 0x29F018)
#define beam_set                 IN_GAME(beam_set, 0x29F04C)
#define flame_set                IN_GAME(flame_set, 0x29F05C)
#define light_next               IN_GAME(light_next, 0x29F1C0)
#define stages_done_high         IN_GAME(stages_done_high, 0x29F1C9)
#define camera_target_y          IN_GAME(camera_target_y, 0x29F1E4)
#define probe_dx                 IN_GAME(probe_dx, 0x29F230)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define anim_args                IN_GAME(anim_args, 0x2AF796)
#define anim_arg_2               IN_GAME(anim_arg_2, 0x2AF798)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)
#define script_keys2             IN_GAME(script_keys2, 0x2AFFE5)
#define script_keys              IN_GAME(script_keys, 0x2AFFE7)

static inline void game_palette_set_band(int p0, int p1, short p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_palette_set_color(int p0, int p1, int p2, int p3) { n_palette_set_color((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_music_set_volume(int p0, int p1) { e_music_set_volume((uint32_t)p0, (uint32_t)p1); }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_music_play(int p0, int p1) { e_music_play((uint32_t)p0, (uint32_t)p1); }
static inline int game_dialog_run(int p0, unsigned short p1) { return (int)CALL(0x015248, (uint32_t)p0, (uint32_t)p1); }
static inline void game_map_set_block(int p0, int p1, int p2, unsigned short p3) { n_map_set_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_object_face_player(void *p0) { n_object_face_player(AT(p0)); return 0; }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline unsigned short game_layer_render(void *p0, int p1, short p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_meter_draw(int p0, int p1, int p2, int p3, void *p4) { n_meter_draw((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_object_step(void *p0) { n_object_step(AT(p0)); }
static inline void game_object_step_back(void *p0) { n_object_step_back(AT(p0)); }
static inline void game_object_aim_at(void *p0, int p1, int p2, int p3) { n_object_aim_at(AT(p0), (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
#define palette_set_band         game_palette_set_band
#define palette_set_color        game_palette_set_color
#define object_spawn             game_object_spawn
#define object_reset             game_object_reset
#define music_set_volume         game_music_set_volume
#define anim_goto                game_anim_goto
#define anim_run                 game_anim_run
#define music_play               game_music_play
#define dialog_run               game_dialog_run
#define map_set_block            game_map_set_block
#define object_set_frame         game_object_set_frame
#define sound_play               game_sound_play
#define object_face_player       game_object_face_player
#define rand                     game_rand
#define layer_render             game_layer_render
#define meter_draw               game_meter_draw
#define object_hurt_player       game_object_hurt_player
#define object_save_box          game_object_save_box
#define object_step              game_object_step
#define object_step_back         game_object_step_back
#define object_aim_at            game_object_aim_at
