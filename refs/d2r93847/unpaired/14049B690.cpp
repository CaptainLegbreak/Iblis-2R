#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2UniqueModEntry;

struct D2UniqueModNode
{
    D2UniqueModNode* pNext;                          // +0x00
    const D2UniqueModEntry* pKey;                      // +0x08
    unsigned long long nUsage;                        // +0x10
};


struct D2UniqueModTable
{
    unsigned long long nBucketCount;                   // +0x00
    D2UniqueModNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashKey(const D2UniqueModEntry* pKey)
{
    unsigned long long h = reinterpret_cast<unsigned long long>(pKey);
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

// 0x000000014049B690
void sub_000000014049B690(D2UniqueModTable* pMap, unsigned long long nRequested)
{
    if (nRequested > pMap->max_bucket_count())
    {
        if ([&nRequested, pMap](...) -> bool
        {
#line 1021 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "requested", "Assertion Failed", "BC_ASSERT: requested <= max_bucket_count()" };
            const Size nMax = pMap->max_bucket_count();
            return D2_ReportSizeComparison(&site, &nRequested, &nMax);
        }())
            __debugbreak();
    }

    const float fSize = (float)pMap->nSize;
    unsigned long long nMinimum = (unsigned long long)(fSize / pMap->fMaxLoadFactor);
    if (fSize > (float)nMinimum * pMap->fMaxLoadFactor)
        ++nMinimum;
    if (nMinimum < nRequested)
        nMinimum = nRequested;

    unsigned long long nBuckets = 8;
    while (nBuckets < nMinimum)
        nBuckets += nBuckets;

    if (nBuckets == pMap->nBucketCount && pMap->ppBuckets)
        return;

    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    D2UniqueModNode** ppNewBuckets = static_cast<D2UniqueModNode**>(pfAlloc(pAllocator, nBuckets * sizeof(D2UniqueModNode*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            D2UniqueModNode* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->pKey);
                D2UniqueModNode** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                D2UniqueModNode* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    D2UniqueModNode** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = FOG_GetAllocator();
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
