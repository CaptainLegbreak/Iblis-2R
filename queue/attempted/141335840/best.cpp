struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is called through its function table here

struct Owner_141334470;
void sub_0000000141334470(Owner_141334470* pThis);   // 0x0000000141334470

struct Node_141335840
{
    Node_141335840* pNext;      // 0x00
    char aValue[1];             // 0x08
};

struct HashTable_141335840
{
    unsigned long long nBuckets;        // 0x00
    Node_141335840** ppBuckets;         // 0x08
};

// 0x0000000141335840
void sub_0000000141335840(HashTable_141335840* pTable)
{
    if (pTable->ppBuckets)
    {
        for (unsigned long long i = 0; i < pTable->nBuckets; ++i)
        {
            Node_141335840* pNode = pTable->ppBuckets[i];
            while (pNode)
            {
                Node_141335840* pNext = pNode->pNext;
                sub_0000000141334470((Owner_141334470*)pNode->aValue);
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            pTable->ppBuckets[i] = pNode;
        }
        sub_0000000140BB4BD0()->Free(pTable->ppBuckets);
        pTable->ppBuckets = nullptr;
    }
}
