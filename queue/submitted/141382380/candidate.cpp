struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_141382380(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0

struct Node_141382380
{
    Node_141382380* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x14054B4E0
};

struct Table_141382380
{
    unsigned long long nBucketCount;        // 0x00
    Node_141382380** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141382380
void sub_0000000141382380(Table_141382380* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_141382380* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_141382380* pNext = pNode->pNext;
            sub_000000014054B4E0((Object_000000014054B4E0*)pNode->aValue);
            FreeMemory_141382380(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141382380(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
