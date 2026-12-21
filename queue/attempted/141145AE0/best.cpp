struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000141145B90(void* pUnused, void* pValue);   // 0x0000000141145B90

// A chained hash node: next link, key, owned value.
struct Node_141145AE0
{
    Node_141145AE0* pNext;                  // 0x00
    void* pKey;                             // 0x08
    void* pValue;                           // 0x10
};

// A chained hash table: bucket count and the bucket array.
struct Table_141145AE0
{
    unsigned long long nBuckets;            // 0x00
    Node_141145AE0** ppBuckets;             // 0x08
};

// Frees every node (and its value) and then the bucket array.
// 0x0000000141145AE0
void sub_0000000141145AE0(Table_141145AE0* pTable)
{
    void* pUnused;
    Node_141145AE0** ppBuckets = pTable->ppBuckets;
    if (!ppBuckets)
        return;
    for (unsigned long long i = 0; i < pTable->nBuckets; i++)
    {
        Node_141145AE0* pNode = ppBuckets[i];
        if (pNode)
        {
            do
            {
                Node_141145AE0* pNext = pNode->pNext;
                if (pNode->pValue)
                    sub_0000000141145B90(pUnused, pNode->pValue);
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            } while (pNode);
            ppBuckets = pTable->ppBuckets;
        }
    }
    sub_0000000140BB4BD0()->Free(ppBuckets);
    pTable->ppBuckets = 0;
}
