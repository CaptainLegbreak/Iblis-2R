struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage); it forgets the pointer once freed.
struct BufferN_1409E3A60
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~BufferN_1409E3A60()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1409E3A60
{
    Node_1409E3A60* pNext;   // 0x00
    char aPad08[0x8];
    BufferN_1409E3A60 tBuffer10;   // 0x10
    BufferN_1409E3A60 tBuffer28;   // 0x28
};

// A chained hash table: its bucket count and bucket array.
struct Map_1409E3A60
{
    unsigned long long nBuckets;   // 0x00
    Node_1409E3A60** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001409E3A60
void sub_00000001409E3A60(Map_1409E3A60* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1409E3A60* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1409E3A60* pNext = pNode->pNext;
                pNode->~Node_1409E3A60();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
