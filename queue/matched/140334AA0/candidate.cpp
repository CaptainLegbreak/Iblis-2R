#include "D2Assert.h"
// Non-original partial path target prefix; actual PATH_ResetToPreviousType remains a call.
struct Game;struct Path{char pad[0x10];unsigned short x,y;char p[0x5c];void* target;};struct Unit{int type;char p[0x34];Path* path;};
void sub_0000000140225F60(Path*); // 0x0000000140225F60
void sub_00000001403346E0(Game*,Unit*,int); // 0x00000001403346E0
// 0x0000000140334AA0
void sub_0000000140334AA0(Game* game,Unit* unit,int mode,unsigned short x,unsigned short y){D2_ASSERT(game);D2_ASSERT(unit);D2_ASSERT(unit->type!=5);auto path=unit->path;if(path){path->y=y;path->x=x;path->target=nullptr;}sub_0000000140225F60(path);sub_00000001403346E0(game,unit,mode);}
