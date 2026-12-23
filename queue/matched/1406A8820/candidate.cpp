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
struct Buffer_1406A8820
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1406A8820()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1406A8820
{
    Node_1406A8820* pNext;   // 0x00
    Buffer_1406A8820 tBuffer08;   // 0x8
};

// A chained hash table: its bucket count, bucket array and entry count.
struct Map_1406A8820
{
    unsigned long long nBuckets;   // 0x00
    Node_1406A8820** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10
};

// Destroys and frees every node and empties every bucket, keeping the bucket array.
// 0x00000001406A8820
void sub_00000001406A8820(Map_1406A8820* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1406A8820* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1406A8820* pNext = pNode->pNext;
                pNode->~Node_1406A8820();
                ((IAllocator_415AEB00*)((char*)&g_0000000141A87F18))->Free(pNode);
                pNode = pNext;
            }
            pMap->ppBuckets[nBucket] = nullptr;
        }
    }
    pMap->nCount = 0;
}
