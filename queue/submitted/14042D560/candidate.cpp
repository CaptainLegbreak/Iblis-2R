#include "D2Assert.h"
struct D2GameStrc;struct Path{char pad[0xbf];unsigned char fieldBF;};struct D2UnitStrc{int type;char pad4[0x34];Path* path;};
// Actual scalar ModeChange view copied from submitted42CB20 (48-byte footprint, x/y at18/1c).
struct ModeChange{int slot,value;D2UnitStrc* unit;unsigned long long field10;int x,y;unsigned char state,field21;unsigned short field22;unsigned field24;unsigned long long field28;};
void sub_00000001403E5120(D2UnitStrc*,int,ModeChange*); // 0x00000001403E5120
// iblis: differs canonical initializer defines same48-byte object as SlotState_1403E5120; existing game callers use ModeChange view with matching first fields/extent.
int sub_00000001403E4A40(D2GameStrc*,ModeChange*,int); // 0x00000001403E4A40
// iblis: differs actual42CB20 caller proves int result by TESTEAX; prior void declarations discard that result as this wrapper does.
// 0x000000014042D560
void sub_000000014042D560(D2GameStrc* game,D2UnitStrc* unit,int x,int y){ModeChange state;sub_00000001403E5120(unit,2,&state);D2_ASSERT(unit);D2_ASSERT(unit->type!=5);if(unit->path)unit->path->fieldBF=0;state.x=x;state.y=y;sub_00000001403E4A40(game,&state,1);}

