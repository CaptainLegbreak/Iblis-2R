#include "D2Assert.h"
// Non-original minimal event-list and player/client prefixes.
struct Game;struct UnitEvent{unsigned char type;char pad[0x37];UnitEvent* next;};struct Client{char pad[0x510];unsigned flags;};struct PlayerData{char pad[0xf0];Client* client;};struct Unit{int type;char pad04[0xc];PlayerData* data;char pad18[0x130];UnitEvent* events;};
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actual submitted254410 definition uses unsigned short layer; prior opaque int declaration retained elsewhere.
void sub_0000000140255D40(Unit*); // 0x0000000140255D40
void sub_000000014029D570(Unit*,int); // 0x000000014029D570
struct sub_00000001404757B0Unit;
void sub_000000014026C7B0(sub_00000001404757B0Unit*,int); // 0x000000014026C7B0
void sub_0000000140335020(Game*,UnitEvent*); // 0x0000000140335020
// iblis: differs actual matched3790D0 definition and its call declare second argument UnitEvent*, canonical335020 unit view is opaque for this event removal entry.
void sub_00000001403790D0(Game*,Unit*); // 0x00000001403790D0
// 0x0000000140380B40
void sub_0000000140380B40(Game* game,Unit* unit){sub_0000000140254410(unit,6,0,0);sub_0000000140255D40(unit);sub_000000014029D570(unit,0);D2_ASSERT(unit&&unit->type==0&&unit->data->client);auto client=unit->data->client;client->flags&=~2u;sub_000000014026C7B0((sub_00000001404757B0Unit*)unit,1);for(auto event=unit->events;event;){auto next=event->next;if(event->type==8)sub_0000000140335020(game,event);event=next;}for(auto event=unit->events;event;){auto next=event->next;if(event->type==9)sub_0000000140335020(game,event);event=next;}sub_00000001403790D0(game,unit);}
