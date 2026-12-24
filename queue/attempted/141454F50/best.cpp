extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1412B8BE0;
void sub_00000001412B8BE0(Object_1412B8BE0* pThis);   // 0x00000001412B8BE0

class RefCount_141454F50
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Node_141454F50
{
    Node_141454F50* pNext;                  // 0x00
    char aKey[0x80];                        // 0x08, destroyed by 0x1412B8BE0
    void* pObject;                          // 0x88
    RefCount_141454F50* pRefCount;          // 0x90
};

struct Table_141454F50
{
    unsigned long long nBuckets;            // 0x00
    Node_141454F50** ppBuckets;             // 0x08
};

// Frees every node of the chained hash table (dropping each node's shared reference and destroying its key), then
// the bucket array.
// 0x0000000141454F50
void sub_0000000141454F50(Table_141454F50* pThis)
{
    Node_141454F50** ppBuckets = pThis->ppBuckets;
    if (!ppBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
    {
        Node_141454F50* pNode = ppBuckets[i];
        while (pNode)
        {
            Node_141454F50* pNext = pNode->pNext;
            RefCount_141454F50* pRefCount = pNode->pRefCount;
            if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
            {
                pRefCount->Destroy();
                if (_InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
                    pRefCount->DeleteThis();
            }
            sub_00000001412B8BE0((Object_1412B8BE0*)pNode->aKey);
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
            ppBuckets = pThis->ppBuckets;
        }
    }
    sub_0000000140B3AC60()->Free(ppBuckets);
    pThis->ppBuckets = nullptr;
}
