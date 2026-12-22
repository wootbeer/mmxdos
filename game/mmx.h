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

#define U8(a)  (*(uint8_t  *)(M + (uint32_t)(a)))
#define I8(a)  (*(int8_t   *)(M + (uint32_t)(a)))
#define U16(a) (*(uint16_t *)(M + (uint32_t)(a)))
#define I16(a) (*(int16_t  *)(M + (uint32_t)(a)))
#define U32(a) (*(uint32_t *)(M + (uint32_t)(a)))
#define I32(a) (*(int32_t  *)(M + (uint32_t)(a)))

/* Objects: X, enemies, shots and items are all OBJ_SIZE-byte records (see decomp/symbols.txt). */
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

#define FACING_LEFT 0x80

/* Data */
#define PLAYER          0x2AFE67
#define PLAYER_X        (PLAYER + OBJ_X)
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
    X(0x03636E, map_get_block,      uint32_t, (int32_t x, int32_t y, int32_t layer))

#define DECLARE(addr, name, ret, args) ret name args;
ROUTINES(DECLARE)
#undef DECLARE

#endif
