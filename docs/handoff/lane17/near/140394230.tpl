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
    char p0C[0x1C];
    D2SeedStrc tSeed;                       // 0x28
    char p30[0x58];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x48];
    D2GameStrc* pGame;                      // 0xD8
    char pE0[0x48];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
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
    char p00[0x1BA];
    char aColdEffect[3];                    // 0x1BA
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the list hands its callback four values, and the callers here give it functions that take them
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, int nArg1, int nArg2, int nArg3);   // 0x0000000140336780
// iblis: differs the same record under the type names this unit uses
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
// iblis: differs the same record under the type names this unit uses
struct Record_14006CB50
{
    char p00[0x06];
    unsigned char nFlags06;                 // 0x06
};
Record_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
void sub_000000014027FE50(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014027FE50
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void SUNITDMG_RemoveShatterState(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140393D10

struct Difficulty_140394230
{
    char p00[0x14];
    int nColdDivisor;                       // 0x14
    char p18[0x6C];
};
struct Tables_140394230
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
    char p2D4[0x1244];
    Difficulty_140394230* pDifficulties;     // 0x1518
    int nDifficulties;                      // 0x1520
};
struct D2DataTablesSlotStrc
{
    Tables_140394230* pDataTables;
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

__forceinline Tables_140394230* GetTables(unsigned char nVersion)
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

inline D2StatListStrc* GetStateList(D2UnitStrc* pUnit, int nState)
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

inline void SetExpiry(D2StatListStrc* pList, int nFrame)
{
    if (nFrame > 0)
        pList->nFlags |= 2;
    pList->fDelay = float(nFrame);
}

inline D2GameStrc* GetGame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pGame;
}

inline unsigned int Roll(D2SeedStrc* pSeed)
{
    const unsigned long long nValue = pSeed->nHigh + 0x6AC690C5ull * pSeed->nLow;
    pSeed->nLow = static_cast<unsigned int>(nValue);
    pSeed->nHigh = static_cast<unsigned int>(nValue >> 32);
    return static_cast<unsigned int>(nValue);
}

inline Difficulty_140394230* GetDifficulty(unsigned char nVersion, int nDifficulty)
{
    Tables_140394230* pTables = GetTables(nVersion);
    int nIndex = nDifficulty > 0 ? nDifficulty : 0;
    const int nLast = pTables->nDifficulties - 1;
    nIndex = nIndex < nLast ? nIndex : nLast;
    return &pTables->pDifficulties[nIndex];
}

inline int HasFlag(Record_14006CB50* pRecord)
{
    if (!pRecord)
        return 0;
    return pRecord->nFlags06 & 8;
}

inline int GetColdEffect(D2GameStrc* pGame, D2UnitStrc* pUnit)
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

// Slows a unit down with cold: gives it state 11 for nLength frames, which the difficulty shortens for monsters, and
// one time in five marks a monster that can shatter with state 107.
// 0x0000000140394230
void sub_0000000140394230(D2UnitStrc* pSource, D2UnitStrc* pUnit, int nLength)
{
    if (nLength <= 0)
        return;
    D2StatListStrc* pList = GetStateList(pUnit, 11);
    D2GameStrc* pGame = GetGame(pSource);
    const int nEffect = GetColdEffect(pGame, pUnit);
    if (!nEffect)
        return;
    if (pUnit->dwUnitType == 1 && nEffect < 0)
    {
        const int nDivisor = GetDifficulty(pGame->nItemsTxtVersion, pGame->nDifficulty)->nColdDivisor;
        if (nDivisor)
            nLength /= nDivisor;
    }
    {{nLength = nLength > 1 ? nLength : 1;
    const int nExpiry = pGame->frame + nLength;||if (nLength < 1) nLength = 1; const int nExpiry = pGame->frame + nLength;||const int nExpiry = pGame->frame + (nLength > 1 ? nLength : 1);||int nExpiry = nLength > 1 ? nLength : 1; nExpiry += pGame->frame;}}
    if (!pList)
    {
        EnableState(pUnit, 11);
        {{y:pList||D2StatListStrc* pNew}} = AllocState(2, nExpiry, pSource->dwUnitType, pSource->id);
        EVENT_SetEvent(pGame, pUnit, 12, nExpiry, 0, 0, 0);
        if ({{y:pList||pNew}})
            {{y:pList||pNew}}->nStateId = 11;
        sub_0000000140255AD0({{y:pList||pNew}}, SUNITDMG_RemoveShatterState);
        Merge(pUnit, {{y:pList||pNew}}, 1);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, {{y:pList||pNew}}, 67, nEffect, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, {{y:pList||pNew}}, 68, nEffect, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, {{y:pList||pNew}}, 69, nEffect, 0);
        sub_000000014027FE50(pUnit, "", 0);
    }
    else if (static_cast<int>(pList->fDelay) < nExpiry)
    {
        SetExpiry(pList, nExpiry);
        EVENT_SetEvent(pGame, pUnit, 12, nExpiry, 0, 0, 0);
    }
    {{if (static_cast<int>(Roll(&pUnit->tSeed) % 100) < 20 && pUnit->dwUnitType == 1)||if (Roll(&pUnit->tSeed) % 100 < 20 && pUnit->dwUnitType == 1)}}
    {
        Record_14006CB50* pRecord = sub_000000014006CB50(pUnit->tableIndex, pUnit->dwClassId);
        {{if (!pRecord)
        {
            EnableState(pUnit, 107);
            return;
        }
        if (!(pRecord->nFlags06 & 8))
        {
            EnableState(pUnit, 107);
            return;
        }||if (!HasFlag(pRecord))
        {
            EnableState(pUnit, 107);
            return;
        } }}
    }
    sub_000000014029D1C0(pUnit, 107, 0);
}
