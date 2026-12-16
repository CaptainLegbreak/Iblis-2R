struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage); it forgets the pointer once freed.
struct BufferN_140A56750
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~BufferN_140A56750()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140A56750
{
    Node_140A56750* pNext;   // 0x00
    char aPad08[0x8];
    BufferN_140A56750 tBuffer10;   // 0x10
    BufferN_140A56750 tBuffer28;   // 0x28
};

// A chained hash table: its bucket count and bucket array.
struct Map_140A56750
{
    unsigned long long nBuckets;   // 0x00
    Node_140A56750** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140A56750
void sub_0000000140A56750(Map_140A56750* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140A56750* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140A56750* pNext = pNode->pNext;
                pNode->~Node_140A56750();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
