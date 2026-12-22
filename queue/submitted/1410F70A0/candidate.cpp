// 0x00000001410F70A0: blz chained_hash_table::rehash for a set keyed by three ints (boost hash_combine of fmix64
// per int): minimum bucket count from size and load factor, power of two from 8, zeroed buckets, nodes moved,
// old block freed (BC_ASSERT on max_bucket_count compiled out in retail).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs this unit declares it on its own view of the same types

struct Node_1410F70A0
{
    Node_1410F70A0* pNext;                  // 0x00
    char pad08[0x18];
    unsigned int nKey[3];                   // 0x20
};

struct Set_1410F70A0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410F70A0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

static __forceinline unsigned long long Mix(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

static __forceinline void Combine(unsigned long long& nSeed, unsigned long long nValue)
{
    // non-original: the two shifts as named values, which gives the original's register for each
    unsigned long long nLow = nSeed >> 2;
    unsigned long long nHigh = nSeed << 6;
    nSeed ^= nValue + 0x9E3779B9 + nHigh + nLow;
}

static __forceinline unsigned long long HashKey(const unsigned int* pKey)
{
    unsigned long long nSeed = 0;
    Combine(nSeed, Mix(pKey[0]));
    Combine(nSeed, Mix(pKey[1]));
    Combine(nSeed, Mix(pKey[2]));
    return nSeed;
}

// 0x00000001410F70A0
void sub_00000001410F70A0(Set_1410F70A0* pMap, unsigned long long nRequested)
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
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_1410F70A0** ppNewBuckets = static_cast<Node_1410F70A0**>(pfAlloc(pAllocator, nBuckets * sizeof(Node_1410F70A0*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;
    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_1410F70A0* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->nKey);
                Node_1410F70A0** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_1410F70A0* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                // non-original: compiler barrier, keeps the original order of the statements around it
                _ReadWriteBarrier();
                pNode = pNext;
            }
        }
    }
    Node_1410F70A0** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = sub_0000000140BB4BD0();
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
