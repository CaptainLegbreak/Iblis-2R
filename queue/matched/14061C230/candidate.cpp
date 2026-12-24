struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_14061C230(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Object_1400DCC00;
void sub_00000001400DCC00(Object_1400DCC00** ppObject);   // 0x00000001400DCC00

struct Node_14061C230
{
    Node_14061C230* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1400DCC00
};

struct Table_14061C230
{
    unsigned long long nBucketCount;        // 0x00
    Node_14061C230** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
};

// Destroys and frees every node, leaving each bucket empty and the size zero (the bucket array is kept).
// 0x000000014061C230
void sub_000000014061C230(Table_14061C230* pThis)
{
    if (pThis->pBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_14061C230* pNode = pThis->pBuckets[i];
            while (pNode)
            {
                Node_14061C230* pNext = pNode->pNext;
                sub_00000001400DCC00((Object_1400DCC00**)pNode->aValue);
                FreeMemory_14061C230(pNode);
                pNode = pNext;
            }
            pThis->pBuckets[i] = nullptr;
        }
    }
    pThis->nSize = 0;
}
