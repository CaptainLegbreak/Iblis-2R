// 0x00000001401BE760  blz hash set insert (loot filter, D2R-only)
// D2R-only (loot filter): a blz::unordered_set<unsigned char>'s insert: creates the buckets on first use
// (0x1400EA900), finds the key's bucket (MurmurHash3's finalizer, chained_hash_table.h line 1120 asserts the buckets)
// and returns the existing node, or links a new one at the chain's end, counts it, re-finds its bucket when the
// table grew (0x1401C17F0), and returns it as inserted.
#include "D2Assert.h"

struct D2HashTableStrc
{
    unsigned long long nBucketCount;                   // +0x00
    void* pBuckets;                                    // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};

void sub_00000001400EA900(D2HashTableStrc* pTable, unsigned long long nBucketCount);   // 0x00000001400EA900
bool sub_00000001401C17F0(D2HashTableStrc* pTable);   // 0x00000001401C17F0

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
    nHash ^= nHash >> 33;
    nHash *= 0xFF51AFD7ED558CCD;
    nHash ^= nHash >> 33;
    nHash *= 0xC4CEB9FE1A85EC53;
    return nHash;
}

struct LootFilterByteNode
{
    LootFilterByteNode* pNext;                       // +0x00
    unsigned char nKey;                              // +0x08
};

struct LootFilterByteSetIterator
{
    LootFilterByteNode* pNode;                       // +0x00
    LootFilterByteNode** ppBucket;                   // +0x08
    LootFilterByteNode** ppEnd;                      // +0x10

    LootFilterByteSetIterator(LootFilterByteNode* pNewNode, LootFilterByteNode** ppNewBucket, LootFilterByteNode** ppNewEnd)
        : pNode(pNewNode), ppBucket(ppNewBucket), ppEnd(ppNewEnd)
    {
    }
};

struct LootFilterByteSetInsertResult
{
    LootFilterByteSetIterator tWhere;                // +0x00
    bool bInserted;                                  // +0x18

    LootFilterByteSetInsertResult(const LootFilterByteSetIterator& tNewWhere, bool bNewInserted)
        : tWhere(tNewWhere), bInserted(bNewInserted)
    {
    }
};

struct LootFilterByteSet : D2HashTableStrc
{
    LootFilterByteNode** Buckets()
    {
        return static_cast<LootFilterByteNode**>(pBuckets);
    }

    __forceinline LootFilterByteNode** BucketFor(const unsigned char& nKey)
    {
        unsigned long long nHash = LootFilterHash(nKey);
        nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(pBuckets);
        return &Buckets()[nHash & (nBucketCount - 1)];
    }

    LootFilterByteSetInsertResult Insert(const unsigned char& nKey);
};

// 0x00000001401BE760
LootFilterByteSetInsertResult LootFilterByteSet::Insert(const unsigned char& nKey)
{
    if (!pBuckets)
    {
        sub_00000001400EA900(this, nBucketCount);
    }

    LootFilterByteNode** ppBucket = BucketFor(nKey);
    LootFilterByteNode* pLink = reinterpret_cast<LootFilterByteNode*>(ppBucket);
    for (LootFilterByteNode* pNode = pLink->pNext; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
    {
        pLink = pNode;
    }

    if (LootFilterByteNode* pFound = pLink->pNext)
    {
        return LootFilterByteSetInsertResult(LootFilterByteSetIterator(pFound, ppBucket, Buckets() + nBucketCount), false);
    }

    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    LootFilterByteNode* pNode = static_cast<LootFilterByteNode*>(pfAlloc(pAllocator, sizeof(LootFilterByteNode), 0x10));
    pNode->pNext = nullptr;
    pNode->nKey = nKey;
    pLink->pNext = pNode;
    ++nSize;
    if (sub_00000001401C17F0(this))
    {
        ppBucket = BucketFor(nKey);
    }

    return LootFilterByteSetInsertResult(LootFilterByteSetIterator(pNode, ppBucket, Buckets() + nBucketCount), true);
}
