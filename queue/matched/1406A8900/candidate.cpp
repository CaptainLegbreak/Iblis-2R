struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// A global allocator object; this table frees its nodes and buckets through it rather than the engine allocator.
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1406A8900
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1406A8900()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1406A8900
{
    Node_1406A8900* pNext;   // 0x00
    Buffer_1406A8900 tBuffer08;   // 0x8
};

// A chained hash table: its bucket count and bucket array.
struct Map_1406A8900
{
    unsigned long long nBuckets;   // 0x00
    Node_1406A8900** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001406A8900
void sub_00000001406A8900(Map_1406A8900* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1406A8900* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1406A8900* pNext = pNode->pNext;
                pNode->~Node_1406A8900();
                ((IAllocator_415AEB00*)((char*)&g_0000000141A87F18))->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        ((IAllocator_415AEB00*)((char*)&g_0000000141A87F18))->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
