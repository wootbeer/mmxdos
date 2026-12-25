/* Made by tools/port_enemies.py: where what scrap_robo.c uses is in the game. */
#define scrap_robo_script        IN_GAME(scrap_robo_script, 0x139AD8)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define press_set                IN_GAME(press_set, 0x29F0D8)
#define stages_done              IN_GAME(stages_done, 0x29F1C8)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define spawner                  IN_GAME(spawner, 0x2AF92E)

static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_object_face_player(void *p0) { n_object_face_player(AT(p0)); return 0; }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
#define object_spawn             game_object_spawn
#define sound_play               game_sound_play
#define object_set_frame         game_object_set_frame
#define object_face_player       game_object_face_player
#define anim_run                 game_anim_run
#define layer_render             game_layer_render
#define object_hurt_player       game_object_hurt_player
#define object_save_box          game_object_save_box
#define anim_goto                game_anim_goto
