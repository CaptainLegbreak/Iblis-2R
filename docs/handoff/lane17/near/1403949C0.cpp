#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    int nStateId;                           // 0x20
    float fDelay;                           // 0x24
    char p28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char p70[0x60];
    D2StatListStrc* first;                  // 0xD0
    D2StatListStrc* second;                 // 0xD8
};
struct GameRules
{
    unsigned int nRules;                    // 0x00
    unsigned char nDifficulty;              // 0x04
    unsigned char nVersion;                 // 0x05
    unsigned char nGameType;                // 0x06
};
struct MonsterInit
{
    char p00[0x14];
    GameRules tRules;                       // 0x14
    char p1C[0x1C];
};
struct D2MonsterDataStrc
{
    char p00[0x1A];
    unsigned char nTypeFlags;               // 0x1A
    char p1B[0x1];
    char p1C[0x14];
    unsigned int nFlags30;                  // 0x30
    char p34[0x44];
    MonsterInit tInit;                      // 0x78
};
struct D2UnitEventStrc
{
    unsigned char nType;                    // 0x00
    char p01[0x37];
    D2UnitEventStrc* pNext;                 // 0x38
};
struct D2SeedStrc
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char p18[0x10];
    D2SeedStrc tSeed;                       // 0x28
    char p30[0x58];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x48];
    D2GameStrc* pGame;                      // 0xD8
    char pE0[0x48];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x1C];
    D2UnitEventStrc* pEvents;               // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char p00[0x101];
    unsigned char nGameType;                // 0x101
    char p102[0x2];
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1];
    unsigned int nRules;                    // 0x108
    char p10C[0x64];
    int frame;                              // 0x170
};
struct Record_14006CAE0
{
    char p00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
    char p3D[0x17D];
    char aColdEffect[3];                    // 0x1BA
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the list hands its callback four values, and the callers here give it functions that take them
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, int nArg1, int nArg2, int nArg3);   // 0x0000000140336780
// iblis: differs the same record under the type names this unit uses
struct Record_1402B5C00
{
    char p00[0x0C];
    int nFlag0C;                            // 0x0C
};
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int nType, int nId);   // 0x00000001402B5C00
void sub_0000000140335020(D2GameStrc* pGame, D2UnitEventStrc* pEvent);   // 0x0000000140335020
// iblis: differs the same record under the type names this unit uses
void sub_0000000140394230(D2UnitStrc* pSource, D2UnitStrc* pUnit, int nLength);   // 0x0000000140394230
void sub_0000000140394790(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140394790

struct Difficulty_1403949C0
{
    char p00[0x10];
    int nFreezeDivisor;                     // 0x10
    char p14[0x70];
};
struct Tables_1403949C0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
    char p2D4[0x1244];
    Difficulty_1403949C0* pDifficulties;     // 0x1518
    int nDifficulties;                      // 0x1520
};
struct D2DataTablesSlotStrc
{
    Tables_1403949C0* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Record_1401B75D0
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline Tables_1403949C0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}

__forceinline D2StatListStrc* GetStateList(D2UnitStrc* pUnit, int nState)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return nullptr;
    if (pStats->nFlags >= 0)
        return nullptr;
    if (!nState)
        return nullptr;
    for (D2StatListStrc* pList = pStats->first; pList; pList = pList->pNext)
        if (pList->nStateId == nState)
            return pList;
    for (D2StatListStrc* pList = pStats->second; pList; pList = pList->pNext)
        if (pList->nStateId == nState)
            return pList;
    return nullptr;
}

__forceinline void EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < 0)
        return;
    D2_ASSERT(pUnit);
    if (nState < GetTables(GetVersion(pUnit))->nStates)
    {
        D2StatListStrc* pStats = pUnit->stats;
        if (pStats && pStats->nFlags < 0 && nState < 511)
        {
            const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
            const unsigned int nMask = 1u << (unsigned(nState) & 31);
            const unsigned int nOld = StateBits(pStats)[nIndex];
            StateBits(pStats)[nIndex] = nOld | nMask;
            if (!(nOld & nMask))
            {
                const unsigned char nVersion = pUnit->tableIndex;
                const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
                StateBits(pStats)[nIndex + nOffset] |= nMask;
                Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_00000001402AA2B0(pUnit);
    }
}

__forceinline void SetExpiry(D2StatListStrc* pList, int nFrame)
{
    if (nFrame > 0)
        pList->nFlags |= 2;
    pList->fDelay = float(nFrame);
}

__forceinline D2GameStrc* GetGame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pGame;
}

__forceinline Difficulty_1403949C0* GetDifficulty(unsigned char nVersion, int nDifficulty)
{
    Tables_1403949C0* pTables = GetTables(nVersion);
    int nIndex = nDifficulty > 0 ? nDifficulty : 0;
    const int nLast = pTables->nDifficulties - 1;
    nIndex = nIndex < nLast ? nIndex : nLast;
    return &pTables->pDifficulties[nIndex];
}

