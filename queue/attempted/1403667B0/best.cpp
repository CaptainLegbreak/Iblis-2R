#include "D2Assert.h"
// Quest argument union follows actual D2MOO Quests.h141-168; x64 text-control pointer+flags union supplies the trailing member. Other quest/game prefixes are non-original observed views.
struct Game;struct Quest;struct Unit;struct QuestArgs{Game* game;int event;Unit* target;Unit* source;void* unused;union{struct{void* extra;unsigned textFlags;};struct{int oldLevel,newLevel;};};};typedef void(*Callback)(Quest*,QuestArgs*);
struct Quest{char pad[0x10];unsigned char difficulty;char gap[0x25f];Callback callbacks[20];Quest* next;Quest* GetNext(){return this?next:nullptr;}};struct QuestControl{Quest* first;};struct Game{char pad[0x106];unsigned char version;char tail[0x20d1];QuestControl* quests;};struct Owner{char pad[0x2e0];Game* game;};
struct Level{char pad[0x1f8];int id;};struct RoomEx{char pad[0x90];Level* level;};struct D2ActiveRoomStrc{char pad[0x18];RoomEx* roomEx;};
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
unsigned char sub_00000001402593D0(unsigned char,int); // 0x00000001402593D0
// 0x00000001403667B0
void sub_00000001403667B0(Owner* owner,Unit* source,Unit* target,void* extra){D2_ASSERT(owner);QuestArgs args;args.game=owner->game;args.event=0;args.target=target;args.source=source;args.extra=extra;if(args.game->quests){auto quest=args.game->quests->first;unsigned char difficulty=255;auto room=UNITS_GetRoom(source);if(room)difficulty=sub_00000001402593D0(args.game->version,room->roomEx->level->id);for(;quest;quest=quest->GetNext()){auto callback=quest->callbacks[args.event];if(callback&&(difficulty==255||difficulty==quest->difficulty))callback(quest,&args);}}}
