// blz chained hash set of unsigned bytes (structs as in the verified rehash 0x140097460).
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

struct ByteHashNode_97460
{
    ByteHashNode_97460* pNext;                          // +0x00
    unsigned char nKey;                                        // +0x08
    int nValue;                                        // +0x0C
};


struct ByteHashTable_97460
{
    unsigned long long nBucketCount;                   // +0x00
    ByteHashNode_97460** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

};

void sub_0000000140097460_Rehash(ByteHashTable_97460* pMap, unsigned long long nRequested);   // 0x0000000140097460

// Copy constructor of a blz hash set of bytes: same bucket count, load factor and size; each chain copied node by node.
// 0x00000001400979E0
ByteHashTable_97460* sub_00000001400979E0(ByteHashTable_97460* pThis, const ByteHashTable_97460* pOther)
{
    unsigned long long nBuckets = pOther->nBucketCount;
    pThis->nBucketCount = nBuckets;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_0000000140097460_Rehash(pThis, nBuckets);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            ByteHashNode_97460** ppBuckets = pThis->ppBuckets;
            for (ByteHashNode_97460* pNode = pOther->ppBuckets[i]; pNode; pNode = pNode->pNext)
            {
                DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
                void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
                ByteHashNode_97460* pCopy = static_cast<ByteHashNode_97460*>(pfAlloc(pAllocator, sizeof(ByteHashNode_97460), 16));
                pCopy->pNext = ppBuckets[i];
                pCopy->nKey = pNode->nKey;
                ppBuckets[i] = pCopy;
            }
        }
    }
    return pThis;
}
