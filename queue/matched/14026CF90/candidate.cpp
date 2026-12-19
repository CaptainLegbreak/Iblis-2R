#include "D2Assert.h"
struct Path {char pad[0x4c];int value;};
struct Unit {int type;char pad4[0x34];Path* path;char pad40[0xe8];unsigned flags;};
// 0x000000014026CF90
void sub_000000014026CF90(Unit* unit,int enabled){D2_ASSERT(unit);D2_ASSERT(unit->type!=5);auto path=unit->path;D2_ASSERT(path);if(enabled)unit->flags|=0x2000;else unit->flags&=~0x2000u;path->value=0;}
