struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_140842990(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Array_0000000140085F80;
void sub_0000000140085F80(Array_0000000140085F80* pArray);   // 0x0000000140085F80

struct Node_140842990
{
    Node_140842990* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x140085F80
};

struct Table_140842990
{
    unsigned long long nBucketCount;        // 0x00
    Node_140842990** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000140842990
void sub_0000000140842990(Table_140842990* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_140842990* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_140842990* pNext = pNode->pNext;
            sub_0000000140085F80((Array_0000000140085F80*)pNode->aValue);
            FreeMemory_140842990(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_140842990(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
