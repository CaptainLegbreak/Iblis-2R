struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_140C3B520(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Object_140C3B5D0;
void sub_0000000140C3B5D0(void* pContext, Object_140C3B5D0* pObject);   // 0x0000000140C3B5D0

struct Node_140C3B520
{
    Node_140C3B520* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    Object_140C3B5D0* pValue;                   // 0x10, owned
};

struct Table_140C3B520
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C3B520** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000140C3B520
void sub_0000000140C3B520(Table_140C3B520* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_140C3B520* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_140C3B520* pNext = pNode->pNext;
            if (pNode->pValue)
                sub_0000000140C3B5D0(nullptr, pNode->pValue);
            FreeMemory_140C3B520(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_140C3B520(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
