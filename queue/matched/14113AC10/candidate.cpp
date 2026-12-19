struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_14113AC10(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Map_14113AD60;
void sub_000000014113AD60(Map_14113AD60* pMap);   // 0x000000014113AD60

struct Node_14113AC10
{
    Node_14113AC10* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x14113AD60
};

struct Table_14113AC10
{
    unsigned long long nBucketCount;        // 0x00
    Node_14113AC10** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x000000014113AC10
void sub_000000014113AC10(Table_14113AC10* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_14113AC10* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_14113AC10* pNext = pNode->pNext;
            sub_000000014113AD60((Map_14113AD60*)pNode->aValue);
            FreeMemory_14113AC10(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_14113AC10(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
