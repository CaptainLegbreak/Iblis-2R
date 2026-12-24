struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage); it forgets the pointer once freed.
struct Buffer_14011F900
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14011F900()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_14011F900
{
    Node_14011F900* pNext;   // 0x00
    char aPad08[0x8];
    Buffer_14011F900 tBuffer10;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Field_00000001407F0EA0
{
    unsigned long long nBuckets;   // 0x00
    Node_14011F900** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x000000014011F900
void sub_000000014011F900(Field_00000001407F0EA0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_14011F900* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_14011F900* pNext = pNode->pNext;
                pNode->~Node_14011F900();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
