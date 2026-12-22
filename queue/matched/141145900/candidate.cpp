struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_141145900(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Object_141145B90;
void sub_0000000141145B90(void* pContext, Object_141145B90* pObject);   // 0x0000000141145B90

struct Node_141145900
{
    Node_141145900* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    Object_141145B90* pValue;                   // 0x10, owned
};

struct Table_141145900
{
    unsigned long long nBucketCount;        // 0x00
    Node_141145900** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
};

// Destroys and frees every node, leaving each bucket empty and the size zero (the bucket array is kept).
// 0x0000000141145900
void sub_0000000141145900(Table_141145900* pThis)
{
    if (pThis->pBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_141145900* pNode = pThis->pBuckets[i];
            while (pNode)
            {
                Node_141145900* pNext = pNode->pNext;
                if (pNode->pValue)
                    sub_0000000141145B90(nullptr, pNode->pValue);
                FreeMemory_141145900(pNode);
                pNode = pNext;
            }
            pThis->pBuckets[i] = nullptr;
        }
    }
    pThis->nSize = 0;
}
