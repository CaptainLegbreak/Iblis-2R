// Ported from D2R 93847 0x00000001419E6E30 by tools/port93847.py (pair: anchored order, medium). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x0000000140075BF0
// WARNING: a hand-written assert record (D2DetailedAssertSite / D2_Report*, a BC_ASSERT): the retail build compiles BC_ASSERT out entirely, so delete the whole check (0x140097090 matched that way).
// blz chained_hash_table::rehash for a map keyed by pointer (node: next, key pointer, value), hashed with the
// inlined murmur3 fmix64 of the pointer. Same template instance as the verified 0x14049B690 (MonsterUnique.cpp).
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
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0xUNPAIRED_0000000140075BF0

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

DamageAllocator* FOG_GetAllocator();   // 0x0000000140BB4BD0

struct BlzHashKeyObject;

struct BlzPointerHashNode
{
    BlzPointerHashNode* pNext;                          // +0x00
    const BlzHashKeyObject* pKey;                      // +0x08
    unsigned long long nUsage;                        // +0x10
};


struct BlzPointerHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    BlzPointerHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashKey(const BlzHashKeyObject* pKey)
{
    unsigned long long h = reinterpret_cast<unsigned long long>(pKey);
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

// 0x0000000141357D10
void sub_0000000141357D10_Rehash(BlzPointerHashTable* pMap, unsigned long long nRequested)
{
    if (nRequested > pMap->max_bucket_count())
    {
        if ([&nRequested, pMap](...) -> bool
        {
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
    BlzPointerHashNode** ppNewBuckets = static_cast<BlzPointerHashNode**>(pfAlloc(pAllocator, nBuckets * sizeof(BlzPointerHashNode*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            BlzPointerHashNode* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->pKey);
                BlzPointerHashNode** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                BlzPointerHashNode* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    BlzPointerHashNode** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = FOG_GetAllocator();
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
