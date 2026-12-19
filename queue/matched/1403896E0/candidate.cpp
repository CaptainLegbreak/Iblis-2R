#include "D2Assert.h"
// Non-original minimal event/unit prefixes; scalar48-byte ModeChange follows actual verified42CB20/42D4A0 game callers.
struct D2GameStrc;struct Object_14026CAF0;struct Event{unsigned char type;char p[0x37];Event* next;};struct D2UnitStrc{int type;char p4[0x34];Object_14026CAF0* path;char p40[0xe4];unsigned flags;char p128[0x20];Event* events;};struct Context{void* unused;D2GameStrc* game;};struct ModeChange{int slot,value;D2UnitStrc* unit;unsigned long long field10;int x,y;unsigned char state,field21;unsigned short field22;unsigned field24;unsigned long long field28;};
void sub_000000014039F5D0(D2UnitStrc*,bool); // 0x000000014039F5D0
void sub_000000014026CAF0(Object_14026CAF0*); // 0x000000014026CAF0
void sub_0000000140335020(D2GameStrc*,Event*); // 0x0000000140335020
// iblis: differs real Game_140335020/Unit_140335020 ABI, minimal event-linked unit prefix only.
void sub_0000000140254410(D2UnitStrc*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actual submitted254410 definition proves unsigned short layer, older declaration-only registry int.
void sub_00000001403E5120(D2UnitStrc*,int,ModeChange*); // 0x00000001403E5120
// iblis: differs canonical SlotState same48-byte object, actual scalar ModeChange callers verified.
int sub_00000001403E4A40(D2GameStrc*,ModeChange*,int); // 0x00000001403E4A40
// iblis: differs actual42CB20 tests int result; prior declarations discard it.
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
// 0x00000001403896E0
void sub_00000001403896E0(Context* context,D2UnitStrc* unit){sub_000000014039F5D0(unit,true);D2_ASSERT(unit);D2_ASSERT(unit->type!=5);sub_000000014026CAF0(unit->path);auto game=context->game;for(auto current=unit->events;current;){auto next=current->next;if(current->type==2)sub_0000000140335020(game,current);current=next;}sub_0000000140254410(unit,6,0,0);ModeChange state;sub_00000001403E5120(unit,12,&state);state.x=0;state.y=0;sub_00000001403E4A40(context->game,&state,1);sub_00000001402AA2B0(unit);unit->flags|=1;}
