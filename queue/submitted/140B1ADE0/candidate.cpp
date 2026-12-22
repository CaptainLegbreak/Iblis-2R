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
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0
struct IObject_140B1ADE0
{
    virtual void* Delete(unsigned int nFlags) noexcept;
};
struct Node_140B1ADE0
{
    Node_140B1ADE0* pNext;                // 0x00
    void* pKey;                             // 0x08
    IObject_140B1ADE0* pObject;           // 0x10
};
struct Table_140B1ADE0
{
    unsigned long long nBuckets;            // 0x00
    Node_140B1ADE0** ppBuckets;           // 0x08
};

// 0x0000000140B1ADE0
void sub_0000000140B1ADE0(Table_140B1ADE0* pTable) noexcept
{
    if (!pTable->ppBuckets)
        return;
    for (unsigned long long nBucket = 0; nBucket < pTable->nBuckets; ++nBucket)
    {
        Node_140B1ADE0* pNode = pTable->ppBuckets[nBucket];
        while (pNode)
        {
            Node_140B1ADE0* pNext = pNode->pNext;
            if (pNode->pObject)
                pNode->pObject->Delete(1);
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
    void* pBuckets = pTable->ppBuckets;
    sub_0000000140BB4BD0()->Free(pBuckets);
    pTable->ppBuckets = nullptr;
}
