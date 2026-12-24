struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_141319680(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Record_13A7D40;
void sub_0000000141319000(Record_13A7D40** owner);   // 0x0000000141319000

struct Node_141319680
{
    Node_141319680* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x141319000
};

struct Table_141319680
{
    unsigned long long nBucketCount;        // 0x00
    Node_141319680** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141319680
void sub_0000000141319680(Table_141319680* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_141319680* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_141319680* pNext = pNode->pNext;
            sub_0000000141319000((Record_13A7D40**)pNode->aValue);
            FreeMemory_141319680(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141319680(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
