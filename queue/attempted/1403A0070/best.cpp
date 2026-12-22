#include "D2Assert.h"

struct D2PetInfo_363FA0
{
    unsigned int seed;                      // 0x00
    unsigned short name;                    // 0x04
    unsigned short unknown6;                // 0x06
    int hireling;                           // 0x08
};
struct PetData { unsigned flags; unsigned id; D2PetInfo_363FA0 info; PetData* next; };
struct PetList { PetData* first; int count; char padc[0x14]; };
struct PlayerPets { PetList* lists; };
struct PlayerData { char pad[0x98]; PlayerPets* pets; };
struct Owner_140250F10;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned id;                      // 0x008
    int mode;                         // 0x00C
    PlayerData* pPlayerData;                // 0x010
    char pad18[0x70];
    Owner_140250F10* stats;             // 0x088
    char pad90[0x94];
    unsigned dwFlagEx;                       // 0x124
    unsigned secondaryFlags;                      // 0x128
    char pad12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char pad160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char pad[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char pad107[0x2230 - 0x107];
    D2UnitStrc* pPlayerList[128];
    D2UnitStrc* pMonsterList[128];
    D2UnitStrc* pObjectList[128];
    D2UnitStrc* pItemList[128];
    D2UnitStrc* pMissileList[128];
};
struct D2DataTablesStrc { char pad[0x1300]; int nRecords; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

struct Unit_363FA0;
D2PetInfo_363FA0* sub_0000000140363FA0(Unit_363FA0* unit, int guid); // 0x0000000140363FA0
struct Record_1402B5AA0
{
    char pad000[0x14C];
    unsigned short nFirstName;              // 0x14C
    char pad14E[2];
};
Record_1402B5AA0* sub_00000001402B5AA0(unsigned char nType, int bAlt, int nId, int nLevel); // 0x00000001402B5AA0
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId); // 0x00000001400F94C0
struct Info_140250F10;
int sub_0000000140250F10(Owner_140250F10* pOwner, int nKey, Info_140250F10* pInfo); // 0x0000000140250F10

static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int, D2GameStrc*, unsigned);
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

#pragma pack(push, 1)
struct Packet_1403A0070
{
    char pad00[0x9F];
    unsigned int nFlags;                    // 0x9F
    unsigned int nSeed;                     // 0xA3
    unsigned short nName;                   // 0xA7
    unsigned short nHireling;               // 0xA9
    int nExperience;                        // 0xAB
};
#pragma pack(pop)

inline int Count(unsigned char version) { D2_ASSERT(version >= 1 && version <= 3); return g_aDataTables[version].pDataTables->nRecords; }
inline PlayerData* GetPlayerData(D2UnitStrc* unit) { D2_ASSERT(unit); D2_ASSERT(unit->dwUnitType == 0); return unit->pPlayerData; }
inline D2UnitStrc* GetMonster(D2GameStrc* game, unsigned id)
{
    D2UnitStrc** bucket = sub_0000000140377260(1, game, id);
    if (bucket)
        for (D2UnitStrc* unit = *bucket; unit; unit = unit->pListNext)
            if (unit->id == id)
                return unit;
    return nullptr;
}
inline PetList* GetList(D2GameStrc* game, PlayerData* data, int type)
{
    if (type >= 0 && type < Count(game->nItemsTxtVersion))
    {
        PlayerPets* pets = data->pets;
        if (pets)
            return &pets->lists[type];
    }
    return nullptr;
}
inline D2UnitStrc* GetFirstPet(D2GameStrc* game, D2UnitStrc* player, int type)
{
    PlayerData* data = GetPlayerData(player);
    if (data)
    {
        PetList* list = GetList(game, data, type);
        if (list && list->first)
            return GetMonster(game, list->first->id);
    }
    return nullptr;
}
inline int GetStat(D2UnitStrc* pUnit, int nStat)
{
    Owner_140250F10* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, nStat << 16, reinterpret_cast<Info_140250F10*>(pRecord));
}
inline bool IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || (pUnit->dwFlagEx & 0x10000))
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

// Fills the packet's mercenary part: seed, name (as an offset), class, experience and whether it is dead.
// 0x00000001403A0070
void sub_00000001403A0070(D2GameStrc* pGame, D2UnitStrc* pPlayer, Packet_1403A0070* pPacket)
{
    D2UnitStrc* pHireling = GetFirstPet(pGame, pPlayer, 7);
    if (!pHireling)
        return;
    D2PetInfo_363FA0* pInfo = sub_0000000140363FA0(reinterpret_cast<Unit_363FA0*>(pPlayer), pHireling->id);
    Record_1402B5AA0* pRecord = sub_00000001402B5AA0(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, pInfo->hireling, GetStat(pHireling, 12));
    if (!pRecord)
        return;
    pPacket->nSeed = pInfo->seed;
    pPacket->nName = pInfo->name;
    pPacket->nHireling = (unsigned short)pInfo->hireling;
    pPacket->nExperience = GetStat(pHireling, 13);
    pPacket->nFlags = 0;
    pPacket->nName -= pRecord->nFirstName;
    if (IsDead(pHireling))
        pPacket->nFlags = 0x10000;
}
