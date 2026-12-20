
## 2r-lanes0709-esk (esk), 2026-12-16 21:59:37

Actual Iblis-Codex PLAYERPETS_GetPetTypeFromPetGUID00574A20. Unit/playerdata asserts andpet-list32B/node32B layouts proved. Direct Count-validated insideGetPetList addedextra5thassert raw359/norm324. ExistingCodex count-takingGetPetList helper+count-periteration raw307/norm279, butcompilerremovesnative redundantnegativeindexguard andchanges slot-pointer hoisting. Usingclassic rawtablecount ininnerhelper withcallerprevalidatedversion andoriginalfor-loop also307/norm279; forceinlineinert. Original293 retainsnegativeguard andreloaddatatablepointer atloophead whilehoistingslotaddress. Need actuallate-LTCG helper boundary, no referencealiases/volatile/narrowcasts used. Besttool1014 raw. Source belowlatestsemanticshape.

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
// The loop's Count access has already validated the version before this classic raw count lookup.
__forceinline PetList* PetListFromType(PlayerPets* pets,int type,unsigned char version){if(type<0 || type>=g_aDataTables[version].pDataTables->count)return nullptr;return &pets->lists[type];}
// Actual Iblis-Codex PLAYERPETS_GetPetTypeFromPetGUID00574A20.
// 0x0000000140363C70
int sub_0000000140363C70(D2UnitStrc* player,int guid) {
 auto data=GetPlayerData(player);D2_ASSERT(data);
 if(!data->pets)return 0;
 for(int type=1;type<Count(player->tableIndex);++type) {
  auto list=PetListFromType(data->pets,type,player->tableIndex);
  if(list)for(auto pet=list->first;pet;pet=pet->next)if(pet->id==static_cast<unsigned>(guid))return type;
 }
 return 0;
}

```

## 2r-mkh0 (esk), 2026-12-20 02:21:42

Fresh-owner ONE full-source framework hypothesis only: complete actual matched362190 array-pointer body (unsigned version, PetList** input, int index, early negative guard) with full real GetTables hierarchy at both count sites. This replaces prior flattened raw-count/count-taking PetListFromType; full PlayerPets1077 body unchanged. Result359raw/324norm native293, five actual generated assertions vs nativefour; actual helper type does not recover native merged dataset-check boundary. No replay of old raw count/negative guard/RA families, no removal of generated checks to chase bytes. Hypothesis consumed once; releasing honest full helper source with full retail macro.
