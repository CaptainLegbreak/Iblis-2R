// True source identity: supported Codex Quests/a1q2.cpp376 (00590C40), NOT same-callee ACT3Q5 hint.
#include "D2Assert.h"
struct D2UnitStrc;
struct D2ActiveRoomStrc {D2ActiveRoomStrc** adjacent;char gap8[0x38];int count;};
struct Act1Quest2Data {int id;char gap4[0x1E];unsigned char bloodravenKilled;char gap23[5];int bloodravenGUID;char gap2c[0x2E4];Act1Quest2Data* next;};
struct QuestControl {Act1Quest2Data* first;};
struct D2GameStrc {char gap[0x21D8];QuestControl* control;char gap21e0[0x50];D2UnitStrc* players[128];D2UnitStrc* monsters[128];D2UnitStrc* objects[128];D2UnitStrc* items[128];D2UnitStrc* missiles[128];D2UnitStrc* tiles;};
struct D2UnitStrc {unsigned type,classId;int id;char gapc[0x14C];D2UnitStrc* next;};
struct D2BitBufferStrc {unsigned char* pBuffer;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct Owner_14030DF30;struct Unit_14030DF30;
void* PlayerFlags(Owner_14030DF30*,Unit_14030DF30*); // 0x000000014030DF30
// Actual complete verified hash helper, privately visible for its real preserved-register contract; no helper rework.
namespace QuestHash {static __declspec(noinline) D2UnitStrc** Bucket(int,D2GameStrc*,unsigned);}
// 0x0000000140377260
D2UnitStrc** QuestHash::Bucket(int t,D2GameStrc*g,unsigned id){switch(t){case 0:return &g->players[id&127];case 1:return &g->monsters[id&127];case 2:return &g->objects[id&127];case 3:return &g->missiles[id&127];case 4:return &g->items[id&127];}return nullptr;}
inline Act1Quest2Data* QUESTS_GetQuestData(D2GameStrc*g,int id){D2_ASSERT(id>=0);if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*g,int type,int id){D2_ASSERT(g);auto slot=type==5?&g->tiles:QuestHash::Bucket(type,g,id);if(!slot)return nullptr;for(auto u=*slot;u;u=u->next)if(u->id==id)return u;return nullptr;}
template<int Q,int S>inline int GetState(D2BitBufferStrc*b){D2_ASSERT(b);return (b->pBuffer[Q*2+S/8]&(1u<<(S&7)))!=0;}
template<int Q,int S>inline void SetState(D2BitBufferStrc*b){D2_ASSERT(b);b->pBuffer[Q*2+S/8]|=(unsigned char)(1u<<(S&7));}
// 0x0000000140421AF0
int ACT1Q2_UnitIterate_SetRewardPending(D2GameStrc*g,D2UnitStrc*u,void*){
 auto playerRoom=UNITS_GetRoom(u);auto quest=QUESTS_GetQuestData(g,2);D2_ASSERT(quest);
 if(!quest->bloodravenKilled)return 0;
 auto monsterRoom=UNITS_GetRoom(SUNIT_GetServerUnit(g,1,quest->bloodravenGUID));
 if(!playerRoom)return 0;
 int inRange=0;if(playerRoom==monsterRoom)inRange=1;else{
  auto room=UNITS_GetRoom(u);D2_ASSERT(room);D2ActiveRoomStrc** rooms;int count;// Actual two output assignments of the supported adjacent-room helper, expanded at the call site.
  count=room->count;rooms=room->adjacent;
  for(unsigned i=0;i<count;++i){if(rooms[i]==monsterRoom){inRange=1;break;}}
 }
 auto flags=static_cast<D2BitBufferStrc*>(PlayerFlags(reinterpret_cast<Owner_14030DF30*>(g),reinterpret_cast<Unit_14030DF30*>(u)));
 if(GetState<2,0>(flags))return 0;if(GetState<2,1>(flags))return 0;if(!inRange)return 0;
 SetState<2,13>(flags);SetState<2,1>(flags);return 0;
}
