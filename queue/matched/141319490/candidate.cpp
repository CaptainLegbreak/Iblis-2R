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
struct Buffer_141319490
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_141319490()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_141316B60;
void sub_0000000141316B60(Object_141316B60* pThis);   // 0x0000000141316B60

// An entry member with its own out-of-line destructor.
struct Member141316B60_141319490
{
    unsigned long long nFirst;

    ~Member141316B60_141319490()
    {
        sub_0000000141316B60((Object_141316B60*)((void*)this));
    }
};

// A hash node: the chain link, then the entry.
struct Node_141319490
{
    Node_141319490* pNext;   // 0x00
    Buffer_141319490 tBuffer08;   // 0x8
    char aPad20[0x10];
    Member141316B60_141319490 tMember30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_141319490
{
    unsigned long long nBuckets;   // 0x00
    Node_141319490** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000141319490
void sub_0000000141319490(Map_141319490* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_141319490* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_141319490* pNext = pNode->pNext;
                pNode->~Node_141319490();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
