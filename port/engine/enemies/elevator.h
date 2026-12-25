/* Made by tools/port_enemies.py: where what elevator.c uses is in the game. */
#define sound_effects_on         IN_GAME(sound_effects_on, 0x082ABC)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define sound_flags              IN_GAME(sound_flags, 0x092918)
#define elevator_moving          IN_GAME(elevator_moving, 0x13F630)
#define elevator_sample          IN_GAME(elevator_sample, 0x13F632)
#define elevator_started         IN_GAME(elevator_started, 0x13F636)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define elevator_set             IN_GAME(elevator_set, 0x29F0C0)
#define player                   IN_GAME(player, 0x2AFE67)

#define AT_elevator_sound_next   0x05F7CD

static inline void game_sound_replay(int p0, int p1, void *p2) { e_sound_replay((uint32_t)p0, (uint32_t)p1, AT(p2)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_sound_play_then(int p0, void *p1) { return (int)e_sound_play_then((uint32_t)p0, AT(p1)); }
#define sound_replay             game_sound_replay
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define object_save_box          game_object_save_box
#define sound_play               game_sound_play
#define sound_play_then          game_sound_play_then
