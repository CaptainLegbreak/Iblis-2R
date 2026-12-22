#include "D2Assert.h"
// Non-original partial path target prefix; actual PATH_ResetToPreviousType remains a call.
struct Game;struct Path{char pad[0x10];unsigned short x,y;char p[0x5c];void* target;};struct Unit{int type;char p[0x34];Path* path;};
void sub_000000014026CE60(Path*); // 0x000000014026CE60
void sub_000000014037FF60(Game*,Unit*,int); // 0x000000014037FF60
// 0x0000000140380320
void sub_0000000140380320(Game* game,Unit* unit,int mode,unsigned short x,unsigned short y){D2_ASSERT(game);D2_ASSERT(unit);D2_ASSERT(unit->type!=5);auto path=unit->path;if(path){path->y=y;path->x=x;path->target=nullptr;}sub_000000014026CE60(path);sub_000000014037FF60(game,unit,mode);}
