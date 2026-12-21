struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Value_140166900
{
    virtual void Delete(unsigned int nFlags);
};

struct Node_140166900
{
    Node_140166900* pNext;                  // 0x00
    void* pKey;                             // 0x08
    Value_140166900* pValue;                // 0x10
};

struct Table_140166900
{
    unsigned long long nBuckets;            // 0x00
    Node_140166900** ppBuckets;             // 0x08
};

// Deletes every node and its value, then frees the bucket array.
// 0x0000000140166900
void sub_0000000140166900(Table_140166900* pTable)
{
    if (!pTable->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pTable->nBuckets; ++i)
    {
        Node_140166900* pNode = pTable->ppBuckets[i];
        while (pNode)
        {
            Node_140166900* pNext = pNode->pNext;
            if (pNode->pValue)
                pNode->pValue->Delete(1);
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
    void* pBuckets = pTable->ppBuckets;
    sub_0000000140BB4BD0()->Free(pBuckets);
    pTable->ppBuckets = nullptr;
}
