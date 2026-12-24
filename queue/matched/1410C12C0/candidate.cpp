struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1410C12C0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Object_1410C1550;
void sub_00000001410C1550(void* pContext, Object_1410C1550* pObject);   // 0x00000001410C1550

struct Node_1410C12C0
{
    Node_1410C12C0* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    Object_1410C1550* pValue;                   // 0x10, owned
};

struct Table_1410C12C0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410C12C0** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
};

// Destroys and frees every node, leaving each bucket empty and the size zero (the bucket array is kept).
// 0x00000001410C12C0
void sub_00000001410C12C0(Table_1410C12C0* pThis)
{
    if (pThis->pBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_1410C12C0* pNode = pThis->pBuckets[i];
            while (pNode)
            {
                Node_1410C12C0* pNext = pNode->pNext;
                if (pNode->pValue)
                    sub_00000001410C1550(nullptr, pNode->pValue);
                FreeMemory_1410C12C0(pNode);
                pNode = pNext;
            }
            pThis->pBuckets[i] = nullptr;
        }
    }
    pThis->nSize = 0;
}
