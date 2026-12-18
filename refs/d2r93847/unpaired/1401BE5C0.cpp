// 0x00000001401BE5C0  blz hash set insert (loot filter, D2R-only)
// D2R-only (loot filter): a blz::unordered_set<int>'s insert: creates the buckets on first use
// (0x1400EA6E0), finds the key's bucket (MurmurHash3's finalizer, chained_hash_table.h line 1120 asserts the buckets)
// and returns the existing node, or links a new one at the chain's end, counts it, re-finds its bucket when the
// table grew (0x1401C1770), and returns it as inserted.
#include "D2Assert.h"

struct D2HashTableStrc
{
    unsigned long long nBucketCount;                   // +0x00
    void* pBuckets;                                    // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};

void sub_00000001400EA6E0(D2HashTableStrc* pTable, unsigned long long nBucketCount);   // 0x00000001400EA6E0
bool sub_00000001401C1770(D2HashTableStrc* pTable);   // 0x00000001401C1770

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // +0x08
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

__forceinline unsigned long long LootFilterHash(unsigned long long nHash)
{
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCD;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53;
    return nHash;
}

struct LootFilterIntNode
{
    LootFilterIntNode* pNext;                       // +0x00
    int nKey;                                        // +0x08
};

struct LootFilterOtherIntSetIterator
{
    LootFilterIntNode* pNode;                       // +0x00
    LootFilterIntNode** ppBucket;                   // +0x08
    LootFilterIntNode** ppEnd;                      // +0x10

    LootFilterOtherIntSetIterator(LootFilterIntNode* pNewNode, LootFilterIntNode** ppNewBucket, LootFilterIntNode** ppNewEnd)
        : pNode(pNewNode), ppBucket(ppNewBucket), ppEnd(ppNewEnd)
    {
    }
};

struct LootFilterOtherIntSetInsertResult
{
    LootFilterOtherIntSetIterator tWhere;                // +0x00
    bool bInserted;                                  // +0x18

    LootFilterOtherIntSetInsertResult(const LootFilterOtherIntSetIterator& tNewWhere, bool bNewInserted)
        : tWhere(tNewWhere), bInserted(bNewInserted)
    {
    }
};

struct LootFilterOtherIntSet : D2HashTableStrc
{
    LootFilterIntNode** Buckets()
    {
        return static_cast<LootFilterIntNode**>(pBuckets);
    }

    __forceinline LootFilterIntNode** BucketFor(const int& nKey)
    {
        unsigned long long nHash = LootFilterHash(nKey);
        nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(pBuckets);
        return &Buckets()[nHash & (nBucketCount - 1)];
    }

    LootFilterOtherIntSetInsertResult Insert(const int& nKey);
};

// 0x00000001401BE5C0
LootFilterOtherIntSetInsertResult LootFilterOtherIntSet::Insert(const int& nKey)
{
    if (!pBuckets)
    {
        sub_00000001400EA6E0(this, nBucketCount);
    }

    LootFilterIntNode** ppBucket = BucketFor(nKey);
    LootFilterIntNode* pLink = reinterpret_cast<LootFilterIntNode*>(ppBucket);
    for (LootFilterIntNode* pNode = pLink->pNext; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
    {
        pLink = pNode;
    }

    if (LootFilterIntNode* pFound = pLink->pNext)
    {
        return LootFilterOtherIntSetInsertResult(LootFilterOtherIntSetIterator(pFound, ppBucket, Buckets() + nBucketCount), false);
    }

    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    LootFilterIntNode* pNode = static_cast<LootFilterIntNode*>(pfAlloc(pAllocator, sizeof(LootFilterIntNode), 0x10));
    pNode->pNext = nullptr;
    pNode->nKey = nKey;
    pLink->pNext = pNode;
    ++nSize;
    if (sub_00000001401C1770(this))
    {
        ppBucket = BucketFor(nKey);
    }

    return LootFilterOtherIntSetInsertResult(LootFilterOtherIntSetIterator(pNode, ppBucket, Buckets() + nBucketCount), true);
}
