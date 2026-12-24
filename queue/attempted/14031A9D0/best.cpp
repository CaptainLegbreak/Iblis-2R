#include "D2Assert.h"
#include <new>
struct Quest_365E40{int id;char gap4[0x44];int objectId;char gap4c[0x1d];unsigned char initialized;char gap6a[0x2a6];Quest_365E40*next;};
struct QuestControl_365E40{Quest_365E40*first;};
struct Game_365E40{char prefix[0x21d8];QuestControl_365E40*quests;};
struct Link_365E40{Quest_365E40*quest;Link_365E40*next;Link_365E40():next(nullptr){}};
struct Unit_365E40{int type,classId,id;char gapc[0xb4];Link_365E40*links;};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
struct Heap_365E40{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
extern char g_0000000141C1BEE0; // 0x0000000141C1BEE0
// Actual D2MOO QUESTS_CreateChainRecord, Quests.cpp269 onward; retail allocation and direct quest-state fields differ from legacy pool model.
// 0x000000014031A9D0
int sub_000000014031A9D0(Game_365E40*game,Unit_365E40*unit,int questId){
 D2_ASSERT(questId>=0);
 Quest_365E40*quest=nullptr;
 if(game->quests){quest=game->quests->first;while(quest){if(quest->id==questId)break;quest=quest->next;}}
 if(!quest)return 0;
 int type=6;if(unit)type=unit->type;
 if(questId==4 && type==2){if(unit->classId==61){quest->initialized=1;quest->objectId=unit->id;}}
 D2_ASSERT(unit);
 for(auto p=unit->links;p;p=p->next){if(!p->quest)break;if(p->quest==quest)return 0;}
 sub_000000014075F1C0();
 auto p=new(reinterpret_cast<Heap_365E40*>(&g_0000000141C1BEE0)->Allocate(sizeof(Link_365E40),16))Link_365E40;
 p->quest=quest;p->next=unit->links;unit->links=p;return 1;
}


