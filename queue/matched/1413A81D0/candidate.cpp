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
struct Buffer_1413A81D0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1413A81D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1413A58A0;
void sub_00000001413A58A0(Object_1413A58A0* pThis);   // 0x00000001413A58A0

// An entry member with its own out-of-line destructor.
struct Member1413A58A0_1413A81D0
{
    unsigned long long nFirst;

    ~Member1413A58A0_1413A81D0()
    {
        sub_00000001413A58A0((Object_1413A58A0*)((void*)this));
    }
};

// A hash node: the chain link, then the entry.
struct Node_1413A81D0
{
    Node_1413A81D0* pNext;   // 0x00
    Buffer_1413A81D0 tBuffer08;   // 0x8
    char aPad20[0x10];
    Member1413A58A0_1413A81D0 tMember30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_1413A81D0
{
    unsigned long long nBuckets;   // 0x00
    Node_1413A81D0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001413A81D0
void sub_00000001413A81D0(Map_1413A81D0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1413A81D0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1413A81D0* pNext = pNode->pNext;
                pNode->~Node_1413A81D0();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
