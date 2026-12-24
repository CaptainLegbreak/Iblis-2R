struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// blz::string: a capacity with its top bit set marks the string's own inline buffer, otherwise the data is
// on the heap.
struct String_14009C4D0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    ~String_14009C4D0()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

struct HashNode_14009C4D0 {
    HashNode_14009C4D0* pNext;    // 0x00
    String_14009C4D0 tKey;        // 0x08
};

struct HashTable_14009C4D0 {
    unsigned long long nBuckets;            // 0x00
    HashNode_14009C4D0** ppBuckets;   // 0x08
    unsigned long long nCount;              // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                HashNode_14009C4D0* pNode = ppBuckets[i];
                while (pNode)
                {
                    HashNode_14009C4D0* pNext = pNode->pNext;
                    pNode->tKey.~String_14009C4D0();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern HashTable_14009C4D0 g_00000001418E5C70;   // 0x00000001418E5C70

// Empties a global string-keyed table: frees every node and its key, and clears the buckets (the bucket array stays).
// 0x000000014009C4D0
void sub_000000014009C4D0()
{
    g_00000001418E5C70.Clear();
}
