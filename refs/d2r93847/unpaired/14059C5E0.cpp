// 0x000000014059C5E0  D2Game\src\Ai\AiColossal.cpp
// D2R-only (Colossal AI). Adds nAmount to an Ancient's use counter, keyed by its monster class: the counters are a
// blz unordered_map<short, int> at +0x1A678 of the Colossal state (in the game), whose operator[] is inlined (buckets created on
// first use, murmur3 finalizer hash, node allocated through the Fog allocator, rehash at twice the buckets past
// the maximum load).
#include "D2Assert.h"

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct ColossalCountNode
{
    ColossalCountNode* pNext;                          // +0x00
    short nKey;                                        // +0x08
    int nValue;                                        // +0x0C
};

struct ColossalCountMap;
void sub_0000000140599FF0_Rehash(ColossalCountMap* pMap, unsigned long long nBuckets);   // 0x0000000140599FF0

struct ColossalCountMap
{
    unsigned long long nBucketCount;                   // +0x00
    ColossalCountNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    __forceinline int& operator[](short nKey)
    {
        if (!ppBuckets)
            sub_0000000140599FF0_Rehash(this, nBucketCount);

        unsigned long long nHash = static_cast<unsigned long long>(static_cast<long long>(nKey));
        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(ppBuckets);

        ColossalCountNode** ppBucket = &ppBuckets[(nBucketCount - 1) & nHash];
        ColossalCountNode** ppLink = ppBucket;
        for (ColossalCountNode* pNode = *ppBucket; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;

        ColossalCountNode* pNode = *ppLink;
        if (!pNode)
        {
            DamageAllocator* pAllocator = FOG_GetAllocator();
            void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
            pNode = static_cast<ColossalCountNode*>(pfAlloc(pAllocator, sizeof(ColossalCountNode), sizeof(ColossalCountNode)));
            pNode->pNext = *ppBucket;
            pNode->nKey = nKey;
            pNode->nValue = 0;
            *ppBucket = pNode;
            ++nSize;
            if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
                sub_0000000140599FF0_Rehash(this, nBucketCount * 2);
        }
        return pNode->nValue;
    }
};

struct ColossalState
{
    char _unk0x00000[0x1A678];
    ColossalCountMap tClassUses;                       // +0x1A678
};

struct ColossalUnit
{
    char _unk0x00[0x04];
    short nClassId;                                    // +0x04 (the low half of dwClassId)
};

// 0x000000014059C5E0
void sub_000000014059C5E0(ColossalState* pState, ColossalUnit* pUnit, int nAmount)
{
    if (nAmount > 0)
        pState->tClassUses[pUnit->nClassId] += nAmount;
}
