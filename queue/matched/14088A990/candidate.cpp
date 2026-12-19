struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_14088A990(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Table_14084BAD0;
void sub_000000014088C750(Table_14084BAD0* pThis);   // 0x000000014088C750

struct Node_14088A990
{
    Node_14088A990* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x14088C750
};

struct Table_14088A990
{
    unsigned long long nBucketCount;        // 0x00
    Node_14088A990** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x000000014088A990
void sub_000000014088A990(Table_14088A990* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_14088A990* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_14088A990* pNext = pNode->pNext;
            sub_000000014088C750((Table_14084BAD0*)pNode->aValue);
            FreeMemory_14088A990(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_14088A990(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
