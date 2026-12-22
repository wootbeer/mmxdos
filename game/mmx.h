/* Mega Man X (DOS) in C: what every file of the game shares.
 *
 * The game's memory is one block, M, laid out as the original's: code at 0x10000, data at
 * 0x80000, so an address in decomp/symbols.txt is the same address here. While routines are
 * being converted, C and the original's assembly both work on it; the test rig (rig/) runs a
 * routine both ways from the same state and compares everything they leave behind.
 */
#ifndef MMX_H
#define MMX_H
#include <stdint.h>

extern uint8_t *M;

/* A routine of the original not yet in C: called through the rig (rig_asm), with dword
   arguments. ASM(addr, args...) or ASM0(addr); the result is the routine's eax. */
/* The original's routines the C calls (until they're C too) */
#define RAND            0x072981
#define SOUND_PLAY      0x0189C6
#define OBJECT_INIT_TABLE 0x08346A   /* each type's start routine */

extern uint32_t (*rig_asm)(uint32_t addr, uint32_t n, const uint32_t *args);
#define ASM(addr, ...) rig_asm((addr), sizeof((uint32_t[]){__VA_ARGS__}) / 4, \
                               (const uint32_t[]){__VA_ARGS__})
#define ASM0(addr) rig_asm((addr), 0, 0)

/* The game's stack pointer at the call (pointing at the return address): where a routine
   keeps what the original kept on its stack and passed to others by address, so the
   addresses are the original's. LOCALS(n) takes n bytes below it; the original's routines the
   C calls get their stack below that. FREE puts it back. */
extern uint32_t rig_stack;
#define LOCALS(n) (rig_stack -= (n))
#define FREE(n)   (rig_stack += (n))

#define U8(a)  (*(uint8_t  *)(M + (uint32_t)(a)))
#define I8(a)  (*(int8_t   *)(M + (uint32_t)(a)))
#define U16(a) (*(uint16_t *)(M + (uint32_t)(a)))
#define I16(a) (*(int16_t  *)(M + (uint32_t)(a)))
#define U32(a) (*(uint32_t *)(M + (uint32_t)(a)))
#define I32(a) (*(int32_t  *)(M + (uint32_t)(a)))

/* Objects: X, enemies, shots and items are all OBJ_SIZE-byte records (see decomp/symbols.txt). */
#define OBJECTS         0x29D418   /* the 32 objects */
#define OBJ_SIZE        0xBF
#define OBJ_TYPE        0x00
#define OBJ_FLAGS       0x1B    /* 0x80 on screen, 0x40 in use */
#define OBJ_FRAME       0x1D    /* the frame's record */
#define OBJ_LEFT        0x21    /* the hitbox, in the stage's pixels */
#define OBJ_X           0x25
#define OBJ_RIGHT       0x29
#define OBJ_TOP         0x2D
#define OBJ_Y           0x31
#define OBJ_BOTTOM      0x35
#define OBJ_BOXES       0x39    /* six more boxes, left/right then top/bottom */
#define OBJ_FACING      0x7F    /* 0x80 facing left */
#define OBJ_SPEED_X     0x82
#define OBJ_SPEED_Y     0x86
#define OBJ_LAST_LEFT   0x8A    /* the hitbox and speed before this frame */
#define OBJ_LAST_TOP    0x8E
#define OBJ_LAST_RIGHT  0x92
#define OBJ_LAST_BOTTOM 0x96
#define OBJ_LAST_SPEED_X 0x9A
#define OBJ_LAST_SPEED_Y 0x9E
#define OBJ_STEP_X      0xAA    /* fractions: a pixel each time the sum carries */
#define OBJ_STEP_Y      0xAB
#define OBJ_FRAC_X      0xAC
#define OBJ_FRAC_Y      0xAD
#define OBJ_DIR_X       0xAF    /* -1, 0 or 1 */
#define OBJ_DIR_Y       0xB0

