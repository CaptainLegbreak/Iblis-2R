struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct Node_1409AB6A0
{
    Node_1409AB6A0* pNext;                  // 0x000
    char pad008[0x1D0];
    char aTable[0x10];                      // 0x1D8, a nested bucket table cleared by 0x140077120
};

struct HashTable_1409AB6A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1409AB6A0** ppBuckets;             // 0x08
};

// Frees every node of every bucket chain (clearing each node's nested table first), then the bucket array.
// 0x00000001409AB6A0
void sub_00000001409AB6A0(HashTable_1409AB6A0* pThis)
{
    if (!pThis->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
    {
        Node_1409AB6A0* pNode = pThis->ppBuckets[i];
        while (pNode)
        {
            Node_1409AB6A0* pNext = pNode->pNext;
            Member_14006EFD0((D2BucketTable*)pNode->aTable);
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
        }
    }
    Node_1409AB6A0** ppBuckets = pThis->ppBuckets;
    sub_0000000140B3AC60()->Free(ppBuckets);
    pThis->ppBuckets = nullptr;
}
