struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct HashNode_14009C180 {
    HashNode_14009C180* pNext;   // 0x00
    int nKey;                    // 0x08
    int nValue;                  // 0x0C
};

struct HashTable_14009C180 {
    unsigned long long nBuckets;      // 0x00
    HashNode_14009C180** ppBuckets;   // 0x08
    unsigned long long nCount;        // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                HashNode_14009C180* pNode = ppBuckets[i];
                while (pNode)
                {
                    HashNode_14009C180* pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern HashTable_14009C180 g_00000001418E5C50;   // 0x00000001418E5C50

// Empties the global key table: frees every node and clears the buckets (the bucket array stays).
// 0x000000014009C410
void sub_000000014009C410()
{
    g_00000001418E5C50.Clear();
}
