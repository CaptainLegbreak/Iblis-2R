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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_14133F6A0;
void sub_000000014133F6A0(Object_14133F6A0* pThis);   // 0x000000014133F6A0

class RefCount_1414E3580
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Node_1414E3580
{
    Node_1414E3580* pNext;                  // 0x00
    char aKey[0x80];                        // 0x08, destroyed by 0x14133F6A0
    void* pObject;                          // 0x88
    RefCount_1414E3580* pRefCount;          // 0x90
};

struct Table_1414E3580
{
    unsigned long long nBuckets;            // 0x00
    Node_1414E3580** ppBuckets;             // 0x08
};

// Frees every node of the chained hash table (dropping each node's shared reference and destroying its key), then
// the bucket array.
// 0x00000001414E3580
void sub_00000001414E3580(Table_1414E3580* pThis)
{
    Node_1414E3580** ppBuckets = pThis->ppBuckets;
    if (!ppBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
    {
        Node_1414E3580* pNode = ppBuckets[i];
        while (pNode)
        {
            Node_1414E3580* pNext = pNode->pNext;
            RefCount_1414E3580* pRefCount = pNode->pRefCount;
            if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
            {
                pRefCount->Destroy();
                if (_InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
                    pRefCount->DeleteThis();
            }
            sub_000000014133F6A0((Object_14133F6A0*)pNode->aKey);
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
            ppBuckets = pThis->ppBuckets;
        }
    }
    sub_0000000140BB4BD0()->Free(ppBuckets);
    pThis->ppBuckets = nullptr;
}