#define OBJ_SPAWN_X     0x04    /* where a spawn spot puts an object (see object_place) */
#define OBJ_SPAWN_Y     0x08
#define OBJ_SPAWN_FACING 0x0C
#define OBJ_ENERGY      0x15
#define OBJ_FLAGS2      0x1C    /* 4 riding a platform, 8 ridden */
#define OBJ_CHECK_RIGHT 0x69    /* a checkpoint's box, which X must be in */
#define OBJ_CHECK_LEFT  0x6D
#define OBJ_CHECK_BOTTOM 0x71
#define OBJ_CHECK_TOP   0x75
#define OBJ_DAMAGE      0x17
#define OBJ_GIVE        0x79    /* (a pickup) units left to give */
#define OBJ_TIMER       0x7B
#define OBJ_STEPS       0x7D    /* how many moves the aimed path takes */
#define OBJ_AIM_X       0xA2    /* pixels a move, from object_aim_at */
#define OBJ_AIM_Y       0xA6
#define OBJ_ANIM_STEP   0xB1
#define OBJ_ANIM_RETURN 0xB5
#define OBJ_ANIM_TIME   0xB9

#define FACING_LEFT 0x80
#define IN_USE      0x40
#define ON_SCREEN   0x80
#define ANIM_STEP_SIZE 0x12     /* an animation script's step; its label is the word at +4 */

/* Data */
#define PLAYER          0x2AFE67
#define PLAYER_X        (PLAYER + OBJ_X)
#define PLAYER_ENERGY   0x2AFE7C
#define PLAYER_HIT_SIDE 0x2AFE80
#define PLAYER_STATUS   0x2AFE82
#define UPGRADES        0x2AF790   /* 4: the body armour, half damage */
#define GAME_FLAGS      0x29F1B8   /* 8: the camera is held */
#define CAMERA_X        0x29F214
#define CAMERA_Y        0x29F204
#define CAMERA_LAST_X   0x29F20C
#define CAMERA_LAST_Y   0x29F208
#define TYPE_SLOTS      0x083082
#define LAYERS          0x1D98A0   /* the three layer records, 0x28 bytes each */
#define LAYER_TABLE     0x1376AF
#define CURRENT_LAYER   0x1376BB
#define PALETTE         0x1D80E8
#define PALETTE_SETS    0x245110
#define PALETTE_DIRTY   0x2AF78C
#define SLOTS_NEXT      0x2B218C
#define SLOTS_MOST      0x082A90
#define HIT_FLAGS       0x092915
#define HIT_OVERLAP_X   0x0928FD
#define HIT_OVERLAP_Y   0x092901
#define PLAYER_ENERGY_MAX 0x082AD8
#define PLAYER_SHOTS    0x2AFAAC   /* X's three shots, objects */
#define WEAPON          0x29F19C   /* X's weapon */
#define STORES          0x29EC20   /* stores of energy, up to 0xE each (dwords) */
#define STORES_COUNT    0x29F1CC
#define METER_NOTED     0x2B0390   /* a meter past x 0xA0, for later: 1, x, y, units */
#define METER_X         0x2B0388
#define METER_Y         0x2B038C
#define METER_UNITS     0x2B0384
#define METER_CAP       0x288478   /* the meters' frames */
#define METER_UNIT      0x2884D0
#define SPRITE_SINGLE   0x248490   /* a sprite entry outside the lists */
#define SPRITE_SINGLE_SET 0x29F010
#define AIM_DIRECTIONS  0x082B1A   /* 16 moves (x, y dwords) at speed 2 */
#define RESTART_X       0x29F1E8   /* where X comes back after losing a life (a checkpoint) */
#define RESTART_Y       0x29F1EC
#define PUSH_X          0x29F240   /* how far a platform moved its rider */
#define PUSH_Y          0x29F244
#define MAP_RESULT      0x092916   /* a word: the block, or two attribute bytes */

/* A layer's record */
#define LAYER_BLOCKS    0x08    /* the map: a word per block */
#define LAYER_SIZE      0x0C    /* -> width (dword), ?, height (dword), in blocks */
#define LAYER_ROWS      0x10    /* -> the index of each row's first block */
#define LAYER_ATTR_A    0x1C    /* -> an attribute byte per block */
#define LAYER_ATTR_B    0x20

