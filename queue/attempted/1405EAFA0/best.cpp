// Ported from D2R 93847 0x000000014079EAD0 by tools/port93847.py (pair: anchored order, medium). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x0000000140075BF0, 0x000000014049B8A0
// INLINE? 0x000000014049B8A0 has no pair here, and 93847 verified it: refs/d2r93847/inline/14049B8A0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// WARNING: a hand-written assert record (D2DetailedAssertSite / D2_Report*, a BC_ASSERT): the retail build compiles BC_ASSERT out entirely, so delete the whole check (0x140097090 matched that way).
// 0x00000001405EAFA0
// blz chained_hash_table::rehash for a set keyed by string (node: next, key
// pointer, key length), hashed with the 128-bit murmur 0x14122C750 (first half). Same template as 0x140854110 and the verified
// 0xUNPAIRED_000000014049B8A0 (MONSTERUNIQUE_RehashModifierWeights): assert requested <= max_bucket_count() (line 1021), minimum
// bucket count from size and load factor, power of two from 8, new zeroed buckets, nodes moved, old block freed.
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

struct LootFilterHashNode
{
    LootFilterHashNode* pNext;                         // +0x00
    const char* pKey;                                  // +0x08
    unsigned long long nKeyLength;                     // +0x10
};

struct D2Hash128Strc
{
    unsigned long long nHash[2];
};

void sub_0000000140064860(D2Hash128Strc* pHash, const void* pData, unsigned long long nLength, unsigned int nSeed);   // 0x0000000140064860


struct LootFilterHashSet
{
    unsigned long long nBucketCount;                   // +0x00
    LootFilterHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashKey(const char* pKey, unsigned long long nLength)
{
    D2Hash128Strc tHash;
    sub_0000000140064860(&tHash, pKey, nLength, 0);
    return tHash.nHash[0];
}

// 0x00000001405EAFA0
void sub_00000001405EAFA0_Rehash(LootFilterHashSet* pMap, unsigned long long nRequested)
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
    LootFilterHashNode** ppNewBuckets = static_cast<LootFilterHashNode**>(pfAlloc(pAllocator, nBuckets * sizeof(LootFilterHashNode*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            LootFilterHashNode* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->pKey, pNode->nKeyLength);
                LootFilterHashNode** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                LootFilterHashNode* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    LootFilterHashNode** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = FOG_GetAllocator();
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
