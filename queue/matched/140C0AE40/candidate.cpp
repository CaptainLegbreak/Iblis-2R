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
struct Buffer_140C0AE40
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C0AE40()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
// iblis: differs the definition at 0x140095510 takes only the map; other units declare it with four parameters

// An entry member with its own out-of-line destructor.
struct Member140095510_140C0AE40
{
    unsigned long long nFirst;

    ~Member140095510_140C0AE40()
    {
        sub_0000000140095510((Map_140095510*)this);
    }
};

// A hash node: the chain link, then the entry.
struct Node_140C0AE40
{
    Node_140C0AE40* pNext;   // 0x00
    Buffer_140C0AE40 tBuffer08;   // 0x8
    char aPad20[0x10];
    Member140095510_140C0AE40 tMember30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_140C0AE40
{
    unsigned long long nBuckets;   // 0x00
    Node_140C0AE40** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140C0AE40
void sub_0000000140C0AE40(Map_140C0AE40* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140C0AE40* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140C0AE40* pNext = pNode->pNext;
                pNode->~Node_140C0AE40();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
