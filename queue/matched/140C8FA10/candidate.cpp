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
struct Buffer_140C8FA10
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C8FA10()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// An optional value: the flag says whether the value is live; resetting destroys it and clears the flag.
template <class T>
struct Optional_140C8FA10
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140C8FA10()
    {
        if (bHasValue)
        {
            tValue.~T();
        }
        bHasValue = false;
    }
};

// Twenty bytes of plain data.
struct Inline20_140C8FA10
{
    unsigned char abBytes[0x14];
};

// A buffer followed by two plain words.
struct Value_140C8FA10
{
    Buffer_140C8FA10 tBuffer;     // 0x00
    long long anExtra[2];         // 0x18
};

// A hash node: the chain link, then the entry.
struct Node_140C8FA10
{
    Node_140C8FA10* pNext;   // 0x00
    Buffer_140C8FA10 tBuffer08;   // 0x8
    Optional_140C8FA10<Inline20_140C8FA10> tOptional20;   // 0x20
    Optional_140C8FA10<Value_140C8FA10> tOptional38;   // 0x38
};

// A chained hash table: its bucket count and bucket array.
struct Map_140C8FA10
{
    unsigned long long nBuckets;   // 0x00
    Node_140C8FA10** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140C8FA10
void sub_0000000140C8FA10(Map_140C8FA10* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140C8FA10* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140C8FA10* pNext = pNode->pNext;
                pNode->~Node_140C8FA10();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
