struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1407D6A40(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Callbacks_1407D6BD0;
struct Callbacks_1407D6BD0
{
    ~Callbacks_1407D6BD0();   // 0x00000001407D6BD0
};

struct Node_1407D6A40
{
    Node_1407D6A40* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1407D6BD0
};

struct Table_1407D6A40
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407D6A40** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001407D6A40
void sub_00000001407D6A40(Table_1407D6A40* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1407D6A40* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1407D6A40* pNext = pNode->pNext;
            ((Callbacks_1407D6BD0*)pNode->aValue)->~Callbacks_1407D6BD0();
            FreeMemory_1407D6A40(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1407D6A40(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
