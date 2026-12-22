// Chained hash map keyed by a 64-bit value: returns the 16-byte value for a key, inserting a zeroed one when the key
// is new (allocating the buckets on first use and doubling them when the load factor is passed).
struct U64HashNode_14134A150;
struct U64HashTable_14134A150
{
    unsigned long long nBucketCount;                // +0x00
    U64HashNode_14134A150** ppBuckets;              // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_000000014134A150(U64HashTable_14134A150* pMap, unsigned long long nRequested);   // 0x000000014134A150

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct VTable_141349500 { void* unused; void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long); };

struct Value_141349500
{
    unsigned long long a;
    unsigned long long b;
};

struct U64HashNode_14134A150
{
    U64HashNode_14134A150* pNext;                   // +0x00
    unsigned long long nKey;                        // +0x08
    Value_141349500 tValue;                         // +0x10
};

static __forceinline unsigned long long HashKey_141349500(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static inline U64HashNode_14134A150** FindLink_141349500(U64HashNode_14134A150** ppLink, unsigned long long nKey)
{
    U64HashNode_14134A150* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

// 0x0000000141349500
Value_141349500* sub_0000000141349500(U64HashTable_14134A150* pMap, const unsigned long long* pKey)
{
    if (!pMap->ppBuckets)
        sub_000000014134A150(pMap, pMap->nBucketCount);
    U64HashNode_14134A150** ppBucket = &pMap->ppBuckets[HashKey_141349500(*pKey) & (pMap->nBucketCount - 1)];
    U64HashNode_14134A150** ppLink = FindLink_141349500(ppBucket, *pKey);
    if (!*ppLink)
    {
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<VTable_141349500**>(pAllocator))->Allocate;
    U64HashNode_14134A150* pNode = static_cast<U64HashNode_14134A150*>(pfnAllocate(pAllocator, 0x20, 0x10));
    pNode->pNext = *ppBucket;
    pNode->nKey = *pKey;
    pNode->tValue.a = 0;
    pNode->tValue.b = 0;
    *ppBucket = pNode;
    ++pMap->nSize;
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
        sub_000000014134A150(pMap, pMap->nBucketCount * 2);
    return &pNode->tValue;
    }
    return &(*ppLink)->tValue;
}
