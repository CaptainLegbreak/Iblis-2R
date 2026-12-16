struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_140085E30
{
    Node_140085E30* pNext;                      // 0x00
};

struct Table_140085E30
{
    unsigned long long nBuckets;                // 0x00
    Node_140085E30** pBuckets;                  // 0x08
};

// Frees every node of every bucket chain, then the bucket array itself.
// 0x0000000140085E30
void sub_0000000140085E30(Table_140085E30* pTable)
{
    Node_140085E30** pBuckets = pTable->pBuckets;
    if (!pTable->pBuckets)
        return;
    for (unsigned long long i = 0; i < pTable->nBuckets; ++i)
    {
        Node_140085E30* pNode = pTable->pBuckets[i];
        if (pNode)
        {
            do
        {
                Node_140085E30* pNext = pNode->pNext;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            while (pNode);
            pBuckets = pTable->pBuckets;
        }
    }

    sub_0000000140BB4BD0()->Free(pBuckets);
    pTable->pBuckets = nullptr;
}
