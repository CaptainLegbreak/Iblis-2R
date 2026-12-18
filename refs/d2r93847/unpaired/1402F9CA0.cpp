// From Iblis-Codex's STATLIST_InsertStatOrFail (1.14d 0x00624C80, Source/D2Common/Stats/StatsEx.cpp). In D2R the
// stat array is a vector: the insert index search is inlined (a binary search, failing on an existing id), the
// index is narrowed to int, and the insert opens a one-element gap (as in queue/matched/1402F9BB0).
#include "D2Assert.h"

struct D2StatStrc
{
    int nPackedValue;
    int nValue;
};
struct D2StatRangeStrc
{
    D2StatStrc* pFirst;
    D2StatStrc* pLast;
    void* unk0x10;
};
struct D2StatsArrayStrc
{
    D2StatStrc* pStat;
    unsigned long long nStatCount;

    D2StatRangeStrc OpenGap(D2StatStrc* pPosition, int nCount);   // 0x0000000140132100
};

template <typename T>
inline T NarrowCast(long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<long long>(nResult) == nValue && (nResult < 0 ? -1 : 1) == (nValue < 0 ? -1 : 1));
    return nResult;
}

inline D2StatStrc* STATLIST_LowerBound(D2StatStrc* pFirst, D2StatStrc* pLast, const int& nLayer_StatId)
{
    while (pFirst != pLast)
    {
        D2StatStrc* pMiddle = &pFirst[(pLast - pFirst) / 2];
        if (pMiddle->nPackedValue < nLayer_StatId)
        {
            pFirst = pMiddle + 1;
        }
        else
        {
            pLast = pMiddle;
        }
    }
    return pFirst;
}

inline int STATLIST_FindStatInsertIndex(D2StatsArrayStrc* pStatsArray, int nLayer_StatId)
{
    D2StatStrc* pStat = STATLIST_LowerBound(pStatsArray->pStat, &pStatsArray->pStat[pStatsArray->nStatCount], nLayer_StatId);
    if (pStat != &pStatsArray->pStat[pStatsArray->nStatCount] && pStat->nPackedValue == nLayer_StatId)
    {
        return -1;
    }

    return NarrowCast<int>(pStat - pStatsArray->pStat);
}

// 0x00000001402F9CA0
D2StatStrc* STATLIST_InsertStatOrFail(D2StatsArrayStrc* pStatsArray, int nLayer_StatId)
{
    const int nIndex = STATLIST_FindStatInsertIndex(pStatsArray, nLayer_StatId);
    if (nIndex < 0)
    {
        return 0;
    }

    D2StatStrc tStat;
    tStat.nPackedValue = nLayer_StatId;
    tStat.nValue = 0;
    const D2StatRangeStrc tRange = pStatsArray->OpenGap(&pStatsArray->pStat[nIndex], 1);
    if (tRange.pFirst == tRange.pLast)
    {
        *tRange.pLast = tStat;
    }
    else
    {
        *tRange.pFirst = tStat;
    }

    return &pStatsArray->pStat[nIndex];
}
