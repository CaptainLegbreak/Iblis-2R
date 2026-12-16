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
struct Buffer_140D153F0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140D153F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage); it forgets the pointer once freed.
struct BufferN_140D153F0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~BufferN_140D153F0()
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
struct Node_140D153F0
{
    Node_140D153F0* pNext;   // 0x00
    Buffer_140D153F0 tBuffer08;   // 0x8
    char aPad20[0x10];
    BufferN_140D153F0 tBuffer30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_140D153F0
{
    unsigned long long nBuckets;   // 0x00
    Node_140D153F0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140D153F0
void sub_0000000140D153F0(Map_140D153F0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140D153F0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140D153F0* pNext = pNode->pNext;
                pNode->~Node_140D153F0();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
