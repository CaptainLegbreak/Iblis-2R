#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct Record_140362190;
union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned long long lSeed;
};
inline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}
struct D2AiControlStrc
{
    char unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
    char unk0x1B[0x1D];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2PlayerDataStrc
{
    char unk0x00[0x98];
    Record_140362190** pPetList;            // 0x98
};
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0x80];
    D2SeedStrc tSeed;                       // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x010
        D2MonsterDataStrc* pMonsterData;    // 0x010
    };
    char unk0x18[0x10C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x4];
    int nNode;                              // 0x130
    char unk0x134[0x89];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DataTablesStrc
{
    char unk0x00[0x410];
    unsigned int* pUdeadStateMask;          // 0x410
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
struct Record1402A06A0
{
    char unk0x00[0x94];
    int bSaveMonsters;                      // 0x94
};
struct Linked_14006CB50
{
    char unk0x00[0x125];
    unsigned char nRestore;                 // 0x125
};
// A pet in its owner's list, and the head of one kind's list.
struct D2PetNodeStrc
{
    char unk0x00[0x4];
    int nUnitGUID;                          // 0x04
    char unk0x08[0x10];
    D2PetNodeStrc* pNext;                   // 0x18
};
struct Record_140362190
{
    D2PetNodeStrc* pFirst;                  // 0x00
    char unk0x08[0x18];
};
struct Unit_14029D900;
struct Unit_14045B500;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_00000001403772D0(D2GameStrc*, int, int);   // 0x00000001403772D0
bool sub_000000014037C010(D2UnitStrc* pOwner, D2UnitStrc* pUnit, bool* pbFollows);   // 0x000000014037C010
int sub_0000000140415830(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit);   // 0x0000000140415830
int sub_0000000140363C70(D2UnitStrc* pPlayer, int nUnitGUID);   // 0x0000000140363C70
void sub_00000001403632B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nUnitId, int bKill);   // 0x00000001403632B0
Record_140362190* sub_0000000140362190(unsigned char nVersion, Record_140362190** ppRecords, int nIndex);   // 0x0000000140362190
Record1402A06A0* sub_00000001402A06A0(unsigned char tableIndex, int nLevelId);   // 0x00000001402A06A0
int sub_000000014029D720(Unit_14029D900* pUnit, const unsigned int* pMask);   // 0x000000014029D720
int sub_0000000140255080(D2UnitStrc* pUnit);   // 0x0000000140255080
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40
void sub_00000001404369E0(D2GameStrc* pGame, Unit_14045B500* pUnit);   // 0x00000001404369E0
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
void sub_000000014037B5B0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014037B5B0
void sub_00000001402AA350(D2UnitStrc* pUnit);   // 0x00000001402AA350
struct Game_14041B130;
void Remove(Game_14041B130* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0

inline int SUNIT_IsDead(const D2UnitStrc* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl || !pUnit->pMonsterData->pAiControl->pGame)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->pPlayerData);
    return pUnit->pPlayerData;
}
// Whether the player still has the pet in its list once the pet's room goes to sleep.
inline int PLAYERPETS_HandlePetDeactivation(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return 0;
    Record_140362190** pPetList = UNITS_GetPlayerData(pPlayer)->pPetList;
    const int nPetGUID = pPet->id;
    if (!pPetList)
        return 0;
    const int nPetType = sub_0000000140363C70(pPlayer, nPetGUID);
    if (nPetType != 7)
        sub_00000001403632B0(pGame, pPlayer, nPetGUID, 0);
    Record_140362190* pRecord = sub_0000000140362190(pGame->nItemsTxtVersion, pPetList, nPetType);
    if (!pRecord)
        return 0;
    for (D2PetNodeStrc* pNode = pRecord->pFirst; pNode; pNode = pNode->pNext)
    {
        if (pNode->nUnitGUID == nPetGUID)
            return 1;
    }
    return 0;
}
inline int MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nTypeFlag & nFlag;
    return 0;
}

// Decides what becomes of a monster whose room goes to sleep: it is stored, kept as a pet, or removed.
// 0x000000014037C140
void sub_000000014037C140(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const int nAnimMode = pUnit->mode;
    const int bIsDead = SUNIT_IsDead(pUnit);
    const unsigned int bPet = pUnit->dwFlagEx >> 31;
    int bKeep = 0;
    if (bPet)
    {
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
        bool bFollows = false;
        if (sub_000000014037C010(pOwner, pUnit, &bFollows))
        {
            D2ActiveRoomStrc* pOwnerRoom = UNITS_GetRoom(pOwner);
            if (!bIsDead && pRoom != pOwnerRoom && bFollows)
            {
                if (sub_0000000140415830(pGame, pOwner, pUnit))
                    return;
            }
            bKeep = PLAYERPETS_HandlePetDeactivation(pGame, pOwner, pUnit);
        }
    }

    int bCompress = 0;
    if (sub_00000001402A06A0(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom))->bSaveMonsters)
        bCompress = 1;
    if (pUnit->dwFlagEx & 0x2000000)
        bCompress = 1;
    if (nAnimMode == 12)
    {
        D2SeedStrc* pSeed = pRoom ? &pRoom->tSeed : nullptr;
        if (static_cast<unsigned int>(SEED_Roll(pSeed)) % 3)
            bCompress = 0;
    }
    if (bIsDead)
    {
        if (sub_000000014029D720(reinterpret_cast<Unit_14029D900*>(pUnit), DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->pUdeadStateMask))
            bCompress = 0;
        if (sub_0000000140255080(pUnit) == 2)
            bCompress = 0;
    }
    if (pUnit->nNode < 8)
    {
        if (!bIsDead)
        {
            bCompress = 1;
            sub_0000000140379F40(pUnit, 0, 1);
            sub_00000001404369E0(pGame, reinterpret_cast<Unit_14045B500*>(pUnit));
        }
        else
        {
            bCompress = 0;
        }
    }
    if (bIsDead && (pUnit->dwClassId == 0x16B || pUnit->dwClassId == 0x16C))
        bCompress = 0;
    if (MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 0x18) && bIsDead)
        bCompress = 0;
    if (bPet)
        bCompress = 0;
    if (pUnit->dwFlagEx & 0x200)
        bCompress = 0;
    const Linked_14006CB50* pMonStats2 = sub_000000014006CB50(pGame->nItemsTxtVersion, pUnit->dwClassId);
    if (pMonStats2 && pMonStats2->nRestore)
    {
        if (pMonStats2->nRestore == 2)
            bCompress = 1;
    }
    else
    {
        bCompress = 0;
    }

    if (bKeep)
    {
        pUnit->secondaryFlags |= 0x100;
        if (bCompress)
            sub_000000014037B5B0(pGame, pUnit);
        sub_00000001402AA350(pUnit);
    }
    else
    {
        if (bCompress)
            sub_000000014037B5B0(pGame, pUnit);
        Remove(reinterpret_cast<Game_14041B130*>(pGame), pUnit);
    }
}
