// Source by chat 2r-fr7q (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// 0x0000000140F6A260  changes a pool's per-entry multiplier: under the pool lock it recomputes the 16-byte-aligned
// total of every entry, and when that passes 1 MB lowers the multiplier to the largest power of two that fits; then it
// counts the items whose multiplier no longer matches.
#include <intrin.h>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

void sub_0000000140F6B620(void* pThis);   // 0x0000000140F6B620
// iblis: differs locks the pool; the matched source passes the caller's spare argument registers through

struct PoolEntryStrc
{
    unsigned int nSize;                     // 0x00
    unsigned int n04;                       // 0x04
    unsigned int n08;                       // 0x08
};

struct PoolEntryListStrc
{
    PoolEntryStrc* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
};

struct PoolItemStrc
{
    char pad00[0x14];
    unsigned int nMultiplier;               // 0x14
};

struct PoolItemListStrc
{
    PoolItemStrc** pData;                   // 0x00
    unsigned int nCount;                    // 0x08

    PoolItemStrc** begin() { return pData; }
    PoolItemStrc** end() { return pData + nCount; }
};

struct PoolStrc
{
    void* pVtable;                          // 0x00
    unsigned int nMultiplier;               // 0x08
    unsigned int nTotal;                    // 0x0C
    PoolEntryListStrc* pEntries;            // 0x10
    char pad18[0x38 - 0x18];
    PoolItemListStrc tItems;                // 0x38
    char tLock[0x28];                       // 0x48  CRITICAL_SECTION
    unsigned int nStale;                    // 0x70

    void sub_0000000140F6A260(unsigned int nMultiplierArg);
};

static inline unsigned int Pool_GetTotal(PoolEntryListStrc* pEntries, unsigned int nMultiplier)
{
    unsigned int nTotal = 0;
    for (PoolEntryStrc* pEntry = pEntries->pData; pEntry != pEntries->pData + pEntries->nCount; ++pEntry)
        nTotal += (nMultiplier * pEntry->nSize + 15) & ~15u;
    return nTotal;
}

static inline unsigned int FloorLog2(unsigned int nValue)
{
    unsigned long nIndex;
    return nIndex & -(int)_BitScanReverse(&nIndex, nValue);
}

// 0x0000000140F6A260
void PoolStrc::sub_0000000140F6A260(unsigned int nMultiplierArg)
{
    if (nMultiplierArg == nMultiplier)
        return;

    sub_0000000140F6B620(this);
    nMultiplier = nMultiplierArg;
    if (pEntries)
    {
        nTotal = Pool_GetTotal(pEntries, nMultiplierArg);
        if (nTotal > 0x100000)
        {
            nMultiplier = 1u << FloorLog2(0x100000 / (nTotal / nMultiplierArg));
            nTotal = Pool_GetTotal(pEntries, nMultiplier);
        }
    }

    nStale = 0;
    for (PoolItemStrc* pItem : tItems)
    {
        if (pItem->nMultiplier != nMultiplier)
            ++nStale;
    }
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)tLock);
}