/* Converted routines, by address (the rig finds them through this list). */
#define ROUTINES(X) \
    X(0x0121E9, object_set_frame,   void,     (uint32_t obj, uint32_t frame)) \
    X(0x0227CA, object_save_box,    void,     (uint32_t obj)) \
    X(0x02254A, object_step,        void,     (uint32_t obj)) \
    X(0x04D568, object_face_player, void,     (uint32_t obj)) \
    X(0x03617B, hitbox_collide,     uint32_t, (uint32_t a, uint32_t b)) \
    X(0x02C96C, slot_alloc,         void,     (int32_t count, uint32_t first)) \
    X(0x012BB4, palette_set_band,   void,     (int32_t set, int32_t band)) \
    X(0x03622E, map_attr_at,        uint32_t, (int32_t x, int32_t y, int32_t layer)) \
    X(0x03636E, map_get_block,      uint32_t, (int32_t x, int32_t y, int32_t layer)) \
    X(0x036312, map_set_block,      void,     (int32_t x, int32_t y, int32_t layer, uint32_t block)) \
    X(0x011E89, copy_layer,         void,     (int32_t to, int32_t from)) \
    X(0x012B87, palette_set_color,  void,     (int32_t colour, uint32_t r, uint32_t g, uint32_t b)) \
    X(0x02266A, object_hurt_player, uint32_t, (uint32_t obj)) \
    X(0x0223B2, object_aim_at,      void,     (uint32_t obj, int32_t x, int32_t y, int32_t speed)) \
    X(0x0222CF, object_place,       void,     (uint32_t obj, uint32_t spot, uint32_t frame)) \
    X(0x0222FE, object_reset,       void,     (uint32_t obj, uint32_t spot, uint32_t type, uint32_t frame, uint32_t energy)) \
    X(0x022388, object_spawn_at,    void,     (uint32_t obj, uint32_t parent, int32_t dx, int32_t dy, uint32_t frame)) \
    X(0x02280E, spawn_in_view,      uint32_t, (uint32_t spot)) \
    X(0x0228A4, spawn_in_view_x,    uint32_t, (uint32_t spot, uint32_t again)) \
    X(0x022903, object_despawn_off, uint32_t, (uint32_t obj, uint32_t group)) \
    X(0x022992, object_despawn_off_x, uint32_t, (uint32_t obj, uint32_t group)) \
    X(0x015D92, anim_call,          void,     (uint32_t script, uint32_t obj, uint32_t label)) \
    X(0x015DD1, anim_goto,          void,     (uint32_t script, uint32_t obj, uint32_t label)) \
    X(0x02259E, object_step_back,   void,     (uint32_t obj)) \
    X(0x0225F0, object_next_x,      uint32_t, (uint32_t obj)) \
    X(0x02262D, object_next_y,      uint32_t, (uint32_t obj)) \
    X(0x0229FE, object_near_view,   uint32_t, (uint32_t obj)) \
    X(0x022B9B, checkpoint_touch,   void,     (uint32_t obj)) \
    X(0x022262, object_ride,        void,     (uint32_t platform, uint32_t rider)) \
    X(0x0226F5, object_hurt_player_box, uint32_t, (uint32_t obj)) \
    X(0x022ADF, object_aim_dir,     uint32_t, (uint32_t obj, int32_t x, int32_t y)) \
    X(0x01BA58, sprite_list_0,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BAB4, sprite_list_1,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BBB5, sprite_list_2,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BC11, sprite_list_3,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BB10, sprite_single,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x0217CB, drop_random_item,   void,     (uint32_t obj)) \
    X(0x0230B0, object_spawn,       void,     (uint32_t parent, uint32_t type)) \
    X(0x023197, object_draw,        void,     (uint32_t obj, uint32_t priority)) \
    X(0x01BC6D, sprite_list_4,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BCC9, meter_draw,         void,     (int32_t x, int32_t y, int32_t units, int32_t max, uint32_t frame)) \
    X(0x04FB6F, effect_rider_update, void,    (uint32_t obj)) \
    X(0x022BE5, energy_pickup_update, void,   (uint32_t obj)) \
    X(0x0232A1, type_01_update,     void,     (uint32_t obj)) \
    X(0x0234C2, type_04_update,     void,     (uint32_t obj)) \
    X(0x023ABF, type_06_update,     void,     (uint32_t obj)) \
    X(0x023B37, type_07_update,     void,     (uint32_t obj)) \
    X(0x022A56, map_copy_area,      void,     (int32_t sx, int32_t sy, int32_t w, int32_t h, int32_t dx, int32_t dy, int32_t layer))

#define DECLARE(addr, name, ret, args) ret name args;
ROUTINES(DECLARE)
#undef DECLARE

#endif
