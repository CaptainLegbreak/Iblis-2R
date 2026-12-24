struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Value_140138420
{
    virtual void Delete(unsigned int nFlags);
};

struct Node_140138420
{
    Node_140138420* pNext;                  // 0x00
    void* pKey;                             // 0x08
    Value_140138420* pValue;                // 0x10
};

struct Table_140138420
{
    unsigned long long nBuckets;            // 0x00
    Node_140138420** ppBuckets;             // 0x08
};

// Deletes every node and its value, then frees the bucket array.
// 0x0000000140138420
void sub_0000000140138420(Table_140138420* pTable)
{
    if (!pTable->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pTable->nBuckets; ++i)
    {
        Node_140138420* pNode = pTable->ppBuckets[i];
        while (pNode)
        {
            Node_140138420* pNext = pNode->pNext;
            if (pNode->pValue)
                pNode->pValue->Delete(1);
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
        }
    }
    void* pBuckets = pTable->ppBuckets;
    sub_0000000140B3AC60()->Free(pBuckets);
    pTable->ppBuckets = nullptr;
}
