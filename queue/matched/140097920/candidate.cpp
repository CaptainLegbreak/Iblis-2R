// Chained hash set with 32-bit keys.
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

struct HashNode_140097280
{
    HashNode_140097280* pNext;                          // +0x00
    unsigned int nKey;                                        // +0x08
};


struct UIntHashTable_14008B260
{
    unsigned long long nBuckets;                   // +0x00
    HashNode_140097280** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

};

// The verified registry uses this rehash name for the specialization at 0x140097280.
void sub_0000000140086D30(UIntHashTable_14008B260* pMap, unsigned long long nRequested);   // 0x0000000140097280

// Copy constructor of a blz hash set of 32-bit keys: same bucket count, load factor and size; each chain copied node by node.
// 0x0000000140097920
UIntHashTable_14008B260* sub_0000000140097920(UIntHashTable_14008B260* pThis, const UIntHashTable_14008B260* pOther)
{
    unsigned long long nBuckets = pOther->nBuckets;
    pThis->nBuckets = nBuckets;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_0000000140086D30(pThis, nBuckets);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            HashNode_140097280** ppBuckets = pThis->ppBuckets;
            for (HashNode_140097280* pNode = pOther->ppBuckets[i]; pNode; pNode = pNode->pNext)
            {
                DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
                void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
                HashNode_140097280* pCopy = static_cast<HashNode_140097280*>(pfAlloc(pAllocator, sizeof(HashNode_140097280), 16));
                pCopy->pNext = ppBuckets[i];
                pCopy->nKey = pNode->nKey;
                ppBuckets[i] = pCopy;
            }
        }
    }
    return pThis;
}
