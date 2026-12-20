struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: a capacity with its top bit set marks the string's own inline buffer, otherwise the data is
// on the heap.
struct String_1400AD250
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    ~String_1400AD250()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct HashNode_1400AD250 {
    HashNode_1400AD250* pNext;    // 0x00
    String_1400AD250 tKey;        // 0x08
};

struct HashTable_1400AD250 {
    unsigned long long nBuckets;            // 0x00
    HashNode_1400AD250** ppBuckets;   // 0x08
    unsigned long long nCount;              // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                HashNode_1400AD250* pNode = ppBuckets[i];
                while (pNode)
                {
                    HashNode_1400AD250* pNext = pNode->pNext;
                    pNode->tKey.~String_1400AD250();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern HashTable_1400AD250 g_00000001419D4C50;   // 0x00000001419D4C50

// Empties a global string-keyed table: frees every node and its key, and clears the buckets (the bucket array stays).
// 0x00000001400AD250
void sub_00000001400AD250()
{
    g_00000001419D4C50.Clear();
}
