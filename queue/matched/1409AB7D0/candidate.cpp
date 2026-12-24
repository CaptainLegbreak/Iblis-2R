// Ported from D2R 93847 0x00000001410CD400 by tools/port93847.py (pair: anchored order, medium). The 93847 comments below are kept.
// blz chained_hash_table::rehash for a map keyed by a 64-bit value (node: next, 64-bit key), hashed with
// the inlined murmur3 fmix64 of the key. Same template as the verified 0x14049B8A0;
// this instance calls the allocator through the vtable directly.
#include "D2Assert.h"

using Size = unsigned long long;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                          // +0x00
    unsigned long long nKey;                           // +0x08
};


struct BlzIntHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    BlzIntHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

// 0x00000001409AB7D0
void sub_00000001409AB7D0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested)
{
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

    BlzIntHashNode** ppNewBuckets = static_cast<BlzIntHashNode**>(sub_0000000140B3AC60()->Allocate(nBuckets * sizeof(BlzIntHashNode*), 16));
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
    sub_0000000140B3AC60()->Free(ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
