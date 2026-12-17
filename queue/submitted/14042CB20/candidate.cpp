#include "D2Assert.h"
struct UnitEvent { unsigned char type;char pad[0x37];UnitEvent* next; };
struct D2GameStrc;
struct Path {char pad[0xbf];unsigned char fieldBF;};
struct D2UnitStrc {int type;char pad4[0x34];Path* path;char pad40[0x108];UnitEvent* first;};
struct ModeChange {int slot;int value;D2UnitStrc* unit;unsigned long long field10;int x;int y;unsigned char state;unsigned char field21;unsigned short field22;unsigned field24;unsigned long long field28;};
void sub_00000001403E5120(D2UnitStrc*,int,ModeChange*); // 0x00000001403E5120
void sub_0000000140335020(D2GameStrc*,UnitEvent*); // 0x0000000140335020
// iblis: differs local game pointer type is ABI-equivalent to the established Game model.
int sub_00000001403E4A40(D2GameStrc*,ModeChange*,int); // 0x00000001403E4A40
// iblis: differs this caller proves an integer result via TEST EAX and returns it.
// 0x000000014042CB20
int sub_000000014042CB20(D2GameStrc* game,D2UnitStrc* unit,int x,int y) {
 D2_ASSERT(unit);D2_ASSERT(unit->type!=5);
 if(unit->path)unit->path->fieldBF=0;
 ModeChange state;
 sub_00000001403E5120(unit,2,&state);
 state.x=x;state.y=y;
 int result=sub_00000001403E4A40(game,&state,1);
 if(!result) for(auto p=unit->first;p;) {auto next=p->next;if(p->type==2)sub_0000000140335020(game,p);p=next;}
 return result;
}
