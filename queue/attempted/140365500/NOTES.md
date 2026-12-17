
## 2r-lanes0709-esk (esk), 2026-12-16 21:59:53

Actual Iblis-Codex PLAYERPETS_GetFirstPetByType00574EC0. Canonical377260 takes3arguments(type,game,GUID); retainedrealGUIDformal. Raw321/norm300 vs292: native keepsGUID inR8 acrosshelpercall becausecallee preservesit; compiler TU savesGUID in nonvolatile (sameknown3772D0 andothercallers IPRA barrier). Allthree asserts andpet-list/dead-filter flow faithfullyfromCodex; no ABI omission/flag changes orfakecalls. Onegroundedbaselinecompile, no repetitionof knownfailedpreserve-registerfamilies.

```cpp
#include "D2Assert.h"
struct PetData {unsigned flags;unsigned id;char pad8[0x10];PetData* next;};
struct PetList {PetData* first;int count;char padc[0x14];};
struct PlayerPets {PetList* lists;};
struct PlayerData {char pad[0x98];PlayerPets* pets;};
struct D2UnitStrc {int dwUnitType;int dwClassId;unsigned dwUnitId;int mode;PlayerData* pPlayerData;char pad18[0x140];D2UnitStrc* pListNext;char pad160[0x5d];unsigned char tableIndex;};
struct D2GameStrc {char pad[0x106];unsigned char version;};
struct Tables {char pad[0x1300];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed pet-type count view at1300.
inline int Count(unsigned char version){D2_ASSERT(version>=1 && version<=3);return g_aDataTables[version].pDataTables->count;}
inline PlayerData* GetPlayerData(D2UnitStrc* unit){D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType==0);return unit->pPlayerData;}
D2UnitStrc** sub_0000000140377260(int,D2GameStrc*,unsigned); // 0x0000000140377260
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

```
