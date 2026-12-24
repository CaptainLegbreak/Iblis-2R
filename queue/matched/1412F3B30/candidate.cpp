struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1412F3B30(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Object_00000001404DCC80;
void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

struct Node_1412F3B30
{
    Node_1412F3B30* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1404DCC80
};

struct Table_1412F3B30
{
    unsigned long long nBucketCount;        // 0x00
    Node_1412F3B30** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001412F3B30
void sub_00000001412F3B30(Table_1412F3B30* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1412F3B30* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1412F3B30* pNext = pNode->pNext;
            sub_00000001404DCC80((Object_00000001404DCC80*)pNode->aValue);
            FreeMemory_1412F3B30(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1412F3B30(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
