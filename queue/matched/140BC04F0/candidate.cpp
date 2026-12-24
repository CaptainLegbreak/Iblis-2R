struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_140BC04F0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Object_140BB6B90;
void sub_0000000140BC05A0(void* pThis, Object_140BB6B90* pObject);   // 0x0000000140BC05A0

struct Node_140BC04F0
{
    Node_140BC04F0* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    Object_140BB6B90* pValue;                   // 0x10, owned
};

struct Table_140BC04F0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140BC04F0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000140BC04F0
void sub_0000000140BC04F0(Table_140BC04F0* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_140BC04F0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_140BC04F0* pNext = pNode->pNext;
            if (pNode->pValue)
                sub_0000000140BC05A0(nullptr, pNode->pValue);
            FreeMemory_140BC04F0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_140BC04F0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
