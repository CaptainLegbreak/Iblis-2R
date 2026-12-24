struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1407DAF60(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

struct Node_1407DAF60
{
    Node_1407DAF60* pNext;                  // 0x00
    char aPad08[0x18 - 8];
    char aValue[1];                   // 0x18, destroyed by 0x14005CC40
};

struct Table_1407DAF60
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407DAF60** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001407DAF60
void sub_00000001407DAF60(Table_1407DAF60* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1407DAF60* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1407DAF60* pNext = pNode->pNext;
            sub_000000014005CC40((Array_14005CC40*)pNode->aValue);
            FreeMemory_1407DAF60(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1407DAF60(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
