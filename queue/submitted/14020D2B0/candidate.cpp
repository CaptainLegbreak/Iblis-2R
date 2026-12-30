#include "D2Assert.h"

// After Iblis-Codex's D2Common_STATLIST_FreeStatListEx and its helpers (1.14d, Source/D2Common/Stats/StatsEx.cpp).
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

    D2StatStrc* begin() { return pStat; }
    D2StatStrc* end() { return pStat + nStatCount; }
};
struct D2UnitStrc;
struct D2StatListStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    char unk0x08[0x14];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    char unk0x24[0x0C];
    D2StatsArrayStrc Stats;                 // 0x30
    char unk0x40[0x28];
    D2StatListStrc* pPrevLink;              // 0x68
    D2StatListStrc* pNextLink;              // 0x70
    D2StatListStrc* pParent;                // 0x78
    void (*pfnRemove)(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x80
    char unk0x88[8];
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
    char unk0x50[0x144 - 0x50];
};
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
struct StatList;
void sub_000000014020CD70(StatList* pStatList, int nLayer_StatId, StatRecord* pRecord, void* pUnit);   // 0x000000014020CD70
void sub_000000014020D0C0(unsigned char nVersion, StatList* pStatList, unsigned int nLayer_StatId, int nValue, void* pUnit);   // 0x000000014020D0C0

struct D2DataTablesStrc
{
    char unk0x0000[0x1258];
    StatRecord* pItemStatCostTxt;           // 0x1258
    unsigned long long nStats;              // 0x1260
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// The body of 0x00000001400DD5D0, which the link put into some of the callers.
__forceinline StatRecord* FindStat(unsigned char nVersion, int nLayer_StatId)
{
    
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    const int nStat = (unsigned short)(nLayer_StatId >> 16);
    if (nStat >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nStat < pDataTables->nStats)
            return &pDataTables->pItemStatCostTxt[nStat];
    }
    return nullptr;
}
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

// Takes a list of stats off the unit that it hangs on, with all that it added there.
// 0x000000014020D2B0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList)
{
    D2StatListStrc* pList = (D2StatListStrc*)pStatList;
    if (!pList)
        return;
    D2StatListStrc* pParent = pList->pParent;
    if (pParent)
    {
        if (pParent->dwFlags < 0)
        {
            if (pParent->first == pList)
                pParent->first = pList->pPrevLink;
            if (pParent->second == pList)
                pParent->second = pList->pPrevLink;
        }
        pList->pParent = nullptr;
    }
    if (pList->pNextLink)
        pList->pNextLink->pPrevLink = pList->pPrevLink;
    if (pList->pPrevLink)
        pList->pPrevLink->pNextLink = pList->pNextLink;
    pList->pPrevLink = nullptr;
    pList->pNextLink = nullptr;
    D2UnitStrc* pUnit = pList->pUnit;
    pList->pUnit = nullptr;
    if (pList->dwFlags & 0x2000)
        return;
    D2UnitStrc* pOwner = STATLIST_GetOwner(pList);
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
            StatRecord* pRecord = FindStat(nVersion, nLayer_StatId);
            if (pRecord)
                sub_000000014020CD70((StatList*)pList, nLayer_StatId, pRecord, nullptr);
        }
    }
    if (pParent)
    {
        D2StatsArrayStrc& tStats = *STATLIST_GetStatsArray(pList);
        D2StatsArrayStrc* const& pStatsArray = &tStats;
        
        if (pList->dwFlags & 0x40000000)
        {
            D2StatStrc* const pEnd = pStatsArray->end();
            for (D2StatStrc* i = pStatsArray->begin(); i != pEnd; ++i)
            {
                const int nLayer_StatId = *(int*)i;
                StatRecord* pRecord = FindStat(nVersion, nLayer_StatId);
                if (pRecord && !(pRecord->nItemStatFlags[0] & 4))
                    sub_000000014020D0C0(nVersion, (StatList*)pParent, nLayer_StatId, -i->nValue, pOwner);
            }
        }
        else
        {
            D2StatStrc* const pEnd = pStatsArray->end();
            for (D2StatStrc* i = pStatsArray->begin(); i != pEnd; ++i)
                sub_000000014020D0C0(nVersion, (StatList*)pParent, *(unsigned int*)i, -i->nValue, pOwner);
        }
    }
    if (pUnit && pList->pfnRemove)
        pList->pfnRemove(nVersion, pUnit, pList->nState, pList);
}
