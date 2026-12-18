// 0x00000001401C0770  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Removes an item type from the rule's equipment categories (+0x58) or misc item categories
// (+0xC0), as the request says (the request of 0x1401BEFE0). Same hash sets as 0x1401C0920, with byte keys.
// Each is a hash set of ints (bucket count, buckets, size): MurmurHash3's 64-bit finalizer, chains walked by link.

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
    unsigned char nCode;                               // +0x08
};

struct LootFilterCodeSet
{
    unsigned long long nBucketCount;                   // +0x00
    LootFilterCodeNode** ppBuckets;                    // +0x08
    unsigned long long nSize;                          // +0x10

    __forceinline LootFilterCodeNode** BucketFor(const unsigned char& nCode)
    {
        unsigned long long nHash = LootFilterHash(nCode);
        nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(ppBuckets);
        return &ppBuckets[nHash & (nBucketCount - 1)];
    }

    void Erase(unsigned char nCode)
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

struct LootFilterRule
{
    char _unk0x00[0x58];
    LootFilterCodeSet tEquipmentCategories;            // +0x58
    char _unk0x70[0xC0 - 0x70];
    LootFilterCodeSet tMiscItemCategories;             // +0xC0
};

struct LootFilterCategoryRequest
{
    unsigned char nType;                               // +0x00
    char _unk0x01[0x08 - 0x01];
    bool bEquipment;                                   // +0x08
};

// 0x00000001401C0770
void sub_00000001401C0770_RemoveCategory(LootFilterRule* pRule, const LootFilterCategoryRequest* pRequest)
{
    LootFilterCodeSet& tSet = pRequest->bEquipment ? pRule->tEquipmentCategories : pRule->tMiscItemCategories;
    tSet.Erase(pRequest->nType);
}
