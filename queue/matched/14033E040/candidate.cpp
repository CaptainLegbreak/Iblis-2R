#include "D2Assert.h"
// Non-original minimal event/unit prefixes; scalar48-byte ModeChange follows actual verified42CB20/42D4A0 game callers.
struct D2GameStrc;struct Object_140225C70;struct Event{unsigned char type;char p[0x37];Event* next;};struct D2UnitStrc{int type;char p4[0x34];Object_140225C70* path;char p40[0xe4];unsigned flags;char p128[0x20];Event* events;};struct Context{void* unused;D2GameStrc* game;};struct ModeChange{int slot,value;D2UnitStrc* unit;unsigned long long field10;int x,y;unsigned char state,field21;unsigned short field22;unsigned field24;unsigned long long field28;};
void sub_0000000140354090(D2UnitStrc*,bool); // 0x0000000140354090
void sub_0000000140225C70(Object_140225C70*); // 0x0000000140225C70
void sub_00000001402EB5B0(D2GameStrc*,Event*); // 0x00000001402EB5B0
// iblis: differs real Game_1402EB5B0/Unit_1402EB5B0 ABI, minimal event-linked unit prefix only.
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs actual submitted254410 definition proves unsigned short layer, older declaration-only registry int.
void sub_000000014038CB80(D2UnitStrc*,int,ModeChange*); // 0x000000014038CB80
// iblis: differs canonical SlotState same48-byte object, actual scalar ModeChange callers verified.
int sub_000000014038C4A0(D2GameStrc*,ModeChange*,int); // 0x000000014038C4A0
// iblis: differs actual42CB20 tests int result; prior declarations discard it.
void sub_0000000140262540(D2UnitStrc*); // 0x0000000140262540
// 0x000000014033E040
void sub_000000014033E040(Context* context,D2UnitStrc* unit){sub_0000000140354090(unit,true);D2_ASSERT(unit);D2_ASSERT(unit->type!=5);sub_0000000140225C70(unit->path);auto game=context->game;for(auto current=unit->events;current;){auto next=current->next;if(current->type==2)sub_00000001402EB5B0(game,current);current=next;}STATLIST_SetUnitStat(unit,6,0,0);ModeChange state;sub_000000014038CB80(unit,12,&state);state.x=0;state.y=0;sub_000000014038C4A0(context->game,&state,1);sub_0000000140262540(unit);unit->flags|=1;}
