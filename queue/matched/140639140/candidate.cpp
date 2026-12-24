struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// A global allocator object; this table frees its nodes and buckets through it rather than the engine allocator.
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140639140
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140639140()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140639140
{
    Node_140639140* pNext;   // 0x00
    Buffer_140639140 tBuffer08;   // 0x8
};

// A chained hash table: its bucket count and bucket array.
struct Map_140639140
{
    unsigned long long nBuckets;   // 0x00
    Node_140639140** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140639140
void sub_0000000140639140(Map_140639140* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140639140* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140639140* pNext = pNode->pNext;
                pNode->~Node_140639140();
                ((IAllocator_415AEB00*)((char*)&g_0000000141998D18))->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        ((IAllocator_415AEB00*)((char*)&g_0000000141998D18))->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
