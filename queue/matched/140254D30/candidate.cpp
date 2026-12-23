// After Iblis-Codex's STATLIST_MergeStatLists (1.14d, Source/D2Common/Stats/StatsEx.cpp), with
// STATLIST_ApplyDamageRelatedStats and STATLIST_RemoveDamageRelatedStats inlined by the link.
// non-original: passes a value through a reference, which gives the original's choice of registers
template <class T>
__forceinline T Hold(T tValue)
{
    T tCopy = tValue;
    T& rCopy = tCopy;
    return rCopy;
}

struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
};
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
struct D2StatListExStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    char unk0x08[0x14];
    unsigned int dwFlags;                   // 0x1C
    char unk0x20[0x10];
    D2StatsArrayStrc Stats;                 // 0x30
    char unk0x40[0xA8];
    D2StatsArrayStrc FullStats;             // 0xE8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x70];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct StatRecord
{
    unsigned short wStatId;                 // 0x00
    char unk0x02[0x02];
    unsigned char nItemStatFlags[4];        // 0x04
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
struct StatList;
struct D2StatListStrc;
void sub_0000000140252730(unsigned char nVersion, StatList* pStatList, unsigned int nLayer_StatId, int nValue, void* pUnit);   // 0x0000000140252730
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30

inline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nBodyLoc;
    return 0;
}

inline D2StatsArrayStrc* STATLIST_GetStatsArray(D2StatListExStrc* pStatList)
{
    if (pStatList->dwFlags & 0x80000000)
        return &pStatList->FullStats;
    return &pStatList->Stats;
}

void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);

__forceinline int STATLIST_ApplyDamageRelatedStats(D2UnitStrc* pTarget, D2UnitStrc* pUnit)
{
    if (!pTarget || !pUnit)
        return 0;

    D2StatListExStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;

    if (pStatList->pUnit != pTarget)
    {
        STATLIST_MergeStatLists(pTarget, pUnit, 1);
        return 0;
    }

    D2StatListExStrc* pTargetStatListEx = pTarget->stats;
    if (!pTargetStatListEx || !(pTargetStatListEx->dwFlags & 0x80000000))
        return 0;

    const unsigned int dwFlags = pStatList->dwFlags;
    if (!(dwFlags & 0x40000000))
        return 0;
    pStatList->dwFlags = dwFlags & ~0x40000000;

    const unsigned char nVersion = pTarget->nItemsTxtVersion;
    D2StatsArrayStrc* pStatsArray = Hold(STATLIST_GetStatsArray(pStatList));
    D2StatStrc* pEnd = &pStatsArray->pStat[pStatsArray->nStatCount];
    for (D2StatStrc* i = pStatsArray->pStat; i != pEnd; ++i)
    {
        StatRecord* pRecord = sub_00000001400F94C0(nVersion, i->nStat);
        if (pRecord && (pRecord->nItemStatFlags[0] & 4))
            sub_0000000140252730(nVersion, (StatList*)pTargetStatListEx, *(unsigned int*)i, i->nValue, pUnit);
    }
    return 1;
}

__forceinline int STATLIST_RemoveDamageRelatedStats(D2UnitStrc* pTarget, D2UnitStrc* pUnit)
{
    if (!pTarget || !pUnit)
        return 0;

    D2StatListExStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;

    if (pStatList->pUnit != pTarget)
    {
        STATLIST_MergeStatLists(pTarget, pUnit, 0);
        return 0;
    }

    D2StatListExStrc* pTargetStatListEx = pTarget->stats;
    if (!pTargetStatListEx || !(pTargetStatListEx->dwFlags & 0x80000000))
        return 0;

    const unsigned int dwFlags = pStatList->dwFlags;
    if (dwFlags & 0x40000000)
        return 0;
    pStatList->dwFlags = dwFlags | 0x40000000;

    const unsigned char nVersion = pTarget->nItemsTxtVersion;
    D2StatsArrayStrc* pStatsArray = STATLIST_GetStatsArray(pStatList);
    D2StatStrc* pEnd = &pStatsArray->pStat[pStatsArray->nStatCount];
    for (D2StatStrc* i = pStatsArray->pStat; i != pEnd; ++i)
    {
        StatRecord* pRecord = sub_00000001400F94C0(nVersion, i->nStat);
        if (pRecord && (pRecord->nItemStatFlags[0] & 4))
            sub_0000000140252730(nVersion, (StatList*)pTargetStatListEx, *(unsigned int*)i, -i->nValue, pUnit);
    }
    return 1;
}

// Adds a unit's stats to its owner's (bType set) or takes them off, or only the damage-related ones when the list is
// already the owner's.
// 0x0000000140254D30
void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType)
{
    if (!pTarget || !pUnit)
        return;

    D2StatListExStrc* pStatListEx = pUnit->stats;
    if (!pStatListEx)
        return;

    if (pUnit->dwUnitType == 4)
    {
        const unsigned char nBodyLoc = ITEMS_GetBodyLocation(pUnit);
        if (nBodyLoc == 11 || nBodyLoc == 12)
        {
            sub_0000000140252850(pTarget->nItemsTxtVersion, pStatListEx);
            return;
        }
    }

    if (pStatListEx->pUnit == pTarget)
    {
        if (bType)
        {
            if (pStatListEx->dwFlags & 0x40000000)
                STATLIST_ApplyDamageRelatedStats(pTarget, pUnit);
        }
        else if (!(pStatListEx->dwFlags & 0x40000000))
        {
            STATLIST_RemoveDamageRelatedStats(pTarget, pUnit);
        }
    }
    else
    {
        Merge(pTarget, (D2StatListStrc*)pStatListEx, bType);
        pStatListEx->pUnit = pTarget;
    }
}
