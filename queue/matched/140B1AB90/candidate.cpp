// iblis: eh:sc
// Frees every node of a hash table, then its buckets.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0
struct Node_140B1AB90
{
    Node_140B1AB90* pNext;                // 0x00
};
struct Table_140B1AB90
{
    unsigned long long nBuckets;            // 0x00
    Node_140B1AB90** ppBuckets;           // 0x08
};

// 0x0000000140B1AB90
void sub_0000000140B1AB90(Table_140B1AB90* pTable) noexcept
{
    if (!pTable->ppBuckets)
        return;
    for (unsigned long long nBucket = 0; nBucket < pTable->nBuckets; ++nBucket)
    {
        Node_140B1AB90* pNode = pTable->ppBuckets[nBucket];
        while (pNode)
        {
            Node_140B1AB90* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
    void* pBuckets = pTable->ppBuckets;
    sub_0000000140BB4BD0()->Free(pBuckets);
    pTable->ppBuckets = nullptr;
}
