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
struct String_1413784C0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aUnknown18[0x10];              // 0x18

    ~String_1413784C0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// A node holding a string key and a string value.
struct Node_1413784C0
{
    Node_1413784C0* pNext;              // 0x00
    String_1413784C0 tKey;              // 0x08
    char aUnknown30[8];
    String_1413784C0 tValue;            // 0x38
};

struct Table_1413784C0
{
    char aUnknown00[0x10];
    unsigned long long nBuckets;        // 0x10
    Node_1413784C0** ppBuckets;         // 0x18
    unsigned long long nCount;          // 0x20
};

// Empties a string-to-string table: destroys and frees every node and clears the buckets (the array stays).
// 0x00000001413784C0
void sub_00000001413784C0(Table_1413784C0* pThis)
{
    if (pThis->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            Node_1413784C0* pNode = pThis->ppBuckets[i];
            while (pNode)
            {
                Node_1413784C0* pNext = pNode->pNext;
                pNode->~Node_1413784C0();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            pThis->ppBuckets[i] = nullptr;
        }
    }
    pThis->nCount = 0;
}
