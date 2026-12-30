#include "D2Assert.h"

// After Iblis-Codex's D2COMMON_10475_PostStatToStatList (1.14d, Source/D2Common/Stats/StatsEx.cpp).
struct D2StatStrc
{
    unsigned short nLayer;                  // 0x00
    unsigned short nStat;                   // 0x02
    int nValue;                             // 0x04
};
struct D2StatsArrayStrc
{
    D2StatStrc* pStat;                      // 0x00
    unsigned long long nStatCount;          // 0x08
};
struct D2UnitStrc;
struct D2StatListStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    char unk0x08[0x14];
    int dwFlags;                            // 0x1C
    char unk0x20[0x10];
    D2StatsArrayStrc Stats;                 // 0x30
    char unk0x40[0x28];
    D2StatListStrc* pPrevLink;              // 0x68
    D2StatListStrc* pNextLink;              // 0x70
    D2StatListStrc* pParent;                // 0x78
    char unk0x80[0x10];
    D2StatListStrc* first;                  // 0x90
    D2StatListStrc* second;               // 0x98
    D2UnitStrc* pOwner;                     // 0xA0
    D2StatsArrayStrc FullStats;             // 0xA8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x88 - 0x04];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct StatRecord
{
    unsigned short wStatId;                 // 0x00
    char unk0x02[0x02];
    unsigned char nItemStatFlags[4];        // 0x04
    char unk0x08[0x4F - 0x08];
    unsigned char nMaxStat;                 // 0x4F
};
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
struct StatList;
void sub_000000014020CD70(StatList* pStatList, int nLayer_StatId, StatRecord* pRecord, void* pUnit);   // 0x000000014020CD70
void sub_000000014020D0C0(unsigned char nVersion, StatList* pStatList, unsigned int nLayer_StatId, int nValue, void* pUnit);   // 0x000000014020D0C0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0

inline D2StatsArrayStrc* STATLIST_GetStatsArray(D2StatListStrc* pStatList)
{
    if (pStatList->dwFlags < 0)
        return &pStatList->FullStats;
    return &pStatList->Stats;
}
inline D2UnitStrc* STATLIST_GetOwner(D2StatListStrc* pStatList)
{
    D2UnitStrc* pOwner = nullptr;
    if (pStatList->dwFlags < 0)
        pOwner = pStatList->pOwner;
    return pOwner;
}

// Hangs a list of stats on a unit and adds what is in it: all of it (nReset set), or all but the damage-related ones, which wait.
// 0x000000014020DFF0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pUnitListEx = pUnit->stats;
    if (!pUnitListEx || !(pUnitListEx->dwFlags < 0))
        return;
    sub_000000014020D2B0(pUnit->nItemsTxtVersion, pList);
    for (D2StatListStrc* i = pUnitListEx; i; i = i->pParent)
    {
        if (pList == i)
            return;
    }
    if (pList->dwFlags & 4)
        pUnitListEx->dwFlags |= 2;
    if (pList->dwFlags & 0x2000)
    {
        pList->pPrevLink = pUnitListEx->second;
        if (pUnitListEx->second)
            pUnitListEx->second->pNextLink = pList;
        pList->pNextLink = nullptr;
        pUnitListEx->second = pList;
        pList->pParent = pUnitListEx;
        pList->pUnit = pUnit;
        return;
    }
    D2StatListStrc* pPrevious = pUnitListEx->first;
    pList->pPrevLink = pPrevious;
    if (pPrevious)
        pPrevious->pNextLink = pList;
    pList->pParent = pUnitListEx;
    pUnitListEx->first = pList;
    pList->pUnit = pUnit;
    D2UnitStrc* pOwner = STATLIST_GetOwner(pList);
    const unsigned char nVersion = pUnit->nItemsTxtVersion;
    if ((pList->dwFlags & 0xA0000000) == 0xA0000000)
    {
        int aStats[16];
        int nStats = 0;
        D2StatsArrayStrc* pStatsArray = STATLIST_GetStatsArray(pList);
        for (D2StatStrc *i = pStatsArray->pStat, *pEnd = &pStatsArray->pStat[pStatsArray->nStatCount]; i != pEnd; ++i)
        {
            StatRecord* pRecord = sub_00000001400DD5D0(nVersion, i->nStat);
            if (pRecord && pRecord->nMaxStat)
                aStats[nStats++] = *(int*)i;
        }
        for (int i = 0; i < nStats; ++i)
        {
            const int nLayer_StatId = aStats[i];
            StatRecord* pRecord = sub_00000001400DD5D0(nVersion, (unsigned short)(nLayer_StatId >> 16));
            if (pRecord)
                sub_000000014020CD70((StatList*)pList, nLayer_StatId, pRecord, nullptr);
        }
    }
    D2StatsArrayStrc* pStatsArray = STATLIST_GetStatsArray(pList);
    if (nReset)
    {
        pList->dwFlags &= ~0x40000000;
        for (D2StatStrc *i = pStatsArray->pStat, *pEnd = &pStatsArray->pStat[pStatsArray->nStatCount]; i != pEnd; ++i)
            sub_000000014020D0C0(nVersion, (StatList*)pUnitListEx, *(unsigned int*)i, i->nValue, pOwner);
    }
    else
    {
        pList->dwFlags |= 0x40000000;
        for (D2StatStrc *i = pStatsArray->pStat, *pEnd = &pStatsArray->pStat[pStatsArray->nStatCount]; i != pEnd; ++i)
        {
            StatRecord* pRecord = sub_00000001400DD5D0(nVersion, i->nStat);
            if (pRecord && !(pRecord->nItemStatFlags[0] & 4))
                sub_000000014020D0C0(nVersion, (StatList*)pUnitListEx, *(unsigned int*)i, i->nValue, pOwner);
        }
    }
}
