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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StringHashNode_1412B8DF0
{
    StringHashNode_1412B8DF0* pNext;                          // +0x00
    const char* pKey;                                  // +0x08
    unsigned long long nKeyLength;                     // +0x10
};


struct StringHashTable_1412B8DF0
{
    unsigned long long nBucketCount;                   // +0x00
    StringHashNode_1412B8DF0** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

};

static __forceinline unsigned long long Mix(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline int ToUpper(int c)
{
    return (unsigned char)(c - 'a') <= 25 ? c - 0x20 : c;
}

// Case-insensitive hash of a key: each upper-cased character is folded in and mixed.
static __forceinline unsigned long long HashKey(const char* pKey, unsigned long long nLength)
{
    unsigned long long h = 0;
    for (const char* p = pKey; p != pKey + nLength; ++p)
        h = Mix((unsigned int)ToUpper(*p) ^ h);
    return h;
}

// 0x00000001412B8DF0
void sub_00000001412B8DF0(StringHashTable_1412B8DF0* pMap, unsigned long long nRequested)
{
    // Retail omits this template assertion.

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

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    StringHashNode_1412B8DF0** ppNewBuckets = static_cast<StringHashNode_1412B8DF0**>(pfAlloc(pAllocator, nBuckets * sizeof(StringHashNode_1412B8DF0*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            StringHashNode_1412B8DF0* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->pKey, pNode->nKeyLength);
                StringHashNode_1412B8DF0** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                StringHashNode_1412B8DF0* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    StringHashNode_1412B8DF0** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
