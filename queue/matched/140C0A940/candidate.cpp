struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_140C0A940(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

struct Node_140C0A940
{
    Node_140C0A940* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x14005CC30
};

struct Table_140C0A940
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C0A940** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000140C0A940
void sub_0000000140C0A940(Table_140C0A940* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_140C0A940* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_140C0A940* pNext = pNode->pNext;
            sub_000000014005CC30((Array_14005CC30*)pNode->aValue);
            FreeMemory_140C0A940(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_140C0A940(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
