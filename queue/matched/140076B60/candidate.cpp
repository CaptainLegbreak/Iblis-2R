struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_140076B60(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Value_140076B60;
struct Value_140076B60
{
    ~Value_140076B60();   // 0x0000000140077490
};

struct Node_140076B60
{
    Node_140076B60* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x140077490
};

struct Table_140076B60
{
    unsigned long long nBucketCount;        // 0x00
    Node_140076B60** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000140076B60
void sub_0000000140076B60(Table_140076B60* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_140076B60* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_140076B60* pNext = pNode->pNext;
            ((Value_140076B60*)pNode->aValue)->~Value_140076B60();
            FreeMemory_140076B60(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_140076B60(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
