struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1410EA7D0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Value_1410EA7D0;
struct Object_1410EA5B0;
void sub_00000001410EA5B0(Object_1410EA5B0** ppMessage);   // 0x00000001410EA5B0

struct Node_1410EA7D0
{
    Node_1410EA7D0* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1410EA5B0
};

struct Table_1410EA7D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410EA7D0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001410EA7D0
void sub_00000001410EA7D0(Table_1410EA7D0* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1410EA7D0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1410EA7D0* pNext = pNode->pNext;
            sub_00000001410EA5B0((Object_1410EA5B0**)((Value_1410EA7D0*)pNode->aValue));
            FreeMemory_1410EA7D0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1410EA7D0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
