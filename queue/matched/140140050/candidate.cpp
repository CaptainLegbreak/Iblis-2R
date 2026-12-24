struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_140140050(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct Node_140140050
{
    Node_140140050* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x140077120
};

struct Table_140140050
{
    unsigned long long nBucketCount;        // 0x00
    Node_140140050** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000140140050
void sub_0000000140140050(Table_140140050* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_140140050* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_140140050* pNext = pNode->pNext;
            Member_14006EFD0((D2BucketTable*)pNode->aValue);
            FreeMemory_140140050(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_140140050(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
