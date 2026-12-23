// Full PlayerPets.cpp1048 RemovePet and281 RemovePetFromList, D2GameAux110 context.
#include "D2Assert.h"
struct D2UnitStrc;
struct D2GameStrc {char pad[0x106];unsigned char version;char pad107[0x2129];D2UnitStrc*pPlayerList[128];D2UnitStrc*pMonsterList[128];D2UnitStrc*pObjectList[128];D2UnitStrc*pItemList[128];D2UnitStrc*pMissileList[128];};
struct D2PlayerPetNodeStrc {unsigned nFlags;int nPetId;char petInfo[16];D2PlayerPetNodeStrc*pNext;};
struct D2PlayerPetGroupStrc {int unused,nMax,nCount;};
struct D2PlayerPetEntryStrc {D2PlayerPetNodeStrc*pPets;int nCount,nMax;D2PlayerPetGroupStrc*pGroup;};
struct PlayerPets {D2PlayerPetEntryStrc*entries;};
struct PlayerData {char pad[0x98];PlayerPets*pets;};
struct D2UnitStrc {int type,cls;unsigned id;char padC[4];PlayerData*player;char pad18[0x10C];unsigned flags;char pad128[0x30];D2UnitStrc*next;};
struct PetArg {int nPetGUID,nUnitGUID;unsigned short nPetClass,padA;int nPetType,nSeed,nName,unused18;};
static_assert(sizeof(PetArg)==28,"source context extent");
int sub_0000000140363C70(D2UnitStrc*,int); // 0x0000000140363C70
void sub_0000000140361FE0(D2GameStrc*,int); // 0x0000000140361FE0
struct Record_140362190 {char data[32];};
Record_140362190* sub_0000000140362190(unsigned char,Record_140362190**,int); // 0x0000000140362190
static __declspec(noinline) D2UnitStrc**sub_0000000140377260(int,D2GameStrc*,unsigned);
// Full verified pure bucket lookup; all3 inputs, not a clobber annotation.
// 0x0000000140377260
static D2UnitStrc**sub_0000000140377260(int type,D2GameStrc*g,unsigned id){switch(type){case 0:return &g->pPlayerList[id&127];case 1:return &g->pMonsterList[id&127];case 2:return &g->pObjectList[id&127];case 3:return &g->pMissileList[id&127];case 4:return &g->pItemList[id&127];}return nullptr;}
struct Game_14041B130;struct Unit_14041B130;
void sub_0000000140361F30(Game_14041B130*,Unit_14041B130*,Unit_14041B130*); // 0x0000000140361F30
// Callback ADDRESS only, known SynchronizeWithClient role; no callback body/ABI preservation claim.
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
void sub_0000000140378EF0(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x0000000140378EF0
struct HeapInit_1407D0100;
HeapInit_1407D0100*sub_00000001407D0100(); // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator {virtual void Slot0();virtual void Slot8();virtual void Slot10();virtual void Slot18();virtual void Free(void*);};
inline PlayerData*GetPlayer(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type==0);return u->player;}
inline void Iterate(D2GameStrc*g,PetArg*a){sub_0000000140378EF0((D2GameStrc*)(reinterpret_cast<Game_14041B130*>(g)), reinterpret_cast<void(*)(D2GameStrc*,D2UnitStrc*,void*)>(sub_0000000140361F30), (void*)(reinterpret_cast<Unit_14041B130*>(a)));}
inline D2UnitStrc*Find(D2GameStrc*g,unsigned id){auto bucket=sub_0000000140377260(1,g,id);if(!bucket)return nullptr;for(D2UnitStrc*u=*bucket;u;u=u->next)if(u->id==id)return u;return nullptr;}
inline void RemoveList(D2PlayerPetEntryStrc*list,int kill,D2GameStrc*g,int id){
 D2PlayerPetNodeStrc*previous=nullptr;
 for(D2PlayerPetNodeStrc*p=list->pPets;p;p=p->pNext){if(p->nPetId==id){
  if(previous)previous->pNext=p->pNext;else list->pPets=p->pNext;
  PetArg arg={};arg.nPetGUID=id;Iterate(g,&arg);
  D2UnitStrc*pet=Find(g,p->nPetId);if(pet){if(kill)sub_0000000140361FE0(g,p->nPetId);else pet->flags&=0x7FFFFFFF;}
  sub_00000001407D0100();reinterpret_cast<Allocator*>((char*)&allocator)->Free(p);
  --list->nCount;if(list->pGroup)--list->pGroup->nCount;D2_ASSERT(list->nCount>=0);return;
 }previous=p;}
}
// 0x00000001403632B0
void sub_00000001403632B0(D2GameStrc*g,D2UnitStrc*u,int id,int kill){
 PlayerData*data=GetPlayer(u);D2_ASSERT(data);PlayerPets*pets=data->pets;if(!pets)return;
 int type=sub_0000000140363C70(u,id);if(type==0&&kill)sub_0000000140361FE0(g,id);
 auto list=reinterpret_cast<D2PlayerPetEntryStrc*>(sub_0000000140362190(g->version,reinterpret_cast<Record_140362190**>(pets),type));
 if(list){RemoveList(list,kill,g,id);PetArg arg={};arg.nPetGUID=id;Iterate(g,&arg);}
}
