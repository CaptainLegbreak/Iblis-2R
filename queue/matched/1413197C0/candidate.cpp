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
struct Buffer_1413197C0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1413197C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_141317B00
{
    ~Object_141317B00();   // 0x0000000141317B00
};

// An entry member with its own out-of-line destructor.
struct Member141317B00_1413197C0
{
    unsigned long long nFirst;

    ~Member141317B00_1413197C0()
    {
        ((Object_141317B00*)((void*)this))->~Object_141317B00();
    }
};

// A hash node: the chain link, then the entry.
struct Node_1413197C0
{
    Node_1413197C0* pNext;   // 0x00
    Buffer_1413197C0 tBuffer08;   // 0x8
    char aPad20[0x10];
    Member141317B00_1413197C0 tMember30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_1413197C0
{
    unsigned long long nBuckets;   // 0x00
    Node_1413197C0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001413197C0
void sub_00000001413197C0(Map_1413197C0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1413197C0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1413197C0* pNext = pNode->pNext;
                pNode->~Node_1413197C0();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
