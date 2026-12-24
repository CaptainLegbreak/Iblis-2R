struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_1413190D0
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
struct Shared_1413190D0
{
    void* pObject;          // 0x00
    RefCount_1413190D0* pRefCount;  // 0x08

    ~Shared_1413190D0()
    {
        if (pRefCount)
        {
            pRefCount->Release();
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1413190D0
{
    Node_1413190D0* pNext;   // 0x00
    Shared_1413190D0 tShared08;   // 0x08
};

// A chained hash table: its bucket count and bucket array.
struct Map_1413190D0
{
    unsigned long long nBuckets;   // 0x00
    Node_1413190D0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001413190D0
void sub_00000001413190D0(char* pThis, void* p2, void* p3, void* p4)
{
    auto* pMap = reinterpret_cast<Map_1413190D0*>(pThis);
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1413190D0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1413190D0* pNext = pNode->pNext;
                pNode->~Node_1413190D0();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
