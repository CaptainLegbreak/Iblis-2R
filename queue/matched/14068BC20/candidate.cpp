struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_14068BC20(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Object_1400F8AF0;
void sub_00000001400F8AF0(Object_1400F8AF0** ppObject);   // 0x00000001400F8AF0

struct Node_14068BC20
{
    Node_14068BC20* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1400F8AF0
};

struct Table_14068BC20
{
    unsigned long long nBucketCount;        // 0x00
    Node_14068BC20** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
};

// Destroys and frees every node, leaving each bucket empty and the size zero (the bucket array is kept).
// 0x000000014068BC20
void sub_000000014068BC20(Table_14068BC20* pThis)
{
    if (pThis->pBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_14068BC20* pNode = pThis->pBuckets[i];
            while (pNode)
            {
                Node_14068BC20* pNext = pNode->pNext;
                sub_00000001400F8AF0((Object_1400F8AF0**)pNode->aValue);
                FreeMemory_14068BC20(pNode);
                pNode = pNext;
            }
            pThis->pBuckets[i] = nullptr;
        }
    }
    pThis->nSize = 0;
}
