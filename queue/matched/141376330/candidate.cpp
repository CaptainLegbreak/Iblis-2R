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
struct Buffer_141376330
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_141376330()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Message_14142F480;
void sub_000000014142F480(Message_14142F480* pMessage);   // 0x000000014142F480

// An entry member with its own out-of-line destructor.
struct Member14142F480_141376330
{
    unsigned long long nFirst;

    ~Member14142F480_141376330()
    {
        sub_000000014142F480((Message_14142F480*)((void*)this));
    }
};

// A hash node: the chain link, then the entry.
struct Node_141376330
{
    Node_141376330* pNext;   // 0x00
    Buffer_141376330 tBuffer08;   // 0x8
    char aPad20[0x10];
    Member14142F480_141376330 tMember30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_141376330
{
    unsigned long long nBuckets;   // 0x00
    Node_141376330** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000141376330
void sub_0000000141376330(Map_141376330* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_141376330* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_141376330* pNext = pNode->pNext;
                pNode->~Node_141376330();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
