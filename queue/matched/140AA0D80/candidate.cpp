// iblis: eh:sc
// Frees every node of a hash table with its name and list, then its buckets.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60
struct List_140AA1360;
void sub_0000000140AA1360(List_140AA1360* pList) noexcept;   // 0x0000000140AA1360
struct Node_140AA0D80
{
    Node_140AA0D80* pNext;                // 0x00
    void* pName;                            // 0x08
    unsigned long long nName;               // 0x10
    long long nCapacity;                    // 0x18, negative: storage not owned
    char unk0x20[0x20];
    char aList[8];                          // 0x40
};
struct Table_140AA0D80
{
    unsigned long long nBuckets;            // 0x00
    Node_140AA0D80** ppBuckets;           // 0x08
};

// 0x0000000140AA0D80
void sub_0000000140AA0D80(Table_140AA0D80* pTable) noexcept
{
    if (!pTable->ppBuckets)
        return;
    for (unsigned long long nBucket = 0; nBucket < pTable->nBuckets; ++nBucket)
    {
        Node_140AA0D80* pNode = pTable->ppBuckets[nBucket];
        while (pNode)
        {
            Node_140AA0D80* pNext = pNode->pNext;
            sub_0000000140AA1360((List_140AA1360*)pNode->aList);
            if (pNode->nCapacity >= 0)
            {
                void* pName = pNode->pName;
                sub_0000000140B3AC60()->Free(pName);
            }
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
        }
    }
    void* pBuckets = pTable->ppBuckets;
    sub_0000000140B3AC60()->Free(pBuckets);
    pTable->ppBuckets = nullptr;
}
