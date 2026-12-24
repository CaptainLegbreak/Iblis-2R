struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_141075370(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

struct Node_141075370
{
    Node_141075370* pNext;                  // 0x00
    void* p08;                              // 0x08
    char aValue[1];                         // 0x10, destroyed by 0x14007E4D0
};

struct Table_141075370
{
    unsigned long long nBucketCount;        // 0x00
    Node_141075370** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141075370
void sub_0000000141075370(Table_141075370* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_141075370* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_141075370* pNext = pNode->pNext;
            sub_000000014007E4D0((TaggedSlot14007E4D0*)pNode->aValue);
            FreeMemory_141075370(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141075370(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
