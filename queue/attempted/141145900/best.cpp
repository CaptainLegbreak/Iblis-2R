struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_141145B90;
void sub_0000000141145B90(void* pContext, Object_141145B90* pObject);   // 0x0000000141145B90

// A chained hash node: next link, key, owned value.
struct Node_141145900
{
    Node_141145900* pNext;                  // 0x00
    void* pKey;                             // 0x08
    Object_141145B90* pValue;               // 0x10
};

// A chained hash table: bucket count, the bucket array and the element count.
struct Table_141145900
{
    unsigned long long nBuckets;            // 0x00
    Node_141145900** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
};

// Clear: frees every node (and its value), empties every bucket and zeroes the count.
// 0x0000000141145900
void sub_0000000141145900(Table_141145900* pTable)
{
    if (pTable->ppBuckets)
    {
        for (unsigned long long i = 0; i < pTable->nBuckets; i++)
        {
            Node_141145900* pNode = pTable->ppBuckets[i];
            while (pNode)
            {
                Node_141145900* pNext = pNode->pNext;
                if (pNode->pValue)
                    sub_0000000141145B90(pTable, pNode->pValue);
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            pTable->ppBuckets[i] = 0;
        }
    }
    pTable->nCount = 0;
}
