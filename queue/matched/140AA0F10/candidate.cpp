// iblis: eh:sc
// Deletes every node's object and node of a hash table, then its buckets.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60
struct IObject_140AA0F10
{
    virtual void* Delete(unsigned int nFlags) noexcept;
};
struct Node_140AA0F10
{
    Node_140AA0F10* pNext;                // 0x00
    void* pKey;                             // 0x08
    IObject_140AA0F10* pObject;           // 0x10
};
struct Table_140AA0F10
{
    unsigned long long nBuckets;            // 0x00
    Node_140AA0F10** ppBuckets;           // 0x08
};

// 0x0000000140AA0F10
void sub_0000000140AA0F10(Table_140AA0F10* pTable) noexcept
{
    if (!pTable->ppBuckets)
        return;
    for (unsigned long long nBucket = 0; nBucket < pTable->nBuckets; ++nBucket)
    {
        Node_140AA0F10* pNode = pTable->ppBuckets[nBucket];
        while (pNode)
        {
            Node_140AA0F10* pNext = pNode->pNext;
            if (pNode->pObject)
                pNode->pObject->Delete(1);
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
        }
    }
    void* pBuckets = pTable->ppBuckets;
    sub_0000000140B3AC60()->Free(pBuckets);
    pTable->ppBuckets = nullptr;
}
