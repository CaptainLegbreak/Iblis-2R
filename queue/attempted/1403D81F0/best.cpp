// Spawns a unique monster's minions: the minion is its monstats minion (or itself), the count is rolled from the
// group's min to max, and each one spawned near it gets its unique mods, its owner set and is linked into the owner's
// minion list and flagged as a minion.
#include "D2Assert.h"

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
extern IAllocator_415AEB00 g_0000000141C1BEE0;   // 0x0000000141C1BEE0

struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2MinionListStrc
{
    int dwMinionGUID;                       // 0x00
    char pad04[4];
    D2MinionListStrc* pNext;                // 0x08
};
struct D2AiControlStrc
{
    char pad00[0x38];
    unsigned short nAiFlags;                // 0x38
    char pad3A[2];
    int dwOwnerGUID;                        // 0x3C
    int dwOwnerType;                        // 0x40
    char pad44[0x1C];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
    D2MinionListStrc* pMinionList;          // 0x70
};
struct D2MonsterDataStrc
{
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x1C];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct Seed_1403D81F0 { unsigned int nLow; unsigned int nHigh; };
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    Seed_1403D81F0 tSeed;                   // 0x028
    char p030[0x18D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2MonStatsTxt_1400670E0
{
    char p00[0x5A];
    short wMinion[2];                       // 0x5A
};
struct D2DataTablesStrc
{
    char p000[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct D2ActiveRoomStrc;
struct D2RoomCoordListStrc;

D2MonStatsTxt_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
D2UnitStrc* sub_00000001403E4710(D2GameStrc* pGame, D2RoomCoordListStrc* pRoomCoordList, D2UnitStrc* pUnit, int nMonster, int nUnused, int nRings, unsigned short nFlags);   // 0x00000001403E4710
D2UnitStrc* sub_00000001403E4640(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonster, int nMode, int nRings, short nFlags);   // 0x00000001403E4640
void sub_00000001403D79D0(D2UnitStrc* pOwner, D2UnitStrc* pMinion, int nUnused, bool bAll);   // 0x00000001403D79D0

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline unsigned int SEED_RollRandomNumber(Seed_1403D81F0* pSeed)
{
    unsigned long long nSeed = pSeed->nLow * 1791398085ULL + pSeed->nHigh;
    pSeed->nLow = static_cast<unsigned int>(nSeed);
    pSeed->nHigh = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
__forceinline int SEED_RollLimitedRandomNumber(Seed_1403D81F0* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
__forceinline int SEED_RollRangedRandomNumber(Seed_1403D81F0* pSeed, int nMin, int nMax)
{
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin + 1);
}
inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    return pUnit->pMonsterData ? pUnit->pMonsterData->pAiControl : nullptr;
}

inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerGUID, int nOwnerType)
{
    if (pUnit->dwUnitType != 1)
        return;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    pAiControl->nAiFlags &= 0xFFFC;
    pAiControl->dwOwnerGUIDEx = nOwnerGUID;
    pAiControl->dwOwnerTypeEx = nOwnerType;
    pAiControl->pGame = pGame;
}

inline void AIGENERAL_AllocMinionList(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMinion)
{
    if (pOwner->dwUnitType != 1)
        return;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pOwner);
    sub_000000014075F1C0();
    D2MinionListStrc* pNode = (D2MinionListStrc*)g_0000000141C1BEE0.pVtbl->Alloc(&g_0000000141C1BEE0, 0x10, 0x10);
    *pNode = {};
    pNode->dwMinionGUID = pMinion->id;
    if (pAiControl->pMinionList)
        pNode->pNext = pAiControl->pMinionList;
    pAiControl->pMinionList = pNode;
}
inline void AIUTIL_SetOwnerGUIDAndType(D2UnitStrc* pUnit, D2UnitStrc* pOwner)
{
    if (pUnit->dwUnitType != 1)
        return;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    pAiControl->dwOwnerGUID = pOwner->id;
    pAiControl->dwOwnerType = pOwner->dwUnitType;
}
inline void MONSTERUNIQUE_ToggleMonTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag, int bSet)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
    {
        if (bSet)
            pUnit->pMonsterData->nTypeFlags |= nFlag;
        else
            pUnit->pMonsterData->nTypeFlags &= ~nFlag;
    }
}

// 0x00000001403D81F0
void sub_00000001403D81F0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2RoomCoordListStrc* pRoomCoordList, D2UnitStrc* pUnit, int nMinGroup, int nMaxGroup, unsigned short nFlags)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags & 4))
        return;

    int nMinionId;
    unsigned char nVersion;
    if (pUnit)
    {
        nMinionId = pUnit->dwClassId;
        nVersion = pUnit->tableIndex;
    }
    else
    {
        nMinionId = -1;
        nVersion = 0;
    }
    D2MonStatsTxt_1400670E0* pRecord = sub_00000001400670E0(nVersion, nMinionId);
    if (pRecord && pRecord->wMinion[0] >= 0)
    {
        D2_ASSERT(pUnit);
        if (pRecord->wMinion[0] < GetTables(pUnit->tableIndex)->nMonStatsTxtRecordCount)
            nMinionId = pRecord->wMinion[0];
    }
    if (nMinionId < 0 || nMinionId >= GetTables(pGame->nItemsTxtVersion)->nMonStatsTxtRecordCount)
        return;

    D2_ASSERT(pUnit);
    const int nCount = SEED_RollRangedRandomNumber(&pUnit->tSeed, nMinGroup, nMaxGroup);
    for (int i = 0; i < nCount; ++i)
    {
        D2UnitStrc* pMinion;
        if (pRoomCoordList)
            pMinion = sub_00000001403E4710(pGame, pRoomCoordList, pUnit, nMinionId, 0, 3, nFlags |= 0x240);
        else
            pMinion = sub_00000001403E4640(pGame, pUnit, nMinionId, 1, 3, nFlags |= 0x240);
        if (!pMinion)
            continue;

        sub_00000001403D79D0(pUnit, pMinion, 0, true);

        AIGENERAL_SetOwnerData(pGame, pMinion, pUnit->id, 1);
        AIGENERAL_AllocMinionList(pGame, pUnit, pMinion);
        AIUTIL_SetOwnerGUIDAndType(pMinion, pUnit);
        MONSTERUNIQUE_ToggleMonTypeFlag(pMinion, 16, 1);
    }
}
