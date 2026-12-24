struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1405E7DF0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Object_1400DCC00;
void sub_00000001400DCC00(Object_1400DCC00** ppObject);   // 0x00000001400DCC00

struct Node_1405E7DF0
{
    Node_1405E7DF0* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1400DCC00
};

struct Table_1405E7DF0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1405E7DF0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001405E7DF0
void sub_00000001405E7DF0(Table_1405E7DF0* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1405E7DF0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1405E7DF0* pNext = pNode->pNext;
            sub_00000001400DCC00((Object_1400DCC00**)pNode->aValue);
            FreeMemory_1405E7DF0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1405E7DF0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
