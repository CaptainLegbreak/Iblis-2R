struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct UIntHashTable_14008B260;
void sub_0000000140086D30(UIntHashTable_14008B260* pMap, unsigned long long nRequested);   // 0x0000000140097280

// The allocator's Alloc slot, read before the call.
typedef void* (*AllocFn_140708D20)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);

// A node of this map: the key and a 16-byte value.
struct Node_140708D20
{
    Node_140708D20* pNext;          // 0x00
    unsigned int nKey;              // 0x08
    unsigned long long nValue10;    // 0x10
    unsigned long long nValue18;    // 0x18
};

// A blz hash map keyed by an unsigned int.
struct Map_140708D20
{
    unsigned long long nBucketCount;    // 0x00
    Node_140708D20** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

// Copy-constructs the map from pOther: the same bucket count, size and load factor, then a copy of every node,
// each pushed on the front of its bucket's chain.
// 0x0000000140708D20
Map_140708D20* sub_0000000140708D20(Map_140708D20* pThis, const Map_140708D20* pOther)
{
    const unsigned long long nBucketCount = pOther->nBucketCount;
    pThis->nBucketCount = nBucketCount;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_0000000140086D30(reinterpret_cast<UIntHashTable_14008B260*>(pThis), nBucketCount);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_140708D20** ppBuckets = pThis->ppBuckets;
            for (const Node_140708D20* pNode = pOther->ppBuckets[i]; pNode; pNode = pNode->pNext)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                AllocFn_140708D20 pfnAlloc = reinterpret_cast<AllocFn_140708D20>((*reinterpret_cast<void***>(pAllocator))[1]);
                Node_140708D20* pCopy = static_cast<Node_140708D20*>(pfnAlloc(pAllocator, 0x20, 0x10));
                pCopy->pNext = ppBuckets[i];
                pCopy->nKey = pNode->nKey;
                pCopy->nValue10 = pNode->nValue10;
                pCopy->nValue18 = pNode->nValue18;
                ppBuckets[i] = pCopy;
            }
        }
    }
    return pThis;
}
