// blz chained_hash_table::rehash for a map keyed by a signed int (node: next, int key, int value), hashed with
// the inlined murmur3 fmix64 of the sign-extended key. Same template instance as the verified 0x14049B8A0.

using Size = unsigned long long;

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

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                          // +0x00
    int nKey;                                        // +0x08
    int nValue;                                        // +0x0C
};


struct BlzIntHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    BlzIntHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

extern char g_00000001419EB7E8[];   // 0x00000001419EB7E8

void sub_000000014018B4D0(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x000000014018B4D0

// Adds nKey to the global int set at 0x1419EB7E8 (a node with no value) unless it is already there, growing the
// buckets when the load factor goes over the maximum.
// 0x000000014018A740
void sub_000000014018A740(int nKey)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>(g_00000001419EB7E8);
    if (!pMap->ppBuckets)
        sub_000000014018B4D0( nullptr, pMap->nBucketCount);
    BlzIntHashNode** ppLink = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBucketCount - 1)];
    for (BlzIntHashNode* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = *ppLink)
        ppLink = &pNode->pNext;
    if (*ppLink)
        return;
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    BlzIntHashNode* pNew = static_cast<BlzIntHashNode*>(pfAlloc(pAllocator, 0x10, 0x10));
    pNew->pNext = nullptr;
    pNew->nKey = nKey;
    *ppLink = pNew;
    ++pMap->nSize;
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
        sub_000000014018B4D0( nullptr, pMap->nBucketCount * 2);
}
