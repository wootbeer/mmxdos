/* What the enemies made from the machine code (tools/port_asm.py) are written with */
#ifndef ENEMIES_H
#define ENEMIES_H
#include <string.h>
#include "../../game/mmx.h"
#include "names.h"

#define X(address, name, returns, args) uint32_t e_##name args;
#include "engine.inc"
#undef X
#define X(address, name, returns, type, args) type name args;
#include "enemies.inc"
#undef X
#endif
