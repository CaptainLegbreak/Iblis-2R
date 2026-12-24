struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1407D1820(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Array_0000000140077270;
void sub_0000000140077270(Array_0000000140077270* pArray);   // 0x0000000140077270

struct Node_1407D1820
{
    Node_1407D1820* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x140077270
};

struct Table_1407D1820
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407D1820** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001407D1820
void sub_00000001407D1820(Table_1407D1820* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1407D1820* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1407D1820* pNext = pNode->pNext;
            sub_0000000140077270((Array_0000000140077270*)pNode->aValue);
            FreeMemory_1407D1820(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1407D1820(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
