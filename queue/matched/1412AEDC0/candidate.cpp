// Ported by tools/clone_port.py from the verified 0x00000001407DA990 (sub_00000001407DA990): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1407DA990(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Owner_1412AD9A0;
void sub_00000001412AD9A0(Owner_1412AD9A0* pThis);   // 0x00000001412AD9A0

struct Node_1407DA990
{
    Node_1407DA990* pNext;                  // 0x00
    char aValue[1];                         // 0x08, destroyed by 0x1412AD9A0
};

struct Member_1412AEDC0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407DA990** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
struct Table_1407DA990;

// 0x00000001412AEDC0
void sub_00000001412AEDC0(Table_1407DA990* pThisArg)
{
    Member_1412AEDC0* pThis = (Member_1412AEDC0*)pThisArg;
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1407DA990* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1407DA990* pNext = pNode->pNext;
            sub_00000001412AD9A0((Owner_1412AD9A0*)pNode->aValue);
            FreeMemory_1407DA990(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1407DA990(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
