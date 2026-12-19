struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_14016E2B0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct Node_14016E2B0
{
    Node_14016E2B0* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x140085E30
};

struct Table_14016E2B0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14016E2B0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x000000014016E2B0
void sub_000000014016E2B0(Table_14016E2B0* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_14016E2B0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_14016E2B0* pNext = pNode->pNext;
            Member_140079D20((D2BucketTable*)pNode->aValue);
            FreeMemory_14016E2B0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_14016E2B0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
