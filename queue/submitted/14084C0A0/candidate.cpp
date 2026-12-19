struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_14084C0A0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

struct Node_14084C0A0
{
    Node_14084C0A0* pNext;                  // 0x00
    char aPad08[0x18 - 8];
    char aValue[1];                   // 0x18, destroyed by 0x14005CC30
};

struct Table_14084C0A0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14084C0A0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x000000014084C0A0
void sub_000000014084C0A0(Table_14084C0A0* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_14084C0A0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_14084C0A0* pNext = pNode->pNext;
            sub_000000014005CC30((Array_14005CC30*)pNode->aValue);
            FreeMemory_14084C0A0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_14084C0A0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
