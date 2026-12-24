struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1408195F0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Table_1407DA990;
void sub_000000014081B350(Table_1407DA990* pThis);   // 0x000000014081B350

struct Node_1408195F0
{
    Node_1408195F0* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x14081B350
};

struct Table_1408195F0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1408195F0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001408195F0
void sub_00000001408195F0(Table_1408195F0* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1408195F0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1408195F0* pNext = pNode->pNext;
            sub_000000014081B350((Table_1407DA990*)pNode->aValue);
            FreeMemory_1408195F0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1408195F0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
