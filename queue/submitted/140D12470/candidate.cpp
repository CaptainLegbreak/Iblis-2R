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
struct Buffer_140D12470
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140D12470()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// An optional value: the flag says whether the value is live; resetting destroys it and clears the flag.
template <class T>
struct Optional_140D12470
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140D12470()
    {
        if (bHasValue)
        {
            tValue.~T();
        }
        bHasValue = false;
    }
};

// Twenty bytes of plain data.
struct Inline20_140D12470
{
    unsigned char abBytes[0x14];
};

// A buffer followed by two plain words.
struct Value_140D12470
{
    Buffer_140D12470 tBuffer;     // 0x00
    long long anExtra[2];         // 0x18
};

// A hash node: the chain link, then the entry.
struct Node_140D12470
{
    Node_140D12470* pNext;   // 0x00
    Buffer_140D12470 tBuffer08;   // 0x8
    Optional_140D12470<Inline20_140D12470> tOptional20;   // 0x20
    Optional_140D12470<Value_140D12470> tOptional38;   // 0x38
};

// A chained hash table: its bucket count and bucket array.
struct Map_140D12470
{
    unsigned long long nBuckets;   // 0x00
    Node_140D12470** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140D12470
void sub_0000000140D12470(Map_140D12470* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140D12470* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140D12470* pNext = pNode->pNext;
                pNode->~Node_140D12470();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
