struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless its capacity is negative (0x28 bytes).
struct String_141339170
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aUnknown18[0x10];              // 0x18

    ~String_141339170()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// A node holding a string key and a string value.
struct Node_141339170
{
    Node_141339170* pNext;              // 0x00
    String_141339170 tKey;              // 0x08
    String_141339170 tValue;            // 0x30
};

struct Table_141339170
{
    unsigned long long nBuckets;        // 0x00
    Node_141339170** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10
};

// Empties a string-to-string table: destroys and frees every node and clears the buckets (the array stays).
// 0x0000000141339170
void sub_0000000141339170(Table_141339170* pThis)
{
    if (pThis->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            Node_141339170* pNode = pThis->ppBuckets[i];
            while (pNode)
            {
                Node_141339170* pNext = pNode->pNext;
                pNode->~Node_141339170();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            pThis->ppBuckets[i] = nullptr;
        }
    }
    pThis->nCount = 0;
}
