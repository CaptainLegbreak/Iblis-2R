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
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60
struct Node_140AA0CC0
{
    Node_140AA0CC0* pNext;                // 0x00
};
struct Table_140AA0CC0
{
    unsigned long long nBuckets;            // 0x00
    Node_140AA0CC0** ppBuckets;           // 0x08
};

// 0x0000000140AA0CC0
void sub_0000000140AA0CC0(Table_140AA0CC0* pTable) noexcept
{
    if (!pTable->ppBuckets)
        return;
    for (unsigned long long nBucket = 0; nBucket < pTable->nBuckets; ++nBucket)
    {
        Node_140AA0CC0* pNode = pTable->ppBuckets[nBucket];
        while (pNode)
        {
            Node_140AA0CC0* pNext = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
        }
    }
    void* pBuckets = pTable->ppBuckets;
    sub_0000000140B3AC60()->Free(pBuckets);
    pTable->ppBuckets = nullptr;
}
