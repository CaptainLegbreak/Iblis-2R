#include "D2Assert.h"
// Non-original minimal event-list and player/client prefixes.
struct Game;struct UnitEvent{unsigned char type;char pad[0x37];UnitEvent* next;};struct Client{char pad[0x4E0];unsigned flags;};struct PlayerData{char pad[0xf0];Client* client;};struct Unit{int type;char pad04[0xc];PlayerData* data;char pad18[0x130];UnitEvent* events;};
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs actual submitted254410 definition uses unsigned short layer; prior opaque int declaration retained elsewhere.
void sub_000000014020F580(Unit*); // 0x000000014020F580
void sub_0000000140255850(Unit*,int); // 0x0000000140255850
struct sub_000000014042A0E0Unit;
void sub_0000000140225930(sub_000000014042A0E0Unit*,int); // 0x0000000140225930
void sub_00000001402EB5B0(Game*,UnitEvent*); // 0x00000001402EB5B0
// iblis: differs actual matched3790D0 definition and its call declare second argument UnitEvent*, canonical335020 unit view is opaque for this event removal entry.
void sub_000000014032D9E0(Game*,Unit*); // 0x000000014032D9E0
// 0x00000001403352C0
void sub_00000001403352C0(Game* game,Unit* unit){STATLIST_SetUnitStat(unit,6,0,0);sub_000000014020F580(unit);sub_0000000140255850(unit,0);D2_ASSERT(unit&&unit->type==0&&unit->data->client);auto client=unit->data->client;client->flags&=~2u;sub_0000000140225930((sub_000000014042A0E0Unit*)unit,1);for(auto event=unit->events;event;){auto next=event->next;if(event->type==8)sub_00000001402EB5B0(game,event);event=next;}for(auto event=unit->events;event;){auto next=event->next;if(event->type==9)sub_00000001402EB5B0(game,event);event=next;}sub_000000014032D9E0(game,unit);}
