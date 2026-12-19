struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_140657730(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Object_1400F8AF0;
void sub_00000001400F8AF0(Object_1400F8AF0** ppObject);   // 0x00000001400F8AF0

struct Node_140657730
{
    Node_140657730* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1400F8AF0
};

struct Table_140657730
{
    unsigned long long nBucketCount;        // 0x00
    Node_140657730** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000140657730
void sub_0000000140657730(Table_140657730* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_140657730* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_140657730* pNext = pNode->pNext;
            sub_00000001400F8AF0((Object_1400F8AF0**)pNode->aValue);
            FreeMemory_140657730(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_140657730(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
