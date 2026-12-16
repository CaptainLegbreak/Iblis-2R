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
struct Buffer_14131EF90
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14131EF90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_14131EF90
{
    Node_14131EF90* pNext;   // 0x00
    Buffer_14131EF90 tBuffer08;   // 0x8
    char aPad20[0x10];
    Buffer_14131EF90 tBuffer30;   // 0x30
    char aPad48[0x10];
    Buffer_14131EF90 tBuffer58;   // 0x58
};

// A chained hash table: its bucket count and bucket array.
struct Map_14131EF90
{
    unsigned long long nBuckets;   // 0x00
    Node_14131EF90** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x000000014131EF90
void sub_000000014131EF90(Map_14131EF90* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_14131EF90* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_14131EF90* pNext = pNode->pNext;
                pNode->~Node_14131EF90();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
