/* Made by tools/port_enemies.py: where what rt_55j.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_free_y            IN_GAME(camera_free_y, 0x082AD2)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define camera_sliding_y         IN_GAME(camera_sliding_y, 0x082AD6)
#define shake                    IN_GAME(shake, 0x082AE6)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define rt_55j_link_frames       IN_GAME(rt_55j_link_frames, 0x13DDFC)
#define rt_55j_script            IN_GAME(rt_55j_script, 0x13DE0C)
#define rt_55j_script2           IN_GAME(rt_55j_script2, 0x13E256)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define x_frame_81               IN_GAME(x_frame_81, 0x2922F0)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define roadster_set             IN_GAME(roadster_set, 0x29F030)
#define boulders_set             IN_GAME(boulders_set, 0x29F038)
#define game_flags               IN_GAME(game_flags, 0x29F1B8)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define room_right               IN_GAME(room_right, 0x29F1DC)
#define room_left                IN_GAME(room_left, 0x29F1E0)
#define camera_target_y          IN_GAME(camera_target_y, 0x29F1E4)
#define probe_dx                 IN_GAME(probe_dx, 0x29F230)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define upgrades                 IN_GAME(upgrades, 0x2AF790)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)
#define rt_55j_blocks            IN_GAME(rt_55j_blocks, 0x2B2634)

static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline unsigned short game_map_get_block(int p0, int p1, int p2) { return (unsigned short)n_map_get_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_object_face_player(void *p0) { n_object_face_player(AT(p0)); return 0; }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_object_flash(void *p0) { e_object_flash(AT(p0)); }
static inline void game_map_set_block(int p0, int p1, int p2, unsigned short p3) { n_map_set_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define map_get_block            game_map_get_block
#define rand                     game_rand
#define object_spawn             game_object_spawn
#define anim_run                 game_anim_run
#define object_set_frame         game_object_set_frame
#define layer_render             game_layer_render
#define sound_play               game_sound_play
#define object_face_player       game_object_face_player
#define anim_goto                game_anim_goto
#define hitbox_collide           game_hitbox_collide
#define object_hurt_player       game_object_hurt_player
#define object_flash             game_object_flash
#define map_set_block            game_map_set_block
