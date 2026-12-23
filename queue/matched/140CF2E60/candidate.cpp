// Ported by tools/clone_port.py from the verified 0x000000014006BA70 (sub_14006BA70): the same code once relocations are masked.
// Chained hash table rehash for a map with an out-of-line byte key; copied from verified rehash 0x140D647B0.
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

struct BlzHashNode
{
    BlzHashNode* pNext;                              // +0x00
    const void* pKey;                                // +0x08
    unsigned long long nKeyLength;                   // +0x10
};

struct BlzHashTable
{
    unsigned long long nBucketCount;                 // +0x00
    BlzHashNode** ppBuckets;                         // +0x08
    unsigned long long nSize;                        // +0x10
    float fMaxLoadFactor;                            // +0x18
};

unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nKeyLength);   // 0x0000000140064860

extern char g_0000000141EAB058[];   // 0x0000000141EAB058
// iblis: differs the rehash template takes the table struct base, not the verified scalar global

// Rehashes the global map at 0x141EAB058.
// 0x0000000140CF2E60
void sub_0000000140CF2E60(BlzHashTable* pUnused, unsigned long long nRequested)
{
    BlzHashTable* pMap = reinterpret_cast<BlzHashTable*>(g_0000000141EAB058);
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

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    BlzHashNode** ppNewBuckets = static_cast<BlzHashNode**>(pfAlloc(pAllocator, nBuckets * sizeof(BlzHashNode*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            BlzHashNode* pNode = pMap->ppBuckets[i];
            if (pNode)
            {
                const unsigned long long nMask = nBuckets - 1;
                while (pNode)
                {
                    const unsigned long long nHash = sub_0000000140064860(pNode->pKey, pNode->nKeyLength);
                    BlzHashNode* pNext = pNode->pNext;
                    const unsigned long long nIndex = nHash & nMask;
                    pNode->pNext = ppNewBuckets[nIndex];
                    ppNewBuckets[nIndex] = pNode;
                    pNode = pNext;
                }
            }
        }
    }

    BlzHashNode** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
