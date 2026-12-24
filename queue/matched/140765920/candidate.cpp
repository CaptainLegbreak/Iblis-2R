struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_140765920(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Callbacks_140765AB0;
struct Callbacks_140765AB0
{
    ~Callbacks_140765AB0();   // 0x0000000140765AB0
};

struct Node_140765920
{
    Node_140765920* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x140765AB0
};

struct Table_140765920
{
    unsigned long long nBucketCount;        // 0x00
    Node_140765920** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000140765920
void sub_0000000140765920(Table_140765920* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_140765920* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_140765920* pNext = pNode->pNext;
            ((Callbacks_140765AB0*)pNode->aValue)->~Callbacks_140765AB0();
            FreeMemory_140765920(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_140765920(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
