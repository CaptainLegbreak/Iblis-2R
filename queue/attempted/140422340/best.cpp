#include <cstring>
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct Event;
struct Quest;
void sub_0000000140422040(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg); // 0x140422040
void sub_0000000140421EC0(); // 0x140421EC0
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void sub_0000000140421980(); // 0x140421980
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void sub_0000000140421740(); // 0x140421740
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void sub_0000000140386970(Quest* quest, Event* event); // 0x140386970
void sub_00000001404216C0(Quest* quest, Event* event); // 0x1404216C0
void sub_00000001404222A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg); // 0x1404222A0
bool sub_0000000140422200(Quest* pQuestData); // 0x140422200
void sub_0000000140422160(); // 0x140422160
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
extern char g_00000001419F4D90[]; // 0x1419F4D90
union Pair{double value;struct{int x,y;};};
struct InitState{char pad[0x12];bool enabled;char pad2;unsigned short mode;char pad3[2];int filter;char pad4[4];Pair pair;int value;char pad5[0x244];void* callbacks[15];void* chains;int sequence;char pad6[4];void* extra;void* active;void* seq;};
// Adapted from actual Iblis-Codex a1q4.cpp ACT1Q4_InitQuestData005971B0: D2R embeds initialized state at20, removes allocation, and changes callback set/init number/sequence ID.
// non-original: initialized prefix and address-only callback slots; original D2R callback typedefs unknown.
// 0x140422340
void sub_0000000140422340(InitState* state){memset(state->callbacks,0,sizeof(state->callbacks));
state->callbacks[3]=reinterpret_cast<void*>(&sub_0000000140422040);
state->callbacks[8]=reinterpret_cast<void*>(&sub_0000000140421EC0);
state->callbacks[0]=reinterpret_cast<void*>(&sub_0000000140421980);
state->callbacks[11]=reinterpret_cast<void*>(&sub_0000000140421740);
state->callbacks[10]=reinterpret_cast<void*>(&sub_0000000140386970);
state->callbacks[2]=reinterpret_cast<void*>(&sub_00000001404216C0);
state->callbacks[13]=reinterpret_cast<void*>(&sub_00000001404222A0);
state->seq=reinterpret_cast<void*>(&sub_0000000140422200);
state->chains=g_00000001419F4D90;// non-original: volatile scalar retains the observed stack-backed zero transfer.
volatile double pair=0;state->pair.value=pair;state->sequence=2;state->enabled=true;state->pair.x=0;state->value=0;state->extra=nullptr;state->mode=0x400;state->filter=4;state->active=reinterpret_cast<void*>(&sub_0000000140422160);}
