/* Stage maps: each layer is a grid of 16x16 blocks. */
#include "mmx.h"

/* The map entry under a pixel of a layer, or -1 when the pixel is outside the map. */
static int32_t map_index(int32_t x, int32_t y, int32_t layer, uint32_t *rec)
{
    uint32_t r = U32(LAYER_TABLE + layer * 4);
    uint32_t size = U32(r + LAYER_SIZE);
    U32(CURRENT_LAYER) = r;
    *rec = r;
    if (x < 0 || x >= (int32_t)(U32(size) << 4) || y < 0 || y >= (int32_t)(U32(size + 8) << 4))
        return -1;
    return (x >> 4) + U32(U32(r + LAYER_ROWS) + (y >> 4) * 4);
}

/* The block's two attribute bytes, the first in the low byte; 0 outside the map. */
uint32_t map_attr_at(int32_t x, int32_t y, int32_t layer)
{
    uint32_t rec;
    int32_t i = map_index(x, y, layer, &rec);
    if (i < 0) {
        U16(MAP_RESULT) = 0;
    } else {
        uint32_t block = U16(U32(rec + LAYER_BLOCKS) + i * 2);
        U8(MAP_RESULT)     = U8(U32(rec + LAYER_ATTR_A) + block);
        U8(MAP_RESULT + 1) = U8(U32(rec + LAYER_ATTR_B) + block);
    }
    return U16(MAP_RESULT);
}

/* The block number at a pixel of a layer; 0 outside the map. */
uint32_t map_get_block(int32_t x, int32_t y, int32_t layer)
{
    uint32_t rec;
    int32_t i = map_index(x, y, layer, &rec);
    U16(MAP_RESULT) = i < 0 ? 0 : U16(U32(rec + LAYER_BLOCKS) + i * 2);
    return U16(MAP_RESULT);
}

/* Changes the block at a pixel of a layer (a door opening, a wall broken); outside the map
 * nothing changes but the result word. */
void map_set_block(int32_t x, int32_t y, int32_t layer, uint32_t block)
{
    uint32_t rec;
    int32_t i = map_index(x, y, layer, &rec);
    if (i < 0)
        U16(MAP_RESULT) = 0;
    else
        U16(U32(rec + LAYER_BLOCKS) + i * 2) = (uint16_t)block;
}

/* A layer takes another's blocks, map and attributes (the foreground shares the main layer's
 * blocks). */
void copy_layer(int32_t to, int32_t from)
{
    static const uint8_t fields[] = { 0x00, 0x04, 0x18, 0x14, 0x1C, 0x20 };
    for (unsigned i = 0; i < sizeof fields; i++)
        U32(LAYERS + to * 0x28 + fields[i]) = U32(LAYERS + from * 0x28 + fields[i]);
}
