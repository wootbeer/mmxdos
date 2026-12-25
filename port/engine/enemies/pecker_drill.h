/* Made by tools/port_enemies.py: where what pecker_drill.c uses is in the game. */
#define pecker_drill_script      IN_GAME(pecker_drill_script, 0x13B2C0)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define pecker_set               IN_GAME(pecker_set, 0x29F050)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_drop_random_item(void *p0) { n_drop_random_item(AT(p0)); }
#define object_despawn_off       game_object_despawn_off
#define object_reset             game_object_reset
#define anim_run                 game_anim_run
#define layer_render             game_layer_render
#define anim_goto                game_anim_goto
#define object_set_frame         game_object_set_frame
#define object_hurt_player       game_object_hurt_player
#define object_spawn             game_object_spawn
#define drop_random_item         game_drop_random_item
