struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_14061BAD0
{
    Node_14061BAD0* pNext;                  // 0x00
};

struct Map_14061BAD0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14061BAD0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    void Clear();
};

// Frees every node and empties every bucket.
// 0x000000014061BAD0
void Map_14061BAD0::Clear()
{
    if (ppBuckets)
    {
        for (unsigned long long i = 0; i < nBucketCount; ++i)
        {
            Node_14061BAD0* pNode = ppBuckets[i];
            while (pNode)
            {
                Node_14061BAD0* pNext = pNode->pNext;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            ppBuckets[i] = nullptr;
        }
    }
    nSize = 0;
}