__forceinline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (!pStats)
                return 0;
            if (pStats->nFlags >= 0)
                return 0;
            return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        return 0;
    }
}

__forceinline int GetColdEffect(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -50;
    if (pUnit->dwUnitType != 1)
        return -50;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pGame->nItemsTxtVersion, pUnit->dwClassId);
    if (!pRecord)
        return -50;
    return pRecord->aColdEffect[pGame->nDifficulty];
}

__forceinline Record_14006CAE0* GetRecord(D2UnitStrc* pSource, D2UnitStrc* pUnit)
{
    const int nClassId = static_cast<short>(pUnit->dwClassId);
    return sub_000000014006CAE0(GetVersion(pSource), nClassId);
}

__forceinline int IsBoss(Record_14006CAE0* pRecord, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    if (!pRecord)
        pRecord = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3C & 0x40;
}

__forceinline D2MonsterDataStrc* GetMonsterData(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

__forceinline int GetType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

__forceinline bool HasTypeFlag(D2MonsterDataStrc* pData, int nFlag)
{
    return pData && (pData->nTypeFlags & 8) != 0;
}

__forceinline bool HasTypeFlag2(D2MonsterDataStrc* pData, int nFlag)
{
    if (!pData)
        return false;
    return (pData->nTypeFlags & 8) != 0;
}

__forceinline int IsUnique(D2UnitStrc* pUnit)
{
        if (!pUnit)
        return 0;
    if (pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (pData)
        {
            if (pData->nTypeFlags & 8)
                return 1;
            return 0;
        }
    }
    return 0;
}

__forceinline int IsHireling(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    if (pUnit->dwUnitType != 1)
        return 0;
    Record_1402B5C00* pRecord = sub_00000001402B5C00(pUnit->tableIndex, pUnit->tableIndex != 1, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlag0C != 0;
}

__forceinline MonsterInit GetInit(D2MonsterDataStrc* pData)
{
    return pData->tInit;
}

__forceinline GameRules GetRules(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameRules tRules;
    tRules.nDifficulty = pGame->nDifficulty;
    tRules.nVersion = pGame->nItemsTxtVersion;
    tRules.nGameType = pGame->nGameType;
    tRules.nRules = pGame->nRules;
    if (pUnit->pMonsterData && (pUnit->pMonsterData->nFlags30 & 4))
    {
        const MonsterInit tInit = pUnit->pMonsterData->tInit;
        return tInit.tRules;
    }
    return tRules;
}

__forceinline void RemoveEvents(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 1);
    D2UnitEventStrc* pNext;
    for (D2UnitEventStrc* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNext;
        if (pEvent->nType == 2)
            sub_0000000140335020(pGame, pEvent);
    }
}

// Freezes a unit: gives it state 1 for nLength frames, which the difficulty shortens for monsters. Players, bosses,
// unique monsters and hirelings are only slowed down. A frozen monster's think events wait until it thaws.
// 0x00000001403949C0
void sub_00000001403949C0(D2UnitStrc* pSource, D2UnitStrc* pUnit, int nLength)
{
    if (nLength <= 0)
        return;
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_0000000140394230(pSource, pUnit, nLength);
        return;
    case 1:
    {
        if (CheckState(pUnit, 54))
            return;
        if (IsBoss(GetRecord(pSource, pUnit), pUnit) |\
| IsUnique(pUnit))
        {
            sub_0000000140394230(pSource, pUnit, nLength);
            return;
        }
        if (IsHireling(pUnit))
        {
            sub_0000000140394230(pSource, pUnit, nLength);
            return;
        }
        break;
    }
    } 
    D2StatListStrc* pList = GetStateList(pUnit, 1);
    D2GameStrc* pGame = GetGame(pSource);
    if (GetColdEffect(pGame, pUnit) >= 0)
        return;
    if (pUnit->dwUnitType == 1)
    {
        const GameRules tRules = GetRules(pGame, pUnit);
        const int nDivisor = GetDifficulty(pGame->nItemsTxtVersion, tRules.nDifficulty)->nFreezeDivisor;
        D2_ASSERT(nDivisor);
        nLength /= nDivisor;
    }
    int nExpiry = pGame->frame + nLength;
    if (!pList)
    {
        EnableState(pUnit, 1);
        pList = AllocState(2, nExpiry, pSource->dwUnitType, pSource->id);
        if (pList)
            pList->nStateId = 1;
        sub_0000000140255AD0(pList, sub_0000000140394790);
        Merge(pUnit, pList, 1);
    }
    else
    {
        const int nOld = static_cast<int>(pList->fDelay);
        if (nOld < nExpiry)
            SetExpiry(pList, nExpiry);
        else
            nExpiry = nOld;
    }
    EVENT_SetEvent(pGame, pUnit, 12, nExpiry, 0, 0, 0);
    RemoveEvents(pGame, pUnit);
    EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + 1 + nLength, 0, 0, 0);
}
