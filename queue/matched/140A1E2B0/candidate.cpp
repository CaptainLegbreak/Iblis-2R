struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct Node_140A1E2B0
{
    Node_140A1E2B0* pNext;                  // 0x000
    char pad008[0x1D0];
    char aTable[0x10];                      // 0x1D8, a nested bucket table cleared by 0x140085E30
};

struct HashTable_140A1E2B0
{
    unsigned long long nBuckets;            // 0x00
    Node_140A1E2B0** ppBuckets;             // 0x08
};

// Frees every node of every bucket chain (clearing each node's nested table first), then the bucket array.
// 0x0000000140A1E2B0
void sub_0000000140A1E2B0(HashTable_140A1E2B0* pThis)
{
    if (!pThis->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
    {
        Node_140A1E2B0* pNode = pThis->ppBuckets[i];
        while (pNode)
        {
            Node_140A1E2B0* pNext = pNode->pNext;
            Member_140079D20((D2BucketTable*)pNode->aTable);
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
    Node_140A1E2B0** ppBuckets = pThis->ppBuckets;
    sub_0000000140BB4BD0()->Free(ppBuckets);
    pThis->ppBuckets = nullptr;
}
