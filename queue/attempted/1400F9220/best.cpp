// Grows a hash table's bucket array to fit its load factor and rehashes every node into the new buckets.
struct Allocator_1400F9220;
typedef void* (*AllocFn_1400F9220)(Allocator_1400F9220* pThis, unsigned long long nSize, unsigned long long nAlign);
typedef void (*FreeFn_1400F9220)(Allocator_1400F9220* pThis, void* pMemory);
struct AllocatorVtbl_1400F9220
{
    void* pfnSlot0;
    AllocFn_1400F9220 pfnAlloc;   // 0x08
    void* pfnSlot2;
    void* pfnSlot3;
    FreeFn_1400F9220 pfnFree;     // 0x20
};
struct Allocator_1400F9220
{
    AllocatorVtbl_1400F9220* pVtbl;
};

Allocator_1400F9220* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct HashNode_1400F9220
{
    HashNode_1400F9220* pNext;   // 0x00
    unsigned long long nKey;     // 0x08
};

struct HashTable_1400F9220
{
    unsigned long long nBuckets;      // 0x00
    HashNode_1400F9220** ppBuckets;   // 0x08
    unsigned long long nSize;         // 0x10
    float fMaxLoadFactor;             // 0x18
};

static inline unsigned long long Hash_1400F9220(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

// 0x00000001400F9220
void sub_00000001400F9220(HashTable_1400F9220* pThis, unsigned long long nMinBuckets)
{
    float fSize = static_cast<float>(pThis->nSize);
    unsigned long long nNeeded = static_cast<unsigned long long>(fSize / pThis->fMaxLoadFactor);
    if (fSize > static_cast<float>(nNeeded) * pThis->fMaxLoadFactor)
        ++nNeeded;
    if (nNeeded < nMinBuckets)
        nNeeded = nMinBuckets;

    unsigned long long nBuckets = 8;
    while (nBuckets < nNeeded)
        nBuckets *= 2;

    if (nBuckets == pThis->nBuckets && pThis->ppBuckets)
        return;

    Allocator_1400F9220* pAllocator = sub_0000000140BB4BD0();
    AllocFn_1400F9220 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    HashNode_1400F9220** ppNew = static_cast<HashNode_1400F9220**>(pfnAlloc(pAllocator, nBuckets * sizeof(HashNode_1400F9220*), 0x10));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNew[i] = nullptr;

    HashNode_1400F9220** ppOld = pThis->ppBuckets;
    HashNode_1400F9220** ppBuckets = ppOld;
    if (ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            ppOld = ppBuckets;
            HashNode_1400F9220* pNode = ppBuckets[i];
            if (!pNode)
                continue;
            do
            {
                unsigned long long nSlot = Hash_1400F9220(pNode->nKey) & (nBuckets - 1);
                HashNode_1400F9220* pNext = pNode->pNext;
                pNode->pNext = ppNew[nSlot];
                ppNew[nSlot] = pNode;
                pNode = pNext;
            } while (pNode);
            ppBuckets = pThis->ppBuckets;
            ppOld = ppBuckets;
        }
    }

    Allocator_1400F9220* pFreeAllocator = sub_0000000140BB4BD0();
    pFreeAllocator->pVtbl->pfnFree(pFreeAllocator, ppOld);
    pThis->ppBuckets = ppNew;
    pThis->nBuckets = nBuckets;
}
