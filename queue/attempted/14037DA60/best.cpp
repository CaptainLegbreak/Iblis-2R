#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};struct Unit;struct Event;struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct AI{char pad[0x60];Game*game;int ownerId,ownerType;};struct MonsterData{char pad[0x1A];unsigned char flags;char pad1B[0x1D];AI*ai;};struct Seed{unsigned low,high;};
struct Unit{int type,classId,id,mode;MonsterData*data;char pad18[0x10];Seed seed;char pad30[0x58];StatList*stats;char pad90[0x50];Event*events;char padE8[0x3C];unsigned flags,flagsEx;int context;char pad130[0x8D];unsigned char version;};
Unit* ServerUnit(Game*,int,int); // 0x000000014032BC80
// iblis: differs equivalent ordinary game/unit prefix pointers for actual generic unit lookup, full threeformals retained.
inline Unit* Owner(Unit*u){if(!u||u->type!=1)return nullptr;auto data=u->data;if(!data)return nullptr;auto ai=data->ai;if(!ai||!ai->game)return nullptr;return ServerUnit(ai->game,ai->ownerType,ai->ownerId);}
// Complete primary AIGeneral.cpp509 minionowner operation, current x64 monsterdata/AI prefix views. No alternate callee contract.
inline unsigned Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
struct Damage;int Effective(Unit*,int,unsigned short); // 0x000000014020E7C0
using Callback=int(*)(Game*,int,Unit*,Unit*,Damage*,int,int);
int Reanimate(Game*,int,Unit*,Unit*,Damage*,int,int); // 0x000000014037D240
struct HeapInit_14075F1C0;HeapInit_14075F1C0* InitHeap(); // 0x000000014075F1C0
struct Allocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
extern char g_0000000141C1BEE0[]; // 0x0000000141C1BEE0
inline void* operator new(unsigned long long,void*p)noexcept{return p;}
// Non-original allocation initialization uses value assignment to the allocated record, avoiding placement-new null handling absent from the primary allocation operation.
// Non-original partial current eventrecord model: source-known classic fields and observed retail default ownerhandle6/-1; no originalclassidentity claimed.
struct Event{unsigned char event=0,pad1=0;unsigned short flags=0;unsigned group=0;int key=0,param1=0,param2=0,reserved14=0,ownerType=6,ownerId=-1;Callback callback=nullptr;Event*prev=nullptr;Event*next=nullptr;Event()=default;};
static_assert(sizeof(Event)==0x38,"actual retail event extent");
inline Event* Register(Unit*unit,int param1,int ownerId){if(!unit)return nullptr;InitHeap();auto allocator=reinterpret_cast<Allocator*>(g_0000000141C1BEE0);auto node=static_cast<Event*>(allocator->Allocate(sizeof(Event),16));*node=Event{};node->event=13;node->param1=param1;node->param2=ownerId;node->callback=Reanimate;node->next=unit->events;node->group=0;node->key=ownerId;if(unit->events)unit->events->prev=node;unit->events=node;return node;}
// Actual primarySkillItem.cpp1276/005C09E0 Reanimate and completeSUnitEvent.cpp277 registration operation; exacttable31. Legacyforcedvolatile reloads intentionallyomitted. Actual engineallocator ABI retained.
// 0x000000014037DA60
int sub_000000014037DA60(Game*game,int event,Unit*attacker,Unit*unit,Damage*damage,unsigned packed,int level,int context){if(!attacker||!unit||unit->type!=1)return 0;if(unit->data&&(unit->data->flags&12))return 0;// non-original: one volatile-qualified read snapshots stable incoming packedstat once before calls, retaining the observed cached lowword through ownership traversal.
const unsigned packedCopy=*static_cast<volatile const unsigned*>(&packed);int chance=Effective(attacker,packedCopy>>16,(unsigned short)packedCopy);if(chance<=0)return 0;if((int)(Random(&attacker->seed)%100)>=chance)return 0;while(attacker){if(attacker->type==0){const int ownerId=attacker->id;const unsigned short key=(unsigned short)packedCopy;Register(unit,key,ownerId);return 1;}attacker=Owner(attacker);}return 0;}
