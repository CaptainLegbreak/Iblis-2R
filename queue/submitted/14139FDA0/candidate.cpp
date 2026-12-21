struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string whose storage is freed through the engine allocator unless the capacity is negative (not owned).
struct String_14139FDA0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aBuffer[0x20];         // 0x18

    ~String_14139FDA0()
    {
        if (nCapacity >= 0)
        {
            char* pOwned = pData;
            sub_0000000140BB4BD0()->Free(pOwned);
        }
    }
};

// A node mapping a name to a string.
struct NamedNode_14139FDA0
{
    NamedNode_14139FDA0* pNext;     // 0x00
    unsigned long long nHash;       // 0x08
    String_14139FDA0 tKey;          // 0x10
    String_14139FDA0 tValue;        // 0x48
};

// A node holding one string.
struct StringNode_14139FDA0
{
    StringNode_14139FDA0* pNext;    // 0x00
    unsigned long long nHash;       // 0x08
    unsigned long long nKey;        // 0x10
    String_14139FDA0 tValue;        // 0x18
};

// A chained hash table; clearing frees every node and empties the buckets (the bucket array stays).
template <class Node>
struct HashTable_14139FDA0
{
    void* pHasher;                  // 0x00
    unsigned long long nBuckets;    // 0x08
    Node** ppBuckets;               // 0x10
    unsigned long long nCount;      // 0x18

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node* pNext = pNode->pNext;
                    pNode->~Node();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

struct Tables_14139FDA0
{
    char aHeader[0x10];                                     // 0x00
    HashTable_14139FDA0<StringNode_14139FDA0> tValues;      // 0x10
    HashTable_14139FDA0<NamedNode_14139FDA0> tFirst;        // 0x30
    HashTable_14139FDA0<NamedNode_14139FDA0> tSecond;       // 0x50
};

// Empties the three tables.
// 0x000000014139FDA0
void sub_000000014139FDA0(Tables_14139FDA0* pThis)
{
    pThis->tFirst.Clear();
    pThis->tSecond.Clear();
    pThis->tValues.Clear();
}
