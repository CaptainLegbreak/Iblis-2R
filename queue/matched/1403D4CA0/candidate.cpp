#include "D2Assert.h"
struct Path {char pad00[0xbf];unsigned char nFlag;};
struct D2UnitStrc {int dwUnitType;char pad04[0x34];Path* path;};
struct SlotState_14038CB80 {int nSlot,nValue;D2UnitStrc* pUnit;char pad10[0x21-0x10];unsigned char nState;char pad22[7];unsigned char bDone;char pad2A[6];};
struct ModeChange {int nSlot,nValue;D2UnitStrc* pUnit;D2UnitStrc* pTargetUnit;int x,y;unsigned field20,field24,field28,field2C;};
struct D2GameStrc;
void sub_000000014038CB80(D2UnitStrc*,int,ModeChange*); // 0x000000014038CB80
// iblis: differs ModeChange is the same48-byte block as SlotState_14038CB80 in the exact submitted definition; this source uses the dispatch type.
void sub_000000014038C4A0(D2GameStrc*,ModeChange*,int); // 0x000000014038C4A0
// 0x00000001403D4CA0
void sub_00000001403D4CA0(D2GameStrc* game,D2UnitStrc* unit,int x,int y){D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType!=5);if(unit->path)unit->path->nFlag=0;ModeChange change;sub_000000014038CB80(unit,2,&change);change.x=x;change.y=y;sub_000000014038C4A0(game,&change,1);}
