struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1405AC2F0
{
    Node_1405AC2F0* pNext;                  // 0x00
};

struct Map_1405AC2F0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1405AC2F0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    void Clear();
};

// Frees every node and empties every bucket.
// 0x00000001405AC2F0
void Map_1405AC2F0::Clear()
{
    if (ppBuckets)
    {
        for (unsigned long long i = 0; i < nBucketCount; ++i)
        {
            Node_1405AC2F0* pNode = ppBuckets[i];
            while (pNode)
            {
                Node_1405AC2F0* pNext = pNode->pNext;
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
            ppBuckets[i] = nullptr;
        }
    }
    nSize = 0;
}
