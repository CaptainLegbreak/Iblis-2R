#include <cstring>
struct Unit_14040F5F0;struct Quest;struct QuestEvent;struct D2QuestDataStrc;struct D2QuestArgStrc;
bool sub_000000014040F5F0(void* pGame, unsigned short nId, void* pUnused, Unit_14040F5F0* pUnit); // 0x14040F5F0
void sub_000000014040FF20(Quest* quest, QuestEvent* event); // 0x14040FF20
void sub_000000014040F660(); // 0x14040F660
// iblis: differs Address-only callback identity; full signature unknown and never invoked by this initializer.
void sub_000000014040F880(); // 0x14040F880
// iblis: differs Address-only callback identity; full signature unknown and never invoked by this initializer.
void sub_0000000140408F50(); // 0x140408F50
void sub_000000014040FF40(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg); // 0x14040FF40
void ACT2Q5_Callback08_MonsterKilled(Quest* quest, QuestEvent* event); // 0x14040FE30
extern char g_00000001419F3FA0[]; // 0x1419F3FA0
union Pair{double value;struct{int x,y;};};
struct State{char pad[0x12];bool enabled;char pad2;unsigned short mode;char pad3[0xa];unsigned short count;char pad4[6];void* context;Pair point;char pad5[0x238];void* callbacks[15];void* chains;int id;char pad6[4];void* extra;void* active;};
// non-original: initialized quest-data prefix and address-only callback-slot view; original callback typedefs are not recovered.
// 0x14040FFC0
void sub_000000014040FFC0(State* state){memset(state->callbacks,0,sizeof(state->callbacks));state->chains=g_00000001419F3FA0;memset(&state->count,0,16);state->enabled=true;state->mode=0x200;// non-original: volatile local scalar preserves the observed stack-backed zero-value transfer.
volatile double point=0;state->point.value=point;
state->active=reinterpret_cast<void*>(&sub_000000014040F5F0);
state->callbacks[3]=reinterpret_cast<void*>(&sub_000000014040FF20);
state->callbacks[0]=reinterpret_cast<void*>(&sub_000000014040F660);
state->callbacks[11]=reinterpret_cast<void*>(&sub_000000014040F880);
state->callbacks[10]=reinterpret_cast<void*>(&sub_0000000140408F50);
state->callbacks[13]=reinterpret_cast<void*>(&sub_000000014040FF40);
state->callbacks[8]=reinterpret_cast<void*>(&ACT2Q5_Callback08_MonsterKilled);
state->id=13;state->extra=nullptr;state->count=0;*reinterpret_cast<unsigned char*>(&state->point)=0;state->context=nullptr;}
