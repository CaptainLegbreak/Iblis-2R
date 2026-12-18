// blz chained_hash_table::rehash for a map keyed by a struct whose one hashed member is an unsigned int at +0x20,
// hashed as hash_combine(0, murmur3 fmix64(key)). Same template as the verified 0x14049B8A0.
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

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                          // +0x00
    unsigned long long nUnk08;                         // +0x08
    unsigned long long nUnk10;                         // +0x10
    unsigned long long nUnk18;                         // +0x18
    unsigned int nKey;                                 // +0x20
    int nValue;                                        // +0x0C
};


struct BlzIntHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    BlzIntHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashInt(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline unsigned long long HashKey(unsigned int nKey)
{
    unsigned long long nSeed = 0;
    nSeed ^= HashInt(nKey) + 0x9E3779B9 + (nSeed << 6) + (nSeed >> 2);
    return nSeed;
}

// 0x00000001417CA880
void sub_00000001417CA880_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested)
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
    BlzIntHashNode** ppNewBuckets = static_cast<BlzIntHashNode**>(pfAlloc(pAllocator, nBuckets * sizeof(BlzIntHashNode*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            BlzIntHashNode* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->nKey);
                BlzIntHashNode** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                BlzIntHashNode* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    BlzIntHashNode** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = FOG_GetAllocator();
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
