#include "D2Assert.h"
struct PetData {unsigned flags;unsigned id;char pad8[0x10];PetData* next;};
struct PetList {PetData* first;int count;char padc[0x14];};
struct PlayerPets {PetList* lists;};
struct PlayerData {char pad[0x98];PlayerPets* pets;};
struct D2UnitStrc {int dwUnitType;int dwClassId;unsigned dwUnitId;int mode;PlayerData* pPlayerData;char pad18[0x140];D2UnitStrc* pListNext;char pad160[0x5d];unsigned char tableIndex;};
struct D2GameStrc {char pad[0x106];unsigned char version;char pad107[0x2230-0x107];D2UnitStrc* pPlayerList[128];D2UnitStrc* pMonsterList[128];D2UnitStrc* pObjectList[128];D2UnitStrc* pItemList[128];D2UnitStrc* pMissileList[128];};
struct Tables {char pad[0x1300];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed pet-type count view at1300.
inline int Count(unsigned char version){D2_ASSERT(version>=1 && version<=3);return g_aDataTables[version].pDataTables->count;}
inline PlayerData* GetPlayerData(D2UnitStrc* unit){D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType==0);return unit->pPlayerData;}
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int,D2GameStrc*,unsigned);
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}




inline D2UnitStrc* Monster(D2GameStrc* game,unsigned id){D2_ASSERT(game);auto bucket=sub_0000000140377260(1,game,id);if(bucket)for(auto unit=*bucket;unit;unit=unit->pListNext)if(unit->dwUnitId==id)return unit;return nullptr;}
inline PetList* GetList(D2GameStrc* game,PlayerData* data,int type){if(type>=0 && type<Count(game->version)){auto pets=data->pets;if(pets)return &pets->lists[type];}return nullptr;}
// Actual Iblis-Codex PLAYERPETS_GetFirstPetByType00574EC0, D2R hash lookup helper retained.
// 0x0000000140365500
D2UnitStrc* sub_0000000140365500(D2GameStrc* game,D2UnitStrc* player,int type,int includeDead) {
 auto data=GetPlayerData(player);
 if(data) {
  auto list=GetList(game,data,type);
  if(list) {
   auto pet=list->first;
   for(;pet;pet=pet->next)if(includeDead || !(pet->flags&1))break;
   if(pet)return Monster(game,pet->id);
  }
 }
 return nullptr;
}
