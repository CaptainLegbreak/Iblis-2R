// 0x00000001401C09F0  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Removes an int from the hash set at +0x38 (bucket count, buckets, size): the key is
// hashed with MurmurHash3's 64-bit finalizer, the bucket's chain is walked by link, and the node is freed. The
// find asserts the buckets (chained_hash_table.h 1120) after the erase already returned on none: the folded assert
// is what lets MSVC schedule the finalizer as the original does.
#include "D2Assert.h"

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct LootFilterIntNode
{
    LootFilterIntNode* pNext;                          // +0x00
    int nKey;                                          // +0x08
};

struct LootFilterIntSetOwner
{
    char _unk0x00[0x38];
    unsigned long long nBucketCount;                   // +0x38
    LootFilterIntNode** ppBuckets;                     // +0x40
    unsigned long long nSize;                          // +0x48
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

__forceinline unsigned long long LootFilterHash(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xFF51AFD7ED558CCD;
    nHash ^= nHash >> 33;
    nHash *= 0xC4CEB9FE1A85EC53;
    return nHash;
}

// 0x00000001401C09F0
void sub_00000001401C09F0_Remove(LootFilterIntSetOwner* pOwner, int nKey)
{
    if (!pOwner->ppBuckets)
    {
        return;
    }

    unsigned long long nHash = LootFilterHash(nKey);
    nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
    D2_ASSERT(pOwner->ppBuckets);
    LootFilterIntNode** ppBucket = &pOwner->ppBuckets[nHash & (pOwner->nBucketCount - 1)];
    LootFilterIntNode* pLink = reinterpret_cast<LootFilterIntNode*>(ppBucket);
    for (LootFilterIntNode* pNode = pLink->pNext; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
    {
        pLink = pNode;
    }

    LootFilterIntNode* pNode = pLink->pNext;
    if (pNode)
    {
        LootFilterIntNode* pNext = pNode->pNext;
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pNode);
        pLink->pNext = pNext;
        --pOwner->nSize;
    }
}
