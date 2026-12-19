struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1410F9710(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct TaggedSlot140405C70;
void sub_0000000140405C70(TaggedSlot140405C70* pSlot);   // 0x0000000140405C70

struct Node_1410F9710
{
    Node_1410F9710* pNext;                  // 0x00
    void* p08;                              // 0x08
    char aValue[1];                         // 0x10, destroyed by 0x140405C70
};

struct Table_1410F9710
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410F9710** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001410F9710
void sub_00000001410F9710(Table_1410F9710* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1410F9710* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1410F9710* pNext = pNode->pNext;
            sub_0000000140405C70((TaggedSlot140405C70*)pNode->aValue);
            FreeMemory_1410F9710(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1410F9710(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
