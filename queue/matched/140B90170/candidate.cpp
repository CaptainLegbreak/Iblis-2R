struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140B90170
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140B90170()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
// iblis: differs the definition at 0x140084B00 takes only the map; other units declare it with four parameters

// An entry member with its own out-of-line destructor.
struct Member140084B00_140B90170
{
    unsigned long long nFirst;

    ~Member140084B00_140B90170()
    {
        sub_0000000140084B00((Map_140084B00*)this);
    }
};

// A hash node: the chain link, then the entry.
struct Node_140B90170
{
    Node_140B90170* pNext;   // 0x00
    Buffer_140B90170 tBuffer08;   // 0x8
    char aPad20[0x10];
    Member140084B00_140B90170 tMember30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_140B90170
{
    unsigned long long nBuckets;   // 0x00
    Node_140B90170** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140B90170
void sub_0000000140B90170(Map_140B90170* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140B90170* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140B90170* pNext = pNode->pNext;
                pNode->~Node_140B90170();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
