#include "D2Assert.h"
struct Unit{int type;};struct Path{char pad[0x40];Unit* unit;unsigned flags;char pad2[4];int type,previous;char pad3[0x48];int velocity,previousVelocity;char pad4[0x1c];int direction;};
void sub_000000014026CD40(Path*,int); // 0x14026CD40
// Constant7 specialization of actual D2MOO PATH_SetType00648CF0: straight flags21900, directionoffset0, previous-type assertions retained.
inline void Straight(Path* path){path->type=7;path->flags=(path->flags&0xfff800ffu)|0x21900;path->direction=0;D2_ASSERT(path->previous!=11);D2_ASSERT(path->previous!=8);}
// Actual D2MOO PATH_ResetToPreviousType00648DC0, withretail field offsets/inlined constant straight-type path.
// 0x14026CE60
void sub_000000014026CE60(Path* path){D2_ASSERT(path->unit);if(path->flags&0x8000)path->velocity=path->previousVelocity;if(path->unit->type==0)Straight(path);else if(path->flags&0x2000)sub_000000014026CD40(path,path->previous);}
