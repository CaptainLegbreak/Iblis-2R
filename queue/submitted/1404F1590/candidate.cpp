struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1404F1590(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Value_1404F1590;
void sub_0000000140518670(Value_1404F1590* pValue);   // 0x0000000140518670

struct Node_1404F1590
{
    Node_1404F1590* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x140518670
};

struct Table_1404F1590
{
    unsigned long long nBucketCount;        // 0x00
    Node_1404F1590** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001404F1590
void sub_00000001404F1590(Table_1404F1590* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1404F1590* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1404F1590* pNext = pNode->pNext;
            sub_0000000140518670((Value_1404F1590*)pNode->aValue);
            FreeMemory_1404F1590(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1404F1590(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
