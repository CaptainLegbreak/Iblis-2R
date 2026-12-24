#include "D2Assert.h"
struct D2PetInfo_363FA0{unsigned int seed;unsigned short name,unknown6;int hireling;};
struct PetData_363FA0{char unknown0[4];int nUnitGUID;D2PetInfo_363FA0 info;PetData_363FA0*next;};
struct Record_140362190{PetData_363FA0*data;int value;char padC[4];Record_140362190*next;char tail[8];};
struct PlayerPets_363FA0{Record_140362190*pPetList;};
struct Player_363FA0{char pad0[0x98];PlayerPets_363FA0*pPlayerPets;};
struct Unit_363FA0{int type;char pad4[0xc];Player_363FA0*player;char pad18[0x1a5];unsigned char version;};
struct D2DataTablesStrc{char pad0[0x1300];int nRecords;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// non-original outer accessor uses a pure semantic validation helper, equivalent on all256 versions; separate real inner accessor retains its ordinary range predicate. Both actual native assertion sites remain represented.
inline bool ValidVersion_363FA0(unsigned char version){return version>=1&&version<=3;}
inline D2DataTablesStrc*OuterTables_363FA0(unsigned char version){D2_ASSERT(ValidVersion_363FA0(version));return g_aDataTables[version].pDataTables;}
inline D2DataTablesStrc*Tables_363FA0(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables;}// Actual verified362190 indexed-list accessor, inlined from the same real data access path.
inline Record_140362190*List_363FA0(unsigned char version,Record_140362190**records,int index){if(index>=0&&index<Tables_363FA0(version)->nRecords)return &(*records)[index];return nullptr;}
// Actual Codex Units.cpp UNITS_GetPlayerData, with its two retail assertions.
inline Player_363FA0*PlayerData_363FA0(Unit_363FA0*unit){D2_ASSERT(unit);D2_ASSERT(unit->type==0);return unit->player;}
// Actual Codex/D2MOO PlayerPets PLAYERPETS_GetPetInfoFromPetGUID, with D2R per-version tables and32-byte lists.
// 0x0000000140363FA0
D2PetInfo_363FA0*sub_0000000140363FA0(Unit_363FA0*unit,int guid){
    D2PetInfo_363FA0* tResultFound = nullptr;auto player=PlayerData_363FA0(unit);D2_ASSERT(player);auto pets=player->pPlayerPets;if(!pets)return nullptr;for(int type=1;type<OuterTables_363FA0(unit->version)->nRecords;++type){auto list=List_363FA0(unit->version,&pets->pPetList,type);if(list){for(auto pet=list->data;pet;pet=pet->next){if(pet->nUnitGUID==guid){ tResultFound = &pet->info; goto Found; }}}}
Found:
    return tResultFound;
}




