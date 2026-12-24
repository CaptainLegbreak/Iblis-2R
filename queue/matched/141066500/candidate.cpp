struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_141066500(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Value_141066500;
struct Object_1410662E0;
void sub_00000001410662E0(Object_1410662E0** ppMessage);   // 0x00000001410662E0

struct Node_141066500
{
    Node_141066500* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1410662E0
};

struct Table_141066500
{
    unsigned long long nBucketCount;        // 0x00
    Node_141066500** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141066500
void sub_0000000141066500(Table_141066500* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_141066500* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_141066500* pNext = pNode->pNext;
            sub_00000001410662E0((Object_1410662E0**)((Value_141066500*)pNode->aValue));
            FreeMemory_141066500(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141066500(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
