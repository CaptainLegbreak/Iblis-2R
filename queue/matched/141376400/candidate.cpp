struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_141376400
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_141376400()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_141376400
{
    Node_141376400* pNext;   // 0x00
    Buffer_141376400 tBuffer08;   // 0x8
    char aPad20[0x20];
    Buffer_141376400 tBuffer40;   // 0x40
    char aPad58[0x30];
    Buffer_141376400 tBuffer88;   // 0x88
};

// A chained hash table: its bucket count and bucket array.
struct Map_141376400
{
    unsigned long long nBuckets;   // 0x00
    Node_141376400** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000141376400
void sub_0000000141376400(Map_141376400* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_141376400* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_141376400* pNext = pNode->pNext;
                pNode->~Node_141376400();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
