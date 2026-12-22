// iblis: eh:sc
// Closes every node's object and frees the nodes of a hash table, then its buckets.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0
struct Object_140B1AD20
{
    char unk0x000[0x651];
    bool bShared;                           // 0x651
};
void sub_0000000140BCE970(Object_140B1AD20* pObject, bool bLast) noexcept(false);   // 0x0000000140BCE970
// iblis: differs this unit's own view of the types; same registers and sizes
struct Node_140B1AD20
{
    Node_140B1AD20* pNext;                // 0x00
    void* pKey;                             // 0x08
    Object_140B1AD20* pObject;            // 0x10
};
struct Table_140B1AD20
{
    unsigned long long nBuckets;            // 0x00
    Node_140B1AD20** ppBuckets;           // 0x08
};

// 0x0000000140B1AD20
void sub_0000000140B1AD20(Table_140B1AD20* pTable) noexcept
{
    if (!pTable->ppBuckets)
        return;
    for (unsigned long long nBucket = 0; nBucket < pTable->nBuckets; ++nBucket)
    {
        Node_140B1AD20* pNode = pTable->ppBuckets[nBucket];
        while (pNode)
        {
            Node_140B1AD20* pNext = pNode->pNext;
            if (pNode->pObject)
            {
                sub_0000000140BCE970(pNode->pObject, !pNode->pObject->bShared);
                pNode->pObject = nullptr;
            }
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
    void* pBuckets = pTable->ppBuckets;
    sub_0000000140BB4BD0()->Free(pBuckets);
    pTable->ppBuckets = nullptr;
}
