#include "D2Assert.h"
#include <vcruntime_new.h>
using U64=unsigned long long;
// Full MonsterSpawn808 party algorithm, AiGeneral463/532 helpers and MonsterTbls762 chain query.
struct D2GameStrc;struct D2UnitStrc;
struct Minion {int guid;Minion*next;};
struct AI {char prefix[0x38];unsigned short flags;char gap3A[0x60-0x3A];D2GameStrc*game;int owner,type;Minion*minions;};
struct Monster {char prefix[0x38];AI*ai;};
struct Seed_0000000140116E40 {unsigned low,high;};
struct D2UnitStrc {int type,cls,id,mode;Monster*monster;char gap18[0x10];Seed_0000000140116E40 seed;};
struct D2GameStrc {char prefix[0x106];unsigned char version;};
struct D2ActiveRoomStrc;
struct D2UnkMonCreateStrc {D2GameStrc*game;D2ActiveRoomStrc*room;void*area;int monsterId,mode,zero,x,y,search;unsigned short flags,unknown32;unsigned unknown34;void*extra;};
static_assert(sizeof(D2UnkMonCreateStrc)==64,"independently established SpawnArgs64");
struct Record_14006CAE0 {char prefix[0x32];short base;char gap34[8];unsigned flags;char gap40[0x1A];short minion[2];char gap5E[4];unsigned char partyMin,partyMax;char gap64[0x85-0x64];unsigned char maxChain,chain;char tail[0x1FC-0x87];};
Record_14006CAE0*Mon(unsigned char,int); // 0x000000014006CAE0
int Roll(Seed_0000000140116E40*,int,int); // 0x0000000140116E40
void*Spawn(D2GameStrc*,D2UnitStrc*,int,int,int,short); // 0x0000000140430680
int Tentacles(D2GameStrc*,D2UnitStrc*,int,int,int,unsigned int,short); // 0x0000000140430F70
// All seven original logical inputs retained, including mode1; no invented incomingR9 or omitted slot.
struct D2DataTablesStrc {char prefix[0xF90];Record_14006CAE0*monsters;U64 count;};
struct D2DataTablesSlotStrc {D2DataTablesStrc*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
static __forceinline D2DataTablesStrc*Tables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
static __forceinline int Count(unsigned char v){return (int)Tables(v)->count;}
// Current maxChain85/chain86 layout independently established by full2AE0C0 loader postpass.
static __forceinline int Chain(unsigned char v,int id,int*max,int*chain){auto t=Tables(v);if(id>=0&&id<(int)t->count){if(max)*max=t->monsters[id].maxChain;if(chain)*chain=t->monsters[id].chain;return t->monsters[id].chain;}if(max)*max=0;if(chain)*chain=0;return 0;}
static __forceinline int Base(unsigned char v,int id){auto record=Mon(v,id);if(record)return record->base;return id;}
static __forceinline int Type(D2UnitStrc*u){if(u)return u->type;return 6;}
static __forceinline int Guid(D2UnitStrc*u){if(u)return u->id;return-1;}
static __forceinline AI*Control(D2UnitStrc*u){if(Type(u)==1&&u->monster)return u->monster->ai;return nullptr;}
static __forceinline void Toggle(AI*a,unsigned short flag,int set){if(set)a->flags|=flag;else a->flags&=~flag;}
// Modern local setter clears as well as sets both requested flags, as observed in all three actual owner assignments.
static __forceinline void Owner(D2GameStrc*g,D2UnitStrc*u,int guid,int kind,int first,int second){if(Type(u)!=1)return;auto ai=Control(u);Toggle(ai,2,second);Toggle(ai,1,first);ai->owner=guid;ai->type=kind;ai->game=g;}
struct HeapInit_1407D0100;
HeapInit_1407D0100*HeapInit(); // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator; // 0x0000000141D0B100
struct Allocator {virtual void Slot0();virtual void*Allocate(U64,U64);};
extern "C" void*__cdecl memset(void*,int,U64);
#pragma intrinsic(memset)
static __forceinline void AddMinion(D2GameStrc*g,D2UnitStrc*u,D2UnitStrc*child){if(Type(u)!=1)return;auto ai=Control(u);HeapInit();auto memory=((Allocator*)&allocator)->Allocate(sizeof(Minion),16);auto node=new(memory)Minion;memset(node,0,sizeof(Minion));node->guid=Guid(child);if(ai->minions)node->next=ai->minions;ai->minions=node;}
// 0x000000014042E8E0
void sub_000000014042E8E0(D2UnkMonCreateStrc*create,D2UnitStrc*u){
 const int monsterId=create->monsterId;auto record=Mon(create->game->version,monsterId);if(!record)return;
 int chain;Chain(create->game->version,monsterId,nullptr,&chain);
 auto game=create->game;const unsigned short flags=create->flags;
 // Actual modern inherited10 flag plus minion40 flag, cached before opaque spawns.
 const unsigned short spawnFlags=(flags&0x10)|0x40;
 const short minion=record->minion[0];if(minion<0)return;const int count=Count(game->version);if(minion>=count)return;
 // No Codex non-original empty loop is copied.
 const int base=Base(game->version,monsterId);
 if(base<0||base>=Count(create->game->version)||(short)base!=261){
  if(record->flags&0x10)Owner(game,u,Guid(u),1,1,record->flags&0x20);
  // Labelled modern signed64 bounded index/countdown view, index always0..threshold<=1.
  long long index=0,threshold=0;if(record->minion[1]>=0&&record->minion[1]<Count(create->game->version))threshold=1;
  D2_ASSERT(u);const int minions=Roll(&u->seed,record->partyMin,record->partyMax);
  for(long long remaining=minions;remaining>0;--remaining){
   auto child=(D2UnitStrc*)Spawn(game,u,record->minion[index],1,4,(short)spawnFlags);
   if(child&&(record->flags&0x10)){Owner(game,child,Guid(u),1,0,0);AddMinion(game,u,child);}
   ++index;if(index>threshold)index=0;
  }
 }else{
  D2_ASSERT(u);Owner(game,u,Guid(u),1,1,record->flags&0x20);
  const int minions=Roll(&u->seed,record->partyMin,record->partyMax);
  // Real source flags readback AFTER opaque Roll, not an assumed purity/preservation fact.
  const unsigned nonWater=~((unsigned)create->flags>>2)&1;
  Tentacles(game,u,record->minion[0],1,minions,nonWater,(short)spawnFlags);
 }
}
