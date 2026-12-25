/* Made by tools/port_enemies.py: where what vile.c uses is in the game. */
#define sound_effects_on         IN_GAME(sound_effects_on, 0x082ABC)
#define frame_parity             IN_GAME(frame_parity, 0x082ACB)
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_free_y            IN_GAME(camera_free_y, 0x082AD2)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define player_energy_max        IN_GAME(player_energy_max, 0x082AD8)
#define x_posed                  IN_GAME(x_posed, 0x082AEE)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define stage_load_boss          IN_GAME(stage_load_boss, 0x083BBA)
#define vile_land                IN_GAME(vile_land, 0x141ED0)
#define vile_punch               IN_GAME(vile_punch, 0x141F20)
#define vile_punch_body          IN_GAME(vile_punch_body, 0x141F24)
#define vile_punch_arm           IN_GAME(vile_punch_arm, 0x141F28)
#define vile_walk                IN_GAME(vile_walk, 0x141F70)
#define vile_crouch              IN_GAME(vile_crouch, 0x141FC0)
#define vile_bob_up              IN_GAME(vile_bob_up, 0x142004)
#define vile_rise                IN_GAME(vile_rise, 0x142010)
#define vile_fire                IN_GAME(vile_fire, 0x142060)
#define vile_hold                IN_GAME(vile_hold, 0x1420B0)
#define vile_hold_body           IN_GAME(vile_hold_body, 0x1420B4)
#define vile_hold_arm            IN_GAME(vile_hold_arm, 0x1420B8)
#define vile_script              IN_GAME(vile_script, 0x142100)
#define vile_script2             IN_GAME(vile_script2, 0x1423BE)
#define vile_charging            IN_GAME(vile_charging, 0x142580)
#define vile_sample              IN_GAME(vile_sample, 0x142582)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define boss_bar_frame           IN_GAME(boss_bar_frame, 0x288420)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define x_frame_80               IN_GAME(x_frame_80, 0x292298)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define player_distance          IN_GAME(player_distance, 0x29EFDC)
#define stage_part               IN_GAME(stage_part, 0x29EFE8)
#define net_set                  IN_GAME(net_set, 0x29F03C)
#define zero_set                 IN_GAME(zero_set, 0x29F158)
#define block_set                IN_GAME(block_set, 0x29F160)
#define rider_set                IN_GAME(rider_set, 0x29F174)
#define sprites_loaded           IN_GAME(sprites_loaded, 0x29F1B4)
#define light_next               IN_GAME(light_next, 0x29F1C0)
#define stages_done              IN_GAME(stages_done, 0x29F1C8)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define room_right               IN_GAME(room_right, 0x29F1DC)
#define stage                    IN_GAME(stage, 0x29F1F4)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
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

#define AT_vile_sound_next       0x06A64B

static inline void game_sound_replay(int p0, int p1, void *p2) { e_sound_replay((uint32_t)p0, (uint32_t)p1, AT(p2)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline unsigned short game_layer_render(void *p0, int p1, short p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline int game_dialog_run(int p0, unsigned short p1) { return (int)CALL(0x015248, (uint32_t)p0, (uint32_t)p1); }
static inline void game_music_play(int p0, int p1) { e_music_play((uint32_t)p0, (uint32_t)p1); }
static inline void game_music_set_volume(int p0, int p1) { e_music_set_volume((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_place(void *p0, void *p1, void *p2) { n_object_place(AT(p0), AT(p1), AT(p2)); }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_object_flash(void *p0) { e_object_flash(AT(p0)); }
static inline int game_object_face_player(void *p0) { n_object_face_player(AT(p0)); return 0; }
static inline void game_anim_call(void *p0, void *p1, unsigned short p2) { n_anim_call(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_meter_draw(int p0, int p1, int p2, int p3, void *p4) { n_meter_draw((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline int game_sound_play_then(int p0, void *p1) { return (int)e_sound_play_then((uint32_t)p0, AT(p1)); }
#define sound_replay             game_sound_replay
#define object_spawn             game_object_spawn
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define object_save_box          game_object_save_box
#define object_hurt_player       game_object_hurt_player
#define sound_play               game_sound_play
#define layer_render             game_layer_render
#define object_spawn_at          game_object_spawn_at
#define rand                     game_rand
#define anim_run                 game_anim_run
#define dialog_run               game_dialog_run
#define music_play               game_music_play
#define music_set_volume         game_music_set_volume
#define object_place             game_object_place
#define anim_goto                game_anim_goto
#define object_flash             game_object_flash
#define object_face_player       game_object_face_player
#define anim_call                game_anim_call
#define meter_draw               game_meter_draw
#define sound_play_then          game_sound_play_then
