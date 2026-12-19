struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct HashNode_1400ACF00 {
    HashNode_1400ACF00* pNext;   // 0x00
    int nKey;                    // 0x08
    int nValue;                  // 0x0C
};

struct HashTable_1400ACF00 {
    unsigned long long nBuckets;      // 0x00
    HashNode_1400ACF00** ppBuckets;   // 0x08
    unsigned long long nCount;        // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                HashNode_1400ACF00* pNode = ppBuckets[i];
                while (pNode)
                {
                    HashNode_1400ACF00* pNext = pNode->pNext;
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern HashTable_1400ACF00 g_00000001419D4C30;   // 0x00000001419D4C30

// Empties the global key table: frees every node and clears the buckets (the bucket array stays).
// 0x00000001400AD190
void sub_00000001400AD190()
{
    g_00000001419D4C30.Clear();
}
