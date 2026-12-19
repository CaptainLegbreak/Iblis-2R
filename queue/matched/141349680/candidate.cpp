struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_141349680
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    // Drops a strong reference: the last one destroys the object, then drops the weak reference it held.
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            {
                DeleteThis();
            }
        }
    }
};

// A shared pointer: the object and its control block.
struct Shared_141349680
{
    void* pObject;          // 0x00
    RefCount_141349680* pRefCount;  // 0x08

    ~Shared_141349680()
    {
        if (pRefCount)
        {
            pRefCount->Release();
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_141349680
{
    Node_141349680* pNext;   // 0x00
    char aPad08[0x8];
    Shared_141349680 tShared10;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_141349680
{
    unsigned long long nBuckets;   // 0x00
    Node_141349680** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000141349680
void sub_0000000141349680(Map_141349680* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_141349680* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_141349680* pNext = pNode->pNext;
                pNode->~Node_141349680();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
