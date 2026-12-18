// 0x00000001401C0840  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Removes an int from the hash set at +0x98 (bucket count, buckets, size): MurmurHash3's
// 64-bit finalizer of the sign-extended key, chains walked by link (the set of 0x1401C0920).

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

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

__forceinline unsigned long long LootFilterHash(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xFF51AFD7ED558CCD;
    nHash ^= nHash >> 33;
    nHash *= 0xC4CEB9FE1A85EC53;
    return nHash;
}

struct LootFilterCodeNode
{
    LootFilterCodeNode* pNext;                         // +0x00
    int nCode;                                         // +0x08
};

struct LootFilterCodeSet
{
    unsigned long long nBucketCount;                   // +0x00
    LootFilterCodeNode** ppBuckets;                    // +0x08
    unsigned long long nSize;                          // +0x10

    __forceinline LootFilterCodeNode** BucketFor(const int& nCode)
    {
        unsigned long long nHash = LootFilterHash(static_cast<long long>(nCode));
        nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(ppBuckets);
        return &ppBuckets[nHash & (nBucketCount - 1)];
    }

    void Erase(const int& nCode)
    {
        if (!ppBuckets)
        {
            return;
        }

        LootFilterCodeNode** ppLink = BucketFor(nCode);
        for (LootFilterCodeNode* pNode = *ppLink; pNode && nCode != pNode->nCode; pNode = pNode->pNext)
        {
            ppLink = &pNode->pNext;
        }

        LootFilterCodeNode* pNode = *ppLink;
        if (pNode)
        {
            LootFilterCodeNode* pNext = pNode->pNext;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pNode);
            *ppLink = pNext;
            --nSize;
        }
    }
};

struct LootFilterSetOwner
{
    char _unk0x00[0x98];
    LootFilterCodeSet tSet;                            // +0x98
};

// 0x00000001401C0840
void sub_00000001401C0840_Remove(LootFilterSetOwner* pOwner, int nKey)
{
    pOwner->tSet.Erase(nKey);
}
