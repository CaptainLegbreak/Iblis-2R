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
struct Buffer_14063C460
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14063C460()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage); it forgets the pointer once freed.
struct BufferN_14063C460
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~BufferN_14063C460()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

void sub_00000001405F4490(char* pThis);   // 0x00000001405F4490
// iblis: differs only the object is passed here; other units guess three more parameters

// A sixteen-byte value with an out-of-line destructor.
struct Value_14063C460
{
    unsigned long long anWords[2];

    ~Value_14063C460()
    {
        sub_00000001405F4490((char*)this);
    }
};

// An optional value: the flag says whether the value is live; resetting destroys it and clears the flag.
struct Optional_14063C460
{
    union
    {
        Value_14063C460 tValue;
    };
    bool bHasValue;

    ~Optional_14063C460()
    {
        if (bHasValue)
        {
            tValue.~Value_14063C460();
        }
        bHasValue = false;
    }
};

// A hash node: the chain link, then the entry.
struct Node_14063C460
{
    Node_14063C460* pNext;   // 0x00
    char aPad08[0x8];
    Buffer_14063C460 tBuffer10;   // 0x10
    char aPad28[0x10];
    BufferN_14063C460 tBuffer38;   // 0x38
    char aPad50[0x10];
    Optional_14063C460 tOptional60;   // 0x60
};

// A chained hash table: its bucket count and bucket array.
struct Map_14063C460
{
    unsigned long long nBuckets;   // 0x00
    Node_14063C460** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x000000014063C460
void sub_000000014063C460(Map_14063C460* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_14063C460* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_14063C460* pNext = pNode->pNext;
                pNode->~Node_14063C460();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
