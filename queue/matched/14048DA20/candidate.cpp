#include "D2Assert.h"
struct D2GameStrc;struct Path{char pad[0xBF];unsigned char fieldBF;};
struct AI48DA20{char p0[0x20];int param;char p24[4];unsigned char state;};
struct Monster48DA20{char p0[0x40];AI48DA20* ai;};
struct D2UnitStrc{int type;char p4[0xC];Monster48DA20* monster;char p18[0x20];Path* path;};
struct ModeChange{int slot,value;D2UnitStrc* unit;unsigned long long field10;int x,y;unsigned char state,field21;unsigned short field22;unsigned field24;unsigned long long field28;};
void sub_00000001403E5120(D2UnitStrc*,int,ModeChange*); // 0x00000001403E5120
// iblis: differs same48-byte ModeChange view as verified42D4A0/42D560 game callers.
int sub_00000001403E4A40(D2GameStrc*,ModeChange*,int); // 0x00000001403E4A40
// iblis: differs verified42CB20 tests returnedEAX; this wrapper discards that same int result.
inline AI48DA20* GetAI(D2UnitStrc* unit){if(unit&&unit->type==1&&unit->monster)return unit->monster->ai;return 0;}
// Fourth incoming ABI slot is unused; fifth is the observed full32-bit mode input.
// 0x000000014048DA20
void sub_000000014048DA20(D2GameStrc* game,D2UnitStrc* unit,unsigned long long data,void* unused,int mode){if(mode==1)mode=7;auto ai=GetAI(unit);if(mode)ai->param=mode;ai->state=4;ModeChange state;sub_00000001403E5120(unit,2,&state);D2_ASSERT(unit);D2_ASSERT(unit->type!=5);if(unit->path)unit->path->fieldBF=0;state.field10=data;sub_00000001403E4A40(game,&state,1);}

